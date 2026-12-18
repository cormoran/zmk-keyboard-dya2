// SPDX-License-Identifier: MIT
// Single-wire 8N1 UART for ZMK wired split on D1 (no hardware UART TX on GP27).
#define DT_DRV_COMPAT cormoran_dya2_pio_uart

#include <zephyr/drivers/pinctrl.h>
#include <zephyr/drivers/uart.h>
#include <zephyr/drivers/misc/pio_rpi_pico/pio_rpi_pico.h>
#include <hardware/clocks.h>

#define PIN DT_INST_RPI_PICO_PIO_PIN_BY_NAME(0, default, 0, data, 0)
#define TX_ENTRY 7
PINCTRL_DT_INST_DEFINE(0);

// One state machine owns the wire. At eight cycles per bit the first sample
// is 1.5 bit periods after the start edge. TX includes start and stop bits
// in the shift register and releases the wire before returning to RX.
RPI_PICO_PIO_DEFINE_PROGRAM(split, 0, 12,
    0x2020, //  0: wait 0 pin 0
    0xea27, //  1: set x, 7 [10]
    0x4001, //  2: in pins, 1
    0x0642, //  3: jmp x--, 2 [6]
    0x20a0, //  4: wait 1 pin 0
    0x8020, //  5: push block
    0x0000, //  6: jmp 0
    0x80a0, //  7: pull block
    0xe029, //  8: set x, 9
    0xe081, //  9: set pindirs, 1
    0x6001, // 10: out pins, 1
    0x064a, // 11: jmp x--, 10 [6]
    0xe080  // 12: set pindirs, 0
);

static PIO pio;
static size_t sm;
static uint offset;

static int split_read(const struct device *dev, unsigned char *byte) {
    if (pio_sm_is_rx_fifo_empty(pio, sm)) {
        return -1;
    }
    *byte = pio_sm_get(pio, sm) >> 24;
    return 0;
}

static void split_write(const struct device *dev, unsigned char byte) {
    pio_sm_put_blocking(pio, sm, BIT(9) | (byte << 1));
    pio_sm_exec(pio, sm, pio_encode_jmp(offset + TX_ENTRY));
    // Wait for hardware turnaround, leaving interrupts enabled for USB and kscan.
    while (!pio_sm_is_tx_fifo_empty(pio, sm) || pio_sm_get_pc(pio, sm) >= offset + TX_ENTRY) {
    }
}

static int split_init(const struct device *dev) {
    const struct device *parent = DEVICE_DT_GET(DT_INST_PARENT(0));
    if (!device_is_ready(parent)) {
        return -ENODEV;
    }
    pio = pio_rpi_pico_get_pio(parent);
    if (!pio_can_add_program(pio, &split_program) || pio_rpi_pico_allocate_sm(parent, &sm)) {
        return -EBUSY;
    }
    offset = pio_add_program(pio, &split_program);
    pio_sm_config cfg = pio_get_default_sm_config();
    sm_config_set_clkdiv(&cfg, (float)clock_get_hz(clk_sys) / (8 * DT_INST_PROP(0, current_speed)));
    sm_config_set_wrap(&cfg, offset + split_wrap_target, offset + split_wrap);
    sm_config_set_in_pins(&cfg, PIN);
    sm_config_set_set_pins(&cfg, PIN, 1);
    sm_config_set_out_pins(&cfg, PIN, 1);
    pio_sm_init(pio, sm, offset, &cfg);
    pio_sm_set_pins_with_mask(pio, sm, BIT(PIN), BIT(PIN));
    int err = pinctrl_apply_state(PINCTRL_DT_INST_DEV_CONFIG_GET(0), PINCTRL_STATE_DEFAULT);
    if (!err) {
        pio_sm_set_enabled(pio, sm, true);
    }
    return err;
}

static DEVICE_API(uart, split_api) = {
    .poll_in = split_read,
    .poll_out = split_write,
};

DEVICE_DT_INST_DEFINE(0, split_init, NULL, NULL, NULL, POST_KERNEL,
                      CONFIG_SERIAL_INIT_PRIORITY, &split_api);
