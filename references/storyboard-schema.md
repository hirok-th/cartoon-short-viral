# storyboard.json

ตรวจอย่างเดียว: `storyboard <project> --check` แบบเปล่าอยู่ใน `templates/storyboard.json` ตัวอย่างเต็มอยู่ใน `examples/borrowed-body/story/storyboard.json`

## characters

`body_id` ร่าง · `voice_id` เสียง · `name` · `slot` หนึ่งในสี่ช่องของเอนจิน (`gus ivy leo max`) · `voice_type` (`male`/`female`) เลือกเสียงเริ่มต้น เรื่องสลับร่างเก็บจิตไว้ใน `state_in`/`state_out` เช่น `"chai_mind"`

## shots

ช่วงเฟรมเป็น `[start, end)` ต่อกันสนิท เริ่ม 0 จบเท่า `total_frames`

| ช่อง | ความหมาย |
|---|---|
| `id` | ตรงกับ `film_<id>.cpp` และชื่อใน `joinShots` |
| `goal` | คนดูถามหรือเข้าใจอะไร |
| `first`, `last` | ภาพแรก ภาพท้าย |
| `blocking`, `camera`, `action`, `acting`, `costume`, `light`, `props`, `sound`, `cut` | ตามชื่อ `action` ต้องมีเหตุ `props` ต้องบอกจุดสัมผัส |
| `pass_if` | เงื่อนไขที่ตรวจด้วยตาได้ |
| `clues` | `[{"id", "role"}]` role: `plant` → `remind` → `payoff` จ่ายโดยไม่เคยวางไม่ได้ |
| `state_in`, `state_out` | ค่าที่ชื่อเดียวกันต้องตรงกันข้ามช็อต |
| `board_at` | วินาทีในช็อตที่ให้วาดเพิ่มจากภาพแรกและท้าย |
| `mirror` | `true` เมื่อใช้ `viral::mirror` |
| `blur` | เบลอตอนสะบัดกล้อง `[[เฟรมแรก, เฟรมท้าย, มุม, รัศมีต้น, รัศมีท้าย]]` นับในช็อต มุม 0 คือแนวนอน รัศมีเป็นพิกเซลของภาพ 1080 |
| `dark` | `true` เมื่อความมืดเป็นความตั้งใจ QC จะไม่เตือน |

## lines

`id`, `shot`, `voice_id`, `body` (ปากที่ขยับ ไม่ใส่เมื่อเป็นผู้บรรยาย), `rest` (ปากตอนเงียบ), `start`, `end` (เฟรมของทั้งเรื่อง), `sub_y`, `text.<locale>` เป็นข้อความ หรือ `{"show", "say"}`

## sfx

`{"synth", "file" หรือ "music", "at": เฟรม, "seconds", "gain": dB}` รายชื่อเสียงและดนตรีอยู่ใน [voice-lipsync](voice-lipsync.md)
