# Local behaviors for this config (loaded as a Zephyr module via zephyr/module.yml).
zephyr_include_directories(include)

if(CONFIG_ZMK_BEHAVIOR_MOUSE_HOST_TOGGLE)
  zephyr_library()
  zephyr_library_sources(src/behavior_mouse_host_toggle.c)
endif()
