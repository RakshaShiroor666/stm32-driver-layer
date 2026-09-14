#include "clock.h"
#include "pwm.h"
#include "exti.h"

void delay(volatile uint32_t count) {
    while (count--);
}

int main(void) {
    clock_init_180mhz();
    pwm_init();
    exti_button_init();

    while (1) {
        if (button_flag) {
            pwm_set_duty(999);   // button pressed: hold LED at full brightness
        } else {
            for (uint16_t i = 0; i <= 999; i += 1) {
                if (button_flag) break;
                pwm_set_duty(i);
                delay(2000);
            }
            for (int16_t i = 999; i > 0; i -= 5) {
                if (button_flag) break;
                pwm_set_duty((uint16_t)i);
                delay(8000);
            }
        }
    }
}



















//#include "clock.h"
//#include "pwm.h"

//void delay(volatile uint32_t count) {
//    while (count--);
//}

//int main(void) {
  //  clock_init_180mhz();
   // pwm_init();

    //while (1) {
      //  for (uint16_t i = 0; i <= 999; i += 1) {
        //    pwm_set_duty(i);
          //  delay(13000);
//        }
  //      for (int16_t i = 999; i > 0; i -= 5) {
    //        pwm_set_duty((uint16_t)i);
      //      delay(8000);
      //  }
//    }
//}