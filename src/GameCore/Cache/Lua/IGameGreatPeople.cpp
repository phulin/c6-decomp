#include "GameCore/Cache/Lua/IGameGreatPeople.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x278efd0
void IGameGreatPeople::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IGameGreatPeople>();
}

// Linux XP2 RVA 0x278f050
void IGameGreatPeople::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetRecruitCost", lGetRecruitCost);
    GameCore::Lua::detail::setMethod(L, t, "CanRecruitPerson", lCanRecruitPerson);
    GameCore::Lua::detail::setMethod(L, t, "GetRejectCost", lGetRejectCost);
    GameCore::Lua::detail::setMethod(L, t, "CanRejectPerson", lCanRejectPerson);
    GameCore::Lua::detail::setMethod(L, t, "GetPatronizeCost", lGetPatronizeCost);
    GameCore::Lua::detail::setMethod(L, t, "CanPatronizePerson", lCanPatronizePerson);
    GameCore::Lua::detail::setMethod(L, t, "GetEarnConditionsText", lGetEarnConditionsText);
    GameCore::Lua::detail::setMethod(L, t, "CountPeopleReceivedByPlayer", lCountPeopleReceivedByPlayer);
    GameCore::Lua::detail::setMethod(L, t, "GetTimeline", lGetTimeline);
    GameCore::Lua::detail::setMethod(L, t, "GetPastTimeline", lGetPastTimeline);
}

// XP2 pending 0x278f220
int32_t IGameGreatPeople::lGetEarnConditionsText(lua_State * L) {
    /* XP2 assembly
    0x278f220: push   rbp
    0x278f221: push   r15
    0x278f223: push   r14
    0x278f225: push   rbx
    0x278f226: push   rax
    0x278f227: mov    rbx,rdi
    0x278f22a: mov    esi,0x1
    0x278f22f: mov    edx,0x1
    0x278f234: call   1e902b0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>::GetInstance(lua_State*, int, bool)@plt>
    0x278f239: mov    r14,rax
    0x278f23c: mov    esi,0x2
    0x278f241: mov    rdi,rbx
    0x278f244: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x278f249: mov    ebp,eax
    0x278f24b: mov    esi,0x3
    0x278f250: mov    rdi,rbx
    0x278f253: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x278f258: mov    r15,rsp
    0x278f25b: mov    rdi,r15
    0x278f25e: mov    rsi,r14
    0x278f261: mov    edx,ebp
    0x278f263: mov    ecx,eax
    0x278f265: call   1e6aed0 <GameCore::Cache::Game::GreatPeople::GetEarnConditionsText(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const@plt>
    0x278f26a: mov    rdi,r15
    0x278f26d: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x278f272: mov    rdi,rbx
    0x278f275: mov    rsi,rax
    0x278f278: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x278f27d: mov    rdi,rsp
    0x278f280: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x278f285: mov    eax,0x1
    0x278f28a: add    rsp,0x8
    0x278f28e: pop    rbx
    0x278f28f: pop    r14
    0x278f291: pop    r15
    0x278f293: pop    rbp
    0x278f294: ret
    0x278f295: mov    rbx,rax
    0x278f298: mov    rdi,rsp
    0x278f29b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x278f2a0: mov    rdi,rbx
    0x278f2a3: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x278f220);
}

// XP2 pending 0x278f2b0
int32_t IGameGreatPeople::lCountPeopleReceivedByPlayer(lua_State * L) {
    /* XP2 assembly
    0x278f2b0: push   rbp
    0x278f2b1: push   r14
    0x278f2b3: push   rbx
    0x278f2b4: mov    rbx,rdi
    0x278f2b7: mov    esi,0x1
    0x278f2bc: mov    edx,0x1
    0x278f2c1: call   1e902b0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>::GetInstance(lua_State*, int, bool)@plt>
    0x278f2c6: mov    r14,rax
    0x278f2c9: mov    esi,0x2
    0x278f2ce: mov    rdi,rbx
    0x278f2d1: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x278f2d6: mov    ebp,eax
    0x278f2d8: mov    esi,0x3
    0x278f2dd: mov    rdi,rbx
    0x278f2e0: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x278f2e5: mov    rdi,r14
    0x278f2e8: mov    esi,ebp
    0x278f2ea: mov    edx,eax
    0x278f2ec: call   1e92360 <GameCore::Cache::Game::GreatPeople::CountPeopleReceivedByPlayer(GameCore::GreatPersonClassTypes, GameCore::PlayerTypes) const@plt>
    0x278f2f1: mov    rdi,rbx
    0x278f2f4: mov    esi,eax
    0x278f2f6: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x278f2fb: mov    eax,0x1
    0x278f300: pop    rbx
    0x278f301: pop    r14
    0x278f303: pop    rbp
    0x278f304: ret
    */
    xp2::unimplemented(0x278f2b0);
}

