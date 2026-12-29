#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Player {
inline AutoVariableString CityWarWeariness::toString() const {
    AutoVariableString text;
    text.sprintf("m_cityID=%u, m_iAmenitiesLost=%i", m_cityID, m_iAmenitiesLost);
    return text;
}
}
