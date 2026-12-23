#pragma once

#include "GameCore/AI/Research.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/IndexList.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x210ce40
inline ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> > & Research::EditFavoredTechs() {
    return m_favoredTechs.edit().edit();
}

} // namespace GameCore::AI
