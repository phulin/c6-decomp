#pragma once
#include "GameCore/Player/CityWarWeariness.hpp"
#include "AutoVariableString.hpp"
namespace GameCore::Player {
inline AutoVariableString CityWarWeariness::toString() const {
    AutoVariableString text;
    text.sprintf("m_cityID=%u, m_iAmenitiesLost=%i", m_cityID, m_iAmenitiesLost);
    return text;
}
}
