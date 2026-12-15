#include "GameCore/Cache/Lua/ICityCitizens.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2776740
void ICityCitizens::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<ICityCitizens>();
}

// Linux XP2 RVA 0x27767c0
void ICityCitizens::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "IsPlotWorked", lIsPlotWorked);
    GameCore::Lua::detail::setMethod(L, t, "IsFavoredYield", lIsFavoredYield);
    GameCore::Lua::detail::setMethod(L, t, "IsDisfavoredYield", lIsDisfavoredYield);
}

// XP2 pending 0x2776860
int32_t ICityCitizens::lIsPlotWorked(lua_State * L) {
    /* XP2 assembly
    0x2776860: push   rbp
    0x2776861: push   r14
    0x2776863: push   rbx
    0x2776864: sub    rsp,0x10
    0x2776868: mov    r14,rdi
    0x277686b: mov    esi,0x2
    0x2776870: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2776875: mov    ebp,eax
    0x2776877: mov    esi,0x3
    0x277687c: mov    rdi,r14
    0x277687f: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2776884: mov    ebx,eax
    0x2776886: lea    rdi,[rsp+0x8]
    0x277688b: mov    esi,ebp
    0x277688d: mov    edx,ebx
    0x277688f: call   1e00330 <GameCore::PlotCoord::PlotCoord(int, int)@plt>
    0x2776894: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x2776899: mov    rcx,QWORD PTR [rax]
    0x277689c: mov    rdi,rax
    0x277689f: mov    esi,ebp
    0x27768a1: mov    edx,ebx
    0x27768a3: call   QWORD PTR [rcx+0x68]
    0x27768a6: test   rax,rax
    0x27768a9: je     27768dc
    0x27768ab: mov    ebp,0x1
    0x27768b0: mov    esi,0x1
    0x27768b5: mov    edx,0x1
    0x27768ba: mov    rdi,r14
    0x27768bd: call   1f33e60 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>::GetInstance(lua_State*, int, bool)@plt>
    0x27768c2: lea    rsi,[rsp+0x8]
    0x27768c7: mov    rdi,rax
    0x27768ca: call   1e6b6f0 <GameCore::Cache::City::Citizens::IsPlotWorked(GameCore::PlotCoord const&) const@plt>
    0x27768cf: movzx  esi,al
    0x27768d2: mov    rdi,r14
    0x27768d5: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27768da: jmp    27768de
    0x27768dc: xor    ebp,ebp
    0x27768de: mov    eax,ebp
    0x27768e0: add    rsp,0x10
    0x27768e4: pop    rbx
    0x27768e5: pop    r14
    0x27768e7: pop    rbp
    0x27768e8: ret
    */
    xp2::unimplemented(0x2776860);
}

// Linux XP2 RVA 0x27768f0
ICityCitizens::ICityCitizens() = default;

// XP2 pending 0x2776910
int32_t ICityCitizens::lIsFavoredYield(lua_State * L) {
    /* XP2 assembly
    0x2776910: mov    rsi,QWORD PTR [rip+0x1397769]        # 3b0e080 <GameCore::Cache::City::Citizens::IsFavoredYield(GameCore::YieldTypes) const+0x13fda30>
    0x2776917: xor    edx,edx
    0x2776919: jmp    1fac3a0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>::BasicLuaMethod<bool, GameCore::YieldTypes>(lua_State*, bool (GameCore::Cache::City::Citizens::*)(GameCore::YieldTypes) const)@plt>
    */
    xp2::unimplemented(0x2776910);
}

// XP2 pending 0x2776920
int32_t ICityCitizens::lIsDisfavoredYield(lua_State * L) {
    /* XP2 assembly
    0x2776920: mov    rsi,QWORD PTR [rip+0x138f909]        # 3b06230 <GameCore::Cache::City::Citizens::IsDisfavoredYield(GameCore::YieldTypes) const+0x13f5ba0>
    0x2776927: xor    edx,edx
    0x2776929: jmp    1fac3a0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>::BasicLuaMethod<bool, GameCore::YieldTypes>(lua_State*, bool (GameCore::Cache::City::Citizens::*)(GameCore::YieldTypes) const)@plt>
    */
    xp2::unimplemented(0x2776920);
}

// Linux XP2 RVA 0x2773e40
const char* ICityCitizens::GetTypeName() { return "CacheCityCitizens"; }

// Linux XP2 RVA 0x27767b0
void ICityCitizens::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
