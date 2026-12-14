#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI::Lists {

// XP2 declaration 0x21c2e40
bool GetQueryVal(Database::IDatabaseQuery1 * query, xp2::Specialization<"bool">);
// XP2 declaration 0x21c2e60
int GetQueryVal(Database::IDatabaseQuery1 * query, xp2::Specialization<"int">);
// XP2 declaration 0x21c2e80
String::Basic GetQueryVal(Database::IDatabaseQuery1 * query, xp2::Specialization<"String::BasicT<String::BasicStringAlloc, ASCII> ">);
// XP2 declaration 0x21c2eb0
String::Basic GetTooltipString(Database::IDatabaseQuery1 * query);
} // namespace xp2::GameCore::AI::Lists
