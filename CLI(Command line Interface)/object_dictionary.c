#include "object_dictionary.h"
#include <string.h>
#include <stdio.h>

const OD_Entry object_dictionary[] = {


/*these are just for testing in case this code is re-written kindly use these - note by the author   
    {"IdentityObject_VendorID", 0x1018, 0x01, 4, 1, false, "", 1.0},
    {"IdentityObject_ProductCode", 0x1018, 0x02, 4, 1, false, "", 1.0},
    {"IdentityObject_RevisionNumber", 0x1018, 0x03, 4, 1, false, "", 1.0},
    {"IdentityObject_SerialNumber", 0x1018, 0x04, 4, 1, false, "", 1.0},
    // --- DS402 Common Objects ---
    {"Controlword",                    0x6040, 0x00, 2, 1, true, NULL , 1.0},
    {"Statusword",                     0x6041, 0x00, 2, 1, true, NULL , 1.0},
    {"ModeOfOperation",                0x6060, 0x00, 1, 1, true, NULL , 1.0},

    // --- Motion Objects ---
    {"TargetVelocity", 0x60FF, 0x00, 4, 1, true, "rpm", 68.266666667},   // scale applied
    {"ActualVelocity", 0x606C, 0x00, 4, 1, true, "rpm", 17894.4}, // scale applied

*/  



    // --- Communication Profile Objects (DS301) ---
    {"DeviceType",                      0x1000, 0x00, 4, 1, false, NULL, 1.0},
    {"ErrorRegister",                   0x1001, 0x00, 1, 1, false, NULL, 1.0},
    {"ManufacturerStatusRegister",      0x1002, 0x00, 4, 1, true,  NULL, 1.0},
    {"PredefinedErrorField_Number",     0x1003, 0x00, 1, 1, false, NULL, 1.0},
    {"PredefinedErrorField_1",          0x1003, 0x01, 4, 1, false, NULL, 1.0},
    {"PredefinedErrorField_2",          0x1003, 0x02, 4, 1, false, NULL, 1.0},
    {"PredefinedErrorField_3",          0x1003, 0x03, 4, 1, false, NULL, 1.0},
    {"PredefinedErrorField_4",          0x1003, 0x04, 4, 1, false, NULL, 1.0},
    {"PredefinedErrorField_5",          0x1003, 0x05, 4, 1, false, NULL, 1.0},
    {"PredefinedErrorField_6",          0x1003, 0x06, 4, 1, false, NULL, 1.0},
    {"PredefinedErrorField_7",          0x1003, 0x07, 4, 1, false, NULL, 1.0},
    {"PredefinedErrorField_8",          0x1003, 0x08, 4, 1, false, NULL, 1.0},

    {"Sync_COB_ID",                     0x1005, 0x00, 4, 1, false, NULL, 1.0},
    {"CommunicationCyclePeriod",        0x1006, 0x00, 4, 1, false, "µs", 1.0},
    {"ManufacturerDeviceName",          0x1008, 0x00, 0, 1, false, NULL, 1.0}, // Visible String
    {"ManufacturerHardwareVersion",     0x1009, 0x00, 0, 1, false, NULL, 1.0}, // Visible String
    {"ManufacturerSoftwareVersion",     0x100A, 0x00, 0, 1, false, NULL, 1.0}, // Visible String

    {"GuardTime",                       0x100C, 0x00, 2, 1, false, "ms", 1.0},
    {"LifeTimeFactor",                  0x100D, 0x00, 1, 1, false, NULL, 1.0},

    {"StoreParameters",                 0x1010, 0x01, 4, 1, false, NULL, 1.0},
    {"RestoreDefaultParameters",        0x1011, 0x01, 4, 1, false, NULL, 1.0},
    {"COB_ID_EMCY",                     0x1014, 0x00, 4, 1, false, NULL, 1.0},
    {"ConsumerHeartbeatTime",           0x1016, 0x01, 2, 1, false, "ms", 1.0},
    {"ProducerHeartbeatTime",           0x1017, 0x00, 2, 1, false, "ms", 1.0},


/////////////////////////
     // --- DS402 Drive Control and Motion Objects ---
    {"Controlword",                     0x6040, 0x00, 2, 1, true,  NULL, 1.0},
    {"Statusword",                      0x6041, 0x00, 2, 1, true,  NULL, 1.0},

    {"ModesOfOperation",                0x6060, 0x00, 1, 1, true,  NULL, 1.0},
    {"ModesOfOperationDisplay",         0x6061, 0x00, 1, 1, true,  NULL, 1.0},

    // Position objects
    {"PositionActualValue",             0x6064, 0x00, 4, 1, true,  "inc", 1.0},
    {"PositionDemandValue",             0x6062, 0x00, 4, 1, true,  "inc", 1.0},
    {"PositionFollowingError",          0x60F4, 0x00, 4, 1, true,  "inc", 1.0},
    {"TargetPosition",                  0x607A, 0x00, 4, 1, true,  "inc", 1.0},

    // Velocity objects
    {"VelocityDemandValue",             0x606B, 0x00, 4, 1, true,  "rpm", 1.0},
    {"VelocityActualValue",             0x606C, 0x00, 4, 1, true,  "rpm", 17894.4},
    {"TargetVelocity",                  0x60FF, 0x00, 4, 1, true,  "rpm", 68.266666667},

    // Torque objects
    {"TargetTorque",                    0x6071, 0x00, 2, 1, true,  "mNm", 1.0},
    {"MaxTorque",                       0x6072, 0x00, 2, 1, false, "mNm", 1.0},
    {"TorqueDemandValue",               0x6074, 0x00, 2, 1, true,  "mNm", 1.0},
    {"MotorRatedTorque",                0x6076, 0x00, 2, 1, false, "mNm", 1.0},
    {"TorqueActualValue",               0x6077, 0x00, 2, 1, true,  "mNm", 1.0},

    // Limits & Motion profile
    {"MaxProfileVelocity",              0x607F, 0x00, 4, 1, false, "rpm", 1.0},
    {"MaxMotorSpeed",                   0x6080, 0x00, 4, 1, false, "rpm", 1.0},
    {"ProfileVelocity",                 0x6081, 0x00, 4, 1, true,  "rpm", 1.0},
    {"ProfileAcceleration",             0x6083, 0x00, 4, 1, true,  "rpm/s", 1.0},
    {"ProfileDeceleration",             0x6084, 0x00, 4, 1, true,  "rpm/s", 1.0},
    {"QuickStopDeceleration",           0x6085, 0x00, 4, 1, true,  "rpm/s", 1.0},
    {"MotionProfileType",               0x6086, 0x00, 2, 1, false, NULL, 1.0},
    {"MaxAcceleration",                 0x60C5, 0x00, 4, 1, false, "rpm/s²", 1.0},

//////////////////////
    // --- Position Loop ---
    {"PositionActualInternal",          0x6063, 0x00, 4, 1, true,  "inc", 1.0},
    {"FollowingErrorWindow",            0x6065, 0x00, 4, 1, false, "inc", 1.0},
    {"PositionWindow",                  0x6067, 0x00, 4, 1, false, "inc", 1.0},
    {"PositionWindowTime",              0x6068, 0x00, 2, 1, false, "ms", 1.0},

    // --- Homing Objects ---
    {"HomingOffset",                    0x607C, 0x00, 4, 1, true,  "inc", 1.0},
    {"HomingMethod",                    0x6098, 0x00, 1, 1, true,  NULL, 1.0},
    {"HomingSpeeds_SwitchSearch",       0x6099, 0x01, 4, 1, true,  "rpm", 1.0},
    {"HomingSpeeds_ZeroSearch",         0x6099, 0x02, 4, 1, true,  "rpm", 1.0},
    {"HomingAcceleration",              0x609A, 0x00, 4, 1, true,  "rpm/s", 1.0},

    // --- Interpolation Objects ---
    {"InterpolationSubmodeSelect",      0x60C0, 0x00, 1, 1, false, NULL, 1.0},
    {"InterpolationDataRecord",         0x60C1, 0x00, 0, 1, false, NULL, 1.0}, // ARRAY
    {"InterpolationTimePeriod",         0x60C2, 0x00, 2, 1, false, "µs", 1.0},
    {"InterpolationSyncDefinition",     0x60C3, 0x00, 1, 1, false, NULL, 1.0},
    {"InterpolationDataConfiguration",  0x60C4, 0x00, 2, 1, false, NULL, 1.0},


    //////////////////////

        // --- Factor Group Objects (DS402) ---
    {"PositionNotationIndex",           0x6089, 0x00, 1, 1, false, NULL, 1.0},
    {"PositionDimensionIndex",          0x608A, 0x00, 1, 1, false, NULL, 1.0},
    {"VelocityNotationIndex",           0x608B, 0x00, 1, 1, false, NULL, 1.0},
    {"VelocityDimensionIndex",          0x608C, 0x00, 1, 1, false, NULL, 1.0},
    {"AccelerationNotationIndex",       0x608D, 0x00, 1, 1, false, NULL, 1.0},
    {"AccelerationDimensionIndex",      0x608E, 0x00, 1, 1, false, NULL, 1.0},
    {"PositionEncoderResolution",       0x608F, 0x00, 4, 1, false, "inc/rev", 1.0},
    {"GearRatio",                       0x6091, 0x00, 8, 1, false, NULL, 1.0},   // numerator/denominator
    {"FeedConstant",                    0x6092, 0x00, 8, 1, false, NULL, 1.0},
    {"PositionFactor",                  0x6093, 0x00, 8, 1, false, NULL, 1.0},
    {"VelocityEncoderFactor",           0x6094, 0x00, 8, 1, false, NULL, 1.0},
    {"AccelerationFactor",              0x6097, 0x00, 8, 1, false, NULL, 1.0},

    // --- Profile Position Mode Extras (DS402) ---
    {"SoftwarePositionLimit_Min",       0x607D, 0x01, 4, 1, false, "inc", 1.0},
    {"SoftwarePositionLimit_Max",       0x607D, 0x02, 4, 1, false, "inc", 1.0},
    {"MaxProfileVelocity",              0x607F, 0x00, 4, 1, false, "rpm", 1.0},
    {"MaxMotorSpeed",                   0x6080, 0x00, 4, 1, false, "rpm", 1.0},
    {"ProfileVelocity",                 0x6081, 0x00, 4, 1, true,  "rpm", 1.0},
    {"ProfileAcceleration",             0x6083, 0x00, 4, 1, true,  "rpm/s", 1.0},
    {"ProfileDeceleration",             0x6084, 0x00, 4, 1, true,  "rpm/s", 1.0},
    {"QuickStopDeceleration",           0x6085, 0x00, 4, 1, true,  "rpm/s", 1.0},
    {"MotionProfileType",               0x6086, 0x00, 2, 1, false, NULL, 1.0},


//////////////////////////////

                // --- Safety & Limits ---
    {"QuickStopOptionCode",             0x605A, 0x00, 2, 1, false, NULL, 1.0},
    {"ShutdownOptionCode",              0x605B, 0x00, 2, 1, false, NULL, 1.0},
    {"DisableOperationOptionCode",      0x605C, 0x00, 2, 1, false, NULL, 1.0},
    {"FaultReactionOptionCode",         0x605E, 0x00, 2, 1, false, NULL, 1.0},

    // --- Position / Homing ---
    {"Homingoffset",                    0x607C, 0x00, 4, 1, true,  "inc", 1.0},
    {"SoftwarePositionLimit_Min",       0x607D, 0x01, 4, 1, false, "inc", 1.0},
    {"SoftwarePositionLimit_Max",       0x607D, 0x02, 4, 1, false, "inc", 1.0},
    {"HomingMethod",                    0x6098, 0x00, 1, 1, true,  NULL, 1.0},
    {"HomingSpeeds_SwitchSearch",       0x6099, 0x01, 4, 1, true,  "rpm", 1.0},
    {"HomingSpeeds_ZeroSearch",         0x6099, 0x02, 4, 1, true,  "rpm", 1.0},
    {"HomingAcceleration",              0x609A, 0x00, 4, 1, true,  "rpm/s", 1.0},



 //////////
 
 



};



