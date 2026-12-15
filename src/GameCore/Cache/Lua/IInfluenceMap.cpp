#include "GameCore/Cache/Lua/IInfluenceMap.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27976f0
void IInfluenceMap::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IInfluenceMap>();
}

// Linux XP2 RVA 0x2797770
void IInfluenceMap::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "Find", lFind);
}

// XP2 pending 0x27977b0
int32_t IInfluenceMap::lFind(lua_State * L) {
    /* XP2 assembly
    0x27977b0: push   r14
    0x27977b2: push   rbx
    0x27977b3: push   rax
    0x27977b4: mov    rbx,rdi
    0x27977b7: mov    esi,0x1
    0x27977bc: mov    edx,0x1
    0x27977c1: call   1fb54e0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IInfluenceMap, GameCore::Cache::AI::InfluenceMap>::GetInstance(lua_State*, int, bool)@plt>
    0x27977c6: mov    r14,rax
    0x27977c9: mov    esi,0x2
    0x27977ce: mov    rdi,rbx
    0x27977d1: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27977d6: mov    rdi,r14
    0x27977d9: mov    esi,eax
    0x27977db: call   1f60c70 <GameCore::Cache::AI::InfluenceMap::Find(unsigned int) const@plt>
    0x27977e0: mov    rdi,rbx
    0x27977e3: mov    esi,eax
    0x27977e5: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27977ea: mov    eax,0x1
    0x27977ef: add    rsp,0x8
    0x27977f3: pop    rbx
    0x27977f4: pop    r14
    0x27977f6: ret
    */
    xp2::unimplemented(0x27977b0);
}

// Linux XP2 RVA 0x2797800
IInfluenceMap::IInfluenceMap() = default;

// Linux XP2 RVA 0x2797760
void IInfluenceMap::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2797920
const char* IInfluenceMap::GetTypeName() { return "CacheInfluenceMap"; }

} // namespace GameCore::Cache::Lua
