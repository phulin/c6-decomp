#include "GameCore/DroughtID.hpp"
#include "GameCore/OneOffID.hpp"
#include "GameCore/StormID.hpp"
#include "GameCore/Game/Climate/ResourceModel.hpp"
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

// Linux XP2 RVA 0x2730cf0
ResourceModel::ResourceModel() = default;

// Linux XP2 RVA 0x2c87c30
int ResourceModel::GetPlayerResourceConsumption(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource, bool bLastTurn) const {
    return ClimateData::GetPlayerResourceConsumption(ePlayer, eResource, bLastTurn);
}

// Linux XP2 RVA 0x2cb7330
int ResourceModel::GetPlayerRawResourceConsumption(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource, bool bLastTurn) const {
    return ClimateData::GetPlayerRawResourceConsumption(ePlayer, eResource, bLastTurn);
}

// Linux XP2 RVA 0x2c87c50
int ResourceModel::GetPlayerResourceCO2Footprint(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource, bool bLastTurn) const {
    return ClimateData::GetPlayerResourceCO2Footprint(ePlayer, eResource, bLastTurn);
}

// Linux XP2 RVA 0x2a13540
const GameCore::Game::Climate::CO2ByUsageTypeList & ResourceModel::GetCO2ByUsageTypeList() const {
    return ClimateData::GetCO2ByUsageTypeList();
}

// Linux XP2 RVA 0x2c87c60
int ResourceModel::GetPlayerCarbonSequestered(GameCore::PlayerTypes ePlayer) const {
    return ClimateData::GetPlayerCarbonSequestered(ePlayer);
}

} // namespace GameCore::Game::Climate
