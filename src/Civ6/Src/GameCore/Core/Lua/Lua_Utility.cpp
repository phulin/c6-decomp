#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Reconstruction/inc/Lua/Details/Functions.hpp"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Lua/Lua_Types.parts/Table.inl"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "au/Lua/Details/Functions.cpp.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_District_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IDistrict.h"
#include "Reconstruction/src/GameCore/Interfaces/IScriptSystem1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MakeTradeRoute.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.parts/ScopedVirtualInstance.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Lua/Utility/Functions.cpp.h"

namespace Lua::Details {

// Linux XP2 RVA 0x2ce74f0
template<>
GameCore::PlotCoord Get<GameCore::PlotCoord>(lua_State* L, int index) {
    Table table(L, index);
    if (table.Valid()) return GameCore::PlotCoord(table["x"], table["y"]);
    return GameCore::PlotCoord(0, 0);
}

// Linux XP2 RVA 0x2ce75d0
void Push(lua_State* L, const GameCore::PlotCoord& value) {
    lua_createtable(L, 0, 2);
    Table table(L, -1);
    table["x"] = value.x;
    table["y"] = value.y;
}

// Linux XP2 RVA 0x2ce76a0
void Push(lua_State* L, const GameCore::Player::ComponentID& value) {
    lua_createtable(L, 0, 3);
    lua_pushinteger(L, static_cast<int>(value.GetPlayer()));
    lua_setfield(L, -2, "player");
    lua_pushinteger(L, value.GetType());
    lua_setfield(L, -2, "type");
    lua_pushinteger(L, value.GetID());
    lua_setfield(L, -2, "id");
}

// Linux XP2 RVA 0x2ce7730
void Push(lua_State* L, const ::String::Basic& value) {
    Push(L, value.c_str());
}

// Linux XP2 RVA 0x2ce7760
template<>
GameCore::Player::ComponentID Get<GameCore::Player::ComponentID>(lua_State* L, int index) {
    GameCore::Player::ComponentID value;
    Get(L, &value, index);
    return value;
}

// Linux XP2 RVA 0x2ce7790
bool Get(lua_State* L, GameCore::Player::ComponentID* value, int index) {
    if (lua_istable(L, index)) {
        lua_getfield(L, index, "player");
        const auto player = static_cast<GameCore::PlayerTypes>(lua_tointeger(L, -1));
        lua_pop(L, 1);
        lua_getfield(L, index, "type");
        const auto type = static_cast<GameCore::Player::ComponentID::Type>(lua_tointeger(L, -1));
        lua_pop(L, 1);
        lua_getfield(L, index, "id");
        const auto id = lua_tointeger(L, -1);
        lua_pop(L, 1);
        value->SetPlayer(player);
        value->SetID(id);
        value->SetType(type);
        return true;
    }
    return false;
}

} // namespace Lua::Details

#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Reconstruction/src/GameCore/Lua/API.hpp"

namespace GameCore {

// Linux XP2 RVA 0x2ce7870
bool luaL_optbool(lua_State* L, int index, bool defaultValue) {
    if (lua_type(L, index) <= 0) return defaultValue;
    return lua_toboolean(L, index);
}

} // namespace GameCore

namespace Platform { int _stricmp(const char*, const char*); }

