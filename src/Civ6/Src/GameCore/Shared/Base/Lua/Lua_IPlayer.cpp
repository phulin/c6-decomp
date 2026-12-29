#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IAiDiplomacy.h"
#include "Reconstruction/inc/GameCore/Lua/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/BoostSupportAccess.inl"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IAiMilitary.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IAiReligious.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerWMDs.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayer.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerCities.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerCulture.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerDiplomacy.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerDistricts.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerEras.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerGreatPeoplePoints.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerInfluence.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerReligion.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerResources.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerStats.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerTechs.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerTrade.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerTreasury.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerUnits.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_PlayerReference.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/inc/Functions.hpp"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/Lua/Details/Functions.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapPlot.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Modifier.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include <string>
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Utilities.parts/CachedValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/CultureTourism.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsList.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/GrowthCity.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceYieldAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Population.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceLiberator.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceFounded.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceCulturalIdentity.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionCombatBonus.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/TreasuryAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditDiplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/CultureAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditReligion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditTreasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditEspionage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Alive.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/FormationsAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ErasAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/EspionageAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ReligionAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceResources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ScoringAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceCultureAI.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceScratch.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/HeroesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.parts/Value.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.parts/EmergencyReference.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_FactoryRepository.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.parts/BeliefAnalysisJob.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.parts/Religious.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.inl"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_DatabaseUtility.inl"
#include "Reconstruction/auto/GameEffects/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Modifier.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_MetaDataProvider.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierLibrary.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TextProvider.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"

namespace GameCore::Lua {

inline PlayerReference::PlayerReference(PlayerTypes id) : m_id(id) {}

static PlayerReference ms_kObserverReference(PlayerTypes::OBSERVER_ID);

// Linux XP2 RVA 0x2cd1cf0
void IPlayer::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cd1aa0
void IPlayer::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_LUA("Lua_IPlayer.cpp"),
            79, 51, 0) IPlayer());
    }
    ::Lua::Details::CCallWithErrorHandling(L, pRegister, nullptr);
}

// Linux XP2 RVA 0x2cd1b20
int IPlayer::pRegister(lua_State* L) {
    lua_getglobal(L, "Players");
    if (lua_isnil(L, -1)) {
        lua_pop(L, 1);
        lua_createtable(L, 0, 0);
        lua_pushvalue(L, -1);
        lua_setglobal(L, "Players");
    }
    for (int id = 0; id < 64; ++id) {
        PushPlayer(L, static_cast<GameCore::PlayerTypes>(id));
        lua_rawseti(L, -2, id);
    }

    lua_getglobal(L, "Teams");
    lua_pop(L, 1);
    if (!lua_isnil(L, -1)) return 0;

    lua_createtable(L, 0, 0);
    lua_pushvalue(L, -1);
    lua_setglobal(L, "Teams");
    const auto& players = GameCore::Context::Globals::GetPlayerManager().GetWasEverAlive();
    auto player = players.begin();
    const auto end = players.end();
    for (; player != end; ++player) {
        const int team = static_cast<int>((*player)->GetTeam());
        lua_rawgeti(L, -1, team);
        if (lua_isnil(L, -1)) {
            lua_pop(L, 1);
            lua_createtable(L, 0, 0);
            lua_pushvalue(L, -1);
            lua_rawseti(L, -3, team);
        }
        lua_pushinteger(L, static_cast<int>((*player)->GetID()));
        lua_rawseti(L, -2, static_cast<int>(lua_objlen(L, -2)) + 1);
        lua_pop(L, 1);
    }
    return 0;
}

