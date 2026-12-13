#pragma once

#if 0 // XP2 scaffold
// GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>
namespace GameCore::Lua {
class StaticVirtualInstance<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer> {
private:
    /* template argument Derived = GameCore::Cache::Lua::ICities */
    /* template argument InstanceType = GameCore::Cache::Map::CityContainer */
public:
    // XP2 declaration 0x2770bf0
    static void RegisterMethods(lua_State * L);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2770f20
    static int pRegister(lua_State * L);
    // XP2 declaration 0x2770c00
    static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static std::__1::unique_ptr<GameCore::Cache::Lua::ICities, std::__1::default_delete<GameCore::Cache::Lua::ICities> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>
namespace GameCore::Lua {
class StaticVirtualInstance<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager> {
private:
    /* template argument Derived = GameCore::Cache::Lua::ICityManager */
    /* template argument InstanceType = GameCore::Cache::City::Manager */
public:
    // XP2 declaration 0x277c7a0
    static void RegisterMethods(lua_State * L);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x277c900
    static int pRegister(lua_State * L);
    // XP2 declaration 0x277c7b0
    static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static std::__1::unique_ptr<GameCore::Cache::Lua::ICityManager, std::__1::default_delete<GameCore::Cache::Lua::ICityManager> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>
namespace GameCore::Lua {
class StaticVirtualInstance<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IDealManager */
    /* template argument InstanceType = GameCore::Cache::Diplomacy::Deal::Manager */
public:
    // XP2 declaration 0x27802a0
    static void RegisterMethods(lua_State * L);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2780310
    static int pRegister(lua_State * L);
    // XP2 declaration 0x27802b0
    static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static std::__1::unique_ptr<GameCore::Cache::Lua::IDealManager, std::__1::default_delete<GameCore::Cache::Lua::IDealManager> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>
namespace GameCore::Lua {
class StaticVirtualInstance<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IDiplomacyManager */
    /* template argument InstanceType = GameCore::Cache::Diplomacy::Manager */
public:
    // XP2 declaration 0x2781410
    static void RegisterMethods(lua_State * L);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x27814f0
    static int pRegister(lua_State * L);
    // XP2 declaration 0x2781420
    static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static std::__1::unique_ptr<GameCore::Cache::Lua::IDiplomacyManager, std::__1::default_delete<GameCore::Cache::Lua::IDiplomacyManager> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>
namespace GameCore::Lua {
class StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IGame */
    /* template argument InstanceType = GameCore::Cache::Game::Instance */
public:
    // XP2 declaration 0x2788700
    static void RegisterMethods(lua_State * L);
    // XP2 declaration 0x278ade0
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x278b140
    static int pRegister(lua_State * L);
    // XP2 declaration 0x2788710
    static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static std::__1::unique_ptr<GameCore::Cache::Lua::IGame, std::__1::default_delete<GameCore::Cache::Lua::IGame> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>
namespace GameCore::Lua {
class StaticVirtualInstance<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IMap */
    /* template argument InstanceType = GameCore::Cache::Map::Instance */
public:
    // XP2 declaration 0x2798d70
    static void RegisterMethods(lua_State * L);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2799710
    static int pRegister(lua_State * L);
    // XP2 declaration 0x2798d80
    static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static std::__1::unique_ptr<GameCore::Cache::Lua::IMap, std::__1::default_delete<GameCore::Cache::Lua::IMap> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>
namespace GameCore::Lua {
class StaticVirtualInstance<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IPlayerManager */
    /* template argument InstanceType = GameCore::Cache::Player::Manager */
public:
    // XP2 declaration 0x27a6390
    static void RegisterMethods(lua_State * L);
    // XP2 declaration 0x27a6610
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x27a6620
    static int pRegister(lua_State * L);
    // XP2 declaration 0x27a63a0
    static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static std::__1::unique_ptr<GameCore::Cache::Lua::IPlayerManager, std::__1::default_delete<GameCore::Cache::Lua::IPlayerManager> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IPlayerVisibilityManager, GameCore::Cache::Map::Player::Visibility::Manager>
namespace GameCore::Lua {
class StaticVirtualInstance<GameCore::Cache::Lua::IPlayerVisibilityManager, GameCore::Cache::Map::Player::Visibility::Manager> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerVisibilityManager, GameCore::Cache::Map::Player::Visibility::Manager> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IPlayerVisibilityManager */
    /* template argument InstanceType = GameCore::Cache::Map::Player::Visibility::Manager */
public:
    // XP2 declaration 0x27aaa70
    static void RegisterMethods(lua_State * L);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x27aaae0
    static int pRegister(lua_State * L);
    // XP2 declaration 0x27aaa80
    static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static std::__1::unique_ptr<GameCore::Cache::Lua::IPlayerVisibilityManager, std::__1::default_delete<GameCore::Cache::Lua::IPlayerVisibilityManager> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>
namespace GameCore::Lua {
class StaticVirtualInstance<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IUnitManager */
    /* template argument InstanceType = GameCore::Cache::Unit::Manager */
public:
    // XP2 declaration 0x27b3a10
    static void RegisterMethods(lua_State * L);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x27b4120
    static int pRegister(lua_State * L);
    // XP2 declaration 0x27b3a20
    static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static std::__1::unique_ptr<GameCore::Cache::Lua::IUnitManager, std::__1::default_delete<GameCore::Cache::Lua::IUnitManager> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>
namespace GameCore::Lua {
class StaticVirtualInstance<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IUnits */
    /* template argument InstanceType = GameCore::Cache::Map::UnitContainer */
public:
    // XP2 declaration 0x27b5bd0
    static void RegisterMethods(lua_State * L);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x27b5d80
    static int pRegister(lua_State * L);
    // XP2 declaration 0x27b5be0
    static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static std::__1::unique_ptr<GameCore::Cache::Lua::IUnits, std::__1::default_delete<GameCore::Cache::Lua::IUnits> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticVirtualInstance<GameCore::Lua::ICityManager, GameCore::City::Manager>
namespace GameCore::Lua {
class StaticVirtualInstance<GameCore::Lua::ICityManager, GameCore::City::Manager> : public GameCore::Lua::MethodWrapper<GameCore::Lua::ICityManager, GameCore::City::Manager> {
private:
    /* template argument Derived = GameCore::Lua::ICityManager */
    /* template argument InstanceType = GameCore::City::Manager */
public:
    // XP2 declaration 0x2ca5e50
    static void RegisterMethods(lua_State * L);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2ca5ec0
    static int pRegister(lua_State * L);
    // XP2 declaration 0x2ca5e60
    static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static std::__1::unique_ptr<GameCore::Lua::ICityManager, std::__1::default_delete<GameCore::Lua::ICityManager> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>
namespace GameCore::Lua {
class StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance> : public GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance> {
private:
    /* template argument Derived = GameCore::Lua::IGame */
    /* template argument InstanceType = GameCore::Game::Instance */
    enum  { PARAM_START_INDEX = 1, };
public:
    // XP2 declaration 0x2cb3c70
    static void RegisterMethods(lua_State * L);
    // XP2 declaration 0x2cb52b0
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2cb5500
    static int pRegister(lua_State * L);
    // XP2 declaration 0x2cb3c80
    static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static std::__1::unique_ptr<GameCore::Lua::IGame, std::__1::default_delete<GameCore::Lua::IGame> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>
namespace GameCore::Lua {
class StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance> : public GameCore::Lua::MethodWrapper<GameCore::Lua::IGameEffects, GameEffects::Instance> {
private:
    /* template argument Derived = GameCore::Lua::IGameEffects */
    /* template argument InstanceType = GameEffects::Instance */
public:
    // XP2 declaration 0x2cbceb0
    static void RegisterMethods(lua_State * L);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2cbcf20
    static int pRegister(lua_State * L);
    // XP2 declaration 0x2cbcec0
    static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static std::__1::unique_ptr<GameCore::Lua::IGameEffects, std::__1::default_delete<GameCore::Lua::IGameEffects> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>
namespace GameCore::Lua {
class StaticVirtualInstance<GameCore::Lua::IPlayerManager, GameCore::Player::Manager> : public GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerManager, GameCore::Player::Manager> {
private:
    /* template argument Derived = GameCore::Lua::IPlayerManager */
    /* template argument InstanceType = GameCore::Player::Manager */
public:
    // XP2 declaration 0x2cdbaf0
    static void RegisterMethods(lua_State * L);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2cdbc00
    static int pRegister(lua_State * L);
    // XP2 declaration 0x2cdbb00
    static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
    static std::__1::unique_ptr<GameCore::Lua::IPlayerManager, std::__1::default_delete<GameCore::Lua::IPlayerManager> > ms_pkInitializer;
};
}
#endif // XP2 scaffold
