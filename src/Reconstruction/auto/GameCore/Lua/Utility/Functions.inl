#pragma once
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Reconstruction/src/GameCore/Lua/Utility/Events.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "Reconstruction/inc/Data/VariantManager.hpp"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICity.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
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
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_PlayerReference.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Map_Generator.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MakeTradeRoute.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.parts/ScopedVirtualInstance.inl"
#include "Reconstruction/inc/Lua/Details/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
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
