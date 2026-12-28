#pragma once
#include "GameCore/Quests/Logic/ConvertCapitalToReligion.hpp"
#include "GameCore/Quests/Logic/ConvertCapitalToReligion.inl"
namespace GameCore::Quests::Logic {
inline ConvertCapitalToReligion::~ConvertCapitalToReligion() {
    m_OnCityChangesReligionHandle.Unsubscribe();
}
}
#include "GameCore/Quests/QuestData.hpp"
namespace GameCore::Quests::Logic {
inline void ConvertCapitalToReligion::CancelQuest_Impl(GameCore::Quests::QuestData &) {}
}
