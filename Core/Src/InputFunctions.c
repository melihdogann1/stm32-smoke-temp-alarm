#include "Controller.h"

/**
 * @brief Processes digital input data received via UART and controls system input modes.
 *
 * This function reads the digital input control value (`system_inputcontrol`) that has been set based on data received via UART from a Raspberry Pi.
 * It uses a switch-case structure to determine the appropriate input mode and calls the corresponding mode-handling function to configure the system.
 * The supported modes include minimum operation, maximum operation, user-defined operation, fault handling, protection mechanisms, and alternate setpoints.
 *
 * @param this Pointer to the Controller instance that manages the system's state and behavior.
 *
 * @note The `system_inputcontrol` member of the Controller struct should be populated with the appropriate input mode value (e.g., IN_MIN_OP, IN_MAX_OP) prior to calling this function.
 *       This value is typically set based on data received through UART communication with a Raspberry Pi.
 *
 * @warning Ensure that the UART communication is properly configured and that the `system_inputcontrol` value is valid to avoid undefined behavior.
 */
void DigitalInputControl(Controller* this)
{
	uint8_t loop_cnt=0;
	uint8_t inv_cnt=0;
	uint8_t grid_cnt=0;

//	for(uint8_t k = 0; k < InSize; k++)
//	{
//		if (ReadInput(k) == PinHigh)
//		{
//			this->ioparams.in_states[k] = Enable;
//		}
//		else
//		{
//			this->ioparams.in_states[k] = Disable;
//		}		
//	}

	switch(this->system_controltype)
	{
		case GridControl:
		{
			for(uint8_t k = 0; k < InSize; k++)
			{
				if(this->ioparams.in_configs[k] >= DI_PUMP1_STOP_GRID && this->ioparams.in_configs[k] <= DI_PUMP6_STOP_GRID)
				{
					this->pmpc.grid_relaystatus[grid_cnt] = this->ioparams.in_states[k];
					if(this->pmpc.grid_relaystatus[grid_cnt]==Enable)
					{
						this->pmpc.output_speed[grid_cnt]=50;
					}
					else
					{
						this->pmpc.output_speed[grid_cnt]=0;
					}
					grid_cnt++;
				}
			}
			break;
		}
		case SingleInverterOthersGridControl:
		{
			for(uint8_t k = 0; k < InSize; k++)
			{
				if(this->ioparams.in_configs[k] >= DI_PUMP1_STOP_INV && this->ioparams.in_configs[k] <= DI_PUMP6_STOP_INV)
				{				
					this->pmpc.inverter_relaystatus[inv_cnt]=this->ioparams.in_states[k];
					if(inv_cnt==this->pmpc.inverter_pump_index)
					{
//						this->pmpc.inverter_relaystatus[inv_cnt]=this->ioparams.in_states[k];
						if(this->drv_model.InverterOpBit[Inverter1]==Enable && this->pmpc.inverter_relaystatus[inv_cnt]==Enable)
						{
							this->pmpc.output_speed[inv_cnt]=this->drv_model.InverterOutputFreq[Inverter1];
						}
						else
						{
							this->pmpc.output_speed[inv_cnt]=0;
						}
					}		
				inv_cnt++;
				}
				else if(this->ioparams.in_configs[k] >= DI_PUMP1_STOP_GRID && this->ioparams.in_configs[k] <= DI_PUMP6_STOP_GRID)
				{
					if(grid_cnt!=this->pmpc.inverter_pump_index)
					{
						this->pmpc.grid_relaystatus[grid_cnt] = this->ioparams.in_states[k];
						if(this->pmpc.grid_relaystatus[grid_cnt]==Enable)
						{
							this->pmpc.output_speed[grid_cnt]=50;
						}
						else
						{
							this->pmpc.output_speed[grid_cnt]=0;
						}
					}
					grid_cnt++;
				}
			}
			break;
		}
		case InverterControl:
		{
			for(uint8_t loop_cnt=0;loop_cnt<this->pmpc.pump_count;loop_cnt++)
			{
				if(this->drv_model.InverterOpBit[loop_cnt]==Enable)
				{
					this->pmpc.output_speed[loop_cnt]=this->drv_model.InverterOutputFreq[loop_cnt];
				}
				else
				{
					this->pmpc.output_speed[loop_cnt]=0;				
				}			
			}
		}
	}
	
	
	for(loop_cnt=0;loop_cnt<InSize;loop_cnt++)
	{
		switch (this->ioparams.in_configs[loop_cnt])
		{
			case DI_MIN_OP:
				//InputMinOpMode(this);
				break;
			case DI_MAX_OP:
				//InputMaxOpMode(this);
				break;
			case DI_USER_DEFINED_OP:
				//InputUserDefOpMode(this);
				break;
			case DI_EXTERNAL_FAULT:
				//InputExternalFaultMode(this);
				break;
			case DI_DRY_RUN_PROTECTION:
//				InputDryRunProtectionMode(this,loop_cnt);
				break;
			case DI_FLOW_SWITCH:
				//InputFlowSwitchMode(this);
				break;
			case DI_ALARM_RESET:
				//InputAlarmResetMode(this);
				break;
			case DI_EMERGENCY_OP:
				//InputEmergencyRunMode(this);
				break;
			case DI_FAULT_PILOT_PUMP:
				//InputFaultPilotPumpMode(this);
				break;
			case DI_ALT_SETPOINT_2:
//				InputAlternateSPMode(this);
				break;
			case DI_ALT_SETPOINT_3:
//				InputAlternateSPMode(this);
				break;
			case DI_ALT_SETPOINT_4:
//				InputAlternateSPMode(this);
				break;
			case DI_ALT_SETPOINT_5:
//				InputAlternateSPMode(this);
				break;
			case DI_ALT_SETPOINT_6:
//				InputAlternateSPMode(this);
				break;
			case DI_ALT_SETPOINT_7:
//			InputAlternateSPMode(this);
			break;
			case DI_LIMITED_OP:
				//InputAlternateSP7Mode(this);
				break;
			case DI_PUMP1_STOP_GRID:
				//InputAlternateSP7Mode(this);
				break;
			case DI_PUMP2_STOP_GRID:
				//InputAlternateSP7Mode(this);
				break;
			case DI_PUMP3_STOP_GRID:
				//InputAlternateSP7Mode(this);
				break;		
			case DI_PUMP4_STOP_GRID:
				//InputAlternateSP7Mode(this);
				break;
			case DI_PUMP5_STOP_GRID:
				//InputAlternateSP7Mode(this);
				break;
			case DI_PUMP6_STOP_GRID:
				//InputAlternateSP7Mode(this);
				break;
			case DI_PUMP1_STOP_INV:
				//InputAlternateSP7Mode(this);
				break;
			case DI_PUMP2_STOP_INV:
				//InputAlternateSP7Mode(this);
				break;
			case DI_PUMP3_STOP_INV:
				//InputAlternateSP7Mode(this);
				break;		
			case DI_PUMP4_STOP_INV:
				//InputAlternateSP7Mode(this);
				break;
			case DI_PUMP5_STOP_INV:
				//InputAlternateSP7Mode(this);
				break;
			case DI_PUMP6_STOP_INV:
				//InputAlternateSP7Mode(this);
				break;
			case DI_PILOT_PUMP_STOP:
				//InputAlternateSP7Mode(this);
				break;
			case DI_BACKUP_PUMP_STOP:
				//InputAlternateSP7Mode(this);
				break;		
		}
	}
}



