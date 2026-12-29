#pragma once
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_City.h"
namespace GameEffects::Objects {
inline int32_t City::GetCitySubValue() const {
    return m_SubValue;
}
}
inline GameEffects::CitySubType GameEffects::Objects::City::GetCitySubType() const { return m_SubType; }
namespace GameEffects::Objects {
}
