#include "Civ6/Src/GameCore/Shared/XP1/Lua/XP1_Lua_ICity.h"
#include "Civ6/Src/GameCore/Shared/XP1/Lua/XP1_Lua_ICityManager.h"
#include "Civ6/Src/GameCore/Shared/XP1/Lua/XP1_Lua_IGame.h"
#include "Civ6/Src/GameCore/Shared/XP1/Lua/XP1_Lua_IPlayer.h"
#include "Civ6/Src/GameCore/Shared/XP1/Lua/XP1_Lua_IPlayerCulture.h"
#include "Civ6/Src/GameCore/Shared/XP1/Lua/XP1_Lua_IPlayerManager.h"
#include "Civ6/Src/GameCore/Shared/XP2/Lua/XP2_Lua_IGameDiplomacy.h"
#include "Civ6/Src/GameCore/Shared/XP2/Lua/XP2_Lua_IFalloutManager.h"
#include "Civ6/Src/GameCore/Shared/XP2/Lua/XP2_Lua_IPlayerDiplomacy.h"
#include "Civ6/Src/GameCore/Shared/XP2/Lua/XP2_Lua_IPlayerResources.h"
#include "Civ6/Src/GameCore/Shared/XP2/Lua/XP2_Lua_IPlayerStats.h"
#include "Civ6/Src/GameCore/Shared/XP2/Lua/XP2_Lua_IPlayerTrade.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_DynamicPropertiesHelpers.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IAutoplayManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_ICities.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_ICity.h"
#include "Civ6/Src/GameCore/XP2/Common/Lua/Lua_ICombatManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IDealManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IDistrict.h"
#include "Civ6/Src/GameCore/XP2/Common/Lua/Lua_IEnums.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IFractal.h"
#include "Civ6/Src/GameCore/Shared/XP1/Lua/Lua_IFreeCities.h"
#include "Civ6/Src/GameCore/Shared/Lua_IGameCapabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Lua/Lua_IGameClimate.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IGameConfiguration.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IGameEffects.h"
#include "Civ6/Src/GameCore/Shared/XP1/Lua/Lua_IGameEras.h"
#include "Civ6/Src/GameCore/XP2/Common/Lua/Lua_IGameRandomEvents.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IGameSummary.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IHallofFame.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMap.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapAreaBuilder.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapAreas.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IMapConfiguration.h"
#include "Civ6/Src/GameCore/XP2/Common/Lua/Lua_IMapFeatureManager.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapImprovementBuilder.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapPlot.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapResourceBuilder.h"
#include "Civ6/Src/GameCore/XP2/Common/Lua/Lua_IMapRiverManager.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapRouteBuilder.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapRoutes.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapStartPositioner.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapTerrainBuilder.h"
#include "Civ6/Src/GameCore/XP2/Common/Lua/Lua_IMapTerrainManager.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapTerritories.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_INotificationManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayer.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerConfiguration.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerVisibility.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerVisibilityManager.h"
#include "Civ6/Src/GameCore/Shared/Lua_IReportingEvents.h"
#include "Civ6/Src/GameCore/Shared/Lua_ITunerManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IUnit.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IUnitManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IUnits.h"
#include "Civ6/Src/GameCore/Shared/Lua_IWorldBuilderManager.h"

