#include "GameCore/Cache/Lua/IAiDiplomacy.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x276dfd0
void IAiDiplomacy::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IAiDiplomacy>();
}

// Linux XP2 RVA 0x276e050
void IAiDiplomacy::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetDiplomaticScore", lGetDiplomaticScore);
    GameCore::Lua::detail::setMethod(L, t, "GetDiplomaticStateIndex", lGetDiplomaticStateIndex);
    GameCore::Lua::detail::setMethod(L, t, "GetThreatFrom", lGetThreatFrom);
    GameCore::Lua::detail::setMethod(L, t, "GetTrustFrom", lGetTrustFrom);
    GameCore::Lua::detail::setMethod(L, t, "GetThreatString", lGetThreatString);
    GameCore::Lua::detail::setMethod(L, t, "GetTrustString", lGetTrustString);
    GameCore::Lua::detail::setMethod(L, t, "GetDiplomaticModifiers", lGetDiplomaticModifiers);
    GameCore::Lua::detail::setMethod(L, t, "GetDealItemDesirability", lGetDealItemDesirability);
    GameCore::Lua::detail::setMethod(L, t, "GetDealItemDesirabilityString", lGetDealItemDesirabilityString);
}

// XP2 pending 0x276e1f0
int32_t IAiDiplomacy::lGetDiplomaticModifiers(lua_State * L) {
    /* XP2 assembly
    0x276e1f0: push   rbp
    0x276e1f1: push   r15
    0x276e1f3: push   r14
    0x276e1f5: push   r13
    0x276e1f7: push   r12
    0x276e1f9: push   rbx
    0x276e1fa: sub    rsp,0x18
    0x276e1fe: mov    r14,rdi
    0x276e201: mov    esi,0x2
    0x276e206: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x276e20b: mov    ebp,eax
    0x276e20d: mov    esi,0x1
    0x276e212: mov    edx,0x1
    0x276e217: mov    rdi,r14
    0x276e21a: call   1e83770 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic>::GetInstance(lua_State*, int, bool)@plt>
    0x276e21f: xor    ebx,ebx
    0x276e221: test   rax,rax
    0x276e224: je     276e309
    0x276e22a: mov    rdi,rsp
    0x276e22d: mov    rsi,rax
    0x276e230: mov    edx,ebp
    0x276e232: call   1e3cfe0 <GameCore::Cache::AI::Diplomatic::GetDiplomaticModifiers(GameCore::PlayerTypes) const@plt>
    0x276e237: mov    rax,QWORD PTR [rsp+0x8]
    0x276e23c: sub    rax,QWORD PTR [rsp]
    0x276e240: je     276e301
    0x276e246: shr    rax,0x3
    0x276e24a: imul   esi,eax,0xf0f0f0f1
    0x276e250: xor    edx,edx
    0x276e252: mov    rdi,r14
    0x276e255: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x276e25a: mov    rbx,QWORD PTR [rsp]
    0x276e25e: mov    r13,QWORD PTR [rsp+0x8]
    0x276e263: cmp    rbx,r13
    0x276e266: je     276e2f2
    0x276e26c: mov    ebp,0x1
    0x276e271: lea    r15,[rip+0x6bf28b]        # 2e2d503 <typeinfo name for GameCore::AI::Operation::OperationEvaluator::GetNextPotentialTarget(int&, GameCore::PlotCoord&, int&, FixedPointT<8u>&) const::$_0+0x1b3>
    0x276e278: lea    r12,[rip+0x79e8e5]        # 2f0cb64 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0xd4>
    0x276e27f: xor    esi,esi
    0x276e281: mov    edx,0x2
    0x276e286: mov    rdi,r14
    0x276e289: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x276e28e: mov    rdi,rbx
    0x276e291: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x276e296: mov    rdi,r14
    0x276e299: mov    esi,eax
    0x276e29b: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x276e2a0: mov    esi,0xfffffffe
    0x276e2a5: mov    rdi,r14
    0x276e2a8: mov    rdx,r15
    0x276e2ab: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x276e2b0: add    rbx,0x8
    0x276e2b4: mov    rdi,rbx
    0x276e2b7: call   1e68110 <Localization::String::toUTF8()@plt>
    0x276e2bc: mov    rdi,r14
    0x276e2bf: mov    rsi,rax
    0x276e2c2: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x276e2c7: mov    esi,0xfffffffe
    0x276e2cc: mov    rdi,r14
    0x276e2cf: mov    rdx,r12
    0x276e2d2: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x276e2d7: mov    esi,0xfffffffe
    0x276e2dc: mov    rdi,r14
    0x276e2df: mov    edx,ebp
    0x276e2e1: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x276e2e6: add    ebp,0x1
    0x276e2e9: sub    rbx,0xffffffffffffff80
    0x276e2ed: cmp    rbx,r13
    0x276e2f0: jne    276e27f
    0x276e2f2: mov    rdi,rsp
    0x276e2f5: call   1ed56c0 <std::__1::__vector_base<std::__1::pair<FixedPointT<8u>, Localization::String>, std::__1::allocator<std::__1::pair<FixedPointT<8u>, Localization::String> > >::~__vector_base()@plt>
    0x276e2fa: mov    ebx,0x1
    0x276e2ff: jmp    276e309
    0x276e301: mov    rdi,rsp
    0x276e304: call   1ed56c0 <std::__1::__vector_base<std::__1::pair<FixedPointT<8u>, Localization::String>, std::__1::allocator<std::__1::pair<FixedPointT<8u>, Localization::String> > >::~__vector_base()@plt>
    0x276e309: mov    eax,ebx
    0x276e30b: add    rsp,0x18
    0x276e30f: pop    rbx
    0x276e310: pop    r12
    0x276e312: pop    r13
    0x276e314: pop    r14
    0x276e316: pop    r15
    0x276e318: pop    rbp
    0x276e319: ret
    0x276e31a: jmp    276e31c
    0x276e31c: mov    rbx,rax
    0x276e31f: mov    rdi,rsp
    0x276e322: call   1ed56c0 <std::__1::__vector_base<std::__1::pair<FixedPointT<8u>, Localization::String>, std::__1::allocator<std::__1::pair<FixedPointT<8u>, Localization::String> > >::~__vector_base()@plt>
    0x276e327: mov    rdi,rbx
    0x276e32a: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x276e1f0);
}

// XP2 pending 0x276e330
int32_t IAiDiplomacy::lGetDealItemDesirability(lua_State * L) {
    /* XP2 assembly
    0x276e330: xor    eax,eax
    0x276e332: ret
    */
    xp2::unimplemented(0x276e330);
}

