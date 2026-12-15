#include "GameCore/Lua/ScopedVirtualInstance.hpp"
#include "GameCore/Lua/StaticInstance.hpp"
#include "GameCore/Lua/StaticVirtualInstance.hpp"

#include "GameCore/Cache/Lua/IAiCityBuild.hpp"
#include "GameCore/Cache/Lua/IAiDiplomacy.hpp"
#include "GameCore/Cache/Lua/IAiGrandStrategic.hpp"
#include "GameCore/Cache/Lua/IBarbarians.hpp"
#include "GameCore/Cache/Lua/ICities.hpp"
#include "GameCore/Cache/Lua/ICity.hpp"
#include "GameCore/Cache/Lua/ICityBuildQueue.hpp"
#include "GameCore/Cache/Lua/ICityBuildings.hpp"
#include "GameCore/Cache/Lua/ICityCitizens.hpp"
#include "GameCore/Cache/Lua/ICityCulturalIdentity.hpp"
#include "GameCore/Cache/Lua/ICityCulture.hpp"
#include "GameCore/Cache/Lua/ICityDistricts.hpp"
#include "GameCore/Cache/Lua/ICityGold.hpp"
#include "GameCore/Cache/Lua/ICityGrowth.hpp"
#include "GameCore/Cache/Lua/ICityManager.hpp"
#include "GameCore/Cache/Lua/ICityPower.hpp"
#include "GameCore/Cache/Lua/ICityReligion.hpp"
#include "GameCore/Cache/Lua/ICityTrade.hpp"
#include "GameCore/Cache/Lua/IDealManager.hpp"
#include "GameCore/Cache/Lua/IDiplomacyManager.hpp"
#include "GameCore/Cache/Lua/IDistrict.hpp"
#include "GameCore/Cache/Lua/IEmergencyManager.hpp"
#include "GameCore/Cache/Lua/IGame.hpp"
#include "GameCore/Cache/Lua/IGameCulture.hpp"
#include "GameCore/Cache/Lua/IGameDiplomacy.hpp"
#include "GameCore/Cache/Lua/IGameEconomicManager.hpp"
#include "GameCore/Cache/Lua/IGameEras.hpp"
#include "GameCore/Cache/Lua/IGameFalloutManager.hpp"
#include "GameCore/Cache/Lua/IGameGossipManager.hpp"
#include "GameCore/Cache/Lua/IGameGreatPeople.hpp"
#include "GameCore/Cache/Lua/IGameHeroesManager.hpp"
#include "GameCore/Cache/Lua/IGameHistoryManager.hpp"
#include "GameCore/Cache/Lua/IGameNationalParks.hpp"
#include "GameCore/Cache/Lua/IGameReligion.hpp"
#include "GameCore/Cache/Lua/IGameTechs.hpp"
#include "GameCore/Cache/Lua/IGovernor.hpp"
#include "GameCore/Cache/Lua/IInfluenceMap.hpp"
#include "GameCore/Cache/Lua/IMap.hpp"
#include "GameCore/Cache/Lua/IMapCityPlots.hpp"
#include "GameCore/Cache/Lua/IMapPlotUnitList.hpp"
#include "GameCore/Cache/Lua/IPlayer.hpp"
#include "GameCore/Cache/Lua/IPlayerCities.hpp"
#include "GameCore/Cache/Lua/IPlayerCulture.hpp"
#include "GameCore/Cache/Lua/IPlayerDiplomacy.hpp"
#include "GameCore/Cache/Lua/IPlayerDistricts.hpp"
#include "GameCore/Cache/Lua/IPlayerGovernors.hpp"
#include "GameCore/Cache/Lua/IPlayerGreatPeoplePoints.hpp"
#include "GameCore/Cache/Lua/IPlayerImprovements.hpp"
#include "GameCore/Cache/Lua/IPlayerInfluence.hpp"
#include "GameCore/Cache/Lua/IPlayerManager.hpp"
#include "GameCore/Cache/Lua/IPlayerReligion.hpp"
#include "GameCore/Cache/Lua/IPlayerResources.hpp"
#include "GameCore/Cache/Lua/IPlayerStats.hpp"
#include "GameCore/Cache/Lua/IPlayerTechs.hpp"
#include "GameCore/Cache/Lua/IPlayerTrade.hpp"
#include "GameCore/Cache/Lua/IPlayerTreasury.hpp"
#include "GameCore/Cache/Lua/IPlayerUnits.hpp"
#include "GameCore/Cache/Lua/IPlayerVisibility.hpp"
#include "GameCore/Cache/Lua/IPlayerVisibilityManager.hpp"
#include "GameCore/Cache/Lua/IPlayerWMDs.hpp"
#include "GameCore/Cache/Lua/IQuestsManager.hpp"
#include "GameCore/Cache/Lua/ITradeManager.hpp"
#include "GameCore/Cache/Lua/IUnit.hpp"
#include "GameCore/Cache/Lua/IUnitAbility.hpp"
#include "GameCore/Cache/Lua/IUnitArchaeology.hpp"
#include "GameCore/Cache/Lua/IUnitExperience.hpp"
#include "GameCore/Cache/Lua/IUnitGreatPerson.hpp"
#include "GameCore/Cache/Lua/IUnitManager.hpp"
#include "GameCore/Cache/Lua/IUnitRockBand.hpp"
#include "GameCore/Cache/Lua/IUnitTrade.hpp"
#include "GameCore/Cache/Lua/IUnits.hpp"
#include "GameCore/Cache/Lua/IWorldCongress.hpp"
#include "GameCore/Lua/IAiDiplomacy.hpp"
#include "GameCore/Lua/IAiMilitary.hpp"
#include "GameCore/Lua/IAiReligious.hpp"
#include "GameCore/Lua/IAutoplayManager.hpp"
#include "GameCore/Lua/IBarbarianTribes.hpp"
#include "GameCore/Lua/ICities.hpp"
#include "GameCore/Lua/ICity.hpp"
#include "GameCore/Lua/ICityBuildQueue.hpp"
#include "GameCore/Lua/ICityBuildings.hpp"
#include "GameCore/Lua/ICityCitizens.hpp"
#include "GameCore/Lua/ICityDistricts.hpp"
#include "GameCore/Lua/ICityGrowth.hpp"
#include "GameCore/Lua/ICityManager.hpp"
#include "GameCore/Lua/ICityReligion.hpp"
#include "GameCore/Lua/ICombatManager.hpp"
#include "GameCore/Lua/IDeal.hpp"
#include "GameCore/Lua/IDealItem.hpp"
#include "GameCore/Lua/IDealManager.hpp"
#include "GameCore/Lua/IDistrict.hpp"
#include "GameCore/Lua/IFreeCities.hpp"
#include "GameCore/Lua/IGame.hpp"
#include "GameCore/Lua/IGameCapabilities.hpp"
#include "GameCore/Lua/IGameClimate.hpp"
#include "GameCore/Lua/IGameConfiguration.hpp"
#include "GameCore/Lua/IGameDiplomacy.hpp"
#include "GameCore/Lua/IGameEffects.hpp"
#include "GameCore/Lua/IGameEras.hpp"
#include "GameCore/Lua/IGameFalloutManager.hpp"
#include "GameCore/Lua/IGameGreatPeople.hpp"
#include "GameCore/Lua/IGameHeroesManager.hpp"
#include "GameCore/Lua/IGameRandomEvents.hpp"
#include "GameCore/Lua/IGameReligion.hpp"
#include "GameCore/Lua/IGameSummary.hpp"
#include "GameCore/Lua/IHallofFame.hpp"
#include "GameCore/Lua/IMap.hpp"
#include "GameCore/Lua/IMapArea.hpp"
#include "GameCore/Lua/IMapAreaBuilder.hpp"
#include "GameCore/Lua/IMapAreaPortal.hpp"
#include "GameCore/Lua/IMapAreas.hpp"
#include "GameCore/Lua/IMapConfiguration.hpp"
#include "GameCore/Lua/IMapFeature.hpp"
#include "GameCore/Lua/IMapFeatureManager.hpp"
#include "GameCore/Lua/IMapImprovementBuilder.hpp"
#include "GameCore/Lua/IMapPlot.hpp"
#include "GameCore/Lua/IMapPlotUnitList.hpp"
#include "GameCore/Lua/IMapResourceBuilder.hpp"
#include "GameCore/Lua/IMapRiverManager.hpp"
#include "GameCore/Lua/IMapRouteBuilder.hpp"
#include "GameCore/Lua/IMapRoutes.hpp"
#include "GameCore/Lua/IMapStartPositioner.hpp"
#include "GameCore/Lua/IMapTerrainBuilder.hpp"
#include "GameCore/Lua/IMapTerrainManager.hpp"
#include "GameCore/Lua/IMapTerritories.hpp"
#include "GameCore/Lua/IMapTerritory.hpp"
#include "GameCore/Lua/INotificationInstance.hpp"
#include "GameCore/Lua/INotificationManager.hpp"
#include "GameCore/Lua/IPlayer.hpp"
#include "GameCore/Lua/IPlayerCities.hpp"
#include "GameCore/Lua/IPlayerConfiguration.hpp"
#include "GameCore/Lua/IPlayerCulture.hpp"
#include "GameCore/Lua/IPlayerDiplomacy.hpp"
#include "GameCore/Lua/IPlayerDistricts.hpp"
#include "GameCore/Lua/IPlayerEras.hpp"
#include "GameCore/Lua/IPlayerGovernors.hpp"
#include "GameCore/Lua/IPlayerGreatPeoplePoints.hpp"
#include "GameCore/Lua/IPlayerInfluence.hpp"
#include "GameCore/Lua/IPlayerManager.hpp"
#include "GameCore/Lua/IPlayerReligion.hpp"
#include "GameCore/Lua/IPlayerResources.hpp"
#include "GameCore/Lua/IPlayerStats.hpp"
#include "GameCore/Lua/IPlayerTechs.hpp"
#include "GameCore/Lua/IPlayerTrade.hpp"
#include "GameCore/Lua/IPlayerTreasury.hpp"
#include "GameCore/Lua/IPlayerUnits.hpp"
#include "GameCore/Lua/IPlayerVisibility.hpp"
#include "GameCore/Lua/IPlayerVisibilityManager.hpp"
#include "GameCore/Lua/IPlayerWMDs.hpp"
#include "GameCore/Lua/IQuestsManager.hpp"
#include "GameCore/Lua/ITradeManager.hpp"
#include "GameCore/Lua/ITunerManager.hpp"
#include "GameCore/Lua/IUnit.hpp"
#include "GameCore/Lua/IUnitAbility.hpp"
#include "GameCore/Lua/IUnitExperience.hpp"
#include "GameCore/Lua/IUnitGreatPerson.hpp"
#include "GameCore/Lua/IUnitManager.hpp"
#include "GameCore/Lua/IUnitReligion.hpp"
#include "GameCore/Lua/IUnitRockBand.hpp"
#include "GameCore/Lua/IUnits.hpp"
#include "GameCore/Lua/IWorldBuilderCityManager.hpp"
#include "GameCore/Lua/IWorldBuilderConfigurationManager.hpp"
#include "GameCore/Lua/IWorldBuilderManager.hpp"
#include "GameCore/Lua/IWorldBuilderManager_Inactive.hpp"
#include "GameCore/Lua/IWorldBuilderMapManager.hpp"
#include "GameCore/Lua/IWorldBuilderModManager.hpp"
#include "GameCore/Lua/IWorldBuilderPlayerManager.hpp"
#include "GameCore/Lua/IWorldBuilderUnitManager.hpp"