// XP2 pending 0x278f310
int32_t IGameGreatPeople::lGetTimeline(lua_State * L) {
    /* XP2 assembly
    0x278f310: push   r15
    0x278f312: push   r14
    0x278f314: push   rbx
    0x278f315: sub    rsp,0x20
    0x278f319: mov    r14,rdi
    0x278f31c: mov    esi,0x1
    0x278f321: mov    edx,0x1
    0x278f326: call   1e902b0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>::GetInstance(lua_State*, int, bool)@plt>
    0x278f32b: mov    rbx,rax
    0x278f32e: mov    r15,rsp
    0x278f331: mov    rdi,r15
    0x278f334: call   1ea2680 <eastl::vector<GameCore::GameGreatPeople::Reflection::TimelineEntry1, eastl::allocator>::vector()@plt>
    0x278f339: mov    rdi,rbx
    0x278f33c: mov    rsi,r15
    0x278f33f: call   1ecec90 <GameCore::Cache::Game::GreatPeople::GetTimeline(eastl::vector<GameCore::GameGreatPeople::Reflection::TimelineEntry1, eastl::allocator>&) const@plt>
    0x278f344: mov    rsi,rsp
    0x278f347: mov    rdi,r14
    0x278f34a: call   1e86e60 <GameCore::Cache::Lua::IGameGreatPeople::lTimelineHelper(lua_State*, eastl::vector<GameCore::GameGreatPeople::Reflection::TimelineEntry1, eastl::allocator> const&)@plt>
    0x278f34f: mov    rdi,rsp
    0x278f352: call   1e24850 <eastl::vector<GameCore::GameGreatPeople::Reflection::TimelineEntry1, eastl::allocator>::~vector()@plt>
    0x278f357: mov    eax,0x1
    0x278f35c: add    rsp,0x20
    0x278f360: pop    rbx
    0x278f361: pop    r14
    0x278f363: pop    r15
    0x278f365: ret
    0x278f366: mov    rbx,rax
    0x278f369: mov    rdi,rsp
    0x278f36c: call   1e24850 <eastl::vector<GameCore::GameGreatPeople::Reflection::TimelineEntry1, eastl::allocator>::~vector()@plt>
    0x278f371: mov    rdi,rbx
    0x278f374: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x278f310);
}

// XP2 pending 0x278f380
int32_t IGameGreatPeople::lGetPastTimeline(lua_State * L) {
    /* XP2 assembly
    0x278f380: push   r15
    0x278f382: push   r14
    0x278f384: push   rbx
    0x278f385: sub    rsp,0x20
    0x278f389: mov    r14,rdi
    0x278f38c: mov    esi,0x1
    0x278f391: mov    edx,0x1
    0x278f396: call   1e902b0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>::GetInstance(lua_State*, int, bool)@plt>
    0x278f39b: mov    rbx,rax
    0x278f39e: mov    r15,rsp
    0x278f3a1: mov    rdi,r15
    0x278f3a4: call   1ea2680 <eastl::vector<GameCore::GameGreatPeople::Reflection::TimelineEntry1, eastl::allocator>::vector()@plt>
    0x278f3a9: mov    rdi,rbx
    0x278f3ac: mov    rsi,r15
    0x278f3af: call   1e666f0 <GameCore::Cache::Game::GreatPeople::GetPastTimeline(eastl::vector<GameCore::GameGreatPeople::Reflection::TimelineEntry1, eastl::allocator>&) const@plt>
    0x278f3b4: mov    rsi,rsp
    0x278f3b7: mov    rdi,r14
    0x278f3ba: call   1e86e60 <GameCore::Cache::Lua::IGameGreatPeople::lTimelineHelper(lua_State*, eastl::vector<GameCore::GameGreatPeople::Reflection::TimelineEntry1, eastl::allocator> const&)@plt>
    0x278f3bf: mov    rdi,rsp
    0x278f3c2: call   1e24850 <eastl::vector<GameCore::GameGreatPeople::Reflection::TimelineEntry1, eastl::allocator>::~vector()@plt>
    0x278f3c7: mov    eax,0x1
    0x278f3cc: add    rsp,0x20
    0x278f3d0: pop    rbx
    0x278f3d1: pop    r14
    0x278f3d3: pop    r15
    0x278f3d5: ret
    0x278f3d6: mov    rbx,rax
    0x278f3d9: mov    rdi,rsp
    0x278f3dc: call   1e24850 <eastl::vector<GameCore::GameGreatPeople::Reflection::TimelineEntry1, eastl::allocator>::~vector()@plt>
    0x278f3e1: mov    rdi,rbx
    0x278f3e4: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x278f380);
}

// XP2 pending 0x278f3f0
int32_t IGameGreatPeople::lTimelineHelper(lua_State * L, const GameCore::Cache::Game::GreatPeople::TimelineVector & timeline) {
    /* XP2 assembly
    0x278f3f0: push   rbp
    0x278f3f1: push   r15
    0x278f3f3: push   r14
    0x278f3f5: push   r13
    0x278f3f7: push   r12
    0x278f3f9: push   rbx
    0x278f3fa: push   rax
    0x278f3fb: mov    rbp,rsi
    0x278f3fe: mov    rbx,rdi
    0x278f401: mov    rdi,rbp
    0x278f404: call   1e1a0c0 <eastl::vector<GameCore::GameGreatPeople::Reflection::TimelineEntry1, eastl::allocator>::size() const@plt>
    0x278f409: xor    edx,edx
    0x278f40b: mov    rdi,rbx
    0x278f40e: mov    esi,eax
    0x278f410: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x278f415: mov    rdi,rbp
    0x278f418: call   1e15f20 <eastl::vector<GameCore::GameGreatPeople::Reflection::TimelineEntry1, eastl::allocator>::begin() const@plt>
    0x278f41d: mov    r14,rax
    0x278f420: mov    rdi,rbp
    0x278f423: call   1f2c7c0 <eastl::vector<GameCore::GameGreatPeople::Reflection::TimelineEntry1, eastl::allocator>::end() const@plt>
    0x278f428: mov    r15,rax
    0x278f42b: cmp    r14,r15
    0x278f42e: je     278f6e5
    0x278f434: add    r14,0x20
    0x278f438: mov    r12d,0x1
    0x278f43e: xchg   ax,ax
    0x278f440: xor    esi,esi
    0x278f442: mov    edx,0xb
    0x278f447: mov    rdi,rbx
    0x278f44a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x278f44f: lea    rbp,[r14-0x20]
    0x278f453: mov    esi,DWORD PTR [r14-0x20]
    0x278f457: mov    rdi,rbx
    0x278f45a: cmp    esi,0xffffffff
    0x278f45d: je     278f470
    0x278f45f: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x278f464: jmp    278f475
    0x278f466: cs nop WORD PTR [rax+rax*1+0x0]
    0x278f470: call   1eea980 <lua_pushnil(lua_State*)@plt>
    0x278f475: mov    esi,0xfffffffe
    0x278f47a: mov    rdi,rbx
    0x278f47d: lea    rdx,[rip+0x710e3f]        # 2ea02c3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xab93>
    0x278f484: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278f489: mov    esi,DWORD PTR [rbp+0x4]
    0x278f48c: mov    rdi,rbx
    0x278f48f: cmp    esi,0xffffffff
    0x278f492: je     278f4a0
    0x278f494: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x278f499: jmp    278f4a5
    0x278f49b: nop    DWORD PTR [rax+rax*1+0x0]
    0x278f4a0: call   1eea980 <lua_pushnil(lua_State*)@plt>
    0x278f4a5: mov    esi,0xfffffffe
    0x278f4aa: mov    rdi,rbx
    0x278f4ad: lea    rdx,[rip+0x66b263]        # 2dfa717 <_fini+0x743>
    0x278f4b4: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278f4b9: mov    esi,DWORD PTR [rbp+0x8]
    0x278f4bc: mov    rdi,rbx
    0x278f4bf: cmp    esi,0xffffffff
    0x278f4c2: je     278f4d0
    0x278f4c4: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x278f4c9: jmp    278f4d5
    0x278f4cb: nop    DWORD PTR [rax+rax*1+0x0]
    0x278f4d0: call   1eea980 <lua_pushnil(lua_State*)@plt>
    0x278f4d5: mov    esi,0xfffffffe
    0x278f4da: mov    rdi,rbx
    0x278f4dd: lea    rdx,[rip+0x7fd017]        # 2f8c4fb <rapidjson::internal::Pow10(int)::e+0x9eb>
    0x278f4e4: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278f4e9: mov    esi,DWORD PTR [rbp+0xc]
    0x278f4ec: mov    rdi,rbx
    0x278f4ef: test   esi,esi
    0x278f4f1: js     278f500
    0x278f4f3: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x278f4f8: jmp    278f505
    0x278f4fa: nop    WORD PTR [rax+rax*1+0x0]
    0x278f500: call   1eea980 <lua_pushnil(lua_State*)@plt>
    0x278f505: mov    esi,0xfffffffe
    0x278f50a: mov    rdi,rbx
    0x278f50d: lea    rdx,[rip+0x787e69]        # 2f1737d <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerTrade+0x9d>
    0x278f514: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278f519: mov    esi,DWORD PTR [rbp+0x10]
    0x278f51c: mov    rdi,rbx
    0x278f51f: cmp    esi,0xffffffff
    0x278f522: je     278f530
    0x278f524: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x278f529: jmp    278f535
    0x278f52b: nop    DWORD PTR [rax+rax*1+0x0]
    0x278f530: call   1eea980 <lua_pushnil(lua_State*)@plt>
    0x278f535: mov    esi,0xfffffffe
    0x278f53a: mov    rdi,rbx
    0x278f53d: lea    rdx,[rip+0x77f0ef]        # 2f0e633 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGossipManager, GameCore::Cache::Game::Gossip::Manager>+0x173>
    0x278f544: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278f549: mov    esi,DWORD PTR [rbp+0x14]
    0x278f54c: mov    rdi,rbx
    0x278f54f: test   esi,esi
    0x278f551: js     278f560
    0x278f553: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x278f558: jmp    278f565
    0x278f55a: nop    WORD PTR [rax+rax*1+0x0]
    0x278f560: call   1eea980 <lua_pushnil(lua_State*)@plt>
    0x278f565: mov    esi,0xfffffffe
    0x278f56a: mov    rdi,rbx
    0x278f56d: lea    rdx,[rip+0x77f0c8]        # 2f0e63c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGossipManager, GameCore::Cache::Game::Gossip::Manager>+0x17c>
    0x278f574: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278f579: cmp    DWORD PTR [rbp+0x0],0xffffffff
    0x278f57d: je     278f5a0
    0x278f57f: lea    rdi,[r14-0x8]
    0x278f583: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x278f588: mov    rdi,rbx
    0x278f58b: mov    rsi,rax
    0x278f58e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x278f593: jmp    278f5a8
    0x278f595: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x278f5a0: mov    rdi,rbx
    0x278f5a3: call   1eea980 <lua_pushnil(lua_State*)@plt>
    0x278f5a8: mov    esi,0xfffffffe
    0x278f5ad: mov    rdi,rbx
    0x278f5b0: lea    rdx,[rip+0x77f091]        # 2f0e648 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGossipManager, GameCore::Cache::Game::Gossip::Manager>+0x188>
    0x278f5b7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278f5bc: cmp    DWORD PTR [rbp+0x0],0xffffffff
    0x278f5c0: je     278f5e0
    0x278f5c2: mov    rdi,r14
    0x278f5c5: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x278f5ca: mov    rdi,rbx
    0x278f5cd: mov    rsi,rax
    0x278f5d0: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x278f5d5: jmp    278f5e8
    0x278f5d7: nop    WORD PTR [rax+rax*1+0x0]
    0x278f5e0: mov    rdi,rbx
    0x278f5e3: call   1eea980 <lua_pushnil(lua_State*)@plt>
    0x278f5e8: mov    esi,0xfffffffe
    0x278f5ed: mov    rdi,rbx
    0x278f5f0: lea    rdx,[rip+0x77f060]        # 2f0e657 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGossipManager, GameCore::Cache::Game::Gossip::Manager>+0x197>
    0x278f5f7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278f5fc: cmp    DWORD PTR [rbp+0x0],0xffffffff
    0x278f600: je     278f620
    0x278f602: lea    rdi,[r14+0x8]
    0x278f606: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x278f60b: mov    rdi,rbx
    0x278f60e: mov    rsi,rax
    0x278f611: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x278f616: jmp    278f628
    0x278f618: nop    DWORD PTR [rax+rax*1+0x0]
    0x278f620: mov    rdi,rbx
    0x278f623: call   1eea980 <lua_pushnil(lua_State*)@plt>
    0x278f628: mov    esi,0xfffffffe
    0x278f62d: mov    rdi,rbx
    0x278f630: lea    rdx,[rip+0x77f030]        # 2f0e667 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGossipManager, GameCore::Cache::Game::Gossip::Manager>+0x1a7>
    0x278f637: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278f63c: cmp    DWORD PTR [rbp+0x0],0xffffffff
    0x278f640: je     278f660
    0x278f642: lea    rdi,[r14+0x10]
    0x278f646: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x278f64b: mov    rdi,rbx
    0x278f64e: mov    rsi,rax
    0x278f651: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x278f656: jmp    278f668
    0x278f658: nop    DWORD PTR [rax+rax*1+0x0]
    0x278f660: mov    rdi,rbx
    0x278f663: call   1eea980 <lua_pushnil(lua_State*)@plt>
    0x278f668: mov    esi,0xfffffffe
    0x278f66d: mov    rdi,rbx
    0x278f670: lea    rdx,[rip+0x7849ca]        # 2f14041 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience>+0xf1>
    0x278f677: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278f67c: cmp    DWORD PTR [rbp+0x0],0xffffffff
    0x278f680: je     278f6a0
    0x278f682: lea    rdi,[r14+0x18]
    0x278f686: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x278f68b: mov    rdi,rbx
    0x278f68e: mov    rsi,rax
    0x278f691: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x278f696: jmp    278f6a8
    0x278f698: nop    DWORD PTR [rax+rax*1+0x0]
    0x278f6a0: mov    rdi,rbx
    0x278f6a3: call   1eea980 <lua_pushnil(lua_State*)@plt>
    0x278f6a8: mov    esi,0xfffffffe
    0x278f6ad: mov    rdi,rbx
    0x278f6b0: lea    rdx,[rip+0x78499e]        # 2f14055 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience>+0x105>
    0x278f6b7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278f6bc: lea    r13d,[r12+0x1]
    0x278f6c1: mov    esi,0xfffffffe
    0x278f6c6: mov    rdi,rbx
    0x278f6c9: mov    edx,r12d
    0x278f6cc: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x278f6d1: add    r14,0x40
    0x278f6d5: add    rbp,0x40
    0x278f6d9: mov    r12d,r13d
    0x278f6dc: cmp    rbp,r15
    0x278f6df: jne    278f440
    0x278f6e5: mov    eax,0x1
    0x278f6ea: add    rsp,0x8
    0x278f6ee: pop    rbx
    0x278f6ef: pop    r12
    0x278f6f1: pop    r13
    0x278f6f3: pop    r14
    0x278f6f5: pop    r15
    0x278f6f7: pop    rbp
    0x278f6f8: ret
    */
    xp2::unimplemented(0x278f3f0);
}

