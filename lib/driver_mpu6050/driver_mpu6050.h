#ifndef DRIVER_MPU6050_H
#define DRIVER_MPU6050_H

#include "hardware/i2c.h"
#include <stdint.h>
#include <stdbool.h>

// Endereço padrão do MPU6050
#define MPU6050_ADDR 0x68

/**
 * @brief Estrutura de configuração do MPU6050
 * Mantivemos o nome 'mpu6050_config_t' para seguir boas práticas,
 * mas a estrutura interna reflete o pedido do site.
 */
typedef struct {
    i2c_inst_t *i2c;    // Instância do I2C (i2c0 ou i2c1)
    uint pin_sda;       // Pino SDA
    uint pin_scl;       // Pino SCL
    int acc_scale;      // Escala do acelerômetro (0=2g, 1=4g, 2=8g, 3=16g)
} mpu6050_config_t;

// =============================================================================
// Funções de Inicialização e Configuração
// =============================================================================

/**
 * @brief Configura o struct (apenas preenche os dados, não toca no hardware ainda)
 * Equivalente a: mpu6050_set_config
 */
void mpu6050_set_config(mpu6050_config_t *config, i2c_inst_t *i2c, uint pin_sda, uint pin_scl, int acc_scale);

/**
 * @brief Inicializa o hardware (I2C e o Sensor)
 * Equivalente a: mpu6050_init
 * @return 0 se sucesso, negativo se erro
 */
int mpu6050_init(mpu6050_config_t config);

/**
 * @brief Reseta o sensor para configurações de fábrica
 * Equivalente a: mpu6050_reset
 * @return 0 se sucesso
 */
int mpu6050_reset(mpu6050_config_t config);

// =============================================================================
// Funções de Leitura (Polling)
// =============================================================================

/**
 * @brief Lê os dados brutos (raw) do acelerômetro
 * @param accel Vetor de 3 posições onde os dados (X, Y, Z) serão salvos
 */
int mpu6050_read_acc(mpu6050_config_t config, int16_t accel[3]);

/**
 * @brief Lê os dados brutos (raw) do giroscópio
 * @param gyro Vetor de 3 posições onde os dados (X, Y, Z) serão salvos
 */
int mpu6050_read_gyro(mpu6050_config_t config, int16_t gyro[3]);

/**
 * @brief Lê a temperatura bruta
 * @param temp Ponteiro onde a temperatura será salva
 */
int mpu6050_read_temp(mpu6050_config_t config, int16_t *temp);

// =============================================================================
// Funções de Detecção de Movimento (Motion Detection)
// =============================================================================

// Define o limiar de detecção (Threshold)
void mpu_set_motion_detection_threshold(mpu6050_config_t config, uint8_t threshold);

// Define a duração para disparar o evento
void mpu_set_motion_detection_duration(mpu6050_config_t config, uint8_t duration);

// Habilita ou desabilita a interrupção de motion detection
void mpu_set_motion_detection_enabled(mpu6050_config_t config, bool enabled);

#endif // DRIVER_MPU6050_H