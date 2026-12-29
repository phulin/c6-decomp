#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Player { class Districts; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class IPlayerDistricts : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts> {
public:
    // XP2 declaration 0x27a3520
    static void Register(lua_State * L);
    // XP2 declaration 0x27a35a0
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x27a3590
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x279e990
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x27a36e0
    static int32 lMembers(lua_State * L);
    // XP2 declaration 0x27a3650
    static int32 lMembersAux(lua_State * L);
    // XP2 declaration 0x27a3710
    static int32 lGetCount(lua_State * L);
    // XP2 declaration 0x27a3750
    static int32 lFindID(lua_State * L);
};

} // namespace GameCore::Cache::Lua

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Cache::Lua {
inline const char * IPlayerDistricts::GetTypeName() { return "CachePlayerDistricts"; }
}
