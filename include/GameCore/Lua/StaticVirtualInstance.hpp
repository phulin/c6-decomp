#pragma once

#include "xp2/types.hpp"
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
    inline static std::unique_ptr<Derived> ms_pkInitializer;

    static void RegisterMethod(lua_State* L, lua_CFunction func, const char* funcName);

    // Linux XP2 template StaticVirtualInstance.pRegister
    static int pRegister(lua_State* L) {
        detail::pushGlobalTable(L, Derived::GetInstanceName());
        if (!ms_pkInitializer) Derived::Register(L);
        ms_pkInitializer->RegisterMembers(L);
        return 0;
    }
};

// XP2 declaration 0x2770bf0
template<> void StaticVirtualInstance<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>::RegisterMethods(lua_State * L);
// XP2 declaration 0x2770c00
template<> void StaticVirtualInstance<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
// XP2 declaration 0x277c7a0
template<> void StaticVirtualInstance<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>::RegisterMethods(lua_State * L);
// XP2 declaration 0x277c7b0
template<> void StaticVirtualInstance<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
// XP2 declaration 0x27802a0
template<> void StaticVirtualInstance<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>::RegisterMethods(lua_State * L);
// XP2 declaration 0x27802b0
template<> void StaticVirtualInstance<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
// XP2 declaration 0x2781410
template<> void StaticVirtualInstance<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>::RegisterMethods(lua_State * L);
// XP2 declaration 0x2781420
template<> void StaticVirtualInstance<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
// XP2 declaration 0x2788700
template<> void StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethods(lua_State * L);
// XP2 declaration 0x2788710
template<> void StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
// XP2 declaration 0x2798d70
template<> void StaticVirtualInstance<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>::RegisterMethods(lua_State * L);
// XP2 declaration 0x2798d80
template<> void StaticVirtualInstance<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
// XP2 declaration 0x27a6390
template<> void StaticVirtualInstance<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>::RegisterMethods(lua_State * L);
// XP2 declaration 0x27a63a0
template<> void StaticVirtualInstance<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
// XP2 declaration 0x27aaa70
template<> void StaticVirtualInstance<GameCore::Cache::Lua::IPlayerVisibilityManager, GameCore::Cache::Map::Player::Visibility::Manager>::RegisterMethods(lua_State * L);
// XP2 declaration 0x27aaa80
template<> void StaticVirtualInstance<GameCore::Cache::Lua::IPlayerVisibilityManager, GameCore::Cache::Map::Player::Visibility::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
// XP2 declaration 0x27b3a10
template<> void StaticVirtualInstance<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>::RegisterMethods(lua_State * L);
// XP2 declaration 0x27b3a20
template<> void StaticVirtualInstance<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
// XP2 declaration 0x27b5bd0
template<> void StaticVirtualInstance<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>::RegisterMethods(lua_State * L);
// XP2 declaration 0x27b5be0
template<> void StaticVirtualInstance<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
// XP2 declaration 0x2ca5e50
template<> void StaticVirtualInstance<GameCore::Lua::ICityManager, GameCore::City::Manager>::RegisterMethods(lua_State * L);
// XP2 declaration 0x2ca5e60
template<> void StaticVirtualInstance<GameCore::Lua::ICityManager, GameCore::City::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
// XP2 declaration 0x2cb3c70
template<> void StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::RegisterMethods(lua_State * L);
// XP2 declaration 0x2cb3c80
template<> void StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
// XP2 declaration 0x2cbceb0
template<> void StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::RegisterMethods(lua_State * L);
// XP2 declaration 0x2cbcec0
template<> void StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
// XP2 declaration 0x2cdbaf0
template<> void StaticVirtualInstance<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>::RegisterMethods(lua_State * L);
// XP2 declaration 0x2cdbb00
template<> void StaticVirtualInstance<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);

} // namespace GameCore::Lua
