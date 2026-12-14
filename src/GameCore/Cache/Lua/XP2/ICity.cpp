#include "GameCore/Cache/Lua/XP2/ICity.hpp"

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x280f6d0
void ICity::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<ICity>();
}

// Linux XP2 RVA 0x280f740
void ICity::PushMethods(lua_State* L, int t) {
    GameCore::Cache::Lua::XP1::ICity::PushMethods(L, t);
    GameCore::Lua::detail::setMethod(L, t, "GetPower", lGetPower);
    GameCore::Lua::detail::setMethod(L, t, "GetPowerAdvice", lGetPowerAdvice);
}

// XP2 pending 0x280f7b0
int32_t ICity::lGetPower(lua_State * L) {
    /* XP2 assembly
    0x280f7b0: push   rbx
    0x280f7b1: mov    rbx,rdi
    0x280f7b4: mov    esi,0x1
    0x280f7b9: mov    edx,0x1
    0x280f7be: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x280f7c3: mov    rdi,rax
    0x280f7c6: call   1ea7620 <GameCore::Cache::City::Instance::EditPower()@plt>
    0x280f7cb: mov    rdi,rbx
    0x280f7ce: mov    rsi,rax
    0x280f7d1: call   1effad0 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::ICityPower, GameCore::Cache::City::Power>::Push(lua_State*, GameCore::Cache::City::Power*)@plt>
    0x280f7d6: mov    eax,0x1
    0x280f7db: pop    rbx
    0x280f7dc: ret
    */
    xp2::unimplemented(0x280f7b0);
}

// XP2 pending 0x280f7e0
int32_t ICity::lGetPowerAdvice(lua_State * L) {
    /* XP2 assembly
    0x280f7e0: push   rbx
    0x280f7e1: sub    rsp,0x20
    0x280f7e5: mov    rbx,rdi
    0x280f7e8: mov    esi,0x1
    0x280f7ed: mov    edx,0x1
    0x280f7f2: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x280f7f7: lea    rdi,[rsp+0x8]
    0x280f7fc: mov    rsi,rax
    0x280f7ff: call   1e1b1a0 <GameCore::Cache::City::Instance::GetPowerAdvice() const@plt>
    0x280f804: test   BYTE PTR [rsp+0x8],0x1
    0x280f809: lea    rsi,[rsp+0x9]
    0x280f80e: cmovne rsi,QWORD PTR [rsp+0x18]
    0x280f814: mov    rdi,rbx
    0x280f817: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x280f81c: lea    rdi,[rsp+0x8]
    0x280f821: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x280f826: mov    eax,0x1
    0x280f82b: add    rsp,0x20
    0x280f82f: pop    rbx
    0x280f830: ret
    0x280f831: mov    rbx,rax
    0x280f834: lea    rdi,[rsp+0x8]
    0x280f839: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x280f83e: mov    rdi,rbx
    0x280f841: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x280f7e0);
}

// Linux XP2 RVA 0x280f850
ICity::ICity() = default;

} // namespace GameCore::Cache::Lua::XP2
