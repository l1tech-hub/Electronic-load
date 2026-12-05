#include "KeyboadRead.h"

#include "main.h"



void KeyboadScanAll(Key_state_t* col_3_keys) {



}

void KeyboadScanCol3(Key_state_t* col_3_keys) {

  HAL_GPIO_WritePin(COL_3_GPIO_Port, COL_3_Pin, GPIO_PIN_SET);

  col_3_keys[0].key = k_A;
  col_3_keys[0].pressed = HAL_GPIO_ReadPin(ROW_0_GPIO_Port, ROW_0_Pin);

  col_3_keys[1].key = k_B;
  col_3_keys[1].pressed = HAL_GPIO_ReadPin(ROW_1_GPIO_Port, ROW_1_Pin);

  col_3_keys[2].key = k_C;
  col_3_keys[2].pressed = HAL_GPIO_ReadPin(ROW_2_GPIO_Port, ROW_2_Pin);

  col_3_keys[3].key = k_D;
  col_3_keys[3].pressed = HAL_GPIO_ReadPin(ROW_3_GPIO_Port, ROW_3_Pin);

  HAL_GPIO_WritePin(COL_3_GPIO_Port, COL_3_Pin, GPIO_PIN_RESET);
}

