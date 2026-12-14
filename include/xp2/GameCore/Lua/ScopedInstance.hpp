#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/MethodWrapper.hpp"

namespace xp2::GameCore::Lua {

template<> class ScopedInstance<xp2::Type<"GameCore::Cache::Lua::ICityPower, GameCore::Cache::City::Power">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICityPower, GameCore::Cache::City::Power">> {
protected:
    // XP2 declaration 0x277e880
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x277e890
    // DWARF: static GameCore::Cache::City::Power * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::City::Power * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x280f870
    // DWARF: static void Push(lua_State * L, GameCore::Cache::City::Power * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::City::Power * pkType);
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IEmergencyManager, GameCore::Cache::Emergency::Manager>
template<> class ScopedInstance<xp2::Type<"GameCore::Cache::Lua::IEmergencyManager, GameCore::Cache::Emergency::Manager">> {
protected:
    // XP2 declaration 0x2785da0
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2785db0
    // DWARF: static GameCore::Cache::Emergency::Manager * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::Emergency::Manager * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x280e090
    // DWARF: static void Push(lua_State * L, GameCore::Cache::Emergency::Manager * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::Emergency::Manager * pkType);
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameCulture, GameCore::Cache::Game::Culture>
template<> class ScopedInstance<xp2::Type<"GameCore::Cache::Lua::IGameCulture, GameCore::Cache::Game::Culture">> {
public:
    // XP2 declaration 0x278a940
    // DWARF: static void Push(lua_State * L, GameCore::Cache::Game::Culture * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::Game::Culture * pkType);
protected:
    // XP2 declaration 0x278b720
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x278b730
    // DWARF: static GameCore::Cache::Game::Culture * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::Game::Culture * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
};

template<> class ScopedInstance<xp2::Type<"GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras">> {
protected:
    // XP2 declaration 0x278e8b0
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x278e8c0
    // DWARF: static GameCore::Cache::Game::Eras * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::Game::Eras * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x278eb00
    static const int GetStartingArgIndex();
    // XP2 declaration 0x280e570
    // DWARF: static void Push(lua_State * L, GameCore::Cache::Game::Eras * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::Game::Eras * pkType);
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameTechs, GameCore::Cache::Game::Techs>
template<> class ScopedInstance<xp2::Type<"GameCore::Cache::Lua::IGameTechs, GameCore::Cache::Game::Techs">> {
public:
    // XP2 declaration 0x278a6e0
    // DWARF: static void Push(lua_State * L, GameCore::Cache::Game::Techs * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::Game::Techs * pkType);
protected:
    // XP2 declaration 0x2796d10
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2796d20
    // DWARF: static GameCore::Cache::Game::Techs * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::Game::Techs * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
};

template<> class ScopedInstance<xp2::Type<"GameCore::Cache::Lua::IUnitRockBand, GameCore::Cache::Unit::RockBand">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IUnitRockBand, GameCore::Cache::Unit::RockBand">> {
protected:
    // XP2 declaration 0x27b4760
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27b4770
    // DWARF: static GameCore::Cache::Unit::RockBand * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::Unit::RockBand * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2814710
    // DWARF: static void Push(lua_State * L, GameCore::Cache::Unit::RockBand * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::Unit::RockBand * pkType);
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IWorldCongress, GameCore::Cache::Congress::Manager>
template<> class ScopedInstance<xp2::Type<"GameCore::Cache::Lua::IWorldCongress, GameCore::Cache::Congress::Manager">> {
protected:
    // XP2 declaration 0x27ba6f0
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27ba700
    // DWARF: static GameCore::Cache::Congress::Manager * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::Congress::Manager * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2812760
    // DWARF: static void Push(lua_State * L, GameCore::Cache::Congress::Manager * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::Congress::Manager * pkType);
};

template<> class ScopedInstance<xp2::Type<"GameCore::Lua::IAiDiplomacy, GameCore::AI::Diplomatic">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Lua::IAiDiplomacy, GameCore::AI::Diplomatic">> {
protected:
    // XP2 declaration 0x2c9f6a0
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2c9f6b0
    // DWARF: static GameCore::AI::Diplomatic * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::AI::Diplomatic * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2c9f800
    static const int GetStartingArgIndex();
    // XP2 declaration 0x2cd59c0
    // DWARF: static void Push(lua_State * L, GameCore::AI::Diplomatic * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::AI::Diplomatic * pkType);
};

template<> class ScopedInstance<xp2::Type<"GameCore::Lua::IAiMilitary, GameCore::AI::Military">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Lua::IAiMilitary, GameCore::AI::Military">> {
protected:
    // XP2 declaration 0x2c9fc60
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2c9fd20
    static const int GetStartingArgIndex();
    // XP2 declaration 0x2c9fd30
    // DWARF: static GameCore::AI::Military * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::AI::Military * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2cd5c10
    // DWARF: static void Push(lua_State * L, GameCore::AI::Military * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::AI::Military * pkType);
};

template<> class ScopedInstance<xp2::Type<"GameCore::Lua::IAiReligious, GameCore::AI::Religious">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Lua::IAiReligious, GameCore::AI::Religious">> {
protected:
    // XP2 declaration 0x2ca0370
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ca0400
    static const int GetStartingArgIndex();
    // XP2 declaration 0x2ca0410
    // DWARF: static GameCore::AI::Religious * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::AI::Religious * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2cd5e60
    // DWARF: static void Push(lua_State * L, GameCore::AI::Religious * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::AI::Religious * pkType);
};

