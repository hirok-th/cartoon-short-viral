#!/usr/bin/env python3
"""Cartoon Short Viral: one command for a whole short, from the brief to the finished files.

  doctor  engine  init  set  storyboard  voices  stills  sample  preview  approve  render  qc  status  resume  package

The agent writes story/storyboard.json and scene/*.cpp. This script checks them, makes voices, mouth cues and subtitles,
calls the cartoon-shorts engine (scripts/short.py, never changed) and refuses the final render until the preview is approved.
Python 3.9+, standard library only. edge-tts is needed only when it makes the voices.
"""
import argparse, asyncio, contextlib, datetime, hashlib, html, json, math, os, re, shutil, subprocess, sys, tempfile, time, unicodedata, wave, zipfile, base64, urllib.error, urllib.parse, urllib.request
from array import array
from pathlib import Path

VERSION = "1.3.0"
SKILL = Path(__file__).resolve().parent.parent
HOME = Path(os.environ.get("CSV_HOME") or Path.home() / ".cartoon-short-viral")
WINDOWS = os.name == "nt"
FPS, W, H = 30, 1080, 1920
LOCALES = {"th-TH": "ไทย", "en-US": "อังกฤษ", "en-GB": "อังกฤษ (UK)", "km-KH": "เขมร"}
STAGES = {"story": "A โครงเรื่อง", "board": "B สตอรี่บอร์ด", "look": "C ตัวละครและเสียง", "sample": "D ตัวอย่างเคลื่อนไหว", "preview": "E พรีวิวเต็มเรื่อง"}
VOICES = {"th-TH": {"male": "th-TH-NiwatNeural", "female": "th-TH-PremwadeeNeural"}, "en-US": {"male": "en-US-GuyNeural", "female": "en-US-JennyNeural"},
          "en-GB": {"male": "en-GB-RyanNeural", "female": "en-GB-SoniaNeural"}, "km-KH": {"male": "km-KH-PisethNeural", "female": "km-KH-SreymomNeural"}}
FONTS = {"th": ["Kanit", "Noto Sans Thai", "Leelawadee UI"], "en": ["Kanit", "Arial"], "km": ["Noto Sans Khmer", "Khmer UI", "Leelawadee UI", "Khmer OS", "Khmer MN"]}


class Stop(Exception):
    pass


def stop(text):
    raise Stop(text)


# ---------------------------------------------------------------- small helpers
def run(cmd, **kw):
    kw.setdefault("capture_output", True)
    if kw.get("text", True):
        kw.update(text=True, encoding="utf-8", errors="replace")
    return subprocess.run([str(c) for c in cmd], **kw)


def ff(args, cwd=None, tool="ffmpeg", level="error"):
    r = run([tool, "-hide_banner", *(["-y", "-nostdin"] if tool == "ffmpeg" else []), "-v", level, *args], cwd=cwd)
    if r.returncode:
        stop(f"{tool} ทำไม่สำเร็จ:\n{r.stderr.strip()[-1500:]}")
    return r


def tmpdir():
    return tempfile.TemporaryDirectory(**({"ignore_cleanup_errors": True} if sys.version_info >= (3, 10) else {}))


def write(path, text):
    """Atomic: a crash leaves the old file, never half a new one."""
    path.parent.mkdir(parents=True, exist_ok=True)
    part = path.with_name(f".{path.name}.{os.getpid()}.tmp")
    part.write_bytes(text if isinstance(text, bytes) else text.encode("utf-8"))
    os.replace(part, path)


def place(src, target):
    target.parent.mkdir(parents=True, exist_ok=True)
    part = target.with_name(f".{os.getpid()}.{target.name}")
    shutil.copyfile(src, part)
    os.replace(part, target)


def dump(path, data):
    write(path, json.dumps(data, ensure_ascii=False, indent=2) + "\n")


def load(path, default=None):
    if not path.exists() and default is not None:
        return default
    try:
        return json.loads(path.read_text(encoding="utf-8-sig"))
    except FileNotFoundError:
        stop(f"ไม่พบไฟล์ {path}")
    except json.JSONDecodeError as e:
        stop(f"{path.name} อ่านไม่ได้ บรรทัด {e.lineno}: {e.msg}")


def digest(*things):
    h = hashlib.sha256()
    for x in things:
        h.update((x if isinstance(x, bytes) else x.read_bytes() if isinstance(x, Path) else json.dumps(x, sort_keys=True, ensure_ascii=False).encode()) + b"\0")
    return h.hexdigest()[:16]


def now():
    return datetime.datetime.now().astimezone().isoformat(timespec="seconds")


def timecode(frame):
    return f"{frame // FPS // 60:02d}:{frame // FPS % 60:02d}.{frame % FPS:02d}"


def probe(path, count=False):
    r = ff(["-of", "json", "-show_streams", "-show_format", *(["-count_frames"] if count else []), path], tool="ffprobe")
    d = json.loads(r.stdout)
    return {"v": next((s for s in d["streams"] if s["codec_type"] == "video"), None), "a": next((s for s in d["streams"] if s["codec_type"] == "audio"), None), "seconds": float(d["format"]["duration"])}


# ---------------------------------------------------------------- the engine: a read-only dependency
def is_engine(p):
    return (p / "scripts/short.py").is_file() and (p / "engine/src/kit.h").is_file()


def find_engine(given=None):
    """--engine, CARTOON_SHORTS_ENGINE, the imported copy, then the usual skill folders."""
    if given or os.environ.get("CARTOON_SHORTS_ENGINE"):
        p = Path(given or os.environ["CARTOON_SHORTS_ENGINE"]).expanduser().resolve()
        return p if is_engine(p) else stop(f"{p} ไม่ใช่โฟลเดอร์ cartoon-shorts (ต้องมี scripts/short.py และ engine/src/kit.h)")
    saved = load(HOME / "config.json", {}).get("engine")
    for p in [Path(saved) if saved else None, HOME / "engine/cartoon-shorts", Path.home() / ".claude/skills/cartoon-shorts", Path.home() / ".agents/skills/cartoon-shorts", Path.home() / ".codex/skills/cartoon-shorts"]:
        if p and is_engine(p):
            return p
    stop('ยังไม่มีเอนจิน cartoon-shorts ให้รัน: viral.py engine --import "<cartoon-shorts.zip หรือโฟลเดอร์>"')


def engine_hash(eng):
    return digest(*[x for p in sorted((eng / "engine/src").rglob("*")) if p.is_file() for x in (p.name, p)])


def cmd_engine(a):
    if a.source:
        src, target = Path(a.source).expanduser().resolve(), HOME / "engine/cartoon-shorts"
        with tmpdir() as tmp:
            if src.is_file():
                with zipfile.ZipFile(src) as z:
                    for n in z.namelist():
                        if n.startswith(("/", "\\")) or ".." in Path(n).parts or ":" in n:
                            stop(f"ZIP มีพาธที่ไม่ปลอดภัย: {n}")
                    z.extractall(tmp)
                src = Path(tmp)
            root = next((p.parent.parent for p in [src / "scripts/short.py", *sorted(src.rglob("scripts/short.py"))] if is_engine(p.parent.parent)), None) or stop(f"ไม่พบเอนจิน cartoon-shorts ใน {a.source}")
            if target.exists():
                if engine_hash(root) == engine_hash(target):
                    print(f"เอนจินรุ่นนี้นำเข้าแล้ว: {target}")
                    return
                target.rename(target.with_name("cartoon-shorts.old-" + datetime.datetime.now().strftime("%Y%m%d%H%M%S")))
            shutil.copytree(root, target, ignore=shutil.ignore_patterns("build", "__pycache__"))
        dump(HOME / "config.json", {**load(HOME / "config.json", {}), "engine": str(target), "engine_hash": engine_hash(target)})
        print(f"นำเข้าเอนจินแล้ว: {target}")
    eng = find_engine(a.engine)
    print(f"เอนจินที่ใช้: {eng}\nลายนิ้วมือ: {engine_hash(eng)}")


def short(eng, args, extra=None):
    """Calls the engine's own command with its own arguments."""
    r = run([sys.executable, eng / "scripts/short.py", *args], env={**os.environ, "PYTHONUTF8": "1", "PYTHONDONTWRITEBYTECODE": "1", "VIRAL_PASS": "", "VIRAL_CUES": "", **(extra or {})})
    if r.returncode:
        stop(f"เอนจินหยุดทำงาน (short.py {args[0]}):\n{(r.stdout[-500:] + r.stderr[-3000:]).strip()}")
    return r.stdout


# ---------------------------------------------------------------- the project
class Project:
    def __init__(self, folder, engine=None):
        self.dir = Path(folder).expanduser().resolve()
        if not (self.dir / "project.json").exists():
            stop(f"{self.dir} ไม่มี project.json เริ่มด้วย viral.py init")
        self.cfg = load(self.dir / "project.json")
        if self.cfg.get("schema") != 1:
            stop("project.json เป็นคนละรุ่นกับสกิลนี้")
        self.engine_arg, self._eng, self._ehash = engine, None, None

    def __truediv__(self, x):
        return self.dir / x

    @property
    def engine(self):
        self._eng = self._eng or find_engine(self.engine_arg)
        return self._eng

    @property
    def engine_id(self):
        self._ehash = self._ehash or engine_hash(self.engine)
        return self._ehash

    @property
    def board(self):
        return load(self / "story/storyboard.json")

    @property
    def scene(self):
        return self / "scene/film.cpp"

    @contextlib.contextmanager
    def lock(self):
        """The operating system lets go of this lock by itself when a program dies."""
        f = open(self / ".lock", "a+b")
        try:
            if WINDOWS:
                import msvcrt
                f.seek(0)
                msvcrt.locking(f.fileno(), msvcrt.LK_NBLCK, 1)
            else:
                import fcntl
                fcntl.flock(f, fcntl.LOCK_EX | fcntl.LOCK_NB)
        except OSError:
            f.close()
            stop("โปรแกรมอื่นกำลังแก้โปรเจกต์นี้อยู่ รอให้เสร็จก่อนแล้วลองใหม่")
        try:
            yield
        finally:
            f.close()

    # ---- approvals
    @property
    def approvals(self):
        return load(self / "approvals.json", {"stages": {}, "history": []})

    def need(self, stage):
        if stage not in self.approvals["stages"]:
            stop(f"ต้องให้ผู้ใช้ผ่านขั้น {STAGES[stage]} ก่อน แล้วบันทึกด้วย: viral.py approve <project> {stage} --said \"คำพูดของผู้ใช้\"")

    def inputs(self):
        """Fingerprints of everything the film is made from. Kept apart, so a change says what has to be made again."""
        b, v = self.board, sorted(p for p in (self / "audio").rglob("*.wav") if "samples" not in p.parts) if (self / "audio").exists() else []
        lines = [{k: x.get(k) for k in ("id", "shot", "start", "end", "voice_id", "body", "rest")} for x in b["lines"]]
        parts = {
            "picture": digest(self.engine_id, [[s["id"], s["start"], s["end"], bool(s.get("mirror")), *([s["blur"]] if s.get("blur") else [])] for s in b["shots"]], *[x for p in self.scene_files() for x in (p.name, p)], *sorted((self / "mouth").glob("*.tsv"))),
            "audio": digest(lines, b.get("sfx", []), *[x for p in v for x in (p.relative_to(self.dir).as_posix(), p)], *[p for s in b.get("sfx", []) if s.get("file") for p in [self / s["file"]] if p.exists()]),
            "subs": digest(self.cfg["subtitles"], self.cfg["output_pairs"], [[x["id"], x["text"], x.get("sub_y")] for x in b["lines"]])}
        return {**parts, "all": digest(parts)}

    def scene_files(self):
        return sorted(p for p in (self / "scene").glob("*") if p.is_file() and p.suffix in (".cpp", ".h"))

    def versions(self):
        return sorted(int(p.parent.name[1:]) for p in (self / "previews").glob("v*/manifest.json") if p.parent.name[1:].isdigit())


