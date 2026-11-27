#include "Controller.h"
//#include "FreeRTOS.h"
//#include "task.h"
//#include "semphr.h"

extern ADC_HandleTypeDef hadc1;


void ReadSensor(Controller* this,uint8_t sensorType)
{
		float *buf;
		float filtered,voltage;
    uint8_t i;

    if (sensorType == TemperatureSensor)       buf = this->adc.ADCSensor1Array;
    else if (sensorType == SmokeSensor)  buf = this->adc.ADCSensor2Array;
    else                             return;

    SelecTAdcChannel(sensorType);

    for (i = 0; i < NsenseMeas; i++)
    {
        HAL_ADC_Start(&hadc1);

        if (HAL_ADC_PollForConversion(&hadc1, 10) != HAL_OK)
        {
            HAL_ADC_Stop(&hadc1);
            return;                         // hatali okumada eski deger korunur
        }

        buf[i] = (float)HAL_ADC_GetValue(&hadc1);
        HAL_ADC_Stop(&hadc1);
    }

    filtered = quick_select(buf, NsenseMeas);
    voltage  = (filtered * ADC_VREF) / ADC_MAX_VALUE;

    if (sensorType == TemperatureSensor)
    {
        this->adc.FilteredSensor1 = filtered;
        this->adc.Sensor1Voltage  = voltage;
        this->adc.Temperature_C   = voltage * 100.0f;   // LM35: 10 mV/°C
    }
    else
    {
        this->adc.FilteredSensor2 = filtered;
        this->adc.Sensor2Voltage  = voltage;
        this->adc.SmokeVoltage    = voltage;            // MQ-2 çikis gerilimi
    }
}	



void CheckSensorFault(Controller* this, uint8_t sensorType)
{
		switch (sensorType)
    {
        case TemperatureSensor:
						if(this->adc.FilteredSensor1 < ADC_FAULT_LOW_LIMIT)
						{
							this->adc.temp_fault=ADCSensorLowLimitFault;
						}
						else if(this->adc.FilteredSensor1 > ADC_FAULT_HIGH_LIMIT)
						{
							this->adc.temp_fault=ADCSensorHighLimitFault;
						}
						else
						{
							this->adc.temp_fault=NoFault;
						}
            break;
        case SmokeSensor:
            if(this->adc.FilteredSensor2 < ADC_FAULT_LOW_LIMIT)
						{
							this->adc.smoke_fault=ADCSensorLowLimitFault;
						}
						else if(this->adc.FilteredSensor2 > ADC_FAULT_HIGH_LIMIT)
						{
							this->adc.smoke_fault=ADCSensorHighLimitFault;
						}
						else
						{
							this->adc.smoke_fault=NoFault;
						}
            break;
        default:
            this->adc.temp_fault=NoFault;
						this->adc.smoke_fault=NoFault;
    }
}

void CheckSensorAlarm(Controller* this, uint8_t sensorType)
{
    switch (sensorType)
    {
        case TemperatureSensor:
            if (this->adc.Temperature_C >= TEMP_ALARM_LIMIT_C)
            {
                this->adc.temp_alarm = AlarmTemperature;
            }
            else
            {
                this->adc.temp_alarm = NoAlarm;
            }
            break;

        case SmokeSensor:
            if (this->adc.SmokeVoltage >= SMOKE_ALARM_LIMIT_V)
            {
                this->adc.smoke_alarm = AlarmSmoke;
            }
            else
            {
                this->adc.smoke_alarm = NoAlarm;
            }
            break;

        default:
            break;
    }
}
void SelecTAdcChannel(uint8_t channel)
{
		ADC_ChannelConfTypeDef sConfig = {0};
   
    switch (channel)
    {
        case TemperatureSensor:
            sConfig.Channel = ADC_CHANNEL_0;
            break;
        case SmokeSensor:
            sConfig.Channel = ADC_CHANNEL_1;
            break;
        default:
            return;
    }
    sConfig.Rank         = ADC_REGULAR_RANK_1;
    sConfig.SamplingTime = ADC_SAMPLETIME_79CYCLES_5;
    if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
    {
        Error_Handler();
    }
}
float quick_select(float arr[], int n) 
{
    int low, high ;
    int median;
    int middle, ll, hh;

    low = 0 ; high = n-1 ; median = (low + high) / 2;
    for (;;) {
        if (high <= low) /* One element only */
            return arr[median] ;

        if (high == low + 1) {  /* Two elements only */
            if (arr[low] > arr[high])
                ELEM_SWAP(arr[low], arr[high]) ;
            return arr[median] ;
        }

    /* Find median of low, middle and high items; swap into position low */
    middle = (low + high) / 2;
    if (arr[middle] > arr[high])    ELEM_SWAP(arr[middle], arr[high]) ;
    if (arr[low] > arr[high])       ELEM_SWAP(arr[low], arr[high]) ;
    if (arr[middle] > arr[low])     ELEM_SWAP(arr[middle], arr[low]) ;

    /* Swap low item (now in position middle) into position (low+1) */
    ELEM_SWAP(arr[middle], arr[low+1]) ;

    /* Nibble from each end towards middle, swapping items when stuck */
    ll = low + 1;
    hh = high;
    for (;;) {
        do ll++; while (arr[low] > arr[ll]) ;
        do hh--; while (arr[hh]  > arr[low]) ;

        if (hh < ll)
        break;

        ELEM_SWAP(arr[ll], arr[hh]) ;
    }

    /* Swap middle item (in position low) back into correct position */
    ELEM_SWAP(arr[low], arr[hh]) ;

    /* Re-set active partition */
    if (hh <= median)
        low = ll;
        if (hh >= median)
        high = hh - 1;
    }
    return median;
    //return arr[median];
}



