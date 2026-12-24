# เอนจิน ฉาก และระบบปฏิบัติการ

## เอนจิน

ใช้ `cartoon-shorts` (C++20 + OpenGL) แบบอ่านอย่างเดียว ไม่ได้แจกมาในแพ็กเกจนี้ นำเข้าจาก ZIP ที่ผู้ใช้มีด้วย `viral.py engine --import <zip>` ลำดับที่ค้นหา: `--engine` → ตัวแปร `CARTOON_SHORTS_ENGINE` → ค่าที่นำเข้าไว้ → สกิล `cartoon-shorts` ที่ติดตั้งอยู่ อ่าน `reference/directing.md`, `api.md`, `names.md`, `cookbook.md` ในเอนจินก่อนเขียนฉาก

## ฉาก

- `scene/set.h` คน สถานที่ พร็อพที่ใช้ร่วมกัน (แก้แล้วทุกช็อตเรนเดอร์ใหม่)
- `scene/film_<shot>.cpp` หนึ่งช็อตต่อไฟล์ คืน `std::shared_ptr<World>` (แก้แล้วเรนเดอร์ใหม่เฉพาะช็อต)
- `scene/film.cpp` รายชื่อใน `joinShots` ความยาวจริงมาจากบอร์ด
- `scene/cast.cpp` แผ่นล็อกตัวละคร
- `scene/viral.h` ส่วนเสริมของสกิล: `recast speak grip arm inFront mirror castShot`

ตัวละครใหม่: เขียน `people::Cast` แล้ว `viral::recast("gus", …)` ก่อนสร้าง `Actor` จำกัดสี่ร่างต่อหนังหนึ่งเรื่อง

## Blender

ไม่จำเป็น และแพ็กเกจนี้ **ยังไม่มี** การประกอบภาพจาก Blender `doctor` แค่บอกว่าพบโปรแกรมหรือไม่ กระจกทำใน C++ ได้ครบแล้ว ถ้าช็อตใดต้องใช้ ให้เรนเดอร์ RGBA กับ matte ที่ 30 fps จุดเริ่มเฟรมเดียวกัน แปลงแกน (Blender Z ขึ้น → เอนจิน Y ขึ้น) ตรวจด้วยจุดอ้างอิงสามจุด และแจ้งผู้ใช้ว่าเป็นงานนอกสิ่งที่สกิลทดสอบไว้

## ติดตั้งของที่ต้องมี

| | Windows PowerShell | macOS | Linux |
|---|---|---|---|
| C++20 | `winget install -e --id MartinStorsjo.LLVM-MinGW.UCRT` | `xcode-select --install` | `sudo apt install clang libegl-dev libopengl-dev zlib1g-dev` |
| FFmpeg | `winget install -e --id Gyan.FFmpeg` | `brew install ffmpeg` | `sudo apt install ffmpeg` |
| เสียง | `python -m pip install edge-tts` | `python3 -m pip install edge-tts` | `python3 -m pip install edge-tts` |
| ฟอนต์เขมร | มี Khmer UI หรือ Leelawadee UI | มี Khmer MN | `sudo apt install fonts-noto-core` |

ลองจริงแล้วเฉพาะ Windows 11 ส่วน macOS และ Linux ยังไม่ได้ลอง ให้เริ่มด้วย `doctor` ซึ่งเรนเดอร์เฟรมจริงก่อนตอบว่าพร้อม
