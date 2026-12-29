#pragma once

#include "Reconstruction/inc/Libraries.hpp"

struct lua_State;

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICity.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua::XP1 {

class ICity : public GameCore::Cache::Lua::ICity {
public:
    // XP2 declaration 0x280d800
    static void Register(lua_State * L);
    // XP2 declaration 0x280d870
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x280d940
    static int32 lGetCulturalIdentity(lua_State * L);
    // XP2 declaration 0x280d970
    static int32 lGetLoyaltyAdvice(lua_State * L);
    // XP2 declaration 0x280d9e0
    static int32 lGetAssignedGovernor(lua_State * L);
    // XP2 declaration 0x280da60
    static int32 lGetAllAssignedGovernors(lua_State * L);
};

} // namespace GameCore::Cache::Lua::XP1

#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
namespace GameCore::Cache::Lua::XP1 {
inline void ICity::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/Cache/XP1_Cache_Lua_ICity.cpp",
            38, 51, 0) ICity());
    }
}
}
