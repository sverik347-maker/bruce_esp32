#include "core/bus_HAL.h"
#include "core/mykeyboard.h"
#include "core/powerSave.h"
#include "core/utils.h"
#include "hal/bright/bright.h"
#include <Arduino.h>
#include <interface.h>

#ifndef ENCODER_INA
#define ENCODER_INA 25
#endif
#ifndef ENCODER_INB
#define ENCODER_INB 27
#endif
#ifndef SEL_BTN
#define SEL_BTN 19
#endif

#define GT911_SLAVE_ADDRESS_L 0x5D

#if defined(HAS_CAPACITIVE_TOUCH)
#include "hal/device.h"
#include "hal/inputs/touch.h"
static DeviceTouch touchCfg() {
    DeviceTouch cfg;
#if defined(TOUCH_CTRL_GT911)
    cfg.pin_sda = SYS_I2C_SDA;
    cfg.pin_scl = SYS_I2C_SCL;
    cfg.pin_rst = GT911_TOUCH_CONFIG_RST_GPIO_NUM;
    cfg.pin_irq = GT911_TOUCH_CONFIG_INT_GPIO_NUM;
#else
    cfg.pin_sda = CST816S_I2C_CONFIG_SDA_IO_NUM;
    cfg.pin_scl = CST816S_I2C_CONFIG_SCL_IO_NUM;
    cfg.pin_rst = CST816S_TOUCH_CONFIG_RST_GPIO_NUM;
    cfg.pin_irq = CST816S_TOUCH_CONFIG_INT_GPIO_NUM;
#endif
    // rotation:        0      1      2      3
    const bool swapXY[4] = {false, true, false, true};
    const bool mirrorX[4] = {false, false, true, true};
    const bool mirrorY[4] = {false, true, true, false};
    for (int i = 0; i < 4; i++) {
        cfg.SwapXY[i] = swapXY[i];
        cfg.MirrorX[i] = mirrorX[i];
        cfg.MirrorY[i] = mirrorY[i];
    }
    return cfg;
}
#elif defined(TOUCH_CTRL_XPT2046)
#include "CYD28_TouchscreenR.h"
#include "hal/device.h"
#include "hal/inputs/touch.h"
extern CYD28_TouchR touch;
#define XPT2046_CS CYD28_TouchR_CS
static DeviceTouch touchCfg() {
    DeviceTouch cfg;
    // rotation:        0      1      2      3
    const bool swapXY[4] = {true, false, true, false};
    const bool mirrorX[4] = {true, false, false, true};
    const bool mirrorY[4] = {false, false, true, true};
    for (int i = 0; i < 4; i++) {
        cfg.SwapXY[i] = swapXY[i];
        cfg.MirrorX[i] = mirrorX[i];
        cfg.MirrorY[i] = mirrorY[i];
    }
    return cfg;
}
#endif

