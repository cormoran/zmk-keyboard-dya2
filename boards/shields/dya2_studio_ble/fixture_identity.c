/* Keep a disposable BLE identity across reboots of one test session. */
#include <zephyr/bluetooth/bluetooth.h>
#include <zephyr/kernel.h>
#include <zephyr/settings/settings.h>

BUILD_ASSERT(CONFIG_BT_ID_MAX == 1);
BUILD_ASSERT(sizeof(bt_addr_le_t) == 7);
BUILD_ASSERT(IS_ENABLED(CONFIG_BT_SETTINGS) && IS_ENABLED(CONFIG_SETTINGS_NVS));
BUILD_ASSERT(!IS_ENABLED(CONFIG_BT_HCI_VS) && !IS_ENABLED(CONFIG_BT_PRIVACY));
BUILD_ASSERT(DT_REG_ADDR(DT_NODELABEL(storage_partition)) == 0xe4000);
BUILD_ASSERT(DT_REG_SIZE(DT_NODELABEL(storage_partition)) == 0x8000);

static int fixture_identity_commit(void) {
    bt_addr_le_t identity;
    size_t count = 1;

    /* The host has loaded bt/id, but its commit and ZMK advertising are
     * still pending. Never replace the identity of an existing session. */
    bt_id_get(&identity, &count);
    if (count == 0) {
        if (bt_id_create(NULL, NULL) != BT_ID_DEFAULT) {
            k_panic();
        }
        size_t created = 1;
        bt_id_get(&identity, &created);
        if (created != 1) {
            k_panic();
        }
    }

    if (identity.type != BT_ADDR_LE_RANDOM || !BT_ADDR_IS_STATIC(&identity.a)) {
        k_panic();
    }

    /* The pinned host does not queue this write before BT_DEV_READY with
     * privacy disabled. Match its single-address format synchronously.
     * Returning an error would still let subsequent handlers advertise. */
    if (count == 0 && settings_save_one("bt/id", &identity, sizeof(identity)) != 0) {
        k_panic();
    }

    return 0;
}

/* Zephyr's Bluetooth host and ZMK BLE profiles both commit at priority 0. */
SETTINGS_STATIC_HANDLER_DEFINE_WITH_CPRIO(dya2_ble_fixture, "dya2_ble_fixture", NULL, NULL,
                                          fixture_identity_commit, NULL, -1);
