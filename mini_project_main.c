#include <LPC21xx.h>
#include "adc.h"
#include "adc_defines.h"
#include "interrupt.h"
#include "kpm.h"
#include "kpm_defines.h"
#include "lcd.h"
#include "lcd_defines.h"
#include "lm35.h"
#include "rtc.h"
#include "rtc_defines.h"
#include "seg.h"
#include "seg_defines.h"
#include "timer.h"
#include "delay.h"

/* GPIO Pin Assignments (Port 1) */
#define LED_GREEN   26  /* P1.26 (Active Low) */
#define LED_YELLOW  27  /* P1.27 (Active Low) */
#define LED_RED     28  /* P1.28 (Active Low) */
#define BUZZER      29  /* P1.29 (Active High) */

/* Global RTC variables */
vu32 hour, min, sec, dom, mon, year, day;
u32 last_sec = 99;

/* Configuration variables */
u8 choice, sub_rtc_menu, ex_time_submenu;
u32 password = 1234;
u32 given_pass;
u8 hole_exit;
u8 exam_scheduled = 0;
u32 check = 0;
u8 main_menu;

/* Exam timing & logging variables */
u8 ex_start_hour = 0;
u8 ex_start_min = 0;
u8 ex_duration_min = 0;
u8 remaining_time = 0;

u8 log_start_hr = 0, log_start_min = 0, log_start_sec = 0;
u8 log_end_hr = 0,   log_end_min = 0,   log_end_sec = 0;

vu8 paused = 0;
u8 sec_cnt = 0;

typedef enum
{
    idle,
    cfg,
    ex_runing,
    ex_end
} sys_state;

volatile sys_state current_state = idle;
f32 temp;

static void print_2digit(u8 val)
{
    charLcd((val / 10) + '0');
    charLcd((val % 10) + '0');
}

void default_screen(void)
{
    cmdLcd(CLEAR_LCD);
    strLcd("TIME: ");
    cmdLcd(GOTO_LINE2_POS0);
    strLcd("DATE: ");
    cmdLcd(GOTO_LINE3_POS0);
    strLcd("TEMP: ");
    cmdLcd(GOTO_LINE4_POS0);
    if (exam_scheduled)
    {
        strLcd("EXAM: ");
        print_2digit(ex_start_hour);
        charLcd(':');
        print_2digit(ex_start_min);
        strLcd(" (");
        U32Lcd(ex_duration_min);
        strLcd("m)");
    }
    else
    {
        strLcd("STATUS: READY");
    }
}

