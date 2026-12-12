"""Read-only admission for a current own-import observer and bounded recorder.

Never starts a process, requests elevation, queues a trace, or deletes files.
An input-only pass does not establish a live recorder or fresh fixture.
"""
from pathlib import Path
import argparse, ctypes, datetime, hashlib, importlib.util, json, re, sys

REPO = Path(__file__).resolve().parents[2]
SPEED = Path(__file__).resolve().parent
if str(SPEED) not in sys.path:
    sys.path.insert(0, str(SPEED))

def require(ok, message):
    if not ok:
        raise ValueError(message)

def read(path):
    with Path(path).open('rb') as stream:
        data = stream.read(32 * 1024**2 + 1)
    require(len(data) <= 32 * 1024**2, 'Oversized diagnostic record')
    return json.loads(data.decode('utf-8-sig'))

def sha(path):
    with Path(path).open('rb') as stream:
        return hashlib.file_digest(stream, 'sha256').hexdigest().upper()

def module(name, path):
    spec = importlib.util.spec_from_file_location(name, path)
    result = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(result)
    return result

def check_inputs(build_path, normal_app, control_path, prepared_path):
    build, control, prepared = read(build_path), read(control_path), read(prepared_path)
    require(build['passed'] and build.get('productSourceChanged') is False, 'Unchanged App/core build required')
    require(sha(normal_app) == build['sourceAppSha256'] == control['sourceAppSha256'], 'Normal app identity differs')
    for path, expected in [(build['binaryPath'], build['binarySha256']),
                           (build['appEntry'], build['appEntrySha256']),
                           (build['resourcePath'], build['resourceSha256']),
                           (build['observerSource'], build['observerSourceSha256']),
                           (build['linkMapPath'], build['linkMapSha256'])]:
        require(sha(path) == expected, 'Observer input changed: ' + str(path))
    overlay = build.get('appEntryOverlay')
    if overlay is not None:
        require(overlay.get('diagnosticOnly') is True and sha(overlay['path']) == overlay['sha256']
                and sha(REPO / overlay['baseSource']) == overlay['baseSha256'], 'Diagnostic App overlay changed')
    for row in build['sources']:
        require(sha(REPO / row['path']) == row['sha256'], 'Production source changed: ' + row['path'])
    for row in build['coreObjects']:
        require(sha(row['path']) == row['sha256'], 'Core object changed')
    require(control['passed'] and control['normalProcessExit'] and control['hashMatches']
            and control['bytes'] == 4096, 'Fresh tiny normal-exit integrity control required')
    require(control['sourceBinarySha256'] == build['binarySha256'], 'Tiny control has another observer')
    payload = Path(control['payload'])
    require(payload.stat().st_size == 4096 and sha(payload) == control['sha256'], 'Tiny output changed')
    report_path = Path(control['run']) / 'app-return.json'
    require(sha(report_path) == control['nativeReportSha256'], 'Tiny native report changed')
    report = read(report_path)
    native = report['nativeObservations']
    require(report['passed'] and report['exitCode'] == 0
            and report['compiledVersion'] == build['compiledVersion'], 'Tiny App entry differs')
    require(native['hookInstalled'] and native['hookRestored']
            and native['activeCalls'] == native['dropped'] == 0, 'Tiny observer did not settle')
    require(native['records'] and len(native['records']) < 256, 'Tiny observation empty or capped')
    for call in native['records']:
        require(call['api'] == 'FlushFileBuffers' and call['ok'] and call['error'] == 0
                and call['identityKnown'] and call['ownStackRvas']
                and report['appEntryCounter'] <= call['begin'] < call['end'] <= report['appReturnedCounter'],
                'Tiny native call is incomplete')
    matched = [call for call in native['records'] if call['fileIdentity'] == control['outputIdentity']]
    require(len(matched) == control['outputFlushCalls'] == 1, 'Tiny final-file association differs')
    require(prepared['sessionMinutes'] <= 60 and prepared['traceDeadlineSeconds'] == 35
            and prepared['inventoryRecordLimit'] == 65536 and prepared['noService']
            and prepared['noScheduledTask'] and prepared['noUacPolicyChanges'], 'Bounded session contract differs')
    require(sha(prepared['workerScript']) == prepared['workerScriptSha256'], 'Worker script changed')
    require(sha(prepared['collector']) == prepared['collectorSha256'], 'Recorder binary changed')
    area = Path(prepared['area'])
    recorder = read(area / 'build-result.json')
    require(recorder['passed'], 'Recorder build unqualified')
    require(recorder.get('inventoryRecordLimit') == prepared['inventoryRecordLimit'], 'Recorder capacity differs')
    selected = [row for row in recorder['outputs'] if row['name'] == 'finish_thread_filtered_lifetime']
    require(len(selected) == 1 and selected[0]['binarySha256'] == prepared['collectorSha256'], 'Recorder binding differs')
    for row in recorder['sources']:
        require(sha(REPO / row['path']) == row['sha256'], 'Recorder source changed')
    for row in recorder.get('sourceOverrides', []):
        require(sha(row['path']) == row['sha256'], 'Recorder overlay changed')
    return build, prepared

