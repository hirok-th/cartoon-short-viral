"""Fast checks without the engine: python -m unittest discover tests"""
import io, json, math, os, shutil, struct, subprocess, sys, tempfile, unittest, wave, zipfile
from pathlib import Path
from unittest import mock

SKILL = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(SKILL / "scripts"))
sys.dont_write_bytecode = True
import viral


def cli(*a, env=None):
    return subprocess.run([sys.executable, str(SKILL / "scripts/viral.py"), *map(str, a)], capture_output=True, text=True, encoding="utf-8", env={**os.environ, **(env or {})})


def tone(path, spans, seconds):
    """48 kHz wav that sounds only inside spans (seconds)."""
    with wave.open(str(path), "wb") as f:
        f.setparams((1, 2, 48000, 0, "NONE", ""))
        f.writeframes(b"".join(struct.pack("<h", int(9000 * math.sin(k * 0.05)) if any(a <= k / 48000 < z for a, z in spans) else 0) for k in range(int(seconds * 48000))))


class Board(unittest.TestCase):
    def setUp(self):
        self.b = json.loads((SKILL / "examples/borrowed-body/story/storyboard.json").read_text(encoding="utf-8"))
        self.cfg = {"total_frames": 2700, "voice_locales": ["th-TH", "en-US", "km-KH"], "subtitles": {"subtitle_locales": ["th-TH", "en-US", "km-KH"]}}

    def errors(self):
        return "\n".join(viral.check_board(self.b, self.cfg)[0])

    def test_example_is_2700_frames_without_gap(self):
        self.assertEqual(self.errors(), "")
        self.assertEqual((len(self.b["shots"]), self.b["shots"][0]["start"], self.b["shots"][-1]["end"], viral.timecode(2700)), (24, 0, 2700, "01:30.00"))

    def test_gap_overlap_and_length_are_found(self):
        self.b["shots"][3]["start"] += 2
        self.assertIn("ว่าง 2 เฟรม", self.errors())
        self.b["shots"][3]["start"] -= 5
        self.assertIn("ซ้อน 3 เฟรม", self.errors())
        self.b["shots"][-1]["end"] = 2699
        self.assertIn("2699", self.errors())

    def test_continuity_clues_and_lines(self):
        self.b["shots"][12]["state_in"]["umbrella"] = "ไม่มีผ้า"
        self.assertIn("ความต่อเนื่อง s12→s13", self.errors())
        self.b["shots"][3]["clues"] = [{"id": "x", "role": "payoff"}]
        self.assertIn("เบาะแส x", self.errors())
        self.b["lines"][0]["end"] = 400
        self.assertIn("หลุดจากช็อต", self.errors())
        self.b["lines"][1]["voice_id"] = "narrator"
        self.assertIn("เสียงบรรยายห้ามขยับปาก", self.errors())

    def test_whip_blur(self):
        s = {"blur": [[0, 2, 0, 80, 0], [5, 6, 90, 10, 20]]}
        self.assertEqual([x.split("radius=")[1] for x in viral.smear(s, True).split(",dblur")], ["40.0:enable='eq(n,0)'", "20.0:enable='eq(n,1)'", "5.0:enable='eq(n,5)'", "10.0:enable='eq(n,6)'"])
        self.assertEqual(viral.smear({}, False), "")
        b = json.loads((SKILL / "examples/rail-broom/story/storyboard.json").read_text(encoding="utf-8"))
        cfg = {"total_frames": b["shots"][-1]["end"], "voice_locales": ["th-TH"], "subtitles": {"subtitle_locales": ["th-TH"]}}
        self.assertEqual(viral.check_board(b, cfg)[0], [])
        b["shots"][0]["blur"] = [[90, 102, 0, 0, 80]]                       # one frame past the end
        self.assertTrue([e for e in viral.check_board(b, cfg)[0] if "blur" in e])

    def test_subtitle_never_cuts_a_cluster(self):
        self.b["lines"][0]["text"]["th-TH"] = "น | ้ำฝน"
        self.b["lines"][1]["text"]["km-KH"] = "កញ្ | ចក់"
        self.assertEqual(self.errors().count("กลางกลุ่มอักษร"), 2)

    def test_swap_voice_is_not_the_mouth(self):
        swap = [l for l in self.b["lines"] if l["shot"] == "s24"]
        self.assertEqual([(l["voice_id"], l["body"]) for l in swap], [("chai", "dara"), ("dara", "chai")])
        self.assertTrue(2520 <= swap[0]["start"] < swap[0]["end"] <= 2574 and 2598 <= swap[1]["start"] < swap[1]["end"] <= 2685)


