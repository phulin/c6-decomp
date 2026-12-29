#pragma once

#include "CivTech/Libs/String/Common/String_Basic.h"

namespace Database { class IDatabaseQuery1; }

namespace GameCore::AI::Lists {

template<class T>
T GetQueryVal(::Database::IDatabaseQuery1* query);

template<> bool GetQueryVal<bool>(::Database::IDatabaseQuery1* query);
template<> int GetQueryVal<int>(::Database::IDatabaseQuery1* query);
template<> ::String::Basic GetQueryVal<::String::Basic>(::Database::IDatabaseQuery1* query);

} // namespace GameCore::AI::Lists
