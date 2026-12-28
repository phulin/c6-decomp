#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/WorldBuilder/Player/CommandSetFaith.hpp"

namespace GameCore::WorldBuilder::Player {

// Linux XP2 RVA 0x2d6d9b0
bool CommandSetFaith::CanRedo() const {
    return IsValidPlayerID();
}

// Linux XP2 RVA 0x2d6da20
bool CommandSetFaith::CanUndo() const {
    return IsValidPlayerID();
}

// Linux XP2 RVA 0x2d6d9a0
const char * CommandSetFaith::GetName() const {
    return "Set Player Gold";
}

// Linux XP2 RVA 0x2d6e9d0
uint CommandSetFaith::GetType() const {
    return 0xbbec9e;
}

} // namespace GameCore::WorldBuilder::Player
