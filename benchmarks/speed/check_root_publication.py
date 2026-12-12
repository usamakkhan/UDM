"""Bounded diagnostic driver. Creates only a caller-selected, new private root.
No installation, process takeover, deletion or filesystem migration is performed.
The C++ probe is experimental and does not initialize a supported new catalog format.
"""
import argparse
import hashlib
import json
import os
from pathlib import Path
import subprocess

parser = argparse.ArgumentParser()
parser.add_argument('--probe', required=True, type=Path)
parser.add_argument('--root', required=True, type=Path)
args = parser.parse_args()
if not args.root.is_absolute():
    raise SystemExit('Choose an absolute new test root.')
root = args.root.resolve()
if root == Path(root.anchor) or root.exists():
    raise SystemExit('Choose a new private test directory, not a drive root.')
for parent in root.parents:
    info = parent.stat()
    if getattr(info, 'st_file_attributes', 0) & 0x400:
        raise SystemExit('Linked test ancestry is unsupported.')
probe = args.probe.resolve(strict=True)
root.mkdir()
checks, cases = [], []
error = ''

def sha(path):
    with path.open('rb') as stream:
        return hashlib.file_digest(stream, 'sha256').hexdigest()

def check(ok, label):
    checks.append(dict(passed=bool(ok), name=label))
    if not ok:
        raise RuntimeError(label)

def run(folder, mode):
    completed = subprocess.run([str(probe), str(folder), mode], capture_output=True, text=True, timeout=30)
    entry = dict(mode=mode, root=str(folder), returncode=completed.returncode,
                 stdout=completed.stdout, stderr=completed.stderr)
    cases.append(entry)
    check('only original traversal privilege retained for diagnostic' in completed.stdout,
          'The diagnostic child disabled enabled privileges except pre-existing normal traversal')
    return completed

def frozen(path):
    return dict(bytes=path.read_bytes().hex(), stamp=path.stat().st_mtime_ns)

def acl_hash(path):
    # Read only the DACL through Windows' ordinary security API. Get-Acl's
    # PowerShell module is unavailable in this host environment.
    import ctypes
    from ctypes import wintypes
    api = ctypes.WinDLL('advapi32', use_last_error=True)
    kernel = ctypes.WinDLL('kernel32', use_last_error=True)
    pointer = ctypes.c_void_p
    api.GetNamedSecurityInfoW.argtypes = [wintypes.LPWSTR, ctypes.c_int, wintypes.DWORD,
                                         ctypes.POINTER(pointer), ctypes.POINTER(pointer),
                                         ctypes.POINTER(pointer), ctypes.POINTER(pointer),
                                         ctypes.POINTER(pointer)]
    api.GetNamedSecurityInfoW.restype = wintypes.DWORD
    kernel.LocalFree.argtypes = [pointer]
    kernel.LocalFree.restype = pointer
    acl, descriptor = pointer(), pointer()
    code = api.GetNamedSecurityInfoW(str(path), 1, 4, None, None,
                                    ctypes.byref(acl), None, ctypes.byref(descriptor))
    if code:
        raise ctypes.WinError(code)
    try:
        if not acl.value:
            raise RuntimeError('Probe clone must have a non-null DACL.')
        import struct
        size = struct.unpack_from('<H', ctypes.string_at(acl, 8), 2)[0]
        if size < 8:
            raise RuntimeError('Invalid ACL length.')
        return hashlib.sha256(ctypes.string_at(acl, size)).hexdigest()
    finally:
        kernel.LocalFree(descriptor)

