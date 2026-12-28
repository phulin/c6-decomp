#include "GameCore/CivicTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/WorldBuilder/Player/CommandSetCivic.hpp"
#include "au/GameCore/WorldBuilder/Player/CommandSetCivic.cpp.h"

namespace GameCore::WorldBuilder::Player {

// Linux XP2 RVA 0x2d6d620
const char * CommandSetCivic::GetName() const {
    return "Set Player Civic";
}



} // namespace GameCore::WorldBuilder::Player

namespace GameCore::WorldBuilder::Player {

} // namespace GameCore::WorldBuilder::Player

namespace GameCore::WorldBuilder::Player {

} // namespace GameCore::WorldBuilder::Player

namespace GameCore::WorldBuilder::Player {

// Linux XP2 RVA 0x2d6d730
bool CommandSetCivic::CanUndo() const {
    return IsValidPlayerID();
}

// Linux XP2 RVA 0x2d6d630
bool CommandSetCivic::CanRedo() const {
    return IsValidPlayerID();
}

// Linux XP2 RVA 0x2d6d780
bool CommandSetCivic::IsValid() const {
    if (m_eCivic == static_cast<GameCore::CivicTypes>(-1) || !IsValidPlayer() || m_iProgress == m_iPrevProgress) return false;
    return true;
}

} // namespace GameCore::WorldBuilder::Player
