#!/usr/bin/env python3
"""Installs Cartoon Short Viral for Codex, Claude Code or both, from this one folder.

  python install.py --dry-run                     show what would happen
  python install.py                               both programs, for this user
  python install.py --project "D:/งาน" --target claude
  python install.py --engine "D:/cartoon-shorts.zip"      also brings in the engine

A file you changed after an earlier install is never overwritten: the new one is put beside it as <name>.new.
"""
import argparse, hashlib, json, os, shutil, subprocess, sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
NAME, RECORD = "cartoon-short-viral", ".install.json"
PLACES = {"codex": ".agents/skills", "claude": ".claude/skills"}
SKIP = {"__pycache__", "out", ".git", RECORD}


def sha(p):
    return hashlib.sha256(p.read_bytes()).hexdigest()


def number(v):
    return tuple(int(x) if x.isdigit() else 0 for x in v.split("."))


def install(target, version, dry, downgrade):
    files = sorted(p.relative_to(HERE) for p in HERE.rglob("*") if p.is_file() and not SKIP & set(p.relative_to(HERE).parts) and p.suffix != ".new")
    if target == HERE or HERE in target.parents:
        sys.exit("รันตัวติดตั้งจากโฟลเดอร์ที่แตก ZIP ไม่ใช่จากปลายทาง")
    old = {"version": None, "files": {}}
    if (target / RECORD).exists():
        old = json.loads((target / RECORD).read_text(encoding="utf-8"))
        if number(old["version"]) > number(version) and not downgrade:
            sys.exit(f"{target} เป็นรุ่น {old['version']} ใหม่กว่า {version} ถ้าต้องการย้อนรุ่นให้ใส่ --allow-downgrade")
    count = {"ใหม่": 0, "อัปเดต": 0, "เหมือนเดิม": 0, "ผู้ใช้แก้ไว้ เก็บของเดิม": 0, "ลบไฟล์ที่เลิกใช้": 0}
    record = {}
    print(f"\n{target}\n  รุ่น {old['version'] or 'ยังไม่เคยติดตั้ง'} → {version}")
    for f in files:
        src, dst, key = HERE / f, target / f, f.as_posix()
        new, have = sha(src), sha(dst) if dst.exists() else None
        what, to = "ใหม่", dst
        if have == new:
            what = "เหมือนเดิม"
        elif have and have != old["files"].get(key):
            what, to = "ผู้ใช้แก้ไว้ เก็บของเดิม", dst.with_name(dst.name + ".new")
            print(f"  เก็บของเดิม: {key} (รุ่นใหม่วางเป็น {to.name})")
        elif have:
            what = "อัปเดต"
        count[what] += 1
        record[key] = old["files"].get(key, "") if to != dst else new
        if not dry and have != new:
            to.parent.mkdir(parents=True, exist_ok=True)
            part = to.with_name(to.name + ".part")
            shutil.copyfile(src, part)
            os.replace(part, to)
    for key, h in old["files"].items():
        p = target / key
        if key not in record and p.exists() and sha(p) == h:
            count["ลบไฟล์ที่เลิกใช้"] += 1
            if not dry:
                p.unlink()
    if not dry:
        (target / RECORD).write_text(json.dumps({"name": NAME, "version": version, "files": record}, ensure_ascii=False, indent=1), encoding="utf-8")
    print("  " + " · ".join(f"{k} {v}" for k, v in count.items() if v))


def main():
    for s in (sys.stdout, sys.stderr):
        s.reconfigure(encoding="utf-8", errors="replace")
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--target", choices=["codex", "claude", "both"], default="both")
    ap.add_argument("--project", help="ติดตั้งในโปรเจกต์นี้ แทนการติดตั้งให้ผู้ใช้ทั้งเครื่อง")
    ap.add_argument("--engine", help="ZIP หรือโฟลเดอร์ cartoon-shorts ของคุณ")
    ap.add_argument("--dry-run", action="store_true", help="แสดงแผนโดยไม่เขียนไฟล์")
    ap.add_argument("--allow-downgrade", action="store_true")
    a = ap.parse_args()
    root = Path(a.project).expanduser().resolve() if a.project else Path.home()
    if not root.is_dir():
        sys.exit(f"ไม่พบโฟลเดอร์ {root}")
    version = (HERE / "VERSION").read_text(encoding="utf-8").strip()
    if a.dry_run:
        print("ทดลองเท่านั้น ยังไม่เขียนไฟล์")
    for t in PLACES if a.target == "both" else [a.target]:
        install(root / PLACES[t] / NAME, version, a.dry_run, a.allow_downgrade)
    print("\nเรียกใช้: Codex พิมพ์ $cartoon-short-viral · Claude Code พิมพ์ /cartoon-short-viral")
    sys.stdout.flush()
    if a.engine and not a.dry_run:
        sys.exit(subprocess.run([sys.executable, str(HERE / "scripts/viral.py"), "engine", "--import", a.engine]).returncode)


if __name__ == "__main__":
    main()
