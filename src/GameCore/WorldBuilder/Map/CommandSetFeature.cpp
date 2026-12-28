#include "GameCore/Map/Functions.hpp"
#include "GameCore/FeatureTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/DirectionTypes.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/WorldBuilder/Map/CommandSetFeature.hpp"
#include "au/GameCore/WorldBuilder/Map/CommandSetFeature.cpp.h"

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d5eec0
const char * CommandSetFeature::GetName() const {
    return "Change Feature";
}



} // namespace GameCore::WorldBuilder::Map

namespace GameCore::WorldBuilder::Map {

} // namespace GameCore::WorldBuilder::Map

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d5eed0
bool CommandSetFeature::CanRedo() const {
    return IsValidPlot();
}

// Linux XP2 RVA 0x2d5f060
bool CommandSetFeature::CanUndo() const {
    return IsValidPlot();
}

} // namespace GameCore::WorldBuilder::Map
