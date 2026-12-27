#pragma once
#include "GameEffects/Objects/City.hpp"
namespace GameEffects::Objects {
inline int32_t City::GetCitySubValue() const {
    return m_SubValue;
}
}
inline GameEffects::CitySubType GameEffects::Objects::City::GetCitySubType() const { return m_SubType; }
namespace GameEffects::Objects {
inline City::~City() = default;
}
