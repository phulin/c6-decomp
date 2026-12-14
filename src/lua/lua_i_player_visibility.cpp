
#if 0 // XP2 scaffold
// GameCore::Lua::IPlayerVisibility
// XP2 pending 0x2cde770
void GameCore::Lua::IPlayerVisibility::Register(lua_State * L) {
    /* XP2 assembly
    0x2cde770: mov    rsi,QWORD PTR [rip+0xe35a21]        # 3b14198 <GameCore::Lua::IPlayerVisibility::pRegister(lua_State*)+0xe35a18>
    0x2cde777: xor    edx,edx
    0x2cde779: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x2cde770";
}
// XP2 pending 0x2cde820
void GameCore::Lua::IPlayerVisibility::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2cde820: push   rbp
    0x2cde821: push   rbx
    0x2cde822: push   rax
    0x2cde823: mov    ebp,esi
    0x2cde825: mov    rbx,rdi
    0x2cde828: mov    rsi,QWORD PTR [rip+0xe37c71]        # 3b164a0 <GameCore::Lua::IPlayerVisibility::lIsRevealed(lua_State*)+0xe37ae0>
    0x2cde82f: lea    rcx,[rip+0x2342e7]        # 2f12b1d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units>+0xad>
    0x2cde836: xor    edx,edx
    0x2cde838: xor    r8d,r8d
    0x2cde83b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cde840: lea    rdx,[rip+0x2342d7]        # 2f12b1e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units>+0xae>
    0x2cde847: mov    rdi,rbx
    0x2cde84a: mov    esi,ebp
    0x2cde84c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cde851: mov    rsi,QWORD PTR [rip+0xe40078]        # 3b1e8d0 <GameCore::Lua::IPlayerVisibility::lIsVisible(lua_State*)+0xe3fe80>
    0x2cde858: lea    rcx,[rip+0x2342ca]        # 2f12b29 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units>+0xb9>
    0x2cde85f: xor    edx,edx
    0x2cde861: xor    r8d,r8d
    0x2cde864: mov    rdi,rbx
    0x2cde867: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cde86c: lea    rdx,[rip+0x2342b7]        # 2f12b2a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units>+0xba>
    0x2cde873: mov    rdi,rbx
    0x2cde876: mov    esi,ebp
    0x2cde878: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cde87d: mov    rsi,QWORD PTR [rip+0xe40eb4]        # 3b1f738 <GameCore::Lua::IPlayerVisibility::lGetState(lua_State*)+0xe40c58>
    0x2cde884: lea    rcx,[rip+0x2342b8]        # 2f12b43 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units>+0xd3>
    0x2cde88b: xor    edx,edx
    0x2cde88d: xor    r8d,r8d
    0x2cde890: mov    rdi,rbx
    0x2cde893: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cde898: lea    rdx,[rip+0x2342a5]        # 2f12b44 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units>+0xd4>
    0x2cde89f: mov    rdi,rbx
    0x2cde8a2: mov    esi,ebp
    0x2cde8a4: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cde8a9: mov    rsi,QWORD PTR [rip+0xe3ae70]        # 3b19720 <GameCore::Lua::IPlayerVisibility::lChangeVisibilityCount(lua_State*)+0xe3aba0>
    0x2cde8b0: lea    rcx,[rip+0x2a4115]        # 2f829cc <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0xcc>
    0x2cde8b7: xor    edx,edx
    0x2cde8b9: xor    r8d,r8d
    0x2cde8bc: mov    rdi,rbx
    0x2cde8bf: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cde8c4: lea    rdx,[rip+0x2a4102]        # 2f829cd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0xcd>
    0x2cde8cb: mov    rdi,rbx
    0x2cde8ce: mov    esi,ebp
    0x2cde8d0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cde8d5: mov    rsi,QWORD PTR [rip+0xe424fc]        # 3b20dd8 <GameCore::Lua::IPlayerVisibility::lGetVisibilityCount(lua_State*)+0xe42198>
    0x2cde8dc: lea    rcx,[rip+0x2a4100]        # 2f829e3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0xe3>
    0x2cde8e3: xor    edx,edx
    0x2cde8e5: xor    r8d,r8d
    0x2cde8e8: mov    rdi,rbx
    0x2cde8eb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cde8f0: lea    rdx,[rip+0x2a40ed]        # 2f829e4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0xe4>
    0x2cde8f7: mov    rdi,rbx
    0x2cde8fa: mov    esi,ebp
    0x2cde8fc: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cde901: mov    rsi,QWORD PTR [rip+0xe2a1f0]        # 3b08af8 <GameCore::Lua::IPlayerVisibility::lRevealAllPlots(lua_State*)+0xe29e28>
    0x2cde908: lea    rcx,[rip+0x2a40e8]        # 2f829f7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0xf7>
    0x2cde90f: xor    edx,edx
    0x2cde911: xor    r8d,r8d
    0x2cde914: mov    rdi,rbx
    0x2cde917: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cde91c: lea    rdx,[rip+0x2a40d5]        # 2f829f8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0xf8>
    0x2cde923: mov    rdi,rbx
    0x2cde926: mov    esi,ebp
    0x2cde928: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cde92d: mov    rsi,QWORD PTR [rip+0xe295b4]        # 3b07ee8 <GameCore::Lua::IPlayerVisibility::lAddOutgoingVisibility(lua_State*)+0xe291b8>
    0x2cde934: lea    rcx,[rip+0x2a40cc]        # 2f82a07 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x107>
    0x2cde93b: xor    edx,edx
    0x2cde93d: xor    r8d,r8d
    0x2cde940: mov    rdi,rbx
    0x2cde943: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cde948: lea    rdx,[rip+0x2a40b9]        # 2f82a08 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x108>
    0x2cde94f: mov    rdi,rbx
    0x2cde952: mov    esi,ebp
    0x2cde954: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cde959: mov    rsi,QWORD PTR [rip+0xe3a370]        # 3b18cd0 <GameCore::Lua::IPlayerVisibility::lRemoveOutgoingVisibility(lua_State*)+0xe39f10>
    0x2cde960: lea    rcx,[rip+0x2a40b7]        # 2f82a1e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x11e>
    0x2cde967: xor    edx,edx
    0x2cde969: xor    r8d,r8d
    0x2cde96c: mov    rdi,rbx
    0x2cde96f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cde974: lea    rdx,[rip+0x2a40a4]        # 2f82a1f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x11f>
    0x2cde97b: mov    rdi,rbx
    0x2cde97e: mov    esi,ebp
    0x2cde980: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cde985: mov    rsi,QWORD PTR [rip+0xe3041c]        # 3b0eda8 <GameCore::Lua::IPlayerVisibility::lGetNumRevealedHexes(lua_State*)+0xe2ff58>
    0x2cde98c: lea    rcx,[rip+0x2a40a5]        # 2f82a38 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x138>
    0x2cde993: xor    edx,edx
    0x2cde995: xor    r8d,r8d
    0x2cde998: mov    rdi,rbx
    0x2cde99b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cde9a0: lea    rdx,[rip+0x2a4092]        # 2f82a39 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x139>
    0x2cde9a7: mov    rdi,rbx
    0x2cde9aa: mov    esi,ebp
    0x2cde9ac: add    rsp,0x8
    0x2cde9b0: pop    rbx
    0x2cde9b1: pop    rbp
    0x2cde9b2: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2cde820";
}
// XP2 pending 0x2cdeed0
void GameCore::Lua::IPlayerVisibility::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cdeed0: jmp    1eef560 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cdeed0";
}
// XP2 pending 0x2cdf260
const char * GameCore::Lua::IPlayerVisibility::GetTypeName() {
    /* XP2 assembly
    0x2cdf260: lea    rax,[rip+0x23390c]        # 2f12b73 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units>+0x103>
    0x2cdf267: ret
    */
    throw "TODO: reconstruct 0x2cdf260";
}
// XP2 pending 0x2cde780
int GameCore::Lua::IPlayerVisibility::pRegister(lua_State * L) {
    /* XP2 assembly
    0x2cde780: push   rbp
    0x2cde781: push   rbx
    0x2cde782: push   rax
    0x2cde783: mov    rbx,rdi
    0x2cde786: lea    rsi,[rip+0x2343cf]        # 2f12b5c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units>+0xec>
    0x2cde78d: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2cde792: mov    esi,0xffffffff
    0x2cde797: mov    rdi,rbx
    0x2cde79a: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cde79f: test   eax,eax
    0x2cde7a1: je     2cde7d8
    0x2cde7a3: mov    esi,0x1
    0x2cde7a8: mov    rdi,rbx
    0x2cde7ab: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cde7b0: xor    esi,esi
    0x2cde7b2: xor    edx,edx
    0x2cde7b4: mov    rdi,rbx
    0x2cde7b7: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cde7bc: mov    esi,0xffffffff
    0x2cde7c1: mov    rdi,rbx
    0x2cde7c4: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cde7c9: lea    rsi,[rip+0x23438c]        # 2f12b5c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units>+0xec>
    0x2cde7d0: mov    rdi,rbx
    0x2cde7d3: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2cde7d8: xor    ebp,ebp
    0x2cde7da: nop    WORD PTR [rax+rax*1+0x0]
    0x2cde7e0: mov    edi,ebp
    0x2cde7e2: call   1ea34d0 <GameCore::Lua::IPlayer::GetPlayerReference(GameCore::PlayerTypes)@plt>
    0x2cde7e7: mov    rdi,rbx
    0x2cde7ea: mov    rsi,rax
    0x2cde7ed: call   1f88280 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference>::Push(lua_State*, GameCore::Lua::PlayerReference*)@plt>
    0x2cde7f2: mov    esi,0xfffffffe
    0x2cde7f7: mov    rdi,rbx
    0x2cde7fa: mov    edx,ebp
    0x2cde7fc: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cde801: add    ebp,0x1
    0x2cde804: cmp    ebp,0x40
    0x2cde807: jne    2cde7e0
    0x2cde809: xor    eax,eax
    0x2cde80b: add    rsp,0x8
    0x2cde80f: pop    rbx
    0x2cde810: pop    rbp
    0x2cde811: ret
    */
    throw "TODO: reconstruct 0x2cde780";
}
// XP2 pending 0x2cdea50
int32 GameCore::Lua::IPlayerVisibility::lIsVisible(lua_State * L) {
    /* XP2 assembly
    0x2cdea50: push   rbp
    0x2cdea51: push   r14
    0x2cdea53: push   rbx
    0x2cdea54: sub    rsp,0x10
    0x2cdea58: mov    r14,rdi
    0x2cdea5b: mov    esi,0x1
    0x2cdea60: mov    edx,0x1
    0x2cdea65: call   1fb1950 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdea6a: mov    edi,DWORD PTR [rax]
    0x2cdea6c: call   2cdeee0 <GameCore::Lua::GetVisibilityInstance(GameCore::PlayerTypes)>
    0x2cdea71: mov    rbx,rax
    0x2cdea74: test   rbx,rbx
    0x2cdea77: je     2cdeac8
    0x2cdea79: lea    rsi,[rsp+0x8]
    0x2cdea7e: xor    ebp,ebp
    0x2cdea80: lea    r8,[rsp+0xc]
    0x2cdea85: mov    edx,0x2
    0x2cdea8a: xor    ecx,ecx
    0x2cdea8c: mov    rdi,r14
    0x2cdea8f: call   1e48550 <GameCore::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2cdea94: test   al,al
    0x2cdea96: je     2cdeaca
    0x2cdea98: mov    esi,DWORD PTR [rsp+0x8]
    0x2cdea9c: mov    rdi,rbx
    0x2cdea9f: call   1e70770 <GameCore::Map::Player::Visibility::Instance::IsValid(unsigned int) const@plt>
    0x2cdeaa4: xor    esi,esi
    0x2cdeaa6: test   al,al
    0x2cdeaa8: je     2cdeab9
    0x2cdeaaa: mov    esi,DWORD PTR [rsp+0x8]
    0x2cdeaae: mov    rdi,rbx
    0x2cdeab1: call   1e6db60 <GameCore::Map::Player::Visibility::Instance::IsVisible(unsigned int) const@plt>
    0x2cdeab6: movzx  esi,al
    0x2cdeab9: mov    rdi,r14
    0x2cdeabc: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cdeac1: mov    ebp,0x1
    0x2cdeac6: jmp    2cdeaca
    0x2cdeac8: xor    ebp,ebp
    0x2cdeaca: mov    eax,ebp
    0x2cdeacc: add    rsp,0x10
    0x2cdead0: pop    rbx
    0x2cdead1: pop    r14
    0x2cdead3: pop    rbp
    0x2cdead4: ret
    */
    throw "TODO: reconstruct 0x2cdea50";
}
// XP2 pending 0x2cde9c0
int32 GameCore::Lua::IPlayerVisibility::lIsRevealed(lua_State * L) {
    /* XP2 assembly
    0x2cde9c0: push   rbp
    0x2cde9c1: push   r14
    0x2cde9c3: push   rbx
    0x2cde9c4: sub    rsp,0x10
    0x2cde9c8: mov    r14,rdi
    0x2cde9cb: mov    esi,0x1
    0x2cde9d0: mov    edx,0x1
    0x2cde9d5: call   1fb1950 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference>::GetInstance(lua_State*, int, bool)@plt>
    0x2cde9da: mov    edi,DWORD PTR [rax]
    0x2cde9dc: call   2cdeee0 <GameCore::Lua::GetVisibilityInstance(GameCore::PlayerTypes)>
    0x2cde9e1: mov    rbx,rax
    0x2cde9e4: test   rbx,rbx
    0x2cde9e7: je     2cdea38
    0x2cde9e9: lea    rsi,[rsp+0x8]
    0x2cde9ee: xor    ebp,ebp
    0x2cde9f0: lea    r8,[rsp+0xc]
    0x2cde9f5: mov    edx,0x2
    0x2cde9fa: xor    ecx,ecx
    0x2cde9fc: mov    rdi,r14
    0x2cde9ff: call   1e48550 <GameCore::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2cdea04: test   al,al
    0x2cdea06: je     2cdea3a
    0x2cdea08: mov    esi,DWORD PTR [rsp+0x8]
    0x2cdea0c: mov    rdi,rbx
    0x2cdea0f: call   1e70770 <GameCore::Map::Player::Visibility::Instance::IsValid(unsigned int) const@plt>
    0x2cdea14: xor    esi,esi
    0x2cdea16: test   al,al
    0x2cdea18: je     2cdea29
    0x2cdea1a: mov    esi,DWORD PTR [rsp+0x8]
    0x2cdea1e: mov    rdi,rbx
    0x2cdea21: call   1f29c80 <GameCore::Map::Player::Visibility::Instance::IsRevealed(unsigned int) const@plt>
    0x2cdea26: movzx  esi,al
    0x2cdea29: mov    rdi,r14
    0x2cdea2c: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cdea31: mov    ebp,0x1
    0x2cdea36: jmp    2cdea3a
    0x2cdea38: xor    ebp,ebp
    0x2cdea3a: mov    eax,ebp
    0x2cdea3c: add    rsp,0x10
    0x2cdea40: pop    rbx
    0x2cdea41: pop    r14
    0x2cdea43: pop    rbp
    0x2cdea44: ret
    */
    throw "TODO: reconstruct 0x2cde9c0";
}
// XP2 pending 0x2cdeae0
int32 GameCore::Lua::IPlayerVisibility::lGetState(lua_State * L) {
    /* XP2 assembly
    0x2cdeae0: push   r15
    0x2cdeae2: push   r14
    0x2cdeae4: push   rbx
    0x2cdeae5: sub    rsp,0x10
    0x2cdeae9: mov    rbx,rdi
    0x2cdeaec: mov    esi,0x1
    0x2cdeaf1: mov    edx,0x1
    0x2cdeaf6: call   1fb1950 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdeafb: mov    edi,DWORD PTR [rax]
    0x2cdeafd: call   2cdeee0 <GameCore::Lua::GetVisibilityInstance(GameCore::PlayerTypes)>
    0x2cdeb02: mov    r14,rax
    0x2cdeb05: test   r14,r14
    0x2cdeb08: je     2cdeb63
    0x2cdeb0a: lea    r15,[rsp+0x8]
    0x2cdeb0f: mov    rdi,r15
    0x2cdeb12: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2cdeb17: mov    edx,0x2
    0x2cdeb1c: xor    ecx,ecx
    0x2cdeb1e: xor    r8d,r8d
    0x2cdeb21: mov    rdi,rbx
    0x2cdeb24: mov    rsi,r15
    0x2cdeb27: call   1e51eb0 <GameCore::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2cdeb2c: test   al,al
    0x2cdeb2e: je     2cdeb63
    0x2cdeb30: lea    rdi,[rsp+0x8]
    0x2cdeb35: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2cdeb3a: test   al,al
    0x2cdeb3c: je     2cdeb63
    0x2cdeb3e: lea    rsi,[rsp+0x8]
    0x2cdeb43: mov    rdi,r14
    0x2cdeb46: call   1e75250 <GameCore::Map::Player::Visibility::Instance::IsValid(GameCore::PlotCoord const&) const@plt>
    0x2cdeb4b: test   al,al
    0x2cdeb4d: je     2cdeb63
    0x2cdeb4f: lea    rsi,[rsp+0x8]
    0x2cdeb54: mov    rdi,r14
    0x2cdeb57: call   1e1bc70 <GameCore::Map::Player::Visibility::Instance::GetRevealedState(GameCore::PlotCoord const&) const@plt>
    0x2cdeb5c: mov    rdi,rbx
    0x2cdeb5f: mov    esi,eax
    0x2cdeb61: jmp    2cdeb68
    0x2cdeb63: xor    esi,esi
    0x2cdeb65: mov    rdi,rbx
    0x2cdeb68: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cdeb6d: mov    eax,0x1
    0x2cdeb72: add    rsp,0x10
    0x2cdeb76: pop    rbx
    0x2cdeb77: pop    r14
    0x2cdeb79: pop    r15
    0x2cdeb7b: ret
    */
    throw "TODO: reconstruct 0x2cdeae0";
}
// XP2 pending 0x2cdeb80
int32 GameCore::Lua::IPlayerVisibility::lChangeVisibilityCount(lua_State * L) {
    /* XP2 assembly
    0x2cdeb80: push   rbp
    0x2cdeb81: push   r15
    0x2cdeb83: push   r14
    0x2cdeb85: push   r12
    0x2cdeb87: push   rbx
    0x2cdeb88: sub    rsp,0x10
    0x2cdeb8c: mov    rbx,rdi
    0x2cdeb8f: mov    esi,0x1
    0x2cdeb94: mov    edx,0x1
    0x2cdeb99: call   1fb1950 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdeb9e: mov    edi,DWORD PTR [rax]
    0x2cdeba0: call   2cdeee0 <GameCore::Lua::GetVisibilityInstance(GameCore::PlayerTypes)>
    0x2cdeba5: mov    r14,rax
    0x2cdeba8: test   r14,r14
    0x2cdebab: je     2cdec23
    0x2cdebad: lea    rsi,[rsp+0x4]
    0x2cdebb2: mov    r8,rsp
    0x2cdebb5: mov    edx,0x2
    0x2cdebba: mov    ecx,0x1
    0x2cdebbf: mov    rdi,rbx
    0x2cdebc2: call   1e48550 <GameCore::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2cdebc7: test   al,al
    0x2cdebc9: je     2cdec23
    0x2cdebcb: mov    esi,DWORD PTR [rsp]
    0x2cdebce: mov    rdi,rbx
    0x2cdebd1: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cdebd6: mov    r15d,eax
    0x2cdebd9: call   1e80330 <GameCore::Context::Globals::EditPlayerVisibility()@plt>
    0x2cdebde: mov    r12,rax
    0x2cdebe1: mov    rdi,r14
    0x2cdebe4: call   1e79e80 <GameCore::Map::Player::Visibility::Instance::GetPlayerID() const@plt>
    0x2cdebe9: mov    ebp,eax
    0x2cdebeb: mov    ebx,DWORD PTR [rsp+0x4]
    0x2cdebef: lea    r14,[rsp+0x8]
    0x2cdebf4: mov    rdi,r14
    0x2cdebf7: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x2cdebfc: mov    r8d,0xffffffff
    0x2cdec02: mov    r9d,0x0
    0x2cdec08: mov    rdi,r12
    0x2cdec0b: mov    esi,ebp
    0x2cdec0d: mov    edx,ebx
    0x2cdec0f: mov    ecx,r15d
    0x2cdec12: push   r14
    0x2cdec14: push   0x1
    0x2cdec16: push   0xffffffffffffffff
    0x2cdec18: push   0x0
    0x2cdec1a: call   1eb4310 <GameCore::Map::Player::Visibility::Manager::ChangeVisibilityCount(GameCore::PlayerTypes, int, int, GameCore::HiddenVisibilityTypes, bool, bool, int, int, GameCore::Player::ComponentID)@plt>
    0x2cdec1f: add    rsp,0x20
    0x2cdec23: xor    eax,eax
    0x2cdec25: add    rsp,0x10
    0x2cdec29: pop    rbx
    0x2cdec2a: pop    r12
    0x2cdec2c: pop    r14
    0x2cdec2e: pop    r15
    0x2cdec30: pop    rbp
    0x2cdec31: ret
    */
    throw "TODO: reconstruct 0x2cdeb80";
}
// XP2 pending 0x2cdec40
int32 GameCore::Lua::IPlayerVisibility::lGetVisibilityCount(lua_State * L) {
    /* XP2 assembly
    0x2cdec40: push   rbp
    0x2cdec41: push   r14
    0x2cdec43: push   rbx
    0x2cdec44: sub    rsp,0x10
    0x2cdec48: mov    r14,rdi
    0x2cdec4b: mov    esi,0x1
    0x2cdec50: mov    edx,0x1
    0x2cdec55: call   1fb1950 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdec5a: mov    edi,DWORD PTR [rax]
    0x2cdec5c: call   2cdeee0 <GameCore::Lua::GetVisibilityInstance(GameCore::PlayerTypes)>
    0x2cdec61: mov    rbx,rax
    0x2cdec64: test   rbx,rbx
    0x2cdec67: je     2cdecb8
    0x2cdec69: lea    rsi,[rsp+0x8]
    0x2cdec6e: xor    ebp,ebp
    0x2cdec70: lea    r8,[rsp+0xc]
    0x2cdec75: mov    edx,0x2
    0x2cdec7a: xor    ecx,ecx
    0x2cdec7c: mov    rdi,r14
    0x2cdec7f: call   1e48550 <GameCore::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2cdec84: test   al,al
    0x2cdec86: je     2cdecba
    0x2cdec88: mov    esi,DWORD PTR [rsp+0x8]
    0x2cdec8c: mov    rdi,rbx
    0x2cdec8f: call   1e70770 <GameCore::Map::Player::Visibility::Instance::IsValid(unsigned int) const@plt>
    0x2cdec94: xor    esi,esi
    0x2cdec96: test   al,al
    0x2cdec98: je     2cdeca9
    0x2cdec9a: mov    esi,DWORD PTR [rsp+0x8]
    0x2cdec9e: mov    rdi,rbx
    0x2cdeca1: call   1ec1d60 <GameCore::Map::Player::Visibility::Instance::GetVisibilityCount(unsigned int) const@plt>
    0x2cdeca6: movsx  esi,ax
    0x2cdeca9: mov    rdi,r14
    0x2cdecac: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cdecb1: mov    ebp,0x1
    0x2cdecb6: jmp    2cdecba
    0x2cdecb8: xor    ebp,ebp
    0x2cdecba: mov    eax,ebp
    0x2cdecbc: add    rsp,0x10
    0x2cdecc0: pop    rbx
    0x2cdecc1: pop    r14
    0x2cdecc3: pop    rbp
    0x2cdecc4: ret
    */
    throw "TODO: reconstruct 0x2cdec40";
}
// XP2 pending 0x2cdecd0
int32 GameCore::Lua::IPlayerVisibility::lRevealAllPlots(lua_State * L) {
    /* XP2 assembly
    0x2cdecd0: push   r14
    0x2cdecd2: push   rbx
    0x2cdecd3: push   rax
    0x2cdecd4: mov    esi,0x1
    0x2cdecd9: mov    edx,0x1
    0x2cdecde: call   1fb1950 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdece3: mov    edi,DWORD PTR [rax]
    0x2cdece5: call   2cdeee0 <GameCore::Lua::GetVisibilityInstance(GameCore::PlayerTypes)>
    0x2cdecea: mov    rbx,rax
    0x2cdeced: test   rbx,rbx
    0x2cdecf0: je     2cded19
    0x2cdecf2: mov    rdi,rbx
    0x2cdecf5: call   1e79e80 <GameCore::Map::Player::Visibility::Instance::GetPlayerID() const@plt>
    0x2cdecfa: cmp    eax,0xffffffff
    0x2cdecfd: je     2cded19
    0x2cdecff: call   1e80330 <GameCore::Context::Globals::EditPlayerVisibility()@plt>
    0x2cded04: mov    r14,rax
    0x2cded07: mov    rdi,rbx
    0x2cded0a: call   1e79e80 <GameCore::Map::Player::Visibility::Instance::GetPlayerID() const@plt>
    0x2cded0f: mov    rdi,r14
    0x2cded12: mov    esi,eax
    0x2cded14: call   1ef8dc0 <GameCore::Map::Player::Visibility::Manager::RevealAllPlots(GameCore::PlayerTypes)@plt>
    0x2cded19: xor    eax,eax
    0x2cded1b: add    rsp,0x8
    0x2cded1f: pop    rbx
    0x2cded20: pop    r14
    0x2cded22: ret
    */
    throw "TODO: reconstruct 0x2cdecd0";
}
// XP2 pending 0x2cded30
int32 GameCore::Lua::IPlayerVisibility::lAddOutgoingVisibility(lua_State * L) {
    /* XP2 assembly
    0x2cded30: push   rbp
    0x2cded31: push   r15
    0x2cded33: push   r14
    0x2cded35: push   rbx
    0x2cded36: push   rax
    0x2cded37: mov    r14,rdi
    0x2cded3a: mov    esi,0x1
    0x2cded3f: mov    edx,0x1
    0x2cded44: call   1fb1950 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference>::GetInstance(lua_State*, int, bool)@plt>
    0x2cded49: mov    edi,DWORD PTR [rax]
    0x2cded4b: call   2cdeee0 <GameCore::Lua::GetVisibilityInstance(GameCore::PlayerTypes)>
    0x2cded50: mov    rbx,rax
    0x2cded53: xor    ebp,ebp
    0x2cded55: test   rbx,rbx
    0x2cded58: je     2cded9d
    0x2cded5a: mov    rdi,rbx
    0x2cded5d: call   1e79e80 <GameCore::Map::Player::Visibility::Instance::GetPlayerID() const@plt>
    0x2cded62: cmp    eax,0xffffffff
    0x2cded65: je     2cded9d
    0x2cded67: mov    esi,0x2
    0x2cded6c: mov    rdi,r14
    0x2cded6f: call   1f2a750 <GameCore::Lua::Utility::GetPlayerID(lua_State*, int)@plt>
    0x2cded74: mov    r15d,eax
    0x2cded77: cmp    r15d,0xffffffff
    0x2cded7b: je     2cded9d
    0x2cded7d: call   1e80330 <GameCore::Context::Globals::EditPlayerVisibility()@plt>
    0x2cded82: mov    rbp,rax
    0x2cded85: mov    rdi,rbx
    0x2cded88: call   1e79e80 <GameCore::Map::Player::Visibility::Instance::GetPlayerID() const@plt>
    0x2cded8d: mov    rdi,rbp
    0x2cded90: mov    esi,eax
    0x2cded92: mov    edx,r15d
    0x2cded95: call   1f455a0 <GameCore::Map::Player::Visibility::Manager::AddOutgoingVisibility(GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    0x2cded9a: movzx  ebp,al
    0x2cded9d: mov    rdi,r14
    0x2cdeda0: mov    esi,ebp
    0x2cdeda2: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cdeda7: mov    eax,0x1
    0x2cdedac: add    rsp,0x8
    0x2cdedb0: pop    rbx
    0x2cdedb1: pop    r14
    0x2cdedb3: pop    r15
    0x2cdedb5: pop    rbp
    0x2cdedb6: ret
    */
    throw "TODO: reconstruct 0x2cded30";
}
// XP2 pending 0x2cdedc0
int32 GameCore::Lua::IPlayerVisibility::lRemoveOutgoingVisibility(lua_State * L) {
    /* XP2 assembly
    0x2cdedc0: push   rbp
    0x2cdedc1: push   r15
    0x2cdedc3: push   r14
    0x2cdedc5: push   rbx
    0x2cdedc6: push   rax
    0x2cdedc7: mov    r14,rdi
    0x2cdedca: mov    esi,0x1
    0x2cdedcf: mov    edx,0x1
    0x2cdedd4: call   1fb1950 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdedd9: mov    edi,DWORD PTR [rax]
    0x2cdeddb: call   2cdeee0 <GameCore::Lua::GetVisibilityInstance(GameCore::PlayerTypes)>
    0x2cdede0: mov    rbx,rax
    0x2cdede3: xor    ebp,ebp
    0x2cdede5: test   rbx,rbx
    0x2cdede8: je     2cdee2d
    0x2cdedea: mov    rdi,rbx
    0x2cdeded: call   1e79e80 <GameCore::Map::Player::Visibility::Instance::GetPlayerID() const@plt>
    0x2cdedf2: cmp    eax,0xffffffff
    0x2cdedf5: je     2cdee2d
    0x2cdedf7: mov    esi,0x2
    0x2cdedfc: mov    rdi,r14
    0x2cdedff: call   1f2a750 <GameCore::Lua::Utility::GetPlayerID(lua_State*, int)@plt>
    0x2cdee04: mov    r15d,eax
    0x2cdee07: cmp    r15d,0xffffffff
    0x2cdee0b: je     2cdee2d
    0x2cdee0d: call   1e80330 <GameCore::Context::Globals::EditPlayerVisibility()@plt>
    0x2cdee12: mov    rbp,rax
    0x2cdee15: mov    rdi,rbx
    0x2cdee18: call   1e79e80 <GameCore::Map::Player::Visibility::Instance::GetPlayerID() const@plt>
    0x2cdee1d: mov    rdi,rbp
    0x2cdee20: mov    esi,eax
    0x2cdee22: mov    edx,r15d
    0x2cdee25: call   1e99c50 <GameCore::Map::Player::Visibility::Manager::RemoveOutgoingVisibility(GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    0x2cdee2a: movzx  ebp,al
    0x2cdee2d: mov    rdi,r14
    0x2cdee30: mov    esi,ebp
    0x2cdee32: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cdee37: mov    eax,0x1
    0x2cdee3c: add    rsp,0x8
    0x2cdee40: pop    rbx
    0x2cdee41: pop    r14
    0x2cdee43: pop    r15
    0x2cdee45: pop    rbp
    0x2cdee46: ret
    */
    throw "TODO: reconstruct 0x2cdedc0";
}
// XP2 pending 0x2cdee50
int32 GameCore::Lua::IPlayerVisibility::lGetNumRevealedHexes(lua_State * L) {
    /* XP2 assembly
    0x2cdee50: push   r15
    0x2cdee52: push   r14
    0x2cdee54: push   rbx
    0x2cdee55: mov    r14,rdi
    0x2cdee58: mov    esi,0x1
    0x2cdee5d: mov    edx,0x1
    0x2cdee62: call   1fb1950 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdee67: mov    edi,DWORD PTR [rax]
    0x2cdee69: call   2cdeee0 <GameCore::Lua::GetVisibilityInstance(GameCore::PlayerTypes)>
    0x2cdee6e: mov    rbx,rax
    0x2cdee71: xorps  xmm0,xmm0
    0x2cdee74: test   rbx,rbx
    0x2cdee77: je     2cdeeb5
    0x2cdee79: mov    rdi,rbx
    0x2cdee7c: call   1e79e80 <GameCore::Map::Player::Visibility::Instance::GetPlayerID() const@plt>
    0x2cdee81: xorps  xmm0,xmm0
    0x2cdee84: cmp    eax,0xffffffff
    0x2cdee87: je     2cdeeb5
    0x2cdee89: call   1e80330 <GameCore::Context::Globals::EditPlayerVisibility()@plt>
    0x2cdee8e: mov    r15,rax
    0x2cdee91: mov    rdi,rbx
    0x2cdee94: call   1e79e80 <GameCore::Map::Player::Visibility::Instance::GetPlayerID() const@plt>
    0x2cdee99: mov    rdi,r15
    0x2cdee9c: mov    esi,eax
    0x2cdee9e: call   1e2dad0 <GameCore::Map::Player::Visibility::Manager::EditVisibility(GameCore::PlayerTypes)@plt>
    0x2cdeea3: mov    rdi,rax
    0x2cdeea6: call   1eb94d0 <GameCore::Map::Player::Visibility::Instance::GetNumRevealedHexes()@plt>
    0x2cdeeab: mov    eax,eax
    0x2cdeead: xorps  xmm0,xmm0
    0x2cdeeb0: cvtsi2sd xmm0,rax
    0x2cdeeb5: mov    rdi,r14
    0x2cdeeb8: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x2cdeebd: mov    eax,0x1
    0x2cdeec2: pop    rbx
    0x2cdeec3: pop    r14
    0x2cdeec5: pop    r15
    0x2cdeec7: ret
    */
    throw "TODO: reconstruct 0x2cdee50";
}
#endif // XP2 scaffold
