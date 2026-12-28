#include "GameCore/WorldBuilder/Map/CommandEditCliff.hpp"

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d5fd40
bool CommandEditCliff::CanRedo() const {
    return IsValidPlot();
}

// Linux XP2 RVA 0x2d5fdd0
bool CommandEditCliff::CanUndo() const {
    return IsValidPlot();
}

// Linux XP2 RVA 0x2d5fd30
const char * CommandEditCliff::GetName() const {
    return "Edit Cliff";
}

// Linux XP2 RVA 0x2d622d0
uint CommandEditCliff::GetType() const {
    return 0x389d71b2;
}

} // namespace GameCore::WorldBuilder::Map
