#include "main.h"
#include "stdint.h"
#include "stm32g071xx.h"
#include <stdbool.h>

#define NsenseMeas 				15
#define ADC_VREF 					3.3f // in Volts
#define ADC_MAX_VALUE 		4095.0f
#define ELEM_SWAP(a,b) { register float t=(a);(a)=(b);(b)=t; }

#define BufferSize	250 //byte
#define OutSize	6
#define InSize	5

#define Sensor_Query_Counter_Max 1000// in ms 1 seconds= 1000 

#define DeadBand 0.10f
#define ADC_Fault_Value_Max 100  	//When the ADC pin is out, a pull down resistor is added to minimize the ADC value 
																	//and this value is used to specify the limit.
																	
#define ADC_FAULT_LOW_LIMIT        50      // ~0.04 V alti  -> hata
#define ADC_FAULT_HIGH_LIMIT       4050    // ~3.26 V üstü  -> hata

// Alarm hysteresis
#define TEMP_ALARM_LIMIT_C     60.0f
#define SMOKE_ALARM_LIMIT_V    1.50f

#define ALARM_CONFIRM_CNT          3 			
#define FAULT_CONFIRM_CNT          3
#define RECOVER_CONFIRM_CNT        5   // Debounce: number of consecutive //cycles required for validation


#define RESET_BTN_Read				HAL_GPIO_ReadPin(RESET_BTN_GPIO_Port,RESET_BTN_Pin)
#define IN1_Read							HAL_GPIO_ReadPin(IN1_GPIO_Port,IN1_Pin)
#define IN2_Read							HAL_GPIO_ReadPin(IN2_GPIO_Port,IN2_Pin)
#define IN3_Read							HAL_GPIO_ReadPin(IN3_GPIO_Port,IN3_Pin)
#define IN4_Read							HAL_GPIO_ReadPin(IN4_GPIO_Port,IN4_Pin)
#define IN5_Read							HAL_GPIO_ReadPin(IN5_GPIO_Port,IN5_Pin)

#define LED1_Toggle			HAL_GPIO_TogglePin(LED1_GPIO_Port,LED1_Pin)
#define LED1_ON					HAL_GPIO_WritePin(LED1_GPIO_Port,LED1_Pin,GPIO_PIN_SET)
#define LED1_OFF				HAL_GPIO_WritePin(LED1_GPIO_Port,LED1_Pin,GPIO_PIN_RESET)

#define LED2_Toggle			HAL_GPIO_TogglePin(LED2_GPIO_Port,LED2_Pin)
#define LED2_ON					HAL_GPIO_WritePin(LED2_GPIO_Port,LED2_Pin,GPIO_PIN_SET)
#define LED2_OFF				HAL_GPIO_WritePin(LED2_GPIO_Port,LED2_Pin,GPIO_PIN_RESET)

#define OUT0_Toggle			HAL_GPIO_TogglePin(OUT0_GPIO_Port,OUT0_Pin)
#define OUT0_ON					HAL_GPIO_WritePin(OUT0_GPIO_Port,OUT0_Pin,GPIO_PIN_SET)
#define OUT0_OFF				HAL_GPIO_WritePin(OUT0_GPIO_Port,OUT0_Pin,GPIO_PIN_RESET)

#define OUT1_Toggle			HAL_GPIO_TogglePin(OUT1_GPIO_Port,OUT1_Pin)
#define OUT1_ON 				HAL_GPIO_WritePin(OUT1_GPIO_Port,OUT1_Pin,GPIO_PIN_SET)
#define OUT1_OFF				HAL_GPIO_WritePin(OUT1_GPIO_Port,OUT1_Pin,GPIO_PIN_RESET)

#define OUT2_Toggle			HAL_GPIO_TogglePin(OUT2_GPIO_Port,OUT2_Pin)
#define OUT2_ON					HAL_GPIO_WritePin(OUT2_GPIO_Port,OUT2_Pin,GPIO_PIN_SET)
#define OUT2_OFF				HAL_GPIO_WritePin(OUT2_GPIO_Port,OUT2_Pin,GPIO_PIN_RESET)

