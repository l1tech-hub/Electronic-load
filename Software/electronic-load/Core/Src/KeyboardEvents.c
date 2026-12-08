#include "KeyboardEvents.h"



void KeyboardEventsInit(KeyboardEvents_t* keyboard) {

  for (uint8_t i = 0; i < KEY_COUNT; i++) {
    keyboard->keys[i].stableState = false;
    keyboard->keys[i].candidateState = false;
    keyboard->keys[i].candidateSince = 0;
  }
}


void KeyboardEventsUpdate(KeyboardEvents_t* keyboard, const Key_state_t rawKeys[KEY_COUNT],
    uint32_t currentTime, KeyEvent_t events[KEY_COUNT]) {

    for (uint8_t i = 0; i < KEY_COUNT; i++) {

      KeyDebounce_t* key = &keyboard->keys[i];

      events[i].key = rawKeys[i].key;
      events[i].type = KEY_EVENT_NONE;

      if (rawKeys[i].pressed != key->candidateState) {
        key->candidateState = rawKeys[i].pressed;
        key->candidateSince = currentTime;
      }

      if (key->candidateState != key->stableState &&
          (uint32_t)(currentTime - key->candidateSince) >= KEYBOARD_DEBOUNCE_MS) {

        key->stableState = key->candidateState;

        events[i].type = key->stableState ? KEY_EVENT_PRESSED : KEY_EVENT_RELEASED;
      }
    }
}
