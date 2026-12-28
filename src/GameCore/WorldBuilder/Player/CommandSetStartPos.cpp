#include "GameCore/WorldBuilder/Player/CommandSetStartPos.hpp"

namespace GameCore::WorldBuilder::Player {

// Linux XP2 RVA 0x2d6db00
const char * CommandSetStartPos::GetName() const {
    return "Set Start Position";
}

// Linux XP2 RVA 0x2d6ea00
uint CommandSetStartPos::GetType() const {
    return 0x23d2a0f6;
}

} // namespace GameCore::WorldBuilder::Player
