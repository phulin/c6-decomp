#pragma once
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_TriggerTechBoost.h"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_TriggerTechBoost.parts/TriggerTechBoost.inl"
namespace GameCore::Quests::Logic {
inline TriggerTechBoost::~TriggerTechBoost() {
    m_OnTechnologyResearched.Unsubscribe();
    m_OnTechnologyBoosted.Unsubscribe();
}
}
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_QuestData.h"
namespace GameCore::Quests::Logic {
inline void TriggerTechBoost::CancelQuest_Impl(GameCore::Quests::QuestData &) {}
}
