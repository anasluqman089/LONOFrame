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

