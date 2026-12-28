#include "Types/Vector.hpp"
#include "Types/Functions.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "GameCore/Cache/Lua/IPlayerImprovements.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Player/Improvements.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/IPlayerImprovements.cpp.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x279e9e0
const char * IPlayerImprovements::GetTypeName() { return "CachePlayerImprovements"; }

// Linux XP2 RVA 0x27a4ee0
void IPlayerImprovements::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x27a4e70
void IPlayerImprovements::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerImprovements.cpp",
            27, 51, 0) IPlayerImprovements());
    }
}

// Linux XP2 RVA 0x27a4ef0
void IPlayerImprovements::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetImprovementPlots, 0, "lGetImprovementPlots", 0);
    lua_setfield(L, t, "GetImprovementPlots");
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a4f30
int32 IPlayerImprovements::lGetImprovementPlots(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    if (instance) {
        Types::Vector<int, Types::LinearAlloc::Default<1u, 0u>> vector;
        instance->GetImprovementPlots(vector);
        lua_createtable(L, vector.size(), 0);
        auto* begin2 = vector.begin();
        auto* end2 = vector.end();
        if (begin2 != end2) {
            int * it2 = begin2;
            int i2 = 1;
            do {
                lua_pushinteger(L, *it2);
                lua_rawseti(L, -2, i2);
                ++it2;
                ++i2;
            } while (end2 != &it2[1]);
            return 1;
        }
        return 1;
    }
    return 1;
}

} // namespace GameCore::Cache::Lua
