#pragma once
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "FAutoVariableAccess.inl"
namespace GameCore::Game {
inline void DiplomaticRelations::SetAlliesShareVisFlag(bool flag) {
    m_alliesShareVis = flag;
}
}
namespace GameCore::Game {
inline bool DiplomaticRelations::GetAlliesShareVisFlag() const {
    return m_alliesShareVis.get();
}
}
