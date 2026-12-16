#ifndef VM_VARIABLE_INFO_H
#define VM_VARIABLE_INFO_H

#include <string.h>
#include <stdint.h>

#define VM_VARIABLE_TYPE_NAME_LEN 64

#define VM_VARIABLE_TYPE_LIST(X) \
    X(UNKNOWN) \
    X(BOOL) \
    X(BYTE) \
    X(WORD) \
    X(DWORD) \
    X(LWORD) \
    X(SINT) \
    X(INT) \
    X(DINT) \
    X(LINT) \
    X(USINT) \
    X(UINT) \
    X(UDINT) \
    X(ULINT) \
    X(REAL) \
    X(LREAL) \
    X(TIME) \
    X(DATE) \
    X(TIME_OF_DAY) \
    X(DATE_AND_TIME) \
    X(STRING)

#define GENERATE_ENUM(ENUM) ENUM,
typedef enum {
    VM_VARIABLE_TYPE_LIST(GENERATE_ENUM)
    VM_VARIABLE_TYPE_COUNT
} vm_variable_info_type_t;

#undef GENERATE_ENUM

#define GENERATE_STRING(STRING) #STRING,
static const char* const VM_VARIABLE_TYPE_NAMES[] = {
    VM_VARIABLE_TYPE_LIST(GENERATE_STRING)
};
#undef GENERATE_STRING

static inline const char* vm_variable_type_to_str(vm_variable_info_type_t var){
    if (var >= 0 && var < VM_VARIABLE_TYPE_COUNT){
        return VM_VARIABLE_TYPE_NAMES[var];
    }
    return "UNKNOWN";
}

static inline vm_variable_info_type_t vm_variable_str_to_type(const char* str){
    if(!str)
        return (vm_variable_info_type_t)0;

    for(int i = 0; i < VM_VARIABLE_TYPE_COUNT; i++){
        if(!strcmp(str, VM_VARIABLE_TYPE_NAMES[i])){
            return (vm_variable_info_type_t)i;
        }
    }
    return (vm_variable_info_type_t)0;
}

typedef struct {
    char name[VM_VARIABLE_TYPE_NAME_LEN];
    uint16_t address;
    uint8_t size;
    vm_variable_info_type_t type;
}vm_variable_info_t;

#endif