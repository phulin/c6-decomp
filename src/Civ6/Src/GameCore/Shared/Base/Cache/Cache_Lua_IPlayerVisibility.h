#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Lua { class PlayerReference; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class IPlayerVisibility : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference> {
public:
    // XP2 declaration 0x27a9fa0
    static void Register(lua_State * L);
    // XP2 declaration 0x27aa0e0
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x27aa470
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x27aa910
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x27aa020
    static int pRegister(lua_State * L);
    // XP2 declaration 0x27aa260
    static int32 lIsVisible(lua_State * L);
    // XP2 declaration 0x27aa2f0
    static int32 lIsUnitVisible(lua_State * L);
    // XP2 declaration 0x27aa1d0
    static int32 lIsRevealed(lua_State * L);
    // XP2 declaration 0x27aa350
    static int32 lGetState(lua_State * L);
    // XP2 declaration 0x27aa3e0
    static int32 lGetLayerValue(lua_State * L);
public:
    IPlayerVisibility();
};

// Linux XP2 RVA 0x27aa4c0
 inline IPlayerVisibility::IPlayerVisibility() = default;

} // namespace GameCore::Cache::Lua

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"

namespace GameCore::Cache::Lua {
inline const char * IPlayerVisibility::GetTypeName() { return "CachePlayerVisibility"; }
}
