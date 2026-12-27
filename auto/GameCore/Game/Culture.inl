#pragma once
#include "GameCore/Game/Culture.hpp"
#include "FAutoVariableAccess.inl"
namespace GameCore::Game {
inline void Culture::ClearCivics() {
    m_vCivicNodes.edit().clear();
    m_vActiveCivics.edit().clear();
}
}
namespace GameCore::Game {
inline void Culture::InitializePostLoad() {
    if (m_vActiveCivics.get().empty() || m_vCivicNodes.get().empty()) BuildCivics();
}
}
namespace GameCore::Game {
inline eastl::vector<CivicTypes, eastl::allocator>::const_iterator Culture::begin() const {
    return m_vActiveCivics.get().begin();
}
}
namespace GameCore::Game {
inline eastl::vector<CivicTypes, eastl::allocator>::const_iterator Culture::end() const {
    return m_vActiveCivics.get().end();
}
}
namespace GameCore::Game {
inline const GreatWorkList & Culture::GetGreatWorks() const {
    return m_kGreatWorks.get();
}
}