#include <stdexcept>
#include <string_view>

extern "C" {
lua_State* luaL_newstate();
void lua_close(lua_State*);
int lua_rawequal(lua_State*, int, int);
int lua_gc(lua_State*, int, int);
void lua_pushcclosure(lua_State*, lua_CFunction, int);
int lua_pcall(lua_State*, int, int, int);
}

namespace {
using namespace GameCore::Lua;

void check(bool ok, const char* reason) {
    if (!ok) throw std::runtime_error(reason);
}

using Player = GameCore::PlayerTypes;
using Fixed = FixedPointT<8>;

struct Object {
    int count = 0;
    void clear() { count = 0; }
    void change(Player player, int amount) { count = int(player) * 10 + amount; }
    int add(int value) { return count += value; }
    virtual int read() const { return count; }
    std::string name() const { return std::string(100, 'L'); }
    int mixed(Player a, int b, bool c, unsigned d, const char* e, Fixed f) const {
        return int(a) + 10*b + 100*c + 1000*d + 10000*(e[0] - '0') + 100000*f.AsInt();
    }
};

struct Override : Object {
    int read() const override { return count + 1; }
};

struct Plain : ScopedInstance<Plain, Object> {
    using ScopedInstance::BasicLuaMethod;
    static const char* GetTypeName() { return "Plain"; }
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    static void PushMethods(lua_State* L, int t) {
        lua_pushinteger(L, 87);
        lua_setfield(L, t, "marker");
    }
};

struct Virtual : ScopedVirtualInstance<Virtual, Object> {
    using ScopedVirtualInstance::BasicLuaMethod;
    static inline int registrations = 0, pushes = 0;
    static const char* GetTypeName() { return "Virtual"; }
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    static void Register(lua_State*) {
        ++registrations;
        ms_pkInitializer = std::make_unique<Virtual>();
    }
    virtual void PushMethods(lua_State*, int) { ++pushes; }
};

int registeredMethod(lua_State*) { return 0; }

struct Global : StaticInstance<Global, Object> {
    using StaticInstance::BasicLuaMethod;
    using StaticInstance::pRegister;
    static inline Object object;
    static Object* GetInstance(lua_State*, int) { return &object; }
    static const char* GetInstanceName() { return "Global"; }
    static void RegisterMembers(lua_State* L) {
        RegisterMethod(L, registeredMethod, "member");
    }
};

struct GlobalVirtual : StaticVirtualInstance<GlobalVirtual, Object> {
    using StaticVirtualInstance::pRegister;
    static inline int registrations = 0, calls = 0;
    static const char* GetInstanceName() { return "GlobalVirtual"; }
    static void Register(lua_State*) {
        ++registrations;
        ms_pkInitializer = std::make_unique<GlobalVirtual>();
    }
    virtual void RegisterMembers(lua_State* L) {
        ++calls;
        RegisterMethod(L, registeredMethod, "virtualMember");
    }
};

void conversion(lua_State* L) {
    using namespace GameCore::Lua::Args;
    pushValue(L, static_cast<Player>(-1));
    pushValue(L, 0xffffffffu);
    pushValue(L, GameCore::HashID(0x80000001u));
    pushValue(L, Fixed::FromRaw(-320));
    pushValue(L, false);
    pushValue(L, "123");
    pushValue(L, std::string("a\0b", 3));
    pushValue(L, static_cast<const char*>(nullptr));
    check(int(toValue<Player>(L, 1)) == -1 && lua_tointeger(L, 2) == -1 &&
          toValue<unsigned>(L, 2) == 0xffffffffu, "signed Lua integer conversions");
    check(toValue<GameCore::HashID>(L, 3).ID == 0x80000001u, "hash bits");
    check(lua_tonumber(L, 4) == -1.25 && toValue<Fixed>(L, 4).raw == -320, "Q8");
    check(!toValue<bool>(L, 5) && toValue<bool>(L, 1), "Lua truth");
    check(toValue<int>(L, 6) == 123 && std::string_view(toValue<const char*>(L, 7)) == "a" &&
          lua_type(L, 8) == detail::nil && lua_gettop(L) == 8, "string and nil conversion");
    lua_settop(L, 0);
}

void instances(lua_State* L) {
    check(Virtual::GetStartingArgIndex() == 2 && Plain::GetStartingArgIndex() == 2, "receiver index");
    Object a, b;
    Virtual::Push(L, nullptr);
    check(lua_type(L, 1) == detail::nil && Virtual::registrations == 0, "null before registration");
    PushScopedInstanceTypeName(L, 1);
    check(lua_type(L, -1) == detail::nil, "non-table type");
    lua_settop(L, 1);
    Virtual::Push(L, &a);
    Virtual::Push(L, &a);
    Virtual::Push(L, &b);
    check(lua_rawequal(L, 2, 3) && !lua_rawequal(L, 2, 4), "pointer cache");
    check(Virtual::GetInstance(L, 2) == &a && Virtual::GetInstance(L, -1) == &b &&
          !Plain::GetInstance(L, 2, false) && !Virtual::GetInstance(L, 1, false) &&
          lua_gettop(L) == 4, "type checks preserve stack");
    check(Virtual::registrations == 1 && Virtual::pushes == 1, "lazy registration");
    lua_pushinteger(L, 4);
    lua_setfield(L, 2, "__instance");
    check(!Virtual::GetInstance(L, 2, false) && lua_gettop(L) == 4, "reject non-pointer");
    lua_pushlightuserdata(L, nullptr);
    lua_setfield(L, 2, "__instance");
    check(!Virtual::GetInstance(L, 2, false) && lua_gettop(L) == 4, "reject null pointer");
    lua_settop(L, 0);
    lua_gc(L, 2, 0); // LUA_GCCOLLECT
    Virtual::Push(L, &a);
    check(Virtual::GetInstance(L, 1) == &a, "weak table releases corrupted wrapper");
    Plain::Push(L, &a);
    lua_getfield(L, 2, "marker");
    check(lua_tointeger(L, -1) == 87 && CheckScopedInstanceType(L, 2, "Plain") &&
          Plain::GetInstance(L, 2) == &a && lua_gettop(L) == 3, "inherited type and methods");
    lua_settop(L, 0);

    auto error = [&](lua_CFunction f, std::string_view message) {
        lua_pushcclosure(L, f, 0);
        lua_pushnil(L);
        lua_pushnil(L);
        check(lua_pcall(L, 2, 0, 0) != 0 && lua_gettop(L) == 1, "protected rejection");
        check(std::string_view(lua_tolstring(L, -1, nullptr)).ends_with(message), "error text");
        lua_settop(L, 0);
    };
    error([](lua_State* s) { return Plain::BasicLuaMethod(s, &Object::clear); },
          "Not a valid instance.  Either the instance is NULL or you used '.' instead of ':'.");
    error([](lua_State* s) { Virtual::GetInstance(s, 2); return 0; }, "Instance does not exist.");
    error([](lua_State* s) { Plain::GetInstance(s, 2); return 0; }, "Instance does not exist.");
}

void dispatch(lua_State* L) {
    Override obj;
    Plain::Push(L, &obj);
    lua_pushinteger(L, 2);
    lua_pushinteger(L, 7);
    check(Plain::BasicLuaMethod(L, &Object::change) == 0 && obj.count == 27 &&
          lua_gettop(L) == 3, "void member");
    lua_settop(L, 1);
    check(Plain::BasicLuaMethod(L, &Object::read) == 1 && lua_tointeger(L, 2) == 28,
          "const virtual member");
    lua_settop(L, 1);
    check(Plain::BasicLuaMethod(L, &Object::name) == 1 &&
          std::string_view(lua_tolstring(L, -1, nullptr)) == std::string(100, 'L'), "string lifetime");
    check(Plain::BasicLuaMethod(L, &Object::clear) == 0 && obj.count == 0, "void no arguments");
    lua_settop(L, 0);
    Virtual::Push(L, &obj);
    lua_pushinteger(L, 1);
    lua_pushinteger(L, 2);
    lua_pushboolean(L, 1);
    lua_pushinteger(L, 4);
    lua_pushstring(L, "5");
    lua_pushnumber(L, 6.25);
    check(Virtual::BasicLuaMethod(L, &Object::mixed) == 1 && lua_gettop(L) == 8 &&
          lua_tointeger(L, -1) == 654121, "six ordered arguments");
    lua_settop(L, 0);
    lua_pushinteger(L, 13);
    check(Global::BasicLuaMethod(L, &Object::add) == 1 && Global::object.count == 13 &&
          lua_tointeger(L, 2) == 13, "global arguments begin at one");
    lua_settop(L, 0);
}

template<class Interface>
void scopedInterface(lua_State* L, std::string_view expected) {
    check(Interface::GetTypeName() == expected, "scoped type name");
    lua_pushcclosure(L, [](lua_State* state) {
        Interface::HandleMissingInstance(state);
        return 0;
    }, 0);
    check(lua_pcall(L, 0, 0, 0) == 2 && lua_gettop(L) == 1, "missing instance raises a Lua error");
    check(std::string_view(lua_tolstring(L, -1, nullptr)) == "Instance does not exist.",
          "missing instance message");
    lua_settop(L, 0);
}

template<class Interface>
void globalInterface(std::string_view expected) {
    check(Interface::GetInstanceName() == expected, "global instance name");
}

void nativeInterfaces(lua_State* L) {
    scopedInterface<GameCore::Cache::Lua::IAiCityBuild>(L, "CacheAiCityBuild");
    scopedInterface<GameCore::Cache::Lua::IAiDiplomacy>(L, "CacheAiDiplomacy");
    scopedInterface<GameCore::Cache::Lua::IAiGrandStrategic>(L, "CacheAiGrandStrategic");
    scopedInterface<GameCore::Cache::Lua::IBarbarians>(L, "CacheBarbarians");
    globalInterface<GameCore::Cache::Lua::ICities>("Cities");
    scopedInterface<GameCore::Cache::Lua::ICity>(L, "CacheCity");
    scopedInterface<GameCore::Cache::Lua::ICityBuildQueue>(L, "CacheCityBuildQueue");
    scopedInterface<GameCore::Cache::Lua::ICityBuildings>(L, "CacheCityBuildings");
    scopedInterface<GameCore::Cache::Lua::ICityCitizens>(L, "CacheCityCitizens");
    scopedInterface<GameCore::Cache::Lua::ICityCulturalIdentity>(L, "CacheCityCulturalIdentity");
    scopedInterface<GameCore::Cache::Lua::ICityCulture>(L, "CacheCityCulture");
    scopedInterface<GameCore::Cache::Lua::ICityDistricts>(L, "CacheCityDistricts");
    scopedInterface<GameCore::Cache::Lua::ICityGold>(L, "CacheCityGold");
    scopedInterface<GameCore::Cache::Lua::ICityGrowth>(L, "CacheCityGrowth");
    globalInterface<GameCore::Cache::Lua::ICityManager>("CityManager");
    scopedInterface<GameCore::Cache::Lua::ICityPower>(L, "CacheCityPower");
    scopedInterface<GameCore::Cache::Lua::ICityReligion>(L, "CacheCityReligion");
    scopedInterface<GameCore::Cache::Lua::ICityTrade>(L, "CacheCityTrade");
    globalInterface<GameCore::Cache::Lua::IDealManager>("DealManager");
    globalInterface<GameCore::Cache::Lua::IDiplomacyManager>("DiplomacyManager");
    scopedInterface<GameCore::Cache::Lua::IDistrict>(L, "CacheDistrict");
    scopedInterface<GameCore::Cache::Lua::IEmergencyManager>(L, "CacheEmergencyManager");
    globalInterface<GameCore::Cache::Lua::IGame>("Game");
    scopedInterface<GameCore::Cache::Lua::IGameCulture>(L, "CacheGameCulture");
    scopedInterface<GameCore::Cache::Lua::IGameDiplomacy>(L, "CacheGameDiplomacy");
    scopedInterface<GameCore::Cache::Lua::IGameEconomicManager>(L, "CacheGameEconomicManager");
    scopedInterface<GameCore::Cache::Lua::IGameEras>(L, "CacheGameEras");
    scopedInterface<GameCore::Cache::Lua::IGameFalloutManager>(L, "CacheGameFalloutManager");
    scopedInterface<GameCore::Cache::Lua::IGameGossipManager>(L, "CacheGameGossipManager");
    scopedInterface<GameCore::Cache::Lua::IGameGreatPeople>(L, "CacheGameGreatPeople");
    scopedInterface<GameCore::Cache::Lua::IGameHeroesManager>(L, "CacheGameHeroesManager");
    scopedInterface<GameCore::Cache::Lua::IGameHistoryManager>(L, "CacheGameHistoryManager");
    scopedInterface<GameCore::Cache::Lua::IGameNationalParks>(L, "CacheGameNationalParks");
    scopedInterface<GameCore::Cache::Lua::IGameReligion>(L, "CacheGameReligion");
    scopedInterface<GameCore::Cache::Lua::IGameTechs>(L, "CacheGameTechs");
    scopedInterface<GameCore::Cache::Lua::IGovernor>(L, "CacheGovernor");
    scopedInterface<GameCore::Cache::Lua::IInfluenceMap>(L, "CacheInfluenceMap");
    globalInterface<GameCore::Cache::Lua::IMap>("Map");
    scopedInterface<GameCore::Cache::Lua::IMapCityPlots>(L, "CityPlots");
    scopedInterface<GameCore::Cache::Lua::IMapPlotUnitList>(L, "CachePlotUnitList");
    scopedInterface<GameCore::Cache::Lua::IPlayer>(L, "CachePlayer");
    scopedInterface<GameCore::Cache::Lua::IPlayerCities>(L, "CachePlayerCities");
    scopedInterface<GameCore::Cache::Lua::IPlayerCulture>(L, "CachePlayerCulture");
    scopedInterface<GameCore::Cache::Lua::IPlayerDiplomacy>(L, "CacheTeamDiplomacy");
    scopedInterface<GameCore::Cache::Lua::IPlayerDistricts>(L, "CachePlayerDistricts");
    scopedInterface<GameCore::Cache::Lua::IPlayerGovernors>(L, "CachePlayerGovernors");
    scopedInterface<GameCore::Cache::Lua::IPlayerGreatPeoplePoints>(L, "CachePlayerGreatPeoplePoints");
    scopedInterface<GameCore::Cache::Lua::IPlayerImprovements>(L, "CachePlayerImprovements");
    scopedInterface<GameCore::Cache::Lua::IPlayerInfluence>(L, "CachePlayerInfluence");
    globalInterface<GameCore::Cache::Lua::IPlayerManager>("PlayerManager");
    scopedInterface<GameCore::Cache::Lua::IPlayerReligion>(L, "CachePlayerReligion");
    scopedInterface<GameCore::Cache::Lua::IPlayerResources>(L, "CachePlayerResources");
    scopedInterface<GameCore::Cache::Lua::IPlayerStats>(L, "CachePlayerStats");
    scopedInterface<GameCore::Cache::Lua::IPlayerTechs>(L, "CachePlayerTechs");
    scopedInterface<GameCore::Cache::Lua::IPlayerTrade>(L, "CachePlayerTrade");
    scopedInterface<GameCore::Cache::Lua::IPlayerTreasury>(L, "CachePlayerTreasury");
    scopedInterface<GameCore::Cache::Lua::IPlayerUnits>(L, "CachePlayerUnits");
    scopedInterface<GameCore::Cache::Lua::IPlayerVisibility>(L, "CachePlayerVisibility");
    globalInterface<GameCore::Cache::Lua::IPlayerVisibilityManager>("PlayerVisibilityManager");
    scopedInterface<GameCore::Cache::Lua::IPlayerWMDs>(L, "CachePlayerWMDs");
    scopedInterface<GameCore::Cache::Lua::IQuestsManager>(L, "CacheQuestsManager");
    scopedInterface<GameCore::Cache::Lua::ITradeManager>(L, "CacheTradeManager");
    scopedInterface<GameCore::Cache::Lua::IUnit>(L, "CacheUnit");
    scopedInterface<GameCore::Cache::Lua::IUnitAbility>(L, "CacheUnitAbility");
    scopedInterface<GameCore::Cache::Lua::IUnitArchaeology>(L, "CacheUnitArchaeology");
    scopedInterface<GameCore::Cache::Lua::IUnitExperience>(L, "CacheUnitExperience");
    scopedInterface<GameCore::Cache::Lua::IUnitGreatPerson>(L, "CacheUnitGreatPerson");
    globalInterface<GameCore::Cache::Lua::IUnitManager>("UnitManager");
    scopedInterface<GameCore::Cache::Lua::IUnitRockBand>(L, "CacheUnitRockBand");
    scopedInterface<GameCore::Cache::Lua::IUnitTrade>(L, "CacheUnitTrade");
    globalInterface<GameCore::Cache::Lua::IUnits>("Units");
    scopedInterface<GameCore::Cache::Lua::IWorldCongress>(L, "CacheCongressManager");
    scopedInterface<GameCore::Lua::IAiDiplomacy>(L, "AiDiplomacy");
    scopedInterface<GameCore::Lua::IAiMilitary>(L, "AiMilitary");
    scopedInterface<GameCore::Lua::IAiReligious>(L, "AiReligious");
    globalInterface<GameCore::Lua::IAutoplayManager>("AutoplayManager");
    scopedInterface<GameCore::Lua::IBarbarianTribes>(L, "IBarbarianTribes");
    globalInterface<GameCore::Lua::ICities>("Cities");
    scopedInterface<GameCore::Lua::ICity>(L, "City");
    scopedInterface<GameCore::Lua::ICityBuildQueue>(L, "CityBuildQueue");
    scopedInterface<GameCore::Lua::ICityBuildings>(L, "CityBuildings");
    scopedInterface<GameCore::Lua::ICityCitizens>(L, "CityCitizens");
    scopedInterface<GameCore::Lua::ICityDistricts>(L, "CityDistricts");
    scopedInterface<GameCore::Lua::ICityGrowth>(L, "CityGrowth");
    globalInterface<GameCore::Lua::ICityManager>("CityManager");
    scopedInterface<GameCore::Lua::ICityReligion>(L, "CityReligion");
    globalInterface<GameCore::Lua::ICombatManager>("CombatManager");
    scopedInterface<GameCore::Lua::IDeal>(L, "DiplomacyDeal");
    scopedInterface<GameCore::Lua::IDealItem>(L, "DiplomacyDealItem");
    globalInterface<GameCore::Lua::IDealManager>("DealManager");
    scopedInterface<GameCore::Lua::IDistrict>(L, "District");
    scopedInterface<GameCore::Lua::IFreeCities>(L, "FreeCities");
    globalInterface<GameCore::Lua::IGame>("Game");
    globalInterface<GameCore::Lua::IGameCapabilities>("GameCapabilities");
    globalInterface<GameCore::Lua::IGameClimate>("GameClimate");
    globalInterface<GameCore::Lua::IGameConfiguration>("GameConfiguration");
    scopedInterface<GameCore::Lua::IGameDiplomacy>(L, "GameDiplomacy");
    globalInterface<GameCore::Lua::IGameEffects>("GameEffects");
    scopedInterface<GameCore::Lua::IGameEras>(L, "GameEras");
    scopedInterface<GameCore::Lua::IGameFalloutManager>(L, "GameFalloutManager");
    scopedInterface<GameCore::Lua::IGameGreatPeople>(L, "GameGreatPeople");
    scopedInterface<GameCore::Lua::IGameHeroesManager>(L, "GameHeroesManager");
    globalInterface<GameCore::Lua::IGameRandomEvents>("GameRandomEvents");
    scopedInterface<GameCore::Lua::IGameReligion>(L, "GameReligion");
    globalInterface<GameCore::Lua::IGameSummary>("GameSummary");
    globalInterface<GameCore::Lua::IHallofFame>("GameSummary");
    globalInterface<GameCore::Lua::IMap>("Map");
    scopedInterface<GameCore::Lua::IMapArea>(L, "Area");
    globalInterface<GameCore::Lua::IMapAreaBuilder>("AreaBuilder");
    scopedInterface<GameCore::Lua::IMapAreaPortal>(L, "MapPortal");
    globalInterface<GameCore::Lua::IMapAreas>("Areas");
    globalInterface<GameCore::Lua::IMapConfiguration>("MapConfiguration");
    scopedInterface<GameCore::Lua::IMapFeature>(L, "MapFeature");
    globalInterface<GameCore::Lua::IMapFeatureManager>("MapFeatureManager");
    globalInterface<GameCore::Lua::IMapImprovementBuilder>("ImprovementBuilder");
    scopedInterface<GameCore::Lua::IMapPlot>(L, "Plot");
    scopedInterface<GameCore::Lua::IMapPlotUnitList>(L, "PlotUnitList");
    globalInterface<GameCore::Lua::IMapResourceBuilder>("ResourceBuilder");
    globalInterface<GameCore::Lua::IMapRiverManager>("RiverManager");
    globalInterface<GameCore::Lua::IMapRouteBuilder>("RouteBuilder");
    globalInterface<GameCore::Lua::IMapRoutes>("MapRoutes");
    globalInterface<GameCore::Lua::IMapStartPositioner>("StartPositioner");
    globalInterface<GameCore::Lua::IMapTerrainBuilder>("TerrainBuilder");
    globalInterface<GameCore::Lua::IMapTerrainManager>("TerrainManager");
    globalInterface<GameCore::Lua::IMapTerritories>("Territories");
    scopedInterface<GameCore::Lua::IMapTerritory>(L, "Territory");
    scopedInterface<GameCore::Lua::INotificationInstance>(L, "NotificationInstance");
    globalInterface<GameCore::Lua::INotificationManager>("NotificationManager");
    scopedInterface<GameCore::Lua::IPlayer>(L, "Player");
    scopedInterface<GameCore::Lua::IPlayerCities>(L, "PlayerCities");
    scopedInterface<GameCore::Lua::IPlayerConfiguration>(L, "PlayerConfiguration");
    scopedInterface<GameCore::Lua::IPlayerCulture>(L, "PlayerCulture");
    scopedInterface<GameCore::Lua::IPlayerDiplomacy>(L, "PlayerDiplomacy");
    scopedInterface<GameCore::Lua::IPlayerDistricts>(L, "CachePlayerDistricts");
    scopedInterface<GameCore::Lua::IPlayerEras>(L, "PlayerEras");
    scopedInterface<GameCore::Lua::IPlayerGovernors>(L, "PlayerGovernors");
    scopedInterface<GameCore::Lua::IPlayerGreatPeoplePoints>(L, "PlayerGreatPeoplePoints");
    scopedInterface<GameCore::Lua::IPlayerInfluence>(L, "PlayerInfluence");
    globalInterface<GameCore::Lua::IPlayerManager>("PlayerManager");
    scopedInterface<GameCore::Lua::IPlayerReligion>(L, "PlayerReligion");
    scopedInterface<GameCore::Lua::IPlayerResources>(L, "PlayerResources");
    scopedInterface<GameCore::Lua::IPlayerStats>(L, "PlayerStats");
    scopedInterface<GameCore::Lua::IPlayerTechs>(L, "PlayerTechs");
    scopedInterface<GameCore::Lua::IPlayerTrade>(L, "PlayerTrade");
    scopedInterface<GameCore::Lua::IPlayerTreasury>(L, "PlayerTreasury");
    scopedInterface<GameCore::Lua::IPlayerUnits>(L, "PlayerUnits");
    scopedInterface<GameCore::Lua::IPlayerVisibility>(L, "PlayerVisibility");
    globalInterface<GameCore::Lua::IPlayerVisibilityManager>("PlayerVisibilityManager");
    scopedInterface<GameCore::Lua::IPlayerWMDs>(L, "PlayerWMDs");
    scopedInterface<GameCore::Lua::IQuestsManager>(L, "QuestsManager");
    scopedInterface<GameCore::Lua::ITradeManager>(L, "TradeManager");
    globalInterface<GameCore::Lua::ITunerManager>("DealManager");
    scopedInterface<GameCore::Lua::IUnit>(L, "Unit");
    scopedInterface<GameCore::Lua::IUnitAbility>(L, "UnitAbility");
    scopedInterface<GameCore::Lua::IUnitExperience>(L, "Unit::Experience");
    scopedInterface<GameCore::Lua::IUnitGreatPerson>(L, "Unit::GreatPerson");
    globalInterface<GameCore::Lua::IUnitManager>("UnitManager");
    scopedInterface<GameCore::Lua::IUnitReligion>(L, "Unit::Religion");
    scopedInterface<GameCore::Lua::IUnitRockBand>(L, "Unit::RockBand");
    globalInterface<GameCore::Lua::IUnits>("Units");
    scopedInterface<GameCore::Lua::IWorldBuilderCityManager>(L, "WorldBuilderCityManager");
    scopedInterface<GameCore::Lua::IWorldBuilderConfigurationManager>(L, "WorldBuilderConfigurationManager");
    globalInterface<GameCore::Lua::IWorldBuilderManager>("WorldBuilder");
    globalInterface<GameCore::Lua::IWorldBuilderManager_Inactive>("WorldBuilder");
    scopedInterface<GameCore::Lua::IWorldBuilderMapManager>(L, "WorldBuilderMapManager");
    scopedInterface<GameCore::Lua::IWorldBuilderModManager>(L, "WorldBuilderModManager");
    scopedInterface<GameCore::Lua::IWorldBuilderPlayerManager>(L, "WorldBuilderPlayerManager");
    scopedInterface<GameCore::Lua::IWorldBuilderUnitManager>(L, "WorldBuilderUnitManager");
}

void registration(lua_State* L) {
    check(Global::GetStartingArgIndex() == 1, "global index");
    check(Global::pRegister(L) == 0 && Global::pRegister(L) == 0 && lua_rawequal(L, 1, 2),
          "global table reused");
    Global::Register(L);
    check(lua_gettop(L) == 2, "protected global stack");
    lua_getfield(L, 1, "member");
    check(lua_tocfunction(L, -1) == registeredMethod, "registered field");
    lua_settop(L, 0);
    check(GlobalVirtual::GetStartingArgIndex() == 1 && GlobalVirtual::pRegister(L) == 0 &&
          GlobalVirtual::pRegister(L) == 0 && lua_rawequal(L, 1, 2) &&
          GlobalVirtual::registrations == 1 && GlobalVirtual::calls == 2, "virtual registration");
    GlobalVirtual::RegisterMethods(L);
    check(lua_gettop(L) == 2 && GlobalVirtual::registrations == 1 &&
          GlobalVirtual::calls == 3, "protected virtual registration");
    lua_getfield(L, 1, "virtualMember");
    check(lua_tocfunction(L, -1) == registeredMethod, "registered virtual field");
    lua_settop(L, 0);
}
} // namespace

int main() {
    std::unique_ptr<lua_State, decltype(&lua_close)> state(luaL_newstate(), lua_close);
    check(bool(state), "Lua state");
    conversion(state.get());
    instances(state.get());
    dispatch(state.get());
    registration(state.get());
    nativeInterfaces(state.get());
}
