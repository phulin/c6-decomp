#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Game::Fallout { class Manager; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class IGameFalloutManager : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager> {
public:
    // XP2 declaration 0x27866c0
    static void Register(lua_State * L);
    // XP2 declaration 0x2786740
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2786730
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2786ac0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2786800
    static int32 lGetFalloutTurnsRemaining(lua_State * L);
    // XP2 declaration 0x2786870
    static int32 lHasFallout(lua_State * L);
    // XP2 declaration 0x27868d0
    static int32 lGetFalloutPreventsWork(lua_State * L);
    // XP2 declaration 0x2786950
    static int32 lGetFalloutDamageOverride(lua_State * L);
};

} // namespace GameCore::Cache::Lua

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Fallout_Manager.h"

namespace GameCore::Cache::Lua {
inline const char * IGameFalloutManager::GetTypeName() { return "CacheGameFalloutManager"; }
}
namespace GameCore::Cache::Lua {
inline int32 IGameFalloutManager::lGetFalloutDamageOverride(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Fallout::Manager::GetFalloutDamageOverride);
}
}
