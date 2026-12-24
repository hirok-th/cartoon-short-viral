"""The whole way with the real engine, real voices and real files: board, voices, sample, gate, preview, refusal, final, QC.
  python tests/real_run.py <empty folder> [--resume]
The approvals it writes say that a test wrote them. Needs the engine, FFmpeg, edge-tts and the internet."""
import json, shutil, subprocess, sys, time
from pathlib import Path

SKILL = Path(__file__).resolve().parent.parent
P = Path(sys.argv[1]).resolve() / "น้ำแข็ง ทดสอบ"
SAID = "ทดสอบอัตโนมัติ ไม่ใช่คำของผู้ใช้"
T0 = time.time()


def viral(*args, refuse=None):
    r = subprocess.run([sys.executable, str(SKILL / "scripts/viral.py"), *map(str, args)], capture_output=True, text=True, encoding="utf-8")
    ok = (r.returncode != 0 and refuse in r.stderr) if refuse else r.returncode == 0
    print(f"{'ผ่าน ' if ok else 'ไม่ผ่าน'} {time.time() - T0:5.0f}s  {args[0]} {' '.join(map(str, args[2:]))[:70]}" + (f"   [ถูกปฏิเสธตามที่ควร: {refuse}]" if refuse else ""), flush=True)
    if not ok:
        sys.exit(r.stdout[-3000:] + r.stderr[-3000:])
    return r.stdout


if "--resume" not in sys.argv:
    X = SKILL / "examples/ice-cart"
    viral("init", P, "--id", "ice-cart", "--title", "น้ำแข็งที่ไม่เคยละลาย", "--seconds", 10.5, "--voices", "th-TH,en-US,km-KH", "--subs", "th-TH,en-US,km-KH", "--sub-mode", "both", "--pairs", "th-TH:km-KH,en-US:none,km-KH:th-TH+en-US")
    for d in ("scene", "story"):
        shutil.copytree(X / d, P / d, dirs_exist_ok=True)
    cfg = json.loads((P / "project.json").read_text(encoding="utf-8"))
    cfg["voices"] = json.loads((X / "voices.json").read_text(encoding="utf-8"))
    (P / "project.json").write_text(json.dumps(cfg, ensure_ascii=False, indent=2), encoding="utf-8")
    viral("render", P, refuse="ต้องให้ผู้ใช้ผ่านขั้น")
    viral("approve", P, "story", "--said", SAID)
    viral("storyboard", P)
    viral("approve", P, "board", "--said", SAID)
    viral("voices", P, "--sample")
    viral("approve", P, "look", "--said", SAID)
    viral("voices", P)
    viral("sample", P, "c01,c02,c03")
    viral("approve", P, "sample", "--said", SAID)
viral("preview", P)
viral("render", P, refuse="ต้องให้ผู้ใช้ผ่านขั้น")
viral("approve", P, "preview", "--version", 1, "--said", SAID)
shot = P / "scene/film_c01.cpp"
old = shot.read_bytes()
shot.write_bytes(old + b"// one more line\n")
viral("render", P, refuse="เปลี่ยนไปหลังผู้ใช้ผ่านพรีวิว v1")
shot.write_bytes(old)
subprocess_kill = subprocess.Popen([sys.executable, str(SKILL / "scripts/viral.py"), "render", str(P)], stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, encoding="utf-8")
for line in subprocess_kill.stdout:                       # stop the render after its first shot, as a power cut would
    if "เรนเดอร์ c01" in line:
        subprocess_kill.kill()
        break
subprocess_kill.wait()
print("หยุดกลางการเรนเดอร์จริงแล้ว ทำต่อ", flush=True)
time.sleep(3)
out = viral("render", P)
if "เรนเดอร์ c01" in out:
    sys.exit("ไม่ผ่าน: ช็อตที่เสร็จแล้วถูกเรนเดอร์ซ้ำ")
print(out)
viral("qc", P)
viral("status", P)
