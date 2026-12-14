#include "GameCore/Lua/XP1/ICity.hpp"

namespace GameCore::Lua::XP1 {

// Linux XP2 RVA 0x2ce9f60
void ICity::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<ICity>();
}

// Linux XP2 RVA 0x2ce9fd0
void ICity::PushMethods(lua_State* L, int t) {
    GameCore::Lua::ICity::PushMethods(L, t);
    GameCore::Lua::detail::setMethod(L, t, "ChangeLoyalty", lChangeLoyalty);
}

// XP2 pending 0x2cea010
int32_t ICity::lChangeLoyalty(lua_State * L) {
    /* XP2 assembly
    0x2cea010: push   rbp
    0x2cea011: push   r14
    0x2cea013: push   rbx
    0x2cea014: sub    rsp,0x10
    0x2cea018: mov    rbx,rdi
    0x2cea01b: mov    esi,0x1
    0x2cea020: mov    edx,0x1
    0x2cea025: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cea02a: mov    r14,rax
    0x2cea02d: mov    esi,0x2
    0x2cea032: mov    rdi,rbx
    0x2cea035: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cea03a: mov    ebp,eax
    0x2cea03c: mov    rdi,r14
    0x2cea03f: call   1f0cbe0 <GameCore::City::Instance::EditCulturalIdentity()@plt>
    0x2cea044: mov    rbx,rax
    0x2cea047: lea    r14,[rsp+0x8]
    0x2cea04c: mov    rdi,r14
    0x2cea04f: mov    esi,ebp
    0x2cea051: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2cea056: mov    rdi,rbx
    0x2cea059: mov    rsi,r14
    0x2cea05c: call   1e69cd0 <GameCore::City::CulturalIdentity::ChangeLoyalty(FixedPointT<8u>)@plt>
    0x2cea061: xor    eax,eax
    0x2cea063: add    rsp,0x10
    0x2cea067: pop    rbx
    0x2cea068: pop    r14
    0x2cea06a: pop    rbp
    0x2cea06b: ret
    */
    xp2::unimplemented(0x2cea010);
}

// Linux XP2 RVA 0x2cea070
ICity::ICity() = default;

} // namespace GameCore::Lua::XP1
