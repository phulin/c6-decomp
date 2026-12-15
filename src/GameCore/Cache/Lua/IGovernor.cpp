#include "GameCore/Cache/Lua/IGovernor.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2796f20
void IGovernor::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IGovernor>();
}

// Linux XP2 RVA 0x2796fa0
void IGovernor::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetComponentID", lGetComponentID);
    GameCore::Lua::detail::setMethod(L, t, "GetID", lGetID);
    GameCore::Lua::detail::setMethod(L, t, "GetOwner", lGetOwner);
    GameCore::Lua::detail::setMethod(L, t, "GetName", lGetName);
    GameCore::Lua::detail::setMethod(L, t, "GetType", lGetType);
    GameCore::Lua::detail::setMethod(L, t, "GetAssignedCity", lGetAssignedCity);
    GameCore::Lua::detail::setMethod(L, t, "GetTurnsOnSite", lGetTurnsOnSite);
    GameCore::Lua::detail::setMethod(L, t, "GetIdentityPressure", lGetIdentityPressure);
    GameCore::Lua::detail::setMethod(L, t, "IsEstablished", lIsEstablished);
    GameCore::Lua::detail::setMethod(L, t, "IsGovernCityState", lIsGovernCityState);
    GameCore::Lua::detail::setMethod(L, t, "HasPromotion", lHasPromotion);
    GameCore::Lua::detail::setMethod(L, t, "GetTurnsToEstablish", lGetTurnsToEstablish);
    GameCore::Lua::detail::setMethod(L, t, "GetNeutralizedTurns", lGetNeutralizedTurns);
}

// XP2 pending 0x27971f0
int32_t IGovernor::lGetComponentID(lua_State * L) {
    /* XP2 assembly
    0x27971f0: push   r14
    0x27971f2: push   rbx
    0x27971f3: push   rax
    0x27971f4: mov    rbx,rdi
    0x27971f7: mov    esi,0x1
    0x27971fc: mov    edx,0x1
    0x2797201: call   1e882b0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2797206: mov    r14,rsp
    0x2797209: mov    rdi,r14
    0x279720c: mov    rsi,rax
    0x279720f: call   1e1bfa0 <GameCore::Cache::Governor::Instance::GetComponentID() const@plt>
    0x2797214: mov    rdi,rbx
    0x2797217: mov    rsi,r14
    0x279721a: call   1e220b0 <Lua::Details::Push(lua_State*, GameCore::Player::ComponentID const&)@plt>
    0x279721f: mov    eax,0x1
    0x2797224: add    rsp,0x8
    0x2797228: pop    rbx
    0x2797229: pop    r14
    0x279722b: ret
    */
    xp2::unimplemented(0x27971f0);
}

// XP2 pending 0x2797230
int32_t IGovernor::lGetAssignedCity(lua_State * L) {
    /* XP2 assembly
    0x2797230: push   rbx
    0x2797231: mov    rbx,rdi
    0x2797234: mov    esi,0x1
    0x2797239: mov    edx,0x1
    0x279723e: call   1e882b0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2797243: mov    rdi,rax
    0x2797246: call   1f2eee0 <GameCore::Cache::Governor::Instance::GetAssignedCity() const@plt>
    0x279724b: mov    rdi,rbx
    0x279724e: mov    rsi,rax
    0x2797251: call   1e6c1d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::Push(lua_State*, GameCore::Cache::City::Instance*)@plt>
    0x2797256: mov    eax,0x1
    0x279725b: pop    rbx
    0x279725c: ret
    */
    xp2::unimplemented(0x2797230);
}

// XP2 pending 0x2797260
int32_t IGovernor::lHasPromotion(lua_State * L) {
    /* XP2 assembly
    0x2797260: push   r14
    0x2797262: push   rbx
    0x2797263: push   rax
    0x2797264: mov    rbx,rdi
    0x2797267: mov    esi,0x1
    0x279726c: mov    edx,0x1
    0x2797271: call   1e882b0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2797276: mov    r14,rax
    0x2797279: mov    esi,0x2
    0x279727e: mov    rdi,rbx
    0x2797281: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x2797286: mov    rdi,rsp
    0x2797289: mov    esi,eax
    0x279728b: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2797290: mov    esi,DWORD PTR [rsp]
    0x2797293: mov    rdi,r14
    0x2797296: call   1e3deb0 <GameCore::Cache::Governor::Instance::HasPromotion(GameCore::HashID) const@plt>
    0x279729b: movzx  esi,al
    0x279729e: mov    rdi,rbx
    0x27972a1: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27972a6: mov    eax,0x1
    0x27972ab: add    rsp,0x8
    0x27972af: pop    rbx
    0x27972b0: pop    r14
    0x27972b2: ret
    */
    xp2::unimplemented(0x2797260);
}

// Linux XP2 RVA 0x27972c0
IGovernor::IGovernor() = default;

