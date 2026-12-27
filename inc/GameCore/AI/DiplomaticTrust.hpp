#pragma once

#include "Libraries.hpp"

namespace GameCore::AI {

enum class DiplomaticTrust : int { UNKNOWN_TRUST = -1, INVALID_TRUST = 0, TRUSTED = 1, SOME_TRUST = 2, BARELY_KNOWN = 3, LOW_TRUST = 4, DISTRUSTED = 5, NO_TRUST = 6, };

} // namespace GameCore::AI
