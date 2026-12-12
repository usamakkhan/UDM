"""Compare compiled capture_control_preview_cost actors; never deletes artifacts."""
from pathlib import Path
import argparse
import json
import math
import statistics
import subprocess


def compare(baseline, candidate, work_dir):
    baseline, candidate, work_dir = (Path(p).resolve() for p in (baseline, candidate, work_dir))
    if not baseline.is_file() or not candidate.is_file():
        raise ValueError("Both inputs must be compiled capture-preview benchmark executables")
    if work_dir.exists():
        raise ValueError("Choose a new work directory; existing results are preserved")
    work_dir.mkdir(parents=True)
    runs = []
    for index, kind in enumerate(("old", "new", "new", "old"), 1):
        target = work_dir / (f"r{index:02d}-" + kind)
        executable = baseline if kind == "old" else candidate
        process = subprocess.run([str(executable), str(target)], capture_output=True, text=True, timeout=45)
        (work_dir / f"r{index:02d}-{kind}.stdout.log").write_text(process.stdout, encoding="utf-8")
        (work_dir / f"r{index:02d}-{kind}.stderr.log").write_text(process.stderr, encoding="utf-8")
        if process.returncode:
            raise RuntimeError(f"Benchmark run {index} failed with exit {process.returncode}")
        path = target / "results.json"
        report = json.loads(path.read_text(encoding="utf-8"))
        if not report.get("passed") or [c["jobs"] for c in report["cases"]] != [0, 128, 4096]:
            raise ValueError(f"Benchmark run {index} did not produce the expected successful cases")
        for case in report["cases"]:
            if not case["exactReceiptOutput"] or case["captureRows"] != 64 or len(case["previewMs"]) != 16 or len(case["directReceiptCopyMs"]) != 16:
                raise ValueError(f"Benchmark run {index} has incomplete samples or changed outputs")
            if any(not math.isfinite(value) or value < 0 for value in case["previewMs"] + case["directReceiptCopyMs"]):
                raise ValueError(f"Benchmark run {index} has invalid timing samples")
        runs.append(dict(kind=kind, path=str(path), report=report))
    comparison = []
    for count in (0, 128, 4096):
        samples = {kind: [value for run in runs if run["kind"] == kind
                         for case in run["report"]["cases"] if case["jobs"] == count
                         for value in case["previewMs"]] for kind in ("old", "new")}
        old, new = (statistics.median(samples[kind]) for kind in ("old", "new"))
        comparison.append(dict(jobs=count, oldMedianMs=old, newMedianMs=new,
                               oldSamples=len(samples["old"]), newSamples=len(samples["new"]),
                               reductionPercent=(1 - new / old) * 100 if old else None))
    result = dict(allRunsPassed=True, runs=runs, comparison=comparison,
                  scope="Synthetic native capture-preview API only; no installed UI, download or IDM timing.")
    (work_dir / "comparison.json").write_text(json.dumps(result, indent=2), encoding="utf-8")
    return result


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--baseline", required=True, type=Path)
    parser.add_argument("--candidate", required=True, type=Path)
    parser.add_argument("--work-dir", required=True, type=Path)
    arguments = parser.parse_args()
    result = compare(arguments.baseline, arguments.candidate, arguments.work_dir)
    print(json.dumps(result["comparison"], indent=2))