/***************************************************************************************
** Function name: _setup_gpio()
** Location: main.cpp
** Description:   initial setup for the device
***************************************************************************************/
void _setup_gpio() {
    // Encoder + select button (active LOW with internal pull-ups)
    pinMode(ENCODER_INA, INPUT_PULLUP);
    pinMode(ENCODER_INB, INPUT_PULLUP);
    pinMode(SEL_BTN, INPUT_PULLUP);

    // Move outer/radio/I2C buses off GPIO 27 (used by encoder) and GPIO 19 (SEL_BTN)
    bruceConfigPins.outer_bus = {(gpio_num_t)18, GPIO_NUM_NC, (gpio_num_t)23, GPIO_NUM_NC};
    bruceConfigPins.PN532_bus = {(gpio_num_t)18, GPIO_NUM_NC, (gpio_num_t)23, GPIO_NUM_NC};
    bruceConfigPins.i2c_bus = {GPIO_NUM_NC, (gpio_num_t)22}; // sda, scl

#if defined(SYS_I2C_SDA) && defined(SYS_I2C_SCL)
    bruceConfigPins.sys_i2c = {(gpio_num_t)SYS_I2C_SDA, (gpio_num_t)SYS_I2C_SCL};
#endif

    bruceConfigPins.badusb_bus = {(gpio_num_t)22, GPIO_NUM_NC};
    bruceConfigPins.irTx = 22;
    bruceConfigPins.irRx = 35; // input-only, no pull-up
    bruceConfigPins.rfTx = 22;
    bruceConfigPins.rfRx = 35;

    // Disable SD CS conflict with TFT_CS=5 until wired on a separate pin
    bruceConfigPins.SDCARD_bus = {(gpio_num_t)18, GPIO_NUM_NC, (gpio_num_t)23, GPIO_NUM_NC};

#if defined(ST7796_DRIVER)
    bruceConfigPins.rotation = 1;
    bruceConfigPins.uart_bus = {(gpio_num_t)3, (gpio_num_t)1};
    bruceConfigPins.gps_bus = {(gpio_num_t)3, (gpio_num_t)1};
    bruceConfigPins.CC1101_bus = {(gpio_num_t)18, GPIO_NUM_NC, (gpio_num_t)23, GPIO_NUM_NC, (gpio_num_t)22, GPIO_NUM_NC};
    bruceConfigPins.NRF24_bus = {(gpio_num_t)18, GPIO_NUM_NC, (gpio_num_t)23, GPIO_NUM_NC, (gpio_num_t)22};
#if !defined(LITE_VERSION)
    bruceConfigPins.W5500_bus = {(gpio_num_t)18, GPIO_NUM_NC, (gpio_num_t)23, GPIO_NUM_NC, (gpio_num_t)22, GPIO_NUM_NC};
#endif
#else
    bruceConfigPins.rotation = 3;
    bruceConfigPins.uart_bus = {(gpio_num_t)1, (gpio_num_t)3};
    bruceConfigPins.gps_bus = {(gpio_num_t)1, (gpio_num_t)3};
    bruceConfigPins.CC1101_bus = {(gpio_num_t)18, GPIO_NUM_NC, (gpio_num_t)23, GPIO_NUM_NC, (gpio_num_t)22, GPIO_NUM_NC};
    bruceConfigPins.NRF24_bus = {(gpio_num_t)18, GPIO_NUM_NC, (gpio_num_t)23, GPIO_NUM_NC, (gpio_num_t)22};
#if !defined(LITE_VERSION)
    bruceConfigPins.W5500_bus = {(gpio_num_t)18, GPIO_NUM_NC, (gpio_num_t)23, GPIO_NUM_NC, (gpio_num_t)22, GPIO_NUM_NC};
#endif
#endif

#if defined(TOUCH_CTRL_XPT2046) && defined(XPT2046_CS) && (XPT2046_CS >= 0)
    pinMode(XPT2046_CS, OUTPUT);
    digitalWrite(XPT2046_CS, HIGH);
#endif

#if defined(HAS_CAPACITIVE_TOUCH)
    setSysI2CBus(&Wire1);
#if defined(TOUCH_CTRL_GT911)
    bruceConfigPins.sys_i2c.sda = (gpio_num_t)SYS_I2C_SDA;
    bruceConfigPins.sys_i2c.scl = (gpio_num_t)SYS_I2C_SCL;
#else
    bruceConfigPins.sys_i2c.sda = (gpio_num_t)CST816S_I2C_CONFIG_SDA_IO_NUM;
    bruceConfigPins.sys_i2c.scl = (gpio_num_t)CST816S_I2C_CONFIG_SCL_IO_NUM;
#endif
#endif

    bruceConfig.colorInverted = 1;
}

/***************************************************************************************
** Function name: _post_setup_gpio()
** Location: main.cpp
** Description:   second stage gpio setup to make a few functions work
***************************************************************************************/
void _post_setup_gpio() {
#if defined(TOUCH_CTRL_GT911)
    if (!hal_touch_init(touchCfg(), GT911_SLAVE_ADDRESS_L)) {
        Serial.println("Failed to find GT911 - check your wiring!");
    }
#endif
#if defined(TOUCH_CTRL_CST8XX)
    if (!hal_touch_init(touchCfg(), 0x15)) {
        Serial.println("Touch IC not Started");
        log_i("Touch IC not Started");
    } else log_i("Touch IC Started");
#endif
#if defined(TOUCH_CTRL_XPT2046)
    hal_touch_init(touchCfg(), 0, TFT_MOSI == CYD28_TouchR_MOSI);
#endif

#if defined(TFT_BL) && (TFT_BL >= 0)
    hal_bright_attach(TFT_BL);
    hal_bright_set(TFT_BL, 100);
#endif

#ifdef TFT_INVERSION_ON
    bruceConfig.colorInverted = 1;
    tft.invertDisplay(1);
#else
    bruceConfig.colorInverted = 0;
    tft.invertDisplay(0);
#endif

    bruceConfigPins.gpsBaudrate = 9600;
}

