#pragma once

#include "XP2/Types.hpp"

namespace GameCore::AI::Lists {

template<class T>
T GetQueryVal(Database::IDatabaseQuery1* query);

// XP2 declaration 0x21c2e40
template<> bool GetQueryVal<bool>(Database::IDatabaseQuery1* query);

// XP2 declaration 0x21c2e60
template<> int GetQueryVal<int>(Database::IDatabaseQuery1* query);

// XP2 declaration 0x21c2e80
template<> String::Basic GetQueryVal<String::Basic>(Database::IDatabaseQuery1* query);

// XP2 declaration 0x21c2eb0
String::Basic GetTooltipString(Database::IDatabaseQuery1 * query);
} // namespace GameCore::AI::Lists
