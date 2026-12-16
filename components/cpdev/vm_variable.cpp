#include "vm_variable.h"


//TODO: Make better version of logging, return logs to caller to show on HMI
#include "esp_log.h"
#include "tinyxml2.h"
#include "vm_variable_info.h"
#include <cstdio>
#include <sys/_types.h>
#include <string.h>
#define TAG "VM_VARIABLE"

//#include <SD.h>

#ifdef DCP_SUPPORT
using namespace tinyxml2;
#endif

// Omit now, add back if sd card is supported

// int VMDCP::Load(const char* file)
// {

// #ifdef DCP_SUPPORT
//     /*
// 	if (!SD.begin()) {
// 		Serial.println("SD init failed!");
// 		while (1);
// 	}
// 	Serial.println("SD init ok.");
//     */

// 	// open DCP file
//     Serial.print("Loading: ");
//     Serial.println(file);

// 	File fileDCP = SD.open(file, FILE_READ);

// 	if (!fileDCP)
//     {
//         Serial.println("Cannot read DCP !");  
// 		return -1;
//     }

// 	//check size of the code
// 	long len = fileDCP.size();
// 	if (len == -1)
//     {
//         Serial.println("Cannot determine DCP size !");  
// 		return -2;
//     }

// 	// allocate memory for the code
// 	dcpData = (unsigned char*)malloc(len+1);
// 	if (!dcpData)
//     {
//         Serial.println("Cannot allocate DCP data !");  
// 		return -3;
//     }

// 	// read the code into the allocated memory
// 	fileDCP.read(dcpData, len);
//     dcpData[len] = 0;

// 	fileDCP.close();

//     if(xmlDocument.Parse((const char*)dcpData)!= XML_SUCCESS)
//     {
//         Serial.println("Bad DCP file !");  
//         return -4;
//     };

//     // get root element (<CPDEV>)
//     xmlVar = xmlDocument.FirstChildElement("CPDEV")->FirstChildElement("TARGET")->FirstChildElement("GLOBAL")->FirstChildElement("VAR");

//     if (!xmlVar)
//     {
//         Serial.println("DCP file not valid !");  
//         return -5;
//     }

// #endif

//     return 0;
 
// }

// -----------  TO BE FIXED ///

// int VMDCP::Load(File fileDCP)
// {

// #ifdef DCP_SUPPORT
//     /*
// 	if (!SD.begin()) {
// 		Serial.println("SD init failed!");
// 		while (1);
// 	}
// 	Serial.println("SD init ok.");
//     */

// 	if (!fileDCP)
//     {
//         Serial.println("Cannot read DCP !");  
// 		return -1;
//     }

// 	// open DCP file
//     Serial.print("Loading: ");
//     Serial.println(fileDCP.name());

// 	//check size of the code
// 	long len = fileDCP.size();
// 	if (len == -1)
//     {
//         Serial.println("Cannot determine DCP size !");  
// 		return -2;
//     }

// 	// allocate memory for the code
// 	dcpData = (unsigned char*)malloc(len+1);
// 	if (!dcpData)
//     {
//         Serial.println("Cannot allocate DCP data !");  
// 		return -3;
//     }

// 	// read the code into the allocated memory
// 	fileDCP.read(dcpData, len);
//     dcpData[len] = 0;

// 	//fileDCP.close();

//     if(xmlDocument.Parse((const char*)dcpData)!= XML_SUCCESS)
//     {
//         Serial.println("Bad DCP file !");  
//         return -4;
//     };

//     // get root element (<CPDEV>)
//     xmlVar = xmlDocument.FirstChildElement("CPDEV")->FirstChildElement("TARGET")->FirstChildElement("GLOBAL")->FirstChildElement("VAR");

//     if (!xmlVar)
//     {
//         Serial.println("DCP file not valid !");  
//         return -5;
//     }

// #endif

//     return 0;
 
// }


