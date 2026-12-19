Hardware bring-up tests for ISS boards, one PlatformIO env per board: feather_pro, launch_box_receiver, launch_box_ground, feather_duo_mk2, experiment_flight.

Pick the tests with the `#define`s at the top of `src/<board>/main.cpp`, then `pio run -e <board> -t upload` and read the serial monitor.
