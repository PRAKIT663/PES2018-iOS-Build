# ฐานสำหรับพอร์ตเกม Xbox 360 เกมถัดไป

สถานะนี้ถูกเก็บไว้ที่ branch `base/pes2018-v1` (อย่า push ทับ branch นี้) (Golazo 360 build 5: หน้าหลักแบบ C, ปุ่มแบบ C, ระบบเปิดใช้งานของตัวเอง)

## ส่วนที่ใช้ซ้ำได้กับเกมอื่น
| ส่วน | ไฟล์ | หมายเหตุ |
|---|---|---|
| Workflow บิลด์ | `.github/workflows/build.yml` | รับไฟล์เกมจาก secret `GAME_URL` เท่านั้น · ส่ง IPA เข้ารีโปส่วนตัว (`RELEASE_REPO` + `RELEASE_TOKEN`) · ZIP ใส่รหัส AES-256 (`ARTIFACT_PASSWORD`) · cache โค้ดที่คอมไพล์แล้ว |
| ระบบแบรนด์ | `brand/apply.py` | แก้ซอร์สต้นทางแบบ "ต้องเจอตรง 1 ที่" ถ้าต้นทางเปลี่ยน บิลด์จะหยุด ไม่ออกแอปครึ่งๆ กลางๆ |
| ระบบเปิดใช้งาน | `brand/GolazoActivation.h`, `brand/golazo-activation.png` | ใช้ issuer Cloudflare ตัวเดิม · keychain แยกต่อแอป (เปลี่ยนชื่อ service ต่อเกม) |
| ไอคอน / ภาพ | `brand/icon/*`, `brand/AppIcon-1024.png`, `brand/launcher.jpg` | ทำใหม่ต่อเกม |
| หน้าหลักแบบ C | `brand/src/LauncherC.inc` | ผูกกับตัวแปรของแอป PES (ปุ่ม/แท็ก) ต้องปรับตามแอปของเกมใหม่ |
| ปุ่มแบบ C | `brand/src/TouchIcons.inc`, `brand/src/touch_edits.txt` | ไอคอนเป็นท่าฟุตบอล เกมอื่นต้องวาดไอคอนใหม่ |

## ส่วนที่เป็นของ PES 2018 เท่านั้น
- ตัวเกมที่รันได้มาจาก `jamesmith97/pes2018-ios` (GPL-3.0) ซึ่ง recompile `default.xex` ของ PES 2018 โดยเฉพาะ
- เกมอื่นต้องมีโปรเจกต์ recompile ของเกมนั้นเอง (เช่น WWE SvR 2011: `Ke619/WWE-SvR11-IOS`) แล้วค่อยเอา workflow + brand ชุดนี้ไปครอบ
- ค่า SHA-256 ของ `default.xex`, ชื่อไฟล์, bundle id และเครดิตใน About ต้องเปลี่ยนต่อเกม

## เริ่มเกมใหม่
1. สร้างรีโปใหม่ (public) สำหรับ workflow และรีโปส่วนตัวสำหรับ IPA
2. คัดลอก `.github/workflows/build.yml` และ `brand/` จาก branch `base/pes2018-v1`
3. เปลี่ยน checkout ต้นทางเป็นโปรเจกต์ของเกมใหม่ (pin commit) และแก้ anchor ใน `apply.py` ให้ตรงกับซอร์สใหม่
4. ตั้ง secrets: `GAME_URL`, `RELEASE_REPO`, `RELEASE_TOKEN`, `ARTIFACT_PASSWORD`
