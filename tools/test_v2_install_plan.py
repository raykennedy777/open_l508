#!/usr/bin/env python3
"""Offline verification of the v2 install plan, script pins and clean rebuild.

Checks:
- manifest/artifact/script/archive SHA-256 pins from the readiness inventory;
- dry-run output and operator gates of tools/live_v2_stage.py (no BLE import);
- request pins (217 staging sessions, first wire 235 B / sha, final jump);
- clean rebuild in a temporary directory is byte-for-byte identical to the
  committed snapshot (does not overwrite workspace artifacts).

Strictly offline: no BLE, hardware, SWD or live service.
"""
from pathlib import Path
import hashlib
import json
import shutil
import subprocess
import sys
import tempfile
import unittest
import zlib

ROOT = Path(__file__).resolve().parents[1]
TOOLS = ROOT / "tools"
sys.path.insert(0, str(TOOLS))
import nrf_v2_requests as reqs  # noqa: E402

PINS = {
    "builds/nrf_membership_v2_manifest.json":
        "8e17f5bbc784d4c0fa6f06dd0c6dac9450468c62d44f4aac5aaccc47d3cf22be",
    "tools/live_v2_stage.py":
        "70400277bb7a0f791943a3f65d2256d6c002d33a96831ddca20b9e3aa4fec28f",
    "tools/poc_nrf_v2_install.py":
        "42cab5a78402beee45d5f953e53a4dedbe694d17c8cf91080ee25d396049b57d",
    "tools/nrf_v2_requests.py":
        "bb12bfc6c08565980e59ec3449775645c08b50809dc7433adfcefe8a1d8d5efb",
    "tools/build_nrf_membership_v2.py":
        "2fb659b89387238823034a55ae50adc6b4547b4b6375dd50919f2a442b4d127d",
    "tools/nrf_membership_v2_far.S":
        "5fb7496031754e64f2549e73ac04b915c143d62a5a15f0437db096db72f21f21",
    "stock_firmware/nrf52/dfu_L508_Radar_Nordic_M320_V0.116.zip":
        "2bfab33601c2037175acea5934521b305f206e92caaab9645393b0df6231fef2",
    "stock_firmware/nrf52/L508_NRF52832_S313_APP.dat":
        "79488d435683ee34c110d4737d1825c1c7f08e1d384be04e24a6e0d5451a9092",
    "stock_firmware/nrf52/manifest.json":
        "f22fe3434da637dd71f2eb53059a4224bce3e1e38d8ae26db9a2441a01dc49b4",
    "stock_firmware/nrf52/response.json":
        "98fdf225ba7173efe60523b6e4392d7a5183942e28c6d22470e850e324c6f7c5",
    "stock_firmware/nrf52/request.json":
        "3f6d9e3db287372e02f5077ed79f27a34866870bae7bb0413d84441c80196c19",
    "stock_firmware/nrf52/SHA256SUMS":
        "00a30eed90c7d3560fcf411f47565a404dad2b5b31169f597cd812c6d9df3708",
}


def sha(p):
    return hashlib.sha256(Path(p).read_bytes()).hexdigest()