template<> class ScopedInstance<xp2::Type<"GameCore::Lua::IBarbarianTribes, GameCore::Barbarian::Manager">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Lua::IBarbarianTribes, GameCore::Barbarian::Manager">> {
protected:
    // XP2 declaration 0x2ca0900
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ca0990
    static const int GetStartingArgIndex();
    // XP2 declaration 0x2ca09a0
    // DWARF: static GameCore::Barbarian::Manager * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Barbarian::Manager * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2cb4710
    // DWARF: static void Push(lua_State * L, GameCore::Barbarian::Manager * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Barbarian::Manager * pkType);
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Lua::ICityBuildQueue, GameCore::City::BuildQueue>
template<> class ScopedInstance<xp2::Type<"GameCore::Lua::ICityBuildQueue, GameCore::City::BuildQueue">> {
public:
    // XP2 declaration 0x2ca2870
    // DWARF: static void Push(lua_State * L, GameCore::City::BuildQueue * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::City::BuildQueue * pkType);
protected:
    // XP2 declaration 0x2ca3c10
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ca3c20
    // DWARF: static GameCore::City::BuildQueue * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::City::BuildQueue * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
};

template<> class ScopedInstance<xp2::Type<"GameCore::Lua::ICityBuildings, GameCore::City::Buildings">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Lua::ICityBuildings, GameCore::City::Buildings">> {
public:
    // XP2 declaration 0x2ca2180
    // DWARF: static void Push(lua_State * L, GameCore::City::Buildings * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::City::Buildings * pkType);
protected:
    // XP2 declaration 0x2ca4150
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ca4160
    // DWARF: static GameCore::City::Buildings * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::City::Buildings * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2ca42b0
    static const int GetStartingArgIndex();
};

template<> class ScopedInstance<xp2::Type<"GameCore::Lua::ICityCitizens, GameCore::City::Citizens">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Lua::ICityCitizens, GameCore::City::Citizens">> {
public:
    // XP2 declaration 0x2ca23d0
    // DWARF: static void Push(lua_State * L, GameCore::City::Citizens * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::City::Citizens * pkType);
protected:
    // XP2 declaration 0x2ca4540
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ca45c0
    static const int GetStartingArgIndex();
    // XP2 declaration 0x2ca45d0
    // DWARF: static GameCore::City::Citizens * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::City::Citizens * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
};

template<> class ScopedInstance<xp2::Type<"GameCore::Lua::ICityDistricts, GameCore::City::Districts">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Lua::ICityDistricts, GameCore::City::Districts">> {
public:
    // XP2 declaration 0x2ca2ac0
    // DWARF: static void Push(lua_State * L, GameCore::City::Districts * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::City::Districts * pkType);
protected:
    // XP2 declaration 0x2ca4ce0
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ca4cf0
    // DWARF: static GameCore::City::Districts * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::City::Districts * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2ca5090
    static const int GetStartingArgIndex();
};

template<> class ScopedInstance<xp2::Type<"GameCore::Lua::ICityGrowth, GameCore::City::Growth">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Lua::ICityGrowth, GameCore::City::Growth">> {
public:
    // XP2 declaration 0x2ca2620
    // DWARF: static void Push(lua_State * L, GameCore::City::Growth * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::City::Growth * pkType);
