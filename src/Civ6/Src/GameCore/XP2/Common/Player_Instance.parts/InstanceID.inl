#pragma once

#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x1fcc140
inline GameCore::PlayerTypes Instance::GetID() const {
    return m_id.get();
}

} // namespace GameCore::Player
