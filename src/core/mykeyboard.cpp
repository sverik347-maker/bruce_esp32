#include "mykeyboard.h"
#include "core/utils.h"
#include "core/wifi/webInterface.h"
#include "modules/ir/custom_ir.h"
#include "modules/rf/rf_send.h"
#include "powerSave.h"
#include "sd_functions.h"
#include <ArduinoJson.h>

#ifndef HAS_1_BUTTON
#define HAS_1_BUTTON 0
#endif

int max_FM_size = tftWidth / (LW * FM) - 1;
int max_FP_size = tftWidth / (LW)-2;

// QWERTY KEYSET
const int qwerty_keyboard_width = 12;
const int qwerty_keyboard_height = 4;
char qwerty_keyset[qwerty_keyboard_height][qwerty_keyboard_width][2] = {
    //  4 lines, with 12 characters, capital and lowercase
    {{'1', '!'},
     {'2', '@'},
     {'3', '#'},
     {'4', '$'},
     {'5', '%'},
     {'6', '^'},
     {'7', '&'},
     {'8', '*'},
     {'9', '('},
     {'0', ')'},
     {'-', '_'},
     {'=', '+'} },
    {{'q', 'Q'},
     {'w', 'W'},
     {'e', 'E'},
     {'r', 'R'},
     {'t', 'T'},
     {'y', 'Y'},
     {'u', 'U'},
     {'i', 'I'},
     {'o', 'O'},
     {'p', 'P'},
     {'[', '{'},
     {']', '}'} },
    {{'a', 'A'},
     {'s', 'S'},
     {'d', 'D'},
     {'f', 'F'},
     {'g', 'G'},
     {'h', 'H'},
     {'j', 'J'},
     {'k', 'K'},
     {'l', 'L'},
     {';', ':'},
     {'"', '\''},
     {'|', '\\'}},
    {{'\\', '|'},
     {'z', 'Z'},
     {'x', 'X'},
     {'c', 'C'},
     {'v', 'V'},
     {'b', 'B'},
     {'n', 'N'},
     {'m', 'M'},
     {',', '<'},
     {'.', '>'},
     {'?', '/'},
     {'/', '/'} }
};

// AZERTY KEYSET (French)
const int azerty_keyboard_width = 12;
const int azerty_keyboard_height = 4;
char azerty_keyset[azerty_keyboard_height][azerty_keyboard_width][2] = {
    // Row 1: numbers / symbols
    {{'1', '&'},
     {'2', '\xc3'}, // é
     {'3', '"'},
     {'4', '\''},
     {'5', '('},
     {'6', '-'},
     {'7', '\xe8'}, // è
     {'8', '_'},
     {'9', '\xe7'}, // ç
     {'0', '\xe0'}, // à
     {')', '\xb0'},
     {'=', '+'}                      },
    // Row 2: AZERTY row
    {{'a', 'A'},
     {'z', 'Z'},
     {'e', 'E'},
     {'r', 'R'},
     {'t', 'T'},
     {'y', 'Y'},
     {'u', 'U'},
     {'i', 'I'},
     {'o', 'O'},
     {'p', 'P'},
     {'.', '\xa8'},                                       // . / ¨
     {'$', '\xa3'}}, // $ / £
    // Row 3: QSDFGH row
    {{'q', 'Q'},
     {'s', 'S'},
     {'d', 'D'},
     {'f', 'F'},
     {'g', 'G'},
     {'h', 'H'},
     {'j', 'J'},
     {'k', 'K'},
     {'l', 'L'},
     {'m', 'M'},
     {'\xf9', '%'},                                       // ù / %
     {'*', '\xb5'}}, // * / µ
    // Row 4: WXCVBN row
    {{'<', '>'},
     {'w', 'W'},
     {'x', 'X'},
     {'c', 'C'},
     {'v', 'V'},
     {'b', 'B'},
     {'n', 'N'},
     {',', '?'},
     {';', '.'},
     {':', '/'},
     {'!', '\xa7'},                                       // ! / §
     {'-', '_'}   }
};

// QWERTZ KEYSET (German)
const int qwertz_keyboard_width = 12;
const int qwertz_keyboard_height = 4;
char qwertz_keyset[qwertz_keyboard_height][qwertz_keyboard_width][2] = {
    // Row 1
    {{'1', '!'},
     {'2', '"'},
     {'3', '\xa7'}, // §
     {'4', '$'},
     {'5', '%'},
     {'6', '&'},
     {'7', '/'},
     {'8', '('},
     {'9', ')'},
     {'0', '='},
     {'\xdf', '?'},                          // ß / ?
     {'\'', '`'}                         },
    // Row 2: QWERTZ row
    {{'q', 'Q'},
     {'w', 'W'},
     {'e', 'E'},
     {'r', 'R'},
     {'t', 'T'},
     {'z', 'Z'},
     {'u', 'U'},
     {'i', 'I'},
     {'o', 'O'},
     {'p', 'P'},
     {'\xfc', '\xdc'},                       // ü / Ü
     {'+', '*'}                       },
    // Row 3: ASDF row
    {{'a', 'A'},
     {'s', 'S'},
     {'d', 'D'},
     {'f', 'F'},
     {'g', 'G'},
     {'h', 'H'},
     {'j', 'J'},
     {'k', 'K'},
     {'l', 'L'},
     {'\xf6', '\xd6'}, // ö / Ö
     {'\xe4', '\xc4'}, // ä / Ä
     {'#', '\''}},
    // Row 4: YXCVBN row
    {{'<', '>'},
     {'y', 'Y'},
     {'x', 'X'},
     {'c', 'C'},
     {'v', 'V'},
     {'b', 'B'},
     {'n', 'N'},
     {'m', 'M'},
     {',', ';'},
     {'.', ':'},
     {'-', '_'},
     {'/', '/'}                                             }
};

