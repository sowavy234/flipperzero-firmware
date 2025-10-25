#pragma once

#include <furi.h>
#include "../brute_force_attack.h"

bool nfc_brute_execute(BruteForceAttack* attack);
bool nfc_brute_validate_target(const char* target);
bool nfc_brute_send_key(const char* key);