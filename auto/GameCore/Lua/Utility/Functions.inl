#pragma once
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Interfaces/IEngineUtility1.hpp"
#include "GameCore/Lua/Utility/Events.hpp"
#include "Data/TypedVariantMap.hpp"
#include "Data/TypedVariantVectorMap.hpp"
#include "Data/TypedVariantKeyedContainer.hpp"
#include "Data/VariantManager.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Cache/City/Instance.hpp"
#include "GameCore/Cache/Lua/ICity.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Context/ScriptSystem.inl"
#include "GameCore/Lua/IAutoplayManager.hpp"
#include "GameCore/Lua/ICities.hpp"
#include "GameCore/Lua/ICity.hpp"
#include "GameCore/Lua/ICombatManager.hpp"
#include "GameCore/Lua/IDealManager.hpp"
#include "GameCore/Lua/IDistrict.hpp"
#include "GameCore/Lua/IEnums.hpp"
#include "GameCore/Lua/IFractal.hpp"
#include "GameCore/Lua/IFreeCities.hpp"
#include "GameCore/Lua/IGameCapabilities.hpp"
#include "GameCore/Lua/IGameClimate.hpp"
#include "GameCore/Lua/IGameConfiguration.hpp"
#include "GameCore/Lua/IGameEffects.hpp"
#include "GameCore/Lua/IGameEras.hpp"
#include "GameCore/Lua/IGameRandomEvents.hpp"
#include "GameCore/Lua/IGameSummary.hpp"
#include "GameCore/Lua/IHallofFame.hpp"
#include "GameCore/Lua/IMap.hpp"
#include "GameCore/Lua/IMapAreaBuilder.hpp"
#include "GameCore/Lua/IMapAreas.hpp"
#include "GameCore/Lua/IMapConfiguration.hpp"
#include "GameCore/Lua/IMapFeatureManager.hpp"
#include "GameCore/Lua/IMapImprovementBuilder.hpp"
#include "GameCore/Lua/IMapPlot.hpp"
#include "GameCore/Lua/IMapResourceBuilder.hpp"
#include "GameCore/Lua/IMapRiverManager.hpp"
#include "GameCore/Lua/IMapRouteBuilder.hpp"
#include "GameCore/Lua/IMapRoutes.hpp"
#include "GameCore/Lua/IMapStartPositioner.hpp"
#include "GameCore/Lua/IMapTerrainBuilder.hpp"
#include "GameCore/Lua/IMapTerrainManager.hpp"
#include "GameCore/Lua/IMapTerritories.hpp"
#include "GameCore/Lua/INotificationManager.hpp"
#include "GameCore/Lua/IPlayer.hpp"
#include "GameCore/Lua/IPlayerConfiguration.hpp"
#include "GameCore/Lua/IPlayerVisibility.hpp"
#include "GameCore/Lua/IPlayerVisibilityManager.hpp"
#include "GameCore/Lua/IReportingEvents.hpp"
#include "GameCore/Lua/ITunerManager.hpp"
#include "GameCore/Lua/IUnit.hpp"
#include "GameCore/Lua/IUnitManager.hpp"
#include "GameCore/Lua/IUnits.hpp"
#include "GameCore/Lua/IWorldBuilderManager.hpp"
#include "GameCore/Lua/XP1/ICity.hpp"
#include "GameCore/Lua/XP1/ICityManager.hpp"
#include "GameCore/Lua/XP1/IGame.hpp"
#include "GameCore/Lua/XP1/IPlayer.hpp"
#include "GameCore/Lua/XP1/IPlayerCulture.hpp"
#include "GameCore/Lua/XP1/IPlayerManager.hpp"
#include "GameCore/Lua/XP2/IGameDiplomacy.hpp"
#include "GameCore/Lua/XP2/IGameFalloutManager.hpp"
#include "GameCore/Lua/XP2/IPlayerDiplomacy.hpp"
#include "GameCore/Lua/XP2/IPlayerResources.hpp"
#include "GameCore/Lua/XP2/IPlayerStats.hpp"
#include "GameCore/Lua/XP2/IPlayerTrade.hpp"
#include "GameCore/Lua/PlayerReference.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Generator.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "Lua/Details/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
namespace GameCore::Lua::Utility {
inline bool CallAccumulator(GameCore::Interfaces::IScriptSystem1* pkScriptSystem,
                     const char* szName,
                     GameCore::Interfaces::IScriptSystemArgs1* args,
                     int& value) {
    const bool hasGameCoreLock = GameCore::Context::Globals::GetEngineUtility()->HasGameCoreLock();
    if (hasGameCoreLock)
        GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    const bool result = pkScriptSystem->CallAccumulator(szName, args, value);
    if (hasGameCoreLock)
        GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
    return result;
}
}
namespace GameCore::Lua::Utility {
inline bool CallAccumulator(GameCore::Interfaces::IScriptSystem1* pkScriptSystem,
                     const char* szName,
                     GameCore::Interfaces::IScriptSystemArgs1* args,
                     float& value) {
    const bool hasGameCoreLock = GameCore::Context::Globals::GetEngineUtility()->HasGameCoreLock();
    if (hasGameCoreLock)
        GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    const bool result = pkScriptSystem->CallAccumulator(szName, args, value);
    if (hasGameCoreLock)
        GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
    return result;
}
}
