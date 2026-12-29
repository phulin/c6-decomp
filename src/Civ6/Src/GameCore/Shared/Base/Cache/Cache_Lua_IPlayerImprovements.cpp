#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerImprovements.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Improvements.h"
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
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerImprovements.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a4e70
void IPlayerImprovements::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_CACHE("Cache_Lua_IPlayerImprovements.cpp"),
            27, 51, 0) IPlayerImprovements());
    }
}

// Linux XP2 RVA 0x27a4ef0
void IPlayerImprovements::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetImprovementPlots, 0, "lGetImprovementPlots", 0);
    lua_setfield(L, t, "GetImprovementPlots");
}

// Linux XP2 RVA 0x27a4f30
int32 IPlayerImprovements::lGetImprovementPlots(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    if (instance) {
        ::Types::Vector<int, ::Types::LinearAlloc::Default<1u, 0u> > vector;
        instance->GetImprovementPlots(vector);
        lua_createtable(L, vector.size(), 0);
        int i2 = 1;
        for (auto& value : vector) {
            lua_pushinteger(L, value);
            lua_rawseti(L, -2, i2);
            ++i2;
        }
        return 1;
    }
    return 1;
}

// Linux XP2 RVA 0x27a4ee0
void IPlayerImprovements::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
