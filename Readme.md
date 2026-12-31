# ZMK board definition for DYA2 keyboard

DYA2 キーボードの定義レポジトリです。
`このテンプレートを使用する` (`Use this template`) からレポジトリをクローンすることで、キーマップやパラメータのチューニングができます。
クローンしたレポジトリは [keymap-editor](https://nickcoutsos.github.io/keymap-editor/) での編集にも対応しています。

This repository contains ZMK board definition for DYA2 keyboard.
You can configure keymap and tune parameters by forking this repository.
This repository supports [keymap-editor](https://nickcoutsos.github.io/keymap-editor/) to edit keymap from web UI.

## Getting started

1. Clone this repository by "Use this template" button in github.
2. Edit files under `config` directory as you like. Please check [ZMK official document](https://zmk.dev/docs/customization)
   - keymap is defined in `dya2.keymap`
3. Build firmware on github actions or in your local PC as described in below.

## Magnetic Jade REV 1.1 (experimental)

Update both halves together. Hall Studio can display per-switch release noise
and calibration problems. Saving just the valid switches preserves the other
endpoints. Each half still needs complete calibration before it sends keys.
Individual extra bindings can use an exclusive 1–250 ms decision window.

For the SC4823S6-TR board with 22 kΩ SLEEP pull-ups, use two XIAO nRF52840
Plus controllers. Flash **jade_left.uf2** on the BLE peripheral and choose
one right central image from the CI artifact. All images support JIS and US.

| Right central image | PMW3610 trackball | Studio |
| --- | --- | --- |
| `jade_right_trackball.uf2` | On | Hold TR1 for 1 s or use SWL34 after calibration |
| `jade_right_trackball_studio_unlocked.uf2` | On | Always unlocked for testing |

The trackball images use the standard `right-trackball` snippet with SPI0
on D5 (clock), D8 (data), D9 (interrupt) and D10 (chip select). The initial
resolution is 600 CPI. Use a locking image for everyday use.

### Stock modules and layers

Both halves support the custom settings relay. The right central exposes the
stock Studio modules for BLE management, device info, watchdog, settings,
input streaming, physical layouts, runtime input processors and Fast Keymap.
You can also configure runtime combos, macros and tap dances.

OS detection and default layer selection use Base (0), Win (1), Mac (2),
iOS (3) and Linux (4). Config (5), automatic Mouse (6) and Scroll (7)
use the same indices as the standard firmware. Layers 1–7 start transparent
so existing Jade bindings, including TR1 for unlock, work until you edit
them in Studio. Assign a layer switch to layer 7 to use trackball scrolling.

When upgrading from the earlier experimental Jade builds, update both
halves together. Back up your calibration and record your keymap and
per-key overrides first. The new firmware uses CRC16 behavior IDs and
larger settings pages. On the old firmware, clear custom key bindings
and per-key Hall overrides before flashing, then recreate them in Studio
and the Hall app. Old overrides can prevent new settings from saving.
The Hall calibration endpoints are stored separately.

### Choose the switch layout

JIS is the default. To switch layouts, connect the right half to ZMK Studio,
hold TR1 on the right for one second to unlock, release it, select **JIS**
or **US** under physical layouts and save. The central sends the selection
to the left half over BLE, including on reconnect. Only the selected
layout's slots are scanned. You can change layouts without reflashing.

| Layout | Left switches | Right switches | Positions per layer |
| --- | ---: | ---: | ---: |
| JIS | 34 | 40 | 82 |
| US | 33 | 39 | 80 |

Each layout includes eight single-stage touch inputs. When upgrading from
an experimental left-central image, update **both** halves. The split roles,
Web IDs and position counts changed. Reset previous Studio keymap edits on
upgrade. Old Hall overrides are discarded. If the halves still have old bonds and cannot
reconnect, reset split pairing on both sides.

Both halves support BLE and the standard single-wire split on D1 (P0.03).
The half-duplex UART runs at 19,200 baud. D6 and D7 remain dedicated to
the shift register.
Keep the original targets and `config/dya2.keymap` for non-magnetic boards.

<details>
<summary>Hall sensor wiring and scan order</summary>

Jade defaults to a three-sample median and light smoothing (mode 2).
The target period between scan starts is 2 ms during use and 4 ms after one second at
rest. Rapid Trigger is off by default. See [Hall Scan tuning](https://github.com/cormoran/zmk-driver-hall-scan#tune-travel-and-rapid-trigger)
for response curves, dead zones and per-key Rapid Trigger settings.
Thanks to [cr3eperall](https://github.com/cr3eperall/zmk-feature-hall-effect)
for the MIT-licensed Hall effect reference. Thanks also to
[pukuhei / LiTomNoa](https://github.com/pukuhei/LiTomNoa) and
[gohanda11 / zmk-driver-kscan-he](https://github.com/gohanda11/zmk-driver-kscan-he)
for the scanner, exclusive press and calibration ideas. Firmware packages include
the Hall Scan and reference project license notices.

The [shield](boards/shields/dya2_jade/jade.dtsi) uses D2 and D3 for ADC A
and B, D4 for active-low output enable, D6 for data and D7 for the common
shift/latch clock. The two layout masks live in each half's overlay.
Read each row A then B. Skip absent sensors and the other layout's slots.

| Slot | Left | Right |
| --- | --- | --- |
| 00 | SWL31 SWL25 | SWR1 SWR19 |
| 01 | SWL32 SWL13 | SWR2 SWR23 |
| 02 | SWL1 SWL27 | SWR3 SWR24 |
| 03 | SWL2 SWL21 | SWR4 SWR18 |
| 04 | SWL3 SWL22 | SWR5 SWR36 |
| 05 | SWL4 SWL23 | SWR6 SWR39 |
| 06 | SWL5 SWL24 | SWR31 SWR40 |
| 07 | SWL6 SWL18 | SWR7 SWR26 |
| 08 | SWL33 SWL26 | SWR8 SWR22 |
| 09 | SWL7 SWL20 | SWR9 SWR17 |
| 10 | SWL8 SWL14 | SWR10 SWR28 |
| 11 | SWL9 SWL15 | SWR11 SWR38 |
| 12 | SWL10 SWL16 | SWR12 SWR29 |
| 13 | SWL11 SWL17 | SWR34 SWR30 |
| 14 | SWL12 SWL30 | SWR13 SWR25 |
| 15 | SWL34 SWL19 | SWR14 SWR20 |
| 16 | SWL28 SWL29 (JIS) | SWR15 SWR21 |
| 17 | SWDL1 (US) | SWR16 SWR27 |
| 18 | | SWR32 SWDR3 (JIS) |
| 19 | | SWR33 SWDR2 (JIS) |
| 20 | | SWDR1 (US) |
| 21 | | SWR35 SWR37 (US) |

</details>

### Status LEDs and touch inputs

Both halves use the same four-pixel SK6812 status strip as the standard
DYA2. The boot sequence shows battery and connection status. Battery mode
leaves the strip off between indications. P0.09 drives DIN and P0.10 enables
power when low. The firmware configures both NFC pins as GPIOs via UICR.
The battery divider uses AIN0 so it does not share P0.31 with TPQ0.

The touch inputs are active high. In Studio they appear as two groups of
four short keys below the magnetic keys. These are schematic
positions. Assign a behavior to each pad in Studio or in the keymap. The stock
keymap reserves a one-second hold on TR1 (right TPQ0) for Studio unlock.
A short tap sends nothing. The other seven inputs default to `&none`.

| FPC | nRF52840 Plus | Channel | Left | Right |
| --- | --- | --- | --- | --- |
| 19 | P0.31 | TPQ0 | TL1 | TR1 |
| 20 | P1.03 | TPQ1 | TL2 and TL5 together | TR2 |
| 21 | P1.05 | TPQ2 | TL3 | TR3 |
| 22 | P1.07 | TPQ3 | TL4 | TR4 |

### Studio key positions

Each magnetic switch has one standard Studio position. Edit [jade-layouts.dtsi](boards/shields/dya2_jade/jade-layouts.dtsi)
directly. Coordinates use hundredths of a unit. The two halves are 8.5U
apart.
Key sizes and thumb rotations follow the DYA2 layout, with a rectangular
1.25U × 2U approximation for vertical Enter. Each bank stays in PAIR order,
A before B. An explicit ZMK position map connects the layout-specific
switches.

The JIS and US physical layouts each reference their own composite kscan.
ZMK switches both the scanner and the transform when selecting a layout.
The active scanner polls the four touch inputs and scans only the populated
Hall channels for that layout.

### Calibrate before use

Each half waits for a complete saved profile for the selected layout.
Leave all keys released at boot and after a layout change. The scanner
compares five 100 ms averages to set the live zero. Unstable keys retry
without sending input.
Hold TR1 for one second to unlock Studio before calibration. If a saved
keymap overrides TR1, use the unlocked right image for setup and restore
the locking image afterwards.
Saved endpoints use one byte each. The web monitor displays 12-bit ADC
samples and the corresponding 12-bit midpoint of each saved bin.
Connect the Hall Scan web app to the right half and open **生 ADC・校正**.
The USB button uses WebUSB on Android Chrome and prefers Web Serial on
desktop. Disconnect other Studio tabs first.
Compare the raw ADC readings at rest and during a press. In
**磁気スイッチの極性**, keep automatic to use calibration, or select increasing
or decreasing for all keys or an individual switch. Apply before calibrating.
A forced direction rejects peaks in the opposite direction. Flash both halves
together because the split configuration format has changed.

Select **校正開始** on one half, keep all keys released for 500 ms, then
fully depress each magnetic key on that half once. Check the green keys
and select **保存**. Wait for **保存済み** and repeat on the other half.
If release measurement fails, check the reported key while it is at rest.
A drifting reading or repeated large excursions can indicate movement or
noise. Readings of 0 or 4095 indicate clipping or an ADC fault. Check the
wiring and settling time before trying again.
Close the ADC view with **ADC 表示を終了** and release all keys for 100 ms.
The live ADC view suspends magnetic input on both connected halves.
Use **キャンセル** to discard a draft. The MCU suppresses magnetic input on
the side being calibrated until save, cancel or the three-minute timeout.

For one switch, select the key in **生 ADC・校正** and use **このキーだけ再校正**
or edit the endpoints directly. The panel compares saved values with live
corrections and can copy a raw reading into either field. Back up each half
separately as JSON before replacing its calibration. Use both firmware images
and the matching Hall Scan web app when upgrading.

Each MCU stores endpoints separately for JIS and US. JIS scans 34 left
and 40 right switches. US scans 33 left and 39 right switches. Recalibrate
after changing switches. Threshold and polarity overrides follow the scan index, so
review them after switching layouts. Verify the provisional 10 µs settling
and 3 µs release delays on hardware before adjusting `settle-us` and
`release-us` on both `&hall_sensor` and `&us_sensor`.

### Assign behaviors and thresholds

Edit [the Jade keymap](config/dya2_jade.keymap) for both layouts. The stock JIS layer
uses the following zero-based positions. All left inputs fit within the
128-bit BLE peripheral bitmap.

| Layout | Left | Right | Left touch | Right touch |
| --- | --- | --- | --- | --- |
| JIS | 0–33 | 34–73 | 74–77 | 78–81 |
| US | 0–32 | 33–71 | 72–75 | 76–79 |

US shares the stock bindings of all common switches.
SWDL1 uses SWL29. SWDR1, SWR35 and SWR37 use SWR32, SWDR3 and SWDR2,
respectively. The regular keymap controls the primary action on each layer.
To add a second action, select the switch in Hall Scan and enable an extra
behavior. For example, with A at 40%, Shift at 20% activates before A.
An extra threshold at 70% activates after A. Both remain held at full travel.
The extra action applies across layers and can inherit the global primary
threshold or use a per-key primary threshold. Clearing the switch frees its
record in the shared custom-settings pool.

ZMK Studio runs on the right half over USB and BLE. Connect the right half to the
[Hall Scan web app](https://github.com/cormoran/zmk-driver-hall-scan/tree/d2b756401a9d09537a4dc5280f497ebe7889d143/web)
and hold TR1 for one second, or press SWL34 after calibration, to unlock Studio. Set global or per-key
thresholds and start the travel monitor with a separate reporting threshold.
Select a key on the active Studio layout to edit its thresholds. Each key fills
from the bottom as travel increases. The first sensor on the right is key 1 and the first on the left is key 41.

### Use a magnetic key as a pointer

Choose **Hall Move** in Studio or as an extra action in Hall Scan. Pick
the output and direction (+X right, -X left, +Y down, -Y up). The stock
keymap keeps its typing bindings. To dedicate a key to movement, replace
its binding with e.g. `&hall_move 0 HALL_X_POS`. An extra action keeps the
primary key active when both thresholds are crossed.

| Device ID | Studio name | Interval | Counts at full travel |
| --- | --- | --- | --- |
| 0 | Hall Pointer | 10 ms | 16 |
| 1 | Hall Precision | 16 ms | 4 |

Edit `interval-ms` or `max-step` on the corresponding input node in
[the right overlay](boards/shields/dya2_jade/dya2_jade_right.overlay).
The right half runs both output timers. Left-hand bindings automatically
request their travel readings over BLE. Flash both halves together.

## DYA Studio Web UI

The firmware supports [DYA Studio](https://studio.dya.cormoran.works/).

You can check and configure keymap, trackball setting and various settings from [DYA Studio](https://studio.dya.cormoran.works/) web app.

## Build on github actions

It's configured by default thanks to ZMK's template. Just pushing commit to github starts github actions.
The firmware will be available in "Actions" tab's latest build artifacts as `firmware.zip`.

## Release

Run **Build ZMK firmware** from the Actions tab and enter a version in the
`release` field. The workflow updates the active West dependencies, creates a
`release/<version>` branch from the selected commit, and commits a flattened
`config/west-dependency.yml` with every active project's commit hash. It then
builds from that commit and creates the GitHub Release and tag at the same
commit. The release branch is kept as the reproducible source for that version.

Use a new version for each release. Existing release branches are never
overwritten. Leave `release` empty to run a build without creating a release.

## Local development in this repository

Install zephyr SDK, `west` command ([official document](https://docs.zephyrproject.org/latest/develop/west/install.html)). Execute below command.

```bash
west init -l . --mf config/west-workspace.yml # It downloads dependencies to ../
# Or
# west init -l config # It downloads dependencies to ./dependencies
west update --narrow
west zmk-build
```

If build succeeds, the firmware shows up under `../build/<artifact>/zephyr/zmk.uf2`.

## Default keymap

![](keymap-drawer/dya2.svg)

## USB Studio integration test fixture

The **Build Studio XIAO test fixture** workflow produces
`dya2_studio_test_xiao_ble.uf2` for a standalone Seeed XIAO nRF52840 BLE.
Use it on a dedicated test board over USB. The build uses the DYA2 v2.1
dependency lock and DYA2 physical layouts, a mock scanner, and a two-layer
fixture keymap. It exposes unlocked Studio and Devtool key injection, event
capture, and reboot. It has no split transport, Bluetooth, physical matrix,
trackball, or LED driver.

Position 0 sends `A` on Base and `D` on Test. Position 3 holds Test.
To check persistence, change and save a binding in Studio, wait 10 seconds
for the settings debounce, reboot through Devtool, then reconnect and read
the binding back. Restore and save the starting value after testing. The
fixture preserves saved settings across boots and shares the board's normal
settings partition, so use a spare board.

## BLE Studio connection test fixture

The same test workflow builds a separate **dya2-studio-ble-only** artifact,
`dya2_studio_ble_xiao_ble.uf2`, for the XIAO nRF52840. It advertises as
`DYA2 BLE Test` and supports one peer. USB data, split, physical inputs,
Devtool and key injection are disabled. Use Web Bluetooth to read the
86-position Base layer and verify the first three bindings are A, B and C.

**Dedicated test hardware only.** Studio is unlocked because the mock scanner
has no unlock key. Pairing does not authenticate the first peer. Operate
only in a controlled radio environment, with a known recovery path and a
verified full backup. Do not install this image on a daily-use keyboard.

- Before installing, verify that the entire range `[0xe4000, 0xec000)` is
  blank (all 0xff). Stop if any byte is in use. This image uses those 32 KiB
  of the normal application partition for disposable settings. It leaves the
  usual settings at `[0xec000, 0xf4000)` outside its partition map.
- A blank fixture partition and disabled vendor-specific HCI commands let
  the pinned controller and host use a random static identity. Verify a new
  address distinct from the board's normal identity, with no existing bond.
  Never select by name alone. Stop if identification is ambiguous.
- After settings load, the fixture saves its first random static address
  in the disposable partition before advertising. On subsequent boots in
  the same session it reuses that address. Pair once, wait for settings to
  settle, reboot the board and verify reconnection with the existing bond.
  Stop if the address changes or a second pairing is requested. A failed
  address creation or save halts the fixture before advertising.
- Keep the session short. Disconnect, remove only the temporary test bond,
  restore the full backup including the disposable range, and verify it
  before reusing the board. Reflashing just the normal application may
  leave the temporary settings in flash.
