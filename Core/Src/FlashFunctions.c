#include "Controller.h"
//#include "FreeRTOS.h"
//#include "task.h"
//#include "semphr.h"
uint32_t GetPage(uint32_t Addr);

void InitFabSetups(Controller* this)
{
		uint8_t loop_cnt;
//		this->FabSetups[ConfigurateEnable_FL]=Disable;
//		this->FabSetups[Operation_Mode_FL]=Constant_Pressure;
//		this->FabSetups[system_controltype_FL]=GridControl;
//		this->FabSetups[system_application_FL]=Hydrophore;
//		this->FabSetups[system_setpoint_FL]=8;
//		this->FabSetups[pump_count_FL]=NumOfPump;
//		this->FabSetups[Sensor1_en_FL]=Disable;
//		this->FabSetups[Sensor2_en_FL]=Disable;
//		this->FabSetups[Sensor3_en_FL]=Disable;
//		this->FabSetups[Sensor1OpType_FL]=AI_DischargePressure;
//		this->FabSetups[Sensor2OpType_FL]=AI_InletPressure;
//		this->FabSetups[Sensor3OpType_FL]=AI_NotUsed;
//		this->FabSetups[AI0_SignalType_FL]=AI_4_20_mA;
//		this->FabSetups[AI1_SignalType_FL]=AI_4_20_mA;
//		this->FabSetups[AI2_SignalType_FL]=AI_4_20_mA;
//		this->FabSetups[Sensor1CalibHighValue_FL]=80;  	//will be divided by 10
//		this->FabSetups[Sensor1CalibLowValue_FL]=0;		 	//will be divided by 10
//		this->FabSetups[Sensor2CalibHighValue_FL]=80;		//will be divided by 10
//		this->FabSetups[Sensor2CalibLowValue_FL]=0;
//		this->FabSetups[Sensor3CalibHighValue_FL]=80;
//		this->FabSetups[Sensor3CalibLowValue_FL]=0;		
//		this->FabSetups[Sensor1CalibHighVolt_FL]=33;
//		this->FabSetups[Sensor1CalibLowVolt_FL]=0;
//		this->FabSetups[Sensor2CalibHighVolt_FL]=33;
//		this->FabSetups[Sensor2CalibLowVolt_FL]=0;
//		this->FabSetups[Sensor3CalibHighVolt_FL]=33;
//		this->FabSetups[Sensor3CalibLowVolt_FL]=0;			//will be divided by 10
//		this->FabSetups[Pump1Controller_FL]=InverterControl;
//		this->FabSetups[Pump2Controller_FL]=GridControl;
//		this->FabSetups[Pump3Controller_FL]=GridControl;
//		this->FabSetups[Pump4Controller_FL]=GridControl;
//		this->FabSetups[Pump5Controller_FL]=GridControl;
//		this->FabSetups[Pump6Controller_FL]=GridControl;		
//		for(loop_cnt=0;loop_cnt<InSize;loop_cnt++) 
//		{
//			this->FabSetups[DI0_FL+loop_cnt]=DI_DISABLE;
//		}	
//		for(loop_cnt=0;loop_cnt<OutSize;loop_cnt++) 
//		{
//			this->FabSetups[DI0_FL+loop_cnt]=DI_DISABLE;
//		}	
//		for(loop_cnt=0;loop_cnt<6;loop_cnt++)
//		{
//			this->FabSetups[alternate_sp2_val_FL+loop_cnt]=0;
//		}
//		this->FabSetups[system_setpoint_prev_FL]=8;
}

