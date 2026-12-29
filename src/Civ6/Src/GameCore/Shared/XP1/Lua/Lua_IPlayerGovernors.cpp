#include "Civ6/Src/GameCore/Shared/XP1/Lua/Lua_IPlayerGovernors.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.parts/ScopedVirtualInstance.inl"
#include "au/GameCore/Lua/IPlayerGovernors.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd9d90
void IPlayerGovernors::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_XP1_LUA("Lua_IPlayerGovernors.cpp"),
            24, 51, 0) IPlayerGovernors());
    }
}

// Linux XP2 RVA 0x2cd9e10
void IPlayerGovernors::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetGovernorPoints, 0, "lGetGovernorPoints", 0);
    lua_setfield(L, t, "GetGovernorPoints");
    hks_pushnamedcclosure(L, lChangeGovernorPoints, 0, "lChangeGovernorPoints", 0);
    lua_setfield(L, t, "ChangeGovernorPoints");
    hks_pushnamedcclosure(L, lGetGovernorPointsSpent, 0, "lGetGovernorPointsSpent", 0);
    lua_setfield(L, t, "GetGovernorPointsSpent");
}

} // namespace GameCore::Lua
