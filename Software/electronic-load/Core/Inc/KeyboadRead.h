#ifndef KEYBOARD_READ
#define KEYBOARD_READ



#include <stdint.h>
#include <stdbool.h>


#define KEY_COUNT 16;


typedef enum {
    k_1,    k_2, k_3,    k_A,
    k_4,    k_5, k_6,    k_B,
    k_7,    k_8, k_9,    k_C,
    k_star, k_0, k_hash, k_D,
} Key_t;

typedef struct {
  Key_t key;
  bool pressed;
} Key_state_t;



void KeyboadScanAll(Key_state_t* keys);

void KeyboadScanCol3(Key_state_t* keys);



#endif

