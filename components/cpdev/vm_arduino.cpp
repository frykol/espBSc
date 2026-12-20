#include "vm_arduino.h"

//TODO: Make better version of logging, return logs to caller to show on HMI
#include "esp_log.h"
#include "freertos/idf_additions.h"
#include "freertos/projdefs.h"
#include "vm/vm.h"
#include "vm_variable.h"
#include "vm_variable_info.h"
#include <array>
#include <tuple>
#define TAG "VM_ARDUINO"

#include "inttypes.h"
#include "esp_timer.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#ifdef USE_SD_XCP

#include <string.h>
#include <stdlib.h>

size_t wchar2char (char *s, const wchar_t *pwcs, size_t n)
{
  int count = 0;
  
  if (n != 0) {
    do {
      if ((*s++ = (char) *pwcs++) == 0)
	break;
      count++;
    } while (--n != 0);
  }
  
  return count;
}
#endif

// ARDUINO TO IDF
uint32_t millis(){
	return (uint32_t)(esp_timer_get_time() / 1000UL);
}

int VMArduino::VMP_LoadProgramAndData(const char* file, int datasize)
{
#ifdef USE_SD_XCP
	long len;

	//SdFat SD;

	//if (!SD.begin()) {
	//	Serial.println("SD init failed!");
	//	while (1);
	//}
	//Serial.println("SD init ok.");

	// open binary file
    //char cfile[32];
    //wchar2char ( cfile, file, sizeof(cfile) );

    Serial.print("Loading: ");
    Serial.println(file);

	File fileXCP = SD.open(file, FILE_READ);

	// if the file opened okay
	if (!fileXCP)
		return -1;

	//check size of the code
	len = fileXCP.size();
	if (len == -1) return -2;

	// allocate memory for the code
	pgmCode = (WM_BYTE*)malloc(len);
	if (!pgmCode) return -3;

	// read the code into the allocated memory
	fileXCP.read(pgmCode, len);

	fileXCP.close();

	// first release data memory if it has been previously allocated
	if (pgmData) free(pgmData);

	// if data size parameter is 0, use default data memory size
	if (!datasize) datasize = DEFAULT_DATA_SIZE;

	// allocate data memory and clear it
	pgmData = (WM_BYTE*)malloc(datasize);
	if (!pgmData) return -4;
	memset(pgmData, 0, datasize);

	// set initial status of the machine
	wStatus1 = WMSTAT_COLDRESTART;

	// clear cycle counter
	nCycles = 0;

	return 0;	// success
#else
	//Serial.println("SD not available !");
	ESP_LOGE(TAG, "SD not avalible !");
	return -1;

#endif
}

int VMArduino::VMP_LoadProgramFromArray(const unsigned char* code, int datasize)
{
	if (datasize > sizeof(pgmDataDefault))
		return -4;

  	pgmCode = (WM_BYTE*) code;
  
	pgmData = pgmDataDefault;

	// set initial status of the machine
	wStatus1 = WMSTAT_COLDRESTART;

	// clear cycle counter
	nCycles = 0;

	// Serial.println("Code set to array");
	ESP_LOGI(TAG, "Code set to array");

	return 0;	// success
}

void VMArduino::VMP_Debug(WM_BYTE err, WM_WORD aux)
{
//   Serial.print("Runtime error ");
//   Serial.print(err, aux);  
//   Serial.print(" near ");
//   Serial.println(wProgramCounter);  

	ESP_LOGE(TAG, "Runtime error");
	ESP_LOGE(TAG, "%u, %u", err, aux);  
	ESP_LOGE(TAG, " near ");
	ESP_LOGE(TAG, "%" PRIu16, wProgramCounter);  

	bRunMode = 0;
}

void VMArduino::VMP_PreCycle(void)
{
	cStartTime = millis();
	if(xSemaphoreTake(pii_mutex, 0) == pdTRUE){
		for(auto& var: PII){
			VMVariable& vm = get<0>(var);
			WM_BYTE *data = get<1>(var).data();
			WM_SetData(&vm, data);
		}

		PII.clear();
		xSemaphoreGive(pii_mutex);
	}
}

void VMArduino::VariablesReadOnce(){
	if(xSemaphoreTake(pio_mutex, 0) == pdTRUE){
		for(int i = 0; i < PIO.size(); i++){
			VMVariable& var = get<0>(PIO[i]);
			WM_BYTE *buf = get<1>(PIO[i]).data();

			WM_GetData(&var, buf);
		}
		xSemaphoreGive(pio_mutex);
	}
}

