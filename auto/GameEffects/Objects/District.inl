#pragma once
#include "GameEffects/Objects/District.hpp"
namespace GameEffects::Objects {
inline District::~District() = default;
}
namespace GameEffects::Objects {
inline int32_t District::GetDistrictSubValue() const {
    return m_SubValue;
}
}
inline GameEffects::DistrictSubType GameEffects::Objects::District::GetDistrictSubType() const { return m_SubType; }
