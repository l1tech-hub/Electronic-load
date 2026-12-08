#include "KeyboardRead.h"

#include "main.h"



void KeyboadScanRows(unsigned column, Key_state_t* col_keys) {
  
  col_keys[0].key = column;
  col_keys[0].pressed = HAL_GPIO_ReadPin(ROW_0_GPIO_Port, ROW_0_Pin);

  col_keys[1].key = column += 4;
  col_keys[1].pressed = HAL_GPIO_ReadPin(ROW_1_GPIO_Port, ROW_1_Pin);

  col_keys[2].key = column += 4;
  col_keys[2].pressed = HAL_GPIO_ReadPin(ROW_2_GPIO_Port, ROW_2_Pin);

  col_keys[3].key = column += 4;
  col_keys[3].pressed = HAL_GPIO_ReadPin(ROW_3_GPIO_Port, ROW_3_Pin);
}

inline void KeyboadScanAll(Key_state_t* keys) {

  HAL_GPIO_WritePin(COL_0_GPIO_Port, COL_0_Pin, GPIO_PIN_SET);
  KeyboadScanRows(0, keys);
  HAL_GPIO_WritePin(COL_0_GPIO_Port, COL_0_Pin, GPIO_PIN_RESET);

  HAL_GPIO_WritePin(COL_1_GPIO_Port, COL_1_Pin, GPIO_PIN_SET);
  KeyboadScanRows(1, keys + 4);
  HAL_GPIO_WritePin(COL_1_GPIO_Port, COL_1_Pin, GPIO_PIN_RESET);

  HAL_GPIO_WritePin(COL_2_GPIO_Port, COL_2_Pin, GPIO_PIN_SET);
  KeyboadScanRows(2, keys + 8);
  HAL_GPIO_WritePin(COL_2_GPIO_Port, COL_2_Pin, GPIO_PIN_RESET);

  HAL_GPIO_WritePin(COL_3_GPIO_Port, COL_3_Pin, GPIO_PIN_SET);
  KeyboadScanRows(3, keys + 12);
  HAL_GPIO_WritePin(COL_3_GPIO_Port, COL_3_Pin, GPIO_PIN_RESET);
}

inline void KeyboadScanCol3(Key_state_t* col_3_keys) {

  HAL_GPIO_WritePin(COL_3_GPIO_Port, COL_3_Pin, GPIO_PIN_SET);
  KeyboadScanRows(3, col_3_keys);
  HAL_GPIO_WritePin(COL_3_GPIO_Port, COL_3_Pin, GPIO_PIN_RESET);
}

