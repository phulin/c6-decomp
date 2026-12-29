#pragma once

#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

// Linux XP2 RVA 0x26f92d0
inline bool GameCore::City::Instance::GetPreventBypassOuterDefenses() const {
    return m_iPreventBypassOuterDefenses.get() > 0;
}

// Linux XP2 RVA 0x26f92e0
inline bool GameCore::City::Instance::GetPreventMeleeAttackOuterDefenses() const {
    return m_iPreventMeleeAttackOuterDefenses.get() > 0;
}
