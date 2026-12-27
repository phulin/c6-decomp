#pragma once
#include "GameEffects/RequirementSets/SimpleRequirementSet.hpp"
namespace GameEffects::RequirementSets {
inline void SimpleRequirementSet::SetState(RequirementState state, bool bDispatchIfChanged) {
    const auto old = std::exchange(m_State, state);
    if (old != m_State && bDispatchIfChanged) {
        const auto keep_alive = shared_from_this();
        m_OnStateChanged.Dispatch(this, old, m_State);
    }
}
}