class Languages(unittest.TestCase):
    def test_missing_answers_are_asked(self):
        with self.assertRaises(viral.Stop) as e:
            viral.language_settings("th-TH", None, False, None, None)
        self.assertIn("ต้องการซับไหม", str(e.exception))
        with self.assertRaises(viral.Stop) as e:
            viral.language_settings("th-TH", "th-TH,en-US", False, "burn", None)
        self.assertIn("จับคู่", str(e.exception))

    def test_voice_and_subtitles_are_free_of_each_other(self):
        s = viral.language_settings("th-TH,km-KH", "km-KH,en-US", False, "both", "th-TH:km-KH,km-KH:none")
        names = viral.outputs({"id": "x", **s})
        self.assertIn("x_th-TH_sub-km-KH.mp4", names)
        self.assertIn("x_km-KH_nosub.mp4", names)
        self.assertEqual(viral.language_settings("en-US", None, True, None, None)["output_pairs"], [{"voice": "en-US", "subs": []}])

    def test_subtitle_files(self):
        ev = [(10, 40, "a *b*", 0.7)]
        self.assertIn("00:00:00,333 --> 00:00:01,333\na b", viral.srt_text(ev))


class Sound(unittest.TestCase):
    def test_every_effect_makes_a_sound(self):
        for name, src in viral.SYNTH.items():
            for d in ("0.3000", "2.0000"):
                r = subprocess.run(["ffmpeg", "-v", "error", "-f", "lavfi", "-i", src.format(d=d), "-ac", "1", "-f", "s16le", "-"], capture_output=True)
                top = max(map(abs, viral.array("h", r.stdout)), default=0)
                self.assertTrue(1000 < top, f"{name} {d}: {top} {r.stderr[-200:]}")

    def test_music_loops_and_runs_over_the_cut(self):
        with tempfile.TemporaryDirectory() as t:
            t = Path(t)
            loop = viral.music(t, "playful")
            with wave.open(str(loop)) as f:
                x = viral.array("h", f.readframes(f.getnframes()))
            self.assertAlmostEqual(len(x) / 48000, 32 * 60 / viral.MOODS["playful"]["bpm"], 3)
            self.assertLess(abs(x[0] - x[-1]), 600, "no click at the seam")
            (t / "audio/th-TH").mkdir(parents=True)
            tone(t / "audio/th-TH/l1.wav", [(0, 2)], 2)
            b = {"lines": [{"id": "l1", "start": 60}], "sfx": [{"music": "playful", "at": 0, "seconds": 6, "gain": -10}]}
            viral.mix_audio(t, b, None, [(0, 90, 0), (90, 180, 90)], t / "two.wav")
            viral.mix_audio(t, b, None, [(0, 180, 0)], t / "one.wav")
            self.assertEqual((t / "two.wav").read_bytes(), (t / "one.wav").read_bytes(), "a cut must not restart the tune")
            viral.mix_audio(t, b, "th-TH", [(0, 180, 0)], t / "voice.wav")
            with wave.open(str(t / "voice.wav")) as f:
                self.assertEqual(f.getnframes(), 6 * 48000)
            with self.assertRaises(viral.Stop):
                viral.music(t, "polka")


class Mouth(unittest.TestCase):
    def test_opens_and_closes_with_the_sound(self):
        with tempfile.TemporaryDirectory() as t:
            tone(Path(t) / "a.wav", [(0, .6), (1.0, 1.5)], 2)
            for lang, a, b in (("en", "Behind", "you"), ("th", "น้ำฝน", "เกาะกระจก"), ("km", "សូមមើល", "កញ្ចក់")):
                c = viral.mouth_cues([[a, 0, .6], [b, 1.0, 1.4]], viral.loudness(Path(t) / "a.wav"), lang)
                live = [x for x in c if x[2] != "REST"]
                self.assertLessEqual(abs(live[0][0] - 0), 2)
                self.assertLessEqual(abs(live[-1][1] - 45), 2)
                self.assertTrue(any(s == "REST" and x <= 22 < z for x, z, s in c), "closed in the pause")
                self.assertTrue(all(x[1] == y[0] for x, y in zip(c, c[1:])), "no holes")

    def test_lips(self):
        self.assertEqual(viral.visemes("ป้า", "th")[0][0], "MBP")
        self.assertEqual(viral.visemes("ฟ้า", "th")[0][0], "FV")
        self.assertEqual([s for s, _ in viral.visemes("เปิด", "th")][:2], ["MBP", "EE"])
        self.assertEqual(viral.visemes("five", "en")[0][0], "FV")
        self.assertEqual(viral.visemes("បាទ", "km")[0][0], "MBP")


