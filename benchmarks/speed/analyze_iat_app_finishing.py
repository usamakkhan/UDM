"""Join exact-file import-flush observations without inventing native writes."""
import argparse
import hashlib
import json
import struct
from pathlib import Path
from analyze_app_finishing import join_records
from analyze_cswitch_prefix import integer, require


def import_phase(snapshot, size, app_return):
    require(integer(size) and size > 0, 'Body size')
    hz = snapshot.get('frequency')
    require(integer(hz) and hz > 0, 'Import clock')
    require(app_return.get('passed') is True and integer(app_return.get('exitCode')) and app_return['exitCode'] == 0,
            'Import App result')
    a, b = app_return.get('appEntryCounter'), app_return.get('appReturnedCounter')
    require(integer(a) and integer(b) and 0 < a < b, 'Import App interval')
    require(snapshot.get('hookInstalled') is True and snapshot.get('hookRestored') is True
            and all(integer(snapshot.get(k)) and snapshot[k] == 0 for k in ('dropped', 'activeCalls')),
            'Import observer incomplete')
    identity = snapshot.get('outputIdentity')
    require(isinstance(identity, dict) and set(identity) == {'volumeSerial', 'indexHigh', 'indexLow'}
            and all(integer(v) and 0 <= v <= 0xffffffff for v in identity.values()), 'Output file identity')
    calls = [r for r in snapshot.get('records', []) if r.get('fileIdentity') == identity]
    require(calls, 'No exact-file body flush')
    for row in calls:
        require(row.get('api') == 'FlushFileBuffers' and row.get('identityKnown') is True
                and row.get('ok') is True and integer(row.get('error')) and row['error'] == 0
                and integer(row.get('tid')) and row['tid'] > 0
                and integer(row.get('begin')) and integer(row.get('end'))
                and a <= row['begin'] < row['end'] <= b, 'Import body flush status/interval')
    calls.sort(key=lambda r: (r['begin'], r['end']))
    require(all(x['end'] <= y['begin'] for x, y in zip(calls, calls[1:])), 'Overlapping body flushes')
    # Select the last successful flush on the independently verified output ID.
    # Do not select the slowest call or infer unobserved NtWriteFile coverage.
    return dict(frequency=hz, bodyBytes=size, bodyFlushCalls=len(calls),
                mfcReturnCounter=b, flush=calls[-1])


def public_import(phase):
    f = phase['flush']; hz = phase['frequency']
    return dict(bodyBytes=phase['bodyBytes'], bodyFlushCalls=phase['bodyFlushCalls'],
                selectedImportFlushMs=(f['end']-f['begin'])*1000/hz,
                selectedFlushToMfcReturnMs=(phase['mfcReturnCounter']-f['end'])*1000/hz,
                nativeWritesObserved=False, nativeFlushSyscallObserved=False,
                selection='last successful own import flush on independently verified output identity')


def analyze(kernel, raw, control, expected_image, controls, *, inventory_record_limit=16384):
    require(isinstance(control.get('compiledVersion'), str) and control['compiledVersion']
            and raw.get('compiledVersion') == control['compiledVersion'], 'Import compiled version')
    require(control.get('hashMatches') is True and control.get('normalProcessExit') is True,
            'Import integrity and exit')
    snapshot = dict(raw['nativeObservations'], frequency=control['qpcFrequency'],
                    outputIdentity=control['outputIdentity'], now=raw['appReturnedCounter'])
    receipt = dict(passed=control['passed'], normalProcessExit=True,
                   sourceAppSha256=control['sourceBinarySha256'], bytes=control['bytes'],
                   sha256=control['sha256'], job=control['job'], appReturn=raw)
    identity = dict(pid=control['pid'], image=expected_image, frequency=control['qpcFrequency'])
    result = join_records(kernel, snapshot, receipt, identity, control['pid'], expected_image,
                          control['sourceBinarySha256'], controls,
                          phase_selector=import_phase, phase_public=public_import, inventory_record_limit=inventory_record_limit)
    result.update(observer='own-process import slot', nativeWritesObserved=False,
                  nativeFlushSyscallObserved=False, normalAppSha256=control['sourceAppSha256'])
    return result


