#pragma once

#include "XP2/Types.hpp"

namespace GameCore::AI::Lists {

template<class T>
T GetQueryVal(Database::IDatabaseQuery1* query);

template<> bool GetQueryVal<bool>(Database::IDatabaseQuery1* query);

template<> int GetQueryVal<int>(Database::IDatabaseQuery1* query);

template<> String::Basic GetQueryVal<String::Basic>(Database::IDatabaseQuery1* query);

String::Basic GetTooltipString(Database::IDatabaseQuery1 * query);
} // namespace GameCore::AI::Lists
