#include "GameCore/WorldBuilder/Player/CommandInitialize.hpp"

namespace GameCore::WorldBuilder::Player {

// Linux XP2 RVA 0x2d6cb90
bool CommandInitialize::CanRedo() const {
    return IsValidPlayerID();
}

// Linux XP2 RVA 0x2d6cd90
bool CommandInitialize::CanUndo() const {
    return IsValidPlayerID();
}

// Linux XP2 RVA 0x2d6e830
uint CommandInitialize::GetType() const {
    return 0xc65235f6;
}

} // namespace GameCore::WorldBuilder::Player
