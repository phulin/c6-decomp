#pragma once

#include "GameCore/Quests/Logic/ConvertCapitalToReligion.hpp"

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c96810
inline const char * ConvertCapitalToReligion::GetTypeName() const {
    return "QUEST_CONVERT_CAPITAL_TO_RELIGION";
}

} // namespace GameCore::Quests::Logic
