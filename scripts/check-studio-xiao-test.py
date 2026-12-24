"""Check the built fixture's RPC features and absence of GPIO-driven inputs."""
import pickle
import sys
from pathlib import Path


build = Path(sys.argv[1])
enabled = set((build / ".config").read_text().splitlines())
for option in (
    "ZMK_USB",
    "USB_CDC_ACM",
    "ZMK_STUDIO",
    "ZMK_KSCAN_MOCK_DRIVER",
    "ZMK_DEVTOOL_STUDIO_RPC",
    "ZMK_DEVTOOL_KEY_INJECTION",
    "ZMK_DEVTOOL_EVENT_TAP",
    "SETTINGS",
    "SETTINGS_NVS",
):
    if f"CONFIG_{option}=y" not in enabled:
        raise SystemExit(f"Missing fixture feature: {option}")

for option in (
    "ZMK_BLE",
    "ZMK_SPLIT",
    "ZMK_STUDIO_LOCKING",
    "ZMK_SETTINGS_RESET_ON_START",
    "ZMK_KSCAN_GPIO_DRIVER",
    "PMW3610",
    "LED",
    "LED_STRIP",
):
    if f"CONFIG_{option}=y" in enabled:
        raise SystemExit(f"Unexpected fixture feature: {option}")

# This is Zephyr's generated devicetree from the same build, including the
# board's default nodes and snippets.
with (build / "edt.pickle").open("rb") as source:
    edt = pickle.load(source)
for label in ("uart0", "i2c1", "pwm0", "spi2", "qspi", "adc", "vbatt"):
    if edt.label2node[label].status != "disabled":
        raise SystemExit(f"Board peripheral still enabled: {label}")

scan = edt.label2node["kscan0"]
if scan.status != "okay" or scan.compats != ["zmk,kscan-mock"] or scan.props["events"].val:
    raise SystemExit("Fixture must use an empty mock scan")
if not (build / "zmk.uf2").is_file():
    raise SystemExit("Missing fixture UF2")