// Linux XP2 RVA 0x2cd2900
int32 IPlayer::lGetStartingPlot(lua_State* L) {
    auto* player = GetPlayerInstance(L);
    if (player) {
        const auto* map = GameCore::Context::Globals::GetMap();
        const auto* plot = map->GetPlot(player->GetStartingValues().GetLocation());
        ScopedInstance<IMapPlot, GameCore::Map::Plot::Instance>::Push(
            L, const_cast<GameCore::Map::Plot::Instance*>(plot));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cd2960
int32 IPlayer::lSetStartingPlot(lua_State* L) {
    auto* player = GetPlayerInstance(L);
    auto* plot = ScopedInstance<IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(L, 2, true);
    if (player) {
        player->EditStartingValues().SetLocation(*player, plot->GetLocation());
    }
    return 0;
}

// Linux XP2 RVA 0x2cd1d00
void IPlayer::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetID, 0, "lGetID", 0);
    lua_setfield(L, t, "GetID");
    hks_pushnamedcclosure(L, lGetComponentID, 0, "lGetComponentID", 0);
    lua_setfield(L, t, "GetComponentID");
    hks_pushnamedcclosure(L, lGetTeam, 0, "lGetTeam", 0);
    lua_setfield(L, t, "GetTeam");
    hks_pushnamedcclosure(L, lGetCities, 0, "lGetCities", 0);
    lua_setfield(L, t, "GetCities");
    hks_pushnamedcclosure(L, lGetDistricts, 0, "lGetDistricts", 0);
    lua_setfield(L, t, "GetDistricts");
    hks_pushnamedcclosure(L, lGetUnits, 0, "lGetUnits", 0);
    lua_setfield(L, t, "GetUnits");
    hks_pushnamedcclosure(L, lGetTechs, 0, "lGetTechs", 0);
    lua_setfield(L, t, "GetTechs");
    hks_pushnamedcclosure(L, lGetTrade, 0, "lGetTrade", 0);
    lua_setfield(L, t, "GetTrade");
    hks_pushnamedcclosure(L, lGetStats, 0, "lGetStats", 0);
    lua_setfield(L, t, "GetStats");
    hks_pushnamedcclosure(L, lGetTreasury, 0, "lGetTreasury", 0);
    lua_setfield(L, t, "GetTreasury");
    hks_pushnamedcclosure(L, lGetCulture, 0, "lGetCulture", 0);
    lua_setfield(L, t, "GetCulture");
    hks_pushnamedcclosure(L, lGetDiplomacy, 0, "lGetDiplomacy", 0);
    lua_setfield(L, t, "GetDiplomacy");
    hks_pushnamedcclosure(L, lGetReligion, 0, "lGetReligion", 0);
    lua_setfield(L, t, "GetReligion");
    hks_pushnamedcclosure(L, lGetResources, 0, "lGetResources", 0);
    lua_setfield(L, t, "GetResources");
    hks_pushnamedcclosure(L, lGetGreatPeoplePoints, 0, "lGetGreatPeoplePoints", 0);
    lua_setfield(L, t, "GetGreatPeoplePoints");
    hks_pushnamedcclosure(L, lGetInfluence, 0, "lGetInfluence", 0);
    lua_setfield(L, t, "GetInfluence");
    hks_pushnamedcclosure(L, lGetEras, 0, "lGetEras", 0);
    lua_setfield(L, t, "GetEras");
    hks_pushnamedcclosure(L, lGetAi_Diplomacy, 0, "lGetAi_Diplomacy", 0);
    lua_setfield(L, t, "GetAi_Diplomacy");
    hks_pushnamedcclosure(L, lGetAi_Military, 0, "lGetAi_Military", 0);
    lua_setfield(L, t, "GetAi_Military");
    hks_pushnamedcclosure(L, lGetAi_Religion, 0, "lGetAi_Religion", 0);
    lua_setfield(L, t, "GetAi_Religion");
    hks_pushnamedcclosure(L, lGetStartingPlot, 0, "lGetStartingPlot", 0);
    lua_setfield(L, t, "GetStartingPlot");
    hks_pushnamedcclosure(L, lSetStartingPlot, 0, "lSetStartingPlot", 0);
    lua_setfield(L, t, "SetStartingPlot");
    hks_pushnamedcclosure(L, lIsInitialized, 0, "lIsInitialized", 0);
    lua_setfield(L, t, "IsInitialized");
    hks_pushnamedcclosure(L, lIsHuman, 0, "lIsHuman", 0);
    lua_setfield(L, t, "IsHuman");
    hks_pushnamedcclosure(L, lIsBarbarian, 0, "lIsBarbarian", 0);
    lua_setfield(L, t, "IsBarbarian");
    hks_pushnamedcclosure(L, lIsTurnActive, 0, "lIsTurnActive", 0);
    lua_setfield(L, t, "IsTurnActive");
    hks_pushnamedcclosure(L, lIsTurnActiveComplete, 0, "lIsTurnActiveComplete", 0);
    lua_setfield(L, t, "IsTurnActiveComplete");
    hks_pushnamedcclosure(L, lIsAlive, 0, "lIsAlive", 0);
    lua_setfield(L, t, "IsAlive");
    hks_pushnamedcclosure(L, lWasEverAlive, 0, "lWasEverAlive", 0);
    lua_setfield(L, t, "WasEverAlive");
    hks_pushnamedcclosure(L, lIsMajor, 0, "lIsMajor", 0);
    lua_setfield(L, t, "IsMajor");
    hks_pushnamedcclosure(L, lGetScore, 0, "lGetScore", 0);
    lua_setfield(L, t, "GetScore");
    hks_pushnamedcclosure(L, lGetEra, 0, "lGetEra", 0);
    lua_setfield(L, t, "GetEra");
    hks_pushnamedcclosure(L, lGrantYield, 0, "lGrantYield", 0);
    lua_setfield(L, t, "GrantYield");
    hks_pushnamedcclosure(L, lGrantWMDs, 0, "lGrantWMDs", 0);
    lua_setfield(L, t, "GrantWMDs");
    hks_pushnamedcclosure(L, lGetWMDs, 0, "lGetWMDs", 0);
    lua_setfield(L, t, "GetWMDs");
    hks_pushnamedcclosure(L, lGetScoringScenario1, 0, "lGetScoringScenario1", 0);
    lua_setfield(L, t, "GetScoringScenario1");
    hks_pushnamedcclosure(L, lGetScoringScenario2, 0, "lGetScoringScenario2", 0);
    lua_setfield(L, t, "GetScoringScenario2");
    hks_pushnamedcclosure(L, lGetScoringScenario3, 0, "lGetScoringScenario3", 0);
    lua_setfield(L, t, "GetScoringScenario3");
    hks_pushnamedcclosure(L, lChangeScoringScenario1, 0, "lChangeScoringScenario1", 0);
    lua_setfield(L, t, "ChangeScoringScenario1");
    hks_pushnamedcclosure(L, lChangeScoringScenario2, 0, "lChangeScoringScenario2", 0);
    lua_setfield(L, t, "ChangeScoringScenario2");
    hks_pushnamedcclosure(L, lChangeScoringScenario3, 0, "lChangeScoringScenario3", 0);
    lua_setfield(L, t, "ChangeScoringScenario3");
    hks_pushnamedcclosure(L, lSetScoringScenario1, 0, "lSetScoringScenario1", 0);
    lua_setfield(L, t, "SetScoringScenario1");
    hks_pushnamedcclosure(L, lSetScoringScenario2, 0, "lSetScoringScenario2", 0);
    lua_setfield(L, t, "SetScoringScenario2");
    hks_pushnamedcclosure(L, lSetScoringScenario3, 0, "lSetScoringScenario3", 0);
    lua_setfield(L, t, "SetScoringScenario3");
    hks_pushnamedcclosure(L, lGetProperty, 0, "lGetProperty", 0);
    lua_setfield(L, t, "GetProperty");
    hks_pushnamedcclosure(L, lSetProperty, 0, "lSetProperty", 0);
    lua_setfield(L, t, "SetProperty");
    hks_pushnamedcclosure(L, lAttachModifierByID, 0, "lAttachModifierByID", 0);
    lua_setfield(L, t, "AttachModifierByID");
}

