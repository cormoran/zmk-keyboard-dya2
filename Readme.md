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
Plus controllers. Flash **jade_left.uf2** on the USB central and
**jade_right.uf2** on the BLE peripheral. Both images support JIS and US.

### Choose the switch layout

JIS is the default. To switch layouts, connect the left half to ZMK Studio,
press SWL34 (Caps Lock position) to unlock, release all keys, select **JIS**
or **US** under physical layouts and save. The central sends the selection
to the right half over BLE, including on reconnect. Only the selected
layout's slots are scanned. You can change layouts without reflashing.

| Layout | Left switches | Right switches | Positions per layer |
| --- | ---: | ---: | ---: |
| JIS | 34 | 40 | 148 |
| US | 33 | 39 | 144 |

The Jade targets use the ADC and shift-register pins for scanning and BLE
between halves. They do not enable the standard DYA2 trackball or wired split.
Keep the original targets and `config/dya2.keymap` for non-magnetic boards.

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

The supplied readings (1000 released, 3000 bottomed
out) and delays (10 µs settling, 3 µs release) are placeholders. Measure each
half, then override `released` and `bottom` on `&hall_kscan` in its
[shield overlay](boards/shields/dya2_jade). Follow the
[Hall Scan slot table](https://github.com/cormoran/zmk-driver-hall-scan/blob/39692802e6fbec74c176d2e138e96c75044a6c88/dts/hall/README.md)
in A/B order for the installed switches. The shared arrays always have 34
left and 40 right entries. For US, leave the final entry on each half at
its valid placeholder values. The scanner pads this column with the released
value. It can appear as 0% in the monitor at a reporting threshold of 0%.
Calibration and overrides follow the scan index, so check them again if you
change the installed switches. Adjust `settle-us` and `release-us` on both
`&hall_sensor` (JIS) and `&us_sensor` (US). Rebuild and flash after calibration.

### Assign behaviors and thresholds

Edit [the Jade keymap](config/dya2_jade.keymap) for both layouts. The stock JIS layer
contains left shallow, right shallow, right deep and left deep bindings in
that order. US shares the stock bindings of all common switches.
SWDL1 uses SWL29. SWDR1, SWR35 and SWR37 use SWR32, SWDR3 and SWDR2,
respectively. Deep presses keep the shallow behavior active. Deep bindings
default to `&none`. For example, replace the first shallow binding with
`&kp LSHIFT` and the first left deep binding with `&kp A` for Shift, then
Shift+A on SWL31.

Connect the left half over USB to the
[Hall Scan web app](https://github.com/cormoran/zmk-driver-hall-scan/tree/main/web)
and press SWL34 (Caps Lock position) to unlock Studio. Set global or per-key
thresholds and start the travel monitor with a separate reporting threshold.
The first sensor on the left is key 1 and the first on the right is key 41.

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
