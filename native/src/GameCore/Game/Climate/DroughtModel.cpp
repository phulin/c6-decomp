#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Game/Climate/DroughtModel.hpp"
#include "FAutoArchive.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/RandomEvent_PillagedImprovement.hpp"
#include "GameCore/DroughtID.hpp"
#include "GameCore/Game/Climate/ClimateData.hpp"
#include "GameCore/Game/Climate/Drought.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/OneOffID.hpp"
#include "GameCore/StormID.hpp"

namespace GameCore::Game::Climate {

// Linux XP2 RVA 0x21d5d50
bool DroughtModel::IsDroughtRelatedImprovement(GameCore::RandomEventTypes event, GameCore::ImprovementTypes improvement) const {
    return ClimateData::IsDroughtRelatedImprovement(event, improvement);
}

// Linux XP2 RVA 0x2974f00
bool DroughtModel::HaveActiveDrought() const {
    return ClimateData::HaveActiveDrought();
}

} // namespace GameCore::Game::Climate

namespace GameCore::Game::Climate {

// Linux XP2 RVA 0x2730d10
DroughtModel::DroughtModel() = default;

} // namespace GameCore::Game::Climate