void LoadFabSetup(Controller* this)
{
	FLASH_EraseInitTypeDef EraseInitStruct = {0};
//	uint32_t FirstPage = 0, NbOfPages = 1;
//	uint32_t Address = 0, PageError = 0;
//	__IO uint32_t data64 = 0; // ?? 64bit	
//	uint64_t temp_data = 0;
//	uint8_t k,loop_cnt;
//	int EraseCounter = 0x00;
//	unsigned short int Data = 0;
//	unsigned int NbrOfPage = 0x00;
//	//volatile FLASH_Status FLASHStatus = FLASHStatus;
//	//HAL_StatusTypeDef FLASH_Status = FLASH_COMPLETE;;
//	HAL_StatusTypeDef status = HAL_ERROR;
//	
//	//__HAL_FLASH_SET_LATENCY
//	unsigned char cnt=0;
//	__HAL_FLASH_SET_LATENCY(FLASH_LATENCY_1);
//	Address=FLASH_USER_START_ADDR;
//	Data = *(volatile uint64_t *)Address;
//	HAL_FLASH_Unlock();
//	if(Data==0xFFFF || this->write_data2flash==1)
//	{
//		InitFabSetups(this);
//		HAL_FLASH_Unlock(); 
//		Address=FLASH_USER_START_ADDR;

//		FirstPage = GetPage(FLASH_USER_START_ADDR);
//		NbOfPages = GetPage(FLASH_USER_END_ADDR) - FirstPage + 1;
//		EraseInitStruct.TypeErase   = FLASH_TYPEERASE_PAGES;
//		EraseInitStruct.Page        = FirstPage;
//		EraseInitStruct.NbPages     = NbOfPages;		
//		if (HAL_FLASHEx_Erase(&EraseInitStruct, &PageError) != HAL_OK) 
//		{
//			HAL_FLASH_Lock();
//			return;
//		}

//		for (uint8_t i = 0; i < NumberOfConfig; i++) 
//		{
//			temp_data = (uint64_t)this->FabSetups[i] & 0xFFFF;
//			if (HAL_FLASH_Program(FLASH_TYPEPROGRAM_DOUBLEWORD, Address, temp_data) != HAL_OK) 
//			{
//				HAL_FLASH_Lock();
//				return;
//			}
//			Address += 8;				
//		}	
//		HAL_FLASH_Lock(); 
//		
//		
//		
//		
////		HAL_FLASHEx_Erase(&EraseInitStruct, &PageError);

////		
////		
////		for (cnt=0;cnt<NumberOfConfig;cnt++)
////		{
////			//Address=FLASH_USER_START_ADDR+cnt*8;
////			HAL_FLASH_Program(FLASH_TYPEPROGRAM_DOUBLEWORD, Address, this->FabSetups[cnt]);
////			Address += 8;
////		}
////		HAL_FLASH_Lock(); 
//	}
//	
//	for(cnt=0;cnt<NumberOfConfig;cnt++)
//	{
//		Address=FLASH_USER_START_ADDR+cnt*8;

//		this->FabSetups[cnt]=*(volatile uint16_t *)Address;
//	}	
//	this->conf_enable=this->FabSetups[ConfigurateEnable_FL];
//	this->operation_mode=this->FabSetups[Operation_Mode_FL];
//	this->system_controltype=this->FabSetups[system_controltype_FL];
//	this->system_application=this->FabSetups[system_application_FL];
//	this->system_setpoint=this->FabSetups[system_setpoint_FL];
//	this->pmpc.pump_count=this->FabSetups[pump_count_FL];
//	this->adc.Sensor1_en=this->FabSetups[Sensor1_en_FL];
//	this->adc.Sensor2_en=this->FabSetups[Sensor2_en_FL];
//	this->adc.Sensor3_en=this->FabSetups[Sensor3_en_FL];
//	this->adc.Sensor1OpType=this->FabSetups[Sensor1OpType_FL];
//	this->adc.Sensor2OpType=this->FabSetups[Sensor2OpType_FL];
//	this->adc.Sensor3OpType=this->FabSetups[Sensor3OpType_FL];
//	this->adc.AI0_signaltype=this->FabSetups[AI0_SignalType_FL];
//	this->adc.AI1_signaltype=this->FabSetups[AI1_SignalType_FL];
//	this->adc.AI2_signaltype=this->FabSetups[AI2_SignalType_FL];
//	this->adc.Sensor1CalibHighValue=((float)this->FabSetups[Sensor1CalibHighValue_FL])/10.0f;
//	this->adc.Sensor1CalibLowValue=((float)this->FabSetups[Sensor1CalibLowValue_FL])/10.0f;
//	this->adc.Sensor2CalibHighValue=((float)this->FabSetups[Sensor2CalibHighValue_FL])/10.0f;
//	this->adc.Sensor2CalibLowValue=((float)this->FabSetups[Sensor2CalibLowValue_FL])/10.0f;
//	this->adc.Sensor3CalibHighValue=((float)this->FabSetups[Sensor3CalibHighValue_FL])/10.0f;
//	this->adc.Sensor3CalibLowValue=((float)this->FabSetups[Sensor3CalibLowValue_FL])/10.0f;
//	this->adc.Sensor1CalibHighVolt=((float)this->FabSetups[Sensor1CalibHighVolt_FL])/10.0f;
//	this->adc.Sensor1CalibLowVolt=((float)this->FabSetups[Sensor1CalibLowVolt_FL])/10.0f;
//	this->adc.Sensor2CalibHighVolt=((float)this->FabSetups[Sensor2CalibHighVolt_FL])/10.0f;
//	this->adc.Sensor2CalibLowVolt=((float)this->FabSetups[Sensor2CalibLowVolt_FL])/10.0f;
//	this->adc.Sensor3CalibHighVolt=((float)this->FabSetups[Sensor3CalibHighVolt_FL])/10.0f;
//	this->adc.Sensor3CalibLowVolt=((float)this->FabSetups[Sensor3CalibLowVolt_FL])/10.0f;
//	this->pmpc.pump1_controller=this->FabSetups[Pump1Controller_FL];
//	this->pmpc.pump2_controller=this->FabSetups[Pump2Controller_FL];
//	this->pmpc.pump3_controller=this->FabSetups[Pump3Controller_FL];
//	this->pmpc.pump4_controller=this->FabSetups[Pump4Controller_FL];
//	this->pmpc.pump5_controller=this->FabSetups[Pump5Controller_FL];
//	this->pmpc.pump6_controller=this->FabSetups[Pump6Controller_FL];	
//	for(loop_cnt=0;loop_cnt<InSize;loop_cnt++) 
//  {
//		this->ioparams.in_configs[loop_cnt]= this->FabSetups[DI0_FL+loop_cnt] ;
//	}	
//	for(loop_cnt=0;loop_cnt<OutSize;loop_cnt++) 
//  {
//		this->ioparams.out_configs[loop_cnt]=this->FabSetups[DO0_FL+loop_cnt] ;
//	}	
//	for(loop_cnt=0;loop_cnt<6;loop_cnt++)
//	{
//		this->alternate_sp_values[loop_cnt]=this->FabSetups[alternate_sp2_val_FL+loop_cnt];
//	}
//	this->system_setpoint_prev=this->FabSetups[system_setpoint_prev_FL];
}

