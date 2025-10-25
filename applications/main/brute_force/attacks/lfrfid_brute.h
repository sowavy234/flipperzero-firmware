#pragma once

#include <furi.h>
#include "../brute_force_attack.h"

bool lfrfid_brute_execute(BruteForceAttack* attack);
bool lfrfid_brute_validate_target(const char* target);
bool lfrfid_brute_send_key(const char* key);