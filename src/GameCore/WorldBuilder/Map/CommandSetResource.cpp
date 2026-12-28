#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/WorldBuilder/Map/CommandSetResource.hpp"

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d5f2e0
bool CommandSetResource::CanRedo() const {
    return IsValidPlot();
}

// Linux XP2 RVA 0x2d5f300
bool CommandSetResource::CanUndo() const {
    return IsValidPlot();
}

// Linux XP2 RVA 0x2d5f2d0
const char * CommandSetResource::GetName() const {
    return "Change Resource";
}

// Linux XP2 RVA 0x2d62240
uint CommandSetResource::GetType() const {
    return 0x2ebae274;
}

} // namespace GameCore::WorldBuilder::Map