def parse_pairs(text, voices, subs):
    out = []
    for item in filter(None, (x.strip() for x in text.split(","))):
        voice, _, rest = item.partition(":")
        pick = [] if rest in ("", "none") else rest.split("+")
        if voice not in voices or any(s not in subs for s in pick):
            stop(f"คู่ {item} ใช้ภาษาที่ไม่ได้เลือกไว้ (เสียง {voices}, ซับ {subs})")
        out.append({"voice": voice, "subs": pick})
    return out


def language_settings(voices, subs, no_subs, mode, pairs):
    """The answers to the language questions. Nothing is guessed: what is missing is asked."""
    ask = []
    if voices is None:
        ask.append("ต้องการเสียงพากย์ภาษาอะไรบ้างครับ เลือกไทย อังกฤษ หรือเขมรได้หลายภาษา   (--voices th-TH,en-US,km-KH หรือ --voices none)")
    if subs is None and not no_subs:
        ask.append("ต้องการซับไหมครับ เลือกภาษาไทย อังกฤษ เขมรได้มากกว่าหนึ่งภาษา   (--subs th-TH,en-US,km-KH หรือ --no-subs)")
    if subs and not mode:
        ask.append("ซับฝังภาพ ไฟล์แยก หรือทั้งสองแบบครับ   (--sub-mode burn|file|both)")
    v = [] if voices in (None, "none") else [x.strip() for x in voices.split(",") if x.strip()]
    s = [] if no_subs or not subs else [x.strip() for x in subs.split(",") if x.strip()]
    if (len(s) > 1 or len(v) > 1 and s) and not pairs:
        ask.append("ต้องการจับคู่เสียงกับซับอย่างไร ไฟล์แยกแต่ละภาษา หรือสองภาษาในภาพเดียวครับ   (--pairs th-TH:en-US,th-TH:th-TH+en-US)")
    if ask:
        stop("ยังขาดคำตอบจากผู้ใช้:\n- " + "\n- ".join(ask))
    for x in v + s:
        if x not in LOCALES:
            stop(f"ไม่รู้จักภาษา {x} เลือกได้: {', '.join(LOCALES)}")
    if not v:
        out = [{"voice": None, "subs": s}]
    else:
        out = parse_pairs(pairs, v, s) if pairs else [{"voice": x, "subs": s} for x in v]
    if any(len(p["subs"]) > 2 for p in out):
        stop("ภาพเดียวใส่ซับได้ไม่เกินสองภาษา")
    return {"voice_locales": v, "subtitles": {"enabled": bool(s), "subtitle_locales": s, "subtitle_mode": mode if s else None}, "output_pairs": out}


def pair_name(cfg, p):
    return f"{cfg['id']}_{p['voice'] or 'silent'}" + (f"_sub-{'+'.join(p['subs'])}" if p["subs"] else "_nosub")


def outputs(cfg):
    names = []
    for p in cfg["output_pairs"]:
        n, mode = pair_name(cfg, p), cfg["subtitles"]["subtitle_mode"]
        names.append(n + ".mp4")
        if p["subs"] and mode in ("file", "both"):
            names += [f"{n}.{s}.srt" for s in p["subs"]] + [n + ".ass"]
    return names


def cmd_init(a):
    folder = Path(a.folder).expanduser().resolve()
    if SKILL in [folder, *folder.parents]:
        stop("สร้างโปรเจกต์นอกโฟลเดอร์สกิล")
    if (folder / "project.json").exists():
        stop(f"{folder} มีโปรเจกต์อยู่แล้ว ใช้ viral.py resume")
    pid = re.sub(r"[^a-z0-9]+", "-", (a.id or folder.name).lower()).strip("-") or "short-" + datetime.date.today().strftime("%Y%m%d")
    frames = round(a.seconds * FPS)
    cfg = {"schema": 1, "id": pid, "title": a.title or folder.name, "made_with": VERSION, "mode": a.mode, "fps": FPS, "width": W, "height": H, "total_frames": frames, **language_settings(a.voices, a.subs, a.no_subs, a.sub_mode, a.pairs), "voices": {}}
    folder.mkdir(parents=True, exist_ok=True)
    for d in ("story", "cast", "scene", "audio", "mouth", "subs", "previews", "final", "qc"):
        (folder / d).mkdir(exist_ok=True)
    shutil.copyfile(SKILL / "kit/viral.h", folder / "scene/viral.h")
    for src, dst in (("film.cpp", "scene/film.cpp"), ("storyboard.json", "story/storyboard.json"), ("cast.cpp", "scene/cast.cpp"), ("outline.md", "story/outline.md")):
        if not (folder / dst).exists():
            shutil.copyfile(SKILL / "templates" / src, folder / dst)
    dump(folder / "project.json", cfg)
    print(f"สร้างโปรเจกต์แล้ว: {folder}\nยาว {frames} เฟรม ({frames / FPS:g} วินาที)\nไฟล์ที่จะออก:\n  " + "\n  ".join(outputs(cfg)))
    print("ต่อไป: เขียน story/outline.md ให้ผู้ใช้ดู (ขั้น A)")


def cmd_set(a):
    p = Project(a.project)
    with p.lock():
        c, s = p.cfg, p.cfg["subtitles"]
        voices = a.voices or ",".join(c["voice_locales"]) or "none"
        subs = a.subs or (None if a.no_subs else ",".join(s["subtitle_locales"]) or None)
        same = not (a.voices or a.subs or a.no_subs)
        old = ",".join(f"{q['voice']}:{'+'.join(q['subs']) or 'none'}" for q in c["output_pairs"] if q["voice"])
        c.update(language_settings(voices, subs, a.no_subs or not subs, a.sub_mode or s["subtitle_mode"], a.pairs or (old if same else None)))
        dump(p / "project.json", c)
    print("บันทึกแล้ว ไฟล์ที่จะออก:\n  " + "\n  ".join(outputs(c)))


# ---------------------------------------------------------------- storyboard
SHOT_FIELDS = ("goal", "first", "last", "blocking", "camera", "action", "acting", "costume", "light", "props", "sound", "cut", "pass_if")


def split_text(line, locale):
    """(what the subtitle shows, what the voice reads)."""
    t = line["text"].get(locale)
    if isinstance(t, str):
        t = {"show": t}
    if not t or not t.get("show"):
        stop(f"บรรทัด {line['id']} ยังไม่มีข้อความ {locale}")
    return t["show"], t.get("say") or re.sub(r"\s*\|\s*", " ", t["show"]).replace("*", "")


def chunks(show):
    return [c.strip() for c in show.split("|") if c.strip()]


def check_board(b, cfg):
    """Every rule that a machine can check. Returns (errors, warnings)."""
    err, warn, total = [], [], cfg["total_frames"]
    shots, lines = b.get("shots", []), b.get("lines", [])
    if not shots:
        return ["ไม่มีช็อต"], []
    at, ids = 0, {}
    for s in shots:
        n = s.get("id", "?")
        if not re.fullmatch(r"[a-z][a-z0-9_]*", n):
            err.append(f"รหัสช็อต {n!r} ใช้ได้เฉพาะ a-z 0-9 _")
        if n in ids:
            err.append(f"รหัสช็อต {n} ซ้ำ")
        ids[n] = s
        if not all(isinstance(s.get(k), int) for k in ("start", "end")):
            err.append(f"{n}: start และ end ต้องเป็นเลขเฟรม")
            continue
        if s["start"] != at:
            err.append(f"{n}: เริ่มเฟรม {s['start']} แต่ช็อตก่อนจบที่ {at} ({'ว่าง' if s['start'] > at else 'ซ้อน'} {abs(s['start'] - at)} เฟรม)")
        if s["end"] <= s["start"]:
            err.append(f"{n}: ความยาวไม่เกินศูนย์")
        at = s["end"]
        gone = [k for k in SHOT_FIELDS if not s.get(k)]
        if gone:
            err.append(f"{n}: ยังไม่ได้กรอก {', '.join(gone)}")
    if at != total:
        err.append(f"รวม {at} เฟรม แต่โปรเจกต์กำหนด {total}")
    for x, y in zip(shots, shots[1:]):
        o, i = x.get("state_out", {}), y.get("state_in", {})
        for k in o.keys() & i.keys():
            if o[k] != i[k]:
                err.append(f"ความต่อเนื่อง {x['id']}→{y['id']}: {k} จบเป็น {o[k]!r} แต่เริ่มเป็น {i[k]!r}")
    for s in shots:
        for x in s.get("blur", []):
            if len(x) != 5 or not 0 <= x[0] <= x[1] < s["end"] - s["start"] or not 0 <= x[2] <= 360 or min(x[3:]) < 0:
                err.append(f"{s['id']}: blur ต้องเป็น [เฟรมแรก, เฟรมท้าย, มุม 0–360, รัศมีต้น, รัศมีท้าย] และอยู่ในช็อต")
    seen = {}
    for s in shots:
        for c in s.get("clues", []):
            seen.setdefault(c["id"], []).append(c.get("role"))
    for c, roles in seen.items():
        if "payoff" in roles and roles[0] == "payoff":
            err.append(f"เบาะแส {c} ถูกเฉลยโดยไม่เคยวางไว้")
        if "payoff" not in roles:
            warn.append(f"เบาะแส {c} ไม่ถูกนำกลับมาใช้")
    voices, bodies, last = {v["voice_id"] for v in b.get("characters", [])} | {"narrator"}, {v["body_id"] for v in b.get("characters", [])}, 0
    wanted = set(cfg["voice_locales"]) | set(cfg["subtitles"]["subtitle_locales"])
    seen_lines = set()
    for l in lines:
        n, s = l.get("id", "?"), ids.get(l.get("shot"))
        if n in seen_lines:
            err.append(f"รหัสบท {n} ซ้ำ")
        seen_lines.add(n)
        if not s:
            err.append(f"{n}: ไม่มีช็อต {l.get('shot')}")
            continue
        if not s["start"] <= l["start"] < l["end"] <= s["end"]:
            err.append(f"{n}: เวลา {l['start']}-{l['end']} หลุดจากช็อต {s['id']} ({s['start']}-{s['end']})")
        if l["start"] < last:
            err.append(f"{n}: พูดทับบรรทัดก่อนหน้า")
        last = l["end"]
        if l["voice_id"] not in voices:
            err.append(f"{n}: ไม่รู้จักเสียง {l['voice_id']}")
        if l.get("body") and l["body"] not in bodies:
            err.append(f"{n}: ไม่รู้จักร่าง {l['body']}")
        if l["voice_id"] == "narrator" and l.get("body"):
            err.append(f"{n}: เสียงบรรยายห้ามขยับปากตัวละคร")
        for loc in sorted(wanted):
            t = l["text"].get(loc)
            show = t.get("show") if isinstance(t, dict) else t
            if not show:
                err.append(f"{n}: ไม่มีข้อความ {loc}")
                continue
            if loc in cfg["subtitles"]["subtitle_locales"]:
                for c in chunks(show):
                    if unicodedata.category(c[0]) in ("Mn", "Mc") or c.endswith("\u17d2"):
                        err.append(f"{n} {loc}: ตัดซับกลางกลุ่มอักษรที่ {c!r}")
                    if sum(unicodedata.category(q) not in ("Mn", "Mc", "Cf") for q in c) > 22:
                        warn.append(f"{n} {loc}: ซับยาวเกินหนึ่งบรรทัด ใส่ | แบ่งวรรค: {c}")
    if not 24 <= len(shots) <= 32 and total == 2700:
        warn.append(f"มี {len(shots)} ช็อต จุดเริ่มต้นที่แนะนำสำหรับ 90 วินาทีคือ 24–32")
    return err, warn


def write_timing(p, b):
    rows = [f"{s['id']} {(s['end'] - s['start']) / FPS:.6f} 1" for s in b["shots"]]
    text = "# made by viral.py from story/storyboard.json: name seconds speed\n" + "\n".join(rows) + "\n"
    f = p / "scene/film_timing.txt"
    if not f.exists() or f.read_text(encoding="utf-8") != text:
        write(f, text)


