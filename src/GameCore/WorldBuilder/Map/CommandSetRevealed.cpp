#include "GameCore/WorldBuilder/Map/CommandSetRevealed.hpp"

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d5fe40
bool CommandSetRevealed::CanRedo() const {
    return IsValidPlot();
}

// Linux XP2 RVA 0x2d5fec0
bool CommandSetRevealed::CanUndo() const {
    return IsValidPlot();
}

// Linux XP2 RVA 0x2d5fe30
const char * CommandSetRevealed::GetName() const {
    return "Set Revealed";
}

// Linux XP2 RVA 0x2d62300
uint CommandSetRevealed::GetType() const {
    return 0x346b06fc;
}

} // namespace GameCore::WorldBuilder::Map
