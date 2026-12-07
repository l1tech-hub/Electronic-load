#include "MovingAverage.h"



void MAInit(MovingAverage *filter)
{
    filter->sum = 0.0f;
    filter->index = 0;
    filter->count = 0;

    for (uint16_t i = 0; i < MA_FILTER_SIZE; i++)
    {
        filter->buffer[i] = 0.0f;
    }
}

float MAUpdate(MovingAverage *filter, float value)
{
    filter->sum -= filter->buffer[filter->index];

    filter->buffer[filter->index] = value;
    filter->sum += value;

    filter->index = (filter->index + 1) % MA_FILTER_SIZE;

    if (filter->count < MA_FILTER_SIZE)
        filter->count++;

    return filter->sum / (float)filter->count;
}
