#pragma once

#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_TrainUnitType.h"

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c986e0
inline const char * TrainUnitType::GetTypeName() const {
    return "QUEST_TRAIN_UNIT_TYPE";
}

} // namespace GameCore::Quests::Logic
