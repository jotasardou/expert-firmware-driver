# == DO NOT EDIT THE FOLLOWING LINES for the Raspberry Pi Pico VS Code Extension to work ==
if(WIN32)
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()
set(sdkVersion 2.2.0)
set(toolchainVersion 14_2_Rel1)
set(picotoolVersion 2.2.0-a4)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()
# ====================================================================================
set(PICO_BOARD pico2 CACHE STRING "Board type")

cmake_minimum_required(VERSION 3.13)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)


if(WIN32)
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()
set(sdkVersion 2.2.0)
set(toolchainVersion 14_2_Rel1)
set(picotoolVersion 2.2.0-a4)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()

# 3. Inicialização do SDK
include(pico_sdk_import.cmake)
project(expert_firmware_driver C CXX ASM)
pico_sdk_init()



# Primeiro: Adicionamos a Biblioteca (O Driver)
# O CMake entra na pasta, lê o arquivo de lá e "aprende" o que é driver_mpu6050
add_subdirectory(lib/driver_mpu6050)

# Segundo: Adicionamos o Exemplo de Uso
# O CMake entra na pasta e cria o executável 'simple_read' definido lá dentro.
# Como já lemos a lib acima, o exemplo vai conseguir encontrá-la.
add_subdirectory(examples/simple_read)
