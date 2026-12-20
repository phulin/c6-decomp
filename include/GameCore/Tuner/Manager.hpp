#pragma once

#include "Path/FixedBuffer.hpp"
#include "Types/List.hpp"
#include "XP2/Types.hpp"
#include "GameCore/Lua/API.hpp"

namespace GameCore::Tuner {

class Manager {
public:
    class StateEntry;
    using StatesList = ::Types::List<StateEntry, 1, 0>;
    // XP2 declaration 0x2d56390
    Manager();
    // XP2 declaration 0x2d563a0
    ~Manager();
    // XP2 declaration 0x2d563e0
    void Uninitialize();
    // XP2 declaration 0x2d564b0
    void Initialize();
    // XP2 declaration 0x2d56500
    bool IsStateLoaded(const ::Types::IOPath * pszPath) const;
    // XP2 declaration 0x2d56680
    void LoadState(const ::Types::IOPath * pszPath);
    // XP2 declaration 0x2d56850
    void UnloadState(const ::Types::IOPath * pszPath);
private:
    lua_State * m_pkPrimaryLuaState;  // 0x0
    StatesList m_aLuaStates;  // 0x8
};

class Manager::StateEntry {
public:
    // XP2 declaration 0x2d56c70
    StateEntry();
    // XP2 declaration 0x2d56c90
    ~StateEntry();
    // XP2 declaration 0x2d57570
    StateEntry(Manager::StateEntry &&);
    // XP2 declaration 0x2d575a0
    StateEntry(const Manager::StateEntry &);
private:
    friend class Manager;
    Path::FixedBuffer m_szPath;  // 0x0
    lua_State * m_pkState;  // 0x420
};

} // namespace GameCore::Tuner
