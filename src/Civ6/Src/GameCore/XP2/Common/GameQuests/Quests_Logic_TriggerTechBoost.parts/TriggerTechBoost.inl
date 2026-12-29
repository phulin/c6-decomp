#pragma once

#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_TriggerTechBoost.h"

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c99da0
inline const char * TriggerTechBoost::GetTypeName() const {
    return "QUEST_TRIGGER_TECH_BOOST";
}

} // namespace GameCore::Quests::Logic
