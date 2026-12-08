#include "Display.h"

#include "ssd1306.h"
#include "ssd1306_fonts.h"
#include "cmsis_os.h"

#include <stdio.h>
#include <string.h>



inline void DisplayOperMenuInit() {

  ssd1306_Fill(Black);
  ssd1306_SetCursor(15, 0);
  ssd1306_WriteString("Operation mode", Font_7x10, White);
  ssd1306_Line(0, 11, 128, 11, White);
  ssd1306_SetCursor(0, 15);
  ssd1306_WriteString("Current", Font_7x10, White);
  ssd1306_SetCursor(0, 28);
  ssd1306_WriteString("Power", Font_7x10, White);
  ssd1306_SetCursor(0, 41);
  ssd1306_WriteString("Resistance", Font_7x10, White);
  ssd1306_SetCursor(0, 54);
  ssd1306_WriteString("Battery", Font_7x10, White);
}

void DisplayMenuSelect(int row) {
  ssd1306_FillRectangle(122, 17 + row * 13, 126, 21 + row * 13, White);
}

void DisplayMenuUnselect(int row) {
  ssd1306_FillRectangle(122, 17 + row * 13, 126, 21 + row * 13, Black);
}

void DisplayMenuDown(int* selected_row, int max_rows) {

  if (*selected_row >= max_rows)
      return;

  DisplayMenuUnselect(*selected_row);
  (*selected_row)++;
  DisplayMenuSelect(*selected_row);
}

void DisplayMenuUp(int* selected_row, int max_rows) {

  if (*selected_row <= 0)
      return;
  DisplayMenuUnselect(*selected_row);
  (*selected_row)--;
  DisplayMenuSelect(*selected_row);
}

void RunDisplayTask() {
 
  (void)osThreadFlagsClear(
      DISPLAY_DMA_DONE | DISPLAY_DMA_ERROR);
 
  ssd1306_UpdateScreen_DMA();
 
  while (ssd1306_DMA_IsBusy()) {
 
    ssd1306_DMA_Process();
 
    if (ssd1306_DMA_HasError()) {
      break;
    }
 
    if (ssd1306_DMA_IsWaitingForTransfer()) {
 
      uint32_t flags = osThreadFlagsWait(
          DISPLAY_DMA_DONE | DISPLAY_DMA_ERROR,
          osFlagsWaitAny,
          osWaitForever);

      if ((flags & osFlagsError) != 0U) {
        break;
      }
    }
  }
 
  if (ssd1306_DMA_HasError()) {
      // Обработать ошибку; перед новым запуском
      // нужно корректно восстановить автомат состояний.
  }
}

inline void DisplayCurrentScreenInit() {

  ssd1306_Fill(Black);
  ssd1306_SetCursor(0, 0);
  ssd1306_WriteString("Status: ", Font_7x10, White);
  ssd1306_SetCursor(0, 13);
  ssd1306_WriteString("Set: ", Font_7x10, White);
  ssd1306_Line(0, 23, 128, 23, White);
  ssd1306_SetCursor(67, 32);
  ssd1306_WriteString("V", Font_7x10, White);
  ssd1306_SetCursor(67, 53);
  ssd1306_WriteString("A", Font_7x10, White);
  ssd1306_DrawCircle(119, 31, 1, White);
  ssd1306_SetCursor(121, 32);
  ssd1306_WriteString("C", Font_7x10, White);
  ssd1306_SetCursor(119, 52);
  ssd1306_WriteString("W", Font_7x10, White);
}

inline void DisplayScreenSetStatus(LoadStatus status) {

  ssd1306_FillRectangle(52, 0, 128, 7, Black);
  ssd1306_SetCursor(52, 0);

  switch (status) {
    case STATUS_IDLE: 
      ssd1306_WriteString("idle", Font_7x10, White);
      break;
    case STATUS_RUNNING: 
      ssd1306_WriteString("running", Font_7x10, White);
      break;
    case STATUS_OVERHEAT:
      ssd1306_WriteString("overheat", Font_7x10, White);
      break;
    case STATUS_ERROR: 
      ssd1306_WriteString("error", Font_7x10, White);
      break;
  }                
}

inline void DisplayScreenSetVoltage(float voltage) {

  char voltage_str[12];
  uint32_t voltage_mv = (uint32_t)(voltage * 1000.0f);

  snprintf(
      voltage_str,
      sizeof(voltage_str),
      "%lu.%03lu",
      (unsigned long)(voltage_mv / 1000),
      (unsigned long)((voltage_mv % 1000))
  );
  
  ssd1306_FillRectangle(0, 26, 65, 44, Black);
  ssd1306_SetCursor(0, 26);
  ssd1306_WriteString(voltage_str, Font_11x18, White);
}