def ui_phases(data, control, raw):
    require(len(data) >= 64, 'UI trace header')
    magic,version,capacity,hz,pid,count,dropped,width,anchor,wall,reserved = struct.unpack_from('<8sIIqIiiIqq8s', data)
    require(magic == b'UDMUIT1\0' and version == 1 and capacity in (128,2048)
            and width == 64 and len(data) == 64+capacity*width, 'UI trace format')
    require(integer(control.get('pid')) and control['pid'] > 0 and integer(control.get('qpcFrequency'))
            and pid == control['pid'] and hz == control['qpcFrequency'] and hz > 0
            and 0 < count <= capacity and dropped == 0, 'UI trace identity/coverage')
    begin,end = raw['appEntryCounter'],raw['appReturnedCounter']
    require(integer(begin) and integer(end) and 0 < begin < end, 'UI App interval')
    rows=[]
    for index in range(count):
        ready,thread,counter,finished,stage = struct.unpack_from('<IIqq40s', data,64+index*64)
        require(ready == 1 and thread > 0 and begin <= counter <= finished <= end, 'UI event completeness/interval')
        label=stage.split(b'\0')[0].decode('ascii')
        require(label and len(label) < 40, 'UI event label')
        rows.append(dict(stage=label,thread=thread,counter=counter,finished=finished))
    rows.sort(key=lambda row:row['counter']);previous={}
    for row in rows:
        row['afterAppEntryMs']=(row['counter']-begin)*1000/hz
        last=previous.get(row['thread']);row['sincePreviousSameThreadMs']=(row['counter']-last)*1000/hz if last is not None else None
        previous[row['thread']]=row['counter']
    return dict(passed=True,scope='Owned diagnostic App stage markers; no input-to-paint or speed comparison',events=rows,frequency=hz,eventCount=count,dropped=0)


def main():
    p = argparse.ArgumentParser(description=__doc__)
    for name in ('kernel', 'native-report', 'control', 'controls', 'output'):
        p.add_argument('--'+name, type=Path, required=True)
    p.add_argument('--image', required=True)
    p.add_argument('--inventory-record-limit', type=int, choices=(16384,65536), default=16384)
    p.add_argument('--collector-build', type=Path)
    args = p.parse_args(); require(not args.output.exists(), 'Use a fresh analysis output')
    read = lambda f: json.loads(f.read_text(encoding='utf-8-sig'))
    c = read(args.control)
    digest = hashlib.sha256(args.native_report.read_bytes()).hexdigest().upper()
    require(digest == c['nativeReportSha256'], 'Import report fingerprint')
    if args.inventory_record_limit != 16384:
        require(args.collector_build is not None, 'Larger capacity requires a pinned collector build')
        build = read(args.collector_build)
        require(build.get('passed') is True and build.get('inventoryRecordLimit') == args.inventory_record_limit
                and hashlib.sha256(args.collector_build.read_bytes()).hexdigest().upper() == c.get('collectorBuildSha256'), 'Collector capacity provenance')
        collector = next(row for row in build['outputs'] if row['name'] == 'finish_thread_filtered_lifetime')
        require(collector['binarySha256'] == c.get('collectorSha256')
                and hashlib.sha256(Path(collector['binary']).read_bytes()).hexdigest().upper() == collector['binarySha256'], 'Collector capacity binary')
    result = analyze(read(args.kernel), read(args.native_report), c, args.image, read(args.controls), inventory_record_limit=args.inventory_record_limit)
    result['nativeReportSha256'] = digest
    args.output.write_text(json.dumps(result, indent=2)+'\n', encoding='utf-8')
    print(json.dumps(result))
    return 0 if result['passed'] else 75


if __name__ == '__main__':
    raise SystemExit(main())
