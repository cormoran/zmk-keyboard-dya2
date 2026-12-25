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

### Troubleshooting wired-split resets during Studio connection in Renode

Use the `right_trackball_studio_unlocked` and `left` ELF files from
[build.yaml](build.yaml) with the [DYA Studio two-machine harness](https://github.com/cormoran/dya-studio/tree/677177c2c9d1e2983aedbee11c895e4e7dc85cc4/e2e/renode/firmware).
Both halves report battery level using [the voltage divider on ADC channel 0](boards/shields/dya2/dya2.dtsi).
The standalone XIAO fixtures below disable the ADC and cannot reproduce this path.

If the central resets after about 10 seconds of **emulated time**, check the
low-priority work queue. A stack stuck in `zmk_battery_update` →
`bvd_sample_fetch` → `adc_context_wait_for_completion` blocks the watchdog
feed on that queue. After reset, a missing bootloader can leave the PC and
vector table at zero, so waiting longer for USB CDC will not help.

- Model the nRF52840 SAADC at `0x40007000` on both halves. The model must
  write the sample through EasyDMA and signal completion on IRQ 7.
- Keep `CONFIG_ZMK_WATCHDOG_FREEZE_DETECT=y` in the central's generated
  `zephyr/.config`. Verify that Studio stays connected past the next battery
  report and both watchdog feeds continue. A synthetic sample exercises the
  driver but cannot verify physical battery voltage.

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
- Keep the session short. Disconnect, remove only the temporary test bond,
  restore the full backup including the disposable range, and verify it
  before reusing the board. Reflashing just the normal application may
  leave the temporary settings in flash.
