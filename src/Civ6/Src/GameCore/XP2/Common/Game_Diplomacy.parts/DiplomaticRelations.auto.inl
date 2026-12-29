#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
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
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
