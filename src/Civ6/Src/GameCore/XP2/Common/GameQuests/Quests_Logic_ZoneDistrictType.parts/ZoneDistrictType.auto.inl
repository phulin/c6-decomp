#pragma once
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_ZoneDistrictType.h"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_ZoneDistrictType.parts/ZoneDistrictType.inl"
namespace GameCore::Quests::Logic {
inline ZoneDistrictType::~ZoneDistrictType() {
    m_OnDistrictConstructed.Unsubscribe();
}
}
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_QuestData.h"
namespace GameCore::Quests::Logic {
inline void ZoneDistrictType::CancelQuest_Impl(GameCore::Quests::QuestData &) {}
}