// XP2 pending 0x276e340
int32_t IAiDiplomacy::lGetDealItemDesirabilityString(lua_State * L) {
    /* XP2 assembly
    0x276e340: xor    eax,eax
    0x276e342: ret
    */
    xp2::unimplemented(0x276e340);
}

// Linux XP2 RVA 0x276e350
IAiDiplomacy::IAiDiplomacy() = default;

// XP2 pending 0x276e370
int32_t IAiDiplomacy::lGetDiplomaticScore(lua_State * L) {
    /* XP2 assembly
    0x276e370: mov    rsi,QWORD PTR [rip+0x13a8ba9]        # 3b16f20 <GameCore::Cache::AI::Diplomatic::GetDiplomaticScore(GameCore::PlayerTypes) const+0x1410d30>
    0x276e377: xor    edx,edx
    0x276e379: jmp    1ec03b0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic>::BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State*, int (GameCore::Cache::AI::Diplomatic::*)(GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x276e370);
}

// XP2 pending 0x276e380
int32_t IAiDiplomacy::lGetDiplomaticStateIndex(lua_State * L) {
    /* XP2 assembly
    0x276e380: mov    rsi,QWORD PTR [rip+0x13a0959]        # 3b0ece0 <GameCore::Cache::AI::Diplomatic::GetDiplomaticStateIndex(GameCore::PlayerTypes) const+0x1408b10>
    0x276e387: xor    edx,edx
    0x276e389: jmp    1ec03b0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic>::BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State*, int (GameCore::Cache::AI::Diplomatic::*)(GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x276e380);
}

// XP2 pending 0x276e390
int32_t IAiDiplomacy::lGetThreatFrom(lua_State * L) {
    /* XP2 assembly
    0x276e390: mov    rsi,QWORD PTR [rip+0x13ae2b9]        # 3b1c650 <GameCore::Cache::AI::Diplomatic::GetThreatFrom(GameCore::PlayerTypes) const+0x14163d0>
    0x276e397: xor    edx,edx
    0x276e399: jmp    1f172e0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic>::BasicLuaMethod<GameCore::AI::DiplomaticThreat, GameCore::PlayerTypes>(lua_State*, GameCore::AI::DiplomaticThreat (GameCore::Cache::AI::Diplomatic::*)(GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x276e390);
}

// XP2 pending 0x276e3a0
int32_t IAiDiplomacy::lGetTrustFrom(lua_State * L) {
    /* XP2 assembly
    0x276e3a0: mov    rsi,QWORD PTR [rip+0x13a61a1]        # 3b14548 <GameCore::Cache::AI::Diplomatic::GetTrustFrom(GameCore::PlayerTypes) const+0x140e2a8>
    0x276e3a7: xor    edx,edx
    0x276e3a9: jmp    1e762d0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic>::BasicLuaMethod<GameCore::AI::DiplomaticTrust, GameCore::PlayerTypes>(lua_State*, GameCore::AI::DiplomaticTrust (GameCore::Cache::AI::Diplomatic::*)(GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x276e3a0);
}

// XP2 pending 0x276e3b0
int32_t IAiDiplomacy::lGetThreatString(lua_State * L) {
    /* XP2 assembly
    0x276e3b0: mov    rsi,QWORD PTR [rip+0x13a2ff1]        # 3b113a8 <GameCore::Cache::AI::Diplomatic::GetThreatString(GameCore::PlayerTypes) const+0x140b0e8>
    0x276e3b7: xor    edx,edx
    0x276e3b9: jmp    1ea4000 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic>::BasicLuaMethod<char const*, GameCore::PlayerTypes>(lua_State*, char const* (GameCore::Cache::AI::Diplomatic::*)(GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x276e3b0);
}

// XP2 pending 0x276e3c0
int32_t IAiDiplomacy::lGetTrustString(lua_State * L) {
    /* XP2 assembly
    0x276e3c0: mov    rsi,QWORD PTR [rip+0x13a6661]        # 3b14a28 <GameCore::Cache::AI::Diplomatic::GetTrustString(GameCore::PlayerTypes) const+0x140e728>
    0x276e3c7: xor    edx,edx
    0x276e3c9: jmp    1ea4000 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic>::BasicLuaMethod<char const*, GameCore::PlayerTypes>(lua_State*, char const* (GameCore::Cache::AI::Diplomatic::*)(GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x276e3c0);
}

// Linux XP2 RVA 0x276e040
void IAiDiplomacy::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x276e7d0
const char* IAiDiplomacy::GetTypeName() { return "CacheAiDiplomacy"; }

} // namespace GameCore::Cache::Lua
