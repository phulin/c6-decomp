#include "GameCore/WorldBuilder/Map/Manager.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/WorldBuilder/ChangedObjectEntry.hpp"
#include "GameCore/WorldBuilder/ValueChangeHandler.hpp"
#include "GameCore/WorldBuilder/ValueChangedEntry.hpp"
#include "GameCore/WorldBuilder/ValueEntry.hpp"

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d600a0
void Manager::Uninitialize() {
    ClearValueHandlers();
}

} // namespace GameCore::WorldBuilder::Map
