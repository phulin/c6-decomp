#pragma once

#include "Libraries.hpp"

namespace GameCore::Rules {

enum class EspionageResultTypes : int { NO_ESPIONAGE_RESULT = -1, ESPIONAGE_KILLED = 0, ESPIONAGE_CAPTURED = 1, ESPIONAGE_FAIL_MUST_ESCAPE = 2, ESPIONAGE_FAIL_UNDETECTED = 3, ESPIONAGE_SUCCESS_MUST_ESCAPE = 4, ESPIONAGE_SUCCESS_UNDETECTED = 5, NUM_ESPIONAGE_RESULTS = 6, };

} // namespace GameCore::Rules
