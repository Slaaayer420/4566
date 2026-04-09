/**
 * @file    dht11.c
 * @brief   Driver DHT11 — reproduit la logique de la librairie Adafruit DHT
 *          Signal start : LOW 18ms (HAL_Delay) + HIGH 40us (DWT)
 *          Lecture bits : mesure duree HIGH via DWT (comme pulseIn Arduino)
 */
#include "dht11.h"
#include "main.h"

#define DHT11_PORT   DHT11_GPIO_Port
#define DHT11_PIN    DHT11_Pin
#define CPU_MHZ      84

/* ---------------------------------------------------------------
 * Delai microsecondes via DWT
 * --------------------------------------------------------------- */
static void delay_us(uint32_t us)
{
    uint32_t start = DWT->CYCCNT;
    while ((DWT->CYCCNT - start) < (us * CPU_MHZ));
}

/* ---------------------------------------------------------------
 * Mesurer duree d'un niveau logique en µs (comme pulseIn Arduino)
 * Retourne 0 si timeout
 * --------------------------------------------------------------- */
static uint32_t pulse_in(GPIO_PinState level, uint32_t timeout_us)
{
    uint32_t start;

    /* Attendre que le niveau arrive */
    start = DWT->CYCCNT;
    while (HAL_GPIO_ReadPin(DHT11_PORT, DHT11_PIN) != level) {
        if ((DWT->CYCCNT - start) > (timeout_us * CPU_MHZ)) return 0;
    }

    /* Mesurer duree du niveau */
    start = DWT->CYCCNT;
    while (HAL_GPIO_ReadPin(DHT11_PORT, DHT11_PIN) == level) {
        if ((DWT->CYCCNT - start) > (timeout_us * CPU_MHZ)) return 0;
    }

    return (DWT->CYCCNT - start) / CPU_MHZ;
}

/* ---------------------------------------------------------------
 * Configurer broche en sortie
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
 * Configurer broche en entree
 * --------------------------------------------------------------- */
static void pin_input(void)
{
    GPIO_InitTypeDef g = {0};
    g.Pin  = DHT11_PIN;
    g.Mode = GPIO_MODE_INPUT;
    g.Pull = GPIO_PULLUP;  /* pull-up interne si pas de resistante externe */
    HAL_GPIO_Init(DHT11_PORT, &g);
}

/* ---------------------------------------------------------------
 * DHT11_Read — meme sequence que la librairie Adafruit
 * --------------------------------------------------------------- */
DHT11_Status_t DHT11_Read(DHT11_Data_t *data)
{
    uint8_t  bytes[5] = {0};
    uint32_t cycles[80];

    /* 1. Signal de start : LOW 18ms puis HIGH 40us */
    pin_output();
    HAL_GPIO_WritePin(DHT11_PORT, DHT11_PIN, GPIO_PIN_RESET);
    HAL_Delay(20);
    HAL_GPIO_WritePin(DHT11_PORT, DHT11_PIN, GPIO_PIN_SET);
    delay_us(40);

    /* 2. Passer en entree */
    pin_input();
    delay_us(10);

    /* 3. Verifier reponse DHT11 (LOW ~80us puis HIGH ~80us) */
    if (pulse_in(GPIO_PIN_RESET, 200) == 0) return DHT11_TIMEOUT;
    if (pulse_in(GPIO_PIN_SET,   200) == 0) return DHT11_TIMEOUT;

    /* 4. Lire 40 bits — mesurer duree LOW puis HIGH pour chaque bit
     * Exactement comme Adafruit : stocker les durees puis decoder */
    for (int i = 0; i < 80; i += 2) {
    	cycles[i]   = pulse_in(GPIO_PIN_RESET, 200);
    	cycles[i+1] = pulse_in(GPIO_PIN_SET,   200);
        if (cycles[i] == 0 || cycles[i+1] == 0) return DHT11_TIMEOUT;
    }

    /* 5. Decoder : HIGH > LOW => '1', sinon '0' */
    for (int i = 0; i < 40; i++) {
        uint32_t low_t  = cycles[2*i];
        uint32_t high_t = cycles[2*i + 1];
        bytes[i/8] <<= 1;
        if (high_t > low_t) bytes[i/8] |= 1;
    }

    /* 6. Checksum */
    uint8_t sum = bytes[0] + bytes[1] + bytes[2] + bytes[3];
    if ((sum & 0xFF) != bytes[4]) return DHT11_CHECKSUM;

    data->humidity = (float)bytes[0] + bytes[1] * 0.1f;
    data->temp_c   = (float)bytes[2] + bytes[3] * 0.1f;

    /* Remettre en output HIGH pour prochaine lecture */
    pin_output();
    HAL_GPIO_WritePin(DHT11_PORT, DHT11_PIN, GPIO_PIN_SET);

    return DHT11_OK;
}
