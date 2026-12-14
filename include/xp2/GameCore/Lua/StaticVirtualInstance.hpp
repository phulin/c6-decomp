#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/MethodWrapper.hpp"

namespace xp2::GameCore::Lua {

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>
template<> class StaticVirtualInstance<xp2::Type<"GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer">> {
public:
    // XP2 declaration 0x2770bf0
    // DWARF: static void RegisterMethods(lua_State * L);
    static void RegisterMethods(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2770c00
    // DWARF: static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static void RegisterMethod(xp2::Type<"lua_State"> * L, xp2::Type<"lua_CFunction"> func, const char * funcName);
    // XP2 declaration 0x2770f20
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::ICities, std::__1::default_delete<GameCore::Cache::Lua::ICities> >"> ms_pkInitializer;
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>
template<> class StaticVirtualInstance<xp2::Type<"GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager">> {
public:
    // XP2 declaration 0x277c7a0
    // DWARF: static void RegisterMethods(lua_State * L);
    static void RegisterMethods(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x277c7b0
    // DWARF: static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static void RegisterMethod(xp2::Type<"lua_State"> * L, xp2::Type<"lua_CFunction"> func, const char * funcName);
    // XP2 declaration 0x277c900
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::ICityManager, std::__1::default_delete<GameCore::Cache::Lua::ICityManager> >"> ms_pkInitializer;
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>
template<> class StaticVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager">> {
public:
    // XP2 declaration 0x27802a0
    // DWARF: static void RegisterMethods(lua_State * L);
    static void RegisterMethods(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x27802b0
    // DWARF: static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static void RegisterMethod(xp2::Type<"lua_State"> * L, xp2::Type<"lua_CFunction"> func, const char * funcName);
    // XP2 declaration 0x2780310
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::IDealManager, std::__1::default_delete<GameCore::Cache::Lua::IDealManager> >"> ms_pkInitializer;
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>
template<> class StaticVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager">> {
public:
    // XP2 declaration 0x2781410
    // DWARF: static void RegisterMethods(lua_State * L);
    static void RegisterMethods(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2781420
    // DWARF: static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static void RegisterMethod(xp2::Type<"lua_State"> * L, xp2::Type<"lua_CFunction"> func, const char * funcName);
    // XP2 declaration 0x27814f0
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::IDiplomacyManager, std::__1::default_delete<GameCore::Cache::Lua::IDiplomacyManager> >"> ms_pkInitializer;
};

template<> class StaticVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance">> {
public:
    // XP2 declaration 0x2788700
    // DWARF: static void RegisterMethods(lua_State * L);
    static void RegisterMethods(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2788710
    // DWARF: static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static void RegisterMethod(xp2::Type<"lua_State"> * L, xp2::Type<"lua_CFunction"> func, const char * funcName);
public:
    // XP2 declaration 0x278ade0
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x278b140
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::IGame, std::__1::default_delete<GameCore::Cache::Lua::IGame> >"> ms_pkInitializer;
};

template<> class StaticVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance">> {
public:
    // XP2 declaration 0x2798d70
    // DWARF: static void RegisterMethods(lua_State * L);
    static void RegisterMethods(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2798d80
    // DWARF: static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static void RegisterMethod(xp2::Type<"lua_State"> * L, xp2::Type<"lua_CFunction"> func, const char * funcName);
    // XP2 declaration 0x2799710
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::IMap, std::__1::default_delete<GameCore::Cache::Lua::IMap> >"> ms_pkInitializer;
};

template<> class StaticVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager">> {
public:
    // XP2 declaration 0x27a6390
    // DWARF: static void RegisterMethods(lua_State * L);
    static void RegisterMethods(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x27a63a0
    // DWARF: static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static void RegisterMethod(xp2::Type<"lua_State"> * L, xp2::Type<"lua_CFunction"> func, const char * funcName);
public:
    // XP2 declaration 0x27a6610
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x27a6620
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::IPlayerManager, std::__1::default_delete<GameCore::Cache::Lua::IPlayerManager> >"> ms_pkInitializer;
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerVisibilityManager, GameCore::Cache::Map::Player::Visibility::Manager>
template<> class StaticVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IPlayerVisibilityManager, GameCore::Cache::Map::Player::Visibility::Manager">> {
public:
    // XP2 declaration 0x27aaa70
    // DWARF: static void RegisterMethods(lua_State * L);
    static void RegisterMethods(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x27aaa80
    // DWARF: static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static void RegisterMethod(xp2::Type<"lua_State"> * L, xp2::Type<"lua_CFunction"> func, const char * funcName);
    // XP2 declaration 0x27aaae0
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::IPlayerVisibilityManager, std::__1::default_delete<GameCore::Cache::Lua::IPlayerVisibilityManager> >"> ms_pkInitializer;
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>
template<> class StaticVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager">> {
public:
    // XP2 declaration 0x27b3a10
    // DWARF: static void RegisterMethods(lua_State * L);
    static void RegisterMethods(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x27b3a20
    // DWARF: static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static void RegisterMethod(xp2::Type<"lua_State"> * L, xp2::Type<"lua_CFunction"> func, const char * funcName);
    // XP2 declaration 0x27b4120
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::IUnitManager, std::__1::default_delete<GameCore::Cache::Lua::IUnitManager> >"> ms_pkInitializer;
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>
template<> class StaticVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer">> {
public:
    // XP2 declaration 0x27b5bd0
    // DWARF: static void RegisterMethods(lua_State * L);
    static void RegisterMethods(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x27b5be0
    // DWARF: static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static void RegisterMethod(xp2::Type<"lua_State"> * L, xp2::Type<"lua_CFunction"> func, const char * funcName);
    // XP2 declaration 0x27b5d80
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::IUnits, std::__1::default_delete<GameCore::Cache::Lua::IUnits> >"> ms_pkInitializer;
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Lua::ICityManager, GameCore::City::Manager>
template<> class StaticVirtualInstance<xp2::Type<"GameCore::Lua::ICityManager, GameCore::City::Manager">> {
public:
    // XP2 declaration 0x2ca5e50
    // DWARF: static void RegisterMethods(lua_State * L);
    static void RegisterMethods(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ca5e60
    // DWARF: static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static void RegisterMethod(xp2::Type<"lua_State"> * L, xp2::Type<"lua_CFunction"> func, const char * funcName);
    // XP2 declaration 0x2ca5ec0
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Lua::ICityManager, std::__1::default_delete<GameCore::Lua::ICityManager> >"> ms_pkInitializer;
};

template<> class StaticVirtualInstance<xp2::Type<"GameCore::Lua::IGame, GameCore::Game::Instance">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Lua::IGame, GameCore::Game::Instance">> {
public:
    // XP2 declaration 0x2cb3c70
    // DWARF: static void RegisterMethods(lua_State * L);
    static void RegisterMethods(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2cb3c80
    // DWARF: static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static void RegisterMethod(xp2::Type<"lua_State"> * L, xp2::Type<"lua_CFunction"> func, const char * funcName);
public:
    // XP2 declaration 0x2cb52b0
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2cb5500
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Lua::IGame, std::__1::default_delete<GameCore::Lua::IGame> >"> ms_pkInitializer;
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Lua::IGameEffects, GameEffects::Instance>
template<> class StaticVirtualInstance<xp2::Type<"GameCore::Lua::IGameEffects, GameEffects::Instance">> {
public:
    // XP2 declaration 0x2cbceb0
    // DWARF: static void RegisterMethods(lua_State * L);
    static void RegisterMethods(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2cbcec0
    // DWARF: static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static void RegisterMethod(xp2::Type<"lua_State"> * L, xp2::Type<"lua_CFunction"> func, const char * funcName);
    // XP2 declaration 0x2cbcf20
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Lua::IGameEffects, std::__1::default_delete<GameCore::Lua::IGameEffects> >"> ms_pkInitializer;
};

template<> class StaticVirtualInstance<xp2::Type<"GameCore::Lua::IPlayerManager, GameCore::Player::Manager">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerManager, GameCore::Player::Manager">> {
public:
    // XP2 declaration 0x2cdbaf0
    // DWARF: static void RegisterMethods(lua_State * L);
    static void RegisterMethods(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2cdbb00
    // DWARF: static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static void RegisterMethod(xp2::Type<"lua_State"> * L, xp2::Type<"lua_CFunction"> func, const char * funcName);
    // XP2 declaration 0x2cdbc00
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Lua::IPlayerManager, std::__1::default_delete<GameCore::Lua::IPlayerManager> >"> ms_pkInitializer;
};

} // namespace xp2::GameCore::Lua