// XP2 pending 0x27972e0
int32_t IGovernor::lGetID(lua_State * L) {
    /* XP2 assembly
    0x27972e0: mov    rsi,QWORD PTR [rip+0x13762a9]        # 3b0d590 <GameCore::Cache::Governor::Instance::GetID() const+0x13760a0>
    0x27972e7: xor    edx,edx
    0x27972e9: jmp    1e6ca40 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Governor::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27972e0);
}

// XP2 pending 0x27972f0
int32_t IGovernor::lGetOwner(lua_State * L) {
    /* XP2 assembly
    0x27972f0: mov    rsi,QWORD PTR [rip+0x136eac9]        # 3b05dc0 <GameCore::Cache::Governor::Instance::GetOwner() const+0x136e870>
    0x27972f7: xor    edx,edx
    0x27972f9: jmp    1e23ee0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>::BasicLuaMethod<GameCore::PlayerTypes>(lua_State*, GameCore::PlayerTypes (GameCore::Cache::Governor::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27972f0);
}

// XP2 pending 0x2797300
int32_t IGovernor::lGetName(lua_State * L) {
    /* XP2 assembly
    0x2797300: mov    rsi,QWORD PTR [rip+0x1385881]        # 3b1cb88 <GameCore::Cache::Governor::Instance::GetName() const+0x13855d8>
    0x2797307: xor    edx,edx
    0x2797309: jmp    1f40e40 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>::BasicLuaMethod<char const*>(lua_State*, char const* (GameCore::Cache::Governor::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2797300);
}

// XP2 pending 0x2797310
int32_t IGovernor::lGetType(lua_State * L) {
    /* XP2 assembly
    0x2797310: mov    rsi,QWORD PTR [rip+0x138aa81]        # 3b21d98 <GameCore::Cache::Governor::Instance::GetType() const+0x138a788>
    0x2797317: xor    edx,edx
    0x2797319: jmp    1f78ef0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>::BasicLuaMethod<GameCore::GovernorTypes>(lua_State*, GameCore::GovernorTypes (GameCore::Cache::Governor::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2797310);
}

// XP2 pending 0x2797320
int32_t IGovernor::lGetTurnsOnSite(lua_State * L) {
    /* XP2 assembly
    0x2797320: mov    rsi,QWORD PTR [rip+0x13771a9]        # 3b0e4d0 <GameCore::Cache::Governor::Instance::GetTurnsOnSite() const+0x1376ea0>
    0x2797327: xor    edx,edx
    0x2797329: jmp    1e6ca40 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Governor::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2797320);
}

// XP2 pending 0x2797330
int32_t IGovernor::lGetIdentityPressure(lua_State * L) {
    /* XP2 assembly
    0x2797330: mov    rsi,QWORD PTR [rip+0x13724a9]        # 3b097e0 <GameCore::Cache::Governor::Instance::GetIdentityPressure() const+0x13721a0>
    0x2797337: xor    edx,edx
    0x2797339: jmp    1e6ca40 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Governor::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2797330);
}

// XP2 pending 0x2797340
int32_t IGovernor::lIsEstablished(lua_State * L) {
    /* XP2 assembly
    0x2797340: mov    rsi,QWORD PTR [rip+0x1382c59]        # 3b19fa0 <GameCore::Cache::Governor::Instance::IsEstablished() const+0x1382900>
    0x2797347: xor    edx,edx
    0x2797349: jmp    1e662b0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Governor::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2797340);
}

// XP2 pending 0x2797350
int32_t IGovernor::lIsGovernCityState(lua_State * L) {
    /* XP2 assembly
    0x2797350: mov    rsi,QWORD PTR [rip+0x1381701]        # 3b18a58 <GameCore::Cache::Governor::Instance::IsGovernCityState() const+0x13813a8>
    0x2797357: xor    edx,edx
    0x2797359: jmp    1e662b0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Governor::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2797350);
}

// XP2 pending 0x2797360
int32_t IGovernor::lGetTurnsToEstablish(lua_State * L) {
    /* XP2 assembly
    0x2797360: mov    rsi,QWORD PTR [rip+0x137ec19]        # 3b15f80 <GameCore::Cache::Governor::Instance::GetTurnsToEstablish() const+0x137e8c0>
    0x2797367: xor    edx,edx
    0x2797369: jmp    1e6ca40 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Governor::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2797360);
}

// XP2 pending 0x2797370
int32_t IGovernor::lGetNeutralizedTurns(lua_State * L) {
    /* XP2 assembly
    0x2797370: mov    rsi,QWORD PTR [rip+0x13851c1]        # 3b1c538 <GameCore::Cache::Governor::Instance::GetNeutralizedTurns() const+0x1384e68>
    0x2797377: xor    edx,edx
    0x2797379: jmp    1e6ca40 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Governor::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2797370);
}

// Linux XP2 RVA 0x2796f90
void IGovernor::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x27976e0
const char* IGovernor::GetTypeName() { return "CacheGovernor"; }

} // namespace GameCore::Cache::Lua
