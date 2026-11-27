#include "Controller.h"


uint8_t ReadInput(uint8_t inputNumber)
{
	switch(inputNumber)
	{
		case RESET_BTN:
		{		
			return RESET_BTN_Read;
			break;
		}
		case IN1:
		{
			return IN1_Read;
			break;
		}
		case IN2:
		{
			return IN2_Read;
			break;
		}
		case IN3:
		{
			return IN3_Read;
			break;
		}		
		case IN4:
		{
			return IN4_Read;
			break;
		}
		
	}
}
void DigitalInputControl(Controller* this)
{
		static uint8_t prev = Disable;
    uint8_t now = this->ioparams.in_states[RESET_BTN];

    if (now == Enable && prev == Disable)   
        this->reset_request = Enable;
    prev = now;
}

void SetOutput(uint8_t outputNumber)
{
	switch(outputNumber)
	{
		case LED1:
		{
			LED1_ON;
			break;
		}
		case LED2:
		{
			LED2_ON;
			break;
		}
		case OUT0:
		{
			OUT0_ON;
			break;
		}
		case OUT1:
		{
			OUT1_ON;
			break;
		}		
		case OUT2:
		{
			OUT2_ON;
			break;
		}		
		case OUT3:
		{
			OUT3_ON;
			break;
		}		
	}
}

void ResetOutput(uint8_t outputNumber)
{
	switch(outputNumber)
	{
		case LED1:
		{
			LED1_OFF;
			break;
		}
		case LED2:
		{
			LED2_OFF;
			break;
		}
		case OUT0:
		{
			OUT0_OFF;
			break;
		}
		case OUT1:
		{
			OUT1_OFF;
			break;
		}
		case OUT2:
		{
			OUT2_OFF;
			break;
		}
		case OUT3:
		{
			OUT3_OFF;
			break;
		}
	}
}

void ToggleOutput(uint8_t outputNumber)
{
	switch(outputNumber)
	{
		case LED1:
		{
			LED1_Toggle;
			break;
		}
		case LED2:
		{
			LED2_Toggle;
			break;
		}
		case OUT0:
		{
			OUT0_Toggle;
			break;
		}
		case OUT1:
		{
			OUT1_Toggle;
			break;
		}
		case OUT2:
		{
			OUT2_Toggle;
			break;
		}
		case OUT3:
		{
			OUT3_Toggle;
			break;
		}
	}
}
