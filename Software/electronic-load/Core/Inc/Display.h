#ifndef DISPLAY
#define DISPLAY



#include <stdint.h>



typedef enum{
  idle,
  running,
  overheat,
  error
} LoadStatus;


void DisplayOperMenuInit();

void DisplayMenuSelect(int row);

void DisplayMenuDown(int* current_row, int max_rows);

void DisplayMenuUp(int* current_row, int max_rows);

void RunDisplayTask();

void DisplayCurrentScreenInit();

void DisplayScreenSetStatus(LoadStatus status);

void DisplayScreenSetVoltage(double voltage);

void DisplayScreenSetCurrent(double current);

void DisplayScreenSetTemperature(unsigned temperature);

void DisplayScreenSetPower(unsigned power);



#endif

