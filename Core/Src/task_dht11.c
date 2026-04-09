/**
 * @file    task_dht11.c
 * @brief   Tache FreeRTOS — DHT11 temperature + humidite
 *
 *  Strategie :
 *    1. Signal start LOW 20ms — vTaskDelay (scheduler actif)
 *    2. Lecture 40 bits     — vTaskSuspendAll (timing precis)
 *    3. Log UART            — apres reprise scheduler
 */
#include "task_dht11.h"
#include "debug_log.h"
#include "main.h"
#include "FreeRTOS.h"
#include "task.h"

#define DHT11_PORT   DHT11_GPIO_Port
#define DHT11_PIN    DHT11_Pin
#define CPU_MHZ      84

#define TEMP_LOW      20
#define TEMP_HIGH     22
#define HUMIDITY_HIGH 55

/* ---------------------------------------------------------------
 * Delai microsecondes via DWT
 * --------------------------------------------------------------- */
static void delay_us(uint32_t us)
{
    uint32_t start = DWT->CYCCNT;
    while ((DWT->CYCCNT - start) < (us * CPU_MHZ));
}

/* ---------------------------------------------------------------
 * Mesurer duree d'un niveau en us (comme pulseIn Arduino)
 * --------------------------------------------------------------- */
static uint32_t pulse_in(GPIO_PinState level, uint32_t timeout_us)
{
    uint32_t start;
    start = DWT->CYCCNT;
    while (HAL_GPIO_ReadPin(DHT11_PORT, DHT11_PIN) != level)
        if ((DWT->CYCCNT - start) > (timeout_us * CPU_MHZ)) return 0;

    start = DWT->CYCCNT;
    while (HAL_GPIO_ReadPin(DHT11_PORT, DHT11_PIN) == level)
        if ((DWT->CYCCNT - start) > (timeout_us * CPU_MHZ)) return 0;

    return (DWT->CYCCNT - start) / CPU_MHZ;
}

/* ---------------------------------------------------------------
 * Configurer PC11 en sortie
 * --------------------------------------------------------------- */
static void pin_output(void)
{
    GPIO_InitTypeDef g = {0};
    g.Pin   = DHT11_PIN;
    g.Mode  = GPIO_MODE_OUTPUT_PP;
    g.Pull  = GPIO_NOPULL;
    g.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(DHT11_PORT, &g);
}

/* ---------------------------------------------------------------
 * Configurer PC11 en entree avec pull-up interne
 * --------------------------------------------------------------- */
static void pin_input(void)
{
    GPIO_InitTypeDef g = {0};
    g.Pin  = DHT11_PIN;
    g.Mode = GPIO_MODE_INPUT;
    g.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(DHT11_PORT, &g);
}

/* ---------------------------------------------------------------
 * Lire DHT11 — appeler apres signal start deja envoye
 * --------------------------------------------------------------- */
static uint8_t dht11_read_bits(int *temp, int *hum)
{
    uint32_t cycles[80];
    uint8_t  bytes[5] = {0};

    pin_input();
    delay_us(10);

    /* Reponse DHT11 */
    if (pulse_in(GPIO_PIN_RESET, 200) == 0) return 0;
    if (pulse_in(GPIO_PIN_SET,   200) == 0) return 0;

    /* Lire 40 bits */
    for (int i = 0; i < 80; i += 2) {
        cycles[i]   = pulse_in(GPIO_PIN_RESET, 200);
        cycles[i+1] = pulse_in(GPIO_PIN_SET,   200);
        if (cycles[i] == 0 || cycles[i+1] == 0) return 0;
    }

    /* Decoder */
    for (int i = 0; i < 40; i++) {
        bytes[i/8] <<= 1;
        if (cycles[2*i+1] > cycles[2*i]) bytes[i/8] |= 1;
    }

    /* Checksum */
    if (((bytes[0]+bytes[1]+bytes[2]+bytes[3]) & 0xFF) != bytes[4])
        return 0;

    *hum  = bytes[0];
    *temp = bytes[2];

    pin_output();
    HAL_GPIO_WritePin(DHT11_PORT, DHT11_PIN, GPIO_PIN_SET);

    return 1;
}

void task_dht11_run(void *argument)
{
    int temp = 0, hum = 0;
    uint8_t errors = 0;

    debug_print("[DHT11] Tache demarree\r\n");

    /* Stabilisation au boot */
    vTaskDelay(pdMS_TO_TICKS(3000));

    TickType_t xLastWake = xTaskGetTickCount();

    for (;;)
    {
        vTaskDelayUntil(&xLastWake, pdMS_TO_TICKS(3000));

        /* Etape 1 : signal start avec scheduler actif */
        pin_output();
        HAL_GPIO_WritePin(DHT11_PORT, DHT11_PIN, GPIO_PIN_RESET);
        vTaskDelay(pdMS_TO_TICKS(20));
        HAL_GPIO_WritePin(DHT11_PORT, DHT11_PIN, GPIO_PIN_SET);

        /* Etape 2 : lecture bits avec scheduler suspendu */
        vTaskSuspendAll();
        uint8_t ok = dht11_read_bits(&temp, &hum);
        xTaskResumeAll();

        /* Etape 3 : log */
        if (ok) {
            errors = 0;
            debug_printf("[DHT11] T=%dC  H=%d%%\r\n", temp, hum);

            if (temp < TEMP_LOW)
                debug_printf("[DHT11] AVERT: Temp basse %dC\r\n", temp);
            else if (temp > TEMP_HIGH)
                debug_printf("[DHT11] AVERT: Temp haute %dC\r\n", temp);

            if (hum > HUMIDITY_HIGH)
                debug_printf("[DHT11] AVERT: Humidite %d%%\r\n", hum);
        } else {
            errors++;
            debug_printf("[DHT11] ERREUR #%d\r\n", errors);
        }
    }
}
