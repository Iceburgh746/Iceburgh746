"""Offline candidate gate. Evidence is not authenticated by this script."""
import argparse
import hashlib
import json
import pathlib
import re
import sys

def validate(binary, manifest):
    errors = []
    data = binary.read_bytes()
    digest = hashlib.sha256(data).hexdigest()
    if not data or len(set(data)) < 2:
        errors.append("Empty or uniform image")
    if manifest.get("sha256") != digest:
        errors.append("SHA-256 mismatch")
    if manifest.get("size_bytes") != len(data):
        errors.append("Image size mismatch")
    if manifest.get("target") != "DM32UV":
        errors.append("Target mismatch")
    if not re.fullmatch(r"[0-9a-f]{40}", str(manifest.get("source_commit", ""))):
        errors.append("Missing source commit")
    for key in ("stock_baseline_sha256", "format_report_sha256",
                "qemu_report_sha256", "power_audit_sha256",
                "integration_report_sha256"):
        if not re.fullmatch(r"[0-9a-f]{64}", str(manifest.get(key, ""))):
            errors.append("Missing evidence digest: " + key)
    return {"sha256": digest, "size_bytes": len(data),
            "manifest_consistent": not errors, "errors": errors,
            "evidence_authenticated": False, "flash_ready": False,
            "hardware_tested": False}

if __name__ == "__main__":
    p = argparse.ArgumentParser()
    p.add_argument("binary", type=pathlib.Path)
    p.add_argument("manifest", type=pathlib.Path)
    a = p.parse_args()
    result = validate(a.binary, json.loads(a.manifest.read_text()))
    print(json.dumps(result, indent=2))
    sys.exit(1 if result["errors"] else 2)
