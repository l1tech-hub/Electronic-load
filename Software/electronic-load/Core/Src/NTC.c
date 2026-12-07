#include "NTC.h"



float NTCGetTemperature(uint32_t adc_value) {

    float resistance = NTCGetResistance(adc_value);

    for (uint32_t i = 0; i < NTC_TABLE_SIZE - 1; i++)
    {
        float r1 = ntc_table[i].resistance;
        float r2 = ntc_table[i + 1].resistance;

        if (resistance >= r2 && resistance <= r1)
        {
            float t1 = ntc_table[i].temperature;
            float t2 = ntc_table[i + 1].temperature;

            return (t1 + (resistance - r1) *
                   (t2 - t1) / (r2 - r1)) * NTC_TOLERANCE_CALIBRATION;
        }
    }

    return (ntc_table[NTC_TABLE_SIZE - 1].temperature * NTC_TOLERANCE_CALIBRATION);
}

inline float NTCGetResistance(uint32_t adc_value) {

    float voltage = (float)adc_value * ADC_REFERENCE / ADC_MAX_VALUE;

    return FIXED_RESISTANCE * voltage / (SUPPLY_VOLTAGE - voltage);
}
