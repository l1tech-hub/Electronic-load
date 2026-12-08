#ifndef DISPLAY
#define DISPLAY

#include <stdint.h>
#include <stdbool.h>



typedef enum{
  STATUS_IDLE,
  STATUS_RUNNING,
  STATUS_OVERHEAT,
  STATUS_ERROR
} LoadStatus;

typedef struct {
    float value;
    float min;
    float max;
    float step;

    uint8_t precision;
    bool active;
} InputFormState;



void DisplayOperMenuInit();

void DisplayMenuSelect(int row);

void DisplayMenuDown(int* current_row, int max_rows);

void DisplayMenuUp(int* current_row, int max_rows);

void RunDisplayTask();

void DisplayCurrentScreenInit();

void DisplayScreenSetStatus(LoadStatus status);

void DisplayScreenSetVoltage(float voltage);

void DisplayScreenSetCurrent(float current);

void DisplayScreenSetTemperature(unsigned temperature);

void DisplayScreenSetPower(unsigned power);



#endif

