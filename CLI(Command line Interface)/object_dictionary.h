#ifndef OBJECT_DICTIONARY_H
#define OBJECT_DICTIONARY_H

#include <stdint.h>
#include <stdbool.h>

typedef struct {
    const char *name;
    uint16_t index;
    uint8_t subindex;
    uint8_t data_size;
    int sub_count;
    bool pdo_mappable;
    const char *unit;
    float scale;        
} OD_Entry;

extern const OD_Entry object_dictionary[];
extern const int object_dictionary_size;

// Lookup functions
const OD_Entry* od_lookup_by_name(const char *name);
const OD_Entry* od_lookup_by_index(uint16_t index, uint8_t subindex);
const OD_Entry* od_lookup_auto(uint16_t index); // auto-fill subindex if single
const OD_Entry* od_lookup_flexible(const char *input); // name or index string

// Automatic subindex = 0
static inline const OD_Entry* od_lookup(uint16_t index) {
    return od_lookup_by_index(index, 0x00);
}


uint32_t od_convert_to_raw(const OD_Entry *entry, double eng_value);


#endif
