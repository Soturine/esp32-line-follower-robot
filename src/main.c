#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"

#include <stdbool.h>
#include <stdio.h>

/* ===================== Runtime presets ===================== */
typedef enum {
    PRESET_MAIS_RAPIDO_AINDA = 0,
    PRESET_MAIS_RAPIDO = 1,
    PRESET_RAPIDO = 2
} preset_t;

typedef struct {
    int loop_ms;
    int fwd_on;
    int fwd_brake;
    int fwd_off;
    int tank_on;
    int tank_brake;
    int tank_off;
    int kick_on;
    int filtro_n;
} PresetConf;

static const PresetConf CONF_MAIS_RAPIDO_AINDA = {
    .loop_ms = 1,
    .fwd_on = 5,
    .fwd_brake = 0,
    .fwd_off = 1,
    .tank_on = 6,
    .tank_brake = 0,
    .tank_off = 1,
    .kick_on = 12,
    .filtro_n = 3,
};

static const PresetConf CONF_MAIS_RAPIDO = {
    .loop_ms = 1,
    .fwd_on = 3,
    .fwd_brake = 0,
    .fwd_off = 1,
    .tank_on = 4,
    .tank_brake = 0,
    .tank_off = 1,
    .kick_on = 12,
    .filtro_n = 3,
};

static const PresetConf CONF_RAPIDO = {
    .loop_ms = 2,
    .fwd_on = 3,
    .fwd_brake = 0,
    .fwd_off = 1,
    .tank_on = 4,
    .tank_brake = 0,
    .tank_off = 1,
    .kick_on = 10,
    .filtro_n = 3,
};

/* Sensors: 0 = black, 1 = white. */
#define SENSOR_ESQ GPIO_NUM_35
#define SENSOR_DIR GPIO_NUM_34

/* L298N inputs. ENA/ENB are expected to be jumpered/enabled. */
#define IN1 GPIO_NUM_16 /* Left motor */
#define IN2 GPIO_NUM_17
#define IN3 GPIO_NUM_18 /* Right motor */
#define IN4 GPIO_NUM_19

/* ESP32 BOOT button, active low. */
#define BTN GPIO_NUM_0

#define BLACK_STUCK_MS 3000
#define DEBOUNCE_MS 50

#define TICKS_FROM_MS(ms, loop) ((ms) / ((loop) > 0 ? (loop) : 1))

static PresetConf G;
static int BLACK_STUCK_TICKS = 10;

static void apply_preset(preset_t preset)
{
    switch (preset) {
    case PRESET_MAIS_RAPIDO_AINDA:
        G = CONF_MAIS_RAPIDO_AINDA;
        break;
    case PRESET_MAIS_RAPIDO:
        G = CONF_MAIS_RAPIDO;
        break;
    default:
        G = CONF_RAPIDO;
        break;
    }

    BLACK_STUCK_TICKS = TICKS_FROM_MS(BLACK_STUCK_MS, G.loop_ms);
    if (BLACK_STUCK_TICKS < 1) {
        BLACK_STUCK_TICKS = 1;
    }

    printf("Preset: %s | loop=%dms | FWD on/brake/off=%d/%d/%d | "
           "TANK on/brake/off=%d/%d/%d | kick=%dms\n",
           (preset == PRESET_MAIS_RAPIDO_AINDA) ? "MAIS_RAPIDO_AINDA"
           : (preset == PRESET_MAIS_RAPIDO)     ? "MAIS_RAPIDO"
                                                : "RAPIDO",
           G.loop_ms,
           G.fwd_on,
           G.fwd_brake,
           G.fwd_off,
           G.tank_on,
           G.tank_brake,
           G.tank_off,
           G.kick_on * G.loop_ms);
}
static inline int majority_read(gpio_num_t pin)
{
    int sum = 0;
    for (int i = 0; i < G.filtro_n; i++) {
        sum += gpio_get_level(pin);
    }

    return (sum > G.filtro_n / 2) ? 1 : 0;
}

static inline void frente_on(void)
{
    gpio_set_level(IN1, 1);
    gpio_set_level(IN2, 0);
    gpio_set_level(IN3, 1);
    gpio_set_level(IN4, 0);
}

static inline void tank_right_on(void)
{
    gpio_set_level(IN1, 1);
    gpio_set_level(IN2, 0);
    gpio_set_level(IN3, 0);
    gpio_set_level(IN4, 1);
}

static inline void tank_left_on(void)
{
    gpio_set_level(IN1, 0);
    gpio_set_level(IN2, 1);
    gpio_set_level(IN3, 1);
    gpio_set_level(IN4, 0);
}

