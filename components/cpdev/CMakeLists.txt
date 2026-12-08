idf_component_register(
    SRCS "vm_arduino.cpp" "vm_variable.cpp" "vm/vm.cpp" "vm/vmfunc/vm_data_access.cpp"
    INCLUDE_DIRS "."
    REQUIRES esp_timer tinyxml2
)