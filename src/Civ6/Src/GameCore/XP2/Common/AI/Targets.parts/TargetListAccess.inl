#pragma once

#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"

// Linux XP2 RVA 0x20def40
inline const GameCore::AI::TargetList& GameCore::AI::Targets::GetTargetList() const {
    return m_targets.get();
}
