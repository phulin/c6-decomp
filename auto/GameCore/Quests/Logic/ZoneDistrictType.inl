#pragma once
#include "GameCore/Quests/Logic/ZoneDistrictType.hpp"
#include "GameCore/Quests/Logic/ZoneDistrictType.inl"
namespace GameCore::Quests::Logic {
inline ZoneDistrictType::~ZoneDistrictType() {
    m_OnDistrictConstructed.Unsubscribe();
}
}
