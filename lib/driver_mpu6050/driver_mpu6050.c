// lib/driver_mpu6050/driver_mpu6050.c
#include "driver_mpu6050.h"
#include "pico/stdlib.h"

// =============================================================================
// REGISTRADORES (Mantemos escondidos aqui)
// =============================================================================
#define REG_ACCEL_CONFIG    0x1C
#define REG_ACCEL_XOUT_H    0x3B
#define REG_TEMP_OUT_H      0x41
#define REG_GYRO_XOUT_H     0x43
#define REG_PWR_MGMT_1      0x6B
#define REG_WHO_AM_I        0x75
#define REG_MOT_THR         0x1F
#define REG_MOT_DUR         0x20
#define REG_INT_ENABLE      0x38

// =============================================================================
// FUNÇÕES AUXILIARES (Privadas)
// =============================================================================

static void mpu_write_byte(mpu6050_config_t config, uint8_t reg, uint8_t value) {
    uint8_t data[2] = {reg, value};
    i2c_write_blocking(config.i2c, MPU6050_ADDR, data, 2, false);
}

static void mpu_read_bytes(mpu6050_config_t config, uint8_t reg, uint8_t *buffer, uint8_t len) {
    i2c_write_blocking(config.i2c, MPU6050_ADDR, &reg, 1, true);
    i2c_read_blocking(config.i2c, MPU6050_ADDR, buffer, len, false);
}

// =============================================================================
// IMPLEMENTAÇÃO DA API (Aqui vai o código lógico!)
// =============================================================================

void mpu6050_set_config(mpu6050_config_t *config, i2c_inst_t *i2c, uint pin_sda, uint pin_scl, int acc_scale) {
    config->i2c = i2c;
    config->pin_sda = pin_sda;
    config->pin_scl = pin_scl;
    config->acc_scale = acc_scale;
}

int mpu6050_init(mpu6050_config_t config) {
    // 1. Inicializa Hardware
    i2c_init(config.i2c, 400 * 1000);
    gpio_set_function(config.pin_sda, GPIO_FUNC_I2C);
    gpio_set_function(config.pin_scl, GPIO_FUNC_I2C);
    gpio_pull_up(config.pin_sda);
    gpio_pull_up(config.pin_scl);

    // 2. Reset / Acordar
    mpu_write_byte(config, REG_PWR_MGMT_1, 0x00);
    sleep_ms(100);

    // 3. Verificação de ID
    uint8_t who_am_i;
    mpu_read_bytes(config, REG_WHO_AM_I, &who_am_i, 1);
    
    if (who_am_i != 0x68) {
        return 0; // FALHA (Retorna 0 conforme solicitado)
    }

    // 4. Configura Escala
    uint8_t scale_bits = (config.acc_scale & 0x03) << 3; 
    mpu_write_byte(config, REG_ACCEL_CONFIG, scale_bits);

    return 1; // SUCESSO (Retorna 1 conforme solicitado)
}

int mpu6050_reset(mpu6050_config_t config) {
    mpu_write_byte(config, REG_PWR_MGMT_1, 0x80); // Bit de reset
    sleep_ms(100);
    mpu_write_byte(config, REG_PWR_MGMT_1, 0x00); // Acorda de novo
    sleep_ms(100);
    return 1; // Sucesso
}

int mpu6050_read_acc(mpu6050_config_t config, int16_t accel[3]) {
    uint8_t buffer[6];
    mpu_read_bytes(config, REG_ACCEL_XOUT_H, buffer, 6);

    accel[0] = (int16_t)((buffer[0] << 8) | buffer[1]);
    accel[1] = (int16_t)((buffer[2] << 8) | buffer[3]);
    accel[2] = (int16_t)((buffer[4] << 8) | buffer[5]);

    return 1; // Sucesso
}

int mpu6050_read_gyro(mpu6050_config_t config, int16_t gyro[3]) {
    uint8_t buffer[6];
    mpu_read_bytes(config, REG_GYRO_XOUT_H, buffer, 6);

    gyro[0] = (int16_t)((buffer[0] << 8) | buffer[1]);
    gyro[1] = (int16_t)((buffer[2] << 8) | buffer[3]);
    gyro[2] = (int16_t)((buffer[4] << 8) | buffer[5]);

    return 1; // Sucesso
}

int mpu6050_read_temp(mpu6050_config_t config, int16_t *temp) {
    uint8_t buffer[2];
    mpu_read_bytes(config, REG_TEMP_OUT_H, buffer, 2);
    
    *temp = (int16_t)((buffer[0] << 8) | buffer[1]);
    return 1; // Sucesso
}

// ... As funções de motion detection continuam iguais (void) ...
void mpu_set_motion_detection_threshold(mpu6050_config_t config, uint8_t threshold) {
    mpu_write_byte(config, REG_MOT_THR, threshold);
}

void mpu_set_motion_detection_duration(mpu6050_config_t config, uint8_t duration) {
    mpu_write_byte(config, REG_MOT_DUR, duration);
}

void mpu_set_motion_detection_enabled(mpu6050_config_t config, bool enabled) {
    uint8_t current_val;
    mpu_read_bytes(config, REG_INT_ENABLE, &current_val, 1);
    if (enabled) current_val |= (1 << 6);
    else current_val &= ~(1 << 6);
    mpu_write_byte(config, REG_INT_ENABLE, current_val);
}