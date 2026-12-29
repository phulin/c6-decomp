#pragma once
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Unit.h"
namespace GameEffects::Objects {
}
namespace GameEffects::Objects {
inline int32_t Unit::GetUnitSubValue() const {
    return m_SubValue;
}
}
inline GameEffects::UnitSubType GameEffects::Objects::Unit::GetUnitSubType() const { return m_SubType; }
