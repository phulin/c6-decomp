#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game::Fallout { class Manager; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IGameFalloutManager : public GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager> {
public:
    // XP2 declaration 0x2cb15d0
    static void Register(lua_State * L);
    // XP2 declaration 0x2cb1650
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2cb1640
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2cb1cc0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2cb17f0
    static int32 lAddFallout(lua_State * L);
    // XP2 declaration 0x2cb1860
    static int32 lRemoveFallout(lua_State * L);
    // XP2 declaration 0x2cb18b0
    static int32 lGetFalloutTurnsRemaining(lua_State * L);
    // XP2 declaration 0x2cb1920
    static int32 lSetFalloutTurnsRemaining(lua_State * L);
    // XP2 declaration 0x2cb1990
    static int32 lGetFalloutPreventsWork(lua_State * L);
    // XP2 declaration 0x2cb19f0
    static int32 lSetFalloutPreventsWork(lua_State * L);
    // XP2 declaration 0x2cb1a60
    static int32 lHasFallout(lua_State * L);
    // XP2 declaration 0x2cb1ac0
    static int32 lGetFalloutDamageOverride(lua_State * L);
    // XP2 declaration 0x2cb1af0
    static int32 lSetFalloutDamageOverride(lua_State * L);
};

} // namespace GameCore::Lua

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Lua {
inline void IGameFalloutManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline const char * IGameFalloutManager::GetTypeName() { return "GameFalloutManager"; }
}
