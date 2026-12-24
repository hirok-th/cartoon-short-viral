# Cartoon Short Viral

สกิลสำหรับ **Claude Code** และ **Codex** ทำการ์ตูนเล่าเรื่องแนวตั้ง 9:16 ตัวละคร 2D ในโลก 3D ตั้งแต่ไอเดียหนึ่งประโยคจนถึงไฟล์ MP4 1080×1920 มีเสียงพากย์ ปากขยับตามเสียง ซับ ดนตรี และเอฟเฟกต์ โดยหยุดให้คุณตรวจทุกขั้น

## คลิปตัวอย่าง

[![คลิปตัวอย่าง ไม้กวาดหน้ารถไฟ](examples/rail-broom/preview.gif)](https://github.com/hirok-th/cartoon-short-viral/raw/main/examples/rail-broom/film_th-TH_sub-th-TH.mp4)

ภาพนี้ไม่มีเสียง กดที่ภาพหรือ **[ดาวน์โหลดคลิปเต็มพร้อมเสียง (MP4 1080×1920, 14.6 MB)](https://github.com/hirok-th/cartoon-short-viral/raw/main/examples/rail-broom/film_th-TH_sub-th-TH.mp4)**

| ตัวอย่าง | มีอะไร |
|---|---|
| [ไม้กวาดหน้ารถไฟ](examples/rail-broom/film_th-TH_sub-th-TH.mp4) 10.7 วิ | ลุคสว่าง ผมและผ้าพลิ้ว เงาบนหน้า สะบัดกล้อง ไอน้ำเปลี่ยนฉาก เสียง ElevenLabs |
| [รถไอศกรีม](examples/ice-cart/film_th-TH_sub-km-KH.mp4) 10.5 วิ | เสียงไทย ซับเขมร |
| [ขอยืมตัว](examples/borrowed-body/sample_s01_s24.mp4) 9 วิ | กระจกสะท้อนจริง และบอร์ด 24 ช็อต |

> **อ่านก่อนติดตั้ง:** ที่นี่มีเฉพาะสกิล ไม่มีเอนจินภาพ `cartoon-shorts` คุณต้องมีไฟล์ `cartoon-shorts.zip` ของตัวเอง ถ้าไม่มี จะเขียนเรื่องและตั้งโปรเจกต์ได้ แต่สร้างภาพไม่ได้

**สารบัญ:** [1 โปรแกรมที่จำเป็น](#1-โปรแกรมที่จำเป็น) · [2 ติดตั้งโปรแกรม](#2-ติดตั้งโปรแกรมบน-windows) · [3 ติดตั้งสกิล](#3-ติดตั้งสกิล) · [4 เรียกใช้](#4-เรียกใช้งาน) · [5 เสียงพากย์](#5-เสียงพากย์) · [6 อัปเดตและลบ](#6-อัปเดตและลบ) · [7 แก้ปัญหา](#7-แก้ปัญหา)

## 1. โปรแกรมที่จำเป็น

| โปรแกรม | จำเป็นไหม | ใช้ทำอะไร |
|---|---|---|
| Windows 10/11 64 บิต | แนะนำ | ทดสอบจริงบน Windows 11 เท่านั้น ส่วน macOS และ Linux ยังไม่ได้ลอง |
| การ์ดจอที่รองรับ OpenGL 4.1 | จำเป็น | วาดภาพ 3D |
| Claude Code หรือ Codex | จำเป็น หนึ่งอย่าง | ตัวที่คุณคุยด้วย |
| Python 3.9 ขึ้นไป | จำเป็น | ตัวติดตั้งและคำสั่งทั้งหมด |
| `cartoon-shorts.zip` | จำเป็น | เอนจินภาพ ไม่ได้แจกที่นี่ |
| LLVM-MinGW (คอมไพเลอร์ C++20) | จำเป็น | สร้างฉากและตัวละคร |
| FFmpeg ที่มี libx264 และ libass | จำเป็น | ประกอบวิดีโอ เสียง และซับ |
| edge-tts และอินเทอร์เน็ต | แนะนำ | เสียงพากย์ฟรี |
| ElevenLabs | ไม่บังคับ | เสียงพากย์คุณภาพสูง ใช้เครดิตของคุณ |
| Git | ไม่บังคับ | ดาวน์โหลดและอัปเดตด้วยคำสั่ง |

เผื่อที่ว่างอย่างน้อย 5 GB ไม่ต้องมี Blender

## 2. ติดตั้งโปรแกรมบน Windows

เปิด **PowerShell** จากเมนู Start แล้ววางทีละบรรทัด ข้ามตัวที่มีอยู่แล้ว

**2.1 Python** ใช้รันทุกอย่าง

```powershell
winget install -e --id Python.Python.3.13
```

**2.2 คอมไพเลอร์ C++**

```powershell
winget install -e --id MartinStorsjo.LLVM-MinGW.UCRT
```

**2.3 FFmpeg**

```powershell
winget install -e --id Gyan.FFmpeg
```

**2.4 Git** (ข้ามได้ถ้าจะโหลดเป็น ZIP)

```powershell
winget install -e --id Git.Git
```

**2.5 Claude Code หรือ Codex** เลือกอย่างเดียวก็พอ

- แอป Claude มีแท็บ Code ในตัว: `winget install -e --id Anthropic.Claude`
- Claude Code แบบเทอร์มินัล: `winget install -e --id Anthropic.ClaudeCode`
- Codex ต้องมี Node.js ก่อน: `winget install -e --id OpenJS.NodeJS.LTS` เปิด PowerShell ใหม่ แล้ว `npm install -g @openai/codex`

เปิดโปรแกรมหนึ่งครั้งแล้วเข้าสู่ระบบให้เรียบร้อย

**2.6 ปิด PowerShell แล้วเปิดใหม่** ไม่อย่างนั้นเครื่องยังไม่รู้จักคำสั่งที่เพิ่งติดตั้ง จากนั้นลงเสียงพากย์ฟรี

```powershell
python -m pip install edge-tts
```

**2.7 ตรวจ** สามคำสั่งนี้ต้องขึ้นเลขรุ่น

```powershell
python --version
```

```powershell
ffmpeg -version
```

```powershell
clang++ --version
```

<details>
<summary>macOS และ Linux (ยังไม่ได้ทดสอบ)</summary>

| | macOS | Ubuntu / Debian |
|---|---|---|
| คอมไพเลอร์ | `xcode-select --install` | `sudo apt install clang libegl-dev libopengl-dev zlib1g-dev` |
| FFmpeg | `brew install ffmpeg` | `sudo apt install ffmpeg` |
| เสียงฟรี | `python3 -m pip install edge-tts` | `python3 -m pip install edge-tts` |
| ฟอนต์เขมร | มี Khmer MN แล้ว | `sudo apt install fonts-noto-core` |

ในขั้นต่อไปใช้ `python3` แทน `python`
</details>

## 3. ติดตั้งสกิล

### 3.1 ดาวน์โหลด

กด **Code → Download ZIP** ที่หน้านี้แล้วแตกไฟล์ หรือใช้ Git:

```powershell
git clone https://github.com/hirok-th/cartoon-short-viral.git "D:\cartoon-short-viral-source"
```

เข้าไปในโฟลเดอร์ที่ได้ ถ้าโหลดเป็น ZIP ให้เปลี่ยนเป็นโฟลเดอร์ที่มีไฟล์ `install.py`

```powershell
cd "D:\cartoon-short-viral-source"
```

### 3.2 เลือกว่าจะติดตั้งแบบไหน

เปลี่ยน `D:\cartoon-shorts.zip` เป็นที่อยู่ไฟล์เอนจินของคุณ

**แบบ ก. เฉพาะโฟลเดอร์งานเดียว** (แนะนำ) สร้างโฟลเดอร์งานก่อน

```powershell
New-Item -ItemType Directory -Force "D:\cartoon-short-viral"
```

```powershell
python install.py --project "D:\cartoon-short-viral" --engine "D:\cartoon-shorts.zip"
```

**แบบ ข. เรียกได้จากทุกโฟลเดอร์ในเครื่อง**

```powershell
python install.py --engine "D:\cartoon-shorts.zip"
```

| ตัวเลือกเพิ่ม | ผล |
|---|---|
| `--dry-run` | แสดงแผน ไม่เขียนไฟล์ |
| `--target claude` หรือ `--target codex` | ติดตั้งให้โปรแกรมเดียว |
| ไม่ใส่ `--engine` | ใช้ได้ถ้ามีสกิล `cartoon-shorts` ติดตั้งอยู่แล้ว |

ไฟล์สกิลจะอยู่ที่ `.claude/skills/cartoon-short-viral` และ `.agents/skills/cartoon-short-viral` ในโฟลเดอร์งาน (แบบ ก.) หรือในโฟลเดอร์ผู้ใช้ (แบบ ข.)

### 3.3 ตรวจว่าพร้อม

```powershell
python scripts/viral.py doctor
```

คำสั่งนี้เรนเดอร์ภาพจริงหนึ่งเฟรม ครั้งแรกใช้ 1–2 นาที บรรทัดสุดท้ายต้องขึ้นว่า **พร้อมใช้งาน** ถ้าไม่ขึ้น แต่ละข้อที่ขาดจะบอกคำสั่งติดตั้งไว้ข้าง ๆ

## 4. เรียกใช้งาน

### 4.1 เปิดให้ถูกโฟลเดอร์

| โปรแกรม | วิธีเปิด | คำเรียก |
|---|---|---|
| แอป Claude | แท็บ Code → เซสชันใหม่ → เลือก `D:\cartoon-short-viral` | `/cartoon-short-viral` |
| Claude Code เทอร์มินัล | `cd "D:\cartoon-short-viral"` แล้วพิมพ์ `claude` | `/cartoon-short-viral` |
| Codex | `cd "D:\cartoon-short-viral"` แล้วพิมพ์ `codex` | `$cartoon-short-viral` |

### 4.2 สั่งเรื่องแรก

พิมพ์คำเรียกแล้วตามด้วยเรื่อง ใน Codex ให้เปลี่ยน `/` เป็น `$`

```text
/cartoon-short-viral ทำการ์ตูน 60 วินาที เรื่องแมวที่เฝ้าสถานีรถไฟ
ตัวเอกเป็นนายสถานีหน้านิ่ง จบด้วยมุกพลิก
พากย์ไทย ซับไทยฝังในภาพ
ใช้สไตล์ภาพและจังหวะกล้องแบบตัวอย่าง rail-broom
```

บอกให้ครบสี่อย่างจะได้งานตรงใจเร็วขึ้น: **เรื่องอะไร · ยาวเท่าไร · พากย์ภาษาอะไร · ซับภาษาอะไร** (ไทย อังกฤษ เขมร) สิ่งที่ไม่บอก สกิลจะถาม

### 4.3 ตรวจทีละขั้น

| ขั้น | คุณได้ดู | ตอบ เช่น |
|---|---|---|
| A | โครงเรื่อง | `ผ่านขั้น A` |
| B | สตอรี่บอร์ดภาพจริง | `แก้ช็อต 7 ให้เธอหลบตา` |
| C | ตัวละครและเสียงทดลอง | `เปลี่ยนเสียงพระเอก` |
| D | ตัวอย่าง 8–12 วินาที | `ผ่านขั้น D` |
| E | พรีวิวเต็มเรื่อง | `ผ่านพรีวิว v3 เรนเดอร์จริง` |
| F | ไฟล์จริง 1080×1920 | – |

ไฟล์จริงจะไม่ถูกสร้างจนกว่าคุณจะผ่านพรีวิวรุ่นล่าสุด ไฟล์ที่เสร็จอยู่ในโฟลเดอร์ `final` ของโปรเจกต์

### 4.4 ทำต่อวันหลัง

```text
/cartoon-short-viral ทำเรื่องเดิมต่อ
```

Claude Code และ Codex ใช้โปรเจกต์เดียวกันได้ เริ่มในตัวหนึ่งแล้วทำต่อในอีกตัวได้

<details>
<summary>คำสั่งของสคริปต์ (ปกติสกิลรันให้เอง)</summary>

```powershell
python scripts/viral.py --help
```

`doctor` ตรวจเครื่อง · `engine` นำเข้าเอนจิน · `init` เริ่มโปรเจกต์ · `set` เปลี่ยนภาษา · `storyboard` วาดบอร์ด · `voices` สร้างเสียง · `stills` ภาพนิ่ง · `sample` ตัวอย่าง · `preview` พรีวิว · `approve` บันทึกคำอนุมัติ · `render` ไฟล์จริง · `qc` ตรวจไฟล์ · `status` สถานะ · `resume` ทำต่อ · `package` แพ็กโปรเจกต์ไปเครื่องอื่น
</details>

## 5. เสียงพากย์

**ฟรี (ค่าเริ่มต้น):** edge-tts ไม่ต้องสมัคร บทจะถูกส่งไปที่บริการของ Microsoft

**ElevenLabs:** ใช้เครดิตในบัญชีของคุณ

1. สร้าง API key ในบัญชี ElevenLabs เปิดสิทธิ์ Text to Speech
2. กดปุ่ม Windows พิมพ์ `environment variables` เปิด **Edit environment variables for your account**
3. กด **New** ช่องชื่อใส่ `ELEVENLABS_API_KEY` ช่องค่าวางคีย์ แล้วกด OK
4. ปิดแล้วเปิด Claude Code หรือ Codex ใหม่
5. บอกในคำสั่งว่า `พากย์ด้วย ElevenLabs` พร้อมชื่อเสียงหรือรหัสเสียงที่อยากใช้

ห้ามวางคีย์ในแชต ใน `project.json` หรือไฟล์ที่จะอัปขึ้น GitHub เสียงที่สร้างแล้วเก็บไว้ใช้ซ้ำ ไม่เสียเครดิตเพิ่มจนกว่าจะเปลี่ยนบท เสียง หรือสั่งอัดใหม่

**เสียงของคุณเอง:** ส่งไฟล์ wav, mp3 หรือ m4a แยกรายประโยค ใช้เฉพาะเสียงที่มีสิทธิ์

## 6. อัปเดตและลบ

อัปเดต: ดึงรุ่นใหม่ในโฟลเดอร์ต้นทาง แล้วติดตั้งซ้ำด้วยคำสั่งเดิม

```powershell
git pull
```

```powershell
python install.py --project "D:\cartoon-short-viral"
```

ไฟล์สกิลที่คุณแก้เองจะไม่ถูกทับ รุ่นใหม่วางข้าง ๆ เป็น `.new`

ลบ: ลบโฟลเดอร์ `cartoon-short-viral` ใน `.claude\skills` และ `.agents\skills` งานที่ทำไว้อยู่คนละโฟลเดอร์ ไม่หายไปด้วย

## 7. แก้ปัญหา

| อาการ | วิธีแก้ |
|---|---|
| `python` เปิด Microsoft Store หรือไม่รู้จักคำสั่ง | ปิด PowerShell แล้วเปิดใหม่ ถ้ายังไม่หาย ลอง `py` แทน `python` |
| `ffmpeg` หรือ `clang++` ไม่รู้จัก | ปิดทุกหน้าต่าง PowerShell และโปรแกรม Claude/Codex แล้วเปิดใหม่ |
| ยังไม่มีเอนจิน cartoon-shorts | `python scripts/viral.py engine --import "D:\cartoon-shorts.zip"` |
| ไม่พบโฟลเดอร์ตอนติดตั้ง | สร้างโฟลเดอร์งานก่อนตามข้อ 3.2 |
| พิมพ์คำเรียกแล้วไม่ขึ้น | ตรวจว่าเปิดถูกโฟลเดอร์ แล้วเริ่มเซสชันใหม่ |
| OpenGL ไม่ผ่าน | อัปเดตไดรเวอร์การ์ดจอ แล้วรัน `doctor` อีกครั้ง |
| เสียง edge-tts ไม่ตอบ | บริการบางเสียงหยุดชั่วคราว บอกสกิลให้เปลี่ยนเสียง |
| ElevenLabs ตอบ 401 | ตรวจคีย์และสิทธิ์ Text to Speech แล้วเปิดโปรแกรมใหม่ |
| เสียงยาวเกินช็อต | บอกให้ย่อบทหรือขยายช็อต สกิลจะบอกว่าเกินกี่เฟรม |

## ข้อจำกัด

- ลิปซิงก์ระดับพยางค์เป็นค่าประมาณ ให้ดูภาพใกล้เองก่อนผ่าน
- เสียงและคำแปลควรให้เจ้าของภาษาฟัง โดยเฉพาะเขมร
- รุ่นนี้ยังไม่ผ่านการทำหนังเต็มเรื่องโดยผู้ใช้จริงตั้งแต่ต้นจนจบ

รายละเอียดสิ่งที่ทดสอบแล้วและยังไม่ได้ทดสอบ: [TEST-RESULTS.md](TEST-RESULTS.md)

## สิทธิ์การใช้

ฟอนต์ Kanit ใช้สัญญา [OFL](assets/fonts/OFL-Kanit.txt) ส่วนอื่นยังไม่ได้กำหนดสัญญาอนุญาต เอนจิน `cartoon-shorts` เป็นของเจ้าของเอนจิน ไม่ได้รวมมาในที่นี้
