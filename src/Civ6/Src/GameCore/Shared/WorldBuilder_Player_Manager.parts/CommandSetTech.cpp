#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Player_Manager.h"
#include "au/GameCore/WorldBuilder/Player/CommandSetTech.cpp.h"

namespace GameCore::WorldBuilder::Player {

// Linux XP2 RVA 0x2d6d410
const char * CommandSetTech::GetName() const {
    return "Set Player Tech";
}

} // namespace GameCore::WorldBuilder::Player

namespace GameCore::WorldBuilder::Player {

// Linux XP2 RVA 0x2d6d420
bool CommandSetTech::CanRedo() const {
    return IsValidPlayerID();
}

// Linux XP2 RVA 0x2d6d520
bool CommandSetTech::CanUndo() const {
    return IsValidPlayerID();
}

// Linux XP2 RVA 0x2d6d570
bool CommandSetTech::IsValid() const {
    if (m_eTech == static_cast<GameCore::TechTypes>(-1) || !IsValidPlayer() || m_iProgress == m_iPrevProgress) return false;
    return true;
}

} // namespace GameCore::WorldBuilder::Player
