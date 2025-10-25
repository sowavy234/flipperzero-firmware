#pragma once

#include <furi.h>
#include "../brute_force_attack.h"

bool ir_brute_execute(BruteForceAttack* attack);
bool ir_brute_validate_target(const char* target);
bool ir_brute_send_key(const char* key);