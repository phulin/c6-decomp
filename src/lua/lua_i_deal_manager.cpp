
#if 0 // XP2 scaffold
// GameCore::Lua::IDealManager
// XP2 pending 0x2ce9950
const char * GameCore::Lua::IDealManager::GetInstanceName() {
    /* XP2 assembly
    0x2ce9950: lea    rax,[rip+0x222be7]        # 2f0c53e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityTrade, GameCore::Cache::City::Trade>+0x15e>
    0x2ce9957: ret
    */
    throw "TODO: reconstruct 0x2ce9950";
}
// XP2 pending 0x2cab010
GameCore::Diplomacy::Deal::Manager * GameCore::Lua::IDealManager::GetInstance(lua_State *, int) {
    /* XP2 assembly
    0x2cab010: xor    eax,eax
    0x2cab012: ret
    */
    throw "TODO: reconstruct 0x2cab010";
}
// XP2 pending 0x2cab020
void GameCore::Lua::IDealManager::RegisterMembers(lua_State * L) {
    /* XP2 assembly
    0x2cab020: push   rbx
    0x2cab021: mov    rbx,rdi
    0x2cab024: mov    rsi,QWORD PTR [rip+0xe6631d]        # 3b11348 <GameCore::Lua::IDealManager::lGetWorkingDeal(lua_State*)+0xe66258>
    0x2cab02b: lea    rdx,[rip+0x261452]        # 2f0c484 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityTrade, GameCore::Cache::City::Trade>+0xa4>
    0x2cab032: call   1edab80 <GameCore::Lua::StaticInstance<GameCore::Lua::IDealManager, GameCore::Diplomacy::Deal::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cab037: mov    rsi,QWORD PTR [rip+0xe64982]        # 3b0f9c0 <GameCore::Lua::IDealManager::lSendWorkingDeal(lua_State*)+0xe64840>
    0x2cab03e: lea    rdx,[rip+0x261491]        # 2f0c4d6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityTrade, GameCore::Cache::City::Trade>+0xf6>
    0x2cab045: mov    rdi,rbx
    0x2cab048: call   1edab80 <GameCore::Lua::StaticInstance<GameCore::Lua::IDealManager, GameCore::Diplomacy::Deal::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cab04d: mov    rsi,QWORD PTR [rip+0xe6e87c]        # 3b198d0 <GameCore::Lua::IDealManager::lClearWorkingDeal(lua_State*)+0xe6e6c0>
    0x2cab054: lea    rdx,[rip+0x261448]        # 2f0c4a3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityTrade, GameCore::Cache::City::Trade>+0xc3>
    0x2cab05b: mov    rdi,rbx
    0x2cab05e: call   1edab80 <GameCore::Lua::StaticInstance<GameCore::Lua::IDealManager, GameCore::Diplomacy::Deal::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cab063: mov    rsi,QWORD PTR [rip+0xe5bd36]        # 3b06da0 <GameCore::Lua::IDealManager::lEnactWorkingDeal(lua_State*)+0xe5bb20>
    0x2cab06a: lea    rdx,[rip+0x2d0bf9]        # 2f7bc6a <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x3fa>
    0x2cab071: mov    rdi,rbx
    0x2cab074: call   1edab80 <GameCore::Lua::StaticInstance<GameCore::Lua::IDealManager, GameCore::Diplomacy::Deal::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cab079: mov    rsi,QWORD PTR [rip+0xe72840]        # 3b1d8c0 <GameCore::Lua::IDealManager::lAreWorkingDealsEqual(lua_State*)+0xe725d0>
    0x2cab080: lea    rdx,[rip+0x26146e]        # 2f0c4f5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityTrade, GameCore::Cache::City::Trade>+0x115>
    0x2cab087: mov    rdi,rbx
    0x2cab08a: call   1edab80 <GameCore::Lua::StaticInstance<GameCore::Lua::IDealManager, GameCore::Diplomacy::Deal::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cab08f: mov    rsi,QWORD PTR [rip+0xe5d452]        # 3b084e8 <GameCore::Lua::IDealManager::lCopyIncomingToOutgoingWorkingDeal(lua_State*)+0xe5d188>
    0x2cab096: lea    rdx,[rip+0x261417]        # 2f0c4b4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityTrade, GameCore::Cache::City::Trade>+0xd4>
    0x2cab09d: mov    rdi,rbx
    0x2cab0a0: call   1edab80 <GameCore::Lua::StaticInstance<GameCore::Lua::IDealManager, GameCore::Diplomacy::Deal::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cab0a5: mov    rsi,QWORD PTR [rip+0xe612bc]        # 3b0c368 <GameCore::Lua::IDealManager::lHasPendingDeal(lua_State*)+0xe60fa8>
    0x2cab0ac: lea    rdx,[rip+0x261433]        # 2f0c4e6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityTrade, GameCore::Cache::City::Trade>+0x106>
    0x2cab0b3: mov    rdi,rbx
    0x2cab0b6: call   1edab80 <GameCore::Lua::StaticInstance<GameCore::Lua::IDealManager, GameCore::Diplomacy::Deal::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cab0bb: mov    rsi,QWORD PTR [rip+0xe66ea6]        # 3b11f68 <GameCore::Lua::IDealManager::lGetPossibleDealItems(lua_State*)+0xe66b48>
    0x2cab0c2: lea    rdx,[rip+0x261441]        # 2f0c50a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityTrade, GameCore::Cache::City::Trade>+0x12a>
    0x2cab0c9: mov    rdi,rbx
    0x2cab0cc: call   1edab80 <GameCore::Lua::StaticInstance<GameCore::Lua::IDealManager, GameCore::Diplomacy::Deal::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cab0d1: mov    rsi,QWORD PTR [rip+0xe67ce0]        # 3b12db8 <GameCore::Lua::IDealManager::lGetPlayerDeals(lua_State*)+0xe67788>
    0x2cab0d8: lea    rdx,[rip+0x261450]        # 2f0c52f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityTrade, GameCore::Cache::City::Trade>+0x14f>
    0x2cab0df: mov    rdi,rbx
    0x2cab0e2: pop    rbx
    0x2cab0e3: jmp    1edab80 <GameCore::Lua::StaticInstance<GameCore::Lua::IDealManager, GameCore::Diplomacy::Deal::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    */
    throw "TODO: reconstruct 0x2cab020";
}
// XP2 pending 0x2cab0f0
int32 GameCore::Lua::IDealManager::lGetWorkingDeal(lua_State * L) {
    /* XP2 assembly
    0x2cab0f0: push   rbp
    0x2cab0f1: push   r15
    0x2cab0f3: push   r14
    0x2cab0f5: push   r12
    0x2cab0f7: push   rbx
    0x2cab0f8: mov    rbx,rdi
    0x2cab0fb: mov    esi,0x1
    0x2cab100: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cab105: mov    r14d,eax
    0x2cab108: mov    esi,0x2
    0x2cab10d: mov    rdi,rbx
    0x2cab110: call   1ea38a0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*, int)@plt>
    0x2cab115: mov    rbp,rax
    0x2cab118: mov    esi,0x3
    0x2cab11d: mov    rdi,rbx
    0x2cab120: call   1ea38a0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*, int)@plt>
    0x2cab125: mov    r12,rax
    0x2cab128: xor    r15d,r15d
    0x2cab12b: test   rbp,rbp
    0x2cab12e: je     2cab169
    0x2cab130: test   r12,r12
    0x2cab133: je     2cab169
    0x2cab135: mov    rdi,rbp
    0x2cab138: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2cab13d: mov    ebp,eax
    0x2cab13f: mov    rdi,r12
    0x2cab142: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2cab147: mov    edi,r14d
    0x2cab14a: mov    esi,ebp
    0x2cab14c: mov    edx,eax
    0x2cab14e: call   1f3a520 <GameCore::Diplomacy::Deal::Manager::GetWorkingDeal(GameCore::Diplomacy::Deal::Direction, GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    0x2cab153: test   rax,rax
    0x2cab156: je     2cab169
    0x2cab158: mov    rdi,rbx
    0x2cab15b: mov    rsi,rax
    0x2cab15e: call   1e68820 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance>::Push(lua_State*, GameCore::Diplomacy::Deal::Instance*)@plt>
    0x2cab163: mov    r15d,0x1
    0x2cab169: mov    eax,r15d
    0x2cab16c: pop    rbx
    0x2cab16d: pop    r12
    0x2cab16f: pop    r14
    0x2cab171: pop    r15
    0x2cab173: pop    rbp
    0x2cab174: ret
    */
    throw "TODO: reconstruct 0x2cab0f0";
}
// XP2 pending 0x2cab420
int32 GameCore::Lua::IDealManager::lGetPossibleDealItems(lua_State * L) {
    /* XP2 assembly
    0x2cab420: push   rbp
    0x2cab421: push   r15
    0x2cab423: push   r14
    0x2cab425: push   r13
    0x2cab427: push   r12
    0x2cab429: push   rbx
    0x2cab42a: sub    rsp,0x38
    0x2cab42e: mov    r14,rdi
    0x2cab431: lea    rdi,[rsp+0x18]
    0x2cab436: call   1ea9d00 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::vector()@plt>
    0x2cab43b: mov    esi,0x1
    0x2cab440: mov    rdi,r14
    0x2cab443: call   1ea38a0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*, int)@plt>
    0x2cab448: mov    QWORD PTR [rsp+0x8],rax
    0x2cab44d: mov    esi,0x2
    0x2cab452: mov    rdi,r14
    0x2cab455: call   1ea38a0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*, int)@plt>
    0x2cab45a: mov    r12,rax
    0x2cab45d: mov    esi,0x3
    0x2cab462: mov    rdi,r14
    0x2cab465: call   1f08b80 <GameCore::Lua::IDealItem::GetItemType(lua_State*, int)@plt>
    0x2cab46a: mov    DWORD PTR [rsp+0x14],eax
    0x2cab46e: xor    r13d,r13d
    0x2cab471: mov    ebx,0x1
    0x2cab476: mov    ebp,0x4
    0x2cab47b: xor    r15d,r15d
    0x2cab47e: xchg   ax,ax
    0x2cab480: mov    rdi,r14
    0x2cab483: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cab488: cmp    eax,ebp
    0x2cab48a: jl     2cab4dd
    0x2cab48c: mov    rdi,r14
    0x2cab48f: mov    esi,ebp
    0x2cab491: call   1f84f20 <lua_istable(lua_State*, int)@plt>
    0x2cab496: test   eax,eax
    0x2cab498: je     2cab4b0
    0x2cab49a: xor    edx,edx
    0x2cab49c: mov    rdi,r14
    0x2cab49f: mov    esi,ebp
    0x2cab4a1: call   1f2efa0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cab4a6: mov    r15,rax
    0x2cab4a9: jmp    2cab4d0
    0x2cab4ab: nop    DWORD PTR [rax+rax*1+0x0]
    0x2cab4b0: mov    rdi,r14
    0x2cab4b3: mov    esi,ebp
    0x2cab4b5: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cab4ba: test   eax,eax
    0x2cab4bc: jne    2cab4d0
    0x2cab4be: mov    rdi,r14
    0x2cab4c1: mov    esi,ebp
    0x2cab4c3: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cab4c8: mov    r13d,eax
    0x2cab4cb: nop    DWORD PTR [rax+rax*1+0x0]
    0x2cab4d0: add    ebp,0x1
    0x2cab4d3: cmp    ebx,0x2
    0x2cab4d6: mov    ebx,0x2
    0x2cab4db: jb     2cab480
    0x2cab4dd: xor    ebx,ebx
    0x2cab4df: cmp    QWORD PTR [rsp+0x8],0x0
    0x2cab4e5: je     2cab5f2
    0x2cab4eb: mov    rbp,r12
    0x2cab4ee: test   rbp,rbp
    0x2cab4f1: je     2cab5f2
    0x2cab4f7: mov    rdi,QWORD PTR [rsp+0x8]
    0x2cab4fc: call   1f5f8e0 <GameCore::Player::Instance::IsAI() const@plt>
    0x2cab501: mov    ebx,eax
    0x2cab503: mov    rdi,rbp
    0x2cab506: call   1f5f8e0 <GameCore::Player::Instance::IsAI() const@plt>
    0x2cab50b: xor    bl,al
    0x2cab50d: mov    r12d,0xffffffff
    0x2cab513: cmp    bl,0x1
    0x2cab516: jne    2cab540
    0x2cab518: mov    rdi,QWORD PTR [rsp+0x8]
    0x2cab51d: call   1f5f8e0 <GameCore::Player::Instance::IsAI() const@plt>
    0x2cab522: test   al,al
    0x2cab524: je     2cab535
    0x2cab526: mov    rdi,QWORD PTR [rsp+0x8]
    0x2cab52b: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2cab530: mov    r12d,eax
    0x2cab533: jmp    2cab540
    0x2cab535: mov    rdi,rbp
    0x2cab538: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2cab53d: mov    r12d,eax
    0x2cab540: mov    rdi,QWORD PTR [rsp+0x8]
    0x2cab545: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2cab54a: mov    ebx,eax
    0x2cab54c: mov    rdi,rbp
    0x2cab54f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2cab554: lea    r9,[rsp+0x18]
    0x2cab559: mov    rdi,r15
    0x2cab55c: mov    esi,ebx
    0x2cab55e: mov    edx,eax
    0x2cab560: mov    ecx,DWORD PTR [rsp+0x14]
    0x2cab564: mov    r8d,r13d
    0x2cab567: call   1e93470 <GameCore::Diplomacy::Deal::Manager::GetPossibleDealItems(GameCore::Diplomacy::Deal::Instance const*, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Types, unsigned int, eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>&)@plt>
    0x2cab56c: lea    rdi,[rsp+0x18]
    0x2cab571: call   1ec0aa0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::size() const@plt>
    0x2cab576: xor    edx,edx
    0x2cab578: mov    rdi,r14
    0x2cab57b: mov    esi,eax
    0x2cab57d: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cab582: lea    rbx,[rsp+0x18]
    0x2cab587: mov    rdi,rbx
    0x2cab58a: call   1e8bc90 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::begin()@plt>
    0x2cab58f: mov    rbp,rax
    0x2cab592: mov    rdi,rbx
    0x2cab595: call   1ed13a0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::end()@plt>
    0x2cab59a: mov    r15,rax
    0x2cab59d: mov    ebx,0x1
    0x2cab5a2: cmp    rbp,r15
    0x2cab5a5: je     2cab5f2
    0x2cab5a7: nop    WORD PTR [rax+rax*1+0x0]
    0x2cab5b0: xor    esi,esi
    0x2cab5b2: mov    edx,0x4
    0x2cab5b7: mov    rdi,r14
    0x2cab5ba: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cab5bf: mov    rdi,QWORD PTR [rbp+0x0]
    0x2cab5c3: mov    rax,QWORD PTR [rdi]
    0x2cab5c6: mov    rsi,r14
    0x2cab5c9: mov    edx,r12d
    0x2cab5cc: call   QWORD PTR [rax+0x158]
    0x2cab5d2: mov    esi,0xfffffffe
    0x2cab5d7: mov    rdi,r14
    0x2cab5da: mov    edx,ebx
    0x2cab5dc: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cab5e1: add    ebx,0x1
    0x2cab5e4: add    rbp,0x8
    0x2cab5e8: cmp    r15,rbp
    0x2cab5eb: jne    2cab5b0
    0x2cab5ed: mov    ebx,0x1
    0x2cab5f2: lea    rdi,[rsp+0x18]
    0x2cab5f7: call   1f1abf0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::~vector()@plt>
    0x2cab5fc: mov    eax,ebx
    0x2cab5fe: add    rsp,0x38
    0x2cab602: pop    rbx
    0x2cab603: pop    r12
    0x2cab605: pop    r13
    0x2cab607: pop    r14
    0x2cab609: pop    r15
    0x2cab60b: pop    rbp
    0x2cab60c: ret
    0x2cab60d: jmp    2cab617
    0x2cab60f: jmp    2cab617
    0x2cab611: jmp    2cab617
    0x2cab613: jmp    2cab617
    0x2cab615: jmp    2cab617
    0x2cab617: mov    rbx,rax
    0x2cab61a: lea    rdi,[rsp+0x18]
    0x2cab61f: call   1f1abf0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::~vector()@plt>
    0x2cab624: mov    rdi,rbx
    0x2cab627: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cab420";
}
// XP2 pending 0x2cab180
int32 GameCore::Lua::IDealManager::lSendWorkingDeal(lua_State * L) {
    /* XP2 assembly
    0x2cab180: push   rbp
    0x2cab181: push   r15
    0x2cab183: push   r14
    0x2cab185: push   rbx
    0x2cab186: push   rax
    0x2cab187: mov    rbx,rdi
    0x2cab18a: mov    esi,0x1
    0x2cab18f: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cab194: mov    r14d,eax
    0x2cab197: mov    esi,0x2
    0x2cab19c: mov    rdi,rbx
    0x2cab19f: call   1ea38a0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*, int)@plt>
    0x2cab1a4: mov    rbp,rax
    0x2cab1a7: mov    esi,0x3
    0x2cab1ac: mov    rdi,rbx
    0x2cab1af: call   1ea38a0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*, int)@plt>
    0x2cab1b4: mov    r15,rax
    0x2cab1b7: test   rbp,rbp
    0x2cab1ba: je     2cab1eb
    0x2cab1bc: test   r15,r15
    0x2cab1bf: je     2cab1eb
    0x2cab1c1: mov    rdi,rbp
    0x2cab1c4: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2cab1c9: mov    ebp,eax
    0x2cab1cb: mov    rdi,r15
    0x2cab1ce: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2cab1d3: xor    ecx,ecx
    0x2cab1d5: xor    r8d,r8d
    0x2cab1d8: mov    edi,r14d
    0x2cab1db: mov    esi,ebp
    0x2cab1dd: mov    edx,eax
    0x2cab1df: call   1f87c10 <GameCore::Diplomacy::Deal::Manager::SendWorkingDeal(GameCore::Diplomacy::Deal::ProposalAction, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::ProposalAction, Data::TypedVariantMap*)@plt>
    0x2cab1e4: mov    rdi,rbx
    0x2cab1e7: mov    esi,eax
    0x2cab1e9: jmp    2cab1f0
    0x2cab1eb: xor    esi,esi
    0x2cab1ed: mov    rdi,rbx
    0x2cab1f0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cab1f5: mov    eax,0x1
    0x2cab1fa: add    rsp,0x8
    0x2cab1fe: pop    rbx
    0x2cab1ff: pop    r14
    0x2cab201: pop    r15
    0x2cab203: pop    rbp
    0x2cab204: ret
    */
    throw "TODO: reconstruct 0x2cab180";
}
// XP2 pending 0x2cab360
int32 GameCore::Lua::IDealManager::lCopyIncomingToOutgoingWorkingDeal(lua_State * L) {
    /* XP2 assembly
    0x2cab360: push   r15
    0x2cab362: push   r14
    0x2cab364: push   rbx
    0x2cab365: mov    rbx,rdi
    0x2cab368: mov    esi,0x1
    0x2cab36d: call   1ea38a0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*, int)@plt>
    0x2cab372: mov    r15,rax
    0x2cab375: mov    esi,0x2
    0x2cab37a: mov    rdi,rbx
    0x2cab37d: call   1ea38a0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*, int)@plt>
    0x2cab382: mov    r14,rax
    0x2cab385: test   r15,r15
    0x2cab388: je     2cab3aa
    0x2cab38a: test   r14,r14
    0x2cab38d: je     2cab3aa
    0x2cab38f: mov    rdi,r15
    0x2cab392: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2cab397: mov    ebx,eax
    0x2cab399: mov    rdi,r14
    0x2cab39c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2cab3a1: mov    edi,ebx
    0x2cab3a3: mov    esi,eax
    0x2cab3a5: call   1e4f2e0 <GameCore::Diplomacy::Deal::Manager::CopyIncomingToOutgoingWorkingDeal(GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    0x2cab3aa: xor    eax,eax
    0x2cab3ac: pop    rbx
    0x2cab3ad: pop    r14
    0x2cab3af: pop    r15
    0x2cab3b1: ret
    */
    throw "TODO: reconstruct 0x2cab360";
}
// XP2 pending 0x2cab210
int32 GameCore::Lua::IDealManager::lClearWorkingDeal(lua_State * L) {
    /* XP2 assembly
    0x2cab210: push   rbp
    0x2cab211: push   r14
    0x2cab213: push   rbx
    0x2cab214: mov    rbp,rdi
    0x2cab217: mov    esi,0x1
    0x2cab21c: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cab221: mov    r14d,eax
    0x2cab224: mov    esi,0x2
    0x2cab229: mov    rdi,rbp
    0x2cab22c: call   1ea38a0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*, int)@plt>
    0x2cab231: mov    rbx,rax
    0x2cab234: mov    esi,0x3
    0x2cab239: mov    rdi,rbp
    0x2cab23c: call   1ea38a0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*, int)@plt>
    0x2cab241: mov    rbp,rax
    0x2cab244: test   rbx,rbx
    0x2cab247: je     2cab279
    0x2cab249: test   rbp,rbp
    0x2cab24c: je     2cab279
    0x2cab24e: mov    rdi,rbx
    0x2cab251: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2cab256: mov    ebx,eax
    0x2cab258: mov    rdi,rbp
    0x2cab25b: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2cab260: mov    edi,r14d
    0x2cab263: mov    esi,ebx
    0x2cab265: mov    edx,eax
    0x2cab267: call   1f3a520 <GameCore::Diplomacy::Deal::Manager::GetWorkingDeal(GameCore::Diplomacy::Deal::Direction, GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    0x2cab26c: test   rax,rax
    0x2cab26f: je     2cab279
    0x2cab271: mov    rdi,rax
    0x2cab274: call   1e57eb0 <GameCore::Diplomacy::Deal::Instance::ClearItems()@plt>
    0x2cab279: xor    eax,eax
    0x2cab27b: pop    rbx
    0x2cab27c: pop    r14
    0x2cab27e: pop    rbp
    0x2cab27f: ret
    */
    throw "TODO: reconstruct 0x2cab210";
}
// XP2 pending 0x2cab2f0
int32 GameCore::Lua::IDealManager::lAreWorkingDealsEqual(lua_State * L) {
    /* XP2 assembly
    0x2cab2f0: push   r15
    0x2cab2f2: push   r14
    0x2cab2f4: push   rbx
    0x2cab2f5: mov    r14,rdi
    0x2cab2f8: mov    esi,0x1
    0x2cab2fd: call   1ea38a0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*, int)@plt>
    0x2cab302: mov    rbx,rax
    0x2cab305: mov    esi,0x2
    0x2cab30a: mov    rdi,r14
    0x2cab30d: call   1ea38a0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*, int)@plt>
    0x2cab312: mov    r15,rax
    0x2cab315: test   rbx,rbx
    0x2cab318: je     2cab33f
    0x2cab31a: test   r15,r15
    0x2cab31d: je     2cab33f
    0x2cab31f: mov    rdi,rbx
    0x2cab322: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2cab327: mov    ebx,eax
    0x2cab329: mov    rdi,r15
    0x2cab32c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2cab331: mov    edi,ebx
    0x2cab333: mov    esi,eax
    0x2cab335: call   1eb9280 <GameCore::Diplomacy::Deal::Manager::AreWorkingDealsEqual(GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    0x2cab33a: movzx  esi,al
    0x2cab33d: jmp    2cab341
    0x2cab33f: xor    esi,esi
    0x2cab341: mov    rdi,r14
    0x2cab344: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cab349: mov    eax,0x1
    0x2cab34e: pop    rbx
    0x2cab34f: pop    r14
    0x2cab351: pop    r15
    0x2cab353: ret
    */
    throw "TODO: reconstruct 0x2cab2f0";
}
// XP2 pending 0x2cab3c0
int32 GameCore::Lua::IDealManager::lHasPendingDeal(lua_State * L) {
    /* XP2 assembly
    0x2cab3c0: push   rbp
    0x2cab3c1: push   rbx
    0x2cab3c2: push   rax
    0x2cab3c3: mov    rbx,rdi
    0x2cab3c6: mov    esi,0x1
    0x2cab3cb: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cab3d0: mov    ebp,eax
    0x2cab3d2: mov    rdi,rbx
    0x2cab3d5: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cab3da: mov    esi,0xffffffff
    0x2cab3df: cmp    eax,0x2
    0x2cab3e2: jl     2cab3f3
    0x2cab3e4: mov    esi,0x2
    0x2cab3e9: mov    rdi,rbx
    0x2cab3ec: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cab3f1: mov    esi,eax
    0x2cab3f3: mov    edi,ebp
    0x2cab3f5: call   1f43da0 <GameCore::Diplomacy::Deal::Manager::HasPendingDeal(GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    0x2cab3fa: movzx  esi,al
    0x2cab3fd: mov    rdi,rbx
    0x2cab400: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cab405: mov    eax,0x1
    0x2cab40a: add    rsp,0x8
    0x2cab40e: pop    rbx
    0x2cab40f: pop    rbp
    0x2cab410: ret
    */
    throw "TODO: reconstruct 0x2cab3c0";
}
// XP2 pending 0x2cab630
int32 GameCore::Lua::IDealManager::lGetPlayerDeals(lua_State * L) {
    /* XP2 assembly
    0x2cab630: push   rbp
    0x2cab631: push   r15
    0x2cab633: push   r14
    0x2cab635: push   r13
    0x2cab637: push   r12
    0x2cab639: push   rbx
    0x2cab63a: sub    rsp,0x38
    0x2cab63e: mov    r12,rdi
    0x2cab641: lea    rdi,[rsp+0x18]
    0x2cab646: call   1ea9d00 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::vector()@plt>
    0x2cab64b: mov    esi,0x1
    0x2cab650: mov    rdi,r12
    0x2cab653: call   1ea38a0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*, int)@plt>
    0x2cab658: mov    r14,rax
    0x2cab65b: mov    esi,0x2
    0x2cab660: mov    rdi,r12
    0x2cab663: call   1ea38a0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*, int)@plt>
    0x2cab668: mov    rbp,rax
    0x2cab66b: xor    ebx,ebx
    0x2cab66d: test   r14,r14
    0x2cab670: je     2cab73e
    0x2cab676: test   rbp,rbp
    0x2cab679: je     2cab73e
    0x2cab67f: mov    rdi,r14
    0x2cab682: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2cab687: mov    edi,eax
    0x2cab689: call   1f62d20 <GameCore::Diplomacy::Deal::Manager::GetPlayerDeals(GameCore::PlayerTypes)@plt>
    0x2cab68e: mov    r15,rax
    0x2cab691: mov    rdi,r15
    0x2cab694: call   1eecd20 <eastl::vector<GameCore::Diplomacy::Deal::Instance*, eastl::allocator>::size() const@plt>
    0x2cab699: test   eax,eax
    0x2cab69b: je     2cab73e
    0x2cab6a1: mov    rdi,r15
    0x2cab6a4: call   1eecd20 <eastl::vector<GameCore::Diplomacy::Deal::Instance*, eastl::allocator>::size() const@plt>
    0x2cab6a9: xor    edx,edx
    0x2cab6ab: mov    rdi,r12
    0x2cab6ae: mov    esi,eax
    0x2cab6b0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cab6b5: mov    rdi,r15
    0x2cab6b8: call   1e584a0 <eastl::vector<GameCore::Diplomacy::Deal::Instance*, eastl::allocator>::begin() const@plt>
    0x2cab6bd: mov    rbx,rax
    0x2cab6c0: mov    rdi,r15
    0x2cab6c3: call   1e39ad0 <eastl::vector<GameCore::Diplomacy::Deal::Instance*, eastl::allocator>::end() const@plt>
    0x2cab6c8: mov    QWORD PTR [rsp+0x10],rax
    0x2cab6cd: cmp    rbx,rax
    0x2cab6d0: je     2cab739
    0x2cab6d2: mov    QWORD PTR [rsp+0x8],r14
    0x2cab6d7: mov    DWORD PTR [rsp+0x4],0x1
    0x2cab6df: nop
    0x2cab6e0: mov    r13,QWORD PTR [rbx]
    0x2cab6e3: mov    r14,rbp
    0x2cab6e6: mov    rdi,rbp
    0x2cab6e9: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2cab6ee: mov    r15d,eax
    0x2cab6f1: mov    rdi,QWORD PTR [rsp+0x8]
    0x2cab6f6: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2cab6fb: mov    rdi,r13
    0x2cab6fe: mov    esi,eax
    0x2cab700: call   1f25f40 <GameCore::Diplomacy::Deal::Instance::GetOtherPlayer(GameCore::PlayerTypes) const@plt>
    0x2cab705: cmp    r15d,eax
    0x2cab708: jne    2cab72b
    0x2cab70a: mov    rdi,r12
    0x2cab70d: mov    rsi,r13
    0x2cab710: call   1e68820 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance>::Push(lua_State*, GameCore::Diplomacy::Deal::Instance*)@plt>
    0x2cab715: mov    esi,0xfffffffe
    0x2cab71a: mov    rdi,r12
    0x2cab71d: mov    edx,DWORD PTR [rsp+0x4]
    0x2cab721: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cab726: add    DWORD PTR [rsp+0x4],0x1
    0x2cab72b: add    rbx,0x8
    0x2cab72f: cmp    QWORD PTR [rsp+0x10],rbx
    0x2cab734: mov    rbp,r14
    0x2cab737: jne    2cab6e0
    0x2cab739: mov    ebx,0x1
    0x2cab73e: lea    rdi,[rsp+0x18]
    0x2cab743: call   1f1abf0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::~vector()@plt>
    0x2cab748: mov    eax,ebx
    0x2cab74a: add    rsp,0x38
    0x2cab74e: pop    rbx
    0x2cab74f: pop    r12
    0x2cab751: pop    r13
    0x2cab753: pop    r14
    0x2cab755: pop    r15
    0x2cab757: pop    rbp
    0x2cab758: ret
    0x2cab759: jmp    2cab75f
    0x2cab75b: jmp    2cab75f
    0x2cab75d: jmp    2cab75f
    0x2cab75f: mov    rbx,rax
    0x2cab762: lea    rdi,[rsp+0x18]
    0x2cab767: call   1f1abf0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::~vector()@plt>
    0x2cab76c: mov    rdi,rbx
    0x2cab76f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cab630";
}
// XP2 pending 0x2cab280
int32 GameCore::Lua::IDealManager::lEnactWorkingDeal(lua_State * L) {
    /* XP2 assembly
    0x2cab280: push   r15
    0x2cab282: push   r14
    0x2cab284: push   rbx
    0x2cab285: mov    r14,rdi
    0x2cab288: mov    esi,0x1
    0x2cab28d: call   1ea38a0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*, int)@plt>
    0x2cab292: mov    rbx,rax
    0x2cab295: mov    esi,0x2
    0x2cab29a: mov    rdi,r14
    0x2cab29d: call   1ea38a0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*, int)@plt>
    0x2cab2a2: mov    r15,rax
    0x2cab2a5: test   rbx,rbx
    0x2cab2a8: je     2cab2d3
    0x2cab2aa: test   r15,r15
    0x2cab2ad: je     2cab2d3
    0x2cab2af: mov    rdi,rbx
    0x2cab2b2: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2cab2b7: mov    ebx,eax
    0x2cab2b9: mov    rdi,r15
    0x2cab2bc: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2cab2c1: xor    edx,edx
    0x2cab2c3: mov    edi,ebx
    0x2cab2c5: mov    esi,eax
    0x2cab2c7: call   1eeb680 <GameCore::Diplomacy::Deal::Manager::EnactWorkingDeal(GameCore::PlayerTypes, GameCore::PlayerTypes, Data::TypedVariantMap*)@plt>
    0x2cab2cc: mov    rdi,r14
    0x2cab2cf: mov    esi,eax
    0x2cab2d1: jmp    2cab2d8
    0x2cab2d3: xor    esi,esi
    0x2cab2d5: mov    rdi,r14
    0x2cab2d8: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cab2dd: mov    eax,0x1
    0x2cab2e2: pop    rbx
    0x2cab2e3: pop    r14
    0x2cab2e5: pop    r15
    0x2cab2e7: ret
    */
    throw "TODO: reconstruct 0x2cab280";
}
#endif // XP2 scaffold
