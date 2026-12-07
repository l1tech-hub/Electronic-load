#ifndef NTC_H
#define NTC_H

#include <stdint.h>



typedef enum
{
    NTC_OK = 0,
    NTC_ERROR_INVALID_ARGUMENT,
    NTC_ERROR_OUT_OF_RANGE
} NTC_Status;

typedef struct
{
    float resistance;
    float temperature;
} NTC_Point;



static const struct
{
    float resistance;
    float temperature;
} ntc_table[] =
{
    {1214600.0f, -55.0f},
    {844390.0f,  -50.0f},
    {592430.0f,  -45.0f},
    {419380.0f,  -40.0f},
    {299470.0f,  -35.0f},
    {215670.0f,  -30.0f},
    {156410.0f,  -25.0f},
    {114660.0f,  -20.0f},
    {84510.0f,   -15.0f},
    {62927.0f,   -10.0f},
    {47077.0f,    -5.0f},
    {35563.0f,     0.0f},
    {27119.0f,     5.0f},
    {20860.0f,    10.0f},
    {16204.0f,    15.0f},
    {12683.0f,    20.0f},
    {10000.0f,    25.0f},
    {7942.0f,     30.0f},
    {6326.8f,     35.0f},
    {5074.0f,     40.0f},
    {4102.6f,     45.0f},
    {3336.3f,     50.0f},
    {2724.3f,     55.0f},
    {2237.0f,     60.0f},
    {1845.9f,     65.0f},
    {1530.5f,     70.0f},
    {1275.5f,     75.0f},
    {1067.7f,     80.0f},
    {899.28f,     85.0f},
    {760.68f,     90.0f},
    {645.24f,     95.0f},
    {549.41f,    100.0f},
    {470.03f,    105.0f},
    {403.58f,    110.0f},
    {347.43f,    115.0f},
    {300.07f,    120.0f},
    {260.06f,    125.0f},
    {226.09f,    130.0f},
    {197.20f,    135.0f},
    {172.51f,    140.0f},
    {151.39f,    145.0f},
    {133.21f,    150.0f},
    {117.54f,    155.0f}
};

#define NTC_TABLE_SIZE   (sizeof(ntc_table) / sizeof(ntc_table[0]))

#define ADC_MAX_VALUE             65536U
#define FIXED_RESISTANCE          10000.0f        // Ohms
#define ADC_REFERENCE             3.3f
#define SUPPLY_VOLTAGE            5.0f

#define NTC_TOLERANCE_CALIBRATION 0.89f



#include <stdint.h>

float NTCGetTemperature(uint32_t adc_value);

float NTCGetResistance(uint32_t adc_value);



#endif
