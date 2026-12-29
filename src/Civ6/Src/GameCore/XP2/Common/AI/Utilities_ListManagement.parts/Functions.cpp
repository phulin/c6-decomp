#include "Reconstruction/inc/GameCore/AI/Lists/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/src/GameCore/AI/Lists/QueryValue.hpp"
#include "au/GameCore/AI/Lists/Functions.cpp.h"

namespace GameCore::AI::Lists {

// Linux XP2 RVA 0x21c2e40
template<>
bool GetQueryVal<bool>(::Database::IDatabaseQuery1* query) {
    return query->GetBool(2);
}

// Linux XP2 RVA 0x21c2e60
template<>
int GetQueryVal<int>(::Database::IDatabaseQuery1* query) {
    return query->GetInt(3);
}

// Linux XP2 RVA 0x21c2e80
template<>
::String::Basic GetQueryVal<::String::Basic>(::Database::IDatabaseQuery1* query) {
    return ::String::Basic(query->GetText(4));
}

// Linux XP2 RVA 0x21c2eb0
::String::Basic GetTooltipString(::Database::IDatabaseQuery1 * query) {
    return String::Basic(query->GetText(8));
}

} // namespace GameCore::AI::Lists
