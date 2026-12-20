#include "GameCore/DroughtID.hpp"
#include "GameCore/OneOffID.hpp"
#include "GameCore/StormID.hpp"
#include "GameCore/Game/Climate/SeaLevelModel.hpp"
#include "FAutoArchive.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Game/Climate/ClimateData.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"

namespace GameCore::Game::Climate {

// Linux XP2 RVA 0x2730cd0
SeaLevelModel::SeaLevelModel() = default;

// Linux XP2 RVA 0x29752e0
int SeaLevelModel::GetClimateChangeForLastSeaLevelEvent() const {
    return ClimateData::GetClimateChangeForLastSeaLevelEvent();
}

// Linux XP2 RVA 0x2975310
int SeaLevelModel::GetSeverityForLastSeaLevelEvent() const {
    return ClimateData::GetSeverityForLastSeaLevelEvent();
}

// Linux XP2 RVA 0x2c87b70
int SeaLevelModel::GetTilesFlooded() const {
    return ClimateData::GetTilesFlooded();
}

// Linux XP2 RVA 0x2c87b80
int SeaLevelModel::GetTilesSubmerged() const {
    return ClimateData::GetTilesSubmerged();
}

} // namespace GameCore::Game::Climate