static inline void ambos_brake(void)
{
    gpio_set_level(IN1, 1);
    gpio_set_level(IN2, 1);
    gpio_set_level(IN3, 1);
    gpio_set_level(IN4, 1);
}

static inline void ambos_coast(void)
{
    gpio_set_level(IN1, 0);
    gpio_set_level(IN2, 0);
    gpio_set_level(IN3, 0);
    gpio_set_level(IN4, 0);
}

typedef enum {
    MODO_FWD,
    MODO_TANK_R,
    MODO_TANK_L
} modo_t;

static inline bool btn_pressed(void)
{
    return gpio_get_level(BTN) == 0;
}

void app_main(void)
{
    gpio_set_direction(SENSOR_ESQ, GPIO_MODE_INPUT);
    gpio_set_direction(SENSOR_DIR, GPIO_MODE_INPUT);
    gpio_set_direction(IN1, GPIO_MODE_OUTPUT);
    gpio_set_direction(IN2, GPIO_MODE_OUTPUT);
    gpio_set_direction(IN3, GPIO_MODE_OUTPUT);
    gpio_set_direction(IN4, GPIO_MODE_OUTPUT);
    gpio_set_direction(BTN, GPIO_MODE_INPUT);
    gpio_pullup_en(BTN);
    gpio_pulldown_dis(BTN);

    preset_t cur = PRESET_RAPIDO;
    apply_preset(cur);

    int phaseFwd = 0;
    int phaseTank = 0;
    int kickTicks = 0;
    modo_t lastMode = MODO_FWD;
    int bothBlackTicks = 0;

    int last_btn = btn_pressed();
    bool block_until_release = false;

    while (1) {
        int now_btn = btn_pressed();
        if (!block_until_release && last_btn == 1 && now_btn == 0) {
            vTaskDelay(pdMS_TO_TICKS(DEBOUNCE_MS));
            if (btn_pressed() == 0) {
                cur = (preset_t)((cur + 1) % 3);
                apply_preset(cur);
                phaseFwd = 0;
                phaseTank = 0;
                kickTicks = 0;
                bothBlackTicks = 0;
                block_until_release = true;
            }
        }

        if (block_until_release && now_btn == 1) {
            block_until_release = false;
        }
        last_btn = now_btn;

        int esq = majority_read(SENSOR_ESQ);
        int dir = majority_read(SENSOR_DIR);
        bool bothWhite = (esq == 1 && dir == 1);
        bool bothBlack = (esq == 0 && dir == 0);

        if (bothBlack) {
            bothBlackTicks++;
        } else {
            bothBlackTicks = 0;
        }

        modo_t modo = lastMode;
        if (bothWhite) {
            modo = MODO_FWD;
        } else if (esq == 1 && dir == 0) {
            modo = MODO_TANK_R;
        } else if (esq == 0 && dir == 1) {
            modo = MODO_TANK_L;
        } else if (bothBlack) {
            if (bothBlackTicks >= BLACK_STUCK_TICKS) {
                modo = MODO_FWD;
            }
        }

        if (modo == MODO_FWD && lastMode != MODO_FWD) {
            kickTicks = G.kick_on;
            phaseFwd = 0;
        }
        if (modo != MODO_FWD) {
            kickTicks = 0;
        }

        if (modo == MODO_FWD) {
            if (kickTicks > 0) {
                frente_on();
                kickTicks--;
            } else {
                if (phaseFwd < G.fwd_on) {
                    frente_on();
                } else if (phaseFwd < G.fwd_on + G.fwd_brake) {
                    ambos_brake();
                } else {
                    ambos_coast();
                }

                phaseFwd++;
                if (phaseFwd >= (G.fwd_on + G.fwd_brake + G.fwd_off)) {
                    phaseFwd = 0;
                }
            }
            phaseTank = 0;
        } else if (modo == MODO_TANK_R) {
            if (phaseTank < G.tank_on) {
                tank_right_on();
            } else if (phaseTank < G.tank_on + G.tank_brake) {
                ambos_brake();
            } else {
                ambos_coast();
            }

            phaseTank++;
            if (phaseTank >= (G.tank_on + G.tank_brake + G.tank_off)) {
                phaseTank = 0;
            }
            phaseFwd = 0;
        } else if (modo == MODO_TANK_L) {
            if (phaseTank < G.tank_on) {
                tank_left_on();
            } else if (phaseTank < G.tank_on + G.tank_brake) {
                ambos_brake();
            } else {
                ambos_coast();
            }

            phaseTank++;
            if (phaseTank >= (G.tank_on + G.tank_brake + G.tank_off)) {
                phaseTank = 0;
            }
            phaseFwd = 0;
        }

        lastMode = modo;
        vTaskDelay(pdMS_TO_TICKS(G.loop_ms));
    }
}
