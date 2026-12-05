#ifndef DISPLAY
#define DISPLAY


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



#endif