// HEX KEYSET
const int hex_keyboard_width = 4;
const int hex_keyboard_height = 4;
char hex_keyset[hex_keyboard_height][hex_keyboard_width][2] = {
    {{'0', '0'}, {'1', '1'}, {'2', '2'}, {'3', '3'}},
    {{'4', '4'}, {'5', '5'}, {'6', '6'}, {'7', '7'}},
    {{'8', '8'}, {'9', '9'}, {'A', 'a'}, {'B', 'b'}},
    {{'C', 'c'}, {'D', 'd'}, {'E', 'e'}, {'F', 'f'}},
};

// NUMBERS ONLY KEYSET
const int numpad_keyboard_width = 4;
const int numpad_keyboard_height = 3;
char numpad_keyset[numpad_keyboard_height][numpad_keyboard_width][2] = {
    // 3 lines, with 4 characters each:
    {{'1', '1'}, {'2', '2'}, {'3', '3'}, {'\0', '\0'}},
    {{'4', '4'}, {'5', '5'}, {'6', '6'}, {'.', '.'}  },
    {{'7', '7'}, {'8', '8'}, {'9', '9'}, {'0', '0'}  }
};

#if defined(HAS_TOUCH)
struct box_t {
    int x;
    int y;
    int w;
    int h;
    std::uint16_t color;
    int touch_id = -1;
    char key;
    char key_sh;

    void clear(void) {
        for (int i = 0; i < 8; ++i) { tft.fillRect(x, y, w, h, bruceConfig.bgColor); }
    }
    void draw(void) {
        int ie = touch_id < 0 ? 4 : 8;
        for (int i = 0; i < ie; ++i) {
            tft.drawRect(x, y, w, h, color);
            tft.setTextColor(color);
            tft.drawString(String(key), x + w / 2 - FM * LW / 2, y + h / 2 - FM * LH / 2);
        }
    }
    bool contain(int x, int y) {
        return this->x <= x && x < (this->x + this->w) && this->y <= y && y < (this->y + this->h);
    }
};
#endif

// Retrieves the current keyStroke from InputHandler, resets it after use.
// This function is used in loopTask to get the latest key press.
static SemaphoreHandle_t inputLock_ = nullptr;
static StaticSemaphore_t inputLockStorage;

void inputLockInit() {
    if (inputLock_ == nullptr) inputLock_ = xSemaphoreCreateRecursiveMutexStatic(&inputLockStorage);
}

void inputLock() {
    if (inputLock_ != nullptr) xSemaphoreTakeRecursive(inputLock_, portMAX_DELAY);
}

void inputUnlock() {
    if (inputLock_ != nullptr) xSemaphoreGiveRecursive(inputLock_);
}

keyStroke _getKeyPress() {
    inputLock();
    keyStroke key = KeyStroke;
    KeyStroke.Clear();
    inputUnlock();
    return key;
}

bool checkShortcutPress() {
    static JsonDocument shortcutsJson;
    bool executed = false;

    if (shortcutsJson.size() == 0) {
        FS *fs;
        if (!getFsStorage(fs)) return false;
        File file = fs->open("/shortcuts.json", FILE_READ);
        if (!file) {
            log_e("Shortcuts Config file not found. Using default values");
            JsonObject shortcuts = shortcutsJson.to<JsonObject>();
            shortcuts["i"] = "loader open ir";
            shortcuts["r"] = "loader open rf";
            shortcuts["s"] = "loader open rf";
            shortcuts["b"] = "loader open badusb";
            shortcuts["w"] = "loader open webui";
            shortcuts["f"] = "loader open files";
            return false;
        }
        if (deserializeJson(shortcutsJson, file)) {
            log_e("Failed to parse shortcuts.json");
            file.close();
            return false;
        }
        file.close();
    }

    keyStroke key = _getKeyPress();

    for (JsonPair kv : shortcutsJson.as<JsonObject>()) {
        const char *shortcut_key = kv.key().c_str();
        const char *shortcut_value = kv.value().as<const char *>();

        for (auto i : key.word) {
            if (i == *shortcut_key) {
                serialCli.parse(String(shortcut_value));
                executed = true;
            }
        }
    }
    return executed;
}

int checkNumberShortcutPress() {
    keyStroke key = _getKeyPress();
    for (auto i : key.word) {
        char c;
        for (c = '1'; c <= '9'; c++)
            if (i == c) return (c - '1');
    }
    return -1;
}

char checkLetterShortcutPress() {
    keyStroke key = _getKeyPress();
    for (auto i : key.word) {
        char c;
        for (c = 'a'; c <= 'z'; c++)
            if (i == c) return (c);
        for (c = 'A'; c <= 'Z'; c++)
            if (i == c) return (c);
    }
    return -1;
}

bool handleDelete(String &current_text, int &cursor_x, int &cursor_y) {
    if (current_text.length() == 0) return false;

    current_text.remove(current_text.length() - 1);
    int fontSize = FM;
    if (current_text.length() > max_FP_size) {
        tft.setTextSize(FP);
        fontSize = FP;
    } else tft.setTextSize(FM);
    tft.setCursor((cursor_x - fontSize * LW), cursor_y);
    tft.setTextColor(bruceConfig.priColor, bruceConfig.bgColor);
    tft.print(" ");
    tft.setTextColor(getComplementaryColor2(bruceConfig.bgColor), 0x5AAB);
    tft.setCursor(cursor_x - fontSize * LW, cursor_y);
    cursor_x = tft.getCursorX();
    cursor_y = tft.getCursorY();
    return true;
}

