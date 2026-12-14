
#if 0 // XP2 scaffold
// GameCore::Lua::INotificationManager
// XP2 pending 0x2ce98d0
const char * GameCore::Lua::INotificationManager::GetInstanceName() {
    /* XP2 assembly
    0x2ce98d0: lea    rax,[rip+0x2996fa]        # 2f82fd1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x6d1>
    0x2ce98d7: ret
    */
    throw "TODO: reconstruct 0x2ce98d0";
}
// XP2 pending 0x2cd0680
GameCore::Reporting::Notification::Manager * GameCore::Lua::INotificationManager::GetInstance(lua_State *, int) {
    /* XP2 assembly
    0x2cd0680: xor    eax,eax
    0x2cd0682: ret
    */
    throw "TODO: reconstruct 0x2cd0680";
}
// XP2 pending 0x2cd0690
void GameCore::Lua::INotificationManager::RegisterMembers(lua_State * L) {
    /* XP2 assembly
    0x2cd0690: push   rbx
    0x2cd0691: mov    rbx,rdi
    0x2cd0694: mov    rsi,QWORD PTR [rip+0xe4eb25]        # 3b1f1c0 <GameCore::Lua::INotificationManager::lFind(lua_State*)+0xe4ea60>
    0x2cd069b: lea    rdx,[rip+0x23f1e9]        # 2f0f88b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>+0xab>
    0x2cd06a2: call   1f7d490 <GameCore::Lua::StaticInstance<GameCore::Lua::INotificationManager, GameCore::Reporting::Notification::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cd06a7: mov    rsi,QWORD PTR [rip+0xe3d75a]        # 3b0de08 <GameCore::Lua::INotificationManager::lFindEndTurnBlocking(lua_State*)+0xe3d628>
    0x2cd06ae: lea    rdx,[rip+0x2b1016]        # 2f816cb <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xf0b>
    0x2cd06b5: mov    rdi,rbx
    0x2cd06b8: call   1f7d490 <GameCore::Lua::StaticInstance<GameCore::Lua::INotificationManager, GameCore::Reporting::Notification::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cd06bd: mov    rsi,QWORD PTR [rip+0xe4227c]        # 3b12940 <GameCore::Lua::INotificationManager::lFindType(lua_State*)+0xe420f0>
    0x2cd06c4: lea    rdx,[rip+0x2b1014]        # 2f816df <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xf1f>
    0x2cd06cb: mov    rdi,rbx
    0x2cd06ce: call   1f7d490 <GameCore::Lua::StaticInstance<GameCore::Lua::INotificationManager, GameCore::Reporting::Notification::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cd06d3: mov    rsi,QWORD PTR [rip+0xe4c536]        # 3b1cc10 <GameCore::Lua::INotificationManager::lDismiss(lua_State*)+0xe4c350>
    0x2cd06da: lea    rdx,[rip+0x2b0eb4]        # 2f81595 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xdd5>
    0x2cd06e1: mov    rdi,rbx
    0x2cd06e4: call   1f7d490 <GameCore::Lua::StaticInstance<GameCore::Lua::INotificationManager, GameCore::Reporting::Notification::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cd06e9: mov    rsi,QWORD PTR [rip+0xe3e7d8]        # 3b0eec8 <GameCore::Lua::INotificationManager::lGetAllEndTurnBlocking(lua_State*)+0xe3e518>
    0x2cd06f0: lea    rdx,[rip+0x2b0ff1]        # 2f816e8 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xf28>
    0x2cd06f7: mov    rdi,rbx
    0x2cd06fa: call   1f7d490 <GameCore::Lua::StaticInstance<GameCore::Lua::INotificationManager, GameCore::Reporting::Notification::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cd06ff: mov    rsi,QWORD PTR [rip+0xe42c42]        # 3b13348 <GameCore::Lua::INotificationManager::lGetFirstEndTurnBlocking(lua_State*)+0xe42828>
    0x2cd0706: lea    rdx,[rip+0x2b0ff1]        # 2f816fe <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xf3e>
    0x2cd070d: mov    rdi,rbx
    0x2cd0710: call   1f7d490 <GameCore::Lua::StaticInstance<GameCore::Lua::INotificationManager, GameCore::Reporting::Notification::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cd0715: mov    rsi,QWORD PTR [rip+0xe46b34]        # 3b17250 <GameCore::Lua::INotificationManager::lGetList(lua_State*)+0xe466f0>
    0x2cd071c: lea    rdx,[rip+0x2b0ff3]        # 2f81716 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xf56>
    0x2cd0723: mov    rdi,rbx
    0x2cd0726: call   1f7d490 <GameCore::Lua::StaticInstance<GameCore::Lua::INotificationManager, GameCore::Reporting::Notification::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cd072b: mov    rsi,QWORD PTR [rip+0xe3714e]        # 3b07880 <GameCore::Lua::INotificationManager::lRestoreVisualState(lua_State*)+0xe36bf0>
    0x2cd0732: lea    rdx,[rip+0x2b0fe5]        # 2f8171e <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xf5e>
    0x2cd0739: mov    rdi,rbx
    0x2cd073c: call   1f7d490 <GameCore::Lua::StaticInstance<GameCore::Lua::INotificationManager, GameCore::Reporting::Notification::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cd0741: mov    rsi,QWORD PTR [rip+0xe39ea8]        # 3b0a5f0 <GameCore::Lua::INotificationManager::lSendNotification(lua_State*)+0xe39930>
    0x2cd0748: lea    rdx,[rip+0x2b0fe2]        # 2f81731 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xf71>
    0x2cd074f: mov    rdi,rbx
    0x2cd0752: pop    rbx
    0x2cd0753: jmp    1f7d490 <GameCore::Lua::StaticInstance<GameCore::Lua::INotificationManager, GameCore::Reporting::Notification::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    */
    throw "TODO: reconstruct 0x2cd0690";
}
// XP2 pending 0x2cd0760
int32 GameCore::Lua::INotificationManager::lFind(lua_State * L) {
    /* XP2 assembly
    0x2cd0760: push   rbp
    0x2cd0761: push   r15
    0x2cd0763: push   r14
    0x2cd0765: push   r13
    0x2cd0767: push   r12
    0x2cd0769: push   rbx
    0x2cd076a: push   rax
    0x2cd076b: mov    rbx,rdi
    0x2cd076e: mov    esi,0x1
    0x2cd0773: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cd0778: mov    r15d,eax
    0x2cd077b: mov    esi,0x2
    0x2cd0780: mov    rdi,rbx
    0x2cd0783: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cd0788: mov    r12d,eax
    0x2cd078b: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2cd0790: mov    rbp,rax
    0x2cd0793: mov    rax,QWORD PTR [rbp+0x0]
    0x2cd0797: mov    r14,QWORD PTR [rax+0xb0]
    0x2cd079e: mov    r13,rsp
    0x2cd07a1: mov    rdi,r13
    0x2cd07a4: mov    esi,r15d
    0x2cd07a7: mov    edx,r12d
    0x2cd07aa: call   1ec3da0 <GameCore::Player::NotificationID::NotificationID(GameCore::PlayerTypes, unsigned int)@plt>
    0x2cd07af: mov    rdi,rbp
    0x2cd07b2: mov    rsi,r13
    0x2cd07b5: call   r14
    0x2cd07b8: test   rax,rax
    0x2cd07bb: je     2cd07cf
    0x2cd07bd: mov    rdi,rbx
    0x2cd07c0: mov    rsi,rax
    0x2cd07c3: call   1f84fe0 <GameCore::Lua::ScopedInstance<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::Push(lua_State*, GameCore::Reporting::Notification::Instance*)@plt>
    0x2cd07c8: mov    eax,0x1
    0x2cd07cd: jmp    2cd07d1
    0x2cd07cf: xor    eax,eax
    0x2cd07d1: add    rsp,0x8
    0x2cd07d5: pop    rbx
    0x2cd07d6: pop    r12
    0x2cd07d8: pop    r13
    0x2cd07da: pop    r14
    0x2cd07dc: pop    r15
    0x2cd07de: pop    rbp
    0x2cd07df: ret
    */
    throw "TODO: reconstruct 0x2cd0760";
}
// XP2 pending 0x2cd07e0
int32 GameCore::Lua::INotificationManager::lFindEndTurnBlocking(lua_State * L) {
    /* XP2 assembly
    0x2cd07e0: push   rbp
    0x2cd07e1: push   r15
    0x2cd07e3: push   r14
    0x2cd07e5: push   rbx
    0x2cd07e6: push   rax
    0x2cd07e7: mov    rbx,rdi
    0x2cd07ea: mov    r14d,0x1
    0x2cd07f0: mov    esi,0x1
    0x2cd07f5: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cd07fa: mov    r15d,eax
    0x2cd07fd: mov    esi,0x2
    0x2cd0802: mov    rdi,rbx
    0x2cd0805: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cd080a: mov    ebp,eax
    0x2cd080c: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2cd0811: mov    rcx,QWORD PTR [rax]
    0x2cd0814: mov    rdi,rax
    0x2cd0817: mov    esi,r15d
    0x2cd081a: mov    edx,ebp
    0x2cd081c: call   QWORD PTR [rcx+0xb8]
    0x2cd0822: test   rax,rax
    0x2cd0825: je     2cd0834
    0x2cd0827: mov    rdi,rbx
    0x2cd082a: mov    rsi,rax
    0x2cd082d: call   1f84fe0 <GameCore::Lua::ScopedInstance<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::Push(lua_State*, GameCore::Reporting::Notification::Instance*)@plt>
    0x2cd0832: jmp    2cd0837
    0x2cd0834: xor    r14d,r14d
    0x2cd0837: mov    eax,r14d
    0x2cd083a: add    rsp,0x8
    0x2cd083e: pop    rbx
    0x2cd083f: pop    r14
    0x2cd0841: pop    r15
    0x2cd0843: pop    rbp
    0x2cd0844: ret
    */
    throw "TODO: reconstruct 0x2cd07e0";
}
// XP2 pending 0x2cd0850
int32 GameCore::Lua::INotificationManager::lFindType(lua_State * L) {
    /* XP2 assembly
    0x2cd0850: push   rbp
    0x2cd0851: push   r15
    0x2cd0853: push   r14
    0x2cd0855: push   rbx
    0x2cd0856: push   rax
    0x2cd0857: mov    rbx,rdi
    0x2cd085a: mov    r14d,0x1
    0x2cd0860: mov    esi,0x1
    0x2cd0865: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cd086a: mov    r15d,eax
    0x2cd086d: mov    esi,0x2
    0x2cd0872: mov    rdi,rbx
    0x2cd0875: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cd087a: mov    ebp,eax
    0x2cd087c: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2cd0881: mov    rcx,QWORD PTR [rax]
    0x2cd0884: mov    rdi,rax
    0x2cd0887: mov    esi,r15d
    0x2cd088a: mov    edx,ebp
    0x2cd088c: call   QWORD PTR [rcx+0xc8]
    0x2cd0892: test   rax,rax
    0x2cd0895: je     2cd08a4
    0x2cd0897: mov    rdi,rbx
    0x2cd089a: mov    rsi,rax
    0x2cd089d: call   1f84fe0 <GameCore::Lua::ScopedInstance<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::Push(lua_State*, GameCore::Reporting::Notification::Instance*)@plt>
    0x2cd08a2: jmp    2cd08a7
    0x2cd08a4: xor    r14d,r14d
    0x2cd08a7: mov    eax,r14d
    0x2cd08aa: add    rsp,0x8
    0x2cd08ae: pop    rbx
    0x2cd08af: pop    r14
    0x2cd08b1: pop    r15
    0x2cd08b3: pop    rbp
    0x2cd08b4: ret
    */
    throw "TODO: reconstruct 0x2cd0850";
}
// XP2 pending 0x2cd08c0
int32 GameCore::Lua::INotificationManager::lDismiss(lua_State * L) {
    /* XP2 assembly
    0x2cd08c0: push   rbp
    0x2cd08c1: push   r15
    0x2cd08c3: push   r14
    0x2cd08c5: push   r13
    0x2cd08c7: push   r12
    0x2cd08c9: push   rbx
    0x2cd08ca: push   rax
    0x2cd08cb: mov    rbx,rdi
    0x2cd08ce: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd08d3: cmp    eax,0x1
    0x2cd08d6: jne    2cd0939
    0x2cd08d8: call   1e385c0 <GameCore::Lua::INotificationInstance::GetTypeName()@plt>
    0x2cd08dd: mov    esi,0x1
    0x2cd08e2: mov    rdi,rbx
    0x2cd08e5: mov    rdx,rax
    0x2cd08e8: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2cd08ed: test   al,al
    0x2cd08ef: je     2cd098d
    0x2cd08f5: mov    esi,0x1
    0x2cd08fa: mov    edx,0x1
    0x2cd08ff: mov    rdi,rbx
    0x2cd0902: call   1f5d160 <GameCore::Lua::ScopedInstance<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd0907: mov    r14,rax
    0x2cd090a: test   r14,r14
    0x2cd090d: je     2cd098d
    0x2cd090f: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2cd0914: mov    r15,rax
    0x2cd0917: mov    rax,QWORD PTR [r15]
    0x2cd091a: mov    rbp,QWORD PTR [rax+0x90]
    0x2cd0921: mov    r12,rsp
    0x2cd0924: mov    rdi,r12
    0x2cd0927: mov    rsi,r14
    0x2cd092a: call   1e413a0 <GameCore::Reporting::Notification::Instance::GetID() const@plt>
    0x2cd092f: mov    rdi,r15
    0x2cd0932: mov    rsi,r12
    0x2cd0935: call   rbp
    0x2cd0937: jmp    2cd098b
    0x2cd0939: cmp    eax,0x2
    0x2cd093c: jl     2cd098d
    0x2cd093e: mov    esi,0x1
    0x2cd0943: mov    rdi,rbx
    0x2cd0946: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cd094b: mov    r14d,eax
    0x2cd094e: mov    esi,0x2
    0x2cd0953: mov    rdi,rbx
    0x2cd0956: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cd095b: mov    r15d,eax
    0x2cd095e: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2cd0963: mov    rbp,rax
    0x2cd0966: mov    rax,QWORD PTR [rbp+0x0]
    0x2cd096a: mov    r13,QWORD PTR [rax+0x90]
    0x2cd0971: mov    r12,rsp
    0x2cd0974: mov    rdi,r12
    0x2cd0977: mov    esi,r14d
    0x2cd097a: mov    edx,r15d
    0x2cd097d: call   1ec3da0 <GameCore::Player::NotificationID::NotificationID(GameCore::PlayerTypes, unsigned int)@plt>
    0x2cd0982: mov    rdi,rbp
    0x2cd0985: mov    rsi,r12
    0x2cd0988: call   r13
    0x2cd098b: jmp    2cd098f
    0x2cd098d: xor    eax,eax
    0x2cd098f: movzx  esi,al
    0x2cd0992: mov    rdi,rbx
    0x2cd0995: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cd099a: mov    eax,0x1
    0x2cd099f: add    rsp,0x8
    0x2cd09a3: pop    rbx
    0x2cd09a4: pop    r12
    0x2cd09a6: pop    r13
    0x2cd09a8: pop    r14
    0x2cd09aa: pop    r15
    0x2cd09ac: pop    rbp
    0x2cd09ad: ret
    */
    throw "TODO: reconstruct 0x2cd08c0";
}
// XP2 pending 0x2cd09b0
int32 GameCore::Lua::INotificationManager::lGetAllEndTurnBlocking(lua_State * L) {
    /* XP2 assembly
    0x2cd09b0: push   rbp
    0x2cd09b1: push   r15
    0x2cd09b3: push   r14
    0x2cd09b5: push   r12
    0x2cd09b7: push   rbx
    0x2cd09b8: sub    rsp,0x370
    0x2cd09bf: mov    r14,rdi
    0x2cd09c2: mov    esi,0x1
    0x2cd09c7: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cd09cc: mov    ebx,eax
    0x2cd09ce: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2cd09d3: mov    rdi,rax
    0x2cd09d6: mov    esi,ebx
    0x2cd09d8: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2cd09dd: xor    ebp,ebp
    0x2cd09df: test   al,al
    0x2cd09e1: je     2cd0af3
    0x2cd09e7: call   1f85f10 <GameCore::Reporting::Notification::Manager::Get()@plt>
    0x2cd09ec: mov    rcx,QWORD PTR [rax]
    0x2cd09ef: mov    rdi,rax
    0x2cd09f2: call   QWORD PTR [rcx+0x50]
    0x2cd09f5: test   al,al
    0x2cd09f7: je     2cd0af3
    0x2cd09fd: call   1f85f10 <GameCore::Reporting::Notification::Manager::Get()@plt>
    0x2cd0a02: mov    rcx,QWORD PTR [rax]
    0x2cd0a05: mov    rdi,rax
    0x2cd0a08: mov    esi,ebx
    0x2cd0a0a: call   QWORD PTR [rcx+0xa8]
    0x2cd0a10: mov    rdi,rax
    0x2cd0a13: call   1ef0a10 <GameCore::Reporting::Notification::PlayerNotifications::GetList() const@plt>
    0x2cd0a18: lea    rbx,[rsp+0x18]
    0x2cd0a1d: mov    rdi,rbx
    0x2cd0a20: mov    rsi,rax
    0x2cd0a23: call   1ec67e0 <eastl::fixed_list<GameCore::Reporting::Notification::Instance*, 32ul, true, eastl::allocator>::fixed_list(eastl::fixed_list<GameCore::Reporting::Notification::Instance*, 32ul, true, eastl::allocator> const&)@plt>
    0x2cd0a28: mov    rdi,rbx
    0x2cd0a2b: call   2cd0ee0 <void eastl::fixed_list<GameCore::Reporting::Notification::Instance*, 32ul, true, eastl::allocator>::sort<GameCore::Lua::INotificationManager::lGetAllEndTurnBlocking(lua_State*)::$_0>(GameCore::Lua::INotificationManager::lGetAllEndTurnBlocking(lua_State*)::$_0)>
    0x2cd0a30: lea    rdi,[rsp+0x18]
    0x2cd0a35: call   1ea8730 <eastl::list<GameCore::Reporting::Notification::Instance*, eastl::fixed_node_allocator<24ul, 32ul, 8ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x2cd0a3a: xor    edx,edx
    0x2cd0a3c: mov    rdi,r14
    0x2cd0a3f: mov    esi,eax
    0x2cd0a41: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd0a46: lea    rdi,[rsp+0x10]
    0x2cd0a4b: lea    rsi,[rsp+0x18]
    0x2cd0a50: call   1e2e4f0 <eastl::list<GameCore::Reporting::Notification::Instance*, eastl::fixed_node_allocator<24ul, 32ul, 8ul, 0ul, true, eastl::allocator> >::begin()@plt>
    0x2cd0a55: lea    rdi,[rsp+0x8]
    0x2cd0a5a: lea    rsi,[rsp+0x18]
    0x2cd0a5f: call   1edb300 <eastl::list<GameCore::Reporting::Notification::Instance*, eastl::fixed_node_allocator<24ul, 32ul, 8ul, 0ul, true, eastl::allocator> >::end()@plt>
    0x2cd0a64: lea    rdi,[rsp+0x10]
    0x2cd0a69: lea    rsi,[rsp+0x8]
    0x2cd0a6e: call   1f4c1b0 <bool eastl::operator!=<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance**, GameCore::Reporting::Notification::Instance*&>(eastl::ListIterator<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance**, GameCore::Reporting::Notification::Instance*&> const&, eastl::ListIterator<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance**, GameCore::Reporting::Notification::Instance*&> const&)@plt>
    0x2cd0a73: test   al,al
    0x2cd0a75: je     2cd0ae4
    0x2cd0a77: mov    ebp,0x1
    0x2cd0a7c: lea    r12,[rsp+0x10]
    0x2cd0a81: lea    r15,[rsp+0x8]
    0x2cd0a86: cs nop WORD PTR [rax+rax*1+0x0]
    0x2cd0a90: mov    rdi,r12
    0x2cd0a93: call   1ea37f0 <eastl::ListIterator<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance**, GameCore::Reporting::Notification::Instance*&>::operator*() const@plt>
    0x2cd0a98: mov    rbx,QWORD PTR [rax]
    0x2cd0a9b: mov    rax,QWORD PTR [rbx]
    0x2cd0a9e: mov    rdi,rbx
    0x2cd0aa1: call   QWORD PTR [rax+0x50]
    0x2cd0aa4: test   eax,eax
    0x2cd0aa6: je     2cd0acd
    0x2cd0aa8: mov    rax,QWORD PTR [rbx]
    0x2cd0aab: mov    rdi,rbx
    0x2cd0aae: call   QWORD PTR [rax+0x50]
    0x2cd0ab1: mov    rdi,r14
    0x2cd0ab4: mov    esi,eax
    0x2cd0ab6: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cd0abb: mov    esi,0xfffffffe
    0x2cd0ac0: mov    rdi,r14
    0x2cd0ac3: mov    edx,ebp
    0x2cd0ac5: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cd0aca: add    ebp,0x1
    0x2cd0acd: mov    rdi,r12
    0x2cd0ad0: call   1eca170 <eastl::ListIterator<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance**, GameCore::Reporting::Notification::Instance*&>::operator++()@plt>
    0x2cd0ad5: mov    rdi,r12
    0x2cd0ad8: mov    rsi,r15
    0x2cd0adb: call   1f4c1b0 <bool eastl::operator!=<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance**, GameCore::Reporting::Notification::Instance*&>(eastl::ListIterator<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance**, GameCore::Reporting::Notification::Instance*&> const&, eastl::ListIterator<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance**, GameCore::Reporting::Notification::Instance*&> const&)@plt>
    0x2cd0ae0: test   al,al
    0x2cd0ae2: jne    2cd0a90
    0x2cd0ae4: lea    rdi,[rsp+0x18]
    0x2cd0ae9: call   1f07720 <eastl::ListBase<GameCore::Reporting::Notification::Instance*, eastl::fixed_node_allocator<24ul, 32ul, 8ul, 0ul, true, eastl::allocator> >::~ListBase()@plt>
    0x2cd0aee: mov    ebp,0x1
    0x2cd0af3: mov    eax,ebp
    0x2cd0af5: add    rsp,0x370
    0x2cd0afc: pop    rbx
    0x2cd0afd: pop    r12
    0x2cd0aff: pop    r14
    0x2cd0b01: pop    r15
    0x2cd0b03: pop    rbp
    0x2cd0b04: ret
    0x2cd0b05: jmp    2cd0b0b
    0x2cd0b07: jmp    2cd0b0b
    0x2cd0b09: jmp    2cd0b0b
    0x2cd0b0b: mov    rbx,rax
    0x2cd0b0e: lea    rdi,[rsp+0x18]
    0x2cd0b13: call   1f07720 <eastl::ListBase<GameCore::Reporting::Notification::Instance*, eastl::fixed_node_allocator<24ul, 32ul, 8ul, 0ul, true, eastl::allocator> >::~ListBase()@plt>
    0x2cd0b18: mov    rdi,rbx
    0x2cd0b1b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cd09b0";
}
// XP2 pending 0x2cd0b20
int32 GameCore::Lua::INotificationManager::lGetFirstEndTurnBlocking(lua_State * L) {
    /* XP2 assembly
    0x2cd0b20: push   rbp
    0x2cd0b21: push   rbx
    0x2cd0b22: push   rax
    0x2cd0b23: mov    rbx,rdi
    0x2cd0b26: mov    esi,0x1
    0x2cd0b2b: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cd0b30: mov    ebp,eax
    0x2cd0b32: call   1f85f10 <GameCore::Reporting::Notification::Manager::Get()@plt>
    0x2cd0b37: mov    rcx,QWORD PTR [rax]
    0x2cd0b3a: mov    rdi,rax
    0x2cd0b3d: mov    esi,ebp
    0x2cd0b3f: call   QWORD PTR [rcx+0xa0]
    0x2cd0b45: mov    rdi,rbx
    0x2cd0b48: mov    esi,eax
    0x2cd0b4a: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cd0b4f: mov    eax,0x1
    0x2cd0b54: add    rsp,0x8
    0x2cd0b58: pop    rbx
    0x2cd0b59: pop    rbp
    0x2cd0b5a: ret
    */
    throw "TODO: reconstruct 0x2cd0b20";
}
// XP2 pending 0x2cd0b60
int32 GameCore::Lua::INotificationManager::lGetList(lua_State * L) {
    /* XP2 assembly
    0x2cd0b60: push   rbp
    0x2cd0b61: push   r15
    0x2cd0b63: push   r14
    0x2cd0b65: push   r12
    0x2cd0b67: push   rbx
    0x2cd0b68: sub    rsp,0x20
    0x2cd0b6c: mov    r14,rdi
    0x2cd0b6f: mov    esi,0x1
    0x2cd0b74: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cd0b79: mov    ebx,eax
    0x2cd0b7b: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2cd0b80: mov    rdi,rax
    0x2cd0b83: mov    esi,ebx
    0x2cd0b85: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2cd0b8a: xor    ebp,ebp
    0x2cd0b8c: test   al,al
    0x2cd0b8e: je     2cd0c73
    0x2cd0b94: call   1f85f10 <GameCore::Reporting::Notification::Manager::Get()@plt>
    0x2cd0b99: mov    rcx,QWORD PTR [rax]
    0x2cd0b9c: mov    rdi,rax
    0x2cd0b9f: call   QWORD PTR [rcx+0x50]
    0x2cd0ba2: test   al,al
    0x2cd0ba4: je     2cd0c73
    0x2cd0baa: call   1f85f10 <GameCore::Reporting::Notification::Manager::Get()@plt>
    0x2cd0baf: mov    rcx,QWORD PTR [rax]
    0x2cd0bb2: mov    rdi,rax
    0x2cd0bb5: mov    esi,ebx
    0x2cd0bb7: call   QWORD PTR [rcx+0xa8]
    0x2cd0bbd: mov    rdi,rax
    0x2cd0bc0: call   1ef0a10 <GameCore::Reporting::Notification::PlayerNotifications::GetList() const@plt>
    0x2cd0bc5: mov    rbx,rax
    0x2cd0bc8: mov    rdi,rbx
    0x2cd0bcb: call   1ea8730 <eastl::list<GameCore::Reporting::Notification::Instance*, eastl::fixed_node_allocator<24ul, 32ul, 8ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x2cd0bd0: xor    edx,edx
    0x2cd0bd2: mov    rdi,r14
    0x2cd0bd5: mov    esi,eax
    0x2cd0bd7: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd0bdc: mov    rdi,rbx
    0x2cd0bdf: call   1facb50 <eastl::list<GameCore::Reporting::Notification::Instance*, eastl::fixed_node_allocator<24ul, 32ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2cd0be4: mov    QWORD PTR [rsp+0x10],rax
    0x2cd0be9: mov    rdi,rbx
    0x2cd0bec: call   1ec9820 <eastl::list<GameCore::Reporting::Notification::Instance*, eastl::fixed_node_allocator<24ul, 32ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2cd0bf1: mov    QWORD PTR [rsp+0x8],rax
    0x2cd0bf6: lea    rdi,[rsp+0x10]
    0x2cd0bfb: lea    rsi,[rsp+0x8]
    0x2cd0c00: call   1f3a6b0 <bool eastl::operator!=<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance* const*, GameCore::Reporting::Notification::Instance* const&>(eastl::ListIterator<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance* const*, GameCore::Reporting::Notification::Instance* const&> const&, eastl::ListIterator<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance* const*, GameCore::Reporting::Notification::Instance* const&> const&)@plt>
    0x2cd0c05: test   al,al
    0x2cd0c07: je     2cd0c6e
    0x2cd0c09: mov    ebp,0x1
    0x2cd0c0e: lea    rbx,[rsp+0x10]
    0x2cd0c13: lea    r15,[rsp+0x18]
    0x2cd0c18: lea    r12,[rsp+0x8]
    0x2cd0c1d: nop    DWORD PTR [rax]
    0x2cd0c20: mov    rdi,rbx
    0x2cd0c23: call   1e5dd30 <eastl::ListIterator<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance* const*, GameCore::Reporting::Notification::Instance* const&>::operator*() const@plt>
    0x2cd0c28: mov    rsi,QWORD PTR [rax]
    0x2cd0c2b: mov    rdi,r15
    0x2cd0c2e: call   1e413a0 <GameCore::Reporting::Notification::Instance::GetID() const@plt>
    0x2cd0c33: mov    rdi,r15
    0x2cd0c36: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2cd0c3b: mov    rdi,r14
    0x2cd0c3e: mov    esi,eax
    0x2cd0c40: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cd0c45: mov    esi,0xfffffffe
    0x2cd0c4a: mov    rdi,r14
    0x2cd0c4d: mov    edx,ebp
    0x2cd0c4f: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cd0c54: add    ebp,0x1
    0x2cd0c57: mov    rdi,rbx
    0x2cd0c5a: call   1e5eed0 <eastl::ListIterator<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance* const*, GameCore::Reporting::Notification::Instance* const&>::operator++()@plt>
    0x2cd0c5f: mov    rdi,rbx
    0x2cd0c62: mov    rsi,r12
    0x2cd0c65: call   1f3a6b0 <bool eastl::operator!=<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance* const*, GameCore::Reporting::Notification::Instance* const&>(eastl::ListIterator<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance* const*, GameCore::Reporting::Notification::Instance* const&> const&, eastl::ListIterator<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance* const*, GameCore::Reporting::Notification::Instance* const&> const&)@plt>
    0x2cd0c6a: test   al,al
    0x2cd0c6c: jne    2cd0c20
    0x2cd0c6e: mov    ebp,0x1
    0x2cd0c73: mov    eax,ebp
    0x2cd0c75: add    rsp,0x20
    0x2cd0c79: pop    rbx
    0x2cd0c7a: pop    r12
    0x2cd0c7c: pop    r14
    0x2cd0c7e: pop    r15
    0x2cd0c80: pop    rbp
    0x2cd0c81: ret
    */
    throw "TODO: reconstruct 0x2cd0b60";
}
// XP2 pending 0x2cd0c90
int32 GameCore::Lua::INotificationManager::lRestoreVisualState(lua_State * L) {
    /* XP2 assembly
    0x2cd0c90: push   rbx
    0x2cd0c91: mov    esi,0x1
    0x2cd0c96: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cd0c9b: mov    ebx,eax
    0x2cd0c9d: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2cd0ca2: mov    rcx,QWORD PTR [rax]
    0x2cd0ca5: mov    rdi,rax
    0x2cd0ca8: mov    esi,ebx
    0x2cd0caa: call   QWORD PTR [rcx+0xe0]
    0x2cd0cb0: xor    eax,eax
    0x2cd0cb2: pop    rbx
    0x2cd0cb3: ret
    */
    throw "TODO: reconstruct 0x2cd0c90";
}
// XP2 pending 0x2cd0cc0
int32 GameCore::Lua::INotificationManager::lSendNotification(lua_State * L) {
    /* XP2 assembly
    0x2cd0cc0: push   rbp
    0x2cd0cc1: push   r15
    0x2cd0cc3: push   r14
    0x2cd0cc5: push   r13
    0x2cd0cc7: push   r12
    0x2cd0cc9: push   rbx
    0x2cd0cca: sub    rsp,0x88
    0x2cd0cd1: mov    rbx,rdi
    0x2cd0cd4: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd0cd9: cmp    eax,0x2
    0x2cd0cdc: jl     2cd0e98
    0x2cd0ce2: mov    esi,0x1
    0x2cd0ce7: mov    rdi,rbx
    0x2cd0cea: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cd0cef: mov    r15d,eax
    0x2cd0cf2: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2cd0cf7: mov    rdi,rax
    0x2cd0cfa: mov    esi,r15d
    0x2cd0cfd: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2cd0d02: test   al,al
    0x2cd0d04: je     2cd0e98
    0x2cd0d0a: mov    esi,0x2
    0x2cd0d0f: mov    rdi,rbx
    0x2cd0d12: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2cd0d17: mov    r14d,eax
    0x2cd0d1a: mov    esi,0x3
    0x2cd0d1f: mov    rdi,rbx
    0x2cd0d22: call   1f84f20 <lua_istable(lua_State*, int)@plt>
    0x2cd0d27: test   eax,eax
    0x2cd0d29: je     2cd0d94
    0x2cd0d2b: lea    rbp,[rsp+0x8]
    0x2cd0d30: mov    rdi,rbp
    0x2cd0d33: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x2cd0d38: mov    esi,0x3
    0x2cd0d3d: mov    rdi,rbx
    0x2cd0d40: mov    rdx,rbp
    0x2cd0d43: call   1eb9eb0 <GameCore::Lua::Utility::TableToTypedVariantMap(lua_State*, int, Data::TypedVariantMap*)@plt>
    0x2cd0d48: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2cd0d4d: mov    rbp,QWORD PTR [rax]
    0x2cd0d50: lea    r8,[rsp+0x8]
    0x2cd0d55: xor    ecx,ecx
    0x2cd0d57: mov    rdi,rax
    0x2cd0d5a: mov    esi,r14d
    0x2cd0d5d: mov    edx,r15d
    0x2cd0d60: call   QWORD PTR [rbp+0xd0]
    0x2cd0d66: mov    rbx,rax
    0x2cd0d69: test   rbx,rbx
    0x2cd0d6c: je     2cd0d85
    0x2cd0d6e: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2cd0d73: mov    rbp,QWORD PTR [rax]
    0x2cd0d76: mov    rdi,rsp
    0x2cd0d79: mov    rsi,rax
    0x2cd0d7c: mov    edx,r15d
    0x2cd0d7f: mov    rcx,rbx
    0x2cd0d82: call   QWORD PTR [rbp+0x78]
    0x2cd0d85: lea    rdi,[rsp+0x8]
    0x2cd0d8a: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x2cd0d8f: jmp    2cd0e98
    0x2cd0d94: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2cd0d99: mov    rbp,QWORD PTR [rax]
    0x2cd0d9c: xor    ecx,ecx
    0x2cd0d9e: xor    r8d,r8d
    0x2cd0da1: mov    rdi,rax
    0x2cd0da4: mov    esi,r14d
    0x2cd0da7: mov    edx,r15d
    0x2cd0daa: call   QWORD PTR [rbp+0xd0]
    0x2cd0db0: mov    r14,rax
    0x2cd0db3: test   r14,r14
    0x2cd0db6: je     2cd0e98
    0x2cd0dbc: mov    esi,0x3
    0x2cd0dc1: mov    rdi,rbx
    0x2cd0dc4: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2cd0dc9: mov    rbp,rax
    0x2cd0dcc: mov    esi,0x4
    0x2cd0dd1: mov    rdi,rbx
    0x2cd0dd4: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2cd0dd9: mov    r12,rax
    0x2cd0ddc: test   rbp,rbp
    0x2cd0ddf: je     2cd0e06
    0x2cd0de1: lea    r13,[rsp+0x8]
    0x2cd0de6: mov    rdi,r13
    0x2cd0de9: mov    rsi,rbp
    0x2cd0dec: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2cd0df1: mov    rdi,r14
    0x2cd0df4: mov    rsi,r13
    0x2cd0df7: call   1e6f5d0 <GameCore::Reporting::Notification::Instance::SetMessage(Localization::String const&)@plt>
    0x2cd0dfc: lea    rdi,[rsp+0x8]
    0x2cd0e01: call   1e2f960 <Localization::String::~String()@plt>
    0x2cd0e06: test   r12,r12
    0x2cd0e09: je     2cd0e30
    0x2cd0e0b: lea    rbp,[rsp+0x8]
    0x2cd0e10: mov    rdi,rbp
    0x2cd0e13: mov    rsi,r12
    0x2cd0e16: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2cd0e1b: mov    rdi,r14
    0x2cd0e1e: mov    rsi,rbp
    0x2cd0e21: call   1e29a30 <GameCore::Reporting::Notification::Instance::SetSummary(Localization::String const&)@plt>
    0x2cd0e26: lea    rdi,[rsp+0x8]
    0x2cd0e2b: call   1e2f960 <Localization::String::~String()@plt>
    0x2cd0e30: mov    esi,0x5
    0x2cd0e35: mov    edx,0xffffd8f1
    0x2cd0e3a: mov    rdi,rbx
    0x2cd0e3d: call   1e0f070 <luaL_optinteger(lua_State*, int, int)@plt>
    0x2cd0e42: mov    ebp,eax
    0x2cd0e44: mov    esi,0x6
    0x2cd0e49: mov    edx,0xffffd8f1
    0x2cd0e4e: mov    rdi,rbx
    0x2cd0e51: call   1e0f070 <luaL_optinteger(lua_State*, int, int)@plt>
    0x2cd0e56: lea    rbx,[rsp+0x8]
    0x2cd0e5b: mov    rdi,rbx
    0x2cd0e5e: mov    esi,ebp
    0x2cd0e60: mov    edx,eax
    0x2cd0e62: call   1e00330 <GameCore::PlotCoord::PlotCoord(int, int)@plt>
    0x2cd0e67: mov    rdi,rbx
    0x2cd0e6a: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2cd0e6f: test   al,al
    0x2cd0e71: je     2cd0e81
    0x2cd0e73: mov    rax,QWORD PTR [r14]
    0x2cd0e76: lea    rsi,[rsp+0x8]
    0x2cd0e7b: mov    rdi,r14
    0x2cd0e7e: call   QWORD PTR [rax+0x10]
    0x2cd0e81: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2cd0e86: mov    rbp,QWORD PTR [rax]
    0x2cd0e89: mov    rdi,rsp
    0x2cd0e8c: mov    rsi,rax
    0x2cd0e8f: mov    edx,r15d
    0x2cd0e92: mov    rcx,r14
    0x2cd0e95: call   QWORD PTR [rbp+0x78]
    0x2cd0e98: xor    eax,eax
    0x2cd0e9a: add    rsp,0x88
    0x2cd0ea1: pop    rbx
    0x2cd0ea2: pop    r12
    0x2cd0ea4: pop    r13
    0x2cd0ea6: pop    r14
    0x2cd0ea8: pop    r15
    0x2cd0eaa: pop    rbp
    0x2cd0eab: ret
    0x2cd0eac: jmp    2cd0eae
    0x2cd0eae: mov    rbx,rax
    0x2cd0eb1: lea    rdi,[rsp+0x8]
    0x2cd0eb6: call   1e2f960 <Localization::String::~String()@plt>
    0x2cd0ebb: mov    rdi,rbx
    0x2cd0ebe: call   1f76d40 <_Unwind_Resume@plt>
    0x2cd0ec3: jmp    2cd0ec5
    0x2cd0ec5: mov    rbx,rax
    0x2cd0ec8: lea    rdi,[rsp+0x8]
    0x2cd0ecd: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x2cd0ed2: mov    rdi,rbx
    0x2cd0ed5: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cd0cc0";
}
#endif // XP2 scaffold
