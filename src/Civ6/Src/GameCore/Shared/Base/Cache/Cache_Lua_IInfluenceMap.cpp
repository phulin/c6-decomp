#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IInfluenceMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_InfluenceMap.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/LinearBlock.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IInfluenceMap.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27976f0
void IInfluenceMap::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_CACHE("Cache_Lua_IInfluenceMap.cpp"),
            26, 51, 0) IInfluenceMap());
    }
}

// Linux XP2 RVA 0x2797770
void IInfluenceMap::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lFind, 0, "lFind", 0);
    lua_setfield(L, t, "Find");
}

// Linux XP2 RVA 0x27977b0
int32 IInfluenceMap::lFind(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, instance->Find(lua_tointeger(L, 2)));
    return 1;
}

// Linux XP2 RVA 0x2797760
void IInfluenceMap::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