bool handleCharacterAdd(
    String &current_text, char character, int &cursor_x, int &cursor_y, const int max_size, bool mask_input
) {
    if (static_cast<int>(current_text.length()) >= max_size) return false;

    current_text += character;
    if (static_cast<int>(current_text.length()) != (max_FP_size + 1)) {
        if (mask_input) {
            tft.print("*");
        } else {
            tft.print(character);
        }
    }
    cursor_x = tft.getCursorX();
    cursor_y = tft.getCursorY();
    return true;
}

bool handleSpaceAdd(String &current_text, const int max_size) {
    if (static_cast<int>(current_text.length()) >= max_size) return false;
    current_text += ' ';
    return true;
}

enum KeyboardAction { KEYBOARD_CONTINUE, KEYBOARD_OK, KEYBOARD_CANCEL, KEYBOARD_REDRAW };

KeyboardAction handleKeyboardSelection(
    int &x, int &y, String &current_text, bool &caps, bool &direction, int &cursor_x, int &cursor_y,
    const int max_size, char character, bool mask_input
) {
    tft.setCursor(cursor_x, cursor_y);

    if (y == -1) {
        switch (x) {
            case 0:
                return KEYBOARD_OK;
            case 1:
                caps = !caps;
                return KEYBOARD_REDRAW;
            case 2:
                if (handleDelete(current_text, cursor_x, cursor_y)) return KEYBOARD_REDRAW;
                break;
            case 3:
                if (handleSpaceAdd(current_text, max_size)) return KEYBOARD_REDRAW;
                break;
            case 4:
                current_text = "\x1B";
                return KEYBOARD_CANCEL;
#if HAS_1_BUTTON
            case 5:
                direction = !direction;
                return KEYBOARD_REDRAW;
#endif
            default: break;
        }
    } else if (y > -1 && static_cast<int>(current_text.length()) < max_size) {
        if (handleCharacterAdd(current_text, character, cursor_x, cursor_y, max_size, mask_input)) {
            if (static_cast<int>(current_text.length()) >= max_size) {
                x = 0;
                y = -1;
            }
            return KEYBOARD_REDRAW;
        }
    }

    return KEYBOARD_CONTINUE;
}

