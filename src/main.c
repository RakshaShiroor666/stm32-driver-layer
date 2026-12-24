#include "clock.h"
#include "pwm.h"
#include "exti.h"
#include "systick.h"

int main(void) {
    clock_init_180mhz();
    systick_init();
    pwm_init();
    exti_button_init();

    while (1) {
        if (button_flag) {
            pwm_set_duty(999);
        } else {
            for (uint16_t i = 0; i <= 999; i++) {
                if (button_flag) break;
                pwm_set_duty(i);
                delay_ms(2);           // 1000 steps x 2 ms = 2 s fade up
            }
            for (int16_t i = 999; i > 0; i -= 5) {
                if (button_flag) break;
                pwm_set_duty((uint16_t)i);
                delay_ms(10);          // 200 steps x 10 ms = 2 s fade down
            }
        }
    }
}
