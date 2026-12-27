#pragma once
#include "GameEffects/Objects/Governor.hpp"
namespace GameEffects::Objects {
inline Governor::~Governor() = default;
}
inline GameEffects::GovernorSubType GameEffects::Objects::Governor::GetGovernorSubType() const { return m_SubType; }
namespace GameEffects::Objects {
inline int32_t Governor::GetGovernorSubValue() const {
    return m_SubValue;
}
}
