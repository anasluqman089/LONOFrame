# LONOFrame

An ultra-low-power digital photo frame powered by the **Seeed Studio XIAO ESP32-S3 Plus** and a bare **3.6-inch Waveshare E Ink Spectra 6 (E6)** 6-color display (`600 × 400` pixels).

Designed to mount as a standard **USB-C Mass Storage drive** for drag-and-drop photo library uploads and automatically cycle through images every **12 hours** using deep sleep.

---

## Key Features

- **Full-Color Paper-Like Display:** Drives a bare 3.6" E Ink Spectra 6 (`600 × 400`, 6-color pigment) panel directly via an integrated 50-pin 0.5 mm ZIF FPC connector and dual-inductor high-voltage boost/charge-pump circuit (`±20V`).
- **USB-C Drag-and-Drop Photo Library:** Native USB OTG on the XIAO ESP32-S3 Plus exposes the onboard 16MB flash partition (`~12MB` user storage, holding ~90–100 packed color images) as a removable USB drive when connected to a computer (`VBUS` sense on `D10`).
- **Months-Long Battery Life:** High-side `AO3401A` P-MOSFET power gating (`PWR` on `D0`) completely disconnects power to the e-paper driver and boost rails during 12-hour deep sleep cycles, running 6–10+ months on a 650mAh LiPo cell.
- **Side-Mounted Controls:** Two right-angle SMD tactile switches (`B3U-3000P`) on the PCB edge provide instant manual photo skip/wake (`SW1` on `D9`) and hardware reset (`SW2` on `EN`).
- **Integrated LiPo Charging:** Uses the XIAO ESP32-S3 Plus's built-in 100mA LiPo charger (`J2` JST-PH 2.0mm) and internal `ADC_BAT` voltage divider.

---

## BOM


