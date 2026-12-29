#pragma once

#include "Reconstruction/inc/Libraries.hpp"

struct lua_State;

#include "Civ6/Src/GameCore/Shared/XP1/Cache/Cache_Lua_IGovernor.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua::XP2 {

class IGovernor : public GameCore::Cache::Lua::IGovernor {
public:
    // XP2 declaration 0x2812f70
    static void Register(lua_State * L);
    // XP2 declaration 0x2812fe0
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2813040
    static int32 lCanAssignToMajorCiv(lua_State * L);
};

} // namespace GameCore::Cache::Lua::XP2

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Governor_Instance.h"
namespace GameCore::Cache::Lua::XP2 {
inline int32 IGovernor::lCanAssignToMajorCiv(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Governor::Instance::CanAssignToMajorCiv);
}
}