//TODO: Check memory safety
int VMDCP::LoadArray(const char* buf, unsigned int buf_len){

#ifdef DCP_SUPPORT
    if(buf == NULL)
        return -1;

    dcpData = (unsigned char*)malloc(buf_len+1);
	if (!dcpData)
    {
        ESP_LOGE(TAG, "Cannot allocate DCP data !");  
		return -2;
    }

    memcpy(dcpData, buf, buf_len);

    dcpData[buf_len] = 0;

    if(xmlDocument.Parse((const char*)dcpData)!= XML_SUCCESS)
    {
        ESP_LOGE(TAG, "Bad DCP file !");  
        return -3;
    };

    // get root element (<CPDEV>)
    xmlVar = xmlDocument.FirstChildElement("CPDEV")->FirstChildElement("TARGET")->FirstChildElement("GLOBAL")->FirstChildElement("VAR");
    xmlIteratorVal = xmlVar;
    if (!xmlVar)
    {
        ESP_LOGE(TAG, "DCP file not valid !");  
        return -4;
    }

#endif
    return 0;
}

VMVariable* VMDCP::InitVariable(const char* name)
{

#ifdef DCP_SUPPORT
    XMLElement* xv = xmlVar; 

    while(xv != NULL)
    {
        const char* vn;
        vn = xv->Attribute("LName");

        if (vn && !strcmp(name, vn))
        {
            unsigned int address;
            const char* saddr;
            saddr = xv->Attribute("Addr");
            sscanf(saddr, "%x", &address);

            int size;
            xv->QueryIntAttribute("Size",&size);
            VMVariable* var = new VMVariable(name, address, size);
            // Serial.print(name);
            // Serial.print(" found at ");  
            // Serial.println(var->GetAddress(), HEX);  
            ESP_LOGI(TAG, "%s found at 0x%04X", name, var->GetAddress());
            return var;
        }
        xv = xv->NextSiblingElement("VAR");
    }
#endif

    // Serial.print(name);
    // Serial.println(" not found !");  
    ESP_LOGE(TAG, "%s not found", name);
    return NULL;

}

int VMDCP::GetVariablesCount(){
    #ifdef DCP_SUPPORT
    if (!xmlVar)
        return -1;
    
    XMLElement* xv = xmlVar;
    int numberOfVariables = 0;
    while(xv){
        numberOfVariables++;
        xv = xv->NextSiblingElement("VAR");
    }

    return numberOfVariables;
    #endif

    return -1;
}

int8_t VMDCP::GenerateNextVariable(vm_variable_info_t* var_info){
    #ifdef DCP_SUPPORT
    if(!var_info){
        return -2;
    }
    if(!xmlIteratorVal){
        return -1;
    }

    unsigned int address;
    const char* saddr;
    saddr = xmlIteratorVal->Attribute("Addr");
    sscanf(saddr, "%x", &address);

    int size;
    xmlIteratorVal->QueryIntAttribute("Size", &size);

    const char* name = nullptr;
    xmlIteratorVal->QueryStringAttribute("LName", &name);

    const char* type_str = nullptr;
    xmlIteratorVal->QueryStringAttribute("Type", &type_str);

    vm_variable_info_type_t type = vm_variable_str_to_type(type_str); 

    if(!name){
        sprintf(var_info->name, "ERROR");
    }
    else if(strlen(name) >= VM_VARIABLE_TYPE_NAME_LEN){
        sprintf(var_info->name, "TOO_LARGE");
    }
    else{
        sprintf(var_info->name, "%s", name);
    }

    var_info->address = address;
    var_info->size = size;
    var_info->type = type;

    xmlIteratorVal = xmlIteratorVal->NextSiblingElement("VAR");

    return 0; 
    #endif

    return -3;
}

VMVariable::VMVariable(const char* name, WM_ADDRESS address, WM_BYTE size)
{
    var_name = name;
    var_address = address;
    var_size = size;
}

WM_ADDRESS VMVariable::GetAddress()
{
    return var_address;
}

WM_BYTE VMVariable::GetSize()
{
    return var_size;
}