template <int KeyboardHeight, int KeyboardWidth>
String generalKeyboard(
    String current_text, int max_size, String textbox_title, char keys[KeyboardHeight][KeyboardWidth][2],
    bool mask_input = false
) {
    max_FM_size = tftWidth / (LW * FM) - 1;
    max_FP_size = tftWidth / (LW)-2;
    resetTftDisplay();
    touchPoint.Clear();

    // Очищаем залипшие флаги навигации после выбора пункта меню (например, сети Wi-Fi)
    SelPress = false;
    NextPress = false;
    PrevPress = false;
    UpPress = false;
    DownPress = false;
    EscPress = false;
    LongPress = false;

    bool caps = false;
    bool last_caps = false;
    bool selection_made = false;
    bool redraw = true;
    unsigned long last_input_time = millis();
    bool show_password = false;
    int cursor_x = 0;
    int cursor_y = 0;
    int x = 0;
    int y = -1;
    int old_x = 0;
    int old_y = 0;

    bool direction = true;
    bool last_dir = true;
    const int password_button = 5 + HAS_1_BUTTON;

    const int PAD = FP + 1;
    const int KBLH = (BORDER_OFFSET_FROM_SCREEN_EDGE + 1) + LH * FM;
    const int counter_height = LH * FP;
    const int top_button_text_y = (FP + 1) + (KBLH - LH * FM) / 2;
    const int counter_y = KBLH + 4;
    const int textbox_y = KBLH + counter_height + 5;
    const int textbox_text_y = textbox_y + 2;
    const int keyboard_start_y = textbox_y + KBLH + 2;

    const int password_button_x = 6 * PAD + 15 * LW * FM + HAS_1_BUTTON * (PAD + 4 * LW * FM);
    const int password_button_width = tftWidth - password_button_x - PAD;
#if defined(HAS_TOUCH)
    const bool password_toggle = mask_input && password_button_width >= 4 * LW * FP + 2 * PAD;
#else
    const bool password_toggle = false;
#endif
    const int buttons_number = password_button + (password_toggle ? 1 : 0);

    const int btns_layout[6 + HAS_1_BUTTON][3] = {
        {1 * PAD + 0 * LW * FM,  3 * LW * FM,           1 * PAD + 0 * LW * FM + LW * FM / 2  },
        {2 * PAD + 3 * LW * FM,  3 * LW * FM,           2 * PAD + 3 * LW * FM + LW * FM / 2  },
        {3 * PAD + 6 * LW * FM,  3 * LW * FM,           3 * PAD + 6 * LW * FM + LW * FM / 2  },
        {4 * PAD + 9 * LW * FM,  3 * LW * FM,           4 * PAD + 9.5 * LW * FM + LW * FM / 2},
        {5 * PAD + 12 * LW * FM, 3 * LW * FM,           5 * PAD + 12 * LW * FM + LW * FM / 2 },
#if HAS_1_BUTTON
        {6 * PAD + 15 * LW * FM, 4 * LW * FM,           6 * PAD + 15 * LW * FM + LW * FM / 2 },
#endif
        {password_button_x,      password_button_width, 0                                    },
    };

    const int key_width = tftWidth / KeyboardWidth;
    const int key_height = (tftHeight - keyboard_start_y) / KeyboardHeight;
    const int text_offset_x = key_width / 2 - LW * FM / 2;
    const int text_offset_y = key_height / 2 - LH * FM / 2;

#if defined(HAS_TOUCH)
    const int keyboard_boxes = KeyboardHeight * KeyboardWidth;
    const int box_count = keyboard_boxes + buttons_number;

    std::vector<box_t> box_list(box_count);

    int k = 0;
    for (int i = 0; i < KeyboardWidth; i++) {
        for (int j = 0; j < KeyboardHeight; j++) {
            box_list[k].key = keys[j][i][0];
            box_list[k].key_sh = keys[j][i][1];
            box_list[k].color = ~bruceConfig.bgColor;
            box_list[k].x = i * key_width;
            box_list[k].y = j * key_height + keyboard_start_y;
            box_list[k].w = key_width;
            box_list[k].h = key_height;
            k++;
        }
    }
    const int buttons_start_index = k;
    for (int i = 0; i < buttons_number; i++) {
        box_list[k].key = ' ';
        box_list[k].key_sh = ' ';
        box_list[k].color = ~bruceConfig.bgColor;
        box_list[k].x = btns_layout[i][0];
        box_list[k].y = 0;
        box_list[k].w = btns_layout[i][1];
        box_list[k].h = KBLH + 2;
        k++;
    }
    k = 0;
#endif

    tft.fillScreen(bruceConfig.bgColor);

    uint8_t longNextPress = 0;
    uint8_t longPrevPress = 0;
    unsigned long LongPressTmp = millis();

    while (1) {
        if (redraw) {
            String visible_text =
                mask_input && !show_password ? repeatString(current_text.length(), "*") : current_text;
            tft.setCursor(0, 0);
            tft.setTextColor(getComplementaryColor2(bruceConfig.bgColor), bruceConfig.bgColor);
            tft.setTextSize(FM);

            if (y < 0 || old_y < 0 || caps != last_caps || direction != last_dir) {
                last_caps = caps;
                last_dir = direction;
                tft.fillRect(0, 1, tftWidth, KBLH + 2, bruceConfig.bgColor);
                for (int i = 0; i < buttons_number; ++i) {
                    tft.drawRect(
                        btns_layout[i][0],
                        2,
                        btns_layout[i][1],
                        KBLH,
                        getComplementaryColor2(bruceConfig.bgColor)
                    );
                }

                tft.drawRect(3, textbox_y, tftWidth - 3, KBLH, bruceConfig.priColor);

                if (x == 0 && y == -1) {
                    tft.setTextColor(bruceConfig.bgColor, getComplementaryColor2(bruceConfig.bgColor));
                    tft.fillRect(btns_layout[0][0], 2, btns_layout[0][1], KBLH, getComplementaryColor2(bruceConfig.bgColor));
                } else tft.setTextColor(getComplementaryColor2(bruceConfig.bgColor), bruceConfig.bgColor);
                tft.drawString("Ok", btns_layout[0][2], top_button_text_y);

                if (x == 1 && y == -1) {
                    tft.setTextColor(bruceConfig.bgColor, getComplementaryColor2(bruceConfig.bgColor));
                    tft.fillRect(btns_layout[1][0], 2, btns_layout[1][1], KBLH, getComplementaryColor2(bruceConfig.bgColor));
                } else if (caps) {
                    tft.fillRect(btns_layout[1][0], 2, btns_layout[1][1], KBLH, TFT_DARKGREY);
                    tft.setTextColor(getComplementaryColor2(bruceConfig.bgColor), TFT_DARKGREY);
                } else tft.setTextColor(getComplementaryColor2(bruceConfig.bgColor), bruceConfig.bgColor);
                tft.drawString(caps ? "ab" : "A@", btns_layout[1][2], top_button_text_y);

                if (x == 2 && y == -1) {
                    tft.setTextColor(bruceConfig.bgColor, getComplementaryColor2(bruceConfig.bgColor));
                    tft.fillRect(btns_layout[2][0], 2, btns_layout[2][1], KBLH, getComplementaryColor2(bruceConfig.bgColor));
                } else tft.setTextColor(getComplementaryColor2(bruceConfig.bgColor), bruceConfig.bgColor);
                tft.drawString("<-", btns_layout[2][2], top_button_text_y);

                if (x == 3 && y == -1) {
                    tft.setTextColor(bruceConfig.bgColor, getComplementaryColor2(bruceConfig.bgColor));
                    tft.fillRect(btns_layout[3][0], 2, btns_layout[3][1], KBLH, getComplementaryColor2(bruceConfig.bgColor));
                } else tft.setTextColor(getComplementaryColor2(bruceConfig.bgColor), bruceConfig.bgColor);
                tft.drawString("_", btns_layout[3][2], top_button_text_y);

                if (x == 4 && y == -1) {
                    tft.setTextColor(bruceConfig.bgColor, getComplementaryColor2(bruceConfig.bgColor));
                    tft.fillRect(btns_layout[4][0], 2, btns_layout[4][1], KBLH, getComplementaryColor2(bruceConfig.bgColor));
                } else tft.setTextColor(getComplementaryColor2(bruceConfig.bgColor), bruceConfig.bgColor);
                tft.drawString("Ex", btns_layout[4][2], top_button_text_y);
#if HAS_1_BUTTON
                if (x == 5 && y == -1) {
                    tft.setTextColor(bruceConfig.bgColor, getComplementaryColor2(bruceConfig.bgColor));
                    tft.fillRect(btns_layout[5][0], 2, btns_layout[5][1], KBLH, getComplementaryColor2(bruceConfig.bgColor));
                } else if (!direction) {
                    tft.fillRect(btns_layout[5][0], 2, btns_layout[5][1], KBLH, TFT_DARKGREY);
                    tft.setTextColor(getComplementaryColor2(bruceConfig.bgColor), TFT_DARKGREY);
                } else tft.setTextColor(getComplementaryColor2(bruceConfig.bgColor), bruceConfig.bgColor);
                tft.drawString(direction ? "R/D" : "L/U", btns_layout[5][2], top_button_text_y);
#endif
                if (password_toggle) {
                    bool highlighted = (x == password_button && y == -1);
                    uint16_t fg = getComplementaryColor2(bruceConfig.bgColor);
                    if (highlighted)
                        tft.fillRect(btns_layout[password_button][0], 2, btns_layout[password_button][1], KBLH, fg);
                    tft.setTextColor(
                        highlighted ? bruceConfig.bgColor : fg, highlighted ? fg : bruceConfig.bgColor
                    );
                    tft.setTextSize(FP);
                    tft.drawCentreString(
                        show_password ? "Hide" : "Show",
                        btns_layout[password_button][0] + btns_layout[password_button][1] / 2,
                        2 + (KBLH - LH * FP) / 2,
                        1
                    );
                    tft.setTextSize(FM);
                }
            }

            tft.setTextSize(FP);
            tft.setTextColor(getComplementaryColor2(bruceConfig.bgColor), bruceConfig.bgColor);
            String chars_counter = String(current_text.length()) + "/" + String(max_size);
            tft.fillRect(
                tftWidth - ((chars_counter.length() * LW * FP) + 2 * BORDER_PAD_X),
                counter_y,
                (chars_counter.length() * LW * FP) + 2 * BORDER_PAD_X,
                LH * FP,
                bruceConfig.bgColor
            );
            tft.drawString(
                chars_counter, tftWidth - ((chars_counter.length() * LW * FP) + BORDER_PAD_X), counter_y
            );

            tft.setTextColor(getComplementaryColor2(bruceConfig.bgColor), 0x5AAB);
            tft.drawString(
                textbox_title.substring(0, max_FP_size - chars_counter.length() - 1), 3, counter_y
            );

            tft.setTextSize(FM);
            if (static_cast<int>(current_text.length()) == (max_FM_size) ||
                static_cast<int>(current_text.length()) == (max_FM_size + 1) ||
                static_cast<int>(current_text.length()) == (max_FP_size) ||
                static_cast<int>(current_text.length()) == (max_FP_size + 1))
                tft.fillRect(3, textbox_y, tftWidth - 3, KBLH, bruceConfig.bgColor);
            if (mask_input) tft.fillRect(4, textbox_y + 1, tftWidth - 5, KBLH - 2, bruceConfig.bgColor);
            tft.setTextColor(getComplementaryColor2(bruceConfig.bgColor));

            if (static_cast<int>(current_text.length()) > max_FM_size) {
                tft.setTextSize(FP);
                if (static_cast<int>(current_text.length()) > max_FP_size) {
                    tft.drawString(visible_text.substring(0, max_FP_size), 5, textbox_text_y);
                    tft.drawString(
                        visible_text.substring(max_FP_size, current_text.length()),
                        5,
                        textbox_text_y + LH * FP
                    );
                } else {
                    tft.drawString(visible_text, 5, textbox_text_y);
                }
            } else {
                tft.drawString(visible_text, 5, textbox_text_y);
            }
            tft.drawRect(3, textbox_y, tftWidth - 3, KBLH, bruceConfig.priColor);

            tft.setTextColor(getComplementaryColor2(bruceConfig.bgColor), bruceConfig.bgColor);
            tft.setTextSize(FM);

            for (int i = 0; i < KeyboardHeight; i++) {
                for (int j = 0; j < KeyboardWidth; j++) {
                    int key_x = j * key_width;
                    int key_y = i * key_height + keyboard_start_y;

                    if (old_x == j && old_y == i) {
                        tft.setTextColor(~bruceConfig.bgColor, bruceConfig.bgColor);
                        tft.fillRect(key_x, key_y, key_width, key_height, bruceConfig.bgColor);
                    }
                    if (x == j && y == i) {
                        tft.setTextColor(bruceConfig.bgColor, ~bruceConfig.bgColor);
                        tft.fillRect(key_x, key_y, key_width, key_height, ~bruceConfig.bgColor);
                    }

                    if (!caps)
                        tft.drawString(String(keys[i][j][0]), key_x + text_offset_x, key_y + text_offset_y);
                    else tft.drawString(String(keys[i][j][1]), key_x + text_offset_x, key_y + text_offset_y);

                    if (x == j && y == i) { tft.setTextColor(~bruceConfig.bgColor, bruceConfig.bgColor); }
                }
            }
            old_x = x;
            old_y = y;
            redraw = false;
        }

        if (static_cast<int>(current_text.length()) > max_FM_size) {
            tft.setTextSize(FP);
            if (static_cast<int>(current_text.length()) > max_FP_size) {
                cursor_y = textbox_text_y + LH * FP;
                cursor_x = BORDER_OFFSET_FROM_SCREEN_EDGE + (current_text.length() - max_FP_size) * LW * FP;
            } else {
                cursor_y = textbox_text_y;
                cursor_x = BORDER_OFFSET_FROM_SCREEN_EDGE + current_text.length() * LW * FP;
            }
        } else {
            cursor_y = textbox_text_y;
            cursor_x = BORDER_OFFSET_FROM_SCREEN_EDGE + current_text.length() * LW * FM;
        }

        if (SerialCmdPress) {
            if (check(SelPress)) {
                selection_made = true;
            } else if (check(NextPress)) {
                NextPress = false;
                longNextPress = false;
                x++;
                if ((y < 0 && x >= buttons_number) || x >= KeyboardWidth) x = 0;
                redraw = true;
            } else if (check(PrevPress)) {
                PrevPress = false;
                longPrevPress = false;
                x--;
                if (y < 0 && x >= buttons_number) x = buttons_number - 1;
                else if (x < 0) x = KeyboardWidth - 1;
                redraw = true;
            } else if (check(DownPress)) {
                y++;
                if (y >= KeyboardHeight) { y = -1; }
                redraw = true;
            } else if (check(UpPress)) {
                y--;
                if (y < -1) y = KeyboardHeight - 1;
                redraw = true;
            }
            last_input_time = millis() + 100;
        }

        if (millis() - last_input_time > 250) {
#if defined(HAS_TOUCH)
            if (touchPoint.pressed) {
                SelPress = false;
                EscPress = false;
                NextPress = false;
                PrevPress = false;
                UpPress = false;
                DownPress = false;
                x = 0;
                y = -1;

                bool touchHandled = false;
                if (password_toggle &&
                    box_list[buttons_start_index + password_button].contain(touchPoint.x, touchPoint.y)) {
                    show_password = !show_password;
                    touchHandled = true;
                }
                if (box_list[buttons_start_index].contain(touchPoint.x, touchPoint.y)) { break; }
                if (box_list[buttons_start_index + 1].contain(touchPoint.x, touchPoint.y)) {
                    caps = !caps;
                    tft.fillRect(0, keyboard_start_y, tftWidth, tftHeight - keyboard_start_y, bruceConfig.bgColor);
                    touchHandled = true;
                }
                if (box_list[buttons_start_index + 2].contain(touchPoint.x, touchPoint.y)) {
                    if (current_text.length() > 0) {
                        handleDelete(current_text, cursor_x, cursor_y);
                        touchHandled = true;
                    }
                }
                if (box_list[buttons_start_index + 3].contain(touchPoint.x, touchPoint.y)) {
                    if (static_cast<int>(current_text.length()) < max_size) {
                        handleSpaceAdd(current_text, max_size);
                        touchHandled = true;
                    }
                }
                if (box_list[buttons_start_index + 4].contain(touchPoint.x, touchPoint.y)) {
                    current_text = "\x1B";
                    break;
                }
#if HAS_1_BUTTON
                if (box_list[buttons_start_index + 5].contain(touchPoint.x, touchPoint.y)) {
                    direction = !direction;
                    touchHandled = true;
                }
#endif
                for (k = 0; k < keyboard_boxes; k++) {
                    if (box_list[k].contain(touchPoint.x, touchPoint.y)) {
                        if (caps)
                            handleCharacterAdd(current_text, box_list[k].key_sh, cursor_x, cursor_y, max_size, mask_input && !show_password);
                        else
                            handleCharacterAdd(current_text, box_list[k].key, cursor_x, cursor_y, max_size, mask_input && !show_password);
                        touchHandled = true;
                        break;
                    }
                }

                if (touchHandled) {
                    wakeUpScreen();
                    touchPoint.Clear();
                    redraw = true;
                }
            }
#endif

#if HAS_1_BUTTON
            auto moveKeyboardCursorNext = [&]() {
                if (y < 0) {
                    x++;
                    if (x >= buttons_number) { y = 0; x = 0; }
                } else {
                    x++;
                    if (x >= KeyboardWidth) { x = 0; y++; }
                    if (y >= KeyboardHeight) { y = -1; }
                }
                redraw = true;
            };

            auto moveKeyboardCursorPrev = [&]() {
                if (y < 0) {
                    x--;
                    if (x >= buttons_number) x = buttons_number - 2;
                    if (x < 0) { y = KeyboardHeight - 1; x = KeyboardWidth - 1; }
                } else {
                    x--;
                    if (x < 0) {
                        y--;
                        if (y < 0) { y = -1; x = buttons_number - 1; }
                        else { x = KeyboardWidth - 1; }
                    }
                }
                redraw = true;
            };

            if (check(EscPress)) { direction = !direction; redraw = true; }
            if (check(SelPress)) { selection_made = true; }
            else if (check(NextPress)) {
                if (direction) moveKeyboardCursorNext();
                else moveKeyboardCursorPrev();
            } else if (check(PrevPress)) {
                if (direction) { y++; if (y >= KeyboardHeight) { y = -1; } }
                else { y--; if (y < -1) y = KeyboardHeight - 1; }
                redraw = true;
            }
#elif defined(HAS_3_BUTTONS)
            if (check(SelPress)) {
                selection_made = true;
            } else {
                if (longNextPress || NextPress) {
                    unsigned long now = millis();
                    if (!longNextPress) { longNextPress = 1; LongPress = true; LongPressTmp = now; }
                    delay(1);
                    if (now - LongPressTmp > 300) {
                        x--; longNextPress = 2; LongPress = false; check(NextPress); LongPressTmp = now;
                    } else if (!NextPress) {
                        if (longNextPress != 2) x++;
                        longNextPress = 0;
                    } else { continue; }
                    LongPress = false;
                    if (y < 0 && x >= buttons_number) x = 0;
                    if (x >= KeyboardWidth) x = 0;
                    else if (x < 0) x = KeyboardWidth - 1;
                    if (y >= 0 && y < KeyboardHeight && x >= 0 && x < KeyboardWidth) {
                        while (keys[y][x][caps] == '\0') {
                            x++;
                            if (x >= KeyboardWidth) { x = 0; y++; if (y >= KeyboardHeight) { y = -1; break; } }
                        }
                    }
                    redraw = true;
                }
                if (longPrevPress || PrevPress) {
                    unsigned long now = millis();
                    if (!longPrevPress) { longPrevPress = 1; LongPress = true; LongPressTmp = now; }
                    delay(1);
                    if (now - LongPressTmp > 300) {
                        y--; longPrevPress = 2; LongPress = false; check(PrevPress); LongPressTmp = now;
                    } else if (!PrevPress) {
                        if (longPrevPress != 2) y++;
                        longPrevPress = 0;
                    } else { continue; }
                    LongPress = false;
                    if (y >= KeyboardHeight) { y = -1; }
                    else if (y < -1) y = KeyboardHeight - 1;
                    if (y >= 0 && y < KeyboardHeight && x >= 0 && x < KeyboardWidth) {
                        while (keys[y][x][caps] == '\0') {
                            y++;
                            if (y >= KeyboardHeight) { y = -1; break; }
                        }
                    }
                    redraw = true;
                }
            }
#elif defined(HAS_5_BUTTONS)
            if (check(SelPress)) {
                selection_made = true;
            } else {
                if (check(NextPress)) {
                    x++;
                    if ((y < 0 && x >= buttons_number) || x >= KeyboardWidth) x = 0;
                    if (y >= 0 && y < KeyboardHeight && x >= 0 && x < KeyboardWidth) {
                        while (keys[y][x][caps] == '\0') {
                            x++;
                            if (x >= KeyboardWidth) { x = 0; y++; if (y >= KeyboardHeight) { y = -1; break; } }
                        }
                    }
                    redraw = true;
                }
                if (check(PrevPress)) {
                    x--;
                    if (y < 0 && x >= buttons_number) x = buttons_number - 1;
                    else if (x < 0) x = KeyboardWidth - 1;
                    if (y >= 0 && y < KeyboardHeight && x >= 0 && x < KeyboardWidth) {
                        while (keys[y][x][caps] == '\0') {
                            x--;
                            if (x < 0) { x = KeyboardWidth - 1; y--; if (y < 0) { y = -1; x = buttons_number - 1; break; } }
                        }
                    }
                    redraw = true;
                }
                if (check(DownPress)) {
                    y++;
                    if (y > KeyboardHeight - 1) { y = -1; }
                    if (y >= 0 && y < KeyboardHeight && x >= 0 && x < KeyboardWidth) {
                        while (keys[y][x][caps] == '\0') {
                            y++;
                            if (y >= KeyboardHeight) { y = -1; break; }
                        }
                    }
                    redraw = true;
                }
                if (check(UpPress)) {
                    y--;
                    if (y < -1) y = KeyboardHeight - 1;
                    if (y >= 0 && y < KeyboardHeight && x >= 0 && x < KeyboardWidth) {
                        while (keys[y][x][caps] == '\0') {
                            y--;
                            if (y < 0) { y = -1; break; }
                        }
                    }
                    redraw = true;
                }
            }
#elif defined(HAS_KEYBOARD)
            if (KeyStroke.pressed) {
                wakeUpScreen();
                tft.setCursor(cursor_x, cursor_y);
                String keyStr = "";
                for (auto i : KeyStroke.word) {
                    if (keyStr != "") keyStr = keyStr + "+" + i;
                    else keyStr += i;
                }
                if (static_cast<int>(current_text.length()) < max_size && !KeyStroke.enter && !KeyStroke.del) {
                    current_text += keyStr;
                    if (static_cast<int>(current_text.length()) != (max_FM_size + 1))
                        tft.print(mask_input && !show_password ? repeatString(keyStr.length(), "*") : keyStr);
                    cursor_x = tft.getCursorX();
                    cursor_y = tft.getCursorY();
                    if (static_cast<int>(current_text.length()) == (max_FM_size + 1)) redraw = true;
                    if (static_cast<int>(current_text.length()) == (max_FP_size + 1)) redraw = true;
                }
                if (KeyStroke.del && current_text.length() > 0) {
                    current_text.remove(current_text.length() - 1);
                    int fontSize = (current_text.length() > max_FP_size) ? FP : FM;
                    tft.setTextSize(fontSize);
                    tft.setCursor((cursor_x - fontSize * LW), cursor_y);
                    tft.setTextColor(bruceConfig.priColor, bruceConfig.bgColor);
                    tft.print(" ");
                    tft.setTextColor(getComplementaryColor2(bruceConfig.bgColor), 0x5AAB);
                    tft.setCursor(cursor_x - fontSize * LW, cursor_y);
                    cursor_x = tft.getCursorX();
                    cursor_y = tft.getCursorY();
                    if (static_cast<int>(current_text.length()) == max_FM_size) redraw = true;
                    if (static_cast<int>(current_text.length()) == max_FP_size) redraw = true;
                }
                if (KeyStroke.enter) { break; }
                if (mask_input) redraw = true;
                KeyStroke.Clear();
            }
#if !defined(T_LORA_PAGER)
            if (check(SelPress)) break;
#endif
#endif

#if defined(HAS_ENCODER)
            bool touchPressed = false;
#if defined(HAS_TOUCH)
            touchPressed = touchPoint.pressed;
#endif
            if ((check(SelPress) || selection_made) && !touchPressed) {
                LongPress = false;
                selection_made = true;
            } else {
                int32_t rotarySteps = drainRotarySteps();
                if (rotarySteps != 0 && !touchPressed) {
                    check(NextPress);
                    check(PrevPress);
                    while (rotarySteps < 0) {
                        if (EscPress) {
                            y++;
                        } else if ((x >= buttons_number - 1 && y <= -1) || (x >= KeyboardWidth - 1 && y >= 0)) {
                            y++;
                            x = 0;
                        } else x++;

                        if (y >= KeyboardHeight) y = -1;
                        if (y == -1 && x >= buttons_number) x = 0;

                        if (y >= 0 && y < KeyboardHeight && x >= 0 && x < KeyboardWidth) {
                            while (keys[y][x][caps] == '\0') {
                                x++;
                                if (x >= KeyboardWidth) { x = 0; y++; if (y >= KeyboardHeight) { y = -1; break; } }
                            }
                        }
                        rotarySteps++;
                        yield();
                        PrevPress = false; NextPress = false; UpPress = false; DownPress = false;
                        redraw = true;
                    }
                    while (rotarySteps > 0) {
                        if (EscPress) {
                            y--;
                        } else if (x <= 0) {
                            y--;
                            if (y == -1) x = buttons_number - 1;
                            else x = KeyboardWidth - 1;
                        } else x--;

                        if (y < -1) { y = KeyboardHeight - 1; x = KeyboardWidth - 1; }

                        if (y >= 0 && y < KeyboardHeight && x >= 0 && x < KeyboardWidth) {
                            while (keys[y][x][caps] == '\0') {
                                x--;
                                if (x < 0) { x = KeyboardWidth - 1; y--; if (y < 0) { y = -1; x = buttons_number - 1; break; } }
                            }
                        }
                        rotarySteps--;
                        vTaskDelay(4 / portTICK_PERIOD_MS);
                        PrevPress = false; NextPress = false; UpPress = false; DownPress = false;
                        redraw = true;
                    }
                }
            }
#endif
        }

        if (selection_made) {
            selection_made = false;
            char selected_char = (y == -1) ? ' ' : keys[y][x][caps];

            if (selected_char == '\0') {
                last_input_time = millis();
                continue;
            }
            if (password_toggle && y == -1 && x == password_button) {
                show_password = !show_password;
                redraw = true;
                last_input_time = millis();
                continue;
            }

            KeyboardAction action = handleKeyboardSelection(
                x, y, current_text, caps, direction, cursor_x, cursor_y,
                max_size, selected_char, mask_input && !show_password
            );

            if (action == KEYBOARD_OK) {
                break;
            } else if (action == KEYBOARD_CANCEL) {
                current_text = "\x1B";
                break;
            } else if (action == KEYBOARD_REDRAW) {
                redraw = true;
            }
            last_input_time = millis();
        }

        vTaskDelay(4 / portTICK_PERIOD_MS);
    }

    tft.fillScreen(bruceConfig.bgColor);
    resetTftDisplay();
    return current_text;
}

