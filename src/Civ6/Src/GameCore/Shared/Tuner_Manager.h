#pragma once

#include "Reconstruction/inc/Libraries.hpp"

struct lua_State;

#include "CivTech/Libs/FileSystem/Common/Path_Buffer.h"
#include "CivTech/Libs/Types/Types_IOPath.h"
#include "CivTech/Libs/Types/Types_List.h"

namespace GameCore::Tuner {

class Manager {
public:
    struct StateEntry;
private:
    using StatesList = ::Types::List<GameCore::Tuner::Manager::StateEntry, 1, 0>;
    lua_State * m_pkPrimaryLuaState;
public:
    struct StateEntry {
        Path::FixedBuffer m_szPath;
        lua_State * m_pkState;
        // XP2 declaration 0x2d56c70
        StateEntry();
    };
private:
    GameCore::Tuner::Manager::StatesList m_aLuaStates;
public:
    // XP2 declaration 0x2d56390
    Manager();
    // XP2 declaration 0x2d563a0
    ~Manager();
    // XP2 declaration 0x2d564b0
    void Initialize();
    // XP2 declaration 0x2d563e0
    void Uninitialize();
    // XP2 declaration 0x2d56500
    bool IsStateLoaded(const ::Types::IOPath * pszPath) const;
    // XP2 declaration 0x2d56680
    void LoadState(const ::Types::IOPath * pszPath);
    // XP2 declaration 0x2d56850
    void UnloadState(const ::Types::IOPath * pszPath);
private:
    Manager(const GameCore::Tuner::Manager &);
    GameCore::Tuner::Manager & operator=(const GameCore::Tuner::Manager &);
};

} // namespace GameCore::Tuner

namespace GameCore::Tuner {

// Linux XP2 RVA 0x2d56c70
inline Manager::StateEntry::StateEntry() {
    m_pkState = nullptr;
}

} // namespace GameCore::Tuner
