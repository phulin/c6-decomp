#pragma once
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_TriggerCivicBoost.h"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_TriggerCivicBoost.parts/TriggerCivicBoost.inl"
namespace GameCore::Quests::Logic {
inline TriggerCivicBoost::~TriggerCivicBoost() {
    m_OnCivicCulturevated.Unsubscribe();
    m_OnCivicBoosted.Unsubscribe();
}
}
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_QuestData.h"
namespace GameCore::Quests::Logic {
inline void TriggerCivicBoost::CancelQuest_Impl(GameCore::Quests::QuestData &) {}
}