/**
 * @brief Sets the controller to Minimum Operation Mode based on digital input.
 *
 * This function configures the controller to operate in Minimum Operation Mode when the associated digital input is active.
 * In this mode, the system runs at its lowest operational setting, such as minimum speed or power, to conserve energy or maintain a baseline operation.
 *
 * @param this Pointer to the Controller instance.
 */
void InputMinOpMode(Controller* this)
{
	return;
}
/**
 * @brief Sets the controller to Maximum Operation Mode based on digital input.
 *
 * This function configures the controller to operate in Maximum Operation Mode when the associated digital input is active.
 * In this mode, the system runs at its highest operational setting, such as maximum speed or power, to achieve peak performance.
 *
 * @param this Pointer to the Controller instance.
 */
void InputMaxOpMode(Controller* this)
{
	return;
}
/**
 * @brief Sets the controller to User-Defined Operation Mode based on digital input.
 *
 * This function configures the controller to operate in a user-defined mode when the associated digital input is active.
 * The user-defined mode allows the system to run with preconfigured parameters (e.g., speed, temperature) set by the user, providing flexibility for custom operation.
 *
 * @param this Pointer to the Controller instance.
 */
void InputUserDefOpMode(Controller* this)
{
	return;
}
/**
 * @brief Triggers an external fault condition based on digital input.
 *
 * This function processes an external fault signal when the associated digital input is active. It indicates that an external device or system has encountered a fault, prompting the controller to take appropriate action, such as stopping the system or triggering an alarm.
 *
 * @param this Pointer to the Controller instance.
 */
