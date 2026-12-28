#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/WorldBuilder/Player/CommandSetGold.hpp"

namespace GameCore::WorldBuilder::Player {

// Linux XP2 RVA 0x2d6d8b0
bool CommandSetGold::CanUndo() const {
    return IsValidPlayerID();
}

// Linux XP2 RVA 0x2d6d840
bool CommandSetGold::CanRedo() const {
    return IsValidPlayerID();
}

// Linux XP2 RVA 0x2d6d830
const char * CommandSetGold::GetName() const {
    return "Set Player Gold";
}

// Linux XP2 RVA 0x2d6e9a0
uint CommandSetGold::GetType() const {
    return 0x690e3026;
}

} // namespace GameCore::WorldBuilder::Player
