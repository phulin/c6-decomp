#pragma once

#include "FAutoVariableAccess.inl"
#include "GameCore/Unit/Instance.hpp"

namespace GameCore::Unit {

// Linux XP2 RVA 0x203b880
inline const GreatPerson& Instance::GetGreatPerson() const {
    return m_kGreatPerson.get();
}

// Linux XP2 RVA 0x213ccb0
inline bool Instance::IsGreatPerson() const {
    return m_kGreatPerson.get().IsGreatPerson();
}

} // namespace GameCore::Unit
