#include "GameCore/Lua/IMapImprovementBuilder.hpp"
#include "GameCore/Lua/IMapPlot.hpp"
#include "GameCore/Lua/ScriptMap.hpp"

namespace GameCore::Lua {

// XP2 pending 0x2cc6a00
GameCore::Map::Improvement::Builder * IMapImprovementBuilder::GetInstance(lua_State *, int) {
    /* XP2 assembly
    0x2cc6a00: push   rax
    0x2cc6a01: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2cc6a06: mov    rdi,rax
    0x2cc6a09: call   1e198b0 <GameCore::Map::Instance::GetImprovementBuilder()@plt>
    0x2cc6a0e: pop    rcx
    0x2cc6a0f: ret
    */
    xp2::unimplemented(0x2cc6a00);
}

// Linux XP2 RVA 0x2cc6a10
void IMapImprovementBuilder::RegisterMembers(lua_State* L) {
    RegisterMethod(L, lSetImprovementType, "SetImprovementType");
    RegisterMethod(L, lSetImprovementPillaged, "SetImprovementPillaged");
    RegisterMethod(L, lCanHaveImprovement, "CanHaveImprovement");
}

// Linux XP2 RVA 0x2cc6a60
int32_t IMapImprovementBuilder::lSetImprovementType(lua_State* L) {
    const auto& plot = IMapPlot::GetInstance(L, 1)->plot;
    const int type = int(luaL_checkinteger(L, 2));
    const int owner = type == -1 ? -1 : int(luaL_checkinteger(L, 3));
    ScriptMapBindings::Get(L).map.world.GetImprovementBuilder().SetImprovementType(
        &plot, type, owner, -1, false);
    return 0;
}

// XP2 pending 0x2cc6ad0
int32_t IMapImprovementBuilder::lSetImprovementPillaged(lua_State * L) {
    /* XP2 assembly
    0x2cc6ad0: push   r14
    0x2cc6ad2: push   rbx
    0x2cc6ad3: push   rax
    0x2cc6ad4: mov    rbx,rdi
    0x2cc6ad7: mov    esi,0x1
    0x2cc6adc: mov    edx,0x1
    0x2cc6ae1: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc6ae6: mov    r14,rax
    0x2cc6ae9: mov    esi,0x2
    0x2cc6aee: mov    rdi,rbx
    0x2cc6af1: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2cc6af6: mov    ebx,eax
    0x2cc6af8: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2cc6afd: mov    rdi,rax
    0x2cc6b00: call   1e198b0 <GameCore::Map::Instance::GetImprovementBuilder()@plt>
    0x2cc6b05: movzx  edx,bl
    0x2cc6b08: mov    ecx,0xffffffff
    0x2cc6b0d: mov    rdi,rax
    0x2cc6b10: mov    rsi,r14
    0x2cc6b13: call   1e1c4e0 <GameCore::Map::Improvement::Builder::SetImprovementPillaged(GameCore::Map::Plot::Instance*, bool, GameCore::PlayerTypes)@plt>
    0x2cc6b18: xor    eax,eax
    0x2cc6b1a: add    rsp,0x8
    0x2cc6b1e: pop    rbx
    0x2cc6b1f: pop    r14
    0x2cc6b21: ret
    */
    xp2::unimplemented(0x2cc6ad0);
}

// Linux XP2 RVA 0x2cc6b30
int32_t IMapImprovementBuilder::lCanHaveImprovement(lua_State* L) {
    auto* plot = IMapPlot::GetInstance(L, 1);
    const int type = int(luaL_checkinteger(L, 2));
    const int player = int(luaL_checkinteger(L, 3));
    const auto& world = ScriptMapBindings::Get(L).map.world;
    lua_pushboolean(L, world.GetImprovementBuilder().CanHaveImprovement(plot->plot, type, player, false));
    return 1;
}

// Linux XP2 RVA 0x2ce9160
const char* IMapImprovementBuilder::GetInstanceName() { return "ImprovementBuilder"; }

} // namespace GameCore::Lua
