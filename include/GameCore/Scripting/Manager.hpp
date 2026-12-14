#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/api.hpp"

namespace GameCore::Scripting {

class Manager {
public:
    class StateEntry;
    // XP2 declaration 0x2d4d080
    Manager();
    // XP2 declaration 0x2d4d090
    ~Manager();
    // XP2 declaration 0x2d4d0c0
    void Uninitialize();
    // XP2 declaration 0x2d4d170
    bool Initialize();
    // XP2 declaration 0x2d4d180
    void StartupGame();
    // XP2 declaration 0x2d4d190
    void ShutdownGame();
    // XP2 declaration 0x2d4d1a0
    // DWARF: bool IsGameCoreState(lua_State * L) const;
    bool IsGameCoreState(lua_State * L) const;
    // XP2 declaration 0x2d4d1e0
    bool LoadGameplayScripts();
    // XP2 declaration 0x2d4d260
    bool LoadState(const ::Types::IOPath * pszPath, bool bAllowRedirection, bool bErrorOnFail);
    // XP2 declaration 0x2d4d450
    void UnloadState(const ::Types::IOPath * pszPath);
    // XP2 declaration 0x2d4d630
    static GameCore::Scripting::Manager & GetInstance();
private:
    xp2::Type<"GameCore::Scripting::Manager::StatesList"> m_aLuaStates;  // 0x0
};

class Manager::StateEntry {
public:
    // XP2 declaration 0x2d4d7e0
    StateEntry();
    // XP2 declaration 0x2d4d800
    ~StateEntry();
    // XP2 declaration 0x2d4e160
    StateEntry(Manager::StateEntry &&);
    // XP2 declaration 0x2d4e190
    StateEntry(const Manager::StateEntry &);
private:
    xp2::Type<"Path::FixedBuffer"> m_szPath;  // 0x0
    lua_State * m_pkState;  // 0x420
};

} // namespace GameCore::Scripting
