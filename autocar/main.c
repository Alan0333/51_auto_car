#include "common.h"
#include "config.h"
#include "pwm.h"
#include "motor.h"
#include "timer.h"
#include "uart.h"
#include "bt.h"
#include "car.h"
#include "key.h"
#include "demo.h"
#include "sensor.h"
#include "matrix.h"
#include "buzzer.h"
#include "delay.h"
#include <intrins.h>

#if MUSIC_ONLY
/* 没有 Timer0 时用软件延时，约 10ms */
static void delay10ms(void)
{
    u16 i;

    for (i = 0; i < 1500; i++)
    {
        _nop_();
    }
}
#endif

void main(void)
{
#if MUSIC_ONLY
    /* 只听音乐：关掉 Timer0（点阵扫描/软件PWM）和串口，
     * 只留 Timer2 发声，方波才不会被显示中断切碎。
     */
    u16 t;

    pwm_init();
    motor_init();
    buzzer_init();

    EA = 1;

    while (1)
    {
        buzzer_play(SONG_FWD);
        for (t = 0; t < 2000; t++)      /* 20 秒 */
        {
            buzzer_tick();
            delay10ms();
        }
        buzzer_play(SONG_STOP);
        for (t = 0; t < 150; t++)       /* 停 1.5 秒 */
        {
            delay10ms();
        }
    }
#else
    pwm_init();
    motor_init();

    timer0_init();
    uart_init();
    car_init();
    key_init();
    sensor_init();
    bt_init();
    matrix_init();          /* 点阵屏初始化 */
    buzzer_init();          /* 蜂鸣器（J7 -> P2.5） */

    EA = 1;

    uart_puts("\r\n[car] ready\r\n");

#if BUZZER_TEST
    buzzer_boottest();      /* 上电先放一段，确认旋律 */
#endif

#if DEMO_MODE
    demo_run();
#else
    while (1)
    {
        key_poll();       /* 只有 K6：按一下进入自动演示 */
        bt_poll();        /* 蓝牙/串口命令 */
        sensor_check();   /* 桌边/障碍物触发时立即停车 */
        car_update();
    }
#endif
#endif
}
