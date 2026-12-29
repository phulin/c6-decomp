#pragma once
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_RecruitGreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_RecruitGreatPersonClass.parts/RecruitGreatPersonClass.inl"
namespace GameCore::Quests::Logic {
inline RecruitGreatPersonClass::~RecruitGreatPersonClass() {
    m_OnGreatPersonCreated.Unsubscribe();
}
}
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_QuestData.h"
namespace GameCore::Quests::Logic {
inline void RecruitGreatPersonClass::CancelQuest_Impl(GameCore::Quests::QuestData &) {}
}
