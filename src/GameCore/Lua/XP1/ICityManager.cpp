#include "GameCore/Lua/XP1/ICityManager.hpp"

namespace GameCore::Lua::XP1 {

// Linux XP2 RVA 0x2cea090
void ICityManager::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<ICityManager>();
    RegisterMethods(L);
}

// Linux XP2 RVA 0x2cea100
void ICityManager::RegisterMembers(lua_State* L) {
    GameCore::Lua::ICityManager::RegisterMembers(L);
    RegisterMethod(L, lGetFreeCityAt, "GetFreeCityAt");
}

// XP2 pending 0x2cea120
int32_t ICityManager::lGetFreeCityAt(lua_State * L) {
    /* XP2 assembly
    0x2cea120: push   r15
    0x2cea122: push   r14
    0x2cea124: push   rbx
    0x2cea125: sub    rsp,0x10
    0x2cea129: mov    r14,rdi
    0x2cea12c: lea    r15,[rsp+0x8]
    0x2cea131: mov    rdi,r15
    0x2cea134: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2cea139: xor    ebx,ebx
    0x2cea13b: mov    edx,0x1
    0x2cea140: xor    ecx,ecx
    0x2cea142: xor    r8d,r8d
    0x2cea145: mov    rdi,r14
    0x2cea148: mov    rsi,r15
    0x2cea14b: call   1e51eb0 <GameCore::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2cea150: test   al,al
    0x2cea152: je     2cea176
    0x2cea154: call   1e606c0 <GameCore::FreeCities::Manager::Get()@plt>
    0x2cea159: lea    rsi,[rsp+0x8]
    0x2cea15e: mov    rdi,rax
    0x2cea161: call   1fa18b0 <GameCore::FreeCities::Manager::GetFreeCityAt(GameCore::PlotCoord const&) const@plt>
    0x2cea166: mov    rdi,r14
    0x2cea169: mov    rsi,rax
    0x2cea16c: call   1e15be0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IFreeCities, GameCore::FreeCities::Instance>::Push(lua_State*, GameCore::FreeCities::Instance*)@plt>
    0x2cea171: mov    ebx,0x1
    0x2cea176: mov    eax,ebx
    0x2cea178: add    rsp,0x10
    0x2cea17c: pop    rbx
    0x2cea17d: pop    r14
    0x2cea17f: pop    r15
    0x2cea181: ret
    */
    xp2::unimplemented(0x2cea120);
}

// Linux XP2 RVA 0x2cea190
ICityManager::ICityManager() = default;

} // namespace GameCore::Lua::XP1
