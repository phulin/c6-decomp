#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/MethodWrapper.hpp"

#include <memory>

namespace GameCore::Lua {

template<class Derived, class InstanceType>
class StaticVirtualInstance : public MethodWrapper<Derived, InstanceType> {
public:
    // Linux XP2 template StaticVirtualInstance.GetStartingArgIndex
    static constexpr int GetStartingArgIndex() { return 1; }

    static void RegisterMethods(lua_State* L);

protected:
    // XP1/XP2 initializers share this slot. Preserve the concrete deleter
    // without inserting a new virtual destructor ahead of the method slot.
    inline static std::shared_ptr<Derived> ms_pkInitializer;

    static void RegisterMethod(lua_State* L, lua_CFunction func, const char* funcName);

    // Linux XP2 template StaticVirtualInstance.pRegister
    static int pRegister(lua_State* L) {
        detail::pushGlobalTable(L, Derived::GetInstanceName());
        if (!ms_pkInitializer) Derived::Register(L);
        ms_pkInitializer->RegisterMembers(L);
        return 0;
    }
};

template<> void StaticVirtualInstance<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>::RegisterMethods(lua_State * L);
template<> void StaticVirtualInstance<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
template<> void StaticVirtualInstance<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>::RegisterMethods(lua_State * L);
template<> void StaticVirtualInstance<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
template<> void StaticVirtualInstance<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>::RegisterMethods(lua_State * L);
template<> void StaticVirtualInstance<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
template<> void StaticVirtualInstance<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>::RegisterMethods(lua_State * L);
template<> void StaticVirtualInstance<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
template<> void StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethods(lua_State * L);
template<> void StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
template<> void StaticVirtualInstance<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>::RegisterMethods(lua_State * L);
template<> void StaticVirtualInstance<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
template<> void StaticVirtualInstance<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>::RegisterMethods(lua_State * L);
template<> void StaticVirtualInstance<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
template<> void StaticVirtualInstance<GameCore::Cache::Lua::IPlayerVisibilityManager, GameCore::Cache::Map::Player::Visibility::Manager>::RegisterMethods(lua_State * L);
template<> void StaticVirtualInstance<GameCore::Cache::Lua::IPlayerVisibilityManager, GameCore::Cache::Map::Player::Visibility::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
template<> void StaticVirtualInstance<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>::RegisterMethods(lua_State * L);
template<> void StaticVirtualInstance<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
template<> void StaticVirtualInstance<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>::RegisterMethods(lua_State * L);
template<> void StaticVirtualInstance<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
template<> void StaticVirtualInstance<GameCore::Lua::ICityManager, GameCore::City::Manager>::RegisterMethods(lua_State * L);
template<> void StaticVirtualInstance<GameCore::Lua::ICityManager, GameCore::City::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
template<> void StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::RegisterMethods(lua_State * L);
template<> void StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
template<> void StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::RegisterMethods(lua_State * L);
template<> void StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
template<> void StaticVirtualInstance<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>::RegisterMethods(lua_State * L);
template<> void StaticVirtualInstance<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);

} // namespace GameCore::Lua