def cue_file(p, locale):
    f = p / f"mouth/{locale}.tsv"
    return str(f) if locale and f.exists() else ""


COMPOSITE = "[1:v]format=gbrp[a];[2:v]hflip,format=gbrp[b];[3:v]format=rgb24,colorchannelmixer=rr=-.5:rg=1:rb=-.5:gr=-.5:gg=1:gb=-.5:br=-.5:bg=1:bb=-.5,lutrgb=r='clip((val-16)*4,0,255)':g='clip((val-16)*4,0,255)':b='clip((val-16)*4,0,255)',format=gbrp[m];[a][b][m]maskedmerge"


def passes(mirrored):
    return [("main", "main"), ("reflect", "reflect"), ("matte", "matte")] if mirrored else [("main", "main")]


def take_stills(p, b, wanted, folder, locale=None, full=False):
    """wanted: [(shot, seconds inside it)]. Mirror shots are put together from three pictures."""
    mirrored, made = {s["id"]: bool(s.get("mirror")) for s in b["shots"]}, {}
    folder.mkdir(parents=True, exist_ok=True)
    for flag in (False, True):
        todo = [w for w in wanted if mirrored[w[0]] == flag]
        if not todo:
            continue
        with tmpdir() as tmp:
            for name, mode in passes(flag):
                short(p.engine, ["stills", p.scene, ",".join(f"{s}:{t:g}" for s, t in todo)] + (["--full"] if full else []), {"VIRAL_PASS": mode, "VIRAL_CUES": cue_file(p, locale)})
                for s, t in todo:
                    label = re.sub(r"[^A-Za-z0-9.]+", "_", f"{s} {t:g}") + ("_full" if full else "") + ".png"
                    shutil.move(str(p / "scene/out/film/stills" / label), str(Path(tmp) / f"{name}_{label}"))
            for s, t in todo:
                label = re.sub(r"[^A-Za-z0-9.]+", "_", f"{s} {t:g}") + ("_full" if full else "") + ".png"
                out = Path(tmp) / label
                if flag:
                    ff(["-i", f"main_{label}", "-i", f"main_{label}", "-i", f"reflect_{label}", "-i", f"matte_{label}", "-filter_complex", COMPOSITE + ",format=rgba", "-frames:v", "1", "-update", "1", label], cwd=tmp)
                else:
                    out = Path(tmp) / f"main_{label}"
                place(out, folder / label)
                made[(s, t)] = folder / label
    return [made[w] for w in wanted]


def sheet(pictures, target, cols=6, width=240):
    """Pictures side by side, in reading order."""
    h = round(width * 16 / 9 / 2) * 2
    with tmpdir() as tmp:
        for k, f in enumerate(pictures):
            shutil.copyfile(f, Path(tmp) / f"{k:04d}.png")
        cols = min(cols, len(pictures))
        ff(["-framerate", "1", "-i", "%04d.png", "-vf", f"scale={width}:{h}:flags=lanczos,tile={cols}x{-(-len(pictures) // cols)}:padding=6:margin=6:color=0x18181c", "-frames:v", "1", "-update", "1", "-q:v", "3", "sheet.jpg"], cwd=tmp)
        place(Path(tmp) / "sheet.jpg", target)


def board_page(p, b, pics):
    voices = p.cfg["voice_locales"] or p.cfg["subtitles"]["subtitle_locales"]
    e, rows, md = html.escape, [], ["| ช็อต | เฟรม | เวลา | เป้าหมายผู้ชม | ภาพแรก → ภาพท้าย | กล้อง | การกระทำ | บท |", "|---|---|---|---|---|---|---|---|"]
    names = dict(goal="ผู้ชมคิดอะไร", first="ภาพแรก", last="ภาพท้าย", blocking="ตำแหน่งคน", camera="กล้อง", action="การกระทำและสาเหตุ", acting="ตา คิ้ว ปาก ท่า", costume="เสื้อผ้า", light="แสงและเงา", props="วัตถุและจุดสัมผัส", sound="เสียงประกอบ", cut="วิธีตัด", pass_if="เงื่อนไขผ่าน")
    for s in b["shots"]:
        said = [(l, loc) for l in b["lines"] if l["shot"] == s["id"] for loc in voices]
        talk = "".join(f"<p class=say><b>{e(l['voice_id'])}</b> → ปาก {e(l.get('body') or 'ไม่มี')} · {timecode(l['start'])} · {loc}<br>{e(split_text(l, loc)[0].replace('|', ' ').replace('*', ''))}</p>" for l, loc in said)
        clue = ", ".join(f"{c['id']} ({c['role']})" for c in s.get("clues", []))
        span = f"[{s['start']},{s['end']})"
        imgs = "".join(f'<img src="{x.relative_to(p / "story").as_posix()}" alt="{s["id"]}">' for x in pics.get(s["id"], []))
        rows.append(f"<section><h2>{s['id']} <small>{span} · {timecode(s['start'])}–{timecode(s['end'])} · {(s['end'] - s['start']) / FPS:g} วิ</small></h2><div class=pics>{imgs}</div><dl>" + "".join(f"<dt>{t}</dt><dd>{e(str(s[k]))}</dd>" for k, t in names.items()) + (f"<dt>เบาะแส</dt><dd>{e(clue)}</dd>" if clue else "") + f"</dl>{talk}</section>")
        text = "<br>".join(split_text(l, loc)[0].replace("|", " ").replace("*", "") for l, loc in said) or "–"
        md.append("| " + " | ".join(x.replace("|", "/").replace("\n", " ") for x in (s["id"], span, f"{timecode(s['start'])}–{timecode(s['end'])}", s["goal"], f"{s['first']} → {s['last']}", s["camera"], s["action"], text)) + " |")
    css = "body{font:16px/1.5 Kanit,'Leelawadee UI','Noto Sans Thai',sans-serif;margin:24px;background:#f4f2ec;color:#1d2230}section{background:#fff;padding:16px;margin:16px 0;border-radius:8px}h2{margin:0 0 8px}small{font-weight:400;color:#5a6072}.pics{display:flex;gap:8px;flex-wrap:wrap}.pics img{width:220px;max-width:46%;border-radius:4px}dl{display:grid;grid-template-columns:9em 1fr;gap:2px 12px}dt{color:#5a6072}dd{margin:0}.say{background:#eef3ff;padding:6px 10px;border-radius:4px;margin:6px 0}@media(max-width:600px){dl{grid-template-columns:1fr}}"
    write(p / "story/board.html", f"<!doctype html><html lang=th><meta charset=utf-8><meta name=viewport content='width=device-width'><title>{e(p.cfg['title'])}</title><style>{css}</style><h1>{e(p.cfg['title'])}</h1><p>{len(b['shots'])} ช็อต · {b['shots'][-1]['end']} เฟรม</p>{''.join(rows)}</html>")
    write(p / "story/board.md", f"# {p.cfg['title']}\n\n" + "\n".join(md) + "\n")


def cmd_storyboard(a):
    p = Project(a.project, a.engine)
    with p.lock():
        b = p.board
        err, warn = check_board(b, p.cfg)
        for w in warn:
            print("ควรดู:", w)
        if err:
            stop("สตอรี่บอร์ดยังไม่ผ่าน:\n- " + "\n- ".join(err))
        print(f"เวลาถูกต้อง: {len(b['shots'])} ช็อต {b['shots'][-1]['end']} เฟรม ช็อตแรก {timecode(0)} ช็อตสุดท้ายจบ {timecode(b['shots'][-1]['end'])}")
        if a.check:
            return
        write_timing(p, b)
        chosen = set(a.shots.split(",")) if a.shots else {s["id"] for s in b["shots"]}
        for s in b["shots"]:
            if s["id"] in chosen:
                for f in (p / "story/frames").glob(f"{s['id']}_*.png"):
                    f.unlink()
        marks = {s["id"]: sorted({0.0, *(s.get("board_at") or []), round((s["end"] - s["start"] - 1) / FPS, 3)}) for s in b["shots"]}
        take_stills(p, b, [(n, t) for n in marks if n in chosen for t in marks[n]], p / "story/frames")
        pics = {n: [f for t in ts for f in [p / "story/frames" / (re.sub(r"[^A-Za-z0-9.]+", "_", f"{n} {t:g}") + ".png")] if f.exists()] for n, ts in marks.items()}
        sheet([f for fs in pics.values() for f in fs], p / "story/board_sheet.jpg", 8, 200)
        board_page(p, b, pics)
        print(f"ดูได้ที่:\n  {p / 'story/board.html'}\n  {p / 'story/board_sheet.jpg'}\n  {p / 'story/board.md'}")


# ---------------------------------------------------------------- text to mouth shapes
def visemes(word, lang):
    """[(shape, weight)] from spelling. An estimate: the measured word times carry it, not the letters."""
    out, w = [], unicodedata.normalize("NFC", word.lower())
    if lang == "en":
        for m in re.finditer(r"oo|ou|ow|ee|ea|ai|ay|th|sh|ch|ph|gh|[a-z]", w):
            q = m.group()
            if q == "gh" or q == "e" and m.end() == len(w) and len(w) > 3:
                continue
            out.append(("MBP", 1) if q in "mbp" and len(q) == 1 else ("FV", 1) if q in ("f", "v", "ph") else ("AA", 2) if q in ("a", "ai", "ay") else ("EE", 2) if q in ("e", "i", "y", "ee", "ea") else ("UU", 2) if q in ("u", "w", "oo") else ("OH", 2) if q in ("o", "ou", "ow") else ("C", 1))
    elif lang == "th":
        cons = "กขฃคฅฆงจฉชซฌญฎฏฐฑฒณดตถทธนบปผฝพฟภมยรลวศษสหฬฮ"
        shape = lambda c: ("MBP", 1) if c in "บปผพภม" else ("FV", 1) if c in "ฝฟ" else ("UU", 1) if c == "ว" else ("C", 1)
        k, bare = 0, False
        while k < len(w):
            c = w[k]
            if c in "เแโใไ" and k + 1 < len(w):          # written first, spoken after its consonant
                n = w[k + 1]
                out += ([shape(n)] if n in cons else []) + [{"เ": ("EE", 2), "แ": ("AA", 2), "โ": ("OH", 2)}.get(c, ("AA", 2))] + ([("EE", 1)] if c in "ใไ" else [])
                k, bare = k + 2, False
                continue
            v = {"า": "AA", "ะ": "AA", "ั": "AA", "ำ": "AA", "ิ": "EE", "ี": "EE", "ึ": "EE", "ื": "EE", "ุ": "UU", "ู": "UU"}.get(c)
            if v:
                out += [(v, 2)] + ([("MBP", 1)] if c == "ำ" else [])
                bare = False
            elif c in cons:
                if bare:
                    out.append(("OH", 1))               # two consonants without a sign: the unwritten o
                out.append(shape(c))
                bare = not bare
            elif c == "อ" and out:
                out.append(("OH", 2))
                bare = False
            k += 1
    elif lang == "km":
        for k, c in enumerate(w):
            if "\u1780" <= c <= "\u17a2":
                out.append(("MBP", 1) if c in "បផពភម" else ("FV", 1) if c == "វ" else ("C", 1))
            elif c in "ា": out.append(("AA", 2))
            elif c in "ិីឹឺេែៃ": out.append(("EE", 2))
            elif c in "ុូួ": out.append(("UU", 2))
            elif c in "ោៅំះ": out.append(("OH", 2))
            elif c in "ឿៀើ": out.append(("EE", 2))
    if out and all(s == "C" for s, _ in out):
        out.append(("AA", 2))
    tidy = []
    for s in out:
        if not tidy or tidy[-1][0] != s[0]:
            tidy.append(s)
    return tidy


def loudness(path):
    """RMS per frame of the film, from a mono 48 kHz wav."""
    with wave.open(str(path)) as f:
        n = f.getframerate() // FPS
        data = array("h", f.readframes(f.getnframes()))
    return [(sum(x * x for x in data[k:k + n:4]) / max(1, len(data[k:k + n:4]))) ** 0.5 for k in range(0, len(data), n)]


