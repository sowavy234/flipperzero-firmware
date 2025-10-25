#pragma once

#include <furi.h>
#include "../brute_force_attack.h"

bool subghz_brute_execute(BruteForceAttack* attack);
bool subghz_brute_validate_target(const char* target);
bool subghz_brute_send_key(const char* key, uint32_t frequency);