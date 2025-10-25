#pragma once

#include <furi.h>

typedef enum {
    BruteForceAttackTypeSubGhz,
    BruteForceAttackTypeNFC,
    BruteForceAttackTypeLFRFID,
    BruteForceAttackTypeIR,
} BruteForceAttackType;

typedef enum {
    BruteForceAttackMethodSequential,
    BruteForceAttackMethodDictionary,
    BruteForceAttackMethodMask,
    BruteForceAttackMethodRollingCode,
} BruteForceAttackMethod;

typedef struct BruteForceAttack BruteForceAttack;

BruteForceAttack* brute_force_attack_alloc();
void brute_force_attack_free(BruteForceAttack* attack);

void brute_force_attack_set_type(BruteForceAttack* attack, BruteForceAttackType type);
void brute_force_attack_set_method(BruteForceAttack* attack, BruteForceAttackMethod method);
void brute_force_attack_set_target(BruteForceAttack* attack, const char* target);
void brute_force_attack_set_dictionary(BruteForceAttack* attack, const char* dictionary);
void brute_force_attack_set_mask(BruteForceAttack* attack, const char* mask);
void brute_force_attack_set_min_length(BruteForceAttack* attack, uint8_t min_length);
void brute_force_attack_set_max_length(BruteForceAttack* attack, uint8_t max_length);

bool brute_force_attack_execute(BruteForceAttack* attack);
bool brute_force_attack_is_valid(BruteForceAttack* attack);

const char* brute_force_attack_get_current_key(BruteForceAttack* attack);
uint32_t brute_force_attack_get_progress(BruteForceAttack* attack);