def voiced(levels):
    """First and one past the last frame with sound."""
    floor = max(60.0, max(levels, default=0) * 0.04)
    on = [k for k, v in enumerate(levels) if v > floor]
    return (on[0], on[-1] + 1, floor) if on else (0, 0, floor)


def mouth_cues(words, levels, lang):
    """Frames from the start of the line: [(from, to, shape)]. Silence closes the mouth, whatever the text says."""
    first, last, floor = voiced(levels)
    frames = ["REST"] * last
    for text, t0, t1 in words:
        seq, a, z = visemes(text, lang), max(first, round(t0 * FPS)), min(last, max(round(t0 * FPS) + 2, round(t1 * FPS)))
        room = max(1, (z - a) // 2)                      # no shape shorter than two frames
        while len(seq) > room:                           # neutral consonants go first, closed lips last
            seq.pop(min(range(len(seq)), key=lambda k: ({"C": 0, "EE": 2, "AA": 3, "OH": 2, "UU": 2, "FV": 4, "MBP": 5}[seq[k][0]], seq[k][1])))
        total, at = sum(x[1] for x in seq) or 1, 0
        for s, weight in seq:
            for f in range(a + round((z - a) * at / total), a + round((z - a) * (at + weight) / total)):
                if 0 <= f < last:
                    frames[f] = s
            at += weight
    quiet = [v <= floor for v in levels[:last]]
    for k in range(last):
        if all(quiet[max(0, k - 1):k + 2]):
            frames[k] = "REST"
    if first < last and frames[first] == "REST":         # the mouth opens with the sound
        nxt = next((f for f in frames[first:] if f != "REST"), "AA")
        for k in range(first, last):
            if frames[k] != "REST":
                break
            frames[k] = nxt
    for k in range(first + 1, last):                      # still sounding after the last timed word: hold the shape
        if frames[k] == "REST" and not quiet[k]:
            frames[k] = frames[k - 1]
    for k in range(1, last - 1):                         # single frames flicker; closed lips may be that short
        if frames[k] != "MBP" and frames[k - 1] != frames[k] != frames[k + 1]:
            frames[k] = frames[k - 1]
    out = []
    for k, s in enumerate(frames):
        if out and out[-1][2] == s:
            out[-1][1] = k + 1
        else:
            out.append([k, k + 1, s])
    return [tuple(c) for c in out]


# ---------------------------------------------------------------- voices
def voice_of(p, b, voice_id, locale):
    c = next((c for c in b.get("characters", []) if c["voice_id"] == voice_id), {})
    v = {**{"provider": "edge", "rate": "+0%", "pitch": "+0Hz", "voice": VOICES[locale][c.get("voice_type", "female")]}, **p.cfg.get("voices", {}).get(voice_id, {}).get(locale, {})}
    return v


def edge_speak(text, v, target):
    """Microsoft Edge voices through the edge-tts package. The text is sent to that service."""
    try:
        import edge_tts
    except ImportError:
        stop("ยังไม่มี edge-tts ติดตั้งด้วย: python -m pip install edge-tts\nหรือใช้เสียงของคุณเอง: viral.py voices <project> --import <โฟลเดอร์>")

    async def go():
        words = []
        with open(target, "wb") as f:
            async for c in edge_tts.Communicate(text, v["voice"], rate=v["rate"], pitch=v["pitch"], boundary="WordBoundary").stream():
                if c["type"] == "audio":
                    f.write(c["data"])
                elif c["type"] == "WordBoundary":
                    words.append([c["text"], c["offset"] / 1e7, (c["offset"] + c["duration"]) / 1e7])
        return words
    for wait in (1.5, 4, None):
        try:
            return asyncio.run(go())
        except Exception as e:
            if wait is None:
                stop(f"สร้างเสียงไม่สำเร็จ ({v['voice']}) ลองสามครั้งแล้ว: {e}\nลองใหม่ภายหลัง หรือเลือกเสียงอื่นใน project.json → voices เช่น en-US-EmmaMultilingualNeural, en-US-AvaMultilingualNeural (หญิง) ที่อ่านไทยได้ แล้วถามผู้ใช้ก่อนเปลี่ยนเสียง")
            time.sleep(wait)


def spoken(chars, starts, ends):
    """Times per letter -> ([[piece, from, to]] about a syllable long, [end of every run between spaces]). [tags] in brackets are acting, not speech."""
    word, edges, tag, run = [], [], False, []
    def flush():
        if not run:
            return
        text, k, units = "".join(c for c, _, _ in run), 0, []
        for m in re.finditer(r"[เแโใไ]?[ก-ฮ][\u0e31\u0e34-\u0e3a\u0e47-\u0e4e]*[ะาำ]?|[a-z']+|.", text, re.I | re.S):
            lone = not re.search(r"[ะ-ูเ-ไa-z]", m.group(), re.I)          # a consonant without a vowel closes the piece before it
            if units and (lone or not re.search(r"[ะ-ูเ-ไa-z]", units[-1][0], re.I)):
                units[-1] = [units[-1][0] + m.group(), units[-1][1], run[m.end() - 1][2]]
            else:
                units.append([m.group(), run[m.start()][1], run[m.end() - 1][2]])
        word.extend(units)
        edges.append(run[-1][2])
        run.clear()
    for c, a, z in zip(chars, starts, ends):
        if c == "[":
            tag = True
        if tag or c.isspace():
            flush()
        else:
            run.append((c, a, z))
        if c == "]":
            tag = False
    flush()
    return word, edges


def eleven_speak(text, v, locale, target, takes):
    """ElevenLabs with the user's own key from the environment. Every new take costs credits, so a failed call is not repeated and a take is kept: new tempo or new cut is free."""
    key = os.environ.get("ELEVENLABS_API_KEY")
    if not key:
        stop("ยังไม่มี ELEVENLABS_API_KEY ในสภาพแวดล้อมของเครื่อง ให้ผู้ใช้ตั้งเอง ห้ามใส่คีย์ใน project.json")
    body = {"text": text, "model_id": v.get("model", "eleven_v3"), "language_code": locale[:2], "voice_settings": v.get("settings", {"stability": 0.5, "similarity_boost": 0.8})}
    kept = takes / f"{digest(v['voice'], body)}.json"
    if kept.exists() and not v.get("again"):
        got = load(kept)
        Path(target).write_bytes(base64.b64decode(got["audio_base64"]))
        t = got.get("alignment") or {}
        return spoken(t.get("characters", []), t.get("character_start_times_seconds", []), t.get("character_end_times_seconds", []))
    ask = urllib.request.Request(f"https://api.elevenlabs.io/v1/text-to-speech/{urllib.parse.quote(v['voice'], safe='')}/with-timestamps?output_format=mp3_44100_128", json.dumps(body).encode(), {"Content-Type": "application/json", "xi-api-key": key})
    try:
        with urllib.request.urlopen(ask, timeout=120) as r:
            got = json.load(r)
    except urllib.error.HTTPError as e:
        stop(f"ElevenLabs ตอบ {e.code}: {e.read()[:300].decode('utf-8', 'replace')}\nตรวจสิทธิ์ของคีย์ เครดิต และรหัสเสียง {v['voice']} แล้วค่อยสั่งใหม่")
    except (urllib.error.URLError, TimeoutError) as e:
        stop(f"ต่อ ElevenLabs ไม่ได้: {e}")
    dump(kept, got)
    return eleven_speak(text, {**v, "again": False}, locale, target, takes)


def store_voice(src, words, text, target, info, edges=(), tempo=1.0):
    """Trims the silence at both ends, so frame 0 of the file is the first sound, and keeps the word times beside it."""
    with tmpdir() as tmp:
        raw = Path(tmp) / "raw.wav"
        ff(["-i", src, *(["-af", f"atempo={tempo}"] if tempo != 1 else []), "-ac", "1", "-ar", "48000", "-c:a", "pcm_s16le", raw])
        first, last, _ = voiced(loudness(raw))
        if last <= first:
            stop(f"ไฟล์เสียง {Path(src).name} ไม่มีเสียง")
        cut = first / FPS
        ff(["-i", raw, "-af", f"atrim=start_sample={first * 1600}:end_sample={(last + 3) * 1600},asetpts=PTS-STARTPTS", "-c:a", "pcm_s16le", Path(tmp) / "cut.wav"])
        length = (last - first) / FPS
        timed = bool(words)
        edges = [round(max(0.0, e / tempo - cut), 3) for e in edges]
        words = [[w, max(0.0, a / tempo - cut), max(0.0, z / tempo - cut)] for w, a, z in words] if words else [[text, 0.0, length]]
        place(Path(tmp) / "cut.wav", target)
    dump(target.with_suffix(".json"), {**info, "say": text, "frames": last - first, "seconds": round(length, 3), "words": words, "timing": "word" if timed else "whole-line", **({"edges": edges} if edges else {})})


def make_cues(p, b, locale):
    """mouth/<locale>.json for people, mouth/<locale>.tsv for the engine."""
    rows, tsv, start = [], [], {s["id"]: s["start"] for s in b["shots"]}
    for l in b["lines"]:
        f = p / f"audio/{locale}/{l['id']}.wav"
        if not l.get("body") or not f.exists():
            continue
        meta = load(f.with_suffix(".json"))
        cues = [(c["from"], c["to"], c["viseme"]) for c in meta["mouth"]] if meta.get("mouth") else mouth_cues(meta["words"], loudness(f), locale[:2])
        for a, z, s in cues + [(cues[-1][1], cues[-1][1] + 1, "REST")]:
            rows.append({"line_id": l["id"], "voice_id": l["voice_id"], "visible_body_id": l["body"], "start_frame": l["start"] + a, "end_frame": l["start"] + z, "viseme": s, "confidence": "hand" if meta.get("mouth") else "word-estimate" if meta["timing"] == "word" else "line-estimate"})
            tsv.append(f"{l['shot']}\t{l['body']}\t{l['start'] + a - start[l['shot']]}\t{l['start'] + z - start[l['shot']]}\t{s}")
    dump(p / f"mouth/{locale}.json", rows)
    write(p / f"mouth/{locale}.tsv", "\n".join(tsv) + "\n")


def fit_report(p, b, locale):
    late = []
    for l in b["lines"]:
        f = p / f"audio/{locale}/{l['id']}.json"
        if not f.exists():
            late.append(f"{l['id']} {locale}: ยังไม่มีเสียง")
        elif load(f)["frames"] > l["end"] - l["start"]:
            late.append(f"{l['id']} {locale}: เสียงยาว {load(f)['frames']} เฟรม เกินช่อง {l['end'] - l['start']} อยู่ {load(f)['frames'] - l['end'] + l['start']} เฟรม ย่อสำนวนหรือขยายช่องในบอร์ด")
    return late


def cmd_voices(a):
    p = Project(a.project)
    b = p.board
    if not p.cfg["voice_locales"]:
        stop("โปรเจกต์นี้ไม่มีเสียงพากย์")
    p.need("board")
    if not a.sample:
        p.need("look")
    with p.lock():
        for loc in [a.locale] if a.locale else p.cfg["voice_locales"]:
            done = set()
            for l in b["lines"]:
                if a.lines and l["id"] not in a.lines.split(","):
                    continue
                if a.sample and l["voice_id"] in done:
                    continue
                done.add(l["voice_id"])
                _, say = split_text(l, loc)
                target = p / f"audio/{'samples/' if a.sample else ''}{loc}/{l['voice_id'] if a.sample else l['id']}.wav"
                if a.source:
                    folder = Path(a.source).expanduser().resolve()
                    folder = folder / loc if (folder / loc).is_dir() else folder
                    src = next((q for ext in (".wav", ".mp3", ".m4a") for q in [folder / (l["id"] + ext)] if q.exists()), None)
                    if not src:
                        print(f"  {l['id']} {loc}: ไม่มีไฟล์ใน {folder}")
                        continue
                    side = folder / (l["id"] + ".words.json")
                    store_voice(src, load(side) if side.exists() else [], say, target, {"provider": "import", "source": src.name})
                else:
                    v = voice_of(p, b, l["voice_id"], loc)
                    key = digest(v, say)
                    old = load(target.with_suffix(".json"), {})
                    if target.exists() and (old.get("key") == key or old.get("provider") == "import") and not a.again:
                        print(f"  {l['id']} {loc}: เสียงเดิมใช้ได้")
                        continue
                    with tmpdir() as tmp:
                        words, edges = eleven_speak(say, {**v, "again": a.again}, loc, Path(tmp) / "v.mp3", p / "cache/voices") if v["provider"] == "elevenlabs" else (edge_speak(say, v, Path(tmp) / "v.mp3"), ())
                        store_voice(Path(tmp) / "v.mp3", words, say, target, {**v, "key": key}, edges, float(v.get("tempo", 1)))
                print(f"  {l['id']} {loc}: {load(target.with_suffix('.json'))['seconds']:.2f} วิ  {say}")
            if a.sample:
                continue
            make_cues(p, b, loc)
            for t in fit_report(p, b, loc):
                print("ต้องแก้:", t)
    print(f"เสียงอยู่ที่ {p / ('audio/samples' if a.sample else 'audio')}")


# ---------------------------------------------------------------- subtitles
def subtitle_events(p, b, voice, locale, shots=None):
    """[(from, to, text, y)] in film frames, timed by the voice that is heard."""
    out = []
    for l in b["lines"]:
        if shots and l["shot"] not in shots:
            continue
        parts = chunks(split_text(l, locale)[0])
        f = p / f"audio/{voice}/{l['id']}.json"
        meta = load(f) if voice and f.exists() else {"frames": l["end"] - l["start"], "words": []}
        n, edges = meta["frames"], [round(w[1] * FPS) for w in meta["words"]]
        size, at, cuts = [len(c) for c in parts], 0, [0]
        for s in size[:-1]:
            at += s
            want = round(n * at / sum(size))
            near = [e for e in edges if cuts[-1] + 6 <= e <= n - 6 and abs(e - want) <= 8]
            cuts.append(min(near, key=lambda e: abs(e - want)) if near else max(want, cuts[-1] + 1))
        if len(meta.get("edges", [])) == len(parts):           # the voice told where every part ends
            cuts = [0] + [round(e * FPS) for e in meta["edges"][:-1]]
        cuts.append(n)
        for k, c in enumerate(parts):
            out.append((l["start"] + cuts[k], l["start"] + cuts[k + 1], c, l.get("sub_y", 0.7)))
    return out


def stamp(frame, srt=False):
    ms = round(frame * 1000 / FPS)
    h, m, s, r = ms // 3600000, ms // 60000 % 60, ms // 1000 % 60, ms % 1000
    return f"{h:02d}:{m:02d}:{s:02d},{r:03d}" if srt else f"{h}:{m:02d}:{s:02d}.{r // 10:02d}"


def ass_text(tracks, offset=0):
    """tracks: [(locale, events)], first one on top."""
    head = f"[Script Info]\nScriptType: v4.00+\nPlayResX: {W}\nPlayResY: {H}\nWrapStyle: 2\nScaledBorderAndShadow: yes\nYCbCr Matrix: TV.709\n\n[V4+ Styles]\nFormat: Name, Fontname, Fontsize, PrimaryColour, SecondaryColour, OutlineColour, BackColour, Bold, Italic, Underline, StrikeOut, ScaleX, ScaleY, Spacing, Angle, BorderStyle, Outline, Shadow, Alignment, MarginL, MarginR, MarginV, Encoding\n"
    ev = "\n[Events]\nFormat: Layer, Start, End, Style, Name, MarginL, MarginR, MarginV, Effect, Text\n"
    for k, (loc, events) in enumerate(tracks):
        head += f"Style: {loc},{font_for(loc)},{(98 if len(tracks) == 1 else 74) if k == 0 else 58},&H00FFFFFF,&H00FFFFFF,&H00201A14,&H96000000,-1,0,0,0,100,100,0,0,1,6,2,5,60,60,60,1\n"
        for a, z, text, y in events:
            safe = re.sub(r"\*(.+?)\*", r"{\\c&H4FD6FF&}\1{\\c&HFFFFFF&}", text.replace("\\", "").replace("{", "(").replace("}", ")"))
            ev += f"Dialogue: 0,{stamp(a - offset)},{stamp(z - offset)},{loc},,0,0,0,,{{\\pos({W // 2},{round(H * y) + k * 96})}}{safe}\n"
    return head + ev


def srt_text(events):
    return "\n".join(f"{k}\n{stamp(a, True)} --> {stamp(z, True)}\n{t.replace('*', '')}\n" for k, (a, z, t, _) in enumerate(events, 1))


_fonts = {}


def try_font(family, text):
    """Lets libass draw the text and reads back which font it really took. None when a letter is missing."""
    with tmpdir() as tmp:
        shutil.copytree(SKILL / "assets/fonts", Path(tmp) / "fonts")
        write(Path(tmp) / "t.ass", f"[Script Info]\nPlayResX: 640\nPlayResY: 200\n[V4+ Styles]\nFormat: Name, Fontname, Fontsize, Bold, Alignment, Encoding\nStyle: a,{family},40,-1,5,1\n[Events]\nFormat: Start, End, Style, Text\nDialogue: 0:00:00.00,0:00:01.00,a,{text}\n")
        r = run(["ffmpeg", "-hide_banner", "-nostdin", "-v", "verbose", "-f", "lavfi", "-i", "color=c=black:s=640x200:r=1:d=1", "-vf", "ass=t.ass:fontsdir=fonts", "-frames:v", "1", "-f", "null", "-"], cwd=tmp)
    got = re.findall(r"fontselect: \(([^,]+), \d+, \d+\) -> ([^,\n]+)", r.stderr)
    squash = lambda s: re.sub(r"[^a-z]", "", s.lower())
    ok = r.returncode == 0 and got and all(squash(g[1].split("\\")[-1].split("/")[-1]).startswith(squash(family)) for g in got) and "not found" not in r.stderr
    return got[0][1] if ok else None


def font_for(locale):
    lang = locale[:2]
    if lang not in _fonts:
        text = {"th": "น้ำฝนเกาะกระจก", "en": "Look behind you.", "km": "សូមមើលកញ្ចក់"}[lang]
        _fonts[lang] = next((f for f in FONTS[lang] if try_font(f, text)), None)
    return _fonts[lang] or stop(f"ไม่มีฟอนต์ที่แสดงภาษา{LOCALES[locale]}ได้ ติดตั้งหนึ่งใน: {', '.join(FONTS[lang])}")


# ---------------------------------------------------------------- picture, sound, assembly
def smear(s, half):
    """Whip pans: "blur": [[first frame, last frame, angle, radius at the first, radius at the last], ...], frames of the shot, radius in pixels of a 1080 picture."""
    # shortcut: the whole picture is smeared one way, also what the camera follows; render sub-frames if a followed figure must stay sharp
    out = []
    for a, b, angle, r0, r1 in s.get("blur", []):
        for f in range(a, b + 1):
            r = (r0 + (r1 - r0) * (f - a) / max(1, b - a)) / (2 if half else 1)
            if r >= 1:
                out.append(f"dblur=angle={angle}:radius={r:.1f}:enable='eq(n,{f})'")
    return ",".join(out)


def shot_key(p, s, locale, half):
    """Only what this shot depends on. scene/film_<shot>.cpp belongs to that shot alone, every other scene file to all."""
    ids = {q["id"] for q in p.board["shots"]}
    files = [f for f in p.scene_files() if not (f.stem.startswith("film_") and f.stem[5:] in ids and f.stem[5:] != s["id"])]
    c = cue_file(p, locale)
    mine = [l for l in Path(c).read_text(encoding="utf-8").splitlines() if l.split("\t")[0] == s["id"]] if c else []
    return digest(p.engine_id, half, s["id"], s["end"] - s["start"], bool(s.get("mirror")), mine, COMPOSITE, *([s["blur"]] if s.get("blur") else []), *[x for f in files for x in (f.name, f)])


def render_shot(p, s, locale, half):
    target = p / f"cache/shots/{s['id']}_{shot_key(p, s, locale, half)}{'_half' if half else ''}.mp4"
    n = s["end"] - s["start"]
    if target.exists():
        return target
    with tmpdir() as tmp:
        for name, mode in passes(s.get("mirror")):
            short(p.engine, ["shot", p.scene, s["id"]] + (["--half"] if half else []), {"VIRAL_PASS": mode, "VIRAL_CUES": cue_file(p, locale)})
            made = next((p / "scene/out/film" / ("shots_preview" if half else "shots")).glob(f"[0-9][0-9]_{s['id']}.mp4"))
            shutil.move(str(made), str(Path(tmp) / f"{name}.mp4"))
        out = Path(tmp) / "main.mp4"
        if s.get("mirror"):
            out = Path(tmp) / "out.mp4"
            ff(["-i", "main.mp4", "-i", "main.mp4", "-i", "reflect.mp4", "-i", "matte.mp4", "-filter_complex", COMPOSITE + ",scale=out_color_matrix=bt709:out_range=tv,format=yuv420p", "-c:v", "libx264", "-crf", "14", "-preset", "slow", "-r", str(FPS), "-colorspace", "bt709", "-color_primaries", "bt709", "-color_trc", "bt709", "out.mp4"], cwd=tmp)
        if smear(s, half):
            ff(["-i", out.name, "-vf", smear(s, half) + ",format=yuv420p", "-c:v", "libx264", "-crf", "14", "-preset", "slow", "-r", str(FPS), "-colorspace", "bt709", "-color_primaries", "bt709", "-color_trc", "bt709", "smear.mp4"], cwd=tmp)
            out = Path(tmp) / "smear.mp4"
        got = int(probe(out, True)["v"]["nb_read_frames"])
        if got != n:
            stop(f"ช็อต {s['id']} ได้ {got} เฟรม แต่บอร์ดกำหนด {n}")
        place(out, target)
    print(f"  เรนเดอร์ {s['id']} {locale or ''} ({n} เฟรม)", flush=True)
    return target


SYNTH = {  # made on the spot, so nobody else holds rights in them. {d} = seconds
    "rain": "anoisesrc=d={d}:c=pink:r=48000:a=0.35,highpass=f=500,lowpass=f=6500", "hum": "aevalsrc='0.18*sin(2*PI*62*t)+0.08*sin(2*PI*124*t)':d={d}:s=48000,lowpass=f=300",
    "thump": "aevalsrc='0.9*exp(-14*t)*sin(2*PI*(70+60*exp(-20*t))*t)':d={d}:s=48000", "ding": "aevalsrc='0.5*exp(-5*t)*(sin(2*PI*1318*t)+0.5*sin(2*PI*2637*t))':d={d}:s=48000",
    "click": "aevalsrc='0.8*exp(-120*t)*sin(2*PI*1900*t)':d={d}:s=48000", "creak": "aevalsrc='0.35*sin(PI*t/{d})*sin(2*PI*(240+40*sin(9*t))*t)*(0.5+0.5*sin(2*PI*23*t))':d={d}:s=48000",
    "whoosh": "anoisesrc=d={d}:c=brown:r=48000:a=0.8,highpass=f=200,volume='pow(sin(PI*t/{d}),2)':eval=frame", "scrape": "anoisesrc=d={d}:c=white:r=48000:a=0.25,highpass=f=2500,tremolo=f=9:d=0.8",
    "whistle": "aevalsrc='min(1,t*14)*min(1,({d}-t)*7)*(0.16*sin(2*PI*622*t+0.6*sin(34*t))+0.14*sin(2*PI*740*t+0.6*sin(34*t))+0.12*sin(2*PI*932*t+0.7*sin(34*t))+0.05*(random(0)*2-1))':d={d}:s=48000",
    "chuff": "aevalsrc='(random(0)*2-1)*(0.75+0.25*lt(mod(t,0.9),0.225))*min(1,mod(t,0.225)*90)*exp(-13*mod(t,0.225))':d={d}:s=48000,highpass=f=110,lowpass=f=1700,lowpass=f=2600",
    "clack": "aevalsrc='0.5*(exp(-55*mod(t,0.8))+0.8*gte(mod(t,0.8),0.11)*exp(-55*mod(t+0.69,0.8)))*(sin(2*PI*210*t)+0.5*sin(2*PI*1130*t))':d={d}:s=48000",
    "steam": "anoisesrc=d={d}:c=white:r=48000:a=0.5,highpass=f=1500,lowpass=f=9000,afade=t=in:d=0.04,afade=t=out:st=0:d={d}:curve=exp",
    "rustle": "aevalsrc='(random(0)*2-1)*0.6*(0.35+0.65*pow(abs(sin(17*t)*sin(7.3*t+1)),2))':d={d}:s=48000,highpass=f=1900,lowpass=f=9500",
    "birds": "aevalsrc='0.3*gt(sin(1.7*t+0.6),0.1)*exp(-11*mod(t,0.31))*sin(2*PI*3300*t+14*sin(2*PI*13*t))+0.16*gt(sin(1.1*t+3.4),0.35)*exp(-7*mod(t,0.47))*sin(2*PI*2450*t+20*sin(2*PI*8*t))':d={d}:s=48000",
    "bell": "aevalsrc='0.4*exp(-6*mod(t,0.42))*(sin(2*PI*880*t)+0.6*sin(2*PI*1432*t)+0.35*sin(2*PI*2349*t))':d={d}:s=48000",
    "pop": "aevalsrc='0.8*min(1,t*400)*exp(-22*t)*sin(2*PI*(320*t+2600*t*t))':d={d}:s=48000", "boing": "aevalsrc='0.6*exp(-5*t)*sin(2*PI*190*t+9*exp(-3*t)*sin(2*PI*11*t))':d={d}:s=48000"}
# own tunes, eight bars that loop. chords: root and triad kind per bar; tune: (beat, length, semitones above the key)
MOODS = {
    "playful": dict(bpm=116, key=60, lead="reed", chords=[(0, "M"), (0, "M"), (5, "M"), (0, "M"), (9, "m"), (2, "m"), (7, "M"), (0, "M")],
                    tune=[(0, .5, 7), (1, .5, 4), (2, .5, 9), (2.5, .5, 7), (3.5, .5, 4), (5, .5, 0), (5.5, .5, 2), (6, 1, 4), (8, .5, 9), (9, .5, 5), (10, .5, 12), (10.5, .5, 9), (12, 1.5, 7), (15, .5, 6), (16, .5, 9), (17, .5, 12), (18, .5, 11), (18.5, .5, 9), (20, .5, 5), (21, .5, 9), (22, 1, 2), (24, .5, 7), (24.5, .5, 9), (25, .5, 11), (26, 1, 14), (28, .5, 12), (29, .5, 7), (30, 1, 12)]),
    "tense": dict(bpm=92, key=57, lead="pluck", chords=[(0, "m"), (0, "m"), (8, "M"), (7, "M")] * 2,
                  tune=[(0, .5, 12), (1.5, .5, 11), (3, .5, 12), (6, .5, 15), (8, 1, 12), (11, .5, 8), (12, 1, 11), (15, .5, 7), (16, .5, 12), (17.5, .5, 11), (19, .5, 12), (22, .5, 19), (24, 1, 15), (27, .5, 12), (28, 2, 11)]),
    "warm": dict(bpm=78, key=65, lead="reed", chords=[(0, "M"), (9, "m"), (5, "M"), (7, "M"), (0, "M"), (4, "m"), (5, "M"), (0, "M")],
                 tune=[(0, 2, 7), (2, 1, 9), (3, 1, 7), (4, 3, 4), (8, 2, 9), (10, 1, 12), (11, 1, 9), (12, 3, 7), (16, 2, 12), (18, 1, 11), (19, 1, 12), (20, 3, 11), (24, 2, 9), (26, 2, 5), (28, 3, 7)])}
TONES = {"bass": (1, .5, .18, .05), "pluck": (1, .55, .3, .16, .08), "reed": (1, .06, .42, .05, .2, .03, .08)}      # strength of each overtone


def tone(midi, seconds, kind, rate=48000):
    f, parts = 440 * 2 ** ((midi - 69) / 12), TONES[kind]
    out, held = [], kind == "reed"
    for i in range(int(rate * (seconds + (0.06 if held else 0.35)))):
        t = i / rate
        env = min(1, t * 30) * min(1, max(0, seconds + 0.06 - t) * 18) if held else min(1, t * 350) * math.exp(-t * (5 if kind == "bass" else 8.5)) * min(1, (seconds + 0.35 - t) * 40)
        w = 2 * math.pi * f * t + (0.09 * math.sin(33 * t) if held else 0)
        out.append(env * sum(a * math.sin(w * (n + 1)) * (1 if held else math.exp(-t * 5 * n)) for n, a in enumerate(parts)))
    return out


def music(p, mood):
    """Eight bars that loop without a seam: what rings over the end goes on at the start. Made once per project."""
    if mood not in MOODS:
        stop(f"ไม่รู้จักดนตรี {mood} มี: {', '.join(MOODS)}")
    m, rate = MOODS[mood], 48000
    target = p / f"cache/music/{mood}_{digest(json.dumps([m, TONES]))}.wav"
    if target.exists():
        return target
    beat = 60 / m["bpm"]
    size = round(32 * beat * rate)
    mix, made = [0.0] * size, {}
    notes = [(b, d * beat, m["key"] + n + (12 if m["lead"] == "reed" and m["key"] < 62 else 0), m["lead"], 0.2 if m["lead"] == "reed" else 0.34) for b, d, n in m["tune"]]
    for bar, (root, kind) in enumerate(m["chords"]):
        low = m["key"] - 24 + root
        notes += [(bar * 4, beat, low, "bass", 0.5), (bar * 4 + 2, beat, low + (7 if root < 7 else -5), "bass", 0.42)]
        for off in (1, 3) if mood != "warm" else (0, 1, 2, 3):
            notes += [(bar * 4 + off, 0.18, m["key"] + (root + n) % 12, "pluck", 0.15) for n in (0, 4 if kind == "M" else 3, 7)]
    for at, d, midi, kind, k in notes:
        if (midi, d, kind) not in made:
            made[midi, d, kind] = tone(midi, d, kind)
        start = round(at * beat * rate)
        for i, v in enumerate(made[midi, d, kind]):
            mix[(start + i) % size] += k * v
    top = max(map(abs, mix))
    target.parent.mkdir(parents=True, exist_ok=True)
    with tmpdir() as tmp:
        with wave.open(str(Path(tmp) / "m.wav"), "wb") as w:
            w.setparams((1, 2, rate, 0, "NONE", "NONE"))
            w.writeframes(array("h", (round(v / top * 26000) for v in mix)).tobytes())
        place(Path(tmp) / "m.wav", target)
    return target


def mix_audio(p, b, locale, spans, target):
    """spans: [(film start, film end, place in this cut)]. Voice over effects over music, exactly as long as the picture. Music gives way while somebody speaks."""
    total = sum(z - a for a, z, _ in spans)
    args, labels, f, tunes = [], [], [], []

    def add(src, at, gain, trim=None, skip=0, fade=0, more=""):
        k = len(labels) + len(tunes)
        args.extend(src)
        f.append(f"[{k}:a]aresample=48000,aformat=channel_layouts=stereo{f',atrim=start={skip:.6f}:end={skip + trim:.6f},asetpts=PTS-STARTPTS' if trim else ''}{f',afade=t=in:d=0.01,afade=t=out:st={trim - fade:.4f}:d={fade:.4f}' if fade else ''}{more},volume={gain}dB,adelay={round(at * 48000 / FPS)}S:all=1[a{k}]")
        (tunes if more else labels).append(f"[a{k}]")
    voices = 0
    for a, z, at in spans:
        for l in b["lines"]:
            w = p / f"audio/{locale}/{l['id']}.wav"
            if locale and a <= l["start"] < z:
                if not w.exists():
                    stop(f"ไม่มีเสียง {l['id']} {locale} รัน viral.py voices ก่อน")
                add(["-i", w], at + l["start"] - a, 0)
                voices += 1
    whole = []                                              # shots that follow each other are one stretch: a sound runs on over the cut
    for a, z, at in spans:
        if whole and whole[-1][1] == a:
            whole[-1][1] = z
        else:
            whole.append([a, z, at])
    speech = "".join(labels)
    for a, z, at in whole:
        for s in b.get("sfx", []):
            end = s["at"] + round(s.get("seconds", 0.6) * FPS)
            if s["at"] < z and end > a:
                begin, stop_at = max(a, s["at"]), min(z, end)
                d, skip = (stop_at - begin) / FPS, (begin - s["at"]) / FPS
                if s.get("music"):
                    add(["-stream_loop", "-1", "-i", music(p, s["music"])], at + begin - a, s.get("gain", -17), d, skip, min(1.2, d / 3), ",aecho=0.8:0.5:43|71:0.18|0.12")
                    continue
                src = ["-i", p / s["file"]] if s.get("file") else ["-f", "lavfi", "-i", SYNTH.get(s.get("synth"), "").format(d=f"{d + skip:.4f}") or stop(f"ไม่รู้จักเสียง {s.get('synth')} มี: {', '.join(SYNTH)}")]
                if s.get("file") and not (p / s["file"]).exists():
                    stop(f"ไม่พบไฟล์เสียงประกอบ {s['file']}")
                add(src, at + begin - a, s.get("gain", -14), d, skip, min(0.08, d / 4))
    if tunes:
        n = len(tunes)
        f.append(f"{''.join(tunes)}amix=inputs={n}:normalize=0:dropout_transition=0[m0]")
        if voices:
            f.append(f"{speech}amix=inputs={voices}:normalize=0:dropout_transition=0,asplit[v0][v1];[v1]apad[v2];[m0][v2]sidechaincompress=threshold=0.02:ratio=4:attack=40:release=450[m1]")
        labels = [*(["[v0]", "[m1]"] if voices else ["[m0]"]), *labels[voices:]]
    if not labels:
        args, f, labels = ["-f", "lavfi", "-i", "anullsrc=r=48000:cl=stereo"], ["[0:a]anull[a0]"], ["[a0]"]
    level = ",loudnorm=I=-15:TP=-1.5:LRA=11,aresample=48000" if voices else ""
    ff([*args, "-filter_complex", ";".join(f) + f";{''.join(labels)}amix=inputs={len(labels)}:normalize=0:dropout_transition=0{level},apad,atrim=end_sample={total * 1600}[o]", "-map", "[o]", "-c:a", "pcm_s16le", target])


def assemble(p, b, pair, shots, half, folder, name, crf):
    """Joins the shots, lays sound and subtitles over them, writes one finished file."""
    files, spans, at = [], [], 0
    for s in shots:
        files.append(render_shot(p, s, pair["voice"], half))
        spans.append((s["start"], s["end"], at))
        at += s["end"] - s["start"]
    ids, whole = {s["id"] for s in shots}, len(shots) == len(b["shots"])
    mode, tracks = p.cfg["subtitles"]["subtitle_mode"], []
    for loc in pair["subs"]:
        events = subtitle_events(p, b, pair["voice"], loc, ids)
        shift = [(a + d, z + d, t, y) for a, z, t, y in events for q0, q1, d0 in spans if q0 <= a < q1 for d in [d0 - q0]]
        tracks.append((loc, shift))
    folder.mkdir(parents=True, exist_ok=True)
    with tmpdir() as tmp:
        tmp = Path(tmp)
        for k, f in enumerate(files):
            shutil.copyfile(f, tmp / f"{k:03d}.mp4")
        write(tmp / "list.txt", "".join(f"file '{k:03d}.mp4'\n" for k in range(len(files))))
        mix_audio(p, b, pair["voice"], spans, tmp / "mix.wav")
        vf = []
        if tracks:
            write(tmp / "s.ass", ass_text(tracks))
            if mode in ("burn", "both"):
                shutil.copytree(SKILL / "assets/fonts", tmp / "fonts")
                vf = ["-vf", "ass=s.ass:fontsdir=fonts"]
        ff(["-f", "concat", "-i", "list.txt", "-i", "mix.wav", "-map", "0:v", "-map", "1:a", *vf, "-fps_mode", "cfr", "-r", str(FPS), "-frames:v", str(at), "-c:v", "libx264", "-crf", str(crf), "-preset", "medium", "-pix_fmt", "yuv420p", "-colorspace", "bt709", "-color_primaries", "bt709", "-color_trc", "bt709", "-c:a", "aac", "-b:a", "192k", "-ar", "48000", "-t", f"{at / FPS:.6f}", "-movflags", "+faststart", "out.mp4"], cwd=tmp)
        place(tmp / "out.mp4", folder / f"{name}.mp4")
        if tracks and whole:
            write(p / f"subs/{name}.ass", ass_text(tracks))
            for loc, ev in tracks:
                write(p / f"subs/{name}.{loc}.srt", srt_text(ev))
                if mode in ("file", "both"):
                    write(folder / f"{name}.{loc}.srt", srt_text(ev))
            if mode in ("file", "both"):
                write(folder / f"{name}.ass", ass_text(tracks))
    return folder / f"{name}.mp4"


def ready(p):
    b = p.board
    err, _ = check_board(b, p.cfg)
    if err:
        stop("สตอรี่บอร์ดยังไม่ผ่าน:\n- " + "\n- ".join(err))
    for loc in p.cfg["voice_locales"]:
        late = fit_report(p, b, loc)
        if late:
            stop("เสียงยังไม่พร้อม:\n- " + "\n- ".join(late))
        make_cues(p, b, loc)
    write_timing(p, b)
    return b


def cmd_stills(a):
    p = Project(a.project, a.engine)
    with p.lock():
        b = p.board
        write_timing(p, b)
        if a.times == "cast":                              # turnaround and feelings of every character, one sheet each
            for c in b["characters"]:
                n = c["body_id"]
                short(p.engine, ["stills", p / "scene/cast.cpp", ",".join(f"{n}:{t}.5" for t in range(9))])
                sheet([p / f"scene/out/cast/stills/{n}_{t}.5.png" for t in range(9)], p / f"cast/{n}.jpg", 3, 320)
                print(p / f"cast/{n}.jpg")
            return
        want = [(x.split(":")[0].strip(), float(x.split(":")[1])) for x in a.times.split(",")]
        for s, _ in want:
            if s not in {q["id"] for q in b["shots"]}:
                stop(f"ไม่มีช็อต {s}")
        made = take_stills(p, b, want, p / "stills", a.locale or (p.cfg["voice_locales"] or [None])[0], a.full)
        if len(made) > 1:
            sheet(made, p / "stills/sheet.jpg", 5, 320)
            made.append(p / "stills/sheet.jpg")
    print("\n".join(map(str, made)))


def cmd_sample(a):
    p = Project(a.project, a.engine)
    p.need("look")
    with p.lock():
        b = ready(p)
        ids = a.shots.split(",")
        shots = [s for s in b["shots"] if s["id"] in ids]
        if len(shots) != len(set(ids)):
            stop(f"ไม่พบบางช็อตใน {a.shots}")
        n = 1 + max([int(m.group(1)) for f in (p / "previews").glob("sample_v*") for m in [re.match(r"sample_v(\d+)", f.name)] if m], default=0)
        sec = sum(s["end"] - s["start"] for s in shots) / FPS
        print(f"ตัวอย่าง v{n} ยาว {sec:g} วินาที" + ("" if 8 <= sec <= 12 else " (แนะนำ 8–12)"))
        for pair in p.cfg["output_pairs"]:
            print(" ", assemble(p, b, pair, shots, True, p / "previews", f"sample_v{n}_{pair_name(p.cfg, pair)}", 18))


def cmd_preview(a):
    p = Project(a.project, a.engine)
    p.need("sample")
    with p.lock():
        b = ready(p)
        before = p.inputs()
        n = max(p.versions(), default=0) + 1
        folder = p / f"previews/v{n}"
        files = [assemble(p, b, pair, b["shots"], True, folder, pair_name(p.cfg, pair), 18) for pair in p.cfg["output_pairs"]]
        if p.inputs() != before:
            stop("ไฟล์งานถูกแก้ระหว่างเรนเดอร์ รันพรีวิวใหม่")
        dump(folder / "manifest.json", {"version": n, "made": now(), "inputs": before, "files": {f.name: digest(f) for f in files}})
        reports = [quality(p, b, f, 540, 960) for f in files]
    print(f"\nพรีวิว v{n} (540×960 30 fps):\n  " + "\n  ".join(map(str, files)))
    print("ควรดูที่เวลา: " + ", ".join(f"{timecode(s['start'])} {s['id']}" for s in b["shots"] if s.get("mirror") or any(l["shot"] == s["id"] and l.get("body") for l in b["lines"])))
    print_problems(reports)
    print(f'รอผู้ใช้ดูให้จบแล้วตอบ เช่น "ผ่านพรีวิว v{n} เรนเดอร์จริง"')


def cmd_approve(a):
    p = Project(a.project)
    said = (a.said or "").strip()
    if not said:
        stop("ต้องใส่คำพูดของผู้ใช้ใน --said การอนุมัติเป็นของผู้ใช้เท่านั้น")
    with p.lock():
        rec = {"stage": a.stage, "at": now(), "said": said}
        order = list(STAGES)
        if order.index(a.stage):
            p.need(order[order.index(a.stage) - 1])
        if a.stage == "preview":
            have = p.versions()
            if a.version not in have:
                stop(f"ระบุรุ่นที่ผู้ใช้ดู: --version {' หรือ '.join(map(str, have)) or '(ยังไม่มีพรีวิว)'}")
            m = load(p / f"previews/v{a.version}/manifest.json")
            for f, h in m["files"].items():
                q = p / f"previews/v{a.version}/{f}"
                if not q.exists() or digest(q) != h:
                    stop(f"ไฟล์พรีวิว {f} ถูกเปลี่ยนหรือหายไป ทำพรีวิวใหม่")
            if m["inputs"]["all"] != p.inputs()["all"]:
                stop(f"งานเปลี่ยนไปหลังพรีวิว v{a.version} ทำพรีวิวใหม่ให้ผู้ใช้ดูก่อน")
            rec.update(version=a.version, inputs=m["inputs"])
        elif a.stage == "board":
            err, _ = check_board(p.board, p.cfg)
            if err:
                stop("สตอรี่บอร์ดยังไม่ผ่าน:\n- " + "\n- ".join(err))
            rec["hash"] = digest(p / "story/storyboard.json")
        d = p.approvals
        d["stages"][a.stage] = rec
        d["history"].append(rec)
        dump(p / "approvals.json", d)
    print(f"บันทึกแล้ว: ผ่านขั้น {STAGES[a.stage]}" + (f" v{a.version}" if a.stage == "preview" else ""))


def changed(old, new):
    names = {"picture": "ภาพหรือปาก", "audio": "เสียง", "subs": "ซับ"}
    return [t for k, t in names.items() if old.get(k) != new[k]]


def cmd_render(a):
    p = Project(a.project, a.engine)
    p.need("preview")
    with p.lock():
        b, ok = ready(p), p.approvals["stages"]["preview"]
        diff = changed(ok["inputs"], p.inputs())
        if diff:
            stop(f"{' และ '.join(diff)}เปลี่ยนไปหลังผู้ใช้ผ่านพรีวิว v{ok['version']} ทำพรีวิวใหม่ให้ผู้ใช้ดูก่อน")
        files = [assemble(p, b, pair, b["shots"], False, p / "final", pair_name(p.cfg, pair), 16) for pair in p.cfg["output_pairs"]]
        dump(p / "final/manifest.json", {"made": now(), "preview": ok["version"], "inputs": p.inputs(), "files": {f.name: digest(f) for f in files}})
        reports = [quality(p, b, f, W, H) for f in files]
    print("ไฟล์จริง:\n  " + "\n  ".join(map(str, files)))
    print_problems(reports)


# ---------------------------------------------------------------- quality
def quality(p, b, f, w, h):
    """Measures the finished file. What a machine cannot see goes on a sheet: first, middle and last frame of every shot."""
    q, bad, total = probe(f, True), [], b["shots"][-1]["end"]
    v, s = q["v"], q["a"]
    checks = {"เฟรม": (int(v["nb_read_frames"]), total), "fps": (v["r_frame_rate"], f"{FPS}/1"), "fps เฉลี่ย": (v["avg_frame_rate"], f"{FPS}/1"), "ขนาด": (f"{v['width']}x{v['height']}", f"{w}x{h}"), "codec": (v["codec_name"], "h264"), "pix_fmt": (v["pix_fmt"], "yuv420p"), "เสียง": (s and s["codec_name"], "aac"), "Hz": (s and s["sample_rate"], "48000")}
    bad += [f"{k}: ได้ {got} ต้องเป็น {want}" for k, (got, want) in checks.items() if got != want]
    for k, d in (("ภาพ", float(v["duration"])), ("เสียง", float(s["duration"]) if s else 0)):
        if abs(d - total / FPS) > 1 / FPS + 1e-6:
            bad.append(f"ความยาว{k} {d:.3f} วินาที คลาดเกินหนึ่งเฟรมจาก {total / FPS:.3f}")
    with open(f, "rb") as fh:
        head = fh.read(1 << 20)
    if 0 <= head.find(b"mdat") < (head.find(b"moov") if b"moov" in head else 1 << 30):
        bad.append("ไม่ได้เป็น faststart")
    log = run(["ffmpeg", "-hide_banner", "-nostdin", "-i", f, "-vf", "blackdetect=d=0.1:pix_th=0.06:pic_th=0.985", "-af", "silencedetect=n=-50dB:d=2,ebur128=peak=true", "-f", "null", "-"]).stderr
    dark = [(s["start"], s["end"]) for s in b["shots"] if s.get("dark")]
    for a, z in re.findall(r"black_start:([\d.]+) black_end:([\d.]+)", log):
        a, z = round(float(a) * FPS), round(float(z) * FPS)
        if not any(x - 1 <= a and z <= y + 1 for x, y in dark):
            bad.append(f"เฟรมดำที่ไม่ได้ตั้งใจ {timecode(a)}–{timecode(z)}")
    loud, peak = re.findall(r"I:\s+(-?[\d.]+|-inf|nan) LUFS", log), re.findall(r"Peak:\s+(-?[\d.]+|-inf) dBFS", log)
    if peak and float(peak[-1]) > -0.5:
        bad.append(f"เสียงใกล้แตก peak {peak[-1]} dBFS")
    sync, voice = [], next((x["voice"] for x in p.cfg["output_pairs"] if pair_name(p.cfg, x) == f.stem), None)
    for l in b["lines"] if voice else []:
        wav = p / f"audio/{voice}/{l['id']}.wav"
        mine = [c for c in load(p / f"mouth/{voice}.json", []) if c["line_id"] == l["id"] and c["viseme"] != "REST"]
        if l.get("body") and mine:
            a, z, _ = voiced(loudness(wav))
            off = (mine[0]["start_frame"] - l["start"] - a, mine[-1]["end_frame"] - l["start"] - z)
            sync.append({"line": l["id"], "open_off": off[0], "close_off": off[1], "confidence": mine[0]["confidence"]})
            if max(map(abs, off)) > 2:
                bad.append(f"ปาก {l['id']} เปิดคลาด {off[0]} ปิดคลาด {off[1]} เฟรม")
    marks = [t for s in b["shots"] for t in (s["start"], (s["start"] + s["end"]) // 2, s["end"] - 1)]
    out = p / f"qc/{f.parent.name}_{f.stem}"
    with tmpdir() as tmp:
        ff(["-i", f, "-vf", "select='" + "+".join(f"eq(n\\,{t})" for t in sorted(set(marks))) + "'", "-fps_mode", "passthrough", "%04d.png"], cwd=tmp)
        sheet(sorted(Path(tmp).glob("*.png")), out.with_name(out.name + "_sheet.jpg"), 9, 180)
    rep = {"file": f.relative_to(p.dir).as_posix(), "at": now(), "problems": bad, "frames": checks["เฟรม"][0], "seconds": [float(v["duration"]), float(s["duration"]) if s else 0], "loudness_lufs": loud[-1] if loud else None, "peak_dbfs": peak[-1] if peak else None, "long_silences": re.findall(r"silence_start: ([\d.]+)", log), "lip_edges": sync, "sheet": out.name + "_sheet.jpg", "look_at": "ตัวละครทะลุ เท้าลอย เงากระโดด ซับบังปาก"}
    dump(out.with_name(out.name + ".json"), rep)
    return rep


def print_problems(reports):
    for r in reports:
        print(f"ตรวจ {r['file']}: " + ("ผ่านทุกค่าที่เครื่องวัดได้" if not r["problems"] else "\n  - " + "\n  - ".join(r["problems"])) + f"\n  แผ่นตรวจด้วยตา: qc/{r['sheet']}")


def cmd_qc(a):
    p = Project(a.project)
    final = sorted((p / "final").glob("*.mp4"))
    v = p.versions()
    files, size = (final, (W, H)) if final and not a.preview else (sorted((p / f"previews/v{v[-1]}").glob("*.mp4")) if v else [], (540, 960))
    if not files:
        stop("ยังไม่มีไฟล์ให้ตรวจ")
    reports = [quality(p, p.board, f, *size) for f in files]
    print_problems(reports)
    if any(r["problems"] for r in reports):
        sys.exit(1)


def cmd_status(a):
    p = Project(a.project, a.engine)
    ap, v = p.approvals["stages"], p.versions()
    print(f"{p.cfg['title']} · {p.cfg['total_frames']} เฟรม · เสียง {', '.join(p.cfg['voice_locales']) or 'ไม่มี'} · ซับ {', '.join(p.cfg['subtitles']['subtitle_locales']) or 'ไม่มี'}")
    for k, t in STAGES.items():
        r, note = ap.get(k), ""
        if k == "board" and r and r["hash"] != digest(p / "story/storyboard.json"):
            note = " (บอร์ดแก้หลังผ่านแล้ว)"
        if k == "preview" and r:
            diff = changed(r["inputs"], p.inputs())
            note = f" v{r['version']}" + (f" ใช้ไม่ได้แล้ว: {', '.join(diff)}เปลี่ยน" if diff else "")
        print(f"  {'ผ่าน' if r else 'รอ  '}  {t}{note}" + (f"  “{r['said']}”" if r else ""))
    nxt = next((k for k in STAGES if k not in ap), None)
    if nxt is None and changed(ap["preview"]["inputs"], p.inputs()):
        nxt = "preview"
    guide = {"story": "ส่ง story/outline.md ให้ผู้ใช้ดู", "board": "viral.py storyboard แล้วส่ง board.html", "look": "viral.py stills กับ voices --sample แล้วส่งหน้าตาและเสียง", "sample": "viral.py voices แล้ว viral.py sample", "preview": f"viral.py preview (ล่าสุด v{v[-1] if v else 0})"}
    done = load(p / "final/manifest.json", {}).get("inputs", {}).get("all") == p.inputs()["all"] if nxt is None else False
    print("ต่อไป:", guide[nxt] if nxt else "ส่งงานได้แล้ว อยู่ใน final/" if done else "viral.py render")


def cmd_package(a):
    p = Project(a.project)
    out = Path(a.out).expanduser().resolve() if a.out else p.dir.with_name(p.dir.name + ".zip")
    with p.lock(), tmpdir() as tmp:
        z = Path(tmp) / "p.zip"
        with zipfile.ZipFile(z, "w", zipfile.ZIP_DEFLATED) as f:
            for x in sorted(p.dir.rglob("*")):
                r = x.relative_to(p.dir)
                if x.is_file() and x != out and r.parts[0] != "cache" and r.parts[:2] != ("scene", "out") and x.name != ".lock" and not x.name.startswith((".env", ".git")):
                    f.write(x, (Path(p.dir.name) / r).as_posix())
        place(z, out)
    print(out)


# ---------------------------------------------------------------- doctor
def cmd_doctor(a):
    ok = True

    def line(good, name, text, need=True):
        nonlocal ok
        ok = ok and (good or not need)
        print(f"  {'พร้อม ' if good else 'ขาด  ' if need else 'ไม่มี '} {name:<16} {text}")
    print(f"Cartoon Short Viral {VERSION} · Python {sys.version.split()[0]}")
    line(sys.version_info >= (3, 9), "Python", "3.9 ขึ้นไป")
    try:
        eng = find_engine(a.engine)
        line(True, "เอนจิน", str(eng))
    except Stop as e:
        eng = None
        line(False, "เอนจิน", str(e))
    have = shutil.which("ffmpeg") and shutil.which("ffprobe")
    line(bool(have), "FFmpeg", "ffmpeg และ ffprobe" if have else "Windows: winget install -e --id Gyan.FFmpeg · macOS: brew install ffmpeg · Linux: sudo apt install ffmpeg")
    if have:
        line("libx264" in run(["ffmpeg", "-hide_banner", "-encoders"]).stdout, "libx264", "เข้ารหัส H.264")
        line(bool(re.search(r"\bass\b", run(["ffmpeg", "-hide_banner", "-filters"]).stdout)), "libass", "ซับที่จัดรูปอักษรซับซ้อน")
        for loc in ("th-TH", "en-US", "km-KH"):
            try:
                line(True, f"ฟอนต์{LOCALES[loc]}", font_for(loc))
            except Stop as e:
                line(False, f"ฟอนต์{LOCALES[loc]}", str(e), need=False)
    try:
        import edge_tts
        line(True, "edge-tts", getattr(edge_tts, "__version__", "") + " (ต้องต่ออินเทอร์เน็ต ส่งบทไปที่บริการของ Microsoft)", need=False)
    except ImportError:
        line(False, "edge-tts", "python -m pip install edge-tts หรือนำเข้าไฟล์เสียงเองด้วย voices --import", need=False)
    blender = shutil.which("blender") or next((str(q) for q in sorted(Path(os.environ.get("ProgramFiles", "/none")).glob("Blender Foundation/*/blender.exe"))[::-1]), None) or next((q for q in ["/Applications/Blender.app/Contents/MacOS/Blender"] if Path(q).exists()), None)
    line(bool(blender), "Blender", blender or "ไม่จำเป็น เส้นทาง C++ ทำงานได้เอง", need=False)
    if eng and have:
        r = run([sys.executable, eng / "scripts/short.py", "check"], env={**os.environ, "PYTHONUTF8": "1"})
        print("".join("    " + l.strip() + "\n" for l in r.stdout.splitlines() if re.match(r"\s+(OK|MISSING)", l)), end="")
        ok = ok and r.returncode == 0
        if r.returncode == 0 and not a.quick:
            with tmpdir() as tmp:
                try:
                    for n in ("film.cpp",):
                        shutil.copyfile(SKILL / "templates" / n, Path(tmp) / n)
                    shutil.copyfile(SKILL / "kit/viral.h", Path(tmp) / "viral.h")
                    print("    กำลังสร้างเฟรมทดสอบจริง ครั้งแรกใช้เวลา 1–2 นาที", flush=True)
                    short(eng, ["stills", Path(tmp) / "film.cpp", "hook:0.5"])
                    pic = Path(tmp) / "out/film/stills/hook_0.5.png"
                    line(pic.exists() and pic.stat().st_size > 20000, "เรนเดอร์จริง", f"540×960 {pic.stat().st_size // 1024} KB")
                except Stop as e:
                    line(False, "เรนเดอร์จริง", str(e))
    print("\nพร้อมใช้งาน" if ok else "\nติดตั้งสิ่งที่ขาดแล้วรัน doctor อีกครั้ง")
    sys.exit(0 if ok else 1)


def main():
    for s in (sys.stdout, sys.stderr):
        s.reconfigure(encoding="utf-8", errors="replace")
    if WINDOWS:                                          # programs from winget are found before a new terminal is opened
        base = Path(os.environ.get("LOCALAPPDATA", "")) / "Microsoft/WinGet"
        os.environ["PATH"] += "".join(os.pathsep + str(d) for d in [base / "Links", *base.glob("Packages/*FFmpeg*/*/bin"), *base.glob("Packages/*LLVM-MinGW*/*/bin")] if d.is_dir())
    ap = argparse.ArgumentParser(prog="viral.py", description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--version", action="version", version=VERSION)
    sub = ap.add_subparsers(dest="cmd", metavar="command", required=True)

    def add(name, fn, text, project=True):
        q = sub.add_parser(name, help=text, description=text)
        q.set_defaults(fn=fn)
        if project:
            q.add_argument("project", help="โฟลเดอร์ที่มี project.json")
        q.add_argument("--engine", help="โฟลเดอร์ cartoon-shorts")
        return q

    def langs(q):
        q.add_argument("--voices"); q.add_argument("--subs"); q.add_argument("--no-subs", action="store_true"); q.add_argument("--sub-mode", choices=["burn", "file", "both"]); q.add_argument("--pairs")
    q = add("doctor", cmd_doctor, "ตรวจเครื่องและสร้างเฟรมทดสอบจริง", False); q.add_argument("--quick", action="store_true")
    q = add("engine", cmd_engine, "นำเข้าหรือดูเอนจิน cartoon-shorts", False); q.add_argument("--import", dest="source")
    q = add("init", cmd_init, "เริ่มโปรเจกต์", False); q.add_argument("folder"); q.add_argument("--id"); q.add_argument("--title"); q.add_argument("--seconds", type=float, default=90); q.add_argument("--mode", choices=["knowledge", "twist", "mixed"], default="mixed"); langs(q)
    langs(add("set", cmd_set, "แก้ภาษาเสียงและซับ"))
    q = add("storyboard", cmd_storyboard, "ตรวจบอร์ดและสร้างภาพร่าง"); q.add_argument("--check", action="store_true", help="ตรวจข้อมูลอย่างเดียว"); q.add_argument("--shots", help="วาดใหม่เฉพาะช็อตเหล่านี้")
    q = add("voices", cmd_voices, "สร้างหรือนำเข้าเสียงรายประโยค"); q.add_argument("--sample", action="store_true"); q.add_argument("--locale"); q.add_argument("--lines"); q.add_argument("--import", dest="source"); q.add_argument("--again", action="store_true")
    q = add("stills", cmd_stills, "ภาพนิ่ง เช่น s01:0.5,s24:4 หรือ cast สำหรับแผ่นล็อกตัวละคร"); q.add_argument("times"); q.add_argument("--full", action="store_true"); q.add_argument("--locale")
    q = add("sample", cmd_sample, "ตัวอย่างเคลื่อนไหวจากช็อตที่เลือก"); q.add_argument("shots", help="s01,s24")
    add("preview", cmd_preview, "พรีวิวเต็มเรื่อง 540×960")
    q = add("approve", cmd_approve, "บันทึกคำอนุมัติของผู้ใช้"); q.add_argument("stage", choices=list(STAGES)); q.add_argument("--version", type=int); q.add_argument("--said")
    add("render", cmd_render, "เรนเดอร์จริง 1080×1920 หลังผ่านพรีวิว")
    q = add("qc", cmd_qc, "ตรวจไฟล์"); q.add_argument("--preview", action="store_true")
    add("status", cmd_status, "สถานะและขั้นต่อไป"); add("resume", cmd_status, "เปิดงานเดิมต่อ")
    q = add("package", cmd_package, "รวมโปรเจกต์เป็น ZIP เพื่อย้ายเครื่อง"); q.add_argument("--out")
    a = ap.parse_args()
    try:
        a.fn(a)
    except Stop as e:
        sys.exit(f"\n{e}\n")


if __name__ == "__main__":
    main()
