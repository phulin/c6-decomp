#include "GameCore/Map/Functions.hpp"
#include "GameCore/FeatureTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/DirectionTypes.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/WorldBuilder/Map/CommandSetFeature.hpp"

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d5eec0
const char * CommandSetFeature::GetName() const {
    return "Change Feature";
}

// Linux XP2 RVA 0x2d621e0
uint CommandSetFeature::GetType() const {
    return 0xe925fc8c;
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
