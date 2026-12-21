#pragma once

#include "GameCore/Diplomacy/Statement/Instance.hpp"

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x29110a0
inline PlayerTypes Instance::GetFromPlayer() const { return m_eFromPlayer; }

// Linux XP2 RVA 0x29110b0
inline PlayerTypes Instance::GetToPlayer() const { return m_eToPlayer; }

} // namespace GameCore::Diplomacy::Statement
