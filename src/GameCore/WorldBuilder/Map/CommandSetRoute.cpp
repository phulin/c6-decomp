#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/WorldBuilder/Map/CommandSetRoute.hpp"

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d5f3d0
bool CommandSetRoute::CanRedo() const {
    return IsValidPlot();
}

// Linux XP2 RVA 0x2d5f460
bool CommandSetRoute::CanUndo() const {
    return IsValidPlot();
}

// Linux XP2 RVA 0x2d5f3c0
const char * CommandSetRoute::GetName() const {
    return "Change Route";
}

// Linux XP2 RVA 0x2d62270
uint CommandSetRoute::GetType() const {
    return 0x4286aac7;
}

} // namespace GameCore::WorldBuilder::Map