| Part | Type | Quantity | Unit price (USD) | Line total (USD) | Link | Vendor | Funding | Notes |
| :--- | :--- | :---: | :---: | :---: | :--- | :--- | :--- | :--- |
| CL21A475KAQNNNE 4.7uF 25V | Part | 3 | 0.0196 | 0.0588 | [LCSC](https://www.lcsc.com/product-detail/C1779.html?s_z=n_q_CL21A475KAQNNNE) | LCSC | Grant | |
| CL31A107MQHNNNE 100uF 6.3V | Part | 1 | 0.0789 | 0.0789 | [LCSC](https://www.lcsc.com/product-detail/C15008.html?s_z=n_q_CL31A107MQHNNNE) | LCSC | Grant | |
| CL10B474KA8NNNC 470nF 25V | Part | 2 | 0.084 | 0.168 | [LCSC](https://www.lcsc.com/product-detail/C1623.html?s_z=n_q_CL10B474KA8NNNC%2520) | LCSC | Grant | |
| CL21A106KAYNNNE 10uF 25V | Part | 10 | 0.0222 | 0.222 | [LCSC](https://www.lcsc.com/product-detail/C15850.html?s_z=n_q_CL21A106KAYNNNE) | LCSC | Grant | |
| CL10A105KB8NNNC 1uF 50V | Part | 6 | 0.0087 | 0.0522 | [LCSC](https://www.lcsc.com/product-detail/C15849.html?s_z=n_q_CL10A105KB8NNNC) | LCSC | Grant | |
| CL10A225KO8NNNC 2.2uF 16V | Part | 1 | 0.0089 | 0.0089 | [LCSC](https://www.lcsc.com/product-detail/C23630.html?s_z=n_q_CL10A225KO8NNNC) | LCSC | Grant | |
| CC0603KRX7R9BB104 100nF 50V | Part | 2 | 0.0045 | 0.009 | [LCSC](https://www.lcsc.com/product-detail/C14663.html?s_z=n_q_CC0603KRX7R9BB104) | LCSC | Grant | |
| MBR0530 | Part | 4 | 0.0203 | 0.0812 | [LCSC](https://www.lcsc.com/product-detail/C5204746.html?s_z=n_q_MBR0530) | LCSC | Grant | |
| FPC-05FB-50PH20 | Part | 1 | 0.3432 | 0.3432 | [LCSC](https://www.lcsc.com/product-detail/C2856838.html?s_z=n_q_FPC-05FB-50PH20) | LCSC | Grant | |
| XY-S2B-PH-SM4-TB | Part | 1 | 0.0472 | 0.0472 | [LCSC](https://www.lcsc.com/product-detail/C54582899.html?s_z=n_q_XY-S2B-PH-SM4-TB) | LCSC | Grant | |
| CD43-100M 10uH 1.15A | Part | 2 | 0.022 | 0.044 | [LCSC](https://www.lcsc.com/product-detail/C18734467.html?s_z=n_q_CD43-100M) | LCSC | Grant | |
| BLM18PG121SN1D | Part | 2 | 0.0153 | 0.0306 | [LCSC](https://www.lcsc.com/product-detail/C14709.html?s_z=n_q_BLM18PG121SN1D) | LCSC | Grant | |
| AO3400A | Part | 1 | 0.078 | 0.078 | [LCSC](https://www.lcsc.com/product-detail/C20917.html?s_z=n_q_AO3400A) | LCSC | Grant | |
| AO3401A | Part | 2 | 0.0795 | 0.159 | [LCSC](https://www.lcsc.com/product-detail/C15127.html?s_z=n_q_AO3401A) | LCSC | Grant | |
| S8050 | Part | 1 | 0.0079 | 0.0079 | [LCSC](https://www.lcsc.com/product-detail/C916390.html?s_z=n_q_x_S8050) | LCSC | Grant | |
| 0603WAF200LT5E 0.2R | Part | 2 | 0.0039 | 0.0078 | [LCSC](https://www.lcsc.com/product-detail/C79773.html?s_z=n_q_0603WAF200LT5E) | LCSC | Grant | |
| 0603WAF1004T5E 1M | Part | 3 | 0.0016 | 0.0048 | [LCSC](https://www.lcsc.com/product-detail/C22935.html?s_z=n_q_0603WAF1004T5E) | LCSC | Grant | |
| 0603WAF1002T5E 10k | Part | 1 | 0.0017 | 0.0017 | [LCSC](https://www.lcsc.com/product-detail/C25804.html?s_z=n_q_0603WAF1002T5E) | LCSC | Grant | |
| 0603WAF1003T5E 100k | Part | 1 | 0.002 | 0.002 | [LCSC](https://www.lcsc.com/product-detail/C25803.html?s_z=n_q_0603WAF1003T5E) | LCSC | Grant | |
| 0603WAF0000T5E 0R | Part | 5 | 0.002 | 0.01 | [LCSC](https://www.lcsc.com/product-detail/C21189.html?s_z=n_q_0603WAF0000T5E%2520) | LCSC | Grant | |
| 0603WAF4702T5E 47k | Part | 2 | 0.0034 | 0.0068 | [LCSC](https://www.lcsc.com/product-detail/C25819.html?s_z=n_q_0603WAF4702T5E) | LCSC | Grant | |
| 0603WAF8202T5E 82k | Part | 1 | 0.0022 | 0.0022 | [LCSC](https://www.lcsc.com/product-detail/C23254.html?s_z=n_q_0603WAF8202T5E) | LCSC | Grant | |
| B3U-3000P | Part | 2 | 0.3733 | 0.7466 | [LCSC](https://www.lcsc.com/product-detail/C963349.html?s_z=n_q_B3U-3000P) | LCSC | Grant | |
| JLCPCB 2-layer PCB | PCB | 1 | 4.00 | 4.00 | | JLCPCB | Grant | |
| JLCPCB PCB Assembly Services | PCB | 1 | 35.12 | 35.12 | | JLCPCB | Grant | |
| JLCPCB Shipping Fee | Shipping | 1 | 9.40 | 9.40 | | JLCPCB | Grant | |
| Legion 3D Printing | 3D printed | 1 | 10.00 | 10.00 | | Legion | Grant | |
| Waveshare Bare 3.6inch E Ink Spectra 6 (E6) Full color E-Paper Display, 600×400 Pixels, SPI Communication | Part | 1 | 33.00 | 33.00 | [Waveshare](https://www.waveshare.com/3.6inch-e-paper-hat-plus-e.htm?sku=32651) | Waveshare | Grant | |
| Waveshare Shipping Fee | Shipping | 1 | 10.00 | 10.00 | | Waveshare | Grant | |
| Xiao ESP32 S3 Plus | Part | 1 | 7.90 | 7.90 | [AliExpress](https://www.aliexpress.com/item/1005011863111713.html) | AliExpress | Grant | |
| 16x 3x1mm Neodynium Magnet | Part | 1 | 1.40 | 1.40 | [AliExpress](https://www.aliexpress.com/item/1005012007043209.html) | AliExpress | Grant | |
| 3.7V 303562 650mah Lipo Battery | Part | 1 | 5.00 | 5.00 | [AliExpress](https://www.aliexpress.com/item/1005013081811626.html) | AliExpress | Paying myself | |
| **Total** | | | | **117.9908** | | | | |
| **Grant total** | | | | **112.9908** | | | | |

---
## Hardware Architecture & Pinout

### XIAO ESP32-S3 Plus Pin Mapping

| XIAO Pin | ESP32-S3 GPIO | Net Label | Function |
| :--- | :--- | :--- | :--- |
| **D0** | GPIO1 | `PWR` | High-side P-MOSFET (`Q4`) power gate enable (`HIGH` = ON) |
| **D1** | GPIO2 | `EPD_RST` | E-Paper hardware reset (`J1` Pin 28) |
| **D2** | GPIO3 | `EPD_BUSY` | E-Paper busy status input (`J1` Pin 29) |
| **D3** | GPIO4 | `EPD_DC` | E-Paper Data/Command select (`J1` Pin 30) |
| **D4** | GPIO5 | `EPD_CS` | E-Paper SPI Chip Select (`J1` Pin 31) |
| **D5** | GPIO6 | `EPD_SCK` | SPI Clock (`J1` Pin 32) |
| **D6** | GPIO43 | `EPD_DIN` | SPI MOSI Data Out (`J1` Pin 33) |
| **D9** | GPIO8 | `BTN_NEXT` | Side push button `SW1` to `GND` (manual skip & RTC wake) |
| **D10** | GPIO9 | `MODE` | USB `VBUS` detection via `47kΩ / 82kΩ` divider (~3.18V `HIGH`) |
| **EN** | CHIP_PU | `RST` | Side push button `SW2` to `GND` (hardware reset) |
| **3V3** | — | `+3V3` | Regulated 3.3V input to `Q4` P-MOSFET Source |
| **VBAT** | — | `VBAT` | LiPo battery positive terminal (`J2` Pin 2) |

### Key Sub-Circuits
1. **High-Side Power Gate (`Q3`, `Q4`):** `S8050` NPN + `AO3401A` P-MOSFET isolates `+3V3` from `3V3_OUT` (`EPD_3V3` and `V_B`) during deep sleep.
2. **Dual-Inductor Booster & Charge Pump (`L1`, `L4`, `Q1`, `Q2`, `D1`–`D4`):** Generates `VGH`, `VGL`, `VPC`, and multi-level `VSH`/`VSL` rails required by Spectra 6 panels.
3. **4-Wire SPI Selection:** `BS0` (`J1` Pin 26) and `BS1` (`J1` Pin 27) are tied to `GND`.

---

## Assembly & Bring-Up Checklist

1. **Solder the XIAO ESP32-S3 Plus (`U1`):** Ensure the rectangular PCB cutout (`Edge.Cuts`) clears the underside 30-pin B2B connector on the XIAO Plus so the castellated edges sit flush on the top pads.
2. **Verify Power Rails First:** Before inserting the 50-pin display ribbon cable, power the board via USB-C, drive `PWR` (`D0`) `HIGH`, and verify `3V3_OUT` (~3.3V), `VGH`, and `VGL` at `TP1`–`TP4`.
3. **Check LiPo Polarity:** Confirm the red (`+`) and black (`-`) wires on your JST-PH 2.0mm battery plug match `VBAT` and `GND` on `J2` before connecting.
4. **Insert Display Ribbon:** Lift the flip-top latch on `J1` (`FPC-05FB-50PH20`), slide the 50-pin flex cable fully in, and lock the actuator down.

---

## Firmware Behavior Overview

- **USB-C Connected (`MODE == HIGH`):** Keeps display powered down, mounts the internal FATFS partition as a **USB Mass Storage Class (MSC)** drive so images can be added/deleted directly from a PC or Mac.
- **Battery Mode (`MODE == LOW`):**
  1. Wakes from deep sleep (12-hour RTC timer or `SW1` button press).
  2. Sets `PWR` (`D0`) `HIGH` to power on the display rail.
  3. Reads the next pre-dithered `600 × 400` 6-color bitmap from flash (tracking index in RTC memory).
  4. Refreshes the Spectra 6 panel via SPI (`SCK=D5`, `MOSI=D6`, `CS=D4`, `DC=D3`, `RST=D1`, `BUSY=D2`).
  5. Sets `PWR` (`D0`) `LOW` and enters deep sleep for `43,200` seconds (12 hours).

---

## Firmware Upload

### Arduino IDE setup

1. Install **Arduino IDE 2.x**.
2. Add the Espressif boards package:
   - Open **File > Preferences**.
   - Add `https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json` to **Additional boards manager URLs**.
   - Open **Tools > Board > Boards Manager**, search for **esp32**, and install **esp32 by Espressif Systems** (version 3.x or newer).
3. Select **Tools > Board > ESP32 Arduino > XIAO_ESP32S3_PLUS**.
4. Select these board options:
   - **USB Mode: USB-OTG (TinyUSB)** or **TinyUSB**.
   - **USB CDC On Boot: Disabled**.
   - **Partition Scheme: 16M Flash (2MB APP/12.5MB FATFS)**.
   - **Flash Size: 16MB**.
   - **PSRAM: OPI PSRAM**, if exposed by the installed board package.

### First upload

1. Connect the frame to a computer with a data-capable USB-C cable.
2. Hold the reset button if the board is not detected, then select the ESP32-S3 serial port under **Tools > Port**.
3. Click **Upload**. Arduino IDE may reset the XIAO to enter bootloader mode.
4. Open **Tools > Serial Monitor** at `115200` baud to verify startup.

The custom partition table reserves two OTA app slots and an `ffat` partition for image storage. The first battery boot and the first host format are used to prepare the FAT volume.

### Prepare images

The firmware reads packed E6 data files with the `.EPD` extension:

- Resolution: exactly `400 × 600` pixels
- Packed format: 2 pixels per byte
- Data size: exactly `120,000` bytes
- Pixel values:
  - `0x0` black
  - `0x1` white
  - `0x2` yellow
  - `0x3` red
  - `0x5` blue
  - `0x6` green
- The high nibble contains the first pixel and the low nibble contains the second pixel.

For example, `0x01 0x23 0x56` stores white/black, yellow/red, and blue/green pairs.

Keep up to 10 `.EPD` files in the drive root. Names are sorted alphabetically; each 12-hour wake or `SW1` press advances to the next image.

### Upload photos

1. Connect USB-C while the frame is awake or in deep sleep.
2. Wait for `LonoFrame` to appear as a removable drive.
3. Copy up to 10 `.EPD` files to the drive root.
4. Safely eject or unmount the drive before disconnecting.
5. Disconnect USB-C and power the frame from the LiPo battery.

On battery power, the XIAO reads the next `.EPD` file, refreshes the display, gates off the e-paper power rail, and sleeps for 12 hours. Pressing `SW1` wakes the frame and advances to the next image immediately.

## Cad Design

[Onshape](https://cad.onshape.com/documents/ebcf4cb31520467269dc91ac/w/fb70aaa755e6a3399f8ecfb3/e/3b2296f2b8d2df9e19b1b2b8?renderMode=0&uiState=6b28e6109edc1918a734fda0)

## Schematics
<img width="917" height="411" alt="image" src="https://github.com/user-attachments/assets/5ea4de34-85c4-4bb4-af60-18ce6e5a6491" />

## PCB Design
<img width="636" height="475" alt="image" src="https://github.com/user-attachments/assets/233de192-6724-4838-ac11-1dd6e87665da" />

<img width="760" height="619" alt="image" src="https://github.com/user-attachments/assets/b391886c-0195-4b27-b589-3f8b9c798560" />

## Enclosure

<img width="677" height="517" alt="image" src="https://github.com/user-attachments/assets/02535c54-94b1-4869-8a7e-2fe3b7f77b1d" />

<img width="738" height="480" alt="image" src="https://github.com/user-attachments/assets/2f815694-023f-4411-bdac-b8880596b878" />


