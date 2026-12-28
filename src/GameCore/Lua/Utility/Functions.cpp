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
        const char* name = lua_tostring(L, index);
        if (!*name) return PropertyResult::MissingKey;
        key = properties.EditManager()->RegisterKey(name);
    } else {
        return PropertyResult::InvalidKey;
    }

    if (key + 1 < 2) return PropertyResult::InvalidKey;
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

// Linux XP2 RVA 0x2ce7ab0
bool CallAccumulator(GameCore::Interfaces::IScriptSystem1* pkScriptSystem,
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

// Linux XP2 RVA 0x2ce7b30
bool CallAccumulator(GameCore::Interfaces::IScriptSystem1* pkScriptSystem,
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
        GameCore::Unit::Instance* unit = GameCore::Unit::CManager::EditUnit(id);
        if (!unit) return false;
        IUnit::Push(L, unit);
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
        GameCore::Map::Instance& map = GameCore::Map::EditInstance();
        GameCore::Map::Plot::Instance* plot = map.EditPlot(id.GetID());
        if (!plot) return false;
        IMapPlot::Push(L, plot);
        return true;
    }
    default:
        return false;
    }
}

} // namespace GameCore::Lua::Utility
