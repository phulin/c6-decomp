#pragma once
#include "GameEffects/Objects/Unit.hpp"
namespace GameEffects::Objects {
inline Unit::~Unit() = default;
}
namespace GameEffects::Objects {
inline int32_t Unit::GetUnitSubValue() const {
    return m_SubValue;
}
}
inline GameEffects::UnitSubType GameEffects::Objects::Unit::GetUnitSubType() const { return m_SubType; }
