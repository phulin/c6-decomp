#pragma once
#include "GameCore/Quests/Logic/TriggerTechBoost.hpp"
#include "GameCore/Quests/Logic/TriggerTechBoost.inl"
namespace GameCore::Quests::Logic {
inline TriggerTechBoost::~TriggerTechBoost() {
    m_OnTechnologyResearched.Unsubscribe();
    m_OnTechnologyBoosted.Unsubscribe();
}
}
