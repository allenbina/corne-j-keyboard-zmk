# Local behaviors for this config (loaded as a Zephyr module via zephyr/module.yml).
zephyr_include_directories(include)

# ZMK exposes its headers (zmk/*.h, drivers/behavior.h) only to its own `app`
# target. zmk-ble-mouse-host (and the behavior below) build as separate Zephyr
# libraries, so make ZMK's include dir global.
zephyr_include_directories(${APPLICATION_SOURCE_DIR}/include)

# zmk-ble-mouse-host targets newer Zephyr, which names "auto-discover the CCC"
# BT_GATT_AUTO_DISCOVER_CCC_HANDLE (0x0000, gatt.h in 4.x). Zephyr 3.5 (ZMK v0.3.0)
# has the same behavior for ccc_handle == 0 (gatt.c bt_gatt_subscribe) but not the
# name. Provide it so the module builds unmodified.
zephyr_compile_definitions(BT_GATT_AUTO_DISCOVER_CCC_HANDLE=0x0000U)

if(CONFIG_ZMK_BEHAVIOR_MOUSE_HOST_TOGGLE)
  zephyr_library()
  zephyr_library_sources(src/behavior_mouse_host_toggle.c)
endif()
