#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameCore::AI::Lists {

// XP2 declaration 0x21c2eb0
::String::Basic GetTooltipString(::Database::IDatabaseQuery1 * query);

} // namespace GameCore::AI::Lists