void InputExternalFaultMode(Controller* this)
{
	return;
}
/**
 * @brief Activates dry run protection mode based on digital input.
 *
 * This function enables dry run protection when the associated digital input is active, typically indicating low water levels (e.g., in a pump system). It prevents the system from operating without sufficient fluid, protecting the equipment from damage due to dry running.
 *
 * @param this Pointer to the Controller instance.
 */
//void InputDryRunProtectionMode(Controller* this, uint8_t counter)
//{
//	if(this->ioparams.in_states[counter]==Enable)
//	{
//		switch(this->dryrun.Type)
//		{
//			case DRY_RUN_LEVEL_SWITCH:
//			{
//				if(this->dryrun.AlarmEnableValue==DRY_RUN_ALARM_STOP && this->dryrun.WarningType==DRY_RUN_ALARM_STOP)
//				{		
//					this->system_state=FaultState;
//					this->operation_mode_pre_fault=this->operation_mode;
//					this->operation_mode=Fault_Mode;		
//					this->fault_type=LowLevelWaterFault;
//					this->stop_all_pumps_en=Enable; //stop all pumps		
//					this->dryrun.Alarm_en=Enable;
//					//alarmi çalistir
//				}	
//				else if(this->dryrun.AlarmEnableValue==DRY_RUN_WARNING && this->dryrun.WarningType==DRY_RUN_WARNING)
//				{
//					this->system_state=WarningState;
//					this->warning_type=LowLevelWaterWarning;
//				}
//				break;
//			}
//		}
//	}
//	
//}
/**
 * @brief Monitors flow switch status based on digital input.
 *
 * This function processes the state of a flow switch when the associated digital input is active. It detects the presence or absence of flow (e.g., liquid or gas) in the system, allowing the controller to respond accordingly, such as stopping the system if no flow is detected.
 *
 * @param this Pointer to the Controller instance.
 */
void InputFlowSwitchMode(Controller* this)
{
	return;
}
/**
 * @brief Resets active alarms based on digital input.
 *
 * This function resets all active alarms in the system when the associated digital input is active. It allows the system to return to normal operation after an alarm condition has been addressed, clearing any error states.
 *
 * @param this Pointer to the Controller instance.
 */
void InputAlarmResetMode(Controller* this)
{
	return;
}
/**
 * @brief Sets the controller to Emergency Run Mode based on digital input.
 *
 * This function configures the controller to operate in Emergency Run Mode when the associated digital input is active. In this mode, the system prioritizes critical operation (e.g., continuous running of a pump during a fire) to ensure safety or functionality in emergency situations.
 *
 * @param this Pointer to the Controller instance.
 */
void InputEmergencyRunMode(Controller* this)
{
	return;
}
/**
 * @brief Detects a fault in the pilot pump based on digital input.
 *
 * This function processes a fault condition in a pilot pump (e.g., a backup or auxiliary pump) when the associated digital input is active. It allows the controller to log the fault and take corrective actions, such as switching to another pump or triggering an alarm.
 *
 * @param this Pointer to the Controller instance.
 */
void InputFaultPilotPumpMode(Controller* this)
{
	return;
}
/**
 * @brief Sets the controller to Alternate Setpoint 1 Mode based on digital input.
 *
 * This function configures the controller to operate using Alternate Setpoint 1 when the associated digital input is active. Alternate setpoints allow the system to switch to predefined operational parameters, providing flexibility for different operating conditions.
 *
 * @param this Pointer to the Controller instance.
 */
//void InputAlternateSPMode(Controller* this)
//{
//	if(this->system_setpoint_prev_en==Disable)
//	{
//		this->system_setpoint_prev = this->system_setpoint;
//	}	
//	for(uint8_t i = 0; i < 6; i++)  // 6 adet alternate SP girisine göre kontrol
//	{
//		if(this->ioparams.in_states[DI_ALT_SETPOINT_2 + i] == Enable)
//		{
//			if(this->system_setpoint != this->alternate_sp_values[i])
//			{
//				this->system_setpoint = this->alternate_sp_values[i]; 
//				this->system_setpoint_prev_en=Enable;
//				this->set_configs_en=Enable;
//				break;
//			}
//			
//		}
//	}
//}
