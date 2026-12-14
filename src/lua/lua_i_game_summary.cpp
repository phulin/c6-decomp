
#if 0 // XP2 scaffold
// GameCore::Lua::IGameSummary
// XP2 pending 0x2ce9560
const char * GameCore::Lua::IGameSummary::GetInstanceName() {
    /* XP2 assembly
    0x2ce9560: lea    rax,[rip+0x2255fe]        # 2f0eb65 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x275>
    0x2ce9567: ret
    */
    throw "TODO: reconstruct 0x2ce9560";
}
// XP2 pending 0x2cbf6c0
GameCore::GameSummary::Instance * GameCore::Lua::IGameSummary::EditInstance() {
    /* XP2 assembly
    0x2cbf6c0: push   rax
    0x2cbf6c1: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2cbf6c6: test   rax,rax
    0x2cbf6c9: je     2cbf6d5
    0x2cbf6cb: mov    rdi,rax
    0x2cbf6ce: call   1f0d400 <GameCore::Game::Instance::EditGameSummary()@plt>
    0x2cbf6d3: pop    rcx
    0x2cbf6d4: ret
    0x2cbf6d5: xor    eax,eax
    0x2cbf6d7: pop    rcx
    0x2cbf6d8: ret
    */
    throw "TODO: reconstruct 0x2cbf6c0";
}
// XP2 pending 0x2cbf6e0
const GameCore::GameSummary::Instance * GameCore::Lua::IGameSummary::GetInstance() {
    /* XP2 assembly
    0x2cbf6e0: push   rax
    0x2cbf6e1: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2cbf6e6: test   rax,rax
    0x2cbf6e9: je     2cbf6f5
    0x2cbf6eb: mov    rdi,rax
    0x2cbf6ee: call   1f80c20 <GameCore::Game::Instance::GetGameSummary()@plt>
    0x2cbf6f3: pop    rcx
    0x2cbf6f4: ret
    0x2cbf6f5: xor    eax,eax
    0x2cbf6f7: pop    rcx
    0x2cbf6f8: ret
    */
    throw "TODO: reconstruct 0x2cbf6e0";
}
// XP2 pending 0x2cbf700
void GameCore::Lua::IGameSummary::RegisterMembers(lua_State * L) {
    /* XP2 assembly
    0x2cbf700: push   rbx
    0x2cbf701: mov    rbx,rdi
    0x2cbf704: mov    rsi,QWORD PTR [rip+0xe5d40d]        # 3b1cb18 <GameCore::Lua::IGameSummary::lGetDataSetCount(lua_State*)+0xe5d348>
    0x2cbf70b: lea    rdx,[rip+0x2c0cd5]        # 2f803e7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x47>
    0x2cbf712: call   1e6d7b0 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameSummary, GameCore::GameSummary::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cbf717: mov    rsi,QWORD PTR [rip+0xe47f7a]        # 3b07698 <GameCore::Lua::IGameSummary::lGetDataSetName(lua_State*)+0xe47e88>
    0x2cbf71e: lea    rdx,[rip+0x2c0cd2]        # 2f803f7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x57>
    0x2cbf725: mov    rdi,rbx
    0x2cbf728: call   1e6d7b0 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameSummary, GameCore::GameSummary::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cbf72d: mov    rsi,QWORD PTR [rip+0xe5e964]        # 3b1e098 <GameCore::Lua::IGameSummary::lGetDataSetDisplayName(lua_State*)+0xe5e808>
    0x2cbf734: lea    rdx,[rip+0x2c0ccb]        # 2f80406 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x66>
    0x2cbf73b: mov    rdi,rbx
    0x2cbf73e: call   1e6d7b0 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameSummary, GameCore::GameSummary::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cbf743: mov    rsi,QWORD PTR [rip+0xe4fcde]        # 3b0f428 <GameCore::Lua::IGameSummary::lGetDataSetDisplayDescription(lua_State*)+0xe4fb18>
    0x2cbf74a: lea    rdx,[rip+0x2c0ccb]        # 2f8041c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x7c>
    0x2cbf751: mov    rdi,rbx
    0x2cbf754: call   1e6d7b0 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameSummary, GameCore::GameSummary::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cbf759: mov    rsi,QWORD PTR [rip+0xe5bc38]        # 3b1b398 <GameCore::Lua::IGameSummary::lGetDataSetVisible(lua_State*)+0xe5ba08>
    0x2cbf760: lea    rdx,[rip+0x2c0cd2]        # 2f80439 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x99>
    0x2cbf767: mov    rdi,rbx
    0x2cbf76a: call   1e6d7b0 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameSummary, GameCore::GameSummary::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cbf76f: mov    rsi,QWORD PTR [rip+0xe5690a]        # 3b16080 <GameCore::Lua::IGameSummary::lCoalesceDataSet(lua_State*)+0xe566a0>
    0x2cbf776: lea    rdx,[rip+0x2c0cce]        # 2f8044b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0xab>
    0x2cbf77d: mov    rdi,rbx
    0x2cbf780: call   1e6d7b0 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameSummary, GameCore::GameSummary::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cbf785: mov    rsi,QWORD PTR [rip+0xe49bc4]        # 3b09350 <GameCore::Lua::IGameSummary::lGetDataSetValues(lua_State*)+0xe497a0>
    0x2cbf78c: lea    rdx,[rip+0x2c0cc8]        # 2f8045b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0xbb>
    0x2cbf793: mov    rdi,rbx
    0x2cbf796: call   1e6d7b0 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameSummary, GameCore::GameSummary::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cbf79b: mov    rsi,QWORD PTR [rip+0xe4f56e]        # 3b0ed10 <GameCore::Lua::IGameSummary::lGetDataSetValue(lua_State*)+0xe4efe0>
    0x2cbf7a2: lea    rdx,[rip+0x2c0cc3]        # 2f8046c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0xcc>
    0x2cbf7a9: mov    rdi,rbx
    0x2cbf7ac: call   1e6d7b0 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameSummary, GameCore::GameSummary::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cbf7b1: mov    rsi,QWORD PTR [rip+0xe4e070]        # 3b0d828 <GameCore::Lua::IGameSummary::lHasDataSetValues(lua_State*)+0xe4da28>
    0x2cbf7b8: lea    rdx,[rip+0x2c0cbd]        # 2f8047c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0xdc>
    0x2cbf7bf: mov    rdi,rbx
    0x2cbf7c2: pop    rbx
    0x2cbf7c3: jmp    1e6d7b0 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameSummary, GameCore::GameSummary::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    */
    throw "TODO: reconstruct 0x2cbf700";
}
// XP2 pending 0x2cbf7d0
int32 GameCore::Lua::IGameSummary::lGetDataSetCount(lua_State * L) {
    /* XP2 assembly
    0x2cbf7d0: push   rbx
    0x2cbf7d1: sub    rsp,0x10
    0x2cbf7d5: mov    rbx,rdi
    0x2cbf7d8: mov    DWORD PTR [rsp+0xc],0x0
    0x2cbf7e0: lea    rdi,[rsp+0xc]
    0x2cbf7e5: call   2cbfe50 <void GameCore::Lua::ExecuteGameCore<GameCore::Lua::IGameSummary::lGetDataSetCount(lua_State*)::$_0>(GameCore::Lua::IGameSummary::lGetDataSetCount(lua_State*)::$_0)>
    0x2cbf7ea: mov    esi,DWORD PTR [rsp+0xc]
    0x2cbf7ee: mov    rdi,rbx
    0x2cbf7f1: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cbf7f6: mov    eax,0x1
    0x2cbf7fb: add    rsp,0x10
    0x2cbf7ff: pop    rbx
    0x2cbf800: ret
    */
    throw "TODO: reconstruct 0x2cbf7d0";
}
// XP2 pending 0x2cbf810
int32 GameCore::Lua::IGameSummary::lGetDataSetName(lua_State * L) {
    /* XP2 assembly
    0x2cbf810: push   rbx
    0x2cbf811: sub    rsp,0x30
    0x2cbf815: mov    rbx,rdi
    0x2cbf818: mov    esi,0x1
    0x2cbf81d: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cbf822: mov    DWORD PTR [rsp+0xc],eax
    0x2cbf826: xorps  xmm0,xmm0
    0x2cbf829: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2cbf82e: mov    QWORD PTR [rsp+0x20],0x0
    0x2cbf837: lea    rdi,[rsp+0xc]
    0x2cbf83c: lea    rsi,[rsp+0x10]
    0x2cbf841: call   2cbfe80 <void GameCore::Lua::ExecuteGameCore<GameCore::Lua::IGameSummary::lGetDataSetName(lua_State*)::$_1>(GameCore::Lua::IGameSummary::lGetDataSetName(lua_State*)::$_1)>
    0x2cbf846: test   BYTE PTR [rsp+0x10],0x1
    0x2cbf84b: je     2cbf854
    0x2cbf84d: mov    rsi,QWORD PTR [rsp+0x20]
    0x2cbf852: jmp    2cbf859
    0x2cbf854: lea    rsi,[rsp+0x11]
    0x2cbf859: mov    rdi,rbx
    0x2cbf85c: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cbf861: lea    rdi,[rsp+0x10]
    0x2cbf866: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2cbf86b: mov    eax,0x1
    0x2cbf870: add    rsp,0x30
    0x2cbf874: pop    rbx
    0x2cbf875: ret
    0x2cbf876: mov    rbx,rax
    0x2cbf879: lea    rdi,[rsp+0x10]
    0x2cbf87e: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2cbf883: mov    rdi,rbx
    0x2cbf886: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cbf810";
}
// XP2 pending 0x2cbf890
int32 GameCore::Lua::IGameSummary::lGetDataSetDisplayName(lua_State * L) {
    /* XP2 assembly
    0x2cbf890: push   rbx
    0x2cbf891: sub    rsp,0x30
    0x2cbf895: mov    rbx,rdi
    0x2cbf898: mov    esi,0x1
    0x2cbf89d: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cbf8a2: mov    DWORD PTR [rsp+0xc],eax
    0x2cbf8a6: xorps  xmm0,xmm0
    0x2cbf8a9: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2cbf8ae: mov    QWORD PTR [rsp+0x20],0x0
    0x2cbf8b7: lea    rdi,[rsp+0xc]
    0x2cbf8bc: lea    rsi,[rsp+0x10]
    0x2cbf8c1: call   2cbfec0 <void GameCore::Lua::ExecuteGameCore<GameCore::Lua::IGameSummary::lGetDataSetDisplayName(lua_State*)::$_2>(GameCore::Lua::IGameSummary::lGetDataSetDisplayName(lua_State*)::$_2)>
    0x2cbf8c6: test   BYTE PTR [rsp+0x10],0x1
    0x2cbf8cb: je     2cbf8d4
    0x2cbf8cd: mov    rsi,QWORD PTR [rsp+0x20]
    0x2cbf8d2: jmp    2cbf8d9
    0x2cbf8d4: lea    rsi,[rsp+0x11]
    0x2cbf8d9: mov    rdi,rbx
    0x2cbf8dc: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cbf8e1: lea    rdi,[rsp+0x10]
    0x2cbf8e6: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2cbf8eb: mov    eax,0x1
    0x2cbf8f0: add    rsp,0x30
    0x2cbf8f4: pop    rbx
    0x2cbf8f5: ret
    0x2cbf8f6: mov    rbx,rax
    0x2cbf8f9: lea    rdi,[rsp+0x10]
    0x2cbf8fe: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2cbf903: mov    rdi,rbx
    0x2cbf906: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cbf890";
}
// XP2 pending 0x2cbf910
int32 GameCore::Lua::IGameSummary::lGetDataSetDisplayDescription(lua_State * L) {
    /* XP2 assembly
    0x2cbf910: push   rbx
    0x2cbf911: sub    rsp,0x30
    0x2cbf915: mov    rbx,rdi
    0x2cbf918: mov    esi,0x1
    0x2cbf91d: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cbf922: mov    DWORD PTR [rsp+0xc],eax
    0x2cbf926: xorps  xmm0,xmm0
    0x2cbf929: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2cbf92e: mov    QWORD PTR [rsp+0x20],0x0
    0x2cbf937: lea    rdi,[rsp+0xc]
    0x2cbf93c: lea    rsi,[rsp+0x10]
    0x2cbf941: call   2cbff00 <void GameCore::Lua::ExecuteGameCore<GameCore::Lua::IGameSummary::lGetDataSetDisplayDescription(lua_State*)::$_3>(GameCore::Lua::IGameSummary::lGetDataSetDisplayDescription(lua_State*)::$_3)>
    0x2cbf946: test   BYTE PTR [rsp+0x10],0x1
    0x2cbf94b: je     2cbf954
    0x2cbf94d: mov    rsi,QWORD PTR [rsp+0x20]
    0x2cbf952: jmp    2cbf959
    0x2cbf954: lea    rsi,[rsp+0x11]
    0x2cbf959: mov    rdi,rbx
    0x2cbf95c: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cbf961: lea    rdi,[rsp+0x10]
    0x2cbf966: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2cbf96b: mov    eax,0x1
    0x2cbf970: add    rsp,0x30
    0x2cbf974: pop    rbx
    0x2cbf975: ret
    0x2cbf976: mov    rbx,rax
    0x2cbf979: lea    rdi,[rsp+0x10]
    0x2cbf97e: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2cbf983: mov    rdi,rbx
    0x2cbf986: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cbf910";
}
// XP2 pending 0x2cbf990
int32 GameCore::Lua::IGameSummary::lGetDataSetVisible(lua_State * L) {
    /* XP2 assembly
    0x2cbf990: push   rbx
    0x2cbf991: sub    rsp,0x10
    0x2cbf995: mov    rbx,rdi
    0x2cbf998: mov    esi,0x1
    0x2cbf99d: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cbf9a2: mov    DWORD PTR [rsp+0xc],eax
    0x2cbf9a6: mov    BYTE PTR [rsp+0xb],0x0
    0x2cbf9ab: lea    rdi,[rsp+0xb]
    0x2cbf9b0: lea    rsi,[rsp+0xc]
    0x2cbf9b5: call   2cbff40 <void GameCore::Lua::ExecuteGameCore<GameCore::Lua::IGameSummary::lGetDataSetVisible(lua_State*)::$_4>(GameCore::Lua::IGameSummary::lGetDataSetVisible(lua_State*)::$_4)>
    0x2cbf9ba: movzx  esi,BYTE PTR [rsp+0xb]
    0x2cbf9bf: mov    rdi,rbx
    0x2cbf9c2: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cbf9c7: mov    eax,0x1
    0x2cbf9cc: add    rsp,0x10
    0x2cbf9d0: pop    rbx
    0x2cbf9d1: ret
    */
    throw "TODO: reconstruct 0x2cbf990";
}
// XP2 pending 0x2cbf9e0
int32 GameCore::Lua::IGameSummary::lCoalesceDataSet(lua_State * L) {
    /* XP2 assembly
    0x2cbf9e0: push   rbp
    0x2cbf9e1: push   r15
    0x2cbf9e3: push   r14
    0x2cbf9e5: push   r13
    0x2cbf9e7: push   r12
    0x2cbf9e9: push   rbx
    0x2cbf9ea: sub    rsp,0x68
    0x2cbf9ee: mov    r13,rdi
    0x2cbf9f1: mov    esi,0x1
    0x2cbf9f6: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cbf9fb: mov    DWORD PTR [rsp+0x2c],eax
    0x2cbf9ff: mov    esi,0x2
    0x2cbfa04: mov    rdi,r13
    0x2cbfa07: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cbfa0c: mov    DWORD PTR [rsp+0x28],eax
    0x2cbfa10: mov    esi,0x3
    0x2cbfa15: mov    rdi,r13
    0x2cbfa18: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cbfa1d: mov    DWORD PTR [rsp+0x24],eax
    0x2cbfa21: xorps  xmm0,xmm0
    0x2cbfa24: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x2cbfa29: lea    rax,[rsp+0x30]
    0x2cbfa2e: mov    QWORD PTR [rsp+0x48],rax
    0x2cbfa33: lea    rax,[rsp+0x2c]
    0x2cbfa38: mov    QWORD PTR [rsp+0x50],rax
    0x2cbfa3d: lea    rax,[rsp+0x28]
    0x2cbfa42: mov    QWORD PTR [rsp+0x58],rax
    0x2cbfa47: mov    QWORD PTR [rsp+0x40],0x0
    0x2cbfa50: lea    rax,[rsp+0x24]
    0x2cbfa55: mov    QWORD PTR [rsp+0x60],rax
    0x2cbfa5a: movups xmm0,XMMWORD PTR [rsp+0x48]
    0x2cbfa5f: movups xmm1,XMMWORD PTR [rsp+0x58]
    0x2cbfa64: movups XMMWORD PTR [rsp+0x10],xmm1
    0x2cbfa69: movups XMMWORD PTR [rsp],xmm0
    0x2cbfa6d: call   2cc0000 <void GameCore::Lua::ExecuteGameCore<GameCore::Lua::IGameSummary::lCoalesceDataSet(lua_State*)::$_7>(GameCore::Lua::IGameSummary::lCoalesceDataSet(lua_State*)::$_7)>
    0x2cbfa72: mov    rax,QWORD PTR [rsp+0x38]
    0x2cbfa77: xor    ebx,ebx
    0x2cbfa79: cmp    rax,QWORD PTR [rsp+0x30]
    0x2cbfa7e: je     2cbfb73
    0x2cbfa84: mov    rdi,QWORD PTR [rsp+0x30]
    0x2cbfa89: mov    rsi,QWORD PTR [rsp+0x38]
    0x2cbfa8e: call   1ea6dd0 <void ASL::StdLib::Sort::sort<std::__1::__wrap_iter<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> >*> >(std::__1::__wrap_iter<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> >*>, std::__1::__wrap_iter<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> >*>)@plt>
    0x2cbfa93: xor    esi,esi
    0x2cbfa95: xor    edx,edx
    0x2cbfa97: mov    rdi,r13
    0x2cbfa9a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cbfa9f: mov    rdi,r13
    0x2cbfaa2: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cbfaa7: mov    r14d,eax
    0x2cbfaaa: mov    rbp,QWORD PTR [rsp+0x30]
    0x2cbfaaf: mov    r15,QWORD PTR [rsp+0x38]
    0x2cbfab4: cmp    rbp,r15
    0x2cbfab7: jne    2cbfacd
    0x2cbfab9: jmp    2cbfb6e
    0x2cbfabe: xchg   ax,ax
    0x2cbfac0: add    rbp,0x4
    0x2cbfac4: cmp    rbp,r15
    0x2cbfac7: je     2cbfb6e
    0x2cbfacd: mov    ebx,DWORD PTR [rbp+0x0]
    0x2cbfad0: mov    r12d,DWORD PTR [rbp+0x4]
    0x2cbfad4: add    rbp,0x8
    0x2cbfad8: lea    rdi,[rsp+0x20]
    0x2cbfadd: mov    rsi,rbp
    0x2cbfae0: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2cbfae5: mov    rdi,r13
    0x2cbfae8: mov    esi,r14d
    0x2cbfaeb: mov    edx,ebx
    0x2cbfaed: call   1efc9c0 <lua_rawgeti(lua_State*, int, int)@plt>
    0x2cbfaf2: mov    esi,0xffffffff
    0x2cbfaf7: mov    rdi,r13
    0x2cbfafa: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cbfaff: test   eax,eax
    0x2cbfb01: je     2cbfb36
    0x2cbfb03: mov    esi,0x1
    0x2cbfb08: mov    rdi,r13
    0x2cbfb0b: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cbfb10: xor    esi,esi
    0x2cbfb12: xor    edx,edx
    0x2cbfb14: mov    rdi,r13
    0x2cbfb17: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cbfb1c: mov    esi,0xffffffff
    0x2cbfb21: mov    rdi,r13
    0x2cbfb24: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cbfb29: mov    rdi,r13
    0x2cbfb2c: mov    esi,r14d
    0x2cbfb2f: mov    edx,ebx
    0x2cbfb31: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cbfb36: lea    rdi,[rsp+0x20]
    0x2cbfb3b: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2cbfb40: cvtss2sd xmm0,xmm0
    0x2cbfb44: mov    rdi,r13
    0x2cbfb47: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x2cbfb4c: mov    esi,0xfffffffe
    0x2cbfb51: mov    rdi,r13
    0x2cbfb54: mov    edx,r12d
    0x2cbfb57: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cbfb5c: mov    esi,0x1
    0x2cbfb61: mov    rdi,r13
    0x2cbfb64: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cbfb69: jmp    2cbfac0
    0x2cbfb6e: mov    ebx,0x1
    0x2cbfb73: lea    rdi,[rsp+0x30]
    0x2cbfb78: call   1f49730 <std::__1::__vector_base<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> >, std::__1::allocator<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> > > >::~__vector_base()@plt>
    0x2cbfb7d: mov    eax,ebx
    0x2cbfb7f: add    rsp,0x68
    0x2cbfb83: pop    rbx
    0x2cbfb84: pop    r12
    0x2cbfb86: pop    r13
    0x2cbfb88: pop    r14
    0x2cbfb8a: pop    r15
    0x2cbfb8c: pop    rbp
    0x2cbfb8d: ret
    0x2cbfb8e: jmp    2cbfb92
    0x2cbfb90: jmp    2cbfb92
    0x2cbfb92: mov    rbx,rax
    0x2cbfb95: lea    rdi,[rsp+0x30]
    0x2cbfb9a: call   1f49730 <std::__1::__vector_base<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> >, std::__1::allocator<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> > > >::~__vector_base()@plt>
    0x2cbfb9f: mov    rdi,rbx
    0x2cbfba2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cbf9e0";
}
// XP2 pending 0x2cbfbb0
int32 GameCore::Lua::IGameSummary::lGetDataSetValues(lua_State * L) {
    /* XP2 assembly
    0x2cbfbb0: push   rbp
    0x2cbfbb1: push   r15
    0x2cbfbb3: push   r14
    0x2cbfbb5: push   r13
    0x2cbfbb7: push   r12
    0x2cbfbb9: push   rbx
    0x2cbfbba: sub    rsp,0x28
    0x2cbfbbe: mov    r13,rdi
    0x2cbfbc1: mov    esi,0x1
    0x2cbfbc6: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cbfbcb: mov    DWORD PTR [rsp+0xc],eax
    0x2cbfbcf: xorps  xmm0,xmm0
    0x2cbfbd2: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2cbfbd7: mov    QWORD PTR [rsp+0x20],0x0
    0x2cbfbe0: lea    rdi,[rsp+0x10]
    0x2cbfbe5: lea    rsi,[rsp+0xc]
    0x2cbfbea: call   2cbff80 <void GameCore::Lua::ExecuteGameCore<GameCore::Lua::IGameSummary::lGetDataSetValues(lua_State*)::$_5>(GameCore::Lua::IGameSummary::lGetDataSetValues(lua_State*)::$_5)>
    0x2cbfbef: mov    rax,QWORD PTR [rsp+0x18]
    0x2cbfbf4: xor    ebx,ebx
    0x2cbfbf6: cmp    rax,QWORD PTR [rsp+0x10]
    0x2cbfbfb: je     2cbfcf3
    0x2cbfc01: mov    rdi,QWORD PTR [rsp+0x10]
    0x2cbfc06: mov    rsi,QWORD PTR [rsp+0x18]
    0x2cbfc0b: call   1ea6dd0 <void ASL::StdLib::Sort::sort<std::__1::__wrap_iter<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> >*> >(std::__1::__wrap_iter<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> >*>, std::__1::__wrap_iter<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> >*>)@plt>
    0x2cbfc10: xor    esi,esi
    0x2cbfc12: xor    edx,edx
    0x2cbfc14: mov    rdi,r13
    0x2cbfc17: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cbfc1c: mov    rdi,r13
    0x2cbfc1f: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cbfc24: mov    r14d,eax
    0x2cbfc27: mov    rbp,QWORD PTR [rsp+0x10]
    0x2cbfc2c: mov    r15,QWORD PTR [rsp+0x18]
    0x2cbfc31: cmp    rbp,r15
    0x2cbfc34: jne    2cbfc4d
    0x2cbfc36: jmp    2cbfcee
    0x2cbfc3b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2cbfc40: add    rbp,0x4
    0x2cbfc44: cmp    rbp,r15
    0x2cbfc47: je     2cbfcee
    0x2cbfc4d: mov    ebx,DWORD PTR [rbp+0x0]
    0x2cbfc50: mov    r12d,DWORD PTR [rbp+0x4]
    0x2cbfc54: add    rbp,0x8
    0x2cbfc58: lea    rdi,[rsp+0x8]
    0x2cbfc5d: mov    rsi,rbp
    0x2cbfc60: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2cbfc65: mov    rdi,r13
    0x2cbfc68: mov    esi,r14d
    0x2cbfc6b: mov    edx,ebx
    0x2cbfc6d: call   1efc9c0 <lua_rawgeti(lua_State*, int, int)@plt>
    0x2cbfc72: mov    esi,0xffffffff
    0x2cbfc77: mov    rdi,r13
    0x2cbfc7a: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cbfc7f: test   eax,eax
    0x2cbfc81: je     2cbfcb6
    0x2cbfc83: mov    esi,0x1
    0x2cbfc88: mov    rdi,r13
    0x2cbfc8b: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cbfc90: xor    esi,esi
    0x2cbfc92: xor    edx,edx
    0x2cbfc94: mov    rdi,r13
    0x2cbfc97: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cbfc9c: mov    esi,0xffffffff
    0x2cbfca1: mov    rdi,r13
    0x2cbfca4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cbfca9: mov    rdi,r13
    0x2cbfcac: mov    esi,r14d
    0x2cbfcaf: mov    edx,ebx
    0x2cbfcb1: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cbfcb6: lea    rdi,[rsp+0x8]
    0x2cbfcbb: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2cbfcc0: cvtss2sd xmm0,xmm0
    0x2cbfcc4: mov    rdi,r13
    0x2cbfcc7: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x2cbfccc: mov    esi,0xfffffffe
    0x2cbfcd1: mov    rdi,r13
    0x2cbfcd4: mov    edx,r12d
    0x2cbfcd7: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cbfcdc: mov    esi,0x1
    0x2cbfce1: mov    rdi,r13
    0x2cbfce4: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cbfce9: jmp    2cbfc40
    0x2cbfcee: mov    ebx,0x1
    0x2cbfcf3: lea    rdi,[rsp+0x10]
    0x2cbfcf8: call   1f49730 <std::__1::__vector_base<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> >, std::__1::allocator<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> > > >::~__vector_base()@plt>
    0x2cbfcfd: mov    eax,ebx
    0x2cbfcff: add    rsp,0x28
    0x2cbfd03: pop    rbx
    0x2cbfd04: pop    r12
    0x2cbfd06: pop    r13
    0x2cbfd08: pop    r14
    0x2cbfd0a: pop    r15
    0x2cbfd0c: pop    rbp
    0x2cbfd0d: ret
    0x2cbfd0e: jmp    2cbfd12
    0x2cbfd10: jmp    2cbfd12
    0x2cbfd12: mov    rbx,rax
    0x2cbfd15: lea    rdi,[rsp+0x10]
    0x2cbfd1a: call   1f49730 <std::__1::__vector_base<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> >, std::__1::allocator<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8u> > > >::~__vector_base()@plt>
    0x2cbfd1f: mov    rdi,rbx
    0x2cbfd22: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cbfbb0";
}
// XP2 pending 0x2cbfe00
int32 GameCore::Lua::IGameSummary::lHasDataSetValues(lua_State * L) {
    /* XP2 assembly
    0x2cbfe00: push   rbx
    0x2cbfe01: sub    rsp,0x10
    0x2cbfe05: mov    rbx,rdi
    0x2cbfe08: mov    esi,0x1
    0x2cbfe0d: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cbfe12: mov    DWORD PTR [rsp+0xc],eax
    0x2cbfe16: mov    BYTE PTR [rsp+0xb],0x0
    0x2cbfe1b: lea    rdi,[rsp+0xb]
    0x2cbfe20: lea    rsi,[rsp+0xc]
    0x2cbfe25: call   2cbffc0 <void GameCore::Lua::ExecuteGameCore<GameCore::Lua::IGameSummary::lHasDataSetValues(lua_State*)::$_6>(GameCore::Lua::IGameSummary::lHasDataSetValues(lua_State*)::$_6)>
    0x2cbfe2a: movzx  esi,BYTE PTR [rsp+0xb]
    0x2cbfe2f: mov    rdi,rbx
    0x2cbfe32: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cbfe37: mov    eax,0x1
    0x2cbfe3c: add    rsp,0x10
    0x2cbfe40: pop    rbx
    0x2cbfe41: ret
    */
    throw "TODO: reconstruct 0x2cbfe00";
}
// XP2 pending 0x2cbfd30
int32 GameCore::Lua::IGameSummary::lGetDataSetValue(lua_State * L) {
    /* XP2 assembly
    0x2cbfd30: push   rbp
    0x2cbfd31: push   r14
    0x2cbfd33: push   rbx
    0x2cbfd34: sub    rsp,0x70
    0x2cbfd38: mov    rbx,rdi
    0x2cbfd3b: mov    r14d,0x1
    0x2cbfd41: mov    esi,0x1
    0x2cbfd46: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cbfd4b: mov    DWORD PTR [rsp+0x44],eax
    0x2cbfd4f: mov    esi,0x2
    0x2cbfd54: mov    rdi,rbx
    0x2cbfd57: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cbfd5c: mov    DWORD PTR [rsp+0x40],eax
    0x2cbfd60: mov    esi,0x3
    0x2cbfd65: mov    rdi,rbx
    0x2cbfd68: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cbfd6d: mov    DWORD PTR [rsp+0x3c],eax
    0x2cbfd71: lea    rbp,[rsp+0x38]
    0x2cbfd76: mov    rdi,rbp
    0x2cbfd79: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x2cbfd7e: mov    BYTE PTR [rsp+0x37],0x0
    0x2cbfd83: lea    rax,[rsp+0x37]
    0x2cbfd88: mov    QWORD PTR [rsp+0x48],rax
    0x2cbfd8d: lea    rax,[rsp+0x44]
    0x2cbfd92: mov    QWORD PTR [rsp+0x50],rax
    0x2cbfd97: lea    rax,[rsp+0x40]
    0x2cbfd9c: mov    QWORD PTR [rsp+0x58],rax
    0x2cbfda1: lea    rax,[rsp+0x3c]
    0x2cbfda6: mov    QWORD PTR [rsp+0x60],rax
    0x2cbfdab: mov    QWORD PTR [rsp+0x68],rbp
    0x2cbfdb0: mov    rax,QWORD PTR [rsp+0x68]
    0x2cbfdb5: mov    QWORD PTR [rsp+0x20],rax
    0x2cbfdba: movups xmm0,XMMWORD PTR [rsp+0x48]
    0x2cbfdbf: movups xmm1,XMMWORD PTR [rsp+0x58]
    0x2cbfdc4: movups XMMWORD PTR [rsp+0x10],xmm1
    0x2cbfdc9: movups XMMWORD PTR [rsp],xmm0
    0x2cbfdcd: call   2cc0030 <void GameCore::Lua::ExecuteGameCore<GameCore::Lua::IGameSummary::lGetDataSetValue(lua_State*)::$_8>(GameCore::Lua::IGameSummary::lGetDataSetValue(lua_State*)::$_8)>
    0x2cbfdd2: cmp    BYTE PTR [rsp+0x37],0x0
    0x2cbfdd7: je     2cbfdf1
    0x2cbfdd9: lea    rdi,[rsp+0x38]
    0x2cbfdde: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2cbfde3: cvtss2sd xmm0,xmm0
    0x2cbfde7: mov    rdi,rbx
    0x2cbfdea: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x2cbfdef: jmp    2cbfdf4
    0x2cbfdf1: xor    r14d,r14d
    0x2cbfdf4: mov    eax,r14d
    0x2cbfdf7: add    rsp,0x70
    0x2cbfdfb: pop    rbx
    0x2cbfdfc: pop    r14
    0x2cbfdfe: pop    rbp
    0x2cbfdff: ret
    */
    throw "TODO: reconstruct 0x2cbfd30";
}
#endif // XP2 scaffold
