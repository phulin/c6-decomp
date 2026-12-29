#pragma once

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Governor.h"
namespace GameEffects::Objects {
}
inline GameEffects::GovernorSubType GameEffects::Objects::Governor::GetGovernorSubType() const { return m_SubType; }
namespace GameEffects::Objects {
inline int32_t Governor::GetGovernorSubValue() const {
    return m_SubValue;
}
}
