#pragma once

#include "GameCore/Quests/Logic/TriggerTechBoost.hpp"

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c99da0
inline const char * TriggerTechBoost::GetTypeName() const {
    return "QUEST_TRIGGER_TECH_BOOST";
}

} // namespace GameCore::Quests::Logic
