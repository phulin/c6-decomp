#pragma once

#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x210f9d0
inline ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> >& Military::GetScoutUses() {
    return m_scoutUsePreferences.edit().edit();
}

// Linux XP2 RVA 0x21143c0
inline ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >& Military::GetAllowedOperationTypes() {
    return m_allowedOperationTypes.edit();
}

} // namespace GameCore::AI
