// SPDX-License-Identifier: MIT
// DYA2 routes PMW3610 SCLK and bidirectional SDIO to GP7 and GP2.
// They cannot form a hardware SPI bus on RP2040.
#define DT_DRV_COMPAT cormoran_dya2_pmw_spi

#include <zephyr/drivers/spi.h>

static const struct gpio_dt_spec clk = GPIO_DT_SPEC_INST_GET(0, sck_gpios);
static const struct gpio_dt_spec data = GPIO_DT_SPEC_INST_GET(0, sdio_gpios);
static const struct gpio_dt_spec cs = GPIO_DT_SPEC_INST_GET(0, cs_gpios);
static K_MUTEX_DEFINE(bus_lock);

// Mode 3, MSB first. A minimum of 1 us per half cycle limits SCLK to 500 kHz.
static uint8_t transfer_byte(uint8_t out, bool read) {
    uint8_t in = 0;
    for (int bit = 7; bit >= 0; --bit) {
        gpio_pin_set_dt(&clk, 0);
        if (!read) {
            gpio_pin_set_dt(&data, (out >> bit) & 1);
        }
        k_busy_wait(1);
        gpio_pin_set_dt(&clk, 1);
        if (read) {
            in = (in << 1) | gpio_pin_get_dt(&data);
        }
        k_busy_wait(1);
    }
    return in;
}

static int pmw_transceive(const struct device *dev, const struct spi_config *config,
                          const struct spi_buf_set *tx, const struct spi_buf_set *rx) {
    // The sensor driver sends either a two-byte write or a one-byte address
    // followed by RX segments. RX[0] discards the address phase.
    if (!tx || tx->count != 1 || !tx->buffers[0].buf ||
        tx->buffers[0].len != (rx ? 1 : 2) ||
        (rx && (rx->count < 2 || rx->buffers[0].buf || rx->buffers[0].len != 1))) {
        return -ENOTSUP;
    }

    const uint8_t *bytes = tx->buffers[0].buf;
    k_mutex_lock(&bus_lock, K_FOREVER);
    int err = gpio_pin_configure_dt(&data, GPIO_OUTPUT_LOW);
    if (err) {
        goto unlock;
    }
    gpio_pin_set_dt(&cs, 1);
    k_busy_wait(1);
    transfer_byte(bytes[0], false);
    if (rx) {
        err = gpio_pin_configure_dt(&data, GPIO_INPUT);
        if (err) {
            goto deselect;
        }
        k_busy_wait(4); // PMW3610 tSRAD
        for (size_t i = 1; i < rx->count; i++) {
            uint8_t *dst = rx->buffers[i].buf;
            for (size_t j = 0; j < rx->buffers[i].len; j++) {
                uint8_t value = transfer_byte(0, true);
                if (dst) {
                    dst[j] = value;
                }
            }
        }
    } else {
        transfer_byte(bytes[1], false);
    }
deselect:
    gpio_pin_set_dt(&cs, 0);
    k_busy_wait(rx ? 1 : 30);
unlock:
    k_mutex_unlock(&bus_lock);
    return err;
}

static int pmw_bus_init(const struct device *dev) {
    if (!gpio_is_ready_dt(&clk) || !gpio_is_ready_dt(&cs) || !gpio_is_ready_dt(&data)) {
        return -ENODEV;
    }
    int err = gpio_pin_configure_dt(&cs, GPIO_OUTPUT_INACTIVE);
    return err ? err : gpio_pin_configure_dt(&clk, GPIO_OUTPUT_HIGH);
}

static DEVICE_API(spi, pmw_api) = {
    .transceive = pmw_transceive,
};

SPI_DEVICE_DT_INST_DEFINE(0, pmw_bus_init, NULL, NULL, NULL, POST_KERNEL,
                          CONFIG_SPI_INIT_PRIORITY, &pmw_api);