// Linux XP2 RVA 0x278f700
IGameGreatPeople::IGameGreatPeople() = default;

// XP2 pending 0x278f720
int32_t IGameGreatPeople::lGetRecruitCost(lua_State * L) {
    /* XP2 assembly
    0x278f720: mov    rsi,QWORD PTR [rip+0x1377e11]        # 3b07538 <GameCore::Cache::Game::GreatPeople::GetRecruitCost(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const+0x13af578>
    0x278f727: xor    edx,edx
    0x278f729: jmp    1ea5a30 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>::BasicLuaMethod<int, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes>(lua_State*, int (GameCore::Cache::Game::GreatPeople::*)(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const)@plt>
    */
    xp2::unimplemented(0x278f720);
}

// XP2 pending 0x278f730
int32_t IGameGreatPeople::lCanRecruitPerson(lua_State * L) {
    /* XP2 assembly
    0x278f730: mov    rsi,QWORD PTR [rip+0x1377871]        # 3b06fa8 <GameCore::Cache::Game::GreatPeople::CanRecruitPerson(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const+0x13aefc8>
    0x278f737: xor    edx,edx
    0x278f739: jmp    1f9c100 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>::BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes>(lua_State*, bool (GameCore::Cache::Game::GreatPeople::*)(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const)@plt>
    */
    xp2::unimplemented(0x278f730);
}

