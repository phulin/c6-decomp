#pragma once
#include "GameCore/Quests/Logic/TriggerCivicBoost.hpp"
#include "GameCore/Quests/Logic/TriggerCivicBoost.inl"
namespace GameCore::Quests::Logic {
inline TriggerCivicBoost::~TriggerCivicBoost() {
    m_OnCivicCulturevated.Unsubscribe();
    m_OnCivicBoosted.Unsubscribe();
}
}
#include "GameCore/Quests/QuestData.hpp"
namespace GameCore::Quests::Logic {
inline void TriggerCivicBoost::CancelQuest_Impl(GameCore::Quests::QuestData &) {}
}
