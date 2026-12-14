#include "GameCore/Cache/Lua/XP1/IGameDiplomacy.hpp"

namespace GameCore::Cache::Lua::XP1 {

// Linux XP2 RVA 0x280e7d0
void IGameDiplomacy::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IGameDiplomacy>();
}

// Linux XP2 RVA 0x280e840
void IGameDiplomacy::PushMethods(lua_State* L, int t) {
    GameCore::Cache::Lua::IGameDiplomacy::PushMethods(L, t);
    GameCore::Lua::detail::setMethod(L, t, "GetAllianceBenefitsString", lGetAllianceBenefitsString);
}

// XP2 pending 0x280e880
int32_t IGameDiplomacy::lGetAllianceBenefitsString(lua_State * L) {
    /* XP2 assembly
    0x280e880: push   rbp
    0x280e881: push   r15
    0x280e883: push   r14
    0x280e885: push   r12
    0x280e887: push   rbx
    0x280e888: sub    rsp,0x10
    0x280e88c: mov    rbx,rdi
    0x280e88f: mov    esi,0x1
    0x280e894: mov    edx,0x1
    0x280e899: call   1e94550 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations>::GetInstance(lua_State*, int, bool)@plt>
    0x280e89e: mov    r14,rax
    0x280e8a1: mov    esi,0x2
    0x280e8a6: mov    rdi,rbx
    0x280e8a9: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x280e8ae: mov    r15d,eax
    0x280e8b1: mov    esi,0x3
    0x280e8b6: mov    rdi,rbx
    0x280e8b9: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x280e8be: mov    ebp,eax
    0x280e8c0: mov    esi,0x4
    0x280e8c5: mov    rdi,rbx
    0x280e8c8: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x280e8cd: cmp    r15d,0xffffffff
    0x280e8d1: je     280e90f
    0x280e8d3: test   ebp,ebp
    0x280e8d5: jle    280e90f
    0x280e8d7: movzx  r8d,al
    0x280e8db: lea    r12,[rsp+0x8]
    0x280e8e0: mov    rdi,r12
    0x280e8e3: mov    rsi,r14
    0x280e8e6: mov    edx,r15d
    0x280e8e9: mov    ecx,ebp
    0x280e8eb: call   1f6b850 <GameCore::Cache::Game::DiplomaticRelations::GetAllianceBenefitsString(GameCore::AllianceTypes, int, bool) const@plt>
    0x280e8f0: mov    rdi,r12
    0x280e8f3: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x280e8f8: mov    rdi,rbx
    0x280e8fb: mov    rsi,rax
    0x280e8fe: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x280e903: lea    rdi,[rsp+0x8]
    0x280e908: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x280e90d: jmp    280e91e
    0x280e90f: lea    rsi,[rip+0x5ee43c]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x280e916: mov    rdi,rbx
    0x280e919: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x280e91e: mov    eax,0x1
    0x280e923: add    rsp,0x10
    0x280e927: pop    rbx
    0x280e928: pop    r12
    0x280e92a: pop    r14
    0x280e92c: pop    r15
    0x280e92e: pop    rbp
    0x280e92f: ret
    0x280e930: mov    rbx,rax
    0x280e933: lea    rdi,[rsp+0x8]
    0x280e938: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x280e93d: mov    rdi,rbx
    0x280e940: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x280e880);
}

// Linux XP2 RVA 0x280e950
IGameDiplomacy::IGameDiplomacy() = default;

} // namespace GameCore::Cache::Lua::XP1
