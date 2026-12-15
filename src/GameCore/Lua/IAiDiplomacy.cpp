#include "GameCore/Lua/IAiDiplomacy.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2c9f3e0
void IAiDiplomacy::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "AdjustBaseDiplomacy", lAdjustBaseDiplomacy);
    GameCore::Lua::detail::setMethod(L, t, "GetDiplomaticScore", lGetDiplomaticScore);
    GameCore::Lua::detail::setMethod(L, t, "GetDiplomaticState", lGetDiplomaticState);
    GameCore::Lua::detail::setMethod(L, t, "GetDiplomaticModifiers", lGetDiplomaticModifiers);
    GameCore::Lua::detail::setMethod(L, t, "GetTradeWithHuman", lGetTradeWithHuman);
    GameCore::Lua::detail::setMethod(L, t, "SetTradeWithHuman", lSetTradeWithHuman);
}

// XP2 pending 0x2c9f500
int32_t IAiDiplomacy::lGetDiplomaticModifiers(lua_State * L) {
    /* XP2 assembly
    0x2c9f500: push   rbp
    0x2c9f501: push   r15
    0x2c9f503: push   r14
    0x2c9f505: push   r13
    0x2c9f507: push   r12
    0x2c9f509: push   rbx
    0x2c9f50a: sub    rsp,0x18
    0x2c9f50e: mov    r14,rdi
    0x2c9f511: mov    esi,0x2
    0x2c9f516: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2c9f51b: mov    ebp,eax
    0x2c9f51d: mov    esi,0x1
    0x2c9f522: mov    edx,0x1
    0x2c9f527: mov    rdi,r14
    0x2c9f52a: call   1e96e40 <GameCore::Lua::ScopedInstance<GameCore::Lua::IAiDiplomacy, GameCore::AI::Diplomatic>::GetInstance(lua_State*, int, bool)@plt>
    0x2c9f52f: xor    ebx,ebx
    0x2c9f531: test   rax,rax
    0x2c9f534: je     2c9f61a
    0x2c9f53a: mov    rcx,QWORD PTR [rax]
    0x2c9f53d: mov    rdi,rsp
    0x2c9f540: mov    rsi,rax
    0x2c9f543: mov    edx,ebp
    0x2c9f545: call   QWORD PTR [rcx+0x40]
    0x2c9f548: mov    rax,QWORD PTR [rsp+0x8]
    0x2c9f54d: sub    rax,QWORD PTR [rsp]
    0x2c9f551: je     2c9f612
    0x2c9f557: shr    rax,0x3
    0x2c9f55b: imul   esi,eax,0xf0f0f0f1
    0x2c9f561: xor    edx,edx
    0x2c9f563: mov    rdi,r14
    0x2c9f566: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2c9f56b: mov    rbx,QWORD PTR [rsp]
    0x2c9f56f: mov    r13,QWORD PTR [rsp+0x8]
    0x2c9f574: cmp    rbx,r13
    0x2c9f577: je     2c9f603
    0x2c9f57d: mov    ebp,0x1
    0x2c9f582: lea    r15,[rip+0x18df7a]        # 2e2d503 <typeinfo name for GameCore::AI::Operation::OperationEvaluator::GetNextPotentialTarget(int&, GameCore::PlotCoord&, int&, FixedPointT<8u>&) const::$_0+0x1b3>
    0x2c9f589: lea    r12,[rip+0x26d5d4]        # 2f0cb64 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0xd4>
    0x2c9f590: xor    esi,esi
    0x2c9f592: mov    edx,0x2
    0x2c9f597: mov    rdi,r14
    0x2c9f59a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2c9f59f: mov    rdi,rbx
    0x2c9f5a2: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2c9f5a7: mov    rdi,r14
    0x2c9f5aa: mov    esi,eax
    0x2c9f5ac: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2c9f5b1: mov    esi,0xfffffffe
    0x2c9f5b6: mov    rdi,r14
    0x2c9f5b9: mov    rdx,r15
    0x2c9f5bc: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2c9f5c1: add    rbx,0x8
    0x2c9f5c5: mov    rdi,rbx
    0x2c9f5c8: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2c9f5cd: mov    rdi,r14
    0x2c9f5d0: mov    rsi,rax
    0x2c9f5d3: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2c9f5d8: mov    esi,0xfffffffe
    0x2c9f5dd: mov    rdi,r14
    0x2c9f5e0: mov    rdx,r12
    0x2c9f5e3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2c9f5e8: mov    esi,0xfffffffe
    0x2c9f5ed: mov    rdi,r14
    0x2c9f5f0: mov    edx,ebp
    0x2c9f5f2: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2c9f5f7: add    ebp,0x1
    0x2c9f5fa: sub    rbx,0xffffffffffffff80
    0x2c9f5fe: cmp    rbx,r13
    0x2c9f601: jne    2c9f590
    0x2c9f603: mov    rdi,rsp
    0x2c9f606: call   1ed56c0 <std::__1::__vector_base<std::__1::pair<FixedPointT<8u>, Localization::String>, std::__1::allocator<std::__1::pair<FixedPointT<8u>, Localization::String> > >::~__vector_base()@plt>
    0x2c9f60b: mov    ebx,0x1
    0x2c9f610: jmp    2c9f61a
    0x2c9f612: mov    rdi,rsp
    0x2c9f615: call   1ed56c0 <std::__1::__vector_base<std::__1::pair<FixedPointT<8u>, Localization::String>, std::__1::allocator<std::__1::pair<FixedPointT<8u>, Localization::String> > >::~__vector_base()@plt>
    0x2c9f61a: mov    eax,ebx
    0x2c9f61c: add    rsp,0x18
    0x2c9f620: pop    rbx
    0x2c9f621: pop    r12
    0x2c9f623: pop    r13
    0x2c9f625: pop    r14
    0x2c9f627: pop    r15
    0x2c9f629: pop    rbp
    0x2c9f62a: ret
    0x2c9f62b: jmp    2c9f62d
    0x2c9f62d: mov    rbx,rax
    0x2c9f630: mov    rdi,rsp
    0x2c9f633: call   1ed56c0 <std::__1::__vector_base<std::__1::pair<FixedPointT<8u>, Localization::String>, std::__1::allocator<std::__1::pair<FixedPointT<8u>, Localization::String> > >::~__vector_base()@plt>
    0x2c9f638: mov    rdi,rbx
    0x2c9f63b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c9f500);
}

// XP2 pending 0x2c9f650
int32_t IAiDiplomacy::lAdjustBaseDiplomacy(lua_State * L) {
    /* XP2 assembly
    0x2c9f650: mov    esi,0x31
    0x2c9f655: xor    edx,edx
    0x2c9f657: jmp    1f9bb50 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IAiDiplomacy, GameCore::AI::Diplomatic>::BasicLuaMethod<GameCore::PlayerTypes, int>(lua_State*, void (GameCore::AI::Diplomatic::*)(GameCore::PlayerTypes, int))@plt>
    */
    xp2::unimplemented(0x2c9f650);
}

