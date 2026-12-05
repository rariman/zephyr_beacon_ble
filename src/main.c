#include <zephyr/kernel.h>
#include <zephyr/types.h>
#include <zephyr/sys/printk.h>
#include <zephyr/logging/log.h>

#include <zephyr/bluetooth/bluetooth.h>
#include <zephyr/bluetooth/hci.h>

#define DEVICE_NAME CONFIG_BT_DEVICE_NAME
#define DEVICE_NAME_LEN (sizeof(DEVICE_NAME) - 1)

LOG_MODULE_REGISTER(main, LOG_LEVEL_INF);

static const struct bt_data ad[] = {
        BT_DATA_BYTES(BT_DATA_FLAGS, (BT_LE_AD_NO_BREDR)),
        BT_DATA_BYTES(BT_DATA_UUID16_ALL, 0xaa, 0xfe),
        BT_DATA_BYTES(BT_DATA_SVC_DATA16, 
                0xaa, 0xfe, // Eddystone UUID
                0x10,       // Frame type: URL
                0x00,       // TX power
                0x00,       // URL scheme prefix: http://www.
                'z', 'e', 'p', 'h', 'y', 'r', 
                'p', 'r', 'o', 'j', 'e', 'c', 't',
                0x08), // .org
                //URL: http://www.zephyrproject.org
};

static const struct bt_data sd[] = {
        BT_DATA(BT_DATA_NAME_COMPLETE, DEVICE_NAME, DEVICE_NAME_LEN),
};

static void bt_ready(int err)
{
        char addr[BT_ADDR_LE_STR_LEN];
        bt_addr_le_t addr_le = {0};
        size_t count = 1;

        if (err) {
                LOG_ERR("Bluetooth init failed (err %d)", err);
                return;
        }

        LOG_INF("Bluetooth initialized");

        err = bt_le_adv_start(BT_LE_ADV_NCONN_IDENTITY, ad, ARRAY_SIZE(ad), sd, ARRAY_SIZE(sd));
        if (err) {
                LOG_ERR("Advertising failed to start (err %d)", err);
                return;
        }

        bt_id_get(&addr_le, &count);
        bt_addr_le_to_str(&addr_le, addr, sizeof(addr));

        LOG_INF("Advertising successfully started as %s", addr);
}

int main(void)
{
        int err;

        err = bt_enable(bt_ready);
        if (err) {
                LOG_ERR("Bluetooth init failed (err %d)", err);
                return 0;
        }

        return 0;
}
