"""Normal-token admission/refusal controls. Never elevates or queues a recorder.

Inputs are read-only. Writes only a fresh report folder and launches the owned
Python analyzer; does not launch an app, recorder, or download workload.
"""
from pathlib import Path
import argparse, copy, datetime, importlib.util, json, os, subprocess, sys
sys.dont_write_bytecode = True
SPEED = Path(__file__).resolve().parent
if str(SPEED) not in sys.path:
    sys.path.insert(0, str(SPEED))
spec = importlib.util.spec_from_file_location('flush_admission', SPEED / 'preflight_app_flush_capture.py')
admission = importlib.util.module_from_spec(spec)
spec.loader.exec_module(admission)

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ['app-build', 'normal-app', 'tiny-control', 'prepared', 'output']:
        parser.add_argument('--' + name, type=Path, required=True)
    parser.add_argument('--expect-published', type=int, default=1)
    args = parser.parse_args()
    admission.require(sys.platform == 'win32' and not admission.ctypes.windll.shell32.IsUserAnAdmin(), 'Normal Windows token required')
    admission.require(not args.output.exists(), 'Use a fresh output directory')
    args.output.mkdir(parents=True)
    checks = []
    build, prepared = admission.check_inputs(args.app_build, args.normal_app, args.tiny_control, args.prepared)
    control = admission.read(args.tiny_control)
    actual = admission.check_live(prepared)

    def save(name, value):
        target = args.output / (name + '.json')
        target.write_text(json.dumps(value, indent=2) + '\n', encoding='utf-8')
        return target

    def reject(name, field, mutate, expected):
        values = {'build': copy.deepcopy(build), 'control': copy.deepcopy(control), 'prepared': copy.deepcopy(prepared)}
        mutate(values[field])
        target = save(name, values[field])
        files = dict(build=args.app_build, control=args.tiny_control, prepared=args.prepared)
        files[field] = target
        try:
            admission.check_inputs(files['build'], args.normal_app, files['control'], files['prepared'])
        except ValueError as error:
            admission.require(expected in str(error), 'Unexpected refusal for ' + name)
            checks.append(dict(name=name, passed=True, rejection=expected))
            return
        raise AssertionError('Invalid evidence accepted: ' + name)

    reject('failed-integrity-control', 'control', lambda x: x.update(hashMatches=False), 'Fresh tiny normal-exit integrity control required')
    reject('unconfirmed-process-exit', 'control', lambda x: x.update(normalProcessExit=False), 'Fresh tiny normal-exit integrity control required')
    reject('changed-native-report', 'control', lambda x: x.update(nativeReportSha256='0'*64), 'Tiny native report changed')
    reject('wrong-observer-binary', 'build', lambda x: x.update(binarySha256='0'*64), 'Observer input changed:')
    reject('wrong-link-map', 'build', lambda x: x.update(linkMapSha256='0'*64), 'Observer input changed:')
    reject('changed-production-input', 'build', lambda x: x['sources'][0].update(sha256='0'*64), 'Production source changed:')
    reject('changed-core-object', 'build', lambda x: x['coreObjects'][0].update(sha256='0'*64), 'Core object changed')
    reject('changed-worker-script', 'prepared', lambda x: x.update(workerScriptSha256='0'*64), 'Worker script changed')
    reject('changed-recorder', 'prepared', lambda x: x.update(collectorSha256='0'*64), 'Recorder binary changed')
    reject('expanded-trace-deadline', 'prepared', lambda x: x.update(traceDeadlineSeconds=36), 'Bounded session contract differs')
    unrelated = args.output / 'unrelated-process'
    unrelated.mkdir()
    fake = copy.deepcopy(prepared)
    fake['queue'] = str(unrelated)
    (unrelated / 'ready.json').write_text(json.dumps(dict(pid=os.getpid(), sessionMinutes=prepared['sessionMinutes'], expiresUtc=(datetime.datetime.now(datetime.timezone.utc) + datetime.timedelta(minutes=prepared['sessionMinutes'])).isoformat())), encoding='utf-8')
    try:
        admission.check_live(fake)
    except ValueError as error:
        admission.require(str(error) == 'Worker is not a PowerShell session', 'Unrelated-process refusal differs')
        checks.append(dict(name='live-unrelated-process', passed=True, rejection=str(error)))
    else:
        raise AssertionError('Unrelated live process accepted')
    checks.append(dict(name='actual-worker-gate', passed=True, gate=actual))
    analyzer = SPEED / 'analyze_app_flush_stacks.py'
    commands = 0

    def analyze(name, record, extra, expected=None):
        nonlocal commands
        target = args.output / (name + '-analysis.json')
        result = subprocess.run([sys.executable, str(analyzer), '--build-record', str(args.app_build), '--control', str(record), '--output', str(target), *extra], capture_output=True, text=True)
        commands += 1
        if expected is not None:
            admission.require(result.returncode != 0 and expected in result.stdout + result.stderr and not target.exists(), 'Analyzer refusal differs: ' + name)
            checks.append(dict(name=name, passed=True, rejection=expected))
            return None
        admission.require(result.returncode == 0, result.stderr)
        return admission.read(target)

    analysis = analyze('current', args.tiny_control, ['--expect-published', str(args.expect_published)])
    bad = copy.deepcopy(control)
    bad.pop('nativeReportSha256')
    analyze('missing-report-fingerprint', save('missing-report-fingerprint', bad), [], 'native report identity')
    bad = copy.deepcopy(control)
    bad['qpcFrequency'] = 0
    analyze('invalid-frequency', save('invalid-frequency', bad), [], 'positive QPC frequency')
    raw = admission.read(Path(control['run']) / 'app-return.json')
    raw['compiledVersion'] = 'altered'
    changed = save('altered-native-report', raw)
    analyze('altered-report-file', args.tiny_control, ['--native-report', str(changed)], 'native report identity')
    analyze('wrong-published-count', args.tiny_control, ['--expect-published', str(args.expect_published + 1)], 'expected published caller count')
    result = dict(passed=True, nativeVersion=build['compiledVersion'], checks=checks, analyzerNegativeControls=analysis['negativeControls'], analyzerSourceSha256=admission.sha(analyzer), harnessSourceSha256=admission.sha(Path(__file__)), appOrRecorderProcessesStarted=0, ownedPythonAnalyzerProcessesStarted=commands, traceQueued=False, elevationRequested=False, actualWorkerGate=actual, currentStackAnalysis=analysis)
    save('results', result)
    print(json.dumps(dict(passed=True, controls=len(checks), stackNegativeControls=len(analysis['negativeControls']), liveReady=actual['liveReady'])))

if __name__ == '__main__':
    main()
