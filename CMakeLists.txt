cmake_minimum_required(VERSION 3.12)

# initialize pico_sdk from GIT
# (note this can come from environment, CMake cache etc)
# set(PICO_SDK_FETCH_FROM_GIT on)

# pico_sdk_import.cmake is a single file copied from this SDK
# note: this must happen before project()
include(pico_sdk_import.cmake)

project(pico_microphone)

# initialize the Pico SDK
pico_sdk_init()

add_executable(usb_microphone
    src/main.c
    src/usb_descriptors.c
    src/usb_microphone.c
    src/i2c_microphone.c
)

target_include_directories(usb_microphone PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/src
    ${CMAKE_CURRENT_LIST_DIR}/src/include
)

target_link_libraries(usb_microphone PRIVATE
    pico_stdlib
    hardware_i2c
    tinyusb_device
    tinyusb_board
)

pico_add_extra_outputs(usb_microphone)
