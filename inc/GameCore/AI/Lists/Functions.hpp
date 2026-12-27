#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "String/Basic.hpp"

namespace GameCore::AI::Lists {

// XP2 declaration 0x21c2eb0
::String::Basic GetTooltipString(::Database::IDatabaseQuery1 * query);

} // namespace GameCore::AI::Lists
