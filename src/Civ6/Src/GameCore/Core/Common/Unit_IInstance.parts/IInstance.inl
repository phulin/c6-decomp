#pragma once

#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"

namespace GameCore::Unit {

// Linux XP2 RVA 0x2004670
inline PlayerTypes IInstance::GetOwner() const {
    return m_eOwner.get();
}

// Linux XP2 RVA 0x26b0c20
inline PlayerTypes IInstance::GetOriginalOwner() const {
    return m_eOriginalOwner.get();
}

// Linux XP2 RVA 0x2004620
inline const PlotCoord& IInstance::GetLocation() const {
    return m_kLocation.get();
}

// Linux XP2 RVA 0x20037c0
inline Definition::UnitReference IInstance::GetDefinition() const {
    return m_kDefinitionRef;
}

} // namespace GameCore::Unit
