#include "Controller.h"

/**
 * @brief Controls the digital output based on the assigned function.
 *
 * This function processes the digital output function assigned to the controller and calls the appropriate output handling function.
 * It uses a switch-case structure to map the digital output function to the corresponding output control function.
 *
 * @param this Pointer to the Controller instance.
 *
 * @note The `output_function` member of the Controller struct should be set to a valid DigitalOutputFunction value prior to calling this function.
 */
void DigitalOutputControl(Controller* this)
{
	uint8_t loop_cnt=0;	
	if(this->pmpc.out_set_enable==Enable || this->pmpc.out_reset_enable==Enable)
	{	
		for(loop_cnt=0;loop_cnt<OutSize;loop_cnt++)
		{
			switch (this->ioparams.out_configs[loop_cnt])
			{
				case DO_DISABLE:
				{
					break;
				}
				case DO_SYSTEM_OP:
				{
					break;
				}	
				case DO_SYSTEM_ALARM:	
				{
//					if(this->system_state==FaultState)
//					{
//						 SetOutput(loop_cnt);    
//					}
//					else 
//					{
//						 ResetOutput(loop_cnt);  
//					}	
					break;
				}
				case DO_SYSTEM_WARNING:
				{
//					if(this->system_state==WarningState)
//					{
//						 ToggleOutput(loop_cnt);    
//					}		
					break;
				}
				case DO_SYSTEM_READY:
				{
//				 if(this->system_state==InitState && this->pmpc.NumOfActivePump==0)
//				 {
//						 ToggleOutput(loop_cnt);
//				 }					 
					break;
				}	
				case DO_LOW_WATER_LEVEL:
				{
					if(this->dryrun.Alarm_en==Enable)
					{
						SetOutput(loop_cnt);
					}
					else if(this->dryrun.Alarm_en==Disable)
					{
						ResetOutput(loop_cnt);
					}
					break;
				}
				case DO_MIN_PRESSURE:
				{	
					break;
				}
				case DO_MAX_PRESSURE:
				{	
					break;
				}
				case DO_EMERGENCY_OPERATION:
				{
					break;
				}
				case DO_LIMITED_OPERATION:
				{
					break;
				}
				case DO_PILOT_PUMP_MODE:
				{
					break;
				}
				case DO_PRESSURE_RELIEF_VALVE:
				{
					break;
				}
				case DO_PUMP_OUT_OF_RANGE:
				{
					break;
				}
				case DO_GRID_PUMP1_RUNNING:
				{	
					if(this->pmpc.grid_relaystatus[0]==Disable && this->pmpc.controller_pin_state==Grid &&this->pmpc.pump_enable_pin==1)  //pump_enable_pin==1 was decided, because parameters start with init value (0)
					{		
						SetOutput(loop_cnt);
					}				 
					else if(this->pmpc.grid_relaystatus[0]==Enable && this->pmpc.controller_pin_state==Grid&& this->pmpc.pump_disable_pin==1) //pump_enable_pin==1 was decided, because parameters start with init value (0)
					{			
						ResetOutput(loop_cnt);
					}
					break;
				}
				case DO_GRID_PUMP2_RUNNING:
				{
					if(this->pmpc.grid_relaystatus[1]==Disable && this->pmpc.controller_pin_state==Grid&& this->pmpc.pump_enable_pin==2)
					{		
						SetOutput(loop_cnt);
					}				
					else if(this->pmpc.grid_relaystatus[1]==Enable && this->pmpc.controller_pin_state==Grid&& this->pmpc.pump_disable_pin==2)
					{			
						ResetOutput(loop_cnt);
					}
					break;
				}
				case DO_GRID_PUMP3_RUNNING:
				{
					if(this->pmpc.grid_relaystatus[2]==Disable && this->pmpc.controller_pin_state==Grid&& this->pmpc.pump_enable_pin==3)
					{		
						SetOutput(loop_cnt);
					}				
					else if(this->pmpc.grid_relaystatus[2]==Enable && this->pmpc.controller_pin_state==Grid&& this->pmpc.pump_disable_pin==3)
					{			
						ResetOutput(loop_cnt);
					}
					break;
				}
				case DO_GRID_PUMP4_RUNNING:
				{
					if(this->pmpc.grid_relaystatus[3]==Disable && this->pmpc.controller_pin_state==Grid&& this->pmpc.pump_enable_pin==4)
					{		
						SetOutput(loop_cnt);
					}				
					else if(this->pmpc.grid_relaystatus[3]==Enable && this->pmpc.controller_pin_state==Grid&& this->pmpc.pump_disable_pin==4)
					{			
						ResetOutput(loop_cnt);
					}
					break;
				}
				case DO_GRID_PUMP5_RUNNING:	
				{
					if(this->pmpc.grid_relaystatus[4]==Disable && this->pmpc.controller_pin_state==Grid&& this->pmpc.pump_enable_pin==5)
					{		
						SetOutput(loop_cnt);
					}				
					else if(this->pmpc.grid_relaystatus[4]==Enable && this->pmpc.controller_pin_state==Grid&& this->pmpc.pump_disable_pin==5)
					{			
						ResetOutput(loop_cnt);
					}
					break;
				}
				case DO_GRID_PUMP6_RUNNING:
				{
					 if(this->pmpc.grid_relaystatus[5]==Disable && this->pmpc.controller_pin_state==Grid&& this->pmpc.pump_enable_pin==6)
					 {
						 SetOutput(loop_cnt);
					 }				
					 else if(this->pmpc.grid_relaystatus[5]==Enable && this->pmpc.controller_pin_state==Grid&& this->pmpc.pump_disable_pin==6)
					 {
						 ResetOutput(loop_cnt);
					 }
					break;
				 }
				case DO_INV_PUMP1_RUNNING:
				{
					if(this->system_controltype==SingleInverterOthersGridControl)
					{
						if(this->pmpc.inverter_relaystatus[0]==Disable && this->pmpc.controller_pin_state==Inverter&& this->pmpc.pump_enable_pin==1)  //pump_enable_pin==1 was decided, because parameters start with init value (0)
						{		
							SetOutput(loop_cnt);
//							InverterSetBits(this,1);
//							ABBSetSpeed(this,1);
						}				
						else if(this->pmpc.inverter_relaystatus[0]==Enable && this->pmpc.controller_pin_state==Inverter&& this->pmpc.pump_disable_pin==1) //pump_enable_pin==1 was decided, because parameters start with init value (0)
						{			
							ResetOutput(loop_cnt);
//							InverterSetBits(this,1);
						}
					}
					else if(this->system_controltype==InverterControl)
					{
					
					}
					
					break;
				}
				case DO_INV_PUMP2_RUNNING:
				{
					if(this->system_controltype==SingleInverterOthersGridControl)
					{
						if(this->pmpc.inverter_relaystatus[1]==Disable && this->pmpc.controller_pin_state==Inverter&& this->pmpc.pump_enable_pin==2)  //pump_enable_pin==1 was decided, because parameters start with init value (0)
						{		
							SetOutput(loop_cnt);
//							InverterSetBits(this,1);
							
						}				
						else if(this->pmpc.inverter_relaystatus[1]==Enable && this->pmpc.controller_pin_state==Inverter&& this->pmpc.pump_disable_pin==2) //pump_enable_pin==1 was decided, because parameters start with init value (0)
						{			
							ResetOutput(loop_cnt);
//							InverterSetBits(this,1);
						}
					}
					else if(this->system_controltype==InverterControl)
					{
					
					}
					
					break;
				}
				case DO_INV_PUMP3_RUNNING:
				{
					if(this->system_controltype==SingleInverterOthersGridControl)
					{
						if(this->pmpc.inverter_relaystatus[2]==Disable && this->pmpc.controller_pin_state==Inverter&& this->pmpc.pump_enable_pin==3)  //pump_enable_pin==1 was decided, because parameters start with init value (0)
						{		
							SetOutput(loop_cnt);
//							InverterSetBits(this,1);
							
						}				
						else if(this->pmpc.inverter_relaystatus[2]==Enable && this->pmpc.controller_pin_state==Inverter&& this->pmpc.pump_disable_pin==3) //pump_enable_pin==1 was decided, because parameters start with init value (0)
						{			
							ResetOutput(loop_cnt);
//							InverterSetBits(this,1);
						}
					}
					else if(this->system_controltype==InverterControl)
					{
					
					}
					
					break;
				}
				case DO_INV_PUMP4_RUNNING:
				{
					if(this->system_controltype==SingleInverterOthersGridControl)
					{
						if(this->pmpc.inverter_relaystatus[3]==Disable && this->pmpc.controller_pin_state==Inverter&& this->pmpc.pump_enable_pin==4)  //pump_enable_pin==1 was decided, because parameters start with init value (0)
						{		
							SetOutput(loop_cnt);
//							InverterSetBits(this,1);
							
						}				
						else if(this->pmpc.inverter_relaystatus[3]==Enable && this->pmpc.controller_pin_state==Inverter&& this->pmpc.pump_disable_pin==4) //pump_enable_pin==1 was decided, because parameters start with init value (0)
						{			
							ResetOutput(loop_cnt);
//							InverterSetBits(this,1);
						}
					}
					else if(this->system_controltype==InverterControl)
					{
					
					}
					
					break;
				}
				case DO_INV_PUMP5_RUNNING:
				{
					if(this->system_controltype==SingleInverterOthersGridControl)
					{
						if(this->pmpc.inverter_relaystatus[4]==Disable && this->pmpc.controller_pin_state==Inverter&& this->pmpc.pump_enable_pin==5)  //pump_enable_pin==1 was decided, because parameters start with init value (0)
						{		
							SetOutput(loop_cnt);
//							InverterSetBits(this,1);
							
						}				
						else if(this->pmpc.inverter_relaystatus[4]==Enable && this->pmpc.controller_pin_state==Inverter&& this->pmpc.pump_disable_pin==5) //pump_enable_pin==1 was decided, because parameters start with init value (0)
						{			
							ResetOutput(loop_cnt);
//							InverterSetBits(this,1);
						}
					}
					else if(this->system_controltype==InverterControl)
					{
					
					}
					
					break;
				}
				case DO_INV_PUMP6_RUNNING:
				{
					if(this->system_controltype==SingleInverterOthersGridControl)
					{
						if(this->pmpc.inverter_relaystatus[5]==Disable && this->pmpc.controller_pin_state==Inverter&& this->pmpc.pump_enable_pin==6)  //pump_enable_pin==1 was decided, because parameters start with init value (0)
						{		
							SetOutput(loop_cnt);
//							InverterSetBits(this,1);
							
						}				
						else if(this->pmpc.inverter_relaystatus[5]==Enable && this->pmpc.controller_pin_state==Inverter&& this->pmpc.pump_disable_pin==6) //pump_enable_pin==1 was decided, because parameters start with init value (0)
						{			
							ResetOutput(loop_cnt);
//							InverterSetBits(this,1);
						}
					}
					else if(this->system_controltype==InverterControl)
					{
					
					}
					
					break;
				}
				case DO_PUMP1_ALARM:
				{
					break;
				}
				case DO_PUMP2_ALARM:
				{
					break;
				}
				case DO_PUMP3_ALARM:
				{
					break;
				}
				case DO_PUMP4_ALARM:
				{
					break;
				}	
				case DO_PUMP5_ALARM:
				{	
					break;
				}
				case DO_PUMP6_ALARM:
				{	
					break;		
				}
			}
		}
		this->pmpc.out_set_enable=Disable;
		this->pmpc.out_reset_enable=Disable;
		this->pmpc.pump_enable_pin=Disable;
		this->pmpc.pump_disable_pin=Disable;
		this->pmpc.controller_pin_state=None;
	}
}

