cmake_minimum_required(VERSION 3.22.1)
project(tamapoke C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Root of the original firmware (5 levels up from app/src/main/cpp).
get_filename_component(FW_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../../../../.." ABSOLUTE)

add_library(tamapoke SHARED
    jni_bridge.cpp
    shim/Arduino.cpp
    shim/gfx_shim.cpp
    shim/Preferences.cpp
    android_app.cpp
    stubs.cpp
    android_stubs.cpp
    android_sdmon.cpp
    firmware_bundle.cpp

    # --- Original game logic (portable C++ modules) ---
    ${FW_ROOT}/pet.cpp
    ${FW_ROOT}/i18n.cpp
    ${FW_ROOT}/chess.cpp
    ${FW_ROOT}/guest.cpp
    ${FW_ROOT}/holiday.cpp
    ${FW_ROOT}/friendmsg.cpp
    ${FW_ROOT}/linkproto.cpp
    ${FW_ROOT}/walltime.cpp
    ${FW_ROOT}/weather.cpp

    # --- Pendientes de portar (dependen de SD/WiFi/ESP) ---
    # ${FW_ROOT}/farm.cpp
    # ${FW_ROOT}/mailbox.cpp
    # ${FW_ROOT}/memoir.cpp
    # ${FW_ROOT}/photos.cpp
    # ${FW_ROOT}/backup.cpp
    # ${FW_ROOT}/phonesteps.cpp
    # ${FW_ROOT}/audio.cpp
    # ${FW_ROOT}/sdmon.cpp
    # ${FW_ROOT}/rtcbat.cpp
    # ${FW_ROOT}/wifisync.cpp
    # ${FW_ROOT}/link.cpp
    # ${FW_ROOT}/stackchan.cpp
)

target_include_directories(tamapoke PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/shim
    ${FW_ROOT}
)

target_compile_definitions(tamapoke PRIVATE
    TAMAPOKE_ANDROID=1
    ARDUINO=10819
)

find_library(log-lib log)
find_library(android-lib android)
find_library(jnigraphics-lib jnigraphics)
target_link_libraries(tamapoke ${log-lib} ${android-lib} ${jnigraphics-lib})