namespace GameCore::Lua::Utility {

// Linux XP2 RVA 0x2ce8ad0
void RegisterScriptData(lua_State * L) {
    IMap::Register(L);
    IMapAreas::Register(L);
    IMapImprovementBuilder::Register(L);
    IMapResourceBuilder::Register(L);
    IMapRouteBuilder::Register(L);
    IMapTerrainBuilder::Register(L);
    IMapAreaBuilder::Register(L);
    IMapStartPositioner::Register(L);
    IUnits::Register(L);
    ICities::Register(L);
    IFractal::Register(L);
    XP1::IPlayer::Register(L);
    XP1::IGame::Register(L);
    IGameEffects::Register(L);
    IGameSummary::Register(L);
    IHallofFame::Register(L);
    IEnums::Register(L);
    IPlayerVisibility::Register(L);
    IPlayerVisibilityManager::Register(L);
    IGameConfiguration::Register(L);
    IMapConfiguration::Register(L);
    IPlayerConfiguration::Register(L);
    IUnitManager::Register(L);
    XP1::ICityManager::Register(L);
    XP1::IPlayerManager::Register(L);
    ICombatManager::Register(L);
    INotificationManager::Register(L);
    IDealManager::Register(L);
    IAutoplayManager::Register(L);
    IWorldBuilderManager::Register(L);
    IReportingEvents::Register(L);
    IGameCapabilities::Register(L);
    IGameRandomEvents::Register(L);
    IMapTerrainManager::Register(L);
    IMapRiverManager::Register(L);
    IMapFeatureManager::Register(L);
    ITunerManager::Register(L);
    IGameClimate::Register(L);
    IMapTerritories::Register(L);
    IMapRoutes::Register(L);
    IGameEras::Register(L);
    XP1::ICity::Register(L);
    XP1::IPlayerCulture::Register(L);
    XP2::IGameDiplomacy::Register(L);
    XP2::IGameFalloutManager::Register(L);
    XP2::IPlayerDiplomacy::Register(L);
    XP2::IPlayerResources::Register(L);
    XP2::IPlayerStats::Register(L);
    XP2::IPlayerTrade::Register(L);
}

} // namespace GameCore::Lua::Utility

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Lua_IGame.h"
#include "Civ6/Src/GameCore/Shared/XP1/Cache/XP1_Cache_Lua_IMap.h"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Lua_IPlayer.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnits.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICities.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerVisibility.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerVisibilityManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnitManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IDiplomacyManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IDealManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICityManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICalendar.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IDefinitions.h"
#include "Civ6/Src/GameCore/Shared/XP1/Cache/XP1_Cache_Lua_ICityGrowth.h"
#include "Civ6/Src/GameCore/Shared/XP1/Cache/XP1_Cache_Lua_IPlayerCities.h"
#include "Civ6/Src/GameCore/Shared/XP1/Cache/XP1_Cache_Lua_IPlayerGreatPeoplePoints.h"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Lua_ICity.h"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Lua_ICityBuildQueue.h"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Lua_ICityCulturalIdentity.h"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Lua_IFalloutManager.h"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Lua_IGameDiplomacy.h"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Lua_IGovernor.h"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Lua_IPlayerCulture.h"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Lua_IPlayerDiplomacy.h"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Lua_IPlayerInfluence.h"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Lua_IPlayerResources.h"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Lua_IPlayerStats.h"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Lua_IPlayerTrade.h"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Lua_IUnit.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
namespace GameCore::Lua::Utility {

void RegisterScriptDataForUI(lua_State*, lua_State* L) {
    IEnums::RegisterForUI(L);
    INotificationManager::Register(L);
    IAutoplayManager::Register(L);
    if (WorldBuilder::Manager::GetInstance().IsActive()) {
        IMapResourceBuilder::Register(L);
        IMapTerrainBuilder::Register(L);
        IWorldBuilderManager::Register(L);
    } else {
        IWorldBuilderManager_Inactive::Register(L);
    }
    IGameEffects::Register(L);
    ICombatManager::Register(L);
    Cache::Lua::XP2::IGame::Register(L);
    Cache::Lua::XP1::IMap::Register(L);
    Cache::Lua::XP2::IPlayer::Register(L);
    Cache::Lua::IUnits::Register(L);
    Cache::Lua::ICities::Register(L);
    Cache::Lua::IPlayerVisibility::Register(L);
    Cache::Lua::IPlayerVisibilityManager::Register(L);
    Cache::Lua::IUnitManager::Register(L);
    Cache::Lua::IDiplomacyManager::Register(L);
    Cache::Lua::IDealManager::Register(L);
    Cache::Lua::ICityManager::Register(L);
    Cache::Lua::IPlayerManager::Register(L);
    Cache::Lua::ICalendar::Register(L);
    Cache::Lua::IDefinitions::Register(L);
    IReportingEvents::Register(L);
    IGameCapabilities::Register(L);
    IGameRandomEvents::Register(L);
    IMapTerrainManager::Register(L);
    IMapRiverManager::Register(L);
    IMapFeatureManager::Register(L);
    IGameClimate::Register(L);
    IGameSummary::Register(L);
    IMapTerritories::Register(L);
    IMapRoutes::Register(L);
    Cache::Lua::XP1::ICityGrowth::Register(L);
    Cache::Lua::XP1::IPlayerCities::Register(L);
    Cache::Lua::XP1::IPlayerGreatPeoplePoints::Register(L);
    Cache::Lua::XP2::ICity::Register(L);
    Cache::Lua::XP2::ICityBuildQueue::Register(L);
    Cache::Lua::XP2::ICityCulturalIdentity::Register(L);
    Cache::Lua::XP2::IGameFalloutManager::Register(L);
    Cache::Lua::XP2::IGameDiplomacy::Register(L);
    Cache::Lua::XP2::IGovernor::Register(L);
    Cache::Lua::XP2::IPlayerCulture::Register(L);
    Cache::Lua::XP2::IPlayerDiplomacy::Register(L);
    Cache::Lua::XP2::IPlayerInfluence::Register(L);
    Cache::Lua::XP2::IPlayerResources::Register(L);
    Cache::Lua::XP2::IPlayerStats::Register(L);
    Cache::Lua::XP2::IPlayerTrade::Register(L);
    Cache::Lua::XP2::IUnit::Register(L);
}

} // namespace GameCore::Lua::Utility
#endif