// Linux XP2 RVA 0x2cd2fd0
int32 IPlayer::lAttachModifierByID(lua_State* L) {
    auto* player = GetPlayerInstance(L);
    if (player) {
        std::string modifierId(lua_tostring(L, 2));
        auto* gameEffects = GameCore::Context::Globals::GetGame()->GetGameEffects();
        if (gameEffects) {
            const auto object = GameEffects::MakeObject(player);
            const GameEffects::AttachModifierResult result =
                gameEffects->GetModifierSystem().AttachModifier(object, modifierId, true);
            if (result.Code == GameEffects::AttachModifierResultCode::Success) {
                lua_pushinteger(L, result.Modifier->GetInstanceId());
                return 1;
            }
        }
    }
    lua_pushinteger(L, -1);
    return 1;
}

// Linux XP2 RVA 0x2cd3110
void IPlayer::PushPlayer(lua_State* L, GameCore::PlayerTypes ePlayer) {
    Push(L, &GetPlayerReference(ePlayer));
}

// Linux XP2 RVA 0x2cd3220
GameCore::PlayerTypes IPlayer::GetPlayerID(lua_State* L, int iIndex) {
    if (CheckScopedInstanceType(L, iIndex, GetTypeName()))
        return GetInstance(L, iIndex, true)->m_id;
    return static_cast<PlayerTypes>(lua_isnumber(L, iIndex) ? lua_tointeger(L, iIndex) : -1);
}