def fixture_request(meta, queue, worker_pid):
    # The private pointer records the ID, not necessarily a copy of all argv.
    # Resolve the actual approved request rather than inferring an image name.
    pointer = read(meta / 'request-private.json')
    request_id = pointer.get('requestId')
    require(isinstance(request_id, str) and re.fullmatch('[0-9a-f]{32}', request_id), 'Fixture request ID')
    require(pointer.get('workerPid') == worker_pid, 'Fixture worker pointer differs')
    queued = read(queue / ('request-' + request_id + '.json'))
    controller = read(meta / 'controller-private.json')
    prefix = queued.get('prefix')
    require(isinstance(prefix, str) and re.fullmatch('u[0-9a-f]{8}', prefix), 'Fixture image prefix')
    require(pointer.get('prefix', prefix) == prefix, 'Fixture pointer prefix differs')
    require(queued.get('action') == 'trace' and Path(queued.get('captureRoot', '')).resolve() == meta.resolve()
            and Path(queued.get('dataRoot', '')).resolve() == Path(controller.get('work', '')).resolve()
            and integer_pid(queued.get('controllerPid')) and queued['controllerPid'] == controller.get('pid')
            and Path(controller.get('queue', '')).resolve() == queue.resolve(), 'Fixture queued request differs')
    trace_ready = read(meta / 'ready.json')
    reply = read(meta / 'collector-pid.json')
    require(trace_ready.get('started') is True and trace_ready.get('expectedParent') == queued['controllerPid']
            and integer_pid(reply.get('pid')) and trace_ready.get('collectorPid') == reply['pid'], 'Fixture recorder readiness differs')
    return queued


def integer_pid(value):
    return type(value) is int and value > 0


