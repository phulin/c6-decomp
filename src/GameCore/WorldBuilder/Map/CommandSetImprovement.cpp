#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/WorldBuilder/Map/CommandSetImprovement.hpp"

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d5f1f0
bool CommandSetImprovement::CanRedo() const {
    return IsValidPlot();
}

// Linux XP2 RVA 0x2d5f210
bool CommandSetImprovement::CanUndo() const {
    return IsValidPlot();
}

// Linux XP2 RVA 0x2d5f1e0
const char * CommandSetImprovement::GetName() const {
    return "Change Improvement";
}

// Linux XP2 RVA 0x2d62210
uint CommandSetImprovement::GetType() const {
    return 0xa4f6b604;
}

} // namespace GameCore::WorldBuilder::Map
