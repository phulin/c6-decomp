#pragma once

#include "GameCore/Quests/Logic/ZoneDistrictType.hpp"

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c9a640
inline const char * ZoneDistrictType::GetTypeName() const {
    return "QUEST_ZONE_DISTRICT_TYPE";
}

} // namespace GameCore::Quests::Logic
