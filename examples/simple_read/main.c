// examples/simple_read/main.c
#include <stdio.h>
#include "pico/stdlib.h"
#include "driver_mpu6050.h"

int main() {
    // Inicializa a USB para o printf funcionar
    stdio_init_all();

    // Aguarda um pouco para dar tempo de abrirmos o monitor serial após conectar
    sleep_ms(2000);
    printf("Iniciando MPU6050...\n");

    // 1. Configuração
    mpu6050_config_t config;
    
    // Configura: I2C0, SDA=GP4, SCL=GP5, Escala=2g (0)
    mpu6050_set_config(&config, i2c0, 20, 21, 0);

    // 2. Inicialização
    // Se retornar 1 é Sucesso, se retornar 0 é Falha.
    int status = mpu6050_init(config);
    
    if (status == 1) {
        printf("MPU6050 Inicializado com Sucesso! :)\n");
    } else {
        printf("Falha ao encontrar o MPU6050. Verifique as conexoes! :(\n");
    }
    

    // 3. Reset (Opcional, só para testar a função)
    mpu6050_reset(config);

    // Variáveis para guardar os dados
    int16_t accel[3];
    int16_t gyro[3];
    int16_t temp;

    // Loop Infinito
    while (true) {
        // Faz as leituras
        mpu6050_read_acc(config, accel);
        mpu6050_read_gyro(config, gyro);
        mpu6050_read_temp(config, &temp);

        // Conversão simples para graus Celsius (fórmula do datasheet)
        // Temp em C = (Raw / 340.0) + 36.53
        float temp_c = (temp / 340.0) + 36.53;

        // Imprime os dados
        // Exibe Aceleração X, Y, Z e Temperatura
        printf("Acc: X=%d Y=%d Z=%d | Temp: %.2f C\n", accel[0], accel[1], accel[2], temp_c);

        sleep_ms(500); // Atualiza a cada meio segundo
    }

    return 0;
}