class Eleven(unittest.TestCase):
    def test_letters_become_pieces_and_tags_are_silent(self):
        text = "[deadpan] ใบไม้ มันลื่น"
        n = [k / 10 for k in range(len(text) + 1)]
        words, edges = viral.spoken(list(text), n[:-1], n[1:])
        self.assertEqual([w[0] for w in words], ["ใบ", "ไม้", "มัน", "ลื่น"])
        self.assertEqual((words[0][1], edges), (1.0, [1.5, 2.3]))

    def test_a_take_is_paid_once_and_no_key_stops(self):
        got = {"audio_base64": "QUJD", "alignment": {"characters": ["a"], "character_start_times_seconds": [0], "character_end_times_seconds": [1]}}
        class Reply(io.BytesIO):
            pass
        with tempfile.TemporaryDirectory() as d, mock.patch.dict(os.environ, {"ELEVENLABS_API_KEY": "x"}), mock.patch("urllib.request.urlopen", side_effect=lambda *a, **k: Reply(json.dumps(got).encode())) as web:
            for tempo in (1, 1.2):
                self.assertEqual(viral.eleven_speak("a", {"voice": "v", "tempo": tempo, "again": False}, "en-US", Path(d) / "v.mp3", Path(d) / "takes"), ([["a", 0, 1]], [1]))
            self.assertEqual(web.call_count, 1)
            self.assertNotIn('"x"', "".join(f.read_text(encoding="utf-8") for f in (Path(d) / "takes").iterdir()))
            os.environ.pop("ELEVENLABS_API_KEY")
            self.assertRaises(viral.Stop, viral.eleven_speak, "b", {"voice": "v"}, "en-US", Path(d) / "v.mp3", Path(d) / "takes")


class Gate(unittest.TestCase):
    """The approval gate on a small project with a made-up preview file."""
    def setUp(self):
        self.t = tempfile.TemporaryDirectory()
        self.p = Path(self.t.name) / "งาน ไทย มีช่องว่าง"
        self.addCleanup(self.t.cleanup)
        r = cli("init", self.p, "--id", "gate", "--seconds", 10.5, "--voices", "none", "--subs", "th-TH", "--sub-mode", "burn")
        self.assertEqual(r.returncode, 0, r.stderr)
        for d in ("scene", "story"):
            shutil.copytree(SKILL / "examples/ice-cart" / d, self.p / d, dirs_exist_ok=True)
        eng = Path(self.t.name) / "engine"
        for f in ("scripts/short.py", "engine/src/kit.h"):
            (eng / f).parent.mkdir(parents=True, exist_ok=True)
            (eng / f).write_text("raise SystemExit('engine must not run in this test')")
        self.env = {"CARTOON_SHORTS_ENGINE": str(eng), "CSV_HOME": str(Path(self.t.name) / "home")}

    def run_(self, *a):
        return cli(a[0], self.p, *a[1:], env=self.env)

    def preview(self, n):
        os.environ.update(self.env)
        v = self.p / f"previews/v{n}"
        v.mkdir()
        (v / "gate.mp4").write_bytes(b"x")
        viral.dump(v / "manifest.json", {"version": n, "inputs": viral.Project(self.p).inputs(), "files": {"gate.mp4": viral.digest(v / "gate.mp4")}})

    def test_gate(self):
        self.assertIn("ต้องให้ผู้ใช้ผ่านขั้น", self.run_("render").stderr)
        self.assertIn("--said", self.run_("approve", "story").stderr)
        for s in ("story", "board", "look", "sample"):
            self.assertEqual(self.run_("approve", s, "--said", "test").returncode, 0)
        self.preview(1)
        self.assertIn("ระบุรุ่น", self.run_("approve", "preview", "--said", "test").stderr)
        self.assertEqual(self.run_("approve", "preview", "--version", 1, "--said", "test").returncode, 0)
        shot = self.p / "scene/film_c02.cpp"
        shot.write_text(shot.read_text(encoding="utf-8") + "// x\n", encoding="utf-8")
        self.assertIn("ภาพหรือปากเปลี่ยนไป", self.run_("render").stderr)
        self.preview(2)
        (self.p / "previews/v2/gate.mp4").write_bytes(b"other")
        self.assertIn("ถูกเปลี่ยน", self.run_("approve", "preview", "--version", 2, "--said", "test").stderr)

    def test_subtitle_change_leaves_the_picture(self):
        os.environ.update(self.env)
        a = viral.Project(self.p).inputs()
        f = self.p / "story/storyboard.json"
        f.write_text(f.read_text(encoding="utf-8").replace("ก้อนนี้", "ก้อนนั้น"), encoding="utf-8")
        self.assertEqual(viral.changed(a, viral.Project(self.p).inputs()), ["ซับ"])

    def test_lock(self):
        with viral.Project(self.p).lock():
            self.assertIn("กำลังแก้โปรเจกต์นี้", self.run_("approve", "story", "--said", "x").stderr)

    def test_package_opens(self):
        self.assertEqual(self.run_("package").returncode, 0)
        with zipfile.ZipFile(self.p.with_name(self.p.name + ".zip")) as z:
            self.assertIsNone(z.testzip())
            self.assertIn(f"{self.p.name}/project.json", z.namelist())

    def test_bad_zip_is_refused(self):
        z = Path(self.t.name) / "bad.zip"
        with zipfile.ZipFile(z, "w") as f:
            f.writestr("../evil.txt", "x")
        self.assertIn("ไม่ปลอดภัย", cli("engine", "--import", z, env=self.env).stderr)


