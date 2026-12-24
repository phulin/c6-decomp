#pragma once

#include "FAutoVariableAccess.inl"
#include "GameCore/City/Instance.hpp"

namespace GameCore::City {

// Linux XP2 RVA 0x2713030
inline GameCore::PlayerTypes Instance::GetLiberator() const {
    return m_eLiberator.get();
}

} // namespace GameCore::City
