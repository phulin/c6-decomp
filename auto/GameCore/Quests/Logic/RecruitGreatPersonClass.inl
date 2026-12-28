#pragma once
#include "GameCore/Quests/Logic/RecruitGreatPersonClass.hpp"
#include "GameCore/Quests/Logic/RecruitGreatPersonClass.inl"
namespace GameCore::Quests::Logic {
inline RecruitGreatPersonClass::~RecruitGreatPersonClass() {
    m_OnGreatPersonCreated.Unsubscribe();
}
}
#include "GameCore/Quests/QuestData.hpp"
namespace GameCore::Quests::Logic {
inline void RecruitGreatPersonClass::CancelQuest_Impl(GameCore::Quests::QuestData &) {}
}
