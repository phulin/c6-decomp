#pragma once

#include "Reconstruction/inc/Libraries.hpp"

struct lua_State;

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerCulture.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Cache::Lua::XP1 {

class IPlayerCulture : public GameCore::Cache::Lua::IPlayerCulture {
public:
    // XP2 declaration 0x280f170
    static void Register(lua_State * L);
    // XP2 declaration 0x280f1e0
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x280f240
    static int32 lGetPolicyToUnlock(lua_State * L);
};

} // namespace GameCore::Cache::Lua::XP1

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Culture.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
namespace GameCore::Cache::Lua::XP1 {
inline int32 IPlayerCulture::lGetPolicyToUnlock(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetPolicyToUnlock);
}
}
