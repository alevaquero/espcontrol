---
title: "Elecrow CrowPanel Advanced 5\" ESP32-P4 Home Assistant Setup"
description:
  EspControl on the Elecrow CrowPanel Advanced 5-inch ESP32-P4 - an 800x480 touchscreen with 12 cards, powered by ESP32-P4.
---

# 5-inch Elecrow CrowPanel Advanced ESP32-P4

The **Elecrow CrowPanel Advanced 5" ESP32-P4 HMI AI Display** is a 5-inch 800 × 480 IPS touchscreen powered by an **ESP32-P4** processor, with WiFi through an ESP32-C6 co-processor. EspControl shows it as an **800 × 480 landscape** panel by default; rotate it to 90° or 270° in [Display settings](/settings/display) for a portrait layout.

This firmware targets **ESP32-P4 v1.x silicon**, which Elecrow's own firmware uses for this board. If unsure, run `esptool --port YOUR_SERIAL_PORT chip-id` before installing. The board's speaker and microphones are not used yet. Physical device validation is still in progress.

## Card Grid

<!--@include: ../generated/screens/crowpanel-p4-5-grid.md-->

In portrait the same 12 cards are arranged as 3 columns by 4 rows.

## Install

Turn the board on with its power switch, connect a USB-C data cable, then click the button below.

<!--@include: ../generated/screens/crowpanel-p4-5-install.md-->

For a full walkthrough including WiFi setup and Home Assistant pairing, see the [Install guide](/getting-started/install).

## ESPHome Manual Setup

If you use ESPHome and prefer to compile firmware yourself:

```yaml
substitutions:
  name: "hallway-screen"
  friendly_name: "Hallway Screen"

wifi:
  ssid: !secret wifi_ssid
  password: !secret wifi_password

packages:
  setup:
    url: https://github.com/jtenniswood/espcontrol/
    file: devices/crowpanel-advanced-p4-5/packages.yaml
    refresh: 1sec
```

After flashing, check boot, Wi-Fi setup, Home Assistant pairing, touch alignment in all four rotations, brightness, and a firmware update before relying on the panel.
