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

## XIAO RP2040 Plus（有線・実機未検証）

左右とも **XIAO RP2040 Plus** を使用します。通常版の XIAO RP2040 には必要な追加端子がありません。
[RP2040 Plus の端子図](https://wiki.seeedstudio.com/XIAO-RP2040/) と
[nRF52840 Plus の端子図](https://wiki.seeedstudio.com/XIAO_BLE/) をもとに、追加端子は基板上の位置で対応付けています。

1. 左右をつなぐケーブルを外し、電池を外した状態で、片側ずつ BOOT を押しながら XIAO を USB 接続します。
2. 表示された `RPI-RP2` ドライブに、右は `rp2040_plus_right_trackball.uf2`、左は `rp2040_plus_left.uf2` をコピーします。
3. いったん USB を外し、DYA2 の左右接続用ポート同士をケーブルでつないでから、右の XIAO を PC に USB 接続します。

右側は USB HID、USB Studio、PMW3610 を有効にしています。左右通信は D1（GP27）の半二重 UART（115200 bps）です。
従来版との左右混在、Bluetooth、電池残量表示には対応していません。Config レイヤーの Bluetooth 関連キーは無効です。

ローカルでこの2つのみをビルドする場合は、依存関係の準備後に以下を実行します。

```bash
west zmk-build -d ./build -af rp2040_plus
```

生成物は `build/<artifact>/zephyr/zmk.uf2` です。実機では左右の同時押し、タッチ、LED、ポインター移動とスクロール、Studio 接続を確認してください。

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