protected:
    // XP2 declaration 0x2ca55f0
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ca5650
    // DWARF: static GameCore::City::Growth * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::City::Growth * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
};

template<> class ScopedInstance<xp2::Type<"GameCore::Lua::ICityReligion, GameCore::City::Religion">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Lua::ICityReligion, GameCore::City::Religion">> {
public:
    // XP2 declaration 0x2ca2d10
    // DWARF: static void Push(lua_State * L, GameCore::City::Religion * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::City::Religion * pkType);
protected:
    // XP2 declaration 0x2ca6360
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ca6370
    // DWARF: static GameCore::City::Religion * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::City::Religion * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
};

template<> class ScopedInstance<xp2::Type<"GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance">> {
protected:
    // XP2 declaration 0x2ca95c0
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ca95d0
    // DWARF: static GameCore::Diplomacy::Deal::Instance * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Diplomacy::Deal::Instance * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2ca9aa0
    static const int GetStartingArgIndex();
    // XP2 declaration 0x2cab7c0
    // DWARF: static void Push(lua_State * L, GameCore::Diplomacy::Deal::Instance * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Diplomacy::Deal::Instance * pkType);
};

template<> class ScopedInstance<xp2::Type<"GameCore::Lua::IDealItem, GameCore::Diplomacy::Deal::Item::Instance">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Lua::IDealItem, GameCore::Diplomacy::Deal::Item::Instance">> {
public:
    // XP2 declaration 0x2ca96c0
    // DWARF: static void Push(lua_State * L, GameCore::Diplomacy::Deal::Item::Instance * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Diplomacy::Deal::Item::Instance * pkType);
    // XP2 declaration 0x2ca9950
    // DWARF: static GameCore::Diplomacy::Deal::Item::Instance * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Diplomacy::Deal::Item::Instance * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
protected:
    // XP2 declaration 0x2caad80
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2caae90
    static const int GetStartingArgIndex();
};

template<> class ScopedInstance<xp2::Type<"GameCore::Lua::IDistrict, GameCore::District::Instance">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Lua::IDistrict, GameCore::District::Instance">> {
public:
    // XP2 declaration 0x2ca3d10
    // DWARF: static GameCore::District::Instance * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::District::Instance * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2ca4dd0
    // DWARF: static void Push(lua_State * L, GameCore::District::Instance * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::District::Instance * pkType);
protected:
    // XP2 declaration 0x2cac000
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cac220
    static const int GetStartingArgIndex();
};

template<> class ScopedInstance<xp2::Type<"GameCore::Lua::IFreeCities, GameCore::FreeCities::Instance">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Lua::IFreeCities, GameCore::FreeCities::Instance">> {
protected:
    // XP2 declaration 0x2cb2540
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cb2550
    // DWARF: static GameCore::FreeCities::Instance * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::FreeCities::Instance * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2cea1b0
    // DWARF: static void Push(lua_State * L, GameCore::FreeCities::Instance * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::FreeCities::Instance * pkType);
};

template<> class ScopedInstance<xp2::Type<"GameCore::Lua::IGameGreatPeople, GameCore::Game::GreatPeople">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Lua::IGameGreatPeople, GameCore::Game::GreatPeople">> {
public:
    // XP2 declaration 0x2cb4270
    // DWARF: static void Push(lua_State * L, GameCore::Game::GreatPeople * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Game::GreatPeople * pkType);
