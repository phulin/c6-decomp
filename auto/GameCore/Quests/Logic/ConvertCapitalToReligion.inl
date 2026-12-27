#pragma once
#include "GameCore/Quests/Logic/ConvertCapitalToReligion.hpp"
#include "GameCore/Quests/Logic/ConvertCapitalToReligion.inl"
namespace GameCore::Quests::Logic {
inline ConvertCapitalToReligion::~ConvertCapitalToReligion() {
    m_OnCityChangesReligionHandle.Unsubscribe();
}
}
