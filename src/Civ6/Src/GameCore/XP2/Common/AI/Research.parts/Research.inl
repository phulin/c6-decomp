#pragma once

#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x210ce40
inline ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> > & Research::EditFavoredTechs() {
    return m_favoredTechs.edit().edit();
}

} // namespace GameCore::AI