// XP2 pending 0x2c9f660
int32_t IAiDiplomacy::lGetDiplomaticScore(lua_State * L) {
    /* XP2 assembly
    0x2c9f660: mov    esi,0x59
    0x2c9f665: xor    edx,edx
    0x2c9f667: jmp    1faa590 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IAiDiplomacy, GameCore::AI::Diplomatic>::BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State*, int (GameCore::AI::Diplomatic::*)(GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x2c9f660);
}

// XP2 pending 0x2c9f670
int32_t IAiDiplomacy::lGetDiplomaticState(lua_State * L) {
    /* XP2 assembly
    0x2c9f670: mov    esi,0x11
    0x2c9f675: xor    edx,edx
    0x2c9f677: jmp    1ea4d20 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IAiDiplomacy, GameCore::AI::Diplomatic>::BasicLuaMethod<char const*, GameCore::PlayerTypes>(lua_State*, char const* (GameCore::AI::Diplomatic::*)(GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x2c9f670);
}

// XP2 pending 0x2c9f680
int32_t IAiDiplomacy::lGetTradeWithHuman(lua_State * L) {
    /* XP2 assembly
    0x2c9f680: mov    rsi,QWORD PTR [rip+0xe6c7d1]        # 3b0be58 <GameCore::AI::Diplomatic::GetTradeWithHuman() const+0x1a7d278>
    0x2c9f687: xor    edx,edx
    0x2c9f689: jmp    1edb170 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IAiDiplomacy, GameCore::AI::Diplomatic>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::AI::Diplomatic::*)() const)@plt>
    */
    xp2::unimplemented(0x2c9f680);
}

// XP2 pending 0x2c9f690
int32_t IAiDiplomacy::lSetTradeWithHuman(lua_State * L) {
    /* XP2 assembly
    0x2c9f690: mov    rsi,QWORD PTR [rip+0xe66b79]        # 3b06210 <GameCore::AI::Diplomatic::SetTradeWithHuman(bool)+0x1a777a0>
    0x2c9f697: xor    edx,edx
    0x2c9f699: jmp    1ec35c0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IAiDiplomacy, GameCore::AI::Diplomatic>::BasicLuaMethod<bool>(lua_State*, void (GameCore::AI::Diplomatic::*)(bool))@plt>
    */
    xp2::unimplemented(0x2c9f690);
}

// Linux XP2 RVA 0x2c9f640
void IAiDiplomacy::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2c9f9a0
const char* IAiDiplomacy::GetTypeName() { return "AiDiplomacy"; }

} // namespace GameCore::Lua
