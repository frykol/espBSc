#ifndef VM_VARIABLE_H
#define VM_VARIABLE_H

///#define DCP_SUPPORT
//#define USE_SDIFFS

#include "vm/vmtaskclass.h"
#include <sys/_types.h>
#include "vm_variable_info.h"

#define DCP_SUPPORT

#ifdef DCP_SUPPORT
#include "tinyxml2.h"
#endif

#ifdef USE_SDIFFS
#include <SPIFFS.h>
#endif

class VMVariable
{
public:
	VMVariable(const char* name, WM_ADDRESS address, WM_BYTE size);
	WM_ADDRESS GetAddress();
    WM_BYTE GetSize();

private:
    const char* var_name;   
    WM_ADDRESS var_address; 
    WM_BYTE var_size;
};

class VMDCP
{
public:
    //int Load(const char* file);
    int LoadArray(const char* buf, unsigned int buf_len);
    //-------- TO BE FIXED ---------
    //int Load(File file);
    VMVariable* InitVariable(const char* name);

    //Returns number of variables for c allocation
    int GetVariablesCount();

    //Returns 0 if not variable has been successfully retrieved
    //Returns -1 if all variables has been returned
    //Returns -2 if var_info is null 
    //Returns -3 if DCP_SUPPORT is not defined
    int8_t GenerateNextVariable(vm_variable_info_t* var_info);

private:
    unsigned char* dcpData;   
#ifdef DCP_SUPPORT
    tinyxml2::XMLDocument xmlDocument; 
    tinyxml2::XMLElement * xmlVar = nullptr;
    tinyxml2::XMLElement * xmlIteratorVal = nullptr;
#endif        
};


#endif
