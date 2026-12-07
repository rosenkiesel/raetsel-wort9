#ifndef INPUT_H
#define INPUT_H

typedef enum {
    KEY_NONE,
    KEY_UP,
    KEY_DOWN,
    KEY_LEFT,
    KEY_RIGHT,
    KEY_DIGIT,
    KEY_QUIT
} KeyType;

typedef struct {
    KeyType type;
    int digit;
} KeyEvent;

void input_init(void);
void input_restore(void);
KeyEvent input_read(void);

#endif