void setKeyboardLanguage() {
    std::vector<Option> langOptions = {
        {"QWERTY (English)", []() { bruceConfig.keyboardLang = "QWERTY"; bruceConfig.saveFile(); }},
        {"AZERTY (Français)", []() { bruceConfig.keyboardLang = "AZERTY"; bruceConfig.saveFile(); }},
        {"QWERTZ (Deutsch)", []() { bruceConfig.keyboardLang = "QWERTZ"; bruceConfig.saveFile(); }},
        {"Back", []() {}},
    };
    String title = String("Keyboard: ") + bruceConfig.keyboardLang;
    loopOptions(langOptions, MENU_TYPE_SUBMENU, title.c_str());
}

String keyboard(const String &current_text, int max_size, const String &textbox_title, bool mask_input) {
    String lang = bruceConfig.keyboardLang;
    if (lang == "AZERTY") {
        return generalKeyboard<azerty_keyboard_height, azerty_keyboard_width>(current_text, max_size, textbox_title, azerty_keyset, mask_input);
    } else if (lang == "QWERTZ") {
        return generalKeyboard<qwertz_keyboard_height, qwertz_keyboard_width>(current_text, max_size, textbox_title, qwertz_keyset, mask_input);
    } else {
        return generalKeyboard<qwerty_keyboard_height, qwerty_keyboard_width>(current_text, max_size, textbox_title, qwerty_keyset, mask_input);
    }
}

String hex_keyboard(const String &current_text, int max_size, const String &textbox_title, bool mask_input) {
    return generalKeyboard<hex_keyboard_height, hex_keyboard_width>(current_text, max_size, textbox_title, hex_keyset, mask_input);
}

String num_keyboard(const String &current_text, int max_size, const String &textbox_title, bool mask_input) {
    return generalKeyboard<numpad_keyboard_height, numpad_keyboard_width>(current_text, max_size, textbox_title, numpad_keyset, mask_input);
}

void powerOff() { displayWarning("Not available", true); }
void goToDeepSleep() {
#if DEEPSLEEP_WAKEUP_PIN >= 0
#if SOC_PM_SUPPORT_EXT0_WAKEUP
    esp_sleep_enable_ext0_wakeup((gpio_num_t)DEEPSLEEP_WAKEUP_PIN, DEEPSLEEP_PIN_ACT);
#elif SOC_PM_SUPPORT_EXT1_WAKEUP
    esp_sleep_enable_ext1_wakeup((gpio_num_t)DEEPSLEEP_WAKEUP_PIN, ESP_EXT1_WAKEUP_ANY_LOW);
#endif
    esp_deep_sleep_start();
#else
    displayWarning("Not available", true);
#endif
}

void checkReboot() {}