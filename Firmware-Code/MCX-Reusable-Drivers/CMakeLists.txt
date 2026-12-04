# CROSS COMPILER SETTING
SET(CMAKE_SYSTEM_NAME Generic)
CMAKE_MINIMUM_REQUIRED (VERSION 3.10.0)

# THE VERSION NUMBER
SET (Tutorial_VERSION_MAJOR 1)
SET (Tutorial_VERSION_MINOR 0)

if (DEFINED ENV{SdkRootDirPath})
	SET(SdkRootDirPath "$ENV{SdkRootDirPath}")
endif()

if (NOT DEFINED SdkRootDirPath)
	MESSAGE(FATAL_ERROR "SDK path could not be determined. Please update SdkRootDirPath value from your CMake presets file(s).")
endif()

# ENABLE ASM
ENABLE_LANGUAGE(ASM)

# RESET FLAG VALUES
SET(CMAKE_ASM_FLAGS_DEBUG "")
SET(CMAKE_ASM_FLAGS_RELEASE "")
SET(CMAKE_C_FLAGS_DEBUG "")
SET(CMAKE_C_FLAGS_RELEASE "")
SET(CMAKE_CXX_FLAGS_DEBUG "")
SET(CMAKE_CXX_FLAGS_RELEASE "")
SET(CMAKE_EXE_LINKER_FLAGS_DEBUG "")
SET(CMAKE_EXE_LINKER_FLAGS_RELEASE "")

# CURRENT DIRECTORY
SET(ProjDirPath ${CMAKE_CURRENT_SOURCE_DIR})

SET(EXECUTABLE_OUTPUT_PATH ${ProjDirPath}/${CMAKE_BUILD_TYPE})
SET(LIBRARY_OUTPUT_PATH ${ProjDirPath}/${CMAKE_BUILD_TYPE})

set(CMAKE_USER_MAKE_RULES_OVERRIDE "user_override.cmake")

project(MCX-Reusable-Drivers)
set(MCUX_SDK_PROJECT_NAME MCX-Reusable-Drivers)

include(${ProjDirPath}/flags.cmake)

add_executable(${MCUX_SDK_PROJECT_NAME} "${ProjDirPath}/startup/startup_mcxc444.c"
"${ProjDirPath}/CMSIS/core_cm0plus.h"
"${ProjDirPath}/CMSIS/cmsis_version.h"
"${ProjDirPath}/CMSIS/cmsis_gcc.h"
"${ProjDirPath}/CMSIS/cmsis_compiler.h"
"${ProjDirPath}/CMSIS/m-profile/cmsis_gcc_m.h"
"${ProjDirPath}/CMSIS/m-profile/armv7m_mpu.h"
"${ProjDirPath}/source/semihost_hardfault.c"
"${ProjDirPath}/source/mtb.c"
"${ProjDirPath}/source/button-led/main.c"
"${ProjDirPath}/device/system_MCXC444.h"
"${ProjDirPath}/device/system_MCXC444.c"
"${ProjDirPath}/device/fsl_device_registers.h"
"${ProjDirPath}/device/MCXC444_features.h"
"${ProjDirPath}/device/MCXC444_COMMON.h"
"${ProjDirPath}/device/MCXC444.h"
"${ProjDirPath}/device/periph2/PERI_VREF.h"
"${ProjDirPath}/device/periph2/PERI_USB.h"
"${ProjDirPath}/device/periph2/PERI_UART.h"
"${ProjDirPath}/device/periph2/PERI_TPM.h"
"${ProjDirPath}/device/periph2/PERI_SPI.h"
"${ProjDirPath}/device/periph2/PERI_SMC.h"
"${ProjDirPath}/device/periph2/PERI_SIM.h"
"${ProjDirPath}/device/periph2/PERI_RTC.h"
"${ProjDirPath}/device/periph2/PERI_ROM.h"
"${ProjDirPath}/device/periph2/PERI_RFSYS.h"
"${ProjDirPath}/device/periph2/PERI_RCM.h"
"${ProjDirPath}/device/periph2/PERI_PORT.h"
"${ProjDirPath}/device/periph2/PERI_PMC.h"
"${ProjDirPath}/device/periph2/PERI_PIT.h"
"${ProjDirPath}/device/periph2/PERI_OSC.h"
"${ProjDirPath}/device/periph2/PERI_NV.h"
"${ProjDirPath}/device/periph2/PERI_MTBDWT.h"
"${ProjDirPath}/device/periph2/PERI_MTB.h"
"${ProjDirPath}/device/periph2/PERI_MCM.h"
"${ProjDirPath}/device/periph2/PERI_MCG.h"
"${ProjDirPath}/device/periph2/PERI_LPUART.h"
"${ProjDirPath}/device/periph2/PERI_LPTMR.h"
"${ProjDirPath}/device/periph2/PERI_LLWU.h"
"${ProjDirPath}/device/periph2/PERI_LCD.h"
"${ProjDirPath}/device/periph2/PERI_I2S.h"
"${ProjDirPath}/device/periph2/PERI_I2C.h"
"${ProjDirPath}/device/periph2/PERI_GPIO.h"
"${ProjDirPath}/device/periph2/PERI_FTFA.h"
"${ProjDirPath}/device/periph2/PERI_FLEXIO.h"
"${ProjDirPath}/device/periph2/PERI_FGPIO.h"
"${ProjDirPath}/device/periph2/PERI_DMAMUX.h"
"${ProjDirPath}/device/periph2/PERI_DMA.h"
"${ProjDirPath}/device/periph2/PERI_DAC.h"
"${ProjDirPath}/device/periph2/PERI_CMP.h"
"${ProjDirPath}/device/periph2/PERI_ADC.h"
"${ProjDirPath}/drivers/gpio_config.h"
"${ProjDirPath}/source/button-led/gpio_cfg.h"
"${ProjDirPath}/source/button-led/gpio_cfg.c"
"${ProjDirPath}/drivers/gpio.h"
"${ProjDirPath}/drivers/gpio.c"
)

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
	set_target_properties(${MCUX_SDK_PROJECT_NAME} PROPERTIES SUFFIX ".axf")