#define OUT3_Toggle			HAL_GPIO_TogglePin(OUT3_GPIO_Port,OUT3_Pin)
#define OUT3_ON					HAL_GPIO_WritePin(OUT3_GPIO_Port,OUT3_Pin,GPIO_PIN_SET)
#define OUT3_OFF				HAL_GPIO_WritePin(OUT3_GPIO_Port,OUT3_Pin,GPIO_PIN_RESET)
typedef enum 
{
  InitState,
	ControlState,
	AlarmState,
	FaultState,
}SysState; 


typedef enum 
{
  NoFault, // 0 
	ADCSensorLowLimitFault,   //
	ADCSensorHighLimitFault,  // 
	ADCSensorCommunicationFault,
}FaultType;

typedef enum
{
	NoAlarm,
	AlarmTemperature,
	AlarmSmoke
}AlarmType;

typedef enum 
{
  PinHigh, //0 			//digital input pull-up connection, default state is high
	PinLow	//1
}PinState;

typedef enum 
{
  Disable, //0 
	Enable	 //1
}EnableState;

typedef enum
{
	LED1, 			 //0
	LED2, 			 //1
	OUT0, 			 //2
	OUT1, 			 //3
	OUT2, 			 //4
	OUT3,
}OutSequence;

typedef enum
{
	RESET_BTN, 			 		//0
	IN1, 			 		//1
	IN2, 			 		//2
	IN3, 			 		//3
	IN4, 			 		//4
}InputSequence;

typedef struct
{
	uint8_t in_configs[InSize];
	uint8_t out_configs[InSize];
	uint8_t out_states[OutSize];
	uint8_t in_states[InSize];
	uint8_t digitalinput_control;
	uint8_t digitaloutput_control;

}IO_Parameters;

typedef struct 
{
	uint8_t controller_rx_char;
	uint8_t controller_rx_array[BufferSize];
	uint8_t controller_tx_array[BufferSize];
	uint8_t controller_rx_counter;
	uint8_t controller_communication_status;
	uint16_t controller_query_counter; 
	uint8_t controller_data_resp;
	uint8_t controller_single_querry_en;
	uint8_t controller_send_data_size;
}ControllerCommunicationVariables;


typedef struct 
{
		float ADCSensor1Array[NsenseMeas];
    float ADCSensor2Array[NsenseMeas];
    float FilteredSensor1;      // ham ADC (medyan)
    float FilteredSensor2;
    float Sensor1Voltage;       // Volt
    float Sensor2Voltage;
    float Temperature_C;        // Sensor1 = sicaklik
    float SmokeVoltage;         // Sensor2 = duman (MQ-2 vb.)
		uint8_t temp_fault;
		uint8_t smoke_fault;
		uint8_t temp_alarm;
		uint8_t smoke_alarm;
		uint16_t sensor_query_counter;
		uint8_t sensor_data_resp;
} ADCReadVariables;


typedef enum
{
	TemperatureSensor,   // 0
	SmokeSensor,   // 1 
}ADCSensors;


typedef struct
{
	uint8_t system_state; 
	uint8_t system_sensortype;
	uint8_t adc_count;
	uint8_t alarm_type;
	uint8_t alarm_cnt;
	uint8_t fault_cnt;
	uint8_t recover_cnt;
	uint8_t reset_request;
	uint16_t timer_counter; 
	ADCReadVariables adc;
  ControllerCommunicationVariables ccv;
	IO_Parameters ioparams;
}Controller; 

//// Main Functions ////
void RunStateMachine(Controller* this);
void InControl(Controller* this);
void InFault(Controller* this);
void InAlarm(Controller* this);
//// ADC Functions //// 
void SelecTAdcChannel(uint8_t channel);
void ReadSensor(Controller *this,uint8_t sensorType); 
void GetADCSensorData(Controller* this);
//// Rasperry Communications and Motor Control Functions
void ControlInComingData(Controller* this);
void ControlSendData(Controller* this);
void ResponseMessageToDevice(Controller* this);
//// Input-Output Functions
void SetOutput(uint8_t outputNumber);
void ResetOutput(uint8_t outputNumber);
void ToggleOutput(uint8_t outputNumber);
uint8_t ReadInput(uint8_t inputNumber);
void DigitalInputControl(Controller* this);
void SetOutputWithConfig(Controller *this,uint8_t outputNumber);
void ResetOutputWithConfig(Controller *this,uint8_t outputNumber);

float quick_select(float arr[], int n) ;
void CheckSensorFault(Controller* this, uint8_t sensorType);
void CheckSensorAlarm(Controller* this, uint8_t sensorType);