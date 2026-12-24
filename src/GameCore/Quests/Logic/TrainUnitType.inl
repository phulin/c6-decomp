#pragma once

#include "GameCore/Quests/Logic/TrainUnitType.hpp"

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c986e0
inline const char * TrainUnitType::GetTypeName() const {
    return "QUEST_TRAIN_UNIT_TYPE";
}

} // namespace GameCore::Quests::Logic