int main(void)
{
    /* Configure LEDs (Active Low -> OFF) and Buzzer (Active High -> OFF) */
    IODIR1 |= (1U << LED_GREEN) | (1U << LED_YELLOW) | (1U << LED_RED) | (1U << BUZZER);
    IOSET1  = (1U << LED_GREEN) | (1U << LED_YELLOW) | (1U << LED_RED);
    IOCLR1  = (1U << BUZZER);

    /* Initialize Peripherals */
    rtc_Init();
    seg_Init();
    lcd_Init();
    adc_Init();
    kpm_Init();
    timer_Init();
    enable_Eint0();
    enable_Eint1();

    /* Default RTC Date & Time */
    setRtcTime(10, 10, 0);
    setRtcDate(1, 1, 2026);

    /* Welcome Banner */
    cmdLcd(CLEAR_LCD);
    cmdLcd(GOTO_LINE1_POS0 + 5);
    strLcd("EXAM HALL");
    cmdLcd(GOTO_LINE2_POS0 + 2);
    strLcd("MONITORING SYSTEM");
    cmdLcd(GOTO_LINE3_POS0 + 4);
    strLcd("BY V25HE9B4");
    cmdLcd(GOTO_LINE4_POS0 + 5);
    strLcd("LOADING...");
    delay_ms(1000);

    default_screen();

    while (1)
    {
        getRtcTime(&hour, &min, &sec);
        getRtcDate(&dom, &mon, &year);

        if (current_state == ex_runing)
        {
            seg_value = remaining_time;
        }
        else
        {
            seg_value = 0;
        }

        switch (current_state)
        {
            case idle:
            {
                if (sec != last_sec)
                {
                    last_sec = sec;

                    dispRtcTime(GOTO_LINE1_POS0 + 6);
                    dispRtcDate(GOTO_LINE2_POS0 + 6);

                    temp = read_Lm35Degc();
                    cmdLcd(GOTO_LINE3_POS0 + 6);
                    F32Lcd(temp, 2);
                    charLcd(0xDF);
                    charLcd('C');
                    strLcd("  ");

                    if (exam_scheduled && (ex_duration_min > 0))
                    {
                        if ((hour == ex_start_hour) && (min == ex_start_min) && (sec == 0))
                        {
                            paused = 0;
                            pause_flag = 0;
                            sec_cnt = 0;
                            remaining_time = ex_duration_min;
                            exam_scheduled = 0;

                            /* Log Exact Exam Start Time */
                            log_start_hr  = (u8)hour;
                            log_start_min = (u8)min;
                            log_start_sec = (u8)sec;

                            cmdLcd(CLEAR_LCD);
                            strLcd("TIME: ");
                            cmdLcd(GOTO_LINE2_POS0);
                            strLcd("REMAINING: ");
                            U32Lcd(remaining_time);
                            strLcd(" MIN");
                            cmdLcd(GOTO_LINE3_POS0);
                            strLcd("TEMP: ");
                            cmdLcd(GOTO_LINE4_POS0);
                            strLcd("START: ");
                            print_2digit(log_start_hr);
                            charLcd(':');
                            print_2digit(log_start_min);
                            charLcd(':');
                            print_2digit(log_start_sec);

                            last_sec = 99;
                            current_state = ex_runing;
                            break;
                        }
                    }
                }

                if (menu_flag)
                {
                    menu_flag = 0;
                    current_state = cfg;
                }
                break;
            }

            case cfg:
            {
                main_menu = 0;
                cmdLcd(CLEAR_LCD);
                cmdLcd(GOTO_LINE2_POS0 + 5);
                strLcd("MENU MODE");
                cmdLcd(GOTO_LINE3_POS0);
                strLcd("Password: ");

                given_pass = passInput(4, &hole_exit);

                if (hole_exit)
                {
                    last_sec = 99;
                    default_screen();
                    current_state = idle;
                    break;
                }
                else if (password != given_pass)
                {
                    cmdLcd(CLEAR_LCD);
                    cmdLcd(GOTO_LINE3_POS0 + 3);
                    strLcd("WRONG PASSWORD");
                    delay_ms(1000);
                    last_sec = 99;
                    default_screen();
                    current_state = idle;
                    break;
                }
                else
                {
                    main_menu = 1;
                    cmdLcd(CLEAR_LCD);
                    cmdLcd(GOTO_LINE2_POS0 + 3);
                    strLcd("AUTHENTICATION");
                    cmdLcd(GOTO_LINE3_POS0 + 5);
                    strLcd("SUCCESSFUL");
                    delay_ms(500);

                    while (main_menu)
                    {
                    main_menu_loop:
                        cmdLcd(CLEAR_LCD);
                        strLcd("1.RTC_EDIT");
                        cmdLcd(GOTO_LINE2_POS0);
                        strLcd("2.SET_EXAM_TIME");
                        cmdLcd(GOTO_LINE3_POS0);
                        strLcd("3.EDIT_PASSWORD");
                        cmdLcd(GOTO_LINE4_POS0);
                        strLcd("4.EXIT");
                        choice = (u8)menu_sel();

                        if (choice == 1)
                        {
                            u8 rtc_submenu_run = 1;
                            while (rtc_submenu_run)
                            {
                                cmdLcd(CLEAR_LCD);
                                strLcd("1.EDIT TIME");
                                cmdLcd(GOTO_LINE2_POS0);
                                strLcd("2.EDIT DATE");
                                cmdLcd(GOTO_LINE3_POS0);
                                strLcd("3.EXIT");
                                sub_rtc_menu = (u8)menu_sel();

                                if (sub_rtc_menu == 1)
                                {
                                h_input:
                                    cmdLcd(CLEAR_LCD);
                                    strLcd("HOUR(00-23): ");
                                    check = keyInput(2, &hole_exit);
                                    if (hole_exit) continue;
                                    if (check <= 23)
                                    {
                                        hour = check;
                                    }
                                    else
                                    {
                                        cmdLcd(CLEAR_LCD);
                                        cmdLcd(GOTO_LINE3_POS0 + 3);
                                        strLcd("INVALID INPUT");
                                        delay_ms(1000);
                                        goto h_input;
                                    }

                                mi_input:
                                    cmdLcd(GOTO_LINE2_POS0);
                                    strLcd("MIN(00-59):  ");
                                    check = keyInput(2, &hole_exit);
                                    if (hole_exit) continue;
                                    if (check <= 59)
                                    {
                                        min = check;
                                    }
                                    else
                                    {
                                        cmdLcd(CLEAR_LCD);
                                        cmdLcd(GOTO_LINE3_POS0 + 3);
                                        strLcd("INVALID INPUT");
                                        delay_ms(1000);
                                        cmdLcd(GOTO_LINE3_POS0);
                                        strLcd("                    ");
                                        goto mi_input;
                                    }
                                    setRtcTime((vu8)hour, (vu8)min, 0);
                                }
                                else if (sub_rtc_menu == 2)
                                {
                                d_input:
                                    cmdLcd(CLEAR_LCD);
                                    strLcd("DAY(01-31):  ");
                                    check = keyInput(2, &hole_exit);
                                    if (hole_exit) continue;
                                    if (check >= 1 && check <= 31)
                                    {
                                        dom = check;
                                    }
                                    else
                                    {
                                        cmdLcd(CLEAR_LCD);
                                        cmdLcd(GOTO_LINE3_POS0 + 3);
                                        strLcd("INVALID INPUT");
                                        delay_ms(1000);
                                        goto d_input;
                                    }

                                mo_input:
                                    cmdLcd(GOTO_LINE2_POS0);
                                    strLcd("MONTH(01-12):");
                                    check = keyInput(2, &hole_exit);
                                    if (hole_exit) continue;
                                    if (check >= 1 && check <= 12)
                                    {
                                        mon = check;
                                    }
                                    else
                                    {
                                        cmdLcd(CLEAR_LCD);
                                        cmdLcd(GOTO_LINE3_POS0 + 3);
                                        strLcd("INVALID INPUT");
                                        delay_ms(1000);
                                        cmdLcd(GOTO_LINE3_POS0);
                                        strLcd("                    ");
                                        goto mo_input;
                                    }

                                    cmdLcd(GOTO_LINE3_POS0);
                                    strLcd("YEAR(YYYY):  ");
                                    check = keyInput(4, &hole_exit);
                                    if (hole_exit) continue;
                                    year = check;
                                    setRtcDate((u8)dom, (u8)mon, year);
                                }
                                else if (sub_rtc_menu == 3)
                                {
                                    rtc_submenu_run = 0;
                                }
                            }
                        }
                        else if (choice == 2)
                        {
                            u8 ex_submenu_run = 1;
                            while (ex_submenu_run)
                            {
                                cmdLcd(CLEAR_LCD);
                                strLcd("1.EXAM_START_TIME");
                                cmdLcd(GOTO_LINE2_POS0);
                                strLcd("2.EXAM_DURATION");
                                cmdLcd(GOTO_LINE3_POS0);
                                strLcd("3.EXIT");
                                ex_time_submenu = (u8)menu_sel();

                                if (ex_time_submenu == 1)
                                {
                                xh_input:
                                    cmdLcd(CLEAR_LCD);
                                    strLcd("START_HR(00-23): ");
                                    check = keyInput(2, &hole_exit);
                                    if (hole_exit) continue;
                                    if (check <= 23)
                                    {
                                        ex_start_hour = (u8)check;
                                    }
                                    else
                                    {
                                        cmdLcd(CLEAR_LCD);
                                        cmdLcd(GOTO_LINE3_POS0 + 3);
                                        strLcd("INVALID INPUT");
                                        delay_ms(1000);
                                        goto xh_input;
                                    }

                                xmi_input:
                                    cmdLcd(GOTO_LINE2_POS0);
                                    strLcd("START_MIN(00-59):");
                                    check = keyInput(2, &hole_exit);
                                    if (hole_exit) continue;
                                    if (check <= 59)
                                    {
                                        ex_start_min = (u8)check;
                                    }
                                    else
                                    {
                                        cmdLcd(CLEAR_LCD);
                                        cmdLcd(GOTO_LINE3_POS0 + 3);
                                        strLcd("INVALID INPUT");
                                        delay_ms(1000);
                                        cmdLcd(GOTO_LINE3_POS0);
                                        strLcd("                    ");
                                        goto xmi_input;
                                    }
                                    if (ex_duration_min > 0)
                                    {
                                        exam_scheduled = 1;
                                    }
                                }
                                else if (ex_time_submenu == 2)
                                {
                                dur_input:
                                    cmdLcd(CLEAR_LCD);
                                    strLcd("DURATION(01-99): ");
                                    check = keyInput(2, &hole_exit);
                                    if (hole_exit) continue;
                                    if (check >= 1 && check <= 99)
                                    {
                                        ex_duration_min = (u8)check;
                                        exam_scheduled = 1;
                                    }
                                    else
                                    {
                                        cmdLcd(CLEAR_LCD);
                                        cmdLcd(GOTO_LINE3_POS0 + 3);
                                        strLcd("INVALID INPUT");
                                        delay_ms(1000);
                                        goto dur_input;
                                    }
                                }
                                else if (ex_time_submenu == 3)
                                {
                                    ex_submenu_run = 0;
                                }
                            }
                        }
                        else if (choice == 3)
                        {
                            u8 cnt = 0;
                        pass_change:
                            cmdLcd(CLEAR_LCD);
                            strLcd("Curr Password: ");
                            given_pass = passInput(4, &hole_exit);
                            if (hole_exit) goto main_menu_loop;

                            if (password == given_pass)
                            {
                                u32 new_pass;
                                cmdLcd(CLEAR_LCD);
                                strLcd("NEW PASSWORD: ");
                                new_pass = keyInput(4, &hole_exit);
                                if (hole_exit) goto main_menu_loop;

                                password = new_pass;
                                cmdLcd(CLEAR_LCD);
                                cmdLcd(GOTO_LINE3_POS0 + 2);
                                strLcd("PASSWORD CHANGED");
                                delay_ms(1000);
                                goto main_menu_loop;
                            }
                            else
                            {
                                cnt++;
                                cmdLcd(CLEAR_LCD);
                                cmdLcd(GOTO_LINE2_POS0 + 3);
                                strLcd("ACCESS DENIED");
                                cmdLcd(GOTO_LINE3_POS0 + 5);
                                strLcd("TRY AGAIN");
                                delay_ms(1000);
                                if (cnt >= 3)
                                {
                                    cmdLcd(CLEAR_LCD);
                                    cmdLcd(GOTO_LINE3_POS0 + 2);
                                    strLcd("MAX ATTEMPTS HIT");
                                    delay_ms(1000);
                                    goto main_menu_loop;
                                }
                                goto pass_change;
                            }
                        }
                        else if (choice == 4)
                        {
                            main_menu = 0;
                            menu_flag = 0;
                            last_sec = 99;
                            default_screen();
                            current_state = idle;
                        }
                    }
                }
                break;
            }

            case ex_runing:
            {
                if (pause_flag)
                {
                    pause_flag = 0;
                    paused = !paused;

                    cmdLcd(GOTO_LINE2_POS0);
                    if (paused)
                    {
                        strLcd("   EXAM PAUSED      ");
                    }
                    else
                    {
                        strLcd("   EXAM RESUMED     ");
                        delay_ms(500);
                        cmdLcd(GOTO_LINE2_POS0);
                        strLcd("REMAINING: ");
                        U32Lcd(remaining_time);
                        strLcd(" MIN   ");
                        last_sec = sec;
                    }
                }

                if (sec != last_sec)
                {
                    last_sec = sec;

                    dispRtcTime(GOTO_LINE1_POS0 + 6);
                    temp = read_Lm35Degc();
                    cmdLcd(GOTO_LINE3_POS0 + 6);
                    F32Lcd(temp, 2);
                    charLcd(0xDF);
                    charLcd('C');
                    strLcd("  ");

                    if (paused == 0)
                    {
                        sec_cnt++;
                        if (sec_cnt >= 60)
                        {
                            sec_cnt = 0;
                            if (remaining_time > 0)
                            {
                                remaining_time--;
                            }
                        }

                        if (remaining_time == 0)
                        {
                            log_end_hr  = (u8)hour;
                            log_end_min = (u8)min;
                            log_end_sec = (u8)sec;
                            current_state = ex_end;
                            break;
                        }

                        cmdLcd(GOTO_LINE2_POS0);
                        strLcd("REMAINING: ");
                        U32Lcd(remaining_time);
                        strLcd(" MIN   ");
                    }

                    /* Three-Level LED Alert Status (PDF Spec) */
                    if (remaining_time > 10)
                    {
                        IOCLR1 = (1U << LED_GREEN);
                        IOSET1 = (1U << LED_YELLOW) | (1U << LED_RED);
                    }
                    else if (remaining_time > 1)
                    {
                        IOCLR1 = (1U << LED_YELLOW);
                        IOSET1 = (1U << LED_GREEN) | (1U << LED_RED);
                    }
                    else
                    {
                        IOCLR1 = (1U << LED_RED);
                        IOSET1 = (1U << LED_GREEN) | (1U << LED_YELLOW);
                    }
                }
                break;
            }

            case ex_end:
            {
                static u8 end_shown = 0;

                if (!end_shown)
                {
                    IOCLR1 = (1U << LED_RED);
                    IOSET1 = (1U << LED_GREEN) | (1U << LED_YELLOW);
                    IOSET1 = (1U << BUZZER);

                    cmdLcd(CLEAR_LCD);
                    cmdLcd(GOTO_LINE1_POS0 + 5);
                    strLcd("EXAM OVER");
                    cmdLcd(GOTO_LINE2_POS0);
                    strLcd("START: ");
                    print_2digit(log_start_hr);
                    charLcd(':');
                    print_2digit(log_start_min);
                    charLcd(':');
                    print_2digit(log_start_sec);

                    cmdLcd(GOTO_LINE3_POS0);
                    strLcd("END:   ");
                    print_2digit(log_end_hr);
                    charLcd(':');
                    print_2digit(log_end_min);
                    charLcd(':');
                    print_2digit(log_end_sec);

                    cmdLcd(GOTO_LINE4_POS0);
                    strLcd("PRESS SW1 FOR MENU");

                    delay_ms(5000);
                    IOCLR1 = (1U << BUZZER);
                    end_shown = 1;
                }

                if (menu_flag)
                {
                    menu_flag = 0;
                    end_shown = 0;
                    IOSET1 = (1U << LED_RED);
                    last_sec = 99;
                    default_screen();
                    current_state = idle;
                }
                break;
            }

            default:
            {
                current_state = idle;
                break;
            }
        }
    }
}
