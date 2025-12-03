# Define o nome desta biblioteca
add_library(driver_mpu6050
    driver_mpu6050.c
)

# Expõe nosso arquivo .h para que outros possam "enxergá-lo"
target_include_directories(driver_mpu6050 PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
)

# Nossa biblioteca precisa usar funções do Pico SDK (I2C, GPIO)
# Então, precisamos "linkar" com as bibliotecas do SDK.
target_link_libraries(driver_mpu6050
    hardware_i2c
    pico_stdlib
)