inline void DisplayScreenSetCurrent(float current) {

  char current_str[12];
  uint32_t current_mv = (uint32_t)(current * 1000.0f);

  snprintf(
      current_str,
      sizeof(current_str),
      "%lu.%03lu",
      (unsigned long)(current_mv / 1000),
      (unsigned long)((current_mv % 1000))
  );
  
  ssd1306_FillRectangle(0, 46, 65, 64, Black);
  ssd1306_SetCursor(0, 46);
  ssd1306_WriteString(current_str, Font_11x18, White);
}

inline void DisplayScreenSetTemperature(unsigned temperature) {

  char temperature_str[4];

  unsigned shift = 3 - snprintf(temperature_str, sizeof(temperature_str), "%u", temperature);
  
  ssd1306_FillRectangle(84, 26, 118, 44, Black);
  ssd1306_SetCursor(84 + shift * 11, 26);
  ssd1306_WriteString(temperature_str, Font_11x18, White);
}

inline void DisplayScreenSetPower(unsigned power) {

  char power_str[4];

  unsigned shift = 3 - snprintf(power_str, sizeof(power_str), "%u", power);
  
  ssd1306_FillRectangle(84, 46, 118, 64, Black);
  ssd1306_SetCursor(84 + shift * 11, 46);
  ssd1306_WriteString(power_str, Font_11x18, White);
}



static void InputFormClearArea(uint8_t top, uint8_t bottom) {

  for (uint8_t y = top; y <= bottom; y++) {
      ssd1306_Line(0, y, 127, y, Black);
  }
}

static void InputFormDrawNumber(const InputFormState* form, char* unit) {

  uint8_t digitCount = form->integerDigits + form->precision;

  if (digitCount == 0 || digitCount > INPUT_MAX_DIGITS)
      return;

  char buffer[INPUT_MAX_DIGITS + 2];
  uint8_t pos = 0;

  for (uint8_t i = 0; i < digitCount; i++) {

      buffer[pos++] = '0' + form->digits[i];

      if (form->precision > 0 &&
          i == form->integerDigits - 1) {

          buffer[pos++] = '.';
      }
  }

  buffer[pos] = '\0';

  uint8_t numberWidth = pos * 11;
  uint8_t unitWidth = strlen(unit) * 11;

  uint8_t spacing = (unitWidth > 0) ? 6 : 0;
  uint8_t totalWidth = numberWidth + unitWidth + spacing;

  uint8_t startX = (128 - totalWidth) / 2;

  ssd1306_SetCursor(startX, 29);
  ssd1306_WriteString(buffer, Font_11x18, White);

  if (unitWidth > 0) {
      ssd1306_SetCursor(startX + numberWidth + spacing, 29);
      ssd1306_WriteString(unit, Font_11x18, White);
  }

  uint8_t cursorPosition = form->cursor;

  if (cursorPosition >= digitCount)
      cursorPosition = digitCount - 1;

  if (form->precision > 0 &&
      cursorPosition >= form->integerDigits) {

      cursorPosition++;
  }

  uint8_t cursorX = startX + cursorPosition * 11;

  ssd1306_Line(cursorX, 50, cursorX + 8, 50, White);
}

void InputFormOpen(InputFormState* form, const uint8_t* initialDigits, uint8_t integerDigits,
  uint8_t precision, uint32_t maxScaled) {

  uint8_t count = integerDigits + precision;

  if (count == 0 || count > INPUT_MAX_DIGITS)
      return;

  memset(form->digits, 0, sizeof(form->digits));

  memcpy(form->digits, initialDigits, count);

  form->integerDigits = integerDigits;
  form->precision = precision;
  form->cursor = 0;
  form->maxScaled = maxScaled;
  form->active = true;
}

inline void InputFormDraw(const InputFormState* form, char* title, char* unit) {

  if (!form->active)
      return;

  InputFormClearArea(12, 63);

  uint8_t titleWidth = strlen(title) * 7;
  uint8_t titleX = (128 - titleWidth) / 2;

  ssd1306_SetCursor(titleX, 15);
  ssd1306_WriteString(title, Font_7x10, White);

  InputFormDrawNumber(form, unit);
}

inline void InputFormDrawValue(const InputFormState* form, char* unit) {

  if (!form->active)
      return;

  InputFormClearArea(27, 51);
  InputFormDrawNumber(form, unit);
}

inline void InputFormClear(void) {
  InputFormClearArea(12, 63);
}

