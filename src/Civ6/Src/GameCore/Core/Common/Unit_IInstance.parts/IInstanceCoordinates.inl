#pragma once

#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.inl"

namespace GameCore::Unit {

// Linux XP2 RVA 0x213cd10
inline int IInstance::GetX() const {
    return m_kLocation.get().x;
}

// Linux XP2 RVA 0x213cd20
inline int IInstance::GetY() const {
    return m_kLocation.get().y;
}

} // namespace GameCore::Unit
