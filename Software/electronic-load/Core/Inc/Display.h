#ifndef DISPLAY
#define DISPLAY

#include <stdint.h>
#include <stdbool.h>



#define INPUT_MAX_DIGITS 5u


typedef enum{
  STATUS_IDLE,
  STATUS_RUNNING,
  STATUS_OVERHEAT,
  STATUS_ERROR
} LoadStatus;

typedef enum {
  DISP_STATE_OPER_MENU,

  DISP_STATE_CURRENT_SCREEN,
  DISP_STATE_RESISTANCE_SCREEN,
  DISP_STATE_POWER_SCREEN,
  DISP_STATE_BATTERY_SCREEN,

  DISP_STATE_SET_CURRENT,
  DISP_STATE_SET_RESISTANCE,
  DISP_STATE_SET_POWER
} DisplayState;


typedef struct {
  uint8_t digits[INPUT_MAX_DIGITS];

  uint8_t integerDigits;
  uint8_t precision;
  uint8_t cursor;

  uint32_t maxScaled;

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


void InputFormOpen(InputFormState* form, const uint8_t* initialDigits, uint8_t integerDigits,
  uint8_t precision, uint32_t maxScaled);

void InputFormDraw(const InputFormState* form, char* title, char* unit);

void InputFormDrawValue(const InputFormState* form, char* unit);

void InputFormClear(void);


#endif