const int object_dictionary_size = sizeof(object_dictionary) / sizeof(object_dictionary[0]);

// Lookup by exact name
const OD_Entry* od_lookup_by_name(const char *name) {
    for (int i = 0; i < object_dictionary_size; i++) {
        if (strcasecmp(object_dictionary[i].name, name) == 0) {
            return &object_dictionary[i];
        }
    }
    return NULL;
}

// Lookup by index + subindex
const OD_Entry* od_lookup_by_index(uint16_t index, uint8_t subindex) {
    for (int i = 0; i < object_dictionary_size; i++) {
        if (object_dictionary[i].index == index && object_dictionary[i].subindex == subindex) {
            return &object_dictionary[i];
        }
    }
    return NULL;
}

// Lookup by index only — auto-fill subindex if only one exists
const OD_Entry* od_lookup_auto(uint16_t index) {
    const OD_Entry* found = NULL;
    int count = 0;

    for (int i = 0; i < object_dictionary_size; i++) {
        if (object_dictionary[i].index == index) {
            found = &object_dictionary[i];
            count++;
        }
    }

    // If exactly one subindex exists, return it directly
    if (count == 1) {
        return found;
    }

    // If multiple subindices exist, return NULL (so caller asks user)
    return NULL;
}

// Generic lookup — name or index string
const OD_Entry* od_lookup_flexible(const char *input) {
    // First, try name lookup
    const OD_Entry* entry = od_lookup_by_name(input);
    if (entry) return entry;

    // If name failed, try to parse as hex index
    uint16_t idx = 0;
    uint8_t sub = 0;
    if (sscanf(input, "%hx:%hhx", &idx, &sub) == 2) {
        return od_lookup_by_index(idx, sub);
    }
    else if (sscanf(input, "%hx", &idx) == 1) {
        return od_lookup_auto(idx);
    }

    return NULL;
}



// uint32_t od_convert_to_raw(const OD_Entry *entry, double eng_value) {
//     if (!entry) return 0;
//     if (entry->scale == 0) return (uint32_t)eng_value; // avoid divide by zero
//     return (uint32_t)(eng_value * entry->scale);
// }

uint32_t od_convert_to_raw(const OD_Entry *entry, double eng_value) {
    double scaled = eng_value * entry->scale;
    printf("[DEBUG] Scaling %f * %f = %f\n", eng_value, entry->scale, scaled);
    return (uint32_t)(scaled + 0.5);
}

