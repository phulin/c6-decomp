#pragma once

#include "Reconstruction/inc/Libraries.hpp"

struct lua_State;

#include "CivTech/Libs/FileSystem/Common/Path_Buffer.h"
#include "CivTech/Libs/Types/Types_IOPath.h"
#include "CivTech/Libs/Types/Types_List.h"

namespace GameCore::Scripting {

class Manager {
public:
    struct StateEntry;
private:
    using StatesList = ::Types::List<GameCore::Scripting::Manager::StateEntry, 1, 0>;
public:
    struct StateEntry {
        Path::FixedBuffer m_szPath;
        lua_State * m_pkState;
        // XP2 declaration 0x2d4d7e0
        StateEntry();
    };
private:
    GameCore::Scripting::Manager::StatesList m_aLuaStates;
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
    bool LoadState(const ::Types::IOPath * pszPath, bool bAllowRedirection, bool bErrorOnFail);
    // XP2 declaration 0x2d4d450
    void UnloadState(const ::Types::IOPath * pszPath);
    // XP2 declaration 0x2d4d1a0
    bool IsGameCoreState(lua_State * L) const;
    // XP2 declaration 0x2d4d630
    static GameCore::Scripting::Manager & GetInstance();
};

} // namespace GameCore::Scripting

namespace GameCore::Scripting {

// Linux XP2 RVA 0x2d4d7e0
inline Manager::StateEntry::StateEntry()
    : m_pkState(nullptr) {}

} // namespace GameCore::Scripting
