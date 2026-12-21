---
title: "LonoFrame"
github: "https://github.com/anasluqman089/LONOFrame"
description: "A small picture frame that you can upload 10 picture using a usb connection and it cycle it every 12 hours"
created_at: "2026-12-20"
total_time: "2h 6m"
---

# December 20, 2026: Entry 1 - Schematics and PCB design

_Hello everyone!_

LonoFrame is a small picture frame that uses a XIAO ESP32 S3 Plus and it cycle 10 picture every 12 hours. The pictue is stored inside the flash but the XIAO ESP32 S3 Plus only have 16MB of flash and plus the code and library, it can only store compressed .jpeg picture. It uses a 3.6inch E Ink Spectra 6 display.

-----
-----

## Schematics

![](https://fabricate.hackclub-assets.com/38aff38de6a85a8e72d92c87b7442f1276cf134b58058e2769187dd1b54d8ba1/image-png/image.png)

This is the **MCU** and the **FPC connector**

---

![](https://fabricate.hackclub-assets.com/0466d7f7500098db42d5fec2899c35d46ebf915935a3ed9404ad54c33a6a7456/image-png/image.png)

![](https://fabricate.hackclub-assets.com/d0aa27414985282b00e109252c8b85c4b011e3a246aee26bbd245cd58445bf9b/image-png/image.png)

This is the **Dual-Inductor Booster**

---

![](https://fabricate.hackclub-assets.com/307c0a4a704a13884a300a09e52c3d82305333c864cfa2f8182a0482973b9ba1/image-png/image.png)

This is the **High-Side P-MOSFET Power Switch** for the ESP32 completely cut 3.3V power to the booster during deep sleep

_Note : _ I use the [official Waveshare 3.6 e-Paper Hat](https://files.waveshare.com/wiki/3.6inch_e-Paper_HAT%2B_E/3.6inch_e-Paper_HAT%2B_Schematic.pdf) to make the schematics
-----
-----

## PCB Design

![](https://fabricate.hackclub-assets.com/a74fa9b38d6c3ecc6e23eb1b082335a02d2ab41bdb9a40d5630dcbba54b41ed7/image-png/image.png)

![](https://fabricate.hackclub-assets.com/9d0e3f05db91a9f0078f3b75b33218f3f395232e0248d8475d937df9174b9d00/image-png/image.png)

The PCB uses 2 layer. The placement is a bit messy for me. I wanted to use a 4 layer board but I think two layer is enough

that is all from me!

**Total time spent: 48m**

# December 21, 2026: Entry 2 - Enclosure design

_Hello Everyone!_

Today I have designed the enclosure for the picture frame. At first I though of using two part but because if I do two part than there is no way to insert the E paper diplay, I was forced to use three parts

---
---

## First part

![](https://fabricate.hackclub-assets.com/0cf7b11fff75846619dbe0d5a30fb01601cc9337cf0b81bdbef0cc2abf41e3bf/image-png/image.png)

![](https://fabricate.hackclub-assets.com/c0da48ee33fb1b46e35650168eb515e13fe972e6d16a2dd522d60bcf2bc0621d/image-png/image.png)

This part hold the PCB and battery in place. The is also a hole for the USB C. I want to make the button not easily to be accesible but easy to debug so ou cant press it with your hand but you need to use a long stick to press it.

---

## Second Part

![](https://fabricate.hackclub-assets.com/9e6fcfe186919e335b5682194a3887fbff5039df9462de24e38174342dec04fb/image-png/image.png)

![](https://fabricate.hackclub-assets.com/4218d7eef5e5669026d0256cc033832392cc973b97053e1c4ac1e212b33070ac/image-png/image.png)

Thiis part hold the e paper display in place using double sided tape. There is circular hole to save some filament and there is a section so that the e paper display can be connected to the fpc connector. It will be mounted to the first part using a M2 screw. There is also slot fr 3x1mm Neodynium magnet.

---

## Third Part

![](https://fabricate.hackclub-assets.com/4c8473d6b15f36025ea9cf3873eedb25bfafb27ddf6a9c4968885b15ee467292/image-png/image.png)

![](https://fabricate.hackclub-assets.com/7cee7064208025882f296bc1d9684b1aeef3c759dcc5cd9de33a73cf06cdbe51/image-png/image.png)

![](https://fabricate.hackclub-assets.com/e6065a5b378335daedb2270bebe274ef6a3e212c57833300e7f30a7f2eae00e1/image-png/image.png)

This third part is the frame. There is also a 3x1mm Neodynium magnet slot to be mounted to the second part. vbecause it uses a neodynium magnet, its easy to change the fram later to match your vibes.

---
---

That is all from me today!

**Total time spent: 1h 12m**

# December 21, 2026: Entry 3 - Small Modification

_Hello everyone!_

So I want to use JLCPCB PCBA services but because the shape doesnt match the JLCPCB PCBA minimum specifications so I need to make it square. But the enclosure is still the same so this is not really a big major changes. 

![](https://fabricate.hackclub-assets.com/67f69ff1c575f8ad1d28b61d02ce9422208ad56fe544460b61c27057ab08f8ee/image-png/image.png)

**Total time spent: 6m**