class Install(unittest.TestCase):
    def go(self, root, *a):
        r = subprocess.run([sys.executable, str(SKILL / "install.py"), "--project", str(root), *a], capture_output=True, text=True, encoding="utf-8")
        self.assertEqual(r.returncode, 0, r.stderr)
        return r.stdout

    def test_both_layouts(self):
        with tempfile.TemporaryDirectory() as t:
            root = Path(t) / "โปรเจกต์ ทดลอง"
            root.mkdir()
            self.go(root, "--dry-run")
            self.assertEqual(list(root.iterdir()), [])
            self.go(root)
            homes = [root / x / "cartoon-short-viral" for x in (".agents/skills", ".claude/skills")]
            for h in homes:
                head = (h / "SKILL.md").read_text(encoding="utf-8").split("---")[1]
                self.assertIn("name: cartoon-short-viral\n", head)
                self.assertRegex(head, r"\ndescription: .{40,1000}\n")
                self.assertFalse(any("Reference" in p.parts for p in h.rglob("*")), "no pictures from the reference set")
            mine = homes[1] / "references/storytelling.md"
            mine.write_text("ของฉัน", encoding="utf-8")
            self.assertIn("ผู้ใช้แก้ไว้", self.go(root))
            self.assertEqual(mine.read_text(encoding="utf-8"), "ของฉัน")
            self.assertTrue(mine.with_name("storytelling.md.new").exists())
            job = root / "งานเดียวกัน"                       # one project, opened by both copies
            a = subprocess.run([sys.executable, str(homes[0] / "scripts/viral.py"), "init", str(job), "--voices", "none", "--no-subs"], capture_output=True)
            b = subprocess.run([sys.executable, str(homes[1] / "scripts/viral.py"), "status", str(job)], capture_output=True)
            self.assertEqual((a.returncode, b.returncode), (0, 0))


class Clean(unittest.TestCase):
    def test_nothing_private_or_foreign_inside(self):
        for p in SKILL.rglob("*"):
            if p.is_file() and p.suffix in (".py", ".md", ".json", ".h", ".cpp", ".html") and p.name != "test_viral.py":
                s = p.read_text(encoding="utf-8")
                for bad in ("C:\\Users", "/Users/", "@gmail", "api_key=", "sk-"):
                    self.assertNotIn(bad, s, p)
        self.assertFalse([p for p in SKILL.rglob("short.py")], "the engine is not ours to pass on")

    def test_kit_copies_match(self):
        for p in SKILL.glob("examples/*/scene/viral.h"):
            self.assertEqual(p.read_bytes(), (SKILL / "kit/viral.h").read_bytes())


if __name__ == "__main__":
    unittest.main()
