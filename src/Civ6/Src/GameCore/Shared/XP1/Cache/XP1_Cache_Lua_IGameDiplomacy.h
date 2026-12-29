#pragma once

#include "Reconstruction/inc/Libraries.hpp"

struct lua_State;

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGameDiplomacy.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua::XP1 {

class IGameDiplomacy : public GameCore::Cache::Lua::IGameDiplomacy {
public:
    // XP2 declaration 0x280e7d0
    static void Register(lua_State * L);
    // XP2 declaration 0x280e840
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x280e880
    static int32 lGetAllianceBenefitsString(lua_State * L);
};

} // namespace GameCore::Cache::Lua::XP1

#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
namespace GameCore::Cache::Lua::XP1 {
inline void IGameDiplomacy::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/Cache/XP1_Cache_Lua_IGameDiplomacy.cpp",
            19, 51, 0) IGameDiplomacy());
    }
}
}
