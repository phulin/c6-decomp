#pragma once

#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_TriggerCivicBoost.h"

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c99440
inline const char * TriggerCivicBoost::GetTypeName() const {
    return "QUEST_TRIGGER_CIVIC_BOOST";
}

} // namespace GameCore::Quests::Logic
