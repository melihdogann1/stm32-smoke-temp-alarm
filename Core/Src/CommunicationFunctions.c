#include "Controller.h"
#include "string.h"
#include "stdlib.h"
#include "stdio.h"

extern UART_HandleTypeDef huart1;

void ControlSendData(Controller* this)
{
	char tmp_arr[20];
	int16_t send2adcVal;
	size_t len;

	memset(this->ccv.controller_tx_array, 0, BufferSize);

	if(strstr(this->ccv.controller_rx_array,"(STR)") && strstr(this->ccv.controller_rx_array,"(END)"))
	{
		strcat(this->ccv.controller_tx_array,"(STR)");

		////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		if(strstr(this->ccv.controller_rx_array,"(AD)") && strstr(this->ccv.controller_rx_array,"(\\AD)"))
		{
			strcat(this->ccv.controller_tx_array, "(AD)");

			/* Sicaklik (C x 100) */
			send2adcVal = (int16_t)(this->adc.Temperature_C * 100.0f);
			snprintf(tmp_arr, sizeof(tmp_arr), "%d", send2adcVal);
			strcat(this->ccv.controller_tx_array, tmp_arr);
			strcat(this->ccv.controller_tx_array, "|");

			/* Duman (V x 100) */
			send2adcVal = (int16_t)(this->adc.SmokeVoltage * 100.0f);
			snprintf(tmp_arr, sizeof(tmp_arr), "%d", send2adcVal);
			strcat(this->ccv.controller_tx_array, tmp_arr);
			strcat(this->ccv.controller_tx_array, "|");

			// Sondaki '|' karakterini sil
			len = strlen(this->ccv.controller_tx_array);
			if (this->ccv.controller_tx_array[len - 1] == '|')
			{
				this->ccv.controller_tx_array[len - 1] = '\0';
			}
			strcat(this->ccv.controller_tx_array, "(\\AD)");
		}

		////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		if(strstr(this->ccv.controller_rx_array,"(SS)") && strstr(this->ccv.controller_rx_array,"(\\SS)"))
		{
			strcat(this->ccv.controller_tx_array,"(SS)");
			snprintf(tmp_arr, sizeof(tmp_arr), "%d", this->system_state);
			strcat(this->ccv.controller_tx_array,tmp_arr);
			strcat(this->ccv.controller_tx_array,"(\\SS)");
		}

		////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		strcat(this->ccv.controller_tx_array,"(END)\r\n");
		this->ccv.controller_send_data_size = strlen(this->ccv.controller_tx_array);
		HAL_UART_Transmit(&huart1, (uint8_t*)this->ccv.controller_tx_array, this->ccv.controller_send_data_size, 200);
	}
}