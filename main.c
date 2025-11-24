#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/uart.h"

// Definição dos pinos UART0
#define UART_ID uart0
#define BAUD_RATE 115200
#define UART_TX_PIN 0
#define UART_RX_PIN 1

// Pino do Sensor
#define SENSOR_PIN 15 

// Variável global
volatile int sensor_status = 0; 

int main() {
    // Inicializa UART padrão (GP0/GP1)
    stdio_uart_init_full(UART_ID, BAUD_RATE, UART_TX_PIN, UART_RX_PIN);
    
    printf("Iniciando Debug do KY-033\n");

    // Configuração do Sensor
    gpio_init(SENSOR_PIN);
    gpio_set_dir(SENSOR_PIN, GPIO_IN);

    while (true) {
        
        // Leitura física do sensor
        sensor_status = gpio_get(SENSOR_PIN);

        // Lógica de decisão
        if (sensor_status == 0) {
            printf("Linha Detectada! (Valor: %d)\n", sensor_status);
        } else {
            printf("Sem Linha. (Valor: %d)\n", sensor_status);
        }

        sleep_ms(500);
    }
}