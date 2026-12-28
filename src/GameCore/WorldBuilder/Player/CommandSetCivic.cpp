#include "GameCore/CivicTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/WorldBuilder/Player/CommandSetCivic.hpp"

namespace GameCore::WorldBuilder::Player {

// Linux XP2 RVA 0x2d6d620
const char * CommandSetCivic::GetName() const {
    return "Set Player Civic";
}

// Linux XP2 RVA 0x2d6e970
uint CommandSetCivic::GetType() const {
    return 0xf543f566;
}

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
    if (m_eCivic != static_cast<GameCore::CivicTypes>(-1)) {
        if (IsValidPlayer()) {
            if (m_iProgress == m_iPrevProgress) return false;
            return true;
        }
        return false;
    }
    return false;
}

} // namespace GameCore::WorldBuilder::Player
