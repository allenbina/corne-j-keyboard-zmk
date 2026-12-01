# Local behaviors for this config (loaded as a Zephyr module via zephyr/module.yml).
zephyr_include_directories(include)

# ZMK main only exposes its headers (zmk/*.h, drivers/behavior.h) to its own
# `app` target. zmk-ble-mouse-host (and the behavior below) build as separate
# Zephyr libraries, so make ZMK's include dir global.
zephyr_include_directories(${APPLICATION_SOURCE_DIR}/include)

if(CONFIG_ZMK_BEHAVIOR_MOUSE_HOST_TOGGLE)
  zephyr_library()
  zephyr_library_sources(src/behavior_mouse_host_toggle.c)
endif()
