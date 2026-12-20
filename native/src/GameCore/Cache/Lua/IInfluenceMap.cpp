#include "GameCore/Cache/Lua/IInfluenceMap.hpp"
#include "GameCore/Cache/AI/InfluenceMap.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2797760
void IInfluenceMap::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2797920
const char * IInfluenceMap::GetTypeName() { return "CacheInfluenceMap"; }

// Linux XP2 RVA 0x27976f0
void IInfluenceMap::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_unique<IInfluenceMap>();
}

// Linux XP2 RVA 0x2797770
void IInfluenceMap::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lFind, 0, "lFind", 0);
    lua_setfield(L, t, "Find");
}

} // namespace GameCore::Cache::Lua
