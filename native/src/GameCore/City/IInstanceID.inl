#pragma once

#include "GameCore/City/IInstance.hpp"
#include "FAutoVariableAccess.inl"

namespace GameCore::City {

// Linux XP2 RVA 0x1fe2720
inline uint IInstance::GetID() const {
    return m_id.get();
}

} // namespace GameCore::City
