// SPDX-License-Identifier: MIT
#include <cormoran/hall/backend.h>
#include <zmk/physical_layouts.h>

#define SELECTOR DT_NODELABEL(jade_selector)
#define SCANNER DT_NODELABEL(hall_kscan)
#define COUNT DT_PROP_LEN(SCANNER, released)
#define CHAIN(name) DEVICE_DT_GET(DT_PHANDLE(SELECTOR, name))

static const struct device *const jis = CHAIN(jis);
static const struct device *const us = CHAIN(us);
ZMK_MATRIX_TRANSFORM_EXTERN(DT_NODELABEL(us_transform));

static int scan(const struct device *dev, uint16_t *samples) {
    const struct zmk_physical_layout *const *layouts;
    size_t count = zmk_physical_layouts_get_list(&layouts);
    int selected = zmk_physical_layouts_get_selected();
    if (selected < 0 || (size_t)selected >= count) {
        return -ENODEV;
    }

    // ZMK stops the kscan worker before changing the active transform.
    // The two sides receive the same selection through the BLE split service.
    bool use_us = layouts[selected]->matrix_transform ==
                  ZMK_MATRIX_TRANSFORM_T_FOR_NODE(DT_NODELABEL(us_transform));
    const struct device *sensor = use_us ? us : jis;
    const struct hall_backend_api *api = sensor->api;
    if (use_us) {
        // The shared scanner expects a fixed frame. US has one fewer key on
        // each half. Keep the unused final column released without reading it.
        samples[COUNT - 1] = DT_PROP_BY_IDX(SCANNER, released, UTIL_DEC(COUNT));
    }
    return api->scan(sensor, samples);
}

static int init(const struct device *dev) {
    if (!device_is_ready(jis) || !device_is_ready(us)) {
        return -ENODEV;
    }
    const struct hall_backend_api *jis_api = jis->api;
    const struct hall_backend_api *us_api = us->api;
    return jis_api->count == COUNT && us_api->count == COUNT - 1 ? 0 : -EINVAL;
}

static const struct hall_backend_api api = {.scan = scan, .count = COUNT};
DEVICE_DT_DEFINE(SELECTOR, init, NULL, NULL, NULL, POST_KERNEL, 85, &api);
