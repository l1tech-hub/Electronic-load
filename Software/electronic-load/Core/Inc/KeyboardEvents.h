#ifndef KEYBOARD_EVENTS
#define KEYBOARD_EVENTS


#include "KeyboardRead.h"


#define KEYBOARD_DEBOUNCE_MS 50u



typedef enum {
    KEY_EVENT_NONE,
    KEY_EVENT_PRESSED,
    KEY_EVENT_RELEASED
} KeyEventType_t;


typedef struct {
    Key_t key;
    KeyEventType_t type;
} KeyEvent_t;

typedef struct {
    bool stableState;
    bool candidateState;
    uint32_t candidateSince;
} KeyDebounce_t;

typedef struct {
    KeyDebounce_t keys[KEY_COUNT];
} KeyboardEvents_t;



void KeyboardEventsInit(KeyboardEvents_t* keyboard);

void KeyboardEventsUpdate(KeyboardEvents_t* keyboard, const Key_state_t rawKeys[KEY_COUNT],
    uint32_t currentTime, KeyEvent_t events[KEY_COUNT]);



#endif
