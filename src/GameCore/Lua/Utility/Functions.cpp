#include "GameCore/Cache/District/Instance.hpp"
#include "GameCore/Cache/Lua/IDistrict.hpp"
#include "GameCore/Interfaces/IScriptSystem1.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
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
#include "au/GameCore/Lua/Utility/Functions.cpp.h"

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
#include "GameCore/Cache/Lua/XP2/IGame.hpp"
#include "GameCore/Cache/Lua/XP1/IMap.hpp"
#include "GameCore/Cache/Lua/XP2/IPlayer.hpp"
#include "GameCore/Cache/Lua/IUnits.hpp"
#include "GameCore/Cache/Lua/ICities.hpp"
#include "GameCore/Cache/Lua/IPlayerVisibility.hpp"
#include "GameCore/Cache/Lua/IPlayerVisibilityManager.hpp"
#include "GameCore/Cache/Lua/IUnitManager.hpp"
#include "GameCore/Cache/Lua/IDiplomacyManager.hpp"
#include "GameCore/Cache/Lua/IDealManager.hpp"
#include "GameCore/Cache/Lua/ICityManager.hpp"
#include "GameCore/Cache/Lua/IPlayerManager.hpp"
#include "GameCore/Cache/Lua/ICalendar.hpp"
#include "GameCore/Cache/Lua/IDefinitions.hpp"
#include "GameCore/Cache/Lua/XP1/ICityGrowth.hpp"
#include "GameCore/Cache/Lua/XP1/IPlayerCities.hpp"
#include "GameCore/Cache/Lua/XP1/IPlayerGreatPeoplePoints.hpp"
#include "GameCore/Cache/Lua/XP2/ICity.hpp"
#include "GameCore/Cache/Lua/XP2/ICityBuildQueue.hpp"
#include "GameCore/Cache/Lua/XP2/ICityCulturalIdentity.hpp"
#include "GameCore/Cache/Lua/XP2/IGameFalloutManager.hpp"
#include "GameCore/Cache/Lua/XP2/IGameDiplomacy.hpp"
#include "GameCore/Cache/Lua/XP2/IGovernor.hpp"
#include "GameCore/Cache/Lua/XP2/IPlayerCulture.hpp"
#include "GameCore/Cache/Lua/XP2/IPlayerDiplomacy.hpp"
#include "GameCore/Cache/Lua/XP2/IPlayerInfluence.hpp"
#include "GameCore/Cache/Lua/XP2/IPlayerResources.hpp"
#include "GameCore/Cache/Lua/XP2/IPlayerStats.hpp"
#include "GameCore/Cache/Lua/XP2/IPlayerTrade.hpp"
#include "GameCore/Cache/Lua/XP2/IUnit.hpp"
#include "GameCore/WorldBuilder/Manager.hpp"
#include "auto/GameCore/Lua/IWorldBuilderManager_Inactive.inl"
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
