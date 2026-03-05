// sdo_abort.c
#include "sdo_abort.h"
#include <stdio.h>
#include <stdint.h>

typedef struct {
    uint32_t code;
    const char *description;
    const char *category;
    const char *suggested_action;
} SDO_Abort_Info;

static const SDO_Abort_Info sdo_abort_table[] = {
    {0x06010000, "Unsupported access to this object", "Object dictionary error", "Verify index/subindex"},
    {0x06010001, "Attempted read access to a write-only object", "Object dictionary error", "Verify access rights"},
    {0x06010002, "Attempted write access to a read-only object", "Object dictionary error", "Verify access rights"},
    {0x06020000, "Object does not exist in Object Dictionary", "Object dictionary error", "Verify with the documentation"},
    {0x06040041, "Object cannot be mapped to a PDO", "Object not mappable", "The object you are trying to map is not mappable"},
    {0x06040042, "Size and number of mapped objects exceed permissible PDO length", "Size error", "Check the size of the mapped object"},
    {0x06040043, "General parameter incompatibility", "Parameter error", "Verify parameters"},
    {0x06070010, "Data type incompatible, length of service parameter is incompatible", "Object dictionary error", "Verify data type"},
    {0x06090011, "Subindex does not exist", "Object dictionary error", "Check the sub-index"},
    {0x06090030, "Outside value range for the parameter (only for write access)", "Range error", "Please check the value range"},
    {0x06090031, "Parameter value too high", "Range error", "Reduce the parameter value"},
    {0x06090032, "Parameter value too low", "Range error", "Increase the parameter value"},
    {0x08000020, "Data cannot be transmitted or saved", "Device internal error", "Reset device if persistent"},
    {0x08000022, "Data cannot be transmitted or saved because of device status", "Device internal error", "Reset device if persistent"},
    {0xFF030000, "OS command buffer full", "System error", "Retry later"},
    
};


#define SDO_ABORT_TABLE_SIZE (sizeof(sdo_abort_table) / sizeof(sdo_abort_table[0]))

void print_sdo_abort(uint32_t abort_code) {
    const char *desc = "Unknown SDO abort code";
    const char *category = "Unknown category";
    const char *action = "No suggestion";

    for (size_t i = 0; i < SDO_ABORT_TABLE_SIZE; i++) {
        if (sdo_abort_table[i].code == abort_code) {
            desc = sdo_abort_table[i].description;
            category = sdo_abort_table[i].category;
            action = sdo_abort_table[i].suggested_action;
            break;
        }
    }

    printf("SDO Abort: 0x%08X\nDescription: %s\nCategory: %s\nSuggested action: %s\n",
           abort_code, desc, category, action);
}