protected:
    // XP2 declaration 0x2cbd900
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cbd910
    // DWARF: static GameCore::Game::GreatPeople * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Game::GreatPeople * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2cbda60
    static const int GetStartingArgIndex();
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Lua::IMapArea, GameCore::Map::Area::Instance>
template<> class ScopedInstance<xp2::Type<"GameCore::Lua::IMapArea, GameCore::Map::Area::Instance">> {
protected:
    // XP2 declaration 0x2cc5370
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cc5380
    // DWARF: static GameCore::Map::Area::Instance * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Map::Area::Instance * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2cc58d0
    // DWARF: static void Push(lua_State * L, GameCore::Map::Area::Instance * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Map::Area::Instance * pkType);
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Lua::IMapAreaPortal, GameCore::Map::Route::Portal::AreaInstance>
template<> class ScopedInstance<xp2::Type<"GameCore::Lua::IMapAreaPortal, GameCore::Map::Route::Portal::AreaInstance">> {
protected:
    // XP2 declaration 0x2ccaaa0
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ccaab0
    // DWARF: static GameCore::Map::Route::Portal::AreaInstance * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static xp2::Type<"GameCore::Map::Route::Portal::AreaInstance"> * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2ccc7f0
    // DWARF: static void Push(lua_State * L, GameCore::Map::Route::Portal::AreaInstance * pkType);
    static void Push(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::Map::Route::Portal::AreaInstance"> * pkType);
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Lua::IMapFeature, GameCore::Map::Plot::Instance>
template<> class ScopedInstance<xp2::Type<"GameCore::Lua::IMapFeature, GameCore::Map::Plot::Instance">> {
protected:
    // XP2 declaration 0x2cc5ed0
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cc5ee0
    // DWARF: static GameCore::Map::Plot::Instance * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Map::Plot::Instance * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2cc9930
    // DWARF: static void Push(lua_State * L, GameCore::Map::Plot::Instance * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Map::Plot::Instance * pkType);
};

template<> class ScopedInstance<xp2::Type<"GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance">> {
public:
    // XP2 declaration 0x2798dd0
    // DWARF: static void Push(lua_State * L, GameCore::Map::Plot::Instance * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Map::Plot::Instance * pkType);
    // XP2 declaration 0x27a7820
    // DWARF: static GameCore::Map::Plot::Instance * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Map::Plot::Instance * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
protected:
    // XP2 declaration 0x2cc9880
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cc9d50
    static const int GetStartingArgIndex();
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>
template<> class ScopedInstance<xp2::Type<"GameCore::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector">> {
public:
    // XP2 declaration 0x2cc4b00
    // DWARF: static void Push(lua_State * L, GameCore::Map::ComponentIDFixedVector * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Map::ComponentIDFixedVector * pkType);
protected:
    // XP2 declaration 0x2cca490
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cca4a0
    // DWARF: static GameCore::Map::ComponentIDFixedVector * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Map::ComponentIDFixedVector * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Lua::IMapTerritory, GameCore::Map::Territory::Instance>
template<> class ScopedInstance<xp2::Type<"GameCore::Lua::IMapTerritory, GameCore::Map::Territory::Instance">> {
public:
    // XP2 declaration 0x2cced10
    // DWARF: static void Push(lua_State * L, GameCore::Map::Territory::Instance * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Map::Territory::Instance * pkType);
protected:
    // XP2 declaration 0x2ccf600
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ccf610
    // DWARF: static GameCore::Map::Territory::Instance * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Map::Territory::Instance * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
};

template<> class ScopedInstance<xp2::Type<"GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance">> {
protected:
    // XP2 declaration 0x2cd0200
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cd0210
    // DWARF: static GameCore::Reporting::Notification::Instance * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Reporting::Notification::Instance * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2cd10d0
    // DWARF: static void Push(lua_State * L, GameCore::Reporting::Notification::Instance * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Reporting::Notification::Instance * pkType);
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCities, GameCore::Player::Cities>
template<> class ScopedInstance<xp2::Type<"GameCore::Lua::IPlayerCities, GameCore::Player::Cities">> {
public:
    // XP2 declaration 0x2cd3650
    // DWARF: static void Push(lua_State * L, GameCore::Player::Cities * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Player::Cities * pkType);
protected:
    // XP2 declaration 0x2cd68e0
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cd68f0
    // DWARF: static GameCore::Player::Cities * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Player::Cities * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
};

template<> class ScopedInstance<xp2::Type<"GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance">> {
protected:
    // XP2 declaration 0x2cd6f70
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cd6f80
    // DWARF: static void Push(lua_State * L, GameCore::Configuration::Player::Instance * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Configuration::Player::Instance * pkType);
    // XP2 declaration 0x2cd71d0
    // DWARF: static GameCore::Configuration::Player::Instance * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Configuration::Player::Instance * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2cd7380
    static const int GetStartingArgIndex();
};

template<> class ScopedInstance<xp2::Type<"GameCore::Lua::IPlayerEras, GameCore::Player::Eras">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerEras, GameCore::Player::Eras">> {
public:
    // XP2 declaration 0x2cd5770
    // DWARF: static void Push(lua_State * L, GameCore::Player::Eras * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Player::Eras * pkType);
protected:
    // XP2 declaration 0x2cd9c50
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cd9c60
    // DWARF: static GameCore::Player::Eras * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Player::Eras * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
};

template<> class ScopedInstance<xp2::Type<"GameCore::Lua::IPlayerGreatPeoplePoints, GameCore::Player::GreatPeoplePoints">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerGreatPeoplePoints, GameCore::Player::GreatPeoplePoints">> {
public:
    // XP2 declaration 0x2cd52d0
    // DWARF: static void Push(lua_State * L, GameCore::Player::GreatPeoplePoints * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Player::GreatPeoplePoints * pkType);
protected:
    // XP2 declaration 0x2cda2b0
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cda2c0
    // DWARF: static GameCore::Player::GreatPeoplePoints * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Player::GreatPeoplePoints * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2cda420
    static const int GetStartingArgIndex();
};

template<> class ScopedInstance<xp2::Type<"GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence">> {
public:
    // XP2 declaration 0x2cd5520
    // DWARF: static void Push(lua_State * L, GameCore::Player::Influence * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Player::Influence * pkType);
protected:
    // XP2 declaration 0x2cda7d0
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cda7e0
    // DWARF: static GameCore::Player::Influence * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Player::Influence * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2cdaa20
    static const int GetStartingArgIndex();
};

template<> class ScopedInstance<xp2::Type<"GameCore::Lua::IPlayerReligion, GameCore::Player::Religion">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerReligion, GameCore::Player::Religion">> {
public:
    // XP2 declaration 0x2cd4bc0
    // DWARF: static void Push(lua_State * L, GameCore::Player::Religion * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Player::Religion * pkType);
protected:
    // XP2 declaration 0x2cdbfb0
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cdbfc0
    // DWARF: static GameCore::Player::Religion * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Player::Religion * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2cdc170
    static const int GetStartingArgIndex();
};

template<> class ScopedInstance<xp2::Type<"GameCore::Lua::IPlayerTechs, GameCore::Player::Techs">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerTechs, GameCore::Player::Techs">> {
public:
    // XP2 declaration 0x2cd3d60
    // DWARF: static void Push(lua_State * L, GameCore::Player::Techs * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Player::Techs * pkType);
protected:
    // XP2 declaration 0x2cdd320
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cdd330
    // DWARF: static GameCore::Player::Techs * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Player::Techs * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2cdd4e0
    static const int GetStartingArgIndex();
};

template<> class ScopedInstance<xp2::Type<"GameCore::Lua::IPlayerTreasury, GameCore::Player::Treasury">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerTreasury, GameCore::Player::Treasury">> {
public:
    // XP2 declaration 0x2cd4490
    // DWARF: static void Push(lua_State * L, GameCore::Player::Treasury * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Player::Treasury * pkType);
protected:
    // XP2 declaration 0x2cdde30
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cdde40
    // DWARF: static GameCore::Player::Treasury * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Player::Treasury * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2cddff0
    static const int GetStartingArgIndex();
};

template<> class ScopedInstance<xp2::Type<"GameCore::Lua::IPlayerUnits, GameCore::Player::Units">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerUnits, GameCore::Player::Units">> {
public:
    // XP2 declaration 0x2cd3b10
    // DWARF: static void Push(lua_State * L, GameCore::Player::Units * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Player::Units * pkType);
protected:
    // XP2 declaration 0x2cde4e0
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cde4f0
    // DWARF: static GameCore::Player::Units * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Player::Units * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2cde640
    static const int GetStartingArgIndex();
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference>
template<> class ScopedInstance<xp2::Type<"GameCore::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference">> {
protected:
    // XP2 declaration 0x2cdef20
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cdef30
    // DWARF: static void Push(lua_State * L, GameCore::Lua::PlayerReference * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Lua::PlayerReference * pkType);
    // XP2 declaration 0x2cdf180
    // DWARF: static GameCore::Lua::PlayerReference * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Lua::PlayerReference * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerWMDs, GameCore::Player::WMDs>
template<> class ScopedInstance<xp2::Type<"GameCore::Lua::IPlayerWMDs, GameCore::Player::WMDs">> {
public:
    // XP2 declaration 0x2cd4e10
    // DWARF: static void Push(lua_State * L, GameCore::Player::WMDs * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Player::WMDs * pkType);
protected:
    // XP2 declaration 0x2cdf510
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cdf520
    // DWARF: static GameCore::Player::WMDs * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Player::WMDs * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
};

template<> class ScopedInstance<xp2::Type<"GameCore::Lua::IQuestsManager, GameCore::Quests::Manager">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Lua::IQuestsManager, GameCore::Quests::Manager">> {
public:
    // XP2 declaration 0x2cb44c0
    // DWARF: static void Push(lua_State * L, GameCore::Quests::Manager * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Quests::Manager * pkType);
protected:
    // XP2 declaration 0x2cdf660
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cdf710
    static const int GetStartingArgIndex();
    // XP2 declaration 0x2cdf720
    // DWARF: static GameCore::Quests::Manager * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Quests::Manager * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Lua::ITradeManager, GameCore::Trade::Manager>
template<> class ScopedInstance<xp2::Type<"GameCore::Lua::ITradeManager, GameCore::Trade::Manager">> {
public:
    // XP2 declaration 0x2cb3db0
    // DWARF: static void Push(lua_State * L, GameCore::Trade::Manager * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Trade::Manager * pkType);
protected:
    // XP2 declaration 0x2ce0f60
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ce0f70
    // DWARF: static GameCore::Trade::Manager * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Trade::Manager * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
};

template<> class ScopedInstance<xp2::Type<"GameCore::Lua::IUnit, GameCore::Unit::Instance">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Lua::IUnit, GameCore::Unit::Instance">> {
public:
    // XP2 declaration 0x2cb50b0
    // DWARF: static GameCore::Unit::Instance * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Unit::Instance * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2cca580
    // DWARF: static void Push(lua_State * L, GameCore::Unit::Instance * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Unit::Instance * pkType);
protected:
    // XP2 declaration 0x2ce2f30
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ce3910
    static const int GetStartingArgIndex();
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitAbility, GameCore::Unit::Instance>
template<> class ScopedInstance<xp2::Type<"GameCore::Lua::IUnitAbility, GameCore::Unit::Instance">> {
public:
    // XP2 declaration 0x2ce3640
    // DWARF: static void Push(lua_State * L, GameCore::Unit::Instance * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Unit::Instance * pkType);
protected:
    // XP2 declaration 0x2ce3ec0
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ce3ed0
    // DWARF: static GameCore::Unit::Instance * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Unit::Instance * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
};

template<> class ScopedInstance<xp2::Type<"GameCore::Lua::IUnitExperience, GameCore::Unit::Experience">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Lua::IUnitExperience, GameCore::Unit::Experience">> {
public:
    // XP2 declaration 0x2ce2f40
    // DWARF: static void Push(lua_State * L, GameCore::Unit::Experience * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Unit::Experience * pkType);
protected:
    // XP2 declaration 0x2ce4310
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ce4320
    // DWARF: static GameCore::Unit::Experience * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Unit::Experience * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2ce44b0
    static const int GetStartingArgIndex();
};

template<> class ScopedInstance<xp2::Type<"GameCore::Lua::IUnitGreatPerson, GameCore::Unit::GreatPerson">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Lua::IUnitGreatPerson, GameCore::Unit::GreatPerson">> {
public:
    // XP2 declaration 0x2ce3190
    // DWARF: static void Push(lua_State * L, GameCore::Unit::GreatPerson * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Unit::GreatPerson * pkType);
protected:
    // XP2 declaration 0x2ce47d0
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ce47e0
    // DWARF: static GameCore::Unit::GreatPerson * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Unit::GreatPerson * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
};