def check_live(prepared, fixture_path=None, prefix_controls=None):
    queue = Path(prepared['queue'])
    ready_path = queue / 'ready.json'
    if not ready_path.exists():
        return dict(liveReady=False, reason='Prepared worker has no ready record', workerInspected=False)
    ready = read(ready_path)
    require(not (queue / 'stopped.json').exists(), 'Worker has stopped')
    expires = datetime.datetime.fromisoformat(ready['expiresUtc'])
    now = lambda: datetime.datetime.now(datetime.timezone.utc)
    require(ready['sessionMinutes'] == prepared['sessionMinutes'] and now() < expires, 'Worker expired or scope differs')
    utils = module('current_flush_process', REPO / 'benchmarks/speed/compare-completion.py')
    handle = utils.k.OpenProcess(0x100000 | 0x1000, False, ready['pid'])
    require(handle, 'Cannot inspect worker process')
    try:
        require(utils.k.WaitForSingleObject(handle, 0) == 258, 'Worker is not live')
        query = utils.k.QueryFullProcessImageNameW
        query.argtypes = [utils.W.HANDLE, utils.W.DWORD, utils.W.LPWSTR, ctypes.POINTER(utils.W.DWORD)]
        query.restype = utils.W.BOOL
        image, length = ctypes.create_unicode_buffer(32768), utils.W.DWORD(32768)
        require(query(handle, 0, image, ctypes.byref(length)), 'Worker image unavailable')
        require(Path(image.value).name.lower() in {'powershell.exe', 'pwsh.exe'}, 'Worker is not a PowerShell session')
        times = [utils.W.FILETIME() for _ in range(4)]
        require(utils.k.GetProcessTimes(handle, *[ctypes.byref(t) for t in times]), 'Worker creation time unavailable')
        created = utils.ticks(times[0]) / 1e7 - 11644473600
        require(abs(created - (expires.timestamp() - ready['sessionMinutes'] * 60)) < 10, 'Worker PID reused')
        if fixture_path is None or prefix_controls is None:
            return dict(liveReady=False, reason='Live worker requires a fresh 8 KiB recorder fixture and prefix controls', workerInspected=True)
        fixture = read(fixture_path)
        require(fixture['passed'] and fixture['workerPid'] == ready['pid']
                and fixture['workerExpiresUtc'] == ready['expiresUtc']
                and fixture['collectorSha256'] == prepared['collectorSha256'], 'Fixture belongs to another session')
        meta = Path(fixture['meta'])
        process, native, kernel = read(meta / 'fixture-process.json'), read(meta / 'native-fixture.json'), read(meta / 'results.json')
        fixture_build = read(Path(prepared['area']) / 'fixture-build-result.json')
        require(process['sourceBinarySha256'] == fixture['sourceFixtureSha256']
                == fixture_build['binarySha256'] == sha(fixture_build['binary']), 'Fixture binary differs')
        require(sha(REPO / fixture_build['source']) == fixture_build['sourceSha256'], 'Fixture source differs')
        analyzer = module('current_flush_prefix', REPO / 'benchmarks/speed/analyze_cswitch_prefix.py')
        request = fixture_request(meta, queue, ready['pid'])
        selected = analyzer.analyze(kernel, native, read(prefix_controls), process['pid'], request['prefix'] + 'f.exe')
        require(selected['passed'] and selected['targetThreadFilter'], 'Selected scheduling prefix unqualified')
        reply = read(meta / 'collector-pid.json')
        require(reply['accepted'] and reply['collectorSha256'] == prepared['collectorSha256'], 'Fixture collector differs')
        require(kernel['traceProfile'] == 'disk-scheduling-target-threads-v3'
                and kernel['started'] and not kernel['eventsLost'] and not kernel['buffersLost']
                and not kernel['limit'] and not kernel['callbackFailed']
                and kernel['sessionAbsent'] and kernel['stopStatus'] == 0, 'Fixture recording incomplete')
        require(native['passed'] and native['elevated'] is False and native['bytes'] == 8192
                and len(native['flushCalls']) == 2, 'Normal-token fixture incomplete')
        targets = kernel['targets']
        require(len(targets) == 1 and targets[0]['pid'] == native['pid']
                and targets[0]['pendingDiskOperations'] == 0 and targets[0]['ambiguous'] is False, 'Fixture disk ownership incomplete')
        for call in native['flushCalls']:
            require(any(row.get('opcode') == 'flushbuffers' and row.get('linkedToTargetInit') is True
                        and row.get('targetInitOpcode') == 'flushinit' and row.get('targetInitThread') == call['thread']
                        and call['beginCounter'] <= row['targetInitCounter'] <= row['counter'] <= call['endCounter']
                        for row in targets[0]['diskEvents']), 'Fixture lacks linked physical flush')
        require(read(ready_path) == ready and now() < expires
                and utils.k.WaitForSingleObject(handle, 0) == 258, 'Worker changed during qualification')
        return dict(liveReady=True, workerInspected=True, freshFixtureQualified=True, selectedPrefixQualified=True)
    finally:
        utils.k.CloseHandle(handle)

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ['app-build', 'normal-app', 'tiny-control', 'prepared']:
        parser.add_argument('--' + name, type=Path, required=True)
    parser.add_argument('--fixture', type=Path)
    parser.add_argument('--prefix-controls', type=Path)
    parser.add_argument('--output', type=Path)
    parser.add_argument('--require-live', action='store_true')
    args = parser.parse_args()
    if args.output:
        require(not args.output.exists(), 'Use a fresh preflight output')
    require(sys.platform == 'win32' and not ctypes.windll.shell32.IsUserAnAdmin(), 'Normal Windows controller token required')
    build, prepared = check_inputs(args.app_build, args.normal_app, args.tiny_control, args.prepared)
    result = dict(inputsValid=True, nativeVersion=build['compiledVersion'], processesStarted=False,
                  traceQueued=False, elevationRequested=False, **check_live(prepared, args.fixture, args.prefix_controls))
    if args.output:
        args.output.write_text(json.dumps(result, indent=2) + '\n', encoding='utf-8')
    print(json.dumps(result))
    return 75 if args.require_live and not result['liveReady'] else 0

if __name__ == '__main__':
    raise SystemExit(main())
