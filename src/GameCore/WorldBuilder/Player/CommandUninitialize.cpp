#include "GameCore/WorldBuilder/Player/CommandUninitialize.hpp"

namespace GameCore::WorldBuilder::Player {

// Linux XP2 RVA 0x2d6cf80
bool CommandUninitialize::CanUndo() const {
    return IsValidPlayerID();
}

// Linux XP2 RVA 0x2d6cee0
bool CommandUninitialize::CanRedo() const {
    return IsValidPlayerID();
}

// Linux XP2 RVA 0x2d6ced0
const char * CommandUninitialize::GetName() const {
    return "Uninitialize Player";
}

// Linux XP2 RVA 0x2d6e8b0
uint CommandUninitialize::GetType() const {
    return 0xe592b04f;
}

} // namespace GameCore::WorldBuilder::Player