template<> class ScopedInstance<xp2::Type<"GameCore::Lua::IUnitReligion, GameCore::Unit::Religion">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Lua::IUnitReligion, GameCore::Unit::Religion">> {
public:
    // XP2 declaration 0x2ce33e0
    // DWARF: static void Push(lua_State * L, GameCore::Unit::Religion * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Unit::Religion * pkType);
protected:
    // XP2 declaration 0x2ce60f0
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ce6100
    // DWARF: static GameCore::Unit::Religion * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Unit::Religion * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2ce62a0
    static const int GetStartingArgIndex();
};

template<> class ScopedInstance<xp2::Type<"GameCore::Lua::IUnitRockBand, GameCore::Unit::RockBand">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Lua::IUnitRockBand, GameCore::Unit::RockBand">> {
protected:
    // XP2 declaration 0x2ce66b0
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ce6710
    // DWARF: static GameCore::Unit::RockBand * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Unit::RockBand * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Lua::IWorldBuilderCityManager, GameCore::WorldBuilder::City::Manager>
template<> class ScopedInstance<xp2::Type<"GameCore::Lua::IWorldBuilderCityManager, GameCore::WorldBuilder::City::Manager">> {
protected:
    // XP2 declaration 0x2d40240
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2d40250
    // DWARF: static GameCore::WorldBuilder::City::Manager * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::WorldBuilder::City::Manager * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2d41720
    // DWARF: static void Push(lua_State * L, GameCore::WorldBuilder::City::Manager * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::WorldBuilder::City::Manager * pkType);
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Lua::IWorldBuilderConfigurationManager, GameCore::WorldBuilder::Configuration::Manager>
template<> class ScopedInstance<xp2::Type<"GameCore::Lua::IWorldBuilderConfigurationManager, GameCore::WorldBuilder::Configuration::Manager">> {
protected:
    // XP2 declaration 0x2d40920
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2d40930
    // DWARF: static GameCore::WorldBuilder::Configuration::Manager * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::WorldBuilder::Configuration::Manager * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2d41e40
    // DWARF: static void Push(lua_State * L, GameCore::WorldBuilder::Configuration::Manager * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::WorldBuilder::Configuration::Manager * pkType);
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Lua::IWorldBuilderMapManager, GameCore::WorldBuilder::Map::Manager>
template<> class ScopedInstance<xp2::Type<"GameCore::Lua::IWorldBuilderMapManager, GameCore::WorldBuilder::Map::Manager">> {
public:
    // XP2 declaration 0x2d41980
    // DWARF: static void Push(lua_State * L, GameCore::WorldBuilder::Map::Manager * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::WorldBuilder::Map::Manager * pkType);
protected:
    // XP2 declaration 0x2d45540
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2d45550
    // DWARF: static GameCore::WorldBuilder::Map::Manager * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::WorldBuilder::Map::Manager * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Lua::IWorldBuilderModManager, GameCore::WorldBuilder::Mod::Manager>
template<> class ScopedInstance<xp2::Type<"GameCore::Lua::IWorldBuilderModManager, GameCore::WorldBuilder::Mod::Manager">> {
public:
    // XP2 declaration 0x2d41be0
    // DWARF: static void Push(lua_State * L, GameCore::WorldBuilder::Mod::Manager * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::WorldBuilder::Mod::Manager * pkType);
protected:
    // XP2 declaration 0x2d464b0
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2d464c0
    // DWARF: static GameCore::WorldBuilder::Mod::Manager * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::WorldBuilder::Mod::Manager * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Lua::IWorldBuilderPlayerManager, GameCore::WorldBuilder::Player::Manager>
template<> class ScopedInstance<xp2::Type<"GameCore::Lua::IWorldBuilderPlayerManager, GameCore::WorldBuilder::Player::Manager">> {
public:
    // XP2 declaration 0x2d41260
    // DWARF: static void Push(lua_State * L, GameCore::WorldBuilder::Player::Manager * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::WorldBuilder::Player::Manager * pkType);
protected:
    // XP2 declaration 0x2d47ac0
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2d47ad0
    // DWARF: static GameCore::WorldBuilder::Player::Manager * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::WorldBuilder::Player::Manager * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Lua::IWorldBuilderUnitManager, GameCore::WorldBuilder::Unit::Manager>
template<> class ScopedInstance<xp2::Type<"GameCore::Lua::IWorldBuilderUnitManager, GameCore::WorldBuilder::Unit::Manager">> {
public:
    // XP2 declaration 0x2d414c0
    // DWARF: static void Push(lua_State * L, GameCore::WorldBuilder::Unit::Manager * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::WorldBuilder::Unit::Manager * pkType);
protected:
    // XP2 declaration 0x2d48150
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2d48160
    // DWARF: static GameCore::WorldBuilder::Unit::Manager * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::WorldBuilder::Unit::Manager * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
};

} // namespace xp2::GameCore::Lua
