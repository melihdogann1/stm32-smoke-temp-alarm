#include "Controller.h"
#include "string.h"
#include "stdlib.h"

void RunStateMachine(Controller* this)
{
		DigitalInputControl(this);
		if(this->ccv.controller_data_resp==Enable)		
		{
			ControlSendData(this);
			this->ccv.controller_rx_counter=0;
		  memset(this->ccv.controller_rx_array, 0, BufferSize);
			this->ccv.controller_data_resp=Disable;
		}
		switch(this->system_state)
		{
			case InitState:
			{
				this->adc.temp_fault=NoFault;
				this->adc.smoke_fault=NoFault;
				this->alarm_cnt =0;
				this->fault_cnt =0;
				this->recover_cnt = 0;
				this->adc.sensor_data_resp = Disable;
				for(uint8_t loop_cnt=0;loop_cnt<OutSize;loop_cnt++)
				{
					ResetOutput(loop_cnt);
				}
				this->system_state = ControlState;
				break;
			}
			case ControlState:
			{	
					//this->reset_request = Disable;
					InControl(this);
					break;
			}
			case AlarmState:
			{
					
					InAlarm(this);
					
					break;
			}
			case FaultState:
			{
				InFault(this);
				break;
			}
		}
}
void InControl(Controller* this)
{
	if(this->adc.sensor_data_resp==Enable)
	{
		this->adc.sensor_data_resp=Disable;
		ReadSensor(this, TemperatureSensor);ReadSensor(this, SmokeSensor);
		CheckSensorFault(this, TemperatureSensor);CheckSensorFault(this, SmokeSensor);
		

		if(this->adc.temp_fault!=NoFault || this->adc.smoke_fault != NoFault)
		{
			this->fault_cnt++;
			if(this->fault_cnt>=FAULT_CONFIRM_CNT)
			{					
				this->fault_cnt=0;
				this->alarm_cnt=0;
				this->recover_cnt=0;
				this->system_state = FaultState;
				SetOutput(OUT0);SetOutput(OUT1);
			}	
		}
		else
		{
			this->fault_cnt=0;
			CheckSensorAlarm(this, TemperatureSensor);CheckSensorAlarm(this, SmokeSensor);
			if (this->adc.temp_alarm != NoAlarm || this->adc.smoke_alarm != NoAlarm)
			{
				this->alarm_cnt++;
				if (this->alarm_cnt >= ALARM_CONFIRM_CNT)
				{
						this->alarm_cnt    = 0;
						this->recover_cnt  = 0;
						this->system_state = AlarmState;
						SetOutput(OUT2);SetOutput(OUT3);
				}
			}
			else
			{
					this->alarm_cnt = 0;    
			}
		}	
		
	}	

}

void InAlarm(Controller* this)
{
		if (this->adc.sensor_data_resp == Enable)
		{
				this->adc.sensor_data_resp = Disable;
				ReadSensor(this, TemperatureSensor);ReadSensor(this, SmokeSensor);
				CheckSensorFault(this, TemperatureSensor);CheckSensorFault(this, SmokeSensor);
				if (this->adc.temp_fault != NoFault || this->adc.smoke_fault != NoFault)
				{
						this->recover_cnt  = 0;
						this->system_state = FaultState;
						SetOutput(OUT0);SetOutput(OUT1);
						ResetOutput(OUT2);ResetOutput(OUT3);
						return;
				}
				CheckSensorAlarm(this, TemperatureSensor);CheckSensorAlarm(this, SmokeSensor);			
		}	
		if (this->reset_request==Enable)
		{
				this->reset_request = Disable;

				/* Kosullar hâlâ devam ediyorsa alarmda kal */
				if (this->adc.temp_alarm == NoAlarm && this->adc.smoke_alarm == NoAlarm)
				{
						this->alarm_cnt    = 0;
						this->system_state = ControlState;
						ResetOutput(OUT2);ResetOutput(OUT3);
				}
		}
}

void InFault(Controller* this)
{
		if (this->adc.sensor_data_resp == Enable)
		{
				this->adc.sensor_data_resp = Disable;
				ReadSensor(this, TemperatureSensor);ReadSensor(this, SmokeSensor);
				CheckSensorFault(this, TemperatureSensor);CheckSensorFault(this, SmokeSensor);
			if (this->adc.temp_fault == NoFault && this->adc.smoke_fault == NoFault)
			{
					this->recover_cnt++;
					if (this->recover_cnt >= RECOVER_CONFIRM_CNT)
					{
							this->recover_cnt  = 0;
							this->fault_cnt    = 0;
							this->alarm_cnt    = 0;
							ResetOutput(OUT0);ResetOutput(OUT1);
							this->system_state = ControlState;
					}
			}
			else
			{
					this->recover_cnt = 0;
			}
				
		}	
}





