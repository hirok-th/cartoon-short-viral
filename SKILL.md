---
name: cartoon-short-viral
description: สร้างการ์ตูนเล่าเรื่องแนวตั้ง 9:16 ตัวละคร 2D ในโลก 3D ตั้งแต่บท สตอรี่บอร์ดภาพจริง เสียงพากย์ไทย อังกฤษ เขมร ลิปซิงก์ ซับ พรีวิว จนถึงไฟล์จริง โดยให้ผู้ใช้ตรวจทีละขั้น. Use to make or continue vertical cartoon stories with 2D characters in a 3D world - storyboard, multi-language voice, lip-sync, subtitles, preview and final render.
---

# Cartoon Short Viral

ตอบเป็นภาษาไทย สั้น บอกว่ามีไฟล์อะไร ให้ดูจุดไหน และคำสั่งต่อไป

`<skill>` คือโฟลเดอร์ของไฟล์นี้ เรียกเครื่องมือด้วย `python "<skill>/scripts/viral.py" <คำสั่ง> "<โปรเจกต์>"` ไฟล์งานอยู่ในโฟลเดอร์ที่ผู้ใช้เลือก ห้ามสร้างในโฟลเดอร์สกิล และห้ามแก้เอนจิน

## ใครทำอะไร

| เอเจนต์เขียน | สคริปต์ตรวจและสร้าง |
|---|---|
| `story/outline.md`, `story/storyboard.json`, คำแปล | เฟรมต่อเนื่อง สถานะข้ามช็อต เบาะแส ขอบอักษรซับ |
| `scene/set.h`, `scene/film.cpp`, `scene/film_<shot>.cpp`, `scene/cast.cpp` | ภาพร่าง เสียง ตารางปาก ซับ มิกซ์ พรีวิว ไฟล์จริง QC |

## เริ่ม

1. งานเดิม: รัน `resume` แล้วทำต่อจากขั้นที่บอก
2. งานใหม่: ถ้าขอแค่ไอเดีย คุยในแชตได้เลย ถ้าจะทำบอร์ดหรือเสียง ให้ถาม **เฉพาะที่ยังไม่รู้** ในข้อความเดียว แล้ว **หยุดรอคำตอบ**
   - ต้องการเสียงพากย์ภาษาอะไรบ้างครับ เลือกไทย อังกฤษ หรือเขมรได้หลายภาษา
   - ต้องการซับไหมครับ ถ้าต้องการ เลือกได้หลายภาษา และเลือกซับฝังภาพ ไฟล์แยก หรือทั้งสองแบบ
   - ถ้ามีหลายภาษา ต้องการไฟล์แยกแต่ละภาษา หรือสองภาษาในภาพเดียวครับ (ถามเมื่อจำเป็น)

   ห้ามเดาว่าภาษาซับเหมือนภาษาเสียง
3. เครื่องใหม่: `doctor` ถ้าขาดเอนจิน ให้ผู้ใช้ชี้ ZIP ของเขา แล้ว `engine --import <zip>`
4. `init "<โปรเจกต์>" --id taxi --title "ขอยืมตัว" --mode twist --voices th-TH --subs km-KH --sub-mode both` แล้วบอกรายชื่อไฟล์ที่จะออก

ค่าเริ่มต้น 90 วินาที 1080×1920 30 fps 2,700 เฟรม เปลี่ยนด้วย `--seconds`

## ขั้นที่ผู้ใช้ตรวจ

จบแต่ละขั้นให้ส่งไฟล์แล้ว **หยุดรอ** เมื่อผู้ใช้บอกว่าผ่าน จึงรัน `approve <project> <stage> --said "<คำของผู้ใช้>"` ห้ามอนุมัติแทน

| ขั้น | ทำ | ส่งให้ดู | stage |
|---|---|---|---|
| A โครงเรื่อง | เขียน `story/outline.md` ตาม [storytelling](references/storytelling.md) | ล็อกไลน์ เหตุแรก คำถาม เบาะแส ภาพจบ ใครรู้อะไรเมื่อไร | `story` |
| B บอร์ด | กรอก [storyboard.json](references/storyboard-schema.md) เขียนฉาก แล้ว `storyboard` | `story/board.html`, `board_sheet.jpg` | `board` |
| C ตัวละครและเสียง | `stills <project> cast` และ `voices --sample` | `cast/*.jpg`, `audio/samples/` | `look` |
| D ตัวอย่าง 8–12 วิ | `voices` แล้ว `sample <project> s01,s24` (ช็อตเปิดกับช็อตเสี่ยงสุด) และ `stills` ใบหน้า | `previews/sample_v*.mp4` | `sample` |
| E พรีวิวเต็ม | `preview` | `previews/v<n>/` พร้อม timecode ที่ควรดู | `preview --version <n>` |
| F ไฟล์จริง | `render` แล้วดูผล `qc` | `final/`, `qc/` | – |

`render` จะปฏิเสธถ้างานเปลี่ยนหลังอนุมัติ ให้ทำพรีวิวใหม่และให้ผู้ใช้ดูอีกครั้ง อย่าหาทางเลี่ยง

## แก้งาน

- แก้ช็อตเดียว: แก้ `film_<shot>.cpp` แล้ว `storyboard --shots s24` ช็อตอื่นใช้ของเดิม
- แก้เฉพาะซับ: แก้ `text` แล้ว `preview` ภาพไม่เรนเดอร์ใหม่
- แก้เสียง: `voices --lines l03 --again` แล้วดูคำเตือนเวลา ปาก และซับ
- เปลี่ยนภาษา: `set <project> --voices … --subs …`

## ก่อนส่งภาพทุกครั้ง

เปิดภาพดูจริงและเทียบกับ [visual-direction](references/visual-direction.md) แก้ก่อนส่ง แล้วบอกสั้น ๆ ว่าแก้อะไร ผล QC ไม่แทนการดูภาพ

## อ่านเมื่อใช้

- เล่าเรื่องและจังหวะ: [storytelling](references/storytelling.md)
- ภาพ แสง กล้อง กระจก: [visual-direction](references/visual-direction.md)
- สีหน้า น้ำหนัก มือจับ รถ ลม ผม ผ้า จังหวะกล้อง: [animation](references/animation.md)
- เสียงและปาก: [voice-lipsync](references/voice-lipsync.md)
- ซับสามภาษา: [subtitles](references/subtitles.md)
- เขียนฉาก C++ ระบบปฏิบัติการ Blender: [engine-and-platforms](references/engine-and-platforms.md)
- ตัวอย่างลุคสว่าง ดนตรี และเอฟเฟกต์ครบ: `examples/rail-broom/` (10.2 วิ 3 ช็อต) เริ่มจากตัวนี้เมื่อไม่มีเหตุให้มืด
- ตัวอย่างอื่น: `examples/ice-cart/` (10.5 วิ 3 ช็อต) และ `examples/borrowed-body/` (บอร์ด 90 วิ 24 ช็อต มีกระจกจริง)

## ข้อห้าม

- ใช้เรื่อง ตัวละคร ชุด และฉากใหม่ ห้ามลอกคลิปอ้างอิง
- ห้ามเลียนเสียงคนจริง ห้ามใส่รหัสลับในโปรเจกต์
- บริการเสียงที่มีค่าใช้จ่าย: แจ้งยอดและรอคำอนุมัติก่อน
- ห้ามเรียกภาพนิ่งหรือวิดีโอเงียบว่างานเสร็จ บอกสิ่งที่ยังไม่ได้ตรวจตรง ๆ
