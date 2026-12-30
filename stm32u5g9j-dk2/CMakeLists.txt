cmake_minimum_required(VERSION 3.22)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Debug")
endif()

set(CMAKE_PROJECT_NAME stm32u5g9j-dk2)
include("cmake/gcc-arm-none-eabi.cmake")

project(${CMAKE_PROJECT_NAME} LANGUAGES C CXX ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_EXTENSIONS ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)

list(PREPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake")

set(SLINT_TARGET_ARCHITECTURE thumbv8m.main-none-eabihf)
find_package(Slint REQUIRED)

file(GLOB HAL_SOURCES CONFIGURE_DEPENDS Drivers/STM32U5xx_HAL_Driver/Src/*.c)

add_executable(${CMAKE_PROJECT_NAME}
    startup_stm32u5g9xx.s
    Core/Src/appmain.cpp
    Core/Src/main.c
    Core/Src/stm32u5xx_it.c
    Core/Src/syscalls.c
    Core/Src/sysmem.c
    Core/Src/system_stm32u5xx.c
    Drivers/BSP/Components/gt911/gt911.c
    Drivers/BSP/Components/gt911/gt911_reg.c
    Drivers/BSP/STM32U5G9J-DK2/stm32u5g9j_discovery.c
    Drivers/BSP/STM32U5G9J-DK2/stm32u5g9j_discovery_bus.c
    Drivers/BSP/STM32U5G9J-DK2/stm32u5g9j_discovery_lcd.c
    Drivers/BSP/STM32U5G9J-DK2/stm32u5g9j_discovery_ts.c
    ${HAL_SOURCES}
)

target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE Core/Inc)
target_include_directories(${CMAKE_PROJECT_NAME} SYSTEM PRIVATE
    Drivers/BSP/STM32U5G9J-DK2
    Drivers/BSP/Components/Common
    Drivers/STM32U5xx_HAL_Driver/Inc
    Drivers/CMSIS/Device/ST/STM32U5xx/Include
    Drivers/CMSIS/Include
)

target_compile_definitions(${CMAKE_PROJECT_NAME} PRIVATE
    USE_HAL_DRIVER
    STM32U5G9xx
    SLINT_STM32_BSP_NAME=stm32u5g9j_discovery
)

slint_target_sources(${CMAKE_PROJECT_NAME} .)

set_target_properties(${CMAKE_PROJECT_NAME} PROPERTIES
    SLINT_EMBED_RESOURCES embed-for-software-renderer
)

target_link_libraries(${CMAKE_PROJECT_NAME} PRIVATE Slint::Slint)
