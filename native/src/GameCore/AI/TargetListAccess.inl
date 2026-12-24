#pragma once

#include "FAutoVariableAccess.inl"
#include "GameCore/AI/Targets.hpp"

// Linux XP2 RVA 0x20def40
inline const GameCore::AI::TargetList& GameCore::AI::Targets::GetTargetList() const {
    return m_targets.get();
}