void SetConfigs(Controller*this)
{
	FLASH_EraseInitTypeDef EraseInitStruct = {0};
//	uint32_t FirstPage = 0, NbOfPages = 1;
//	uint32_t Address = 0, PageError = 0;
//	__IO uint32_t data64 = 0; // ?? 64bit
//	
//	
//	if ((FLASH_USER_START_ADDR % 8) != 0)
//	{
//    // Hata: Adres 8 bayt hizali degil
//    return;
//	}
//	// Dizi boyutu kontrolü
//	if (NumberOfConfig > sizeof(this->FabSetups) / sizeof(this->FabSetups[0])) 
//	{
//		// Hata: Dizi sinirlari asildi
//		return;
//	}
//	uint64_t temp_data = 0;
//	unsigned char cnt=0;


//	uint8_t k,loop_cnt=0;
//	
//	this->FabSetups[ConfigurateEnable_FL]=this->conf_enable;
//	this->FabSetups[Operation_Mode_FL]=this->operation_mode;
//	this->FabSetups[system_controltype_FL]=this->system_controltype;
//	this->FabSetups[system_application_FL]=this->system_application;
//	this->FabSetups[system_setpoint_FL]=this->system_setpoint;
//	this->FabSetups[pump_count_FL]=this->pmpc.pump_count;
//	this->FabSetups[Sensor1_en_FL]=this->adc.Sensor1_en;
//	this->FabSetups[Sensor2_en_FL]=this->adc.Sensor2_en;
//	this->FabSetups[Sensor3_en_FL]=this->adc.Sensor3_en;
//	this->FabSetups[Sensor1OpType_FL]=this->adc.Sensor1OpType;
//	this->FabSetups[Sensor2OpType_FL]=this->adc.Sensor2OpType;
//	this->FabSetups[Sensor3OpType_FL]=this->adc.Sensor3OpType;
//	this->FabSetups[AI0_SignalType_FL]=this->adc.AI0_signaltype;
//	this->FabSetups[AI1_SignalType_FL]=this->adc.AI1_signaltype;
//	this->FabSetups[AI2_SignalType_FL]=this->adc.AI2_signaltype;
//	this->FabSetups[Sensor1CalibHighValue_FL]=(uint16_t)(this->adc.Sensor1CalibHighValue*10.0f);
//	this->FabSetups[Sensor1CalibLowValue_FL]=(uint16_t)(this->adc.Sensor1CalibLowValue*10.0f);
//	this->FabSetups[Sensor2CalibHighValue_FL]=(uint16_t)(this->adc.Sensor2CalibHighValue*10.0f);
//	this->FabSetups[Sensor2CalibLowValue_FL]=(uint16_t)(this->adc.Sensor2CalibLowValue*10.0f);
//	this->FabSetups[Sensor3CalibHighValue_FL]=(uint16_t)(this->adc.Sensor3CalibHighValue*10.0f);
//	this->FabSetups[Sensor3CalibLowValue_FL]=(uint16_t)(this->adc.Sensor3CalibLowValue*10.0f);	
//	this->FabSetups[Sensor1CalibHighVolt_FL]=(uint16_t)(this->adc.Sensor1CalibHighVolt*10.0f);
//	this->FabSetups[Sensor1CalibLowVolt_FL]=(uint16_t)(this->adc.Sensor1CalibLowVolt*10.0f);
//	this->FabSetups[Sensor2CalibHighVolt_FL]=(uint16_t)(this->adc.Sensor2CalibHighVolt*10.0f);
//	this->FabSetups[Sensor2CalibLowVolt_FL]=(uint16_t)(this->adc.Sensor2CalibLowVolt*10.0f);
//	this->FabSetups[Sensor3CalibHighVolt_FL]=(uint16_t)(this->adc.Sensor3CalibHighVolt*10.0f);
//	this->FabSetups[Sensor3CalibLowVolt_FL]=(uint16_t)(this->adc.Sensor3CalibLowVolt*10.0f);	
//	this->FabSetups[Pump1Controller_FL]=this->pmpc.pump1_controller;
//	this->FabSetups[Pump2Controller_FL]=this->pmpc.pump2_controller;
//	this->FabSetups[Pump3Controller_FL]=this->pmpc.pump3_controller;
//	this->FabSetups[Pump4Controller_FL]=this->pmpc.pump4_controller;
//	this->FabSetups[Pump5Controller_FL]=this->pmpc.pump5_controller;
//	this->FabSetups[Pump6Controller_FL]=this->pmpc.pump6_controller;
//	for(loop_cnt=0;loop_cnt<InSize;loop_cnt++) 
//	{
//	   this->FabSetups[DI0_FL+loop_cnt]=this->ioparams.in_configs[loop_cnt];
//	}	
//	for(loop_cnt=0;loop_cnt<OutSize;loop_cnt++) 
//  {
//	   this->FabSetups[DO0_FL+loop_cnt]=this->ioparams.out_configs[loop_cnt];
//	}	
//	for(loop_cnt=0;loop_cnt<=6;loop_cnt++)
//	{
//		this->FabSetups[alternate_sp2_val_FL+loop_cnt]=this->alternate_sp_values[loop_cnt];
//	}
//	this->FabSetups[system_setpoint_prev_FL]=this->system_setpoint_prev;
//	
//	HAL_FLASH_Unlock(); 
//	Address=FLASH_USER_START_ADDR;

//	FirstPage = GetPage(FLASH_USER_START_ADDR);
//	NbOfPages = GetPage(FLASH_USER_END_ADDR) - FirstPage + 1;
//	EraseInitStruct.TypeErase   = FLASH_TYPEERASE_PAGES;
//	EraseInitStruct.Page        = FirstPage;
//	EraseInitStruct.NbPages     = NbOfPages;
//	HAL_FLASHEx_Erase(&EraseInitStruct, &PageError);

////	if (HAL_FLASHEx_Erase(&EraseInitStruct, &PageError) != HAL_OK) 
////	{
//////			printf("Erase failed! PageError: %lu\n", PageError);
////			HAL_FLASH_Lock();
////			return;
////	}

//	for (uint8_t i = 0; i < NumberOfConfig; i++) 
//	{
//		temp_data = (uint64_t)this->FabSetups[i] & 0xFFFF;
//		if (HAL_FLASH_Program(FLASH_TYPEPROGRAM_DOUBLEWORD, Address, temp_data) != HAL_OK) 
//		{
//			HAL_FLASH_Lock();
//			return;
//		}
//		Address += 8;				
//	}	
//	HAL_FLASH_Lock(); 

}
uint32_t GetPage(uint32_t Addr)
{
  return (Addr - FLASH_BASE) / FLASH_PAGE_SIZE;;
}
