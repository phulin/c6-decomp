#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGameDiplomacy.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Diplomacy.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGameDiplomacy.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x278b9f0
void IGameDiplomacy::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_CACHE("Cache_Lua_IGameDiplomacy.cpp"),
            25, 51, 0) IGameDiplomacy());
    }
}

// Linux XP2 RVA 0x278ba70
void IGameDiplomacy::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetMinPeaceDuration, 0, "lGetMinPeaceDuration", 0);
    lua_setfield(L, t, "GetMinPeaceDuration");
    hks_pushnamedcclosure(L, lGetDenounceTimeLimit, 0, "lGetDenounceTimeLimit", 0);
    lua_setfield(L, t, "GetDenounceTimeLimit");
}

// Linux XP2 RVA 0x278bb10
int32 IGameDiplomacy::lGetDenounceTimeLimit(lua_State * L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetDenounceTimeLimit());
    return 1;
}

// Linux XP2 RVA 0x278bae0
int32 IGameDiplomacy::lGetMinPeaceDuration(lua_State * L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetMinPeaceDuration());
    return 1;
}

// Linux XP2 RVA 0x278ba60
void IGameDiplomacy::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
