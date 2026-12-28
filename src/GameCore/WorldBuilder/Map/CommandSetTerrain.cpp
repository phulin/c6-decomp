#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/WorldBuilder/Map/CommandSetTerrain.hpp"

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d5ec30
bool CommandSetTerrain::CanRedo() const {
    return IsValidPlot();
}

// Linux XP2 RVA 0x2d5ec50
bool CommandSetTerrain::CanUndo() const {
    return IsValidPlot();
}

// Linux XP2 RVA 0x2d5ec20
const char * CommandSetTerrain::GetName() const {
    return "Change Terrain";
}

// Linux XP2 RVA 0x2d62180
uint CommandSetTerrain::GetType() const {
    return 0x3e84da5b;
}

} // namespace GameCore::WorldBuilder::Map
