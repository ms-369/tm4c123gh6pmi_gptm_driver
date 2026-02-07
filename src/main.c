/***************************************************************************************************
* FILENAME : main.c
* DESCRIPTION : Main appllication for testing timer driver.
*
* NOTES :
*
* AUTHOR : Mariyam Shahid
***************************************************************************************************/

/*************************************** Header Inclusion *****************************************/
#include "../inc/gpio.h"
#include "../inc/gptm.h"
#include "../inc/nvic.h"
#include "../inc/state_machine.h"

/********************************************* Globals ********************************************/
volatile state_machine_States Current_state = STATE_IDLE;
gptm_Config timer;
gpio_Config switches;

/************************************** Main Implementation ***************************************/

/**
 * @brief main : Main function for testing timer driver
 * 
 * @return int
 */
int main(void) 
{
    gpio_Config red_led;
    gpio_Config green_led; 

    /* Change the state of the state machine to init */
    Current_state = STATE_INIT;

    /* Start state machine */
    while(1) {

        switch (Current_state)
        {
        case STATE_INIT:
            state_machine_initState(&timer, &switches, &red_led, &green_led);
            Current_state = STATE_IDLE;
            break;
        case STATE_IDLE:
            /* Do nothing */
            break;
        case STATE_START_TIMER:
            state_machine_startTimer(&timer);
            Current_state = STATE_IDLE;
            break;
        case STATE_TURN_ON_GREEN_LED:
            state_machine_turnOnGreenLed(&red_led, &green_led);
            Current_state = STATE_IDLE;
            break;
        case STATE_RESTART:
            state_machine_restart(&timer, gptm_convertSecToTicks(DELAY), &red_led, &green_led);
            Current_state = STATE_IDLE;
            break;
        default:
            Current_state = STATE_ERROR;
            goto state_machine_error;
        }
    }

state_machine_error:
    return 0;
}