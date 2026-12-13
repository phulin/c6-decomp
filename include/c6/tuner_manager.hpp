#pragma once

#if 0 // XP2 scaffold
// GameCore::Tuner::Manager
namespace GameCore::Tuner {
class Manager {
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
    bool IsStateLoaded(const Types::IOPath * pszPath) const;
    // XP2 declaration 0x2d56680
    void LoadState(const Types::IOPath * pszPath);
    // XP2 declaration 0x2d56850
    void UnloadState(const Types::IOPath * pszPath);
private:
    // No separate body
    Manager(const GameCore::Tuner::Manager &);
    // No separate body
    GameCore::Tuner::Manager & operator=(const GameCore::Tuner::Manager &);
    lua_State * m_pkPrimaryLuaState;  // offset 0x0
    struct StateEntry;
    using StatesList = Types::List<GameCore::Tuner::Manager::StateEntry, 1, 0>;
    GameCore::Tuner::Manager::StatesList m_aLuaStates;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Tuner::Manager::StateEntry
namespace GameCore::Tuner {
struct Manager::StateEntry {
public:
    // XP2 declaration 0x2d56c90
    ~StateEntry();
    // XP2 declaration 0x2d57570
    StateEntry(GameCore::Tuner::Manager::StateEntry &&);
    // XP2 declaration 0x2d575a0
    StateEntry(const GameCore::Tuner::Manager::StateEntry &);
    Path::FixedBuffer m_szPath;  // offset 0x0
    lua_State * m_pkState;  // offset 0x420
    // XP2 declaration 0x2d56c70
    StateEntry();
};
}
#endif // XP2 scaffold
