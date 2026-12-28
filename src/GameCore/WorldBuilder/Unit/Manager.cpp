#include "GameCore/WorldBuilder/Unit/Functions.hpp"
#include "GameCore/WorldBuilder/Manager.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/WorldBuilder/Mod/LocalizationPair.hpp"
#include "GameCore/WorldBuilder/Unit/Manager.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/WorldBuilder/ChangedObjectEntry.hpp"
#include "GameCore/WorldBuilder/ValueChangedEntry.hpp"
#include "au/GameCore/WorldBuilder/Unit/Manager.cpp.h"

namespace GameCore::WorldBuilder::Unit {

// Linux XP2 RVA 0x2d74000
void Manager::Initialize() {
    return;
}

// Linux XP2 RVA 0x2d74010
void Manager::Uninitialize() {
    return;
}

} // namespace GameCore::WorldBuilder::Unit

namespace GameCore::WorldBuilder::Unit {



} // namespace GameCore::WorldBuilder::Unit

namespace GameCore::WorldBuilder::Unit {
Manager::Manager() = default;
}

namespace GameCore::WorldBuilder::Unit {
Manager::~Manager() = default;
}

namespace GameCore::WorldBuilder::Unit {

// Linux XP2 RVA 0x2d74310
GameCore::WorldBuilder::Unit::Manager & Manager::GetInstance() {
    return GameCore::WorldBuilder::Manager::GetInstance().GetUnitManager();
}

} // namespace GameCore::WorldBuilder::Unit
