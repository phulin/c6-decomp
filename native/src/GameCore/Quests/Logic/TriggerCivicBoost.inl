#pragma once

#include "GameCore/Quests/Logic/TriggerCivicBoost.hpp"

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c99440
inline const char * TriggerCivicBoost::GetTypeName() const {
    return "QUEST_TRIGGER_CIVIC_BOOST";
}

} // namespace GameCore::Quests::Logic
