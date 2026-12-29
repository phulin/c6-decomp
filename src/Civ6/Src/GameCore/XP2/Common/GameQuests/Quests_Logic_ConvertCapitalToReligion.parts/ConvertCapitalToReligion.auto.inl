#pragma once
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_ConvertCapitalToReligion.h"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_ConvertCapitalToReligion.parts/ConvertCapitalToReligion.inl"
namespace GameCore::Quests::Logic {
inline ConvertCapitalToReligion::~ConvertCapitalToReligion() {
    m_OnCityChangesReligionHandle.Unsubscribe();
}
}
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_QuestData.h"
namespace GameCore::Quests::Logic {
inline void ConvertCapitalToReligion::CancelQuest_Impl(GameCore::Quests::QuestData &) {}
}
