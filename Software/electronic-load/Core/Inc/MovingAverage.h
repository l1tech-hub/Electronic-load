#ifndef MOVING_AVERAGE
#define MOVING_AVERAGE

#include <stdint.h>



#define MA_FILTER_SIZE 24



typedef struct
{
    float buffer[MA_FILTER_SIZE];
    float sum;
    uint16_t index;
    uint16_t count;
} MovingAverage;



void MAInit(MovingAverage *filter);

float MAUpdate(MovingAverage *filter, float value);



#endif
