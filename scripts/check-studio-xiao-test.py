"""Check the built fixture's RPC features and absence of GPIO-driven inputs."""
import pickle
import sys
from pathlib import Path

from elftools.elf.elffile import ELFFile


build = Path(sys.argv[1])
enabled = set((build / ".config").read_text().splitlines())
profile = sys.argv[2] if len(sys.argv) > 2 else "usb"
required = {
    "ZMK_STUDIO",
    "ZMK_KSCAN_MOCK_DRIVER",
    "SETTINGS",
    "SETTINGS_NVS",
}
forbidden = {
    "ZMK_SPLIT",
    "ZMK_STUDIO_LOCKING",
    "ZMK_SETTINGS_RESET_ON_START",
    "ZMK_KSCAN_GPIO_DRIVER",
    "PMW3610",
    "LED",
    "LED_STRIP",
}
usb = {
    "ZMK_USB",
    "USB_CDC_ACM",
    "ZMK_STUDIO_TRANSPORT_UART",
    "ZMK_DEVTOOL_STUDIO_RPC",
    "ZMK_DEVTOOL_KEY_INJECTION",
    "ZMK_DEVTOOL_EVENT_TAP",
}
ble = {"ZMK_BLE", "ZMK_STUDIO_TRANSPORT_BLE", "BT_SETTINGS", "BT_SMP_SC_PAIR_ONLY"}
if profile == "usb":
    required.update(usb)
    forbidden.update(ble)
elif profile == "ble":
    required.update(ble)
    forbidden.update(usb, {
        "ZMK_DEVTOOL", "ZMK_BLE_CLEAR_BONDS_ON_START", "BT_HCI_VS", "BT_PRIVACY",
        "ZMK_BATTERY_REPORTING", "USB_DEVICE_STACK",
    })
    for setting in ('BT_DEVICE_NAME="DYA2 BLE Test"', "BT_ID_MAX=1", "BT_MAX_PAIRED=1", "BT_MAX_CONN=1"):
        if f"CONFIG_{setting}" not in enabled:
            raise SystemExit(f"Unexpected BLE configuration, expected {setting}")
else:
    raise SystemExit(f"Unknown fixture profile: {profile}")

for option in sorted(required):
    if f"CONFIG_{option}=y" not in enabled:
        raise SystemExit(f"Missing fixture feature: {option}")
for option in sorted(forbidden):
    if f"CONFIG_{option}=y" in enabled:
        raise SystemExit(f"Unexpected fixture feature: {option}")

# Only the BLE fixture may install the early identity commit handler.
with (build / "zmk.elf").open("rb") as image:
    symbols = ELFFile(image).get_section_by_name(".symtab")
    handler = symbols.get_symbol_by_name("settings_handler_dya2_ble_fixture")
    if bool(handler) != (profile == "ble"):
        raise SystemExit("Unexpected BLE fixture identity handler linkage")
    if profile == "ble":
        # The pinned Zephyr's bt_dev starts with id_addr[0]. Only print
        # its linker address, never identity data or runtime memory.
        [device] = symbols.get_symbol_by_name("bt_dev")
        print(f"BLE fixture bt_dev symbol at {device['st_value']:#010x}")

# This is Zephyr's generated devicetree from the same build, including the
# board's default nodes and snippets.
with (build / "edt.pickle").open("rb") as source:
    edt = pickle.load(source)
for label in ("uart0", "i2c1", "pwm0", "spi2", "qspi", "adc", "vbatt"):
    if edt.label2node[label].status != "disabled":
        raise SystemExit(f"Board peripheral still enabled: {label}")

if profile == "ble":
    for label, address, size in (
        ("code_partition", 0x27000, 0xBD000),
        ("storage_partition", 0xE4000, 0x8000),
        ("boot_partition", 0xF4000, 0xC000),
    ):
        regs = edt.label2node[label].regs
        if len(regs) != 1 or (regs[0].addr, regs[0].size) != (address, size):
            raise SystemExit(f"Unexpected BLE partition: {label}")

scan = edt.label2node["kscan0"]
if scan.status != "okay" or scan.compats != ["zmk,kscan-mock"] or scan.props["events"].val:
    raise SystemExit("Fixture must use an empty mock scan")
if not (build / "zmk.uf2").is_file():
    raise SystemExit("Missing fixture UF2")