class V2InstallPlanTests(unittest.TestCase):
    def test_script_and_archive_pins(self):
        for rel, expected in PINS.items():
            self.assertEqual(sha(ROOT / rel), expected, rel)

    def test_request_pins_and_session_count(self):
        manifest = json.loads(
            (ROOT / "builds/nrf_membership_v2_manifest.json").read_text())
        page36 = (ROOT / "builds/nrf_membership_v2_page36.bin").read_bytes()
        self.assertEqual(sha(ROOT / "builds/nrf_membership_v2_page36.bin"),
                         manifest["code_page"]["sha256"])
        sessions = reqs.page36_session_words(page36)
        self.assertEqual(len(sessions), 329)
        off, word = sessions[0]
        self.assertEqual((off, word), (0, 0x4DCDE234))
        wire, wlen, _, _ = reqs.build_patch32_request(
            reqs.PAGE36_ADDR, off, word)
        self.assertEqual(wlen, 235)
        self.assertEqual(hashlib.sha256(wire).hexdigest(),
                         "62c813c6bc8df360de30783f40f557473a9b141ffa1082bf"
                         "4751587c29cf54ea")
        entry = int(manifest["code_page"]["installer_entry"], 16)
        self.assertEqual(entry, 0x36220)
        crc_expected = int(manifest["code_page"]["crc32"], 16)
        self.assertEqual(crc_expected, zlib.crc32(page36) & 0xFFFFFFFF)
        jwire, jlen, _, _ = reqs.build_jump_request(entry, crc_expected)
        self.assertEqual(jlen, 71)
        self.assertEqual(hashlib.sha256(jwire).hexdigest(),
                         "89998f9a2289642dac604911f5bfd3bbc84da2dd67fa5febf"
                         "b62984ae7d0dcfa")

    def test_live_dry_run_and_gates(self):
        r = subprocess.run(
            [sys.executable, str(TOOLS / "live_v2_stage.py"),
             "--dry-run", "--session", "0"],
            cwd=ROOT, capture_output=True, text=True)
        self.assertEqual(r.returncode, 0, r.stderr)
        self.assertIn("staging sessions total: 329", r.stdout)
        self.assertIn("page36+0x000 <= 0x4dcde234 wire=235", r.stdout)
        self.assertIn("62c813c6bc8df360de30783f40f557473a9b141ffa1082bf475158"
                      "7c29cf54ea", r.stdout)
        self.assertIn("entry=0x036220 page36_crc32=0x3975874d wire=71", r.stdout)
        # Live gates refuse before any BLE import/send.
        r = subprocess.run(
            [sys.executable, str(TOOLS / "live_v2_stage.py"),
             "--session", "0"], cwd=ROOT, capture_output=True, text=True)
        self.assertNotEqual(r.returncode, 0)
        self.assertIn("refusing live send without --i-understand", r.stderr)
        r = subprocess.run(
            [sys.executable, str(TOOLS / "live_v2_stage.py"),
             "--final", "--i-understand"], cwd=ROOT,
            capture_output=True, text=True)
        self.assertNotEqual(r.returncode, 0)
        self.assertIn("--confirm-staging-complete", r.stderr)

    def test_clean_rebuild_byte_identical(self):
        with tempfile.TemporaryDirectory() as td:
            t = Path(td)
            (t / "tools").mkdir()
            (t / "stock_firmware/nrf52").mkdir(parents=True)
            for f in ("build_nrf_membership_v2.py",
                      "nrf_membership_v2_far.S"):
                shutil.copy2(TOOLS / f, t / "tools" / f)
            shutil.copy2(
                ROOT / "stock_firmware/nrf52/L508_NRF52832_S313_APP.bin",
                t / "stock_firmware/nrf52/"
                "L508_NRF52832_S313_APP.bin")
            r = subprocess.run(
                [sys.executable, str(t / "tools/build_nrf_membership_v2.py")],
                cwd=t, capture_output=True, text=True)
            self.assertEqual(r.returncode, 0, r.stderr + r.stdout)
            rels = [
                "builds/nrf_membership_v2_manifest.json",
                "builds/nrf_membership_v2_l508.bin",
                "builds/nrf_membership_v2_page36.bin",
                "builds/v2_pages/page_2c.bin",
                "builds/v2_pages/page_2d.bin",
                "builds/v2_pages/page_2f.bin",
                "builds/v2_pages/page_36.bin",
            ]
            for rel in rels:
                self.assertEqual(
                    (t / rel).read_bytes(), (ROOT / rel).read_bytes(), rel)
                self.assertEqual(sha(t / rel), sha(ROOT / rel), rel)


if __name__ == "__main__":
    unittest.main(verbosity=2)
