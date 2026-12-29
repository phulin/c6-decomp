#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Player { class Units; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class IPlayerUnits : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units> {
public:
    // XP2 declaration 0x27a98e0
    static void Register(lua_State * L);
    // XP2 declaration 0x27a9960
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x27a9950
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x279e9c0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x27a9b30
    static int32 lMembers(lua_State * L);
    // XP2 declaration 0x27a9aa0
    static int32 lMembersAux(lua_State * L);
    // XP2 declaration 0x27a9b60
    static int32 lGetCount(lua_State * L);
    // XP2 declaration 0x27a9ba0
    static int32 lFindID(lua_State * L);
    // XP2 declaration 0x27a9bf0
    static int32 lGetFirstReadyUnit(lua_State * L);
    // XP2 declaration 0x27a9c20
    static int32 lGetNextExtractingArchaeologist(lua_State * L);
    // XP2 declaration 0x27a9c50
    static int32 lGetProcessingState(lua_State * L);
};

} // namespace GameCore::Cache::Lua

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Cache::Lua {
inline const char * IPlayerUnits::GetTypeName() { return "CachePlayerUnits"; }
}
