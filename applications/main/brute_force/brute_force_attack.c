#include "brute_force_attack.h"
#include "attacks/subghz_brute.h"
#include "attacks/nfc_brute.h"
#include "attacks/lfrfid_brute.h"
#include "attacks/ir_brute.h"

#include <furi.h>
#include <furi_hal.h>
#include <string.h>

struct BruteForceAttack {
    BruteForceAttackType type;
    BruteForceAttackMethod method;
    
    FuriString* target;
    FuriString* dictionary;
    FuriString* mask;
    FuriString* current_key;
    
    uint8_t min_length;
    uint8_t max_length;
    uint32_t current_index;
    uint32_t total_combinations;
    
    bool is_valid;
};

BruteForceAttack* brute_force_attack_alloc() {
    BruteForceAttack* attack = malloc(sizeof(BruteForceAttack));
    
    attack->type = BruteForceAttackTypeSubGhz;
    attack->method = BruteForceAttackMethodSequential;
    
    attack->target = furi_string_alloc();
    attack->dictionary = furi_string_alloc();
    attack->mask = furi_string_alloc();
    attack->current_key = furi_string_alloc();
    
    attack->min_length = 4;
    attack->max_length = 8;
    attack->current_index = 0;
    attack->total_combinations = 0;
    attack->is_valid = false;
    
    return attack;
}

void brute_force_attack_free(BruteForceAttack* attack) {
    furi_assert(attack);
    
    furi_string_free(attack->target);
    furi_string_free(attack->dictionary);
    furi_string_free(attack->mask);
    furi_string_free(attack->current_key);
    
    free(attack);
}

void brute_force_attack_set_type(BruteForceAttack* attack, BruteForceAttackType type) {
    furi_assert(attack);
    attack->type = type;
    attack->is_valid = false;
}

void brute_force_attack_set_method(BruteForceAttack* attack, BruteForceAttackMethod method) {
    furi_assert(attack);
    attack->method = method;
    attack->is_valid = false;
}

void brute_force_attack_set_target(BruteForceAttack* attack, const char* target) {
    furi_assert(attack);
    furi_string_set(attack->target, target);
    attack->is_valid = false;
}

void brute_force_attack_set_dictionary(BruteForceAttack* attack, const char* dictionary) {
    furi_assert(attack);
    furi_string_set(attack->dictionary, dictionary);
    attack->is_valid = false;
}

void brute_force_attack_set_mask(BruteForceAttack* attack, const char* mask) {
    furi_assert(attack);
    furi_string_set(attack->mask, mask);
    attack->is_valid = false;
}

void brute_force_attack_set_min_length(BruteForceAttack* attack, uint8_t min_length) {
    furi_assert(attack);
    attack->min_length = min_length;
    attack->is_valid = false;
}

void brute_force_attack_set_max_length(BruteForceAttack* attack, uint8_t max_length) {
    furi_assert(attack);
    attack->max_length = max_length;
    attack->is_valid = false;
}

bool brute_force_attack_execute(BruteForceAttack* attack) {
    furi_assert(attack);
    
    if(!brute_force_attack_is_valid(attack)) {
        return false;
    }
    
    bool success = false;
    
    switch(attack->type) {
    case BruteForceAttackTypeSubGhz:
        success = subghz_brute_execute(attack);
        break;
    case BruteForceAttackTypeNFC:
        success = nfc_brute_execute(attack);
        break;
    case BruteForceAttackTypeLFRFID:
        success = lfrfid_brute_execute(attack);
        break;
    case BruteForceAttackTypeIR:
        success = ir_brute_execute(attack);
        break;
    default:
        FURI_LOG_E("BruteForce", "Unknown attack type: %d", attack->type);
        break;
    }
    
    attack->current_index++;
    return success;
}

bool brute_force_attack_is_valid(BruteForceAttack* attack) {
    furi_assert(attack);
    
    if(attack->is_valid) {
        return true;
    }
    
    // Validate based on method
    switch(attack->method) {
    case BruteForceAttackMethodSequential:
        attack->is_valid = (attack->min_length > 0 && attack->max_length >= attack->min_length);
        break;
    case BruteForceAttackMethodDictionary:
        attack->is_valid = (furi_string_size(attack->dictionary) > 0);
        break;
    case BruteForceAttackMethodMask:
        attack->is_valid = (furi_string_size(attack->mask) > 0);
        break;
    case BruteForceAttackMethodRollingCode:
        attack->is_valid = (furi_string_size(attack->target) > 0);
        break;
    default:
        attack->is_valid = false;
        break;
    }
    
    return attack->is_valid;
}

const char* brute_force_attack_get_current_key(BruteForceAttack* attack) {
    furi_assert(attack);
    return furi_string_get_cstr(attack->current_key);
}

uint32_t brute_force_attack_get_progress(BruteForceAttack* attack) {
    furi_assert(attack);
    
    if(attack->total_combinations == 0) {
        return 0;
    }
    
    return (attack->current_index * 100) / attack->total_combinations;
}