# วิธีติดตั้งไลบรารี POP32ENC

## ขั้นตอนการติดตั้ง

1. เปิด **Arduino IDE**
2. ไปที่เมนู **Sketch > Include Library > Add .ZIP Library...**
3. เลือกไฟล์ `POP32ENC.zip` ที่ดาวน์โหลดมา
4. รอจนขึ้นข้อความติดตั้งสำเร็จ ถ้า IDE ค้างให้ปิดแล้วเปิดใหม่
5. ทดสอบโดยไปที่ **File > Examples** แล้วเลื่อนลงไปหา **POP32ENC** จะมีตัวอย่างสเก็ตช์ (`POP32ENC_Example`) ให้เปิดใช้งานได้ทันที

## ข้อควรระวัง

- **ห้ามแตกซิปแล้วก็อปโฟลเดอร์ไปวางเอง** เพราะโครงสร้างโฟลเดอร์ต้องตรงตามรูปแบบไลบรารีของ Arduino (มีไฟล์ `library.properties` และโฟลเดอร์ `src/`) ให้ใช้เมนู Add .ZIP Library ที่ IDE จัดการให้เท่านั้น
- ถ้าเคยติดตั้งไลบรารีชื่อ POP32ENC ไว้ก่อนแล้ว ให้ลบโฟลเดอร์เก่าออกจาก `Documents/Arduino/libraries/` ก่อน แล้วค่อยติดตั้งเวอร์ชันใหม่ ไม่งั้น Arduino IDE อาจใช้ไฟล์เก่าซ้ำ

## การใช้งานเบื้องต้น

```cpp
#include <POP32ENC.h>

void setup() {
  encoder(0);    // เริ่มนับ encoder ที่ขา PA0 (logical pin 0)
  encoder(22);   // เริ่มนับ encoder ที่ขาดิจิทัล 22
}

void loop() {
  unsigned int count0  = readEnc(0);
  unsigned int count22 = readEnc(22);

  // resetEnc(0);   // รีเซ็ตค่านับกลับเป็น 0
}
```

## ตารางขา (Pin mapping)

| Logical pin | ขาจริง |
|---|---|
| 0 | PA0 |
| 1 | PA1 |
| 2 | PA2 |
| 3 | PA3 |
| 4 | PA4 |
| 5 | PA5 |
| 6 | PA6 |
| 7 | PA7 |
| 8 | PB0 |
| 22 | Digital pin 22 |
| 23 | Digital pin 23 |

## ฟังก์ชันที่ใช้ได้

| ฟังก์ชัน | คำอธิบาย |
|---|---|
| `encoder(pin)` | เริ่มนับที่ `pin` (logical) คืนค่าที่นับได้ปัจจุบัน |
| `encoder(pin, preload)` | เหมือนด้านบน แต่กำหนดค่าเริ่มต้นเป็น `preload` |
| `readEnc(pin)` | อ่านค่าที่นับได้ของ `pin` |
| `resetEnc(pin)` | รีเซ็ตค่านับของ `pin` กลับเป็น 0 |  
