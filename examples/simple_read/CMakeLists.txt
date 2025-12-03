# Conteúdo de examples/simple_read/CMakeLists.txt
add_executable(simple_read main.c)

target_link_libraries(simple_read
    driver_mpu6050    # Nossa lib (definida no passo anterior)
    pico_stdlib
    hardware_i2c
)

# Cria os arquivos .uf2, etc.
pico_add_extra_outputs(simple_read)