void VMArduino::VMP_PostCycle(void)
{
	WM_LWORD stopTime, cycleEnd;

	VariablesReadOnce();

	if (task_cycle == 0)
		return;

	stopTime = millis();

	cycleEnd = cStartTime + task_cycle;

	if (stopTime > cycleEnd)
	{
		wStatus1 |= WMSTAT_CYCLEOVERRUN;
		return;
	}
	else
		wStatus1 &= ~WMSTAT_CYCLEOVERRUN;


	if (cycleEnd - stopTime > 0)
		vTaskDelay(pdMS_TO_TICKS((WM_LWORD)(cycleEnd - stopTime)));
}

void VMArduino::VMP_PreProgram(void)
{
	// initialize random number generator
	srand( millis() );
	return;
}

void VMArduino::VMP_PreNextCommand(void)
{
	//Serial.println(wProgramCounter);
}

void VMArduino::VMP_ReadRTC(WM_DATE_AND_TIME *dt)
{

/*
	dt->date.date.year = ltime->tm_year + 1900;
	dt->date.date.day = ltime->tm_mday;
	dt->date.date.month = ltime->tm_mon+1;
	dt->tod.tod.hour = ltime->tm_hour;
	dt->tod.tod.min = ltime->tm_min;
	dt->tod.tod.sec = ltime->tm_sec;
	dt->tod.tod.csec = 0;
*/

	return;
}


WM_TIME VMArduino::VMP_CurrentTime()
{
	return (WM_TIME)millis();
}

WM_REAL VMArduino::VMP_GetRandom()
{
	int l = rand();
	WM_REAL r = ((WM_REAL)l) / RAND_MAX;
	return r;
}

int VMArduino::WM_GetData(VMVariable* var, WM_BYTE* buf)
{
	if (!var)
		return 0;

	return WM_GetData(var->GetAddress(), (WM_BYTE)var->GetSize(), buf);
}

WM_BYTE VMArduino::WM_GetDataByte(VMVariable* var)
{
	WM_BYTE result;

	if (!var)
		return 0;

	if (WM_GetData(var, &result) == var->GetSize())
		return result; 

	// Serial.println("Cannot get BYTE value");	
	ESP_LOGE(TAG, "Cannot get BYTE value");

	return 0xFF;
}

int VMArduino::WM_SetData(VMVariable* var, WM_BYTE* buf)
{
	if (!var)
		return 0;

	return WM_SetData(var->GetAddress(), (WM_BYTE)var->GetSize(), buf);
}

int VMArduino::WM_SetDataByte(VMVariable* var, WM_BYTE value)
{
	if (!var)
		return 0;

	return WM_SetData(var, &value); 
}

void VMArduino::WM_InitProcessImage(vm_variable_info_t* variables, int variable_count){
	PII.reserve(variable_count);

	PIO.reserve(variable_count);
	
	for(int i = 0; i < variable_count; i++){
		VMVariable var("SYS", variables[i].address, variables[i].size);
		std::tuple<VMVariable, std::array<WM_BYTE, 8>> t(var, {});
		PIO.push_back(t);
	}

	pii_mutex = xSemaphoreCreateMutex();
	pio_mutex = xSemaphoreCreateMutex();
}

int VMArduino::WM_SetDataQueue(WM_ADDRESS var_address, WM_BYTE size, WM_BYTE *buf){
	if (!buf)
		return 0;
	if(size > 8)
		return 0;
	if(xSemaphoreTake(pii_mutex, pdMS_TO_TICKS(20)) == pdTRUE){

		for(auto& variable : PII){
			if(get<0>(variable).GetAddress() == var_address){
				//Data Set
				memcpy(get<1>(variable).data(), buf, size);
				xSemaphoreGive(pii_mutex);
				return 1;
			} 
		}
		VMVariable var("SYS", var_address, size);

		std::tuple<VMVariable, std::array<WM_BYTE, 8>> t(var, {});

		memcpy(get<1>(t).data(), buf, size);

		PII.push_back(t);
		xSemaphoreGive(pii_mutex);
		return 1;
	}
	return 0;
}

int VMArduino::WM_GetDataQueue(WM_ADDRESS var_address, WM_BYTE size, WM_BYTE *buf){
	if(!buf)
		return 0;
	if(size > 8)
		return 0;
	if(xSemaphoreTake(pio_mutex, pdMS_TO_TICKS(20)) == pdTRUE){
		for(auto& variable : PIO){
			if(get<0>(variable).GetAddress() == var_address){
				//Data Set
				memcpy(buf, get<1>(variable).data(), size);
				xSemaphoreGive(pio_mutex);
				return 1;
			} 
		}
		xSemaphoreGive(pio_mutex);
	}
	return 0;
}