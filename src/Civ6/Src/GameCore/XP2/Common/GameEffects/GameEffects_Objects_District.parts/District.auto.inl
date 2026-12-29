#pragma once
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_District.h"
namespace GameEffects::Objects {
}
namespace GameEffects::Objects {
inline int32_t District::GetDistrictSubValue() const {
    return m_SubValue;
}
}
inline GameEffects::DistrictSubType GameEffects::Objects::District::GetDistrictSubType() const { return m_SubType; }
