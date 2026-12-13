#pragma once

#if 0 // XP2 scaffold
// GameCore::Scripting::Manager
namespace GameCore::Scripting {
class Manager {
public:
    // XP2 declaration 0x2d4d080
    Manager();
    // XP2 declaration 0x2d4d090
    ~Manager();
    // XP2 declaration 0x2d4d170
    bool Initialize();
    // XP2 declaration 0x2d4d0c0
    void Uninitialize();
    // XP2 declaration 0x2d4d180
    void StartupGame();
    // XP2 declaration 0x2d4d190
    void ShutdownGame();
    // XP2 declaration 0x2d4d1e0
    bool LoadGameplayScripts();
    // XP2 declaration 0x2d4d260
    bool LoadState(const Types::IOPath * pszPath, bool bAllowRedirection, bool bErrorOnFail);
    // XP2 declaration 0x2d4d450
    void UnloadState(const Types::IOPath * pszPath);
    // XP2 declaration 0x2d4d1a0
    bool IsGameCoreState(lua_State * L) const;
    // XP2 declaration 0x2d4d630
    static GameCore::Scripting::Manager & GetInstance();
private:
    struct StateEntry;
    using StatesList = Types::List<GameCore::Scripting::Manager::StateEntry, 1, 0>;
    GameCore::Scripting::Manager::StatesList m_aLuaStates;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Scripting::Manager::StateEntry
namespace GameCore::Scripting {
struct Manager::StateEntry {
public:
    // XP2 declaration 0x2d4d800
    ~StateEntry();
    // XP2 declaration 0x2d4e160
    StateEntry(GameCore::Scripting::Manager::StateEntry &&);
    // XP2 declaration 0x2d4e190
    StateEntry(const GameCore::Scripting::Manager::StateEntry &);
    Path::FixedBuffer m_szPath;  // offset 0x0
    lua_State * m_pkState;  // offset 0x420
    // XP2 declaration 0x2d4d7e0
    StateEntry();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold: outside stock declarations
// XP2 declaration 0x2ce7870
// DWARF Lua_Utility.cpp:155; GameCore::luaL_optbool(lua_State*, int, bool)
bool GameCore::luaL_optbool(lua_State*, int, bool);
#endif // XP2 scaffold: outside stock declarations