// Linux XP2 RVA 0x2cd3280
PlayerReference& IPlayer::GetPlayerReference(PlayerTypes ePlayer) {
    if (ePlayer == PlayerTypes::OBSERVER_ID) return ms_kObserverReference;

    // XP2 uses the live ID slot itself as the Lua handle, even when the slot is empty.
    C6_ASSERT(sizeof(PlayerReference) == sizeof(PlayerTypes));
    C6_ASSERT(alignof(PlayerReference) == alignof(PlayerTypes));
    const auto* ids = Player::Manager::GetInstance().GetPlayerToID();
    auto& id = const_cast<PlayerTypes&>(ids[static_cast<int>(ePlayer)]);
    return reinterpret_cast<PlayerReference&>(id);
}

// Linux XP2 RVA 0x2cd29d0
int32 IPlayer::lIsInitialized(lua_State* L) {
    const auto* player = GetPlayerInstance(L);
    lua_pushboolean(L, player ? player->IsInitialized() : false);
    return 1;
}

// Linux XP2 RVA 0x2cd2af0
int32 IPlayer::lWasEverAlive(lua_State* L) {
    const auto* player = GetPlayerInstance(L);
    lua_pushboolean(L, player ? player->WasEverAlive() : false);
    return 1;
}

// Linux XP2 RVA 0x2cd2560
int32 IPlayer::lGetComponentID(lua_State* L) {
    const auto* player = GetPlayerInstance(L);
    ::Lua::Details::Push(L, player->GetComponentID());
    return 1;
}

