#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class Resources; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IPlayerResources : public GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerResources, GameCore::Player::Resources> {
public:
    // XP2 declaration 0x2cdc2e0
    static void Register(lua_State * L);
    // XP2 declaration 0x2cdc360
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2cdc350
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2cd62a0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2cdc3d0
    static int32 lGetResourceAmount(lua_State * L);
    // XP2 declaration 0x2cdc430
    static int32 lHasResource(lua_State * L);
};

} // namespace GameCore::Lua

namespace GameCore::Lua {
inline const char * IPlayerResources::GetTypeName() { return "PlayerResources"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Lua {
inline void IPlayerResources::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