endif()

if(${LIBRARY_TYPE} STREQUAL "REDLIB")
    target_include_directories(${MCUX_SDK_PROJECT_NAME} PRIVATE $ENV{ARMGCC_DIR}/redlib/include)
endif()

set(asm_include_directories "${ProjDirPath}/CMSIS"
"${ProjDirPath}/CMSIS/m-profile"
"${ProjDirPath}/device"
"${ProjDirPath}/device/periph2"
"${ProjDirPath}/drivers"
"${ProjDirPath}/source"
)

target_include_directories(${MCUX_SDK_PROJECT_NAME} PRIVATE $<$<COMPILE_LANGUAGE:ASM>:${asm_include_directories}>)

set(c_include_directories "${ProjDirPath}/CMSIS"
"${ProjDirPath}/CMSIS/m-profile"
"${ProjDirPath}/device"
"${ProjDirPath}/device/periph2"
"${ProjDirPath}/drivers"
"${ProjDirPath}/source/button-led"
"${ProjDirPath}/source"
)

target_include_directories(${MCUX_SDK_PROJECT_NAME} PRIVATE $<$<COMPILE_LANGUAGE:C>:${c_include_directories}>)

set(cpp_include_directories "")

target_include_directories(${MCUX_SDK_PROJECT_NAME} PRIVATE $<$<COMPILE_LANGUAGE:CXX>:${cpp_include_directories}>)

set(include_files "")

target_precompile_headers(${MCUX_SDK_PROJECT_NAME} PRIVATE ${include_files})

set(link_directories "")

set(link_libraries "")

target_link_directories(${MCUX_SDK_PROJECT_NAME} PRIVATE ${link_directories})
target_link_libraries(${MCUX_SDK_PROJECT_NAME} PRIVATE -Wl,--start-group)
target_link_libraries(${MCUX_SDK_PROJECT_NAME} PRIVATE ${TARGET_LINK_SYSTEM_LIBRARIES} ${link_libraries})
target_link_libraries(${MCUX_SDK_PROJECT_NAME} PRIVATE -Wl,--end-group)

if(${CMAKE_BUILD_TYPE} STREQUAL "Debug")
	add_custom_command(
		TARGET ${MCUX_SDK_PROJECT_NAME}
		POST_BUILD
		COMMAND $ENV{ARMGCC_DIR}/bin/arm-none-eabi-size "$<TARGET_FILE_NAME:${MCUX_SDK_PROJECT_NAME}>" || true
	)
endif()

