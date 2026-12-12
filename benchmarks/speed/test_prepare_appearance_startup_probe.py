import importlib.util
from pathlib import Path
import tempfile
import unittest

SPEC = importlib.util.spec_from_file_location("appearance_prepare", Path(__file__).with_name("prepare_appearance_startup_probe.py"))
MODULE = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(MODULE)


class PreparationTests(unittest.TestCase):
    def test_every_generated_byte_is_explained_and_inputs_remain_intact(self):
        originals = {name: (MODULE.REPO / "native" / name).read_bytes() for name in ["App.cpp", "MainFeatures.hpp", "ToolbarUi.hpp"]}
        with tempfile.TemporaryDirectory(prefix="udm-appearance-proof-") as scratch:
            output = Path(scratch) / "overlay"
            proof = MODULE.prepare(output)
            self.assertTrue(proof["exactlyReversible"])
            self.assertFalse(proof["productionSourceEdited"])
            restored = {source: (output / target).read_bytes().decode("utf-8") for source, target in [("App.cpp", "AppearanceProbeApp.cpp"), ("MainFeatures.hpp", "AppearanceProbeFeatures.hpp"), ("ToolbarUi.hpp", "AppearanceProbeToolbar.hpp")]}
            for entry in reversed(proof["replacements"]):
                name = entry["owner"].split(":")[0]
                self.assertEqual(restored[name].count(entry["new"]), 1)
                restored[name] = restored[name].replace(entry["new"], entry["old"], 1)
            for name, data in originals.items():
                self.assertEqual(restored[name], data.decode("utf-8-sig"))
                self.assertEqual((MODULE.REPO / "native" / name).read_bytes(), data)
            for entry in proof["outputs"]:
                self.assertEqual(MODULE.digest((output / entry["name"]).read_bytes()), entry["sha256"])

    def test_existing_directory_is_never_overwritten(self):
        with tempfile.TemporaryDirectory(prefix="udm-appearance-existing-") as scratch:
            sentinel = Path(scratch) / "sentinel"
            sentinel.write_bytes(b"keep")
            with self.assertRaisesRegex(RuntimeError, "fresh"):
                MODULE.prepare(scratch)
            self.assertEqual(sentinel.read_bytes(), b"keep")
            self.assertEqual(list(Path(scratch).iterdir()), [sentinel])

    def test_missing_source_fragment_refuses_before_creating_outputs(self):
        with tempfile.TemporaryDirectory(prefix="udm-appearance-refusal-") as scratch:
            root = Path(scratch)
            (root / "native").mkdir()
            for name in ["App.cpp", "MainFeatures.hpp", "ToolbarUi.hpp"]:
                (root / "native" / name).write_bytes(b"different owning source")
            previous = MODULE.REPO
            try:
                MODULE.REPO = root
                with self.assertRaisesRegex(RuntimeError, "Expected one exact"):
                    MODULE.prepare(root / "overlay")
                self.assertFalse((root / "overlay").exists())
            finally:
                MODULE.REPO = previous


if __name__ == "__main__":
    unittest.main()
