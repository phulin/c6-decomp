#pragma once

#include "Path/FixedBuffer.hpp"
#include "Types/List.hpp"
#include "GameCore/Lua/API.hpp"

namespace GameCore::Scripting {

class Manager {
public:
    struct StateEntry;
    using StatesList = ::Types::List<StateEntry, 1, 0>;
    Manager();
    Manager(const Manager&) = delete;
    Manager& operator=(const Manager&) = delete;
    ~Manager();
    void Uninitialize();
    bool Initialize();
    void StartupGame();
    void ShutdownGame();
    // DWARF: bool IsGameCoreState(lua_State * L) const;
    static bool IsGameCoreState(lua_State* L);
    bool LoadGameplayScripts();
    // Types::IOPath is wchar_t in the Linux symbols.
    bool LoadState(const wchar_t* pszPath, bool bAllowRedirection, bool bErrorOnFail);
    void UnloadState(const wchar_t* pszPath);
    static GameCore::Scripting::Manager & GetInstance();
private:
    StatesList m_aLuaStates;  // 0x0
};

struct Manager::StateEntry {
    StateEntry() noexcept;
    ~StateEntry();
    StateEntry(Manager::StateEntry &&) noexcept;
    StateEntry(const Manager::StateEntry &);
    Path::FixedBuffer m_szPath;  // 0x0
    lua_State * m_pkState;  // 0x420
};

} // namespace GameCore::Scripting
