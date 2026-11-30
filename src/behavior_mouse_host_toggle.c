/*
 * &mhost: runtime on/off for zmk-ble-mouse-host, built on the module's own
 * pause()/resume() (which drop the mouse link / cancel a pending connect and
 * stop retries, without touching the mouse bond, host profiles or the split).
 *
 * POC: the on/off state is NOT persisted. With CONFIG_ZMK_MOUSE_HOST_START_OFF
 * every boot (incl. wake from deep sleep) starts OFF.
 */

#define DT_DRV_COMPAT zmk_behavior_mouse_host_toggle

#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/init.h>
#include <zephyr/logging/log.h>

#include <drivers/behavior.h>
#include <zmk/behavior.h>
#include <zmk/ble_mouse_host.h>
#include <dt-bindings/zmk/mouse_host_toggle.h>

LOG_MODULE_REGISTER(mouse_host_toggle, CONFIG_ZMK_LOG_LEVEL);

static bool mh_enabled = !IS_ENABLED(CONFIG_ZMK_MOUSE_HOST_START_OFF);

static void mh_set(bool on) {
    if (on == mh_enabled) {
        return;
    }
    mh_enabled = on;
    if (on) {
        zmk_ble_mouse_host_resume();
    } else {
        zmk_ble_mouse_host_pause();
    }
    LOG_INF("mouse host %s", on ? "ON" : "OFF");
}

static int on_pressed(struct zmk_behavior_binding *binding,
                      struct zmk_behavior_binding_event event) {
    ARG_UNUSED(event);
    switch (binding->param1) {
    case MH_OFF:
        mh_set(false);
        break;
    case MH_ON:
        mh_set(true);
        break;
    case MH_TOG:
        mh_set(!mh_enabled);
        break;
    case MH_PAIR:
        /* module's pair() un-pauses itself */
        mh_enabled = true;
        zmk_ble_mouse_host_pair();
        break;
    case MH_UNPAIR:
        /* module's unpair() pauses itself */
        mh_enabled = false;
        zmk_ble_mouse_host_unpair();
        break;
    default:
        return -ENOTSUP;
    }
    return ZMK_BEHAVIOR_OPAQUE;
}

static int on_released(struct zmk_behavior_binding *binding,
                       struct zmk_behavior_binding_event event) {
    ARG_UNUSED(binding);
    ARG_UNUSED(event);
    return ZMK_BEHAVIOR_OPAQUE;
}

static const struct behavior_driver_api behavior_mouse_host_toggle_api = {
    .binding_pressed = on_pressed,
    .binding_released = on_released,
};

static int behavior_mouse_host_toggle_init(const struct device *dev) {
    ARG_UNUSED(dev);
    return 0;
}

BEHAVIOR_DT_INST_DEFINE(0, behavior_mouse_host_toggle_init, NULL, NULL, NULL, POST_KERNEL,
                        CONFIG_KERNEL_INIT_PRIORITY_DEFAULT, &behavior_mouse_host_toggle_api);

#if IS_ENABLED(CONFIG_ZMK_MOUSE_HOST_START_OFF)
/* Runs before the module's startup thread (which sleeps >= 2 s, waits for
 * bt_is_ready(), then calls mh_begin()), so mh_begin() sees paused and never
 * starts a reconnect. pause() with no link/scan only sets the flag. */
static int mouse_host_start_off(void) {
    zmk_ble_mouse_host_pause();
    return 0;
}
SYS_INIT(mouse_host_start_off, APPLICATION, CONFIG_APPLICATION_INIT_PRIORITY);
#endif