// Linux XP2 RVA 0x2cd2600
int32 IPlayer::lGetDistricts(lua_State* L) {
    auto* player = GetPlayerInstance(L);
    if (player) {
        IPlayerDistricts::Push(L, &player->EditDistricts());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cd2660
int32 IPlayer::lGetTechs(lua_State* L) {
    auto* player = GetPlayerInstance(L);
    if (player) {
        IPlayerTechs::Push(L, &player->EditTechs());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cd2690
int32 IPlayer::lGetTrade(lua_State* L) {
    auto* player = GetPlayerInstance(L);
    if (player) {
        IPlayerTrade::Push(L, &player->EditTrade());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cd26f0
int32 IPlayer::lGetTreasury(lua_State* L) {
    auto* player = GetPlayerInstance(L);
    if (player) {
        IPlayerTreasury::Push(L, &player->EditTreasury());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cd2750
int32 IPlayer::lGetDiplomacy(lua_State* L) {
    auto* player = GetPlayerInstance(L);
    if (player) {
        IPlayerDiplomacy::Push(L, &player->EditDiplomacy());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cd2720
int32 IPlayer::lGetCulture(lua_State* L) {
    auto* player = GetPlayerInstance(L);
    if (player) {
        IPlayerCulture::Push(L, &player->EditCulture());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cd2780
int32 IPlayer::lGetReligion(lua_State* L) {
    auto* player = GetPlayerInstance(L);
    if (player) {
        IPlayerReligion::Push(L, &player->EditReligion());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cd27b0
int32 IPlayer::lGetResources(lua_State* L) {
    auto* player = GetPlayerInstance(L);
    if (player) {
        IPlayerResources::Push(L, &player->EditResources());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cd26c0
int32 IPlayer::lGetStats(lua_State* L) {
    auto* player = GetPlayerInstance(L);
    if (player) {
        IPlayerStats::Push(L, &player->EditStats());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cd27e0
int32 IPlayer::lGetGreatPeoplePoints(lua_State* L) {
    auto* player = GetPlayerInstance(L);
    if (player) {
        IPlayerGreatPeoplePoints::Push(L, &player->EditGreatPeoplePoints());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cd2810
int32 IPlayer::lGetInfluence(lua_State* L) {
    auto* player = GetPlayerInstance(L);
    if (player) {
        IPlayerInfluence::Push(L, &player->EditInfluence());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cd2840
int32 IPlayer::lGetEras(lua_State* L) {
    auto* player = GetPlayerInstance(L);
    if (player) {
        IPlayerEras::Push(L, &player->EditEras());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cd2530
int32 IPlayer::lGetID(lua_State* L) {
    auto* player = GetPlayerInstance(L);
    int value = (player) ? int(player->GetID()) : -1;
    lua_pushinteger(L, value);
    return 1;
}

// Linux XP2 RVA 0x2cd25a0
int32 IPlayer::lGetTeam(lua_State* L) {
    auto* player = GetPlayerInstance(L);
    int value = (player) ? int(player->GetTeam()) : -1;
    lua_pushinteger(L, value);
    return 1;
}

// Linux XP2 RVA 0x2cd2a00
int32 IPlayer::lIsHuman(lua_State* L) {
    auto* player = GetPlayerInstance(L);
    lua_pushboolean(L, player ? player->IsHuman() : false);
    return 1;
}

// Linux XP2 RVA 0x2cd2a30
int32 IPlayer::lIsBarbarian(lua_State* L) {
    auto* player = GetPlayerInstance(L);
    lua_pushboolean(L, player ? player->IsBarbarian() : false);
    return 1;
}

// Linux XP2 RVA 0x2cd2a60
int32 IPlayer::lIsTurnActive(lua_State* L) {
    auto* player = GetPlayerInstance(L);
    lua_pushboolean(L, player ? player->IsTurnActive() : false);
    return 1;
}

// Linux XP2 RVA 0x2cd2a90
int32 IPlayer::lIsTurnActiveComplete(lua_State* L) {
    auto* player = GetPlayerInstance(L);
    lua_pushboolean(L, player ? player->IsTurnActiveComplete() : false);
    return 1;
}

// Linux XP2 RVA 0x2cd2ac0
int32 IPlayer::lIsAlive(lua_State* L) {
    auto* player = GetPlayerInstance(L);
    lua_pushboolean(L, player ? player->IsAlive() : false);
    return 1;
}

// Linux XP2 RVA 0x2cd2b20
int32 IPlayer::lIsMajor(lua_State* L) {
    auto* player = GetPlayerInstance(L);
    lua_pushboolean(L, player ? player->IsMajor() : false);
    return 1;
}

// Linux XP2 RVA 0x2cd2b50
int32 IPlayer::lGetScore(lua_State* L) {
    auto* player = GetPlayerInstance(L);
    lua_pushinteger(L, player ? int(player->GetScore()) : 0);
    return 1;
}

// Linux XP2 RVA 0x2cd2b80
int32 IPlayer::lGetEra(lua_State* L) {
    auto* player = GetPlayerInstance(L);
    int value = (player) ? int(player->GetEra()) : -1;
    lua_pushinteger(L, value);
    return 1;
}

// Linux XP2 RVA 0x2cd2c90
int32 IPlayer::lGetScoringScenario1(lua_State* L) {
    auto* player = GetPlayerInstance(L);
    lua_pushinteger(L, player ? int(player->GetScoringScenario1()) : 0);
    return 1;
}

// Linux XP2 RVA 0x2cd2cc0
int32 IPlayer::lGetScoringScenario2(lua_State* L) {
    auto* player = GetPlayerInstance(L);
    lua_pushinteger(L, player ? int(player->GetScoringScenario2()) : 0);
    return 1;
}

// Linux XP2 RVA 0x2cd2cf0
int32 IPlayer::lGetScoringScenario3(lua_State* L) {
    auto* player = GetPlayerInstance(L);
    lua_pushinteger(L, player ? int(player->GetScoringScenario3()) : 0);
    return 1;
}

// Linux XP2 RVA 0x2cd2d20
int32 IPlayer::lChangeScoringScenario1(lua_State* L) {
    GetPlayerInstance(L)->ChangeScoringScenario1(luaL_optinteger(L, 2, 0));
    return 1;
}

// Linux XP2 RVA 0x2cd2d60
int32 IPlayer::lChangeScoringScenario2(lua_State* L) {
    GetPlayerInstance(L)->ChangeScoringScenario2(luaL_optinteger(L, 2, 0));
    return 1;
}

// Linux XP2 RVA 0x2cd2da0
int32 IPlayer::lChangeScoringScenario3(lua_State* L) {
    GetPlayerInstance(L)->ChangeScoringScenario3(luaL_optinteger(L, 2, 0));
    return 1;
}

// Linux XP2 RVA 0x2cd2de0
int32 IPlayer::lSetScoringScenario1(lua_State* L) {
    if (auto* player = GetPlayerInstance(L)) {
        const unsigned value = luaL_optinteger(L, 2, 0);
        player->ChangeScoringScenario1(int(value - unsigned(player->GetScoringScenario1())));
    }
    return 1;
}

// Linux XP2 RVA 0x2cd2e30
int32 IPlayer::lSetScoringScenario2(lua_State* L) {
    if (auto* player = GetPlayerInstance(L)) {
        const unsigned value = luaL_optinteger(L, 2, 0);
        player->ChangeScoringScenario2(int(value - unsigned(player->GetScoringScenario2())));
    }
    return 1;
}

// Linux XP2 RVA 0x2cd2e80
int32 IPlayer::lSetScoringScenario3(lua_State* L) {
    if (auto* player = GetPlayerInstance(L)) {
        const unsigned value = luaL_optinteger(L, 2, 0);
        player->ChangeScoringScenario3(int(value - unsigned(player->GetScoringScenario3())));
    }
    return 1;
}

// Linux XP2 RVA 0x2cd3130
Player::Instance* IPlayer::GetPlayerInstance(lua_State* L) {
    if (!Player::Manager::GetInstance().IsInitialized()) return nullptr;
    const auto* ref = GetInstance(L, 1, true);
    if (!ref) return nullptr;
    const auto id = ref->m_id;
    if (!Player::Manager::GetInstance().IsValid(id)) return nullptr;
    return &Player::Manager::GetInstance().GetPlayer(id);
}

// Linux XP2 RVA 0x2cd3190
const Player::Instance* IPlayer::GetPlayerInstance(lua_State* L, int index) {
    if (Player::Manager::GetInstance().IsInitialized()) {
        PlayerTypes id = PlayerTypes(-1);
        if (CheckScopedInstanceType(L, index, GetTypeName()))
            id = GetInstance(L, index, true)->m_id;
        else if (lua_isnumber(L, index))
            id = PlayerTypes(lua_tointeger(L, index));
        if (!Player::Manager::GetInstance().IsValid(id)) return nullptr;
        return &Player::Manager::GetInstance().GetPlayer(id);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2cd2ed0
int32 IPlayer::lGetProperty(lua_State* L) {
    return Utility::GetProperty(L, 2, GetPlayerInstance(L)->GetDynamicProperties());
}

// Linux XP2 RVA 0x2cd25d0
int32 IPlayer::lGetCities(lua_State* L) {
    auto* player = GetPlayerInstance(L);
    if (player) {
        IPlayerCities::Push(L, &player->EditCities());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cd2630
int32 IPlayer::lGetUnits(lua_State* L) {
    auto* player = GetPlayerInstance(L);
    if (player) {
        IPlayerUnits::Push(L, &player->EditUnits());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cd2bb0
int32 IPlayer::lGrantYield(lua_State* L) {
    auto* player = GetPlayerInstance(L);
    const auto yield = YieldTypes(lua_tointeger(L, 2));
    const int amount = lua_tointeger(L, 3);
    if (int(yield) != -1) player->GrantYield(yield, FixedPointT<8>(amount));
    return 0;
}

// Linux XP2 RVA 0x2cd2f00
int32 IPlayer::lSetProperty(lua_State* L) {
    auto* player = GetPlayerInstance(L);
    uint key;
    const auto result = Utility::SetProperty(L, 2, player->EditDynamicProperties(), &key);
    if (result == Utility::PropertyResult::Updated || result == Utility::PropertyResult::Removed) {
        Reporting::Event::Send(0x153e72c2u,
            Reporting::Value(0xf06a2af2u, int(player->GetID())),
            Reporting::Value(0xd6fcf3e4u, key));
    }
    return 0;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd2870
int32 IPlayer::lGetAi_Diplomacy(lua_State * L) {
    auto* playerInstance = GetPlayerInstance(L);
    if (playerInstance) {
        GameCore::Lua::IAiDiplomacy::Push(L, &playerInstance->GetDiplomaticAI());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cd28a0
int32 IPlayer::lGetAi_Military(lua_State * L) {
    auto* playerInstance = GetPlayerInstance(L);
    if (playerInstance) {
        GameCore::Lua::IAiMilitary::Push(L, &playerInstance->GetMilitaryAI());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cd28d0
int32 IPlayer::lGetAi_Religion(lua_State * L) {
    auto* playerInstance = GetPlayerInstance(L);
    if (playerInstance) {
        GameCore::Lua::IAiReligious::Push(L, &playerInstance->GetReligiousAI());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cd2c60
int32 IPlayer::lGetWMDs(lua_State * L) {
    auto* playerInstance = GetPlayerInstance(L);
    if (playerInstance) {
        GameCore::Lua::IPlayerWMDs::Push(L, &playerInstance->EditWMDs());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cd2c10
int32 IPlayer::lGrantWMDs(lua_State * L) {
    auto* playerInstance = GetPlayerInstance(L);
    const auto value = lua_tointeger(L, 2);
    const auto value2 = lua_tointeger(L, 3);
    if (value != -1) {
        auto& wMDs = playerInstance->EditWMDs();
        wMDs.ChangeWeaponCount(static_cast<GameCore::WMDTypes>(value), value2);
        return 0;
    }
    return 0;
}

} // namespace GameCore::Lua
