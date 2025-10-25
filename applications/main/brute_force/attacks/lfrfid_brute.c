#include "lfrfid_brute.h"
#include "../brute_force_attack.h"

#include <furi.h>
#include <furi_hal.h>
#include <lib/lfrfid/lfrfid.h>

bool lfrfid_brute_execute(BruteForceAttack* attack) {
    furi_assert(attack);
    
    // Generate next key based on method
    switch(attack->method) {
    case BruteForceAttackMethodSequential:
        lfrfid_brute_generate_sequential_key(attack);
        break;
    case BruteForceAttackMethodDictionary:
        lfrfid_brute_generate_dictionary_key(attack);
        break;
    case BruteForceAttackMethodMask:
        lfrfid_brute_generate_mask_key(attack);
        break;
    case BruteForceAttackMethodRollingCode:
        lfrfid_brute_generate_rolling_code_key(attack);
        break;
    default:
        return false;
    }
    
    // Send the key
    const char* key = furi_string_get_cstr(attack->current_key);
    return lfrfid_brute_send_key(key);
}

bool lfrfid_brute_validate_target(const char* target) {
    if(!target || strlen(target) == 0) {
        return false;
    }
    
    // Basic validation - could be enhanced
    return true;
}

bool lfrfid_brute_send_key(const char* key) {
    // This is a simplified implementation
    // In a real implementation, you would use the LFRFID protocol stack
    
    FURI_LOG_I("LfrfidBrute", "Sending LFRFID key: %s", key);
    
    // Simulate transmission
    furi_delay_ms(75);
    
    // For educational purposes, we'll simulate success randomly
    // In reality, you would check for actual response
    return (furi_get_tick() % 150) == 0;
}

static void lfrfid_brute_generate_sequential_key(BruteForceAttack* attack) {
    // Generate sequential hex keys
    char key[32];
    snprintf(key, sizeof(key), "%08X", (unsigned int)attack->current_index);
    
    furi_string_set(attack->current_key, key);
}

static void lfrfid_brute_generate_dictionary_key(BruteForceAttack* attack) {
    // Generate keys from dictionary
    const char* dict = furi_string_get_cstr(attack->dictionary);
    const char* start = dict;
    
    // Find the nth word in dictionary
    for(uint32_t i = 0; i < attack->current_index; i++) {
        while(*start && *start != '\n') start++;
        if(*start == '\n') start++;
    }
    
    const char* end = start;
    while(*end && *end != '\n') end++;
    
    size_t len = end - start;
    if(len > 0) {
        char key[32];
        strncpy(key, start, min(len, sizeof(key) - 1));
        key[min(len, sizeof(key) - 1)] = '\0';
        furi_string_set(attack->current_key, key);
    }
}

static void lfrfid_brute_generate_mask_key(BruteForceAttack* attack) {
    // Generate keys based on mask
    const char* mask = furi_string_get_cstr(attack->mask);
    char key[32];
    int key_pos = 0;
    
    for(int i = 0; mask[i] && key_pos < sizeof(key) - 1; i++) {
        if(mask[i] == '?') {
            // Replace ? with current index digit
            key[key_pos++] = '0' + (attack->current_index % 10);
        } else {
            key[key_pos++] = mask[i];
        }
    }
    key[key_pos] = '\0';
    
    furi_string_set(attack->current_key, key);
}

static void lfrfid_brute_generate_rolling_code_key(BruteForceAttack* attack) {
    // Generate rolling code keys
    const char* target = furi_string_get_cstr(attack->target);
    char key[32];
    
    // Simple rolling code implementation
    uint32_t rolling_code = attack->current_index;
    snprintf(key, sizeof(key), "%s%08X", target, (unsigned int)rolling_code);
    
    furi_string_set(attack->current_key, key);
}