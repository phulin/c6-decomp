#include "GameCore/Cache/Lua/IInfluenceMap.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/AI/InfluenceMap.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/IInfluenceMap.cpp.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2797760
void IInfluenceMap::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2797920
const char * IInfluenceMap::GetTypeName() { return "CacheInfluenceMap"; }

// Linux XP2 RVA 0x27976f0
void IInfluenceMap::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IInfluenceMap.cpp",
            26, 51, 0) IInfluenceMap());
    }
}

// Linux XP2 RVA 0x2797770
void IInfluenceMap::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lFind, 0, "lFind", 0);
    lua_setfield(L, t, "Find");
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27977b0
int32 IInfluenceMap::lFind(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, instance->Find(lua_tointeger(L, 2)));
    return 1;
}

} // namespace GameCore::Cache::Lua
