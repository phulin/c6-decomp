#pragma once

#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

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