/*********************************************************************
** Function: setBrightness
** location: settings.cpp
** set brightness value
**********************************************************************/
void _setBrightness(uint8_t brightval) {
#if defined(TFT_BL) && (TFT_BL >= 0)
    hal_bright_set(TFT_BL, brightval);
#endif
}

/*********************************************************************
** Function: InputHandler
** Handles the variables PrevPress, NextPress, SelPress, AnyKeyPress and EscPress
**********************************************************************/
void InputHandler(void) {
    static uint8_t lastState = 0;
    static int8_t detentAccum = 0;
    static unsigned long lastStepMs = 0;

    static bool selPrevDown = false;
    static unsigned long selDownMs = 0;
    static unsigned long lastClickMs = 0;
    static uint8_t clickCount = 0;
    static bool longSent = false;

    unsigned long now = millis();

    // 1. Энкодер: делитель шага + антидребезг (1 щелчок ~ 1 пункт меню)
    uint8_t a = digitalRead(ENCODER_INA) ? 1 : 0;
    uint8_t b = digitalRead(ENCODER_INB) ? 1 : 0;
    uint8_t state = (a << 1) | b;

    if (state != lastState) {
        if ((lastState == 0b00 && state == 0b01) || (lastState == 0b11 && state == 0b10)) {
            detentAccum--;
        } else if ((lastState == 0b00 && state == 0b10) || (lastState == 0b11 && state == 0b01)) {
            detentAccum++;
        }
        lastState = state;

        const int8_t DETENT_THRESHOLD = 3;
        if (now - lastStepMs > 120) {
            if (detentAccum >= DETENT_THRESHOLD) {
                NextPress = true;
                AnyKeyPress = true;
                detentAccum = 0;
                lastStepMs = now;
            } else if (detentAccum <= -DETENT_THRESHOLD) {
                PrevPress = true;
                AnyKeyPress = true;
                detentAccum = 0;
                lastStepMs = now;
            }
        }
    }

    // 2. Кнопка энкодера: 1 клик = Sel, 2 клика = Esc (назад), удержание = LongPress
    bool selDown = (digitalRead(SEL_BTN) == LOW);
    if (selDown && !selPrevDown) {
        selDownMs = now;
        longSent = false;
    } else if (selDown && !longSent && (now - selDownMs >= 700)) {
        LongPress = true;
        AnyKeyPress = true;
        longSent = true;
    } else if (!selDown && selPrevDown) {
        unsigned long pressDur = now - selDownMs;
        if (!longSent && pressDur >= 35) {
            if (now - lastClickMs <= 350) {
                clickCount++;
            } else {
                clickCount = 1;
            }
            lastClickMs = now;
        }
        LongPress = false;
    }
    selPrevDown = selDown;

    if (clickCount > 0 && (now - lastClickMs > 350)) {
        if (clickCount >= 2) {
            EscPress = true;
            AnyKeyPress = true;
        } else {
            SelPress = true;
            AnyKeyPress = true;
        }
        clickCount = 0;
    }
}

/*********************************************************************
** Function: powerOff
** location: mykeyboard.cpp
** Turns off the device (or try to)
**********************************************************************/
void powerOff() {
    esp_sleep_enable_ext0_wakeup(GPIO_NUM_0, LOW);
    esp_deep_sleep_start();
}

/*********************************************************************
** Function: checkReboot
** location: mykeyboard.cpp
** Btn logic to turn off the device (name is odd btw)
**********************************************************************/
void checkReboot() {}