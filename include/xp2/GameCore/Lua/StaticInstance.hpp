#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/MethodWrapper.hpp"

namespace xp2::GameCore::Lua {

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Lua::IAutoplayManager, GameCore::Game::Autoplay::Manager>
template<> class StaticInstance<xp2::Type<"GameCore::Lua::IAutoplayManager, GameCore::Game::Autoplay::Manager">> {
protected:
    // XP2 declaration 0x2ca0770
    // DWARF: static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static void RegisterMethod(xp2::Type<"lua_State"> * L, xp2::Type<"lua_CFunction"> func, const char * funcName);
public:
    // XP2 declaration 0x2ce8f30
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ce9960
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Lua::ICities, GameCore::Map::CityContainer>
template<> class StaticInstance<xp2::Type<"GameCore::Lua::ICities, GameCore::Map::CityContainer">> {
protected:
    // XP2 declaration 0x2ca1030
    // DWARF: static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static void RegisterMethod(xp2::Type<"lua_State"> * L, xp2::Type<"lua_CFunction"> func, const char * funcName);
public:
    // XP2 declaration 0x2ce8e90
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ce9470
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Lua::ICombatManager, GameCore::Combat::Manager>
template<> class StaticInstance<xp2::Type<"GameCore::Lua::ICombatManager, GameCore::Combat::Manager">> {
protected:
    // XP2 declaration 0x2ca8160
    // DWARF: static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static void RegisterMethod(xp2::Type<"lua_State"> * L, xp2::Type<"lua_CFunction"> func, const char * funcName);
public:
    // XP2 declaration 0x2ce8f00
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ce97e0
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Lua::IDealManager, GameCore::Diplomacy::Deal::Manager>
template<> class StaticInstance<xp2::Type<"GameCore::Lua::IDealManager, GameCore::Diplomacy::Deal::Manager">> {
protected:
    // XP2 declaration 0x2cab780
    // DWARF: static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static void RegisterMethod(xp2::Type<"lua_State"> * L, xp2::Type<"lua_CFunction"> func, const char * funcName);
public:
    // XP2 declaration 0x2ce8f20
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ce98e0
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Lua::IGameCapabilities, GameCore::Game::Capabilities::Manager>
template<> class StaticInstance<xp2::Type<"GameCore::Lua::IGameCapabilities, GameCore::Game::Capabilities::Manager">> {
public:
    // XP2 declaration 0x2ce8f50
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ce9a60
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d3e8a0
    // DWARF: static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static void RegisterMethod(xp2::Type<"lua_State"> * L, xp2::Type<"lua_CFunction"> func, const char * funcName);
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>
template<> class StaticInstance<xp2::Type<"GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager">> {
protected:
    // XP2 declaration 0x2cb72f0
    // DWARF: static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static void RegisterMethod(xp2::Type<"lua_State"> * L, xp2::Type<"lua_CFunction"> func, const char * funcName);
public:
    // XP2 declaration 0x2ce8fb0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ce9d60
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Lua::IGameConfiguration, GameCore::Configuration::Game::Instance>
template<> class StaticInstance<xp2::Type<"GameCore::Lua::IGameConfiguration, GameCore::Configuration::Game::Instance">> {
protected:
    // XP2 declaration 0x2cb7890
    // DWARF: static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static void RegisterMethod(xp2::Type<"lua_State"> * L, xp2::Type<"lua_CFunction"> func, const char * funcName);
public:
    // XP2 declaration 0x2ce8ed0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ce9670
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Lua::IGameRandomEvents, GameCore::Game::RandomEvents>
template<> class StaticInstance<xp2::Type<"GameCore::Lua::IGameRandomEvents, GameCore::Game::RandomEvents">> {
protected:
    // XP2 declaration 0x2cbeb00
    // DWARF: static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static void RegisterMethod(xp2::Type<"lua_State"> * L, xp2::Type<"lua_CFunction"> func, const char * funcName);
public:
    // XP2 declaration 0x2ce8f60
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ce9ae0
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Lua::IGameSummary, GameCore::GameSummary::Instance>
template<> class StaticInstance<xp2::Type<"GameCore::Lua::IGameSummary, GameCore::GameSummary::Instance">> {
protected:
    // XP2 declaration 0x2cc02a0
    // DWARF: static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static void RegisterMethod(xp2::Type<"lua_State"> * L, xp2::Type<"lua_CFunction"> func, const char * funcName);
public:
    // XP2 declaration 0x2ce8ea0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ce94f0
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Lua::IHallofFame, GameCore::GameSummary::Instance>
template<> class StaticInstance<xp2::Type<"GameCore::Lua::IHallofFame, GameCore::GameSummary::Instance">> {
protected:
    // XP2 declaration 0x2cc31e0
    // DWARF: static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static void RegisterMethod(xp2::Type<"lua_State"> * L, xp2::Type<"lua_CFunction"> func, const char * funcName);
public:
    // XP2 declaration 0x2ce8eb0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ce9570
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Lua::IMap, GameCore::Map::Instance>
template<> class StaticInstance<xp2::Type<"GameCore::Lua::IMap, GameCore::Map::Instance">> {
protected:
    // XP2 declaration 0x2cc4ab0
    // DWARF: static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static void RegisterMethod(xp2::Type<"lua_State"> * L, xp2::Type<"lua_CFunction"> func, const char * funcName);
public:
    // XP2 declaration 0x2ce8e00
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ce8ff0
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Lua::IMapAreaBuilder, GameCore::Map::Area::Builder>
template<> class StaticInstance<xp2::Type<"GameCore::Lua::IMapAreaBuilder, GameCore::Map::Area::Builder">> {
protected:
    // XP2 declaration 0x2cc55c0
    // DWARF: static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static void RegisterMethod(xp2::Type<"lua_State"> * L, xp2::Type<"lua_CFunction"> func, const char * funcName);
public:
    // XP2 declaration 0x2ce8e60
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ce92f0
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Lua::IMapAreas, GameCore::Map::Area::Container>
template<> class StaticInstance<xp2::Type<"GameCore::Lua::IMapAreas, GameCore::Map::Area::Container">> {
protected:
    // XP2 declaration 0x2cc5890
    // DWARF: static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static void RegisterMethod(xp2::Type<"lua_State"> * L, xp2::Type<"lua_CFunction"> func, const char * funcName);
public:
    // XP2 declaration 0x2ce8e10
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ce9070
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Lua::IMapConfiguration, GameCore::Configuration::Map::Instance>
template<> class StaticInstance<xp2::Type<"GameCore::Lua::IMapConfiguration, GameCore::Configuration::Map::Instance">> {
protected:
    // XP2 declaration 0x2cc5c40
    // DWARF: static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static void RegisterMethod(xp2::Type<"lua_State"> * L, xp2::Type<"lua_CFunction"> func, const char * funcName);
public:
    // XP2 declaration 0x2ce8ee0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ce96f0
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Lua::IMapFeatureManager, GameCore::Map::Feature::Manager>
template<> class StaticInstance<xp2::Type<"GameCore::Lua::IMapFeatureManager, GameCore::Map::Feature::Manager">> {
protected:
    // XP2 declaration 0x2cc69c0
    // DWARF: static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static void RegisterMethod(xp2::Type<"lua_State"> * L, xp2::Type<"lua_CFunction"> func, const char * funcName);
public:
    // XP2 declaration 0x2ce8f90
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ce9c60
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Lua::IMapImprovementBuilder, GameCore::Map::Improvement::Builder>
template<> class StaticInstance<xp2::Type<"GameCore::Lua::IMapImprovementBuilder, GameCore::Map::Improvement::Builder">> {
protected:
    // XP2 declaration 0x2cc6bb0
    // DWARF: static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static void RegisterMethod(xp2::Type<"lua_State"> * L, xp2::Type<"lua_CFunction"> func, const char * funcName);
public:
    // XP2 declaration 0x2ce8e20
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ce90f0
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Lua::IMapResourceBuilder, GameCore::Map::Resource::Builder>
template<> class StaticInstance<xp2::Type<"GameCore::Lua::IMapResourceBuilder, GameCore::Map::Resource::Builder">> {
protected:
    // XP2 declaration 0x2ccae70
    // DWARF: static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static void RegisterMethod(xp2::Type<"lua_State"> * L, xp2::Type<"lua_CFunction"> func, const char * funcName);
public:
    // XP2 declaration 0x2ce8e30
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ce9170
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Lua::IMapRiverManager, GameCore::Map::River::Manager>
template<> class StaticInstance<xp2::Type<"GameCore::Lua::IMapRiverManager, GameCore::Map::River::Manager">> {
protected:
    // XP2 declaration 0x2ccc3a0
    // DWARF: static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static void RegisterMethod(xp2::Type<"lua_State"> * L, xp2::Type<"lua_CFunction"> func, const char * funcName);
public:
    // XP2 declaration 0x2ce8f80
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ce9be0
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Lua::IMapRouteBuilder, GameCore::Map::Route::Builder>
template<> class StaticInstance<xp2::Type<"GameCore::Lua::IMapRouteBuilder, GameCore::Map::Route::Builder">> {
protected:
    // XP2 declaration 0x2ccc690
    // DWARF: static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static void RegisterMethod(xp2::Type<"lua_State"> * L, xp2::Type<"lua_CFunction"> func, const char * funcName);
public:
    // XP2 declaration 0x2ce8e40
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ce91f0
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Lua::IMapRoutes, GameCore::Map::Route::Manager>
template<> class StaticInstance<xp2::Type<"GameCore::Lua::IMapRoutes, GameCore::Map::Route::Manager">> {
protected:
    // XP2 declaration 0x2ccc7a0
    // DWARF: static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static void RegisterMethod(xp2::Type<"lua_State"> * L, xp2::Type<"lua_CFunction"> func, const char * funcName);
public:
    // XP2 declaration 0x2ce8fd0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ce9e60
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Lua::IMapStartPositioner, GameCore::Map::StartPositioner>
template<> class StaticInstance<xp2::Type<"GameCore::Lua::IMapStartPositioner, GameCore::Map::StartPositioner">> {
protected:
    // XP2 declaration 0x2ccd650
    // DWARF: static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static void RegisterMethod(xp2::Type<"lua_State"> * L, xp2::Type<"lua_CFunction"> func, const char * funcName);
public:
    // XP2 declaration 0x2ce8e70
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ce9370
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Lua::IMapTerrainBuilder, GameCore::Map::Terrain::Builder>
template<> class StaticInstance<xp2::Type<"GameCore::Lua::IMapTerrainBuilder, GameCore::Map::Terrain::Builder">> {
protected:
    // XP2 declaration 0x2cce610
    // DWARF: static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static void RegisterMethod(xp2::Type<"lua_State"> * L, xp2::Type<"lua_CFunction"> func, const char * funcName);
public:
    // XP2 declaration 0x2ce8e50
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ce9270
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Lua::IMapTerrainManager, GameCore::Map::Terrain::Manager>
template<> class StaticInstance<xp2::Type<"GameCore::Lua::IMapTerrainManager, GameCore::Map::Terrain::Manager">> {
protected:
    // XP2 declaration 0x2ccea40
    // DWARF: static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static void RegisterMethod(xp2::Type<"lua_State"> * L, xp2::Type<"lua_CFunction"> func, const char * funcName);
public:
    // XP2 declaration 0x2ce8f70
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ce9b60
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Lua::IMapTerritories, GameCore::Map::Territory::Container>
template<> class StaticInstance<xp2::Type<"GameCore::Lua::IMapTerritories, GameCore::Map::Territory::Container">> {
protected:
    // XP2 declaration 0x2ccecd0
    // DWARF: static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static void RegisterMethod(xp2::Type<"lua_State"> * L, xp2::Type<"lua_CFunction"> func, const char * funcName);
public:
    // XP2 declaration 0x2ce8fc0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ce9de0
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Lua::INotificationManager, GameCore::Reporting::Notification::Manager>
template<> class StaticInstance<xp2::Type<"GameCore::Lua::INotificationManager, GameCore::Reporting::Notification::Manager">> {
protected:
    // XP2 declaration 0x2cd1080
    // DWARF: static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static void RegisterMethod(xp2::Type<"lua_State"> * L, xp2::Type<"lua_CFunction"> func, const char * funcName);
public:
    // XP2 declaration 0x2ce8f10
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ce9860
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerVisibilityManager, GameCore::Map::Player::Visibility::Manager>
template<> class StaticInstance<xp2::Type<"GameCore::Lua::IPlayerVisibilityManager, GameCore::Map::Player::Visibility::Manager">> {
protected:
    // XP2 declaration 0x2cdf330
    // DWARF: static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static void RegisterMethod(xp2::Type<"lua_State"> * L, xp2::Type<"lua_CFunction"> func, const char * funcName);
public:
    // XP2 declaration 0x2ce8ec0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ce95f0
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Lua::ITunerManager, GameCore::Tuner::Manager>
template<> class StaticInstance<xp2::Type<"GameCore::Lua::ITunerManager, GameCore::Tuner::Manager">> {
public:
    // XP2 declaration 0x2ce8fa0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ce9ce0
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d3ec90
    // DWARF: static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static void RegisterMethod(xp2::Type<"lua_State"> * L, xp2::Type<"lua_CFunction"> func, const char * funcName);
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitManager, GameCore::Unit::Manager>
template<> class StaticInstance<xp2::Type<"GameCore::Lua::IUnitManager, GameCore::Unit::Manager">> {
protected:
    // XP2 declaration 0x2ce5970
    // DWARF: static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static void RegisterMethod(xp2::Type<"lua_State"> * L, xp2::Type<"lua_CFunction"> func, const char * funcName);
public:
    // XP2 declaration 0x2ce8ef0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ce9760
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Lua::IUnits, GameCore::Map::UnitContainer>
template<> class StaticInstance<xp2::Type<"GameCore::Lua::IUnits, GameCore::Map::UnitContainer">> {
protected:
    // XP2 declaration 0x2ce74b0
    // DWARF: static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static void RegisterMethod(xp2::Type<"lua_State"> * L, xp2::Type<"lua_CFunction"> func, const char * funcName);
public:
    // XP2 declaration 0x2ce8e80
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ce93f0
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
};

template<> class StaticInstance<xp2::Type<"GameCore::Lua::IWorldBuilderManager, GameCore::WorldBuilder::Manager">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Lua::IWorldBuilderManager, GameCore::WorldBuilder::Manager">> {
public:
    // XP2 declaration 0x2ce8f40
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ce99e0
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d411f0
    // DWARF: static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static void RegisterMethod(xp2::Type<"lua_State"> * L, xp2::Type<"lua_CFunction"> func, const char * funcName);
public:
    // XP2 declaration 0x2d421b0
    static const int GetStartingArgIndex();
};

template<> class StaticInstance<xp2::Type<"GameCore::Lua::IWorldBuilderManager_Inactive, GameCore::WorldBuilder::Manager">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Lua::IWorldBuilderManager_Inactive, GameCore::WorldBuilder::Manager">> {
public:
    // XP2 declaration 0x2ce8fe0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ce9ee0
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d420c0
    // DWARF: static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static void RegisterMethod(xp2::Type<"lua_State"> * L, xp2::Type<"lua_CFunction"> func, const char * funcName);
};

} // namespace xp2::GameCore::Lua
