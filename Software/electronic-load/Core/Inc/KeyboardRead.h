#ifndef KEYBOARD_READ
#define KEYBOARD_READ



#include <stdint.h>
#include <stdbool.h>


#define KEY_COUNT 16


typedef enum {
    K_1 = 0,     K_2 = 1,  K_3 = 2,     K_A = 3,
    K_4 = 4,     K_5 = 5,  K_6 = 6,     K_B = 7,
    K_7 = 8,     K_8 = 9,  K_9 = 10,    K_C = 11,
    K_star = 12, K_0 = 13, K_hash = 14, K_D = 15,
} Key_t;

typedef struct {
  Key_t key;
  bool pressed;
} Key_state_t;



void KeyboadScanAll(Key_state_t* keys);

void KeyboadScanCol3(Key_state_t* col_3_keys);



#endif

