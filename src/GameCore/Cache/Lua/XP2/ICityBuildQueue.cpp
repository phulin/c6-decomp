#include "GameCore/Cache/Lua/XP2/ICityBuildQueue.hpp"

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x280fad0
void ICityBuildQueue::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<ICityBuildQueue>();
}

// Linux XP2 RVA 0x280fb40
void ICityBuildQueue::PushMethods(lua_State* L, int t) {
    GameCore::Cache::Lua::ICityBuildQueue::PushMethods(L, t);
    GameCore::Lua::detail::setMethod(L, t, "GetUnitResourceCost", lGetUnitResourceCost);
}

// XP2 pending 0x280fb80
int32_t ICityBuildQueue::lGetUnitResourceCost(lua_State * L) {
    /* XP2 assembly
    0x280fb80: push   rbp
    0x280fb81: push   r14
    0x280fb83: push   rbx
    0x280fb84: mov    rbx,rdi
    0x280fb87: mov    esi,0x1
    0x280fb8c: mov    edx,0x1
    0x280fb91: call   1e38120 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>::GetInstance(lua_State*, int, bool)@plt>
    0x280fb96: mov    r14,rax
    0x280fb99: mov    esi,0x2
    0x280fb9e: mov    rdi,rbx
    0x280fba1: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x280fba6: mov    ebp,eax
    0x280fba8: mov    esi,0x3
    0x280fbad: mov    rdi,rbx
    0x280fbb0: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x280fbb5: mov    rdi,r14
    0x280fbb8: mov    esi,ebp
    0x280fbba: mov    edx,eax
    0x280fbbc: call   1e929b0 <GameCore::Cache::City::BuildQueue::GetUnitResourceCost(GameCore::UnitTypes, GameCore::MilitaryFormationTypes) const@plt>
    0x280fbc1: mov    rdi,rbx
    0x280fbc4: mov    esi,eax
    0x280fbc6: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x280fbcb: mov    eax,0x1
    0x280fbd0: pop    rbx
    0x280fbd1: pop    r14
    0x280fbd3: pop    rbp
    0x280fbd4: ret
    */
    xp2::unimplemented(0x280fb80);
}

// Linux XP2 RVA 0x280fbe0
ICityBuildQueue::ICityBuildQueue() = default;

} // namespace GameCore::Cache::Lua::XP2