try:
    folder = root / 'normal'
    result = run(folder, 'normal')
    check(result.returncode == 0, 'Quarantined, closed-child no-replace publication succeeds on this host')
    check('closed-writer writes, child rename, new child and source rename blocked' in result.stdout,
          'Ordinary byte and namespace mutations fail during the writer-close interval')
    check('same child identity pinned' in result.stdout,
          'Published child retains the exact identity observed before closing its writer')
    state = json.loads((folder / 'final/state.json').read_text(encoding='utf-8-sig'))
    check(state['Settings']['ReadOnlyFactoryProbe'] == 'saved',
          'Actual unchanged Manager saves and stops with a read-only initial catalog')

    folder = root / 'foreign-target'
    result = run(folder, 'foreign-target')
    check(result.returncode == 0 and 'foreign destination preserved; no publication' in result.stdout,
          'A pre-existing final directory prevents no-replace publication')
    check((folder / 'final/foreign.bin').read_bytes() == b'foreign bytes' and
          (folder / 'stage/state.json').exists(),
          'Conflicting final bytes and the private stage are preserved')

    folder = root / 'foreign-child'
    result = run(folder, 'foreign-child')
    check(result.returncode == 1 and 'c0000035' in result.stdout,
          'Create-new refuses a pre-existing staged catalog instead of opening it')
    check(not (folder / 'final').exists() and
          (folder / 'stage/state.json').read_bytes() == b'foreign child bytes',
          'The conflicting child remains byte-exact without publication')

    folder = root / 'before-loss'
    result = run(folder, 'crash-before')
    check(result.returncode == 197, 'The pre-publication child actually terminates at the requested phase')
    binding = json.loads((folder / 'probe-id.json').read_text(encoding='utf-8'))
    check(not (folder / 'final').exists() and sha(folder / 'stage/state.json') == binding['hash'],
          'Process loss before rename leaves no final root and preserves the declared stage bytes')

    folder = root / 'after-loss'
    result = run(folder, 'crash-after')
    check(result.returncode == 197, 'The post-publication child actually terminates before permissions finish')
    binding = json.loads((folder / 'probe-id.json').read_text(encoding='utf-8'))
    payload = (folder / 'final/state.json').read_bytes()
    check(not (folder / 'stage').exists() and sha(folder / 'final/state.json') == binding['hash'],
          'Process loss after rename preserves a complete readable published catalog')
    before = frozen(folder / 'final/state.json')
    result = run(folder, 'open-published')
    check(result.returncode == 1 and 'copy_file' in result.stdout and 'Access is denied' in result.stdout,
          'Existing Manager cannot silently treat an unfinished access transition as ready')
    check(frozen(folder / 'final/state.json') == before and
          set(item.name for item in (folder / 'final').iterdir()) == {'state.json'},
          'Refused ordinary open preserves the unfinished root without a forensic copy or catalog write')
    result = run(folder, 'finish-published')
    check(result.returncode == 0 and 'same-owner identity-checked completion' in result.stdout,
          'The same Windows owner can complete permissions after verifying directory and child identities')
    state = json.loads((folder / 'final/state.json').read_text(encoding='utf-8-sig'))
    check(state['Settings']['RecoveredRootProbe'] == 'saved',
          'Actual Manager publication works after explicit completion of the crashed prototype')

    clone = root / 'identical-foreign-clone'
    (clone / 'final').mkdir(parents=True)
    (clone / 'probe-id.json').write_text(json.dumps(binding), encoding='utf-8')
    (clone / 'final/state.json').write_bytes(payload)
    before = frozen(clone / 'final/state.json')
    security = acl_hash(clone / 'final')
    result = run(clone, 'finish-published')
    check(result.returncode == 1 and 'wrong directory identity; permissions unchanged' in result.stdout,
          'Identical payload bytes in a different directory cannot authorize access completion')
    check(frozen(clone / 'final/state.json') == before and acl_hash(clone / 'final') == security and
          set(item.name for item in (clone / 'final').iterdir()) == {'state.json'},
          'Foreign clone bytes, timestamps, ACL and inventory remain unchanged')
except Exception as exception:
    error = str(exception)
finally:
    result = dict(passed=not error and all(item['passed'] for item in checks), checks=checks,
                  cases=cases, error=error, probe=dict(path=str(probe), sha256=sha(probe)),
                  driverSha256=sha(Path(__file__)), manualDeletedFiles=0,
                  productionInitializerEnabled=False, scope='Diagnostic prototype only; classic tiny catalogs, ordinary data/namespace IO, two actual process-loss cases and explicit same-owner permission completion. No format-four reader or creation API is enabled.')
    (root / 'results.json').write_text(json.dumps(result, indent=2) + '\n', encoding='utf-8')
    print(json.dumps(dict(passed=result['passed'], assertions=len(checks), error=error)))
raise SystemExit(0 if result['passed'] else 1)