namespace GameCore::Lua::Utility {

// Linux XP2 RVA 0x2c9b170
int GetProperty(lua_State* L, int index, const PropertyMap& properties) {
    unsigned int key = 0;
    if (lua_isnumber(L, index)) {
        key = static_cast<unsigned int>(lua_tointeger(L, index));
    } else if (lua_isstring(L, index)) {
        const char* name = lua_tostring(L, index);
        if (!*name) return 0;
        key = properties.GetManager()->CreateKey(name);
    }

    const Data::TypedVariant* value = properties.FindVariant(key);
    if (value) {
        Context::Globals::GetScriptSystem()->PushDataVariantValue(L, *value);
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2c9b200
PropertyResult SetProperty(lua_State* L, int index, PropertyMap& properties, unsigned int* outKey) {
    unsigned int key;
    if (lua_isnumber(L, index)) {
        key = static_cast<unsigned int>(lua_tointeger(L, index));
    } else if (lua_isstring(L, index)) {
        if (!*lua_tostring(L, index)) return PropertyResult::MissingKey;
        key = properties.EditManager()->RegisterKey(lua_tostring(L, index));
    } else {
        return PropertyResult::InvalidKey;
    }

    if (key + 1 <= 1) return PropertyResult::InvalidKey;
    if (outKey) *outKey = key;
    if (lua_type(L, index + 1) <= 0)
        return properties.RemoveVariant(key) ? PropertyResult::Removed : PropertyResult::Success;

    Data::TypedVariant* value = properties.CreateVariant(
        key, Data::VariantValueType::dvt_None, Data::VariantModifierType::dvt_NoModifiers);
    auto* scriptSystem = Context::Globals::GetScriptSystem();
    scriptSystem->ToVariantValue(L, value, properties.EditManager(), index + 1);
    return PropertyResult::Updated;
}

// Linux XP2 RVA 0x2ce78b0
bool CallHook(GameCore::Interfaces::IScriptSystem1* pkScriptSystem,
              const char* szName,
              GameCore::Interfaces::IScriptSystemArgs1* args,
              bool& value) {
    const bool hasGameCoreLock = GameCore::Context::Globals::GetEngineUtility()->HasGameCoreLock();
    if (hasGameCoreLock)
        GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    const bool result = pkScriptSystem->CallHook(szName, args, value);
    if (hasGameCoreLock)
        GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
    return result;
}

// Linux XP2 RVA 0x2ce7930
bool CallProcessor(GameCore::Interfaces::IScriptSystem1* pkScriptSystem,
                   const char* szName,
                   GameCore::Interfaces::IScriptSystemArgs1* args,
                   ::Data::TypedVariantMap& value) {
    const bool hasGameCoreLock = GameCore::Context::Globals::GetEngineUtility()->HasGameCoreLock();
    if (hasGameCoreLock)
        GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    const bool result = pkScriptSystem->CallProcessor(szName, args, value);
    if (hasGameCoreLock)
        GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
    return result;
}

// Linux XP2 RVA 0x2ce79b0
bool CallTestAll(GameCore::Interfaces::IScriptSystem1* pkScriptSystem,
                 const char* szName,
                 GameCore::Interfaces::IScriptSystemArgs1* args,
                 bool& value) {
    const bool hasGameCoreLock = GameCore::Context::Globals::GetEngineUtility()->HasGameCoreLock();
    if (hasGameCoreLock)
        GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    const bool result = pkScriptSystem->CallTestAll(szName, args, value);
    if (hasGameCoreLock)
        GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
    return result;
}

// Linux XP2 RVA 0x2ce7a30
bool CallTestAny(GameCore::Interfaces::IScriptSystem1* pkScriptSystem,
                 const char* szName,
                 GameCore::Interfaces::IScriptSystemArgs1* args,
                 bool& value) {
    const bool hasGameCoreLock = GameCore::Context::Globals::GetEngineUtility()->HasGameCoreLock();
    if (hasGameCoreLock)
        GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    const bool result = pkScriptSystem->CallTestAny(szName, args, value);
    if (hasGameCoreLock)
        GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
    return result;
}

// Linux XP2 RVA 0x2ce7bb0
bool SendLuaEvent(GameCore::Interfaces::IScriptSystem1* pkScriptSystem,
                  GameCore::Interfaces::IScriptSystem1::EventTarget target,
                  const char* szName,
                  GameCore::Interfaces::IScriptSystemArgs1* args) {
    const bool hasGameCoreLock = GameCore::Context::Globals::GetEngineUtility()->HasGameCoreLock();
    if (hasGameCoreLock)
        GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    const bool result = pkScriptSystem->SendLuaEvent(target, szName, args);
    if (hasGameCoreLock)
        GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
    return result;
}

// Linux XP2 RVA 0x2ce7c20
bool GetPlotIndex(lua_State * L, int * piPlotIndex, int iParamIndex, int iExtraParameters, int * piNextParamIndex) {
    return IMapPlot::GetPlotIndex(L, piPlotIndex, iParamIndex, iExtraParameters, piNextParamIndex);
}

// Linux XP2 RVA 0x2ce7c50
GameCore::Unit::Instance* GetUnitInstance(lua_State* L, int iParamIndex) {
    if (CheckScopedInstanceType(L, iParamIndex, IUnit::GetTypeName()))
        return IUnit::GetInstance(L, iParamIndex, true);
    Player::ComponentID id;
    if (::Lua::Details::Get(L, &id, iParamIndex) && id.IsValid() && id.GetType() == Player::ComponentID::UNIT)
        return Context::Globals::GetPlayer(id.GetPlayer()).GetUnits().Find(id.GetID());
    return nullptr;
}

// Linux XP2 RVA 0x2ce7c30
bool GetPlotLocation(lua_State* L, GameCore::PlotCoord* pPlotLocation, int iParamIndex,
                     int iExtraParameters, int* piNextParamIndex) {
    return IMapPlot::GetPlotLocation(L, pPlotLocation, iParamIndex,
                                     iExtraParameters, piNextParamIndex);
}

// Linux XP2 RVA 0x2ce8290
GameCore::PlayerTypes GetPlayerID(lua_State * L, int iParamIndex) {
    if (CheckScopedInstanceType(L, iParamIndex, IPlayer::GetTypeName()))
        return IPlayer::GetInstance(L, iParamIndex, true)->m_id;
    return static_cast<PlayerTypes>(lua_isnumber(L, iParamIndex) ? lua_tointeger(L, iParamIndex) : -1);
}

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

// Linux XP2 RVA 0x2ce7ef0
Player::DistrictID GetDistrictID(lua_State* L, int first, int trailing, int* next) {
    if (auto* district = IDistrict::GetInstance(L, first, false)) {
        if (next) *next = first + 1;
        return district->GetComponentID();
    }
    if (auto* district = Cache::Lua::IDistrict::GetInstance(L, first, false)) {
        if (next) *next = first + 1;
        return district->GetComponentID();
    }
    Player::ComponentID key;
    if (::Lua::Details::Get(L, &key, first)) {
        if (next) *next = first + 1;
        if (key.IsValid() && key.GetType() == Player::ComponentID::DISTRICT) {
            const auto player = key.GetPlayer();
            return {player, key.GetID()};
        }
    } else if (lua_gettop(L) + 1 - first - trailing == 2) {
        const auto player = static_cast<PlayerTypes>(lua_tointeger(L, first));
        const auto id = static_cast<unsigned>(lua_tointeger(L, first + 1));
        if (next) *next = first + 2;
        return {player, id};
    }
    return {};
}

// Linux XP2 RVA 0x2ce7c40
bool GetPlotInstance(lua_State* L, const Map::Plot::Instance** plot, int first, int trailing, int* next) {
    return IMapPlot::GetPlotInstance(L, plot, first, trailing, next);
}

// Linux XP2 RVA 0x2ce7d10
Player::UnitID GetUnitID(lua_State* L, int first, int trailing, int* next) {
    if (CheckScopedInstanceType(L, first, IUnit::GetTypeName())) {
        auto* unit = IUnit::GetInstance(L, first, true);
        if (next) *next = first + 1;
        if (unit) return unit->GetComponentID();
        return {};
    }
    Player::ComponentID key;
    if (::Lua::Details::Get(L, &key, first)) {
        if (next) *next = first + 1;
        if (key.IsValid() && key.GetType() == Player::ComponentID::UNIT) {
            const auto player = key.GetPlayer();
            return {player, key.GetID()};
        }
    } else if (lua_gettop(L) + 1 - first - trailing == 2) {
        const auto player = static_cast<PlayerTypes>(lua_tointeger(L, first));
        const auto id = static_cast<unsigned>(lua_tointeger(L, first + 1));
        if (next) *next = first + 2;
        return {player, id};
    }
    return {};
}

// Linux XP2 RVA 0x2ce7e30
District::Instance* GetDistrictInstance(lua_State* L, int index) {
    if (CheckScopedInstanceType(L, index, IDistrict::GetTypeName()))
        return IDistrict::GetInstance(L, index, true);
    Player::ComponentID id;
    if (::Lua::Details::Get(L, &id, index) && id.IsValid() && id.GetType() == Player::ComponentID::DISTRICT)
        return Context::Globals::GetPlayer(id.GetPlayer()).GetDistricts().Find(id.GetID());
    return nullptr;
}

// Linux XP2 RVA 0x2ce8210
Player::Instance* GetPlayerInstance(lua_State* L, int index) {
    PlayerTypes player = PlayerTypes::NO_PLAYER;
    if (CheckScopedInstanceType(L, index, IPlayer::GetTypeName()))
        player = IPlayer::GetInstance(L, index, true)->m_id;
    else if (lua_isnumber(L, index))
        player = static_cast<PlayerTypes>(lua_tointeger(L, index));
    if (Player::Manager::GetInstance().IsValid(player))
        return &Player::Manager::GetInstance().GetPlayer(player);
    return nullptr;
}

// Linux XP2 RVA 0x2ce84c0
void TableToTypedVariantMap(lua_State* L, int index, ::Data::TypedVariantMap* map) {
    Context::Globals::GetScriptSystem()->TableToTypedVariantMap(L, index, map);
}

// Linux XP2 RVA 0x2ce84f0
void TableToTypedVariantMap(lua_State* L, int index, ::Data::TypedVariantVectorMap* map) {
    Context::Globals::GetScriptSystem()->TableToTypedVariantMap(L, index, map);
}

// Linux XP2 RVA 0x2ce8600
bool StringParamEquals(lua_State* L, int index, const char* expected, bool caseSensitive) {
    if (expected && lua_gettop(L) >= index) {
        if (const char* value = lua_tostring(L, index))
            return (caseSensitive ? Platform::strcmp(value, expected) : Platform::_stricmp(value, expected)) == 0;
    }
    return false;
}

// Linux XP2 RVA 0x2ce8660
bool AnyStringParamEquals(lua_State* L, int first, const char* expected, bool caseSensitive) {
    const int count = lua_gettop(L);
    for (int i = first; i <= count; ++i)
        if (StringParamEquals(L, i, expected, caseSensitive)) return true;
    return false;
}

// Linux XP2 RVA 0x2ce86c0
bool GetTableNumberOrHashValue(lua_State* L, int index, const char* field, int& value) {
    lua_getfield(L, index, field);
    bool present = false;
    if (lua_type(L, -1) > LUA_TNIL) {
        if (lua_isnumber(L, -1)) {
            value = lua_tointeger(L, -1);
        } else {
            // XP2 leaves a present but invalid field on the stack.
            if (!lua_isstring(L, -1)) return false;
            const char* text = lua_tostring(L, -1);
            if (!*text) return false;
            value = Utilities::MakeHash(text);
        }
        present = true;
    }
    lua_pop(L, 1);
    return present;
}

// Linux XP2 RVA 0x2ce8750
bool GetTableValue(lua_State* L, int index, const char* field, int& value) {
    lua_getfield(L, index, field);
    bool present = false;
    if (lua_type(L, -1) > LUA_TNIL) {
        value = lua_tointeger(L, -1);
        present = true;
    }
    lua_pop(L, 1);
    return present;
}

// Linux XP2 RVA 0x2ce87a0
bool GetTableValue(lua_State* L, int index, const char* field, float& value) {
    lua_getfield(L, index, field);
    bool present = false;
    if (lua_type(L, -1) > LUA_TNIL) {
        value = static_cast<float>(lua_tonumber(L, -1));
        present = true;
    }
    lua_pop(L, 1);
    return present;
}

// Linux XP2 RVA 0x2ce8800
bool GetTableValue(lua_State* L, int index, const char* field, bool& value) {
    lua_getfield(L, index, field);
    bool present = false;
    if (lua_type(L, -1) > LUA_TNIL) {
        value = lua_toboolean(L, -1);
        present = true;
    }
    lua_pop(L, 1);
    return present;
}

// Linux XP2 RVA 0x2ce80e0
Player::CityID GetCityID(lua_State* L, int first, int trailing, int* next) {
    if (auto* city = ICity::GetInstance(L, first, false)) {
        if (next) *next = first + 1;
        return city->GetComponentID();
    }
    if (auto* city = Cache::Lua::ICity::GetInstance(L, first, false)) {
        if (next) *next = first + 1;
        return city->GetComponentID();
    }
    Player::ComponentID key;
    if (::Lua::Details::Get(L, &key, first)) {
        if (next) *next = first + 1;
        if (key.IsValid() && key.GetType() == Player::ComponentID::CITY) {
            const auto player = key.GetPlayer();
            return {player, key.GetID()};
        }
    } else if (lua_gettop(L) + 1 - first - trailing == 2) {
        const auto player = static_cast<PlayerTypes>(lua_tointeger(L, first));
        const auto id = static_cast<unsigned>(lua_tointeger(L, first + 1));
        if (next) *next = first + 2;
        return {player, id};
    }
    return {};
}

// Linux XP2 RVA 0x2ce8020
GameCore::City::Instance* GetCityInstance(lua_State* L, int iParamIndex) {
    if (CheckScopedInstanceType(L, iParamIndex, ICity::GetTypeName()))
        return ICity::GetInstance(L, iParamIndex, true);

    GameCore::Player::ComponentID id;
    if (!::Lua::Details::Get(L, &id, iParamIndex)) return nullptr;
    if (!id.IsValid()) return nullptr;
    if (id.GetType() != 2) return nullptr;

    GameCore::Player::Instance& player = Context::Globals::GetPlayer(id.GetPlayer());
    const GameCore::Player::Cities& cities = player.GetCities();
    return cities.Find(id.GetID());
}

// Linux XP2 RVA 0x2ce82f0
int GetNumberOrHash(lua_State* L, int index) {
    if (lua_gettop(L) < index) return -1;
    if (lua_isnumber(L, index)) return lua_tointeger(L, index);
    if (!lua_isstring(L, index)) return -1;
    const char* name = lua_tostring(L, index);
    return *name ? static_cast<int>(GameCore::Utilities::MakeHash(name)) : -1;
}

// Linux XP2 RVA 0x2ce83b0
bool GetNumberOrHashArray(lua_State* L, int index, NumberOrHashArray& out) {
    if (lua_istable(L, index)) {
        lua_rawgeti(L, index, 1);
        int type = lua_type(L, -1);
        for (int i = 2; ; ++i) {
            if (type == 3) {
                out.push_back(lua_tointeger(L, -1));
            } else if (type == 4) {
                if (const char* name = lua_tostring(L, -1))
                    out.push_back(static_cast<int>(GameCore::Utilities::MakeHash(name)));
            } else if (type == 0) {
                break;
            }
            lua_pop(L, 1);
            lua_rawgeti(L, index, i);
            type = lua_type(L, -1);
        }
        lua_pop(L, 1);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2ce8520
bool PushObject(lua_State* L, const GameCore::Player::ComponentID& id) {
    switch (id.GetType()) {
    case GameCore::Player::ComponentID::UNIT: {
        if (!GameCore::Unit::CManager::EditUnit(id)) return false;
        IUnit::Push(L, GameCore::Unit::CManager::EditUnit(id));
        return true;
    }
    case GameCore::Player::ComponentID::CITY: {
        GameCore::City::Instance* city = GameCore::City::CManager::EditCity(id);
        if (!city) return false;
        ICity::Push(L, city);
        return true;
    }
    case GameCore::Player::ComponentID::DISTRICT: {
        GameCore::District::Instance* district = GameCore::City::CManager::EditDistrict(id);
        if (!district) return false;
        IDistrict::Push(L, district);
        return true;
    }
    case GameCore::Player::ComponentID::PLAYER:
        IPlayer::PushPlayer(L, id.GetPlayer());
        return true;
    case GameCore::Player::ComponentID::MAP_PLOT: {
        if (!GameCore::Map::EditInstance().EditPlot(id.GetID())) return false;
        IMapPlot::Push(L, GameCore::Map::EditInstance().EditPlot(id.GetID()));
        return true;
    }
    default:
        return false;
    }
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
#include "Civ6/Src/GameCore/Shared/Lua_IWorldBuilderManager.parts/IWorldBuilderManager_Inactive.auto.inl"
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