// XP2 pending 0x278f740
int32_t IGameGreatPeople::lGetRejectCost(lua_State * L) {
    /* XP2 assembly
    0x278f740: mov    rsi,QWORD PTR [rip+0x1377d61]        # 3b074a8 <GameCore::Cache::Game::GreatPeople::GetRejectCost(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const+0x13af4a8>
    0x278f747: xor    edx,edx
    0x278f749: jmp    1ea5a30 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>::BasicLuaMethod<int, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes>(lua_State*, int (GameCore::Cache::Game::GreatPeople::*)(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const)@plt>
    */
    xp2::unimplemented(0x278f740);
}

// XP2 pending 0x278f750
int32_t IGameGreatPeople::lCanRejectPerson(lua_State * L) {
    /* XP2 assembly
    0x278f750: mov    rsi,QWORD PTR [rip+0x138e5f9]        # 3b1dd50 <GameCore::Cache::Game::GreatPeople::CanRejectPerson(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const+0x13c5d30>
    0x278f757: xor    edx,edx
    0x278f759: jmp    1f9c100 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>::BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes>(lua_State*, bool (GameCore::Cache::Game::GreatPeople::*)(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const)@plt>
    */
    xp2::unimplemented(0x278f750);
}

// XP2 pending 0x278f760
int32_t IGameGreatPeople::lGetPatronizeCost(lua_State * L) {
    /* XP2 assembly
    0x278f760: mov    rsi,QWORD PTR [rip+0x137af99]        # 3b0a700 <GameCore::Cache::Game::GreatPeople::GetPatronizeCost(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes) const+0x13b26c0>
    0x278f767: xor    edx,edx
    0x278f769: jmp    1f35120 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>::BasicLuaMethod<int, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes>(lua_State*, int (GameCore::Cache::Game::GreatPeople::*)(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes) const)@plt>
    */
    xp2::unimplemented(0x278f760);
}

// XP2 pending 0x278f770
int32_t IGameGreatPeople::lCanPatronizePerson(lua_State * L) {
    /* XP2 assembly
    0x278f770: mov    rsi,QWORD PTR [rip+0x137a699]        # 3b09e10 <GameCore::Cache::Game::GreatPeople::CanPatronizePerson(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes) const+0x13b1da0>
    0x278f777: xor    edx,edx
    0x278f779: jmp    1ef01a0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>::BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes>(lua_State*, bool (GameCore::Cache::Game::GreatPeople::*)(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes) const)@plt>
    */
    xp2::unimplemented(0x278f770);
}

// Linux XP2 RVA 0x278b1f0
const char* IGameGreatPeople::GetTypeName() { return "CacheGameGreatPeople"; }

// Linux XP2 RVA 0x278f040
void IGameGreatPeople::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
