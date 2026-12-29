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

For the SC4823S6-TR board with 22 kΩ SLEEP pull-ups, use two XIAO nRF52840
Plus controllers. Flash **jade_left.uf2** on the BLE peripheral and choose
one right central image from the CI artifact. All images support JIS and US.

| Right central image | PMW3610 trackball | Studio |
| --- | --- | --- |
| `jade_right.uf2` | Off | Unlock with SWL34 |
| `jade_right_trackball.uf2` | On | Unlock with SWL34 |
| `jade_right_trackball_studio_unlocked.uf2` | On | Always unlocked for testing |

The trackball images use the standard `right-trackball` snippet with SPI0
on D5 (clock), D8 (data), D9 (interrupt) and D10 (chip select). The initial
resolution is 600 CPI. Pointer movement works on the base layer. Layer 7
is reserved for scrolling if added to the keymap. The Jade keymap has no
automatic mouse layer. Use a locking image for everyday use.

### Choose the switch layout

JIS is the default. To switch layouts, connect the right half to ZMK Studio,
press SWL34 (Caps Lock position) to unlock, release all keys, select **JIS**
or **US** under physical layouts and save. The central sends the selection
to the left half over BLE, including on reconnect. Only the selected
layout's slots are scanned. You can change layouts without reflashing.

| Layout | Left switches | Right switches | Positions per layer |
| --- | ---: | ---: | ---: |
| JIS | 34 | 40 | 156 |
| US | 33 | 39 | 152 |

Each layout includes eight single-stage touch inputs. When upgrading from
an experimental left-central image, update **both** halves. The split roles,
Web IDs and deep key positions changed. Review any stored overrides and
Studio edits before use. If the halves still have old bonds and cannot
reconnect, reset split pairing on both sides.

The Jade targets use the ADC and shift-register pins for scanning and BLE
between halves. Wired split is disabled.
Keep the original targets and `config/dya2.keymap` for non-magnetic boards.

### Status LEDs and touch inputs

Both halves use the same four-pixel SK6812 status strip as the standard
DYA2. The boot sequence shows battery and connection status. Battery mode
leaves the strip off between indications. P0.09 drives DIN and P0.10 enables
power when low. The firmware configures both NFC pins as GPIOs via UICR.
The battery divider uses AIN0 so it does not share P0.31 with TPQ0.

The touch inputs are active high. In Studio they appear as two groups of
four short keys between the shallow and deep rows. These are schematic
positions. Assign a behavior to each pad in Studio or in the keymap. All
eight default to `&none` to prevent unintended key presses.

| FPC | nRF52840 Plus | Channel | Left | Right |
| --- | --- | --- | --- | --- |
| 19 | P0.31 | TPQ0 | TL1 | TR1 |
| 20 | P1.03 | TPQ1 | TL2 and TL5 together | TR2 |
| 21 | P1.05 | TPQ2 | TL3 | TR3 |
| 22 | P1.07 | TPQ3 | TL4 | TR4 |

### Studio key positions

The upper keyboard shows shallow presses and the lower one shows deep
presses. Both use the switch centers in [switches.csv](boards/shields/dya2_jade/switches.csv).
Coordinates are in millimeters viewed from above, with X increasing to the
right and Y downward. The origins are SWL31 on the left and SWR1 on the right.

The generator converts 19.05 mm to 1U, places the two origins 8.5U apart
and shifts the deep copy down 6.5U. These offsets are for display only.
Key sizes and thumb rotations follow the DYA2 layout, with a rectangular
1.25U × 2U approximation for vertical Enter. Each bank stays in PAIR order,
A before B. An explicit ZMK position map connects the layout-specific
switches at both stages.

After editing the CSV, run `python3 scripts/jade-layouts.py` at the repository
root and commit the updated `jade-layouts.dtsi`. CI checks the generated file.

### Calibrate before use

Leave all keys up during the first 500 ms after boot or a layout change.
The initial DT values (1000 released and 3000 bottomed out) are provisional.
Connect the Hall Scan web app to the right half and open **生 ADC・校正**.
Select **校正開始** on one half, keep all keys released for 500 ms, then
fully depress each magnetic key on that half once. Check the green keys
and select **保存**. Wait for **保存済み** and repeat on the other half.
Use **キャンセル** to discard a draft. The MCU suppresses magnetic input on
the side being calibrated until save, cancel or the three-minute timeout.

Each MCU stores endpoints separately for JIS and US. JIS scans 34 left
and 40 right switches. US scans 33 left and 39 right switches. Recalibrate
after changing switches. Threshold overrides follow the scan index, so
review them after switching layouts. Verify the provisional 10 µs settling
and 3 µs release delays on hardware before adjusting `settle-us` and
`release-us` on both `&hall_sensor` and `&us_sensor`.

### Assign behaviors and thresholds

Edit [the Jade keymap](config/dya2_jade.keymap) for both layouts. The stock JIS layer
uses the following zero-based positions. All left inputs fit within the
128-bit BLE peripheral bitmap.

| Layout | Left shallow | Right shallow | Left deep | Left touch | Right touch | Right deep |
| --- | --- | --- | --- | --- | --- | --- |
| JIS | 0–33 | 34–73 | 74–107 | 108–111 | 112–115 | 116–155 |
| US | 0–32 | 33–71 | 72–104 | 105–108 | 109–112 | 113–151 |

US shares the stock bindings of all common switches.
SWDL1 uses SWL29. SWDR1, SWR35 and SWR37 use SWR32, SWDR3 and SWDR2,
respectively. Deep presses keep the shallow behavior active. Deep bindings
default to `&none`. For example, replace the first shallow binding with
`&kp LSHIFT` and the first left deep binding with `&kp A` for Shift, then
Shift+A on SWL31.

ZMK Studio runs on the right half over USB and BLE. Connect the right half to the
[Hall Scan web app](https://github.com/cormoran/zmk-driver-hall-scan/tree/429f52fa8cf4d2c6fee209128e741c2c61f1da71/web)
and press SWL34 (Caps Lock position) to unlock Studio. Set global or per-key
thresholds and start the travel monitor with a separate reporting threshold.
Select a key on the active Studio layout to edit its thresholds. Each key fills
from the bottom as travel increases. The first sensor on the right is key 1 and the first on the left is key 41.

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
