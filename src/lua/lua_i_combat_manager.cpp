
#if 0 // XP2 scaffold
// GameCore::Lua::ICombatManager
// XP2 pending 0x2ce9850
const char * GameCore::Lua::ICombatManager::GetInstanceName() {
    /* XP2 assembly
    0x2ce9850: lea    rax,[rip+0x29976c]        # 2f82fc3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x6c3>
    0x2ce9857: ret
    */
    throw "TODO: reconstruct 0x2ce9850";
}
// XP2 pending 0x2ca64f0
GameCore::Combat::Manager * GameCore::Lua::ICombatManager::GetInstance(lua_State *, int) {
    /* XP2 assembly
    0x2ca64f0: xor    eax,eax
    0x2ca64f2: ret
    */
    throw "TODO: reconstruct 0x2ca64f0";
}
// XP2 pending 0x2ca6500
void GameCore::Lua::ICombatManager::RegisterMembers(lua_State * L) {
    /* XP2 assembly
    0x2ca6500: push   rbx
    0x2ca6501: mov    rbx,rdi
    0x2ca6504: mov    rsi,QWORD PTR [rip+0xe69b85]        # 3b10090 <GameCore::Lua::ICombatManager::lSimulateAttackInto(lua_State*)+0xe69ad0>
    0x2ca650b: lea    rdx,[rip+0x2d5211]        # 2f7b723 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICityManager, GameCore::City::Manager>+0xc3>
    0x2ca6512: call   1eefd90 <GameCore::Lua::StaticInstance<GameCore::Lua::ICombatManager, GameCore::Combat::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ca6517: mov    rsi,QWORD PTR [rip+0xe676b2]        # 3b0dbd0 <GameCore::Lua::ICombatManager::lSimulatePriorityAttackInto(lua_State*)+0xe675f0>
    0x2ca651e: lea    rdx,[rip+0x2d5211]        # 2f7b736 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICityManager, GameCore::City::Manager>+0xd6>
    0x2ca6525: mov    rdi,rbx
    0x2ca6528: call   1eefd90 <GameCore::Lua::StaticInstance<GameCore::Lua::ICombatManager, GameCore::Combat::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ca652d: mov    rsi,QWORD PTR [rip+0xe7747c]        # 3b1d9b0 <GameCore::Lua::ICombatManager::lSimulateAttackVersus(lua_State*)+0xe773b0>
    0x2ca6534: lea    rdx,[rip+0x2d5216]        # 2f7b751 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICityManager, GameCore::City::Manager>+0xf1>
    0x2ca653b: mov    rdi,rbx
    0x2ca653e: call   1eefd90 <GameCore::Lua::StaticInstance<GameCore::Lua::ICombatManager, GameCore::Combat::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ca6543: mov    rsi,QWORD PTR [rip+0xe73656]        # 3b19ba0 <GameCore::Lua::ICombatManager::lGenerateCombatResults(lua_State*)+0xe730c0>
    0x2ca654a: lea    rdx,[rip+0x2d5215]        # 2f7b766 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICityManager, GameCore::City::Manager>+0x106>
    0x2ca6551: mov    rdi,rbx
    0x2ca6554: call   1eefd90 <GameCore::Lua::StaticInstance<GameCore::Lua::ICombatManager, GameCore::Combat::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ca6559: mov    rsi,QWORD PTR [rip+0xe688c0]        # 3b0ee20 <GameCore::Lua::ICombatManager::lGetBestDefender(lua_State*)+0xe68020>
    0x2ca6560: lea    rdx,[rip+0x2d5215]        # 2f7b77c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICityManager, GameCore::City::Manager>+0x11c>
    0x2ca6567: mov    rdi,rbx
    0x2ca656a: call   1eefd90 <GameCore::Lua::StaticInstance<GameCore::Lua::ICombatManager, GameCore::Combat::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ca656f: mov    rsi,QWORD PTR [rip+0xe6009a]        # 3b06610 <GameCore::Lua::ICombatManager::lGetBestInterceptor(lua_State*)+0xe5f6e0>
    0x2ca6576: lea    rdx,[rip+0x2d520f]        # 2f7b78c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICityManager, GameCore::City::Manager>+0x12c>
    0x2ca657d: mov    rdi,rbx
    0x2ca6580: call   1eefd90 <GameCore::Lua::StaticInstance<GameCore::Lua::ICombatManager, GameCore::Combat::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ca6585: mov    rsi,QWORD PTR [rip+0xe7277c]        # 3b18d08 <GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)+0xe71d18>
    0x2ca658c: lea    rdx,[rip+0x2d520c]        # 2f7b79f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICityManager, GameCore::City::Manager>+0x13f>
    0x2ca6593: mov    rdi,rbx
    0x2ca6596: call   1eefd90 <GameCore::Lua::StaticInstance<GameCore::Lua::ICombatManager, GameCore::Combat::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ca659b: mov    rsi,QWORD PTR [rip+0xe60a9e]        # 3b07040 <GameCore::Lua::ICombatManager::lCanAttackTarget(lua_State*)+0xe5f620>
    0x2ca65a2: lea    rdx,[rip+0x2d520d]        # 2f7b7b6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICityManager, GameCore::City::Manager>+0x156>
    0x2ca65a9: mov    rdi,rbx
    0x2ca65ac: pop    rbx
    0x2ca65ad: jmp    1eefd90 <GameCore::Lua::StaticInstance<GameCore::Lua::ICombatManager, GameCore::Combat::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    */
    throw "TODO: reconstruct 0x2ca6500";
}
// XP2 pending 0x2ca65c0
int32 GameCore::Lua::ICombatManager::lSimulateAttackInto(lua_State * L) {
    /* XP2 assembly
    0x2ca65c0: mov    esi,0x1
    0x2ca65c5: mov    edx,0x2
    0x2ca65ca: mov    ecx,0x3
    0x2ca65cf: xor    r8d,r8d
    0x2ca65d2: jmp    1eba190 <GameCore::Lua::ICombatManager::SimulateAttackInto_Internal(lua_State*, int, int, int, bool)@plt>
    */
    throw "TODO: reconstruct 0x2ca65c0";
}
// XP2 pending 0x2ca65e0
int32 GameCore::Lua::ICombatManager::lSimulatePriorityAttackInto(lua_State * L) {
    /* XP2 assembly
    0x2ca65e0: mov    esi,0x1
    0x2ca65e5: mov    edx,0x2
    0x2ca65ea: mov    ecx,0x3
    0x2ca65ef: mov    r8d,0x1
    0x2ca65f5: jmp    1eba190 <GameCore::Lua::ICombatManager::SimulateAttackInto_Internal(lua_State*, int, int, int, bool)@plt>
    */
    throw "TODO: reconstruct 0x2ca65e0";
}
// XP2 pending 0x2ca6600
int32 GameCore::Lua::ICombatManager::lSimulateAttackVersus(lua_State * L) {
    /* XP2 assembly
    0x2ca6600: push   rbp
    0x2ca6601: push   r15
    0x2ca6603: push   r14
    0x2ca6605: push   r13
    0x2ca6607: push   r12
    0x2ca6609: push   rbx
    0x2ca660a: sub    rsp,0x1008
    0x2ca6611: mov    r14,rdi
    0x2ca6614: lea    rdi,[rsp+0x60]
    0x2ca6619: call   1f47560 <GameCore::Combat::Results::Results()@plt>
    0x2ca661e: mov    esi,0x1
    0x2ca6623: mov    rdi,r14
    0x2ca6626: call   1f17af0 <GameCore::Lua::Utility::GetUnitInstance(lua_State*, int)@plt>
    0x2ca662b: mov    r15,rax
    0x2ca662e: test   r15,r15
    0x2ca6631: je     2ca6742
    0x2ca6637: lea    rdi,[rsp+0x8]
    0x2ca663c: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2ca6641: lea    rdi,[rsp+0x60]
    0x2ca6646: xor    esi,esi
    0x2ca6648: mov    rdx,r15
    0x2ca664b: call   1ef2640 <GameCore::Combat::Results::SetUnit(GameCore::Combat::CombatMemberTypes, GameCore::Unit::Instance*)@plt>
    0x2ca6650: mov    esi,0x2
    0x2ca6655: mov    rdi,r14
    0x2ca6658: call   1f17af0 <GameCore::Lua::Utility::GetUnitInstance(lua_State*, int)@plt>
    0x2ca665d: mov    r13,rax
    0x2ca6660: mov    esi,0x3
    0x2ca6665: mov    rdi,r14
    0x2ca6668: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2ca666d: mov    r12d,eax
    0x2ca6670: test   r13,r13
    0x2ca6673: je     2ca68f3
    0x2ca6679: mov    rdi,r13
    0x2ca667c: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2ca6681: mov    ebp,eax
    0x2ca6683: mov    rdi,r15
    0x2ca6686: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2ca668b: cmp    ebp,eax
    0x2ca668d: je     2ca67f9
    0x2ca6693: mov    rdi,r13
    0x2ca6696: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2ca669b: mov    rax,QWORD PTR [rax]
    0x2ca669e: mov    QWORD PTR [rsp+0x8],rax
    0x2ca66a3: lea    rdi,[rsp+0x8]
    0x2ca66a8: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2ca66ad: test   al,al
    0x2ca66af: je     2ca67f9
    0x2ca66b5: mov    DWORD PTR [rsp+0x4],r12d
    0x2ca66ba: lea    rdi,[rsp+0x8]
    0x2ca66bf: call   1ec3920 <GameCore::Combat::Manager::GetDefensibleDistrict(GameCore::PlotCoord const&)@plt>
    0x2ca66c4: mov    r12,rax
    0x2ca66c7: test   r12,r12
    0x2ca66ca: je     2ca66dc
    0x2ca66cc: mov    rdi,r12
    0x2ca66cf: call   1fb8d68 <GameCore::District::Instance::IsPillaged() const@plt>
    0x2ca66d4: test   al,al
    0x2ca66d6: je     2ca67fd
    0x2ca66dc: mov    rdi,r15
    0x2ca66df: mov    rsi,r13
    0x2ca66e2: call   1f561c0 <GameCore::Combat::Manager::GetCombatType(GameCore::Unit::Instance const*, GameCore::Unit::Instance const*)@plt>
    0x2ca66e7: mov    r12d,eax
    0x2ca66ea: mov    eax,DWORD PTR [rsp+0x4]
    0x2ca66ee: cmp    eax,0xffffffff
    0x2ca66f1: cmovne r12d,eax
    0x2ca66f5: call   1fa03a0 <GameCore::Rules::Combat::Get()@plt>
    0x2ca66fa: mov    rdi,rax
    0x2ca66fd: mov    rsi,r15
    0x2ca6700: mov    rdx,r13
    0x2ca6703: mov    ecx,r12d
    0x2ca6706: call   1f68a10 <GameCore::Rules::Combat::Instance::CanAttackTarget(GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::CombatTypes)@plt>
    0x2ca670b: test   al,al
    0x2ca670d: je     2ca685f
    0x2ca6713: lea    rdi,[rsp+0x60]
    0x2ca6718: mov    esi,0x1
    0x2ca671d: mov    rdx,r13
    0x2ca6720: call   1ef2640 <GameCore::Combat::Results::SetUnit(GameCore::Combat::CombatMemberTypes, GameCore::Unit::Instance*)@plt>
    0x2ca6725: lea    rbx,[rsp+0x60]
    0x2ca672a: lea    rsi,[rsp+0x8]
    0x2ca672f: mov    rdi,rbx
    0x2ca6732: call   1f49ae0 <GameCore::Combat::Results::SetLocation(GameCore::PlotCoord const&)@plt>
    0x2ca6737: mov    rdi,rbx
    0x2ca673a: mov    esi,r12d
    0x2ca673d: jmp    2ca6856
    0x2ca6742: mov    esi,0x1
    0x2ca6747: mov    rdi,r14
    0x2ca674a: call   1ee51f0 <GameCore::Lua::Utility::GetDistrictInstance(lua_State*, int)@plt>
    0x2ca674f: mov    rbx,rax
    0x2ca6752: test   rbx,rbx
    0x2ca6755: je     2ca6a70
    0x2ca675b: lea    rdi,[rsp+0x60]
    0x2ca6760: xor    esi,esi
    0x2ca6762: mov    rdx,rbx
    0x2ca6765: call   1e9a570 <GameCore::Combat::Results::SetDistrict(GameCore::Combat::CombatMemberTypes, GameCore::District::Instance*)@plt>
    0x2ca676a: lea    rdi,[rsp+0x8]
    0x2ca676f: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2ca6774: mov    esi,0x2
    0x2ca6779: mov    rdi,r14
    0x2ca677c: call   1f17af0 <GameCore::Lua::Utility::GetUnitInstance(lua_State*, int)@plt>
    0x2ca6781: mov    rbp,rax
    0x2ca6784: test   rbp,rbp
    0x2ca6787: je     2ca6a70
    0x2ca678d: mov    rdi,rbp
    0x2ca6790: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2ca6795: mov    r15d,eax
    0x2ca6798: mov    rdi,rbx
    0x2ca679b: call   1fb8bc8 <GameCore::District::Instance::GetOwner() const@plt>
    0x2ca67a0: cmp    r15d,eax
    0x2ca67a3: je     2ca6a70
    0x2ca67a9: mov    rdi,rbp
    0x2ca67ac: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2ca67b1: lea    rbx,[rsp+0x60]
    0x2ca67b6: mov    rdi,rbx
    0x2ca67b9: mov    rsi,rax
    0x2ca67bc: call   1f49ae0 <GameCore::Combat::Results::SetLocation(GameCore::PlotCoord const&)@plt>
    0x2ca67c1: mov    esi,0x1
    0x2ca67c6: mov    rdi,rbx
    0x2ca67c9: mov    rdx,rbp
    0x2ca67cc: call   1ef2640 <GameCore::Combat::Results::SetUnit(GameCore::Combat::CombatMemberTypes, GameCore::Unit::Instance*)@plt>
    0x2ca67d1: lea    rbp,[rsp+0x60]
    0x2ca67d6: mov    esi,0x2ec4ce4d
    0x2ca67db: mov    rdi,rbp
    0x2ca67de: call   1e7b4c0 <GameCore::Combat::Results::SetType(GameCore::CombatTypes)@plt>
    0x2ca67e3: xor    ebx,ebx
    0x2ca67e5: mov    esi,0x1
    0x2ca67ea: xor    edx,edx
    0x2ca67ec: mov    rdi,rbp
    0x2ca67ef: call   1f58060 <GameCore::Combat::Manager::GenerateCombatResults(GameCore::Combat::Results*, bool, bool)@plt>
    0x2ca67f4: jmp    2ca6a27
    0x2ca67f9: xor    ebx,ebx
    0x2ca67fb: jmp    2ca6866
    0x2ca67fd: mov    rdi,r15
    0x2ca6800: mov    rsi,r12
    0x2ca6803: call   1f92860 <GameCore::Combat::Manager::GetCombatType(GameCore::Unit::Instance const*, GameCore::District::Instance const*)@plt>
    0x2ca6808: mov    ebp,eax
    0x2ca680a: mov    eax,DWORD PTR [rsp+0x4]
    0x2ca680e: cmp    eax,0xffffffff
    0x2ca6811: cmovne ebp,eax
    0x2ca6814: call   1fa03a0 <GameCore::Rules::Combat::Get()@plt>
    0x2ca6819: mov    rdi,rax
    0x2ca681c: mov    rsi,r15
    0x2ca681f: mov    rdx,r12
    0x2ca6822: mov    ecx,ebp
    0x2ca6824: call   1fb02b0 <GameCore::Rules::Combat::Instance::CanAttackTarget(GameCore::Unit::Instance const*, GameCore::District::Instance const*, GameCore::CombatTypes)@plt>
    0x2ca6829: test   al,al
    0x2ca682b: je     2ca685f
    0x2ca682d: lea    rbx,[rsp+0x60]
    0x2ca6832: lea    rsi,[rsp+0x8]
    0x2ca6837: mov    rdi,rbx
    0x2ca683a: call   1f49ae0 <GameCore::Combat::Results::SetLocation(GameCore::PlotCoord const&)@plt>
    0x2ca683f: mov    esi,0x1
    0x2ca6844: mov    rdi,rbx
    0x2ca6847: mov    rdx,r12
    0x2ca684a: call   1e9a570 <GameCore::Combat::Results::SetDistrict(GameCore::Combat::CombatMemberTypes, GameCore::District::Instance*)@plt>
    0x2ca684f: lea    rdi,[rsp+0x60]
    0x2ca6854: mov    esi,ebp
    0x2ca6856: call   1e7b4c0 <GameCore::Combat::Results::SetType(GameCore::CombatTypes)@plt>
    0x2ca685b: mov    bl,0x1
    0x2ca685d: jmp    2ca6861
    0x2ca685f: xor    ebx,ebx
    0x2ca6861: mov    r12d,DWORD PTR [rsp+0x4]
    0x2ca6866: mov    rdi,r15
    0x2ca6869: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x2ca686e: cmp    eax,0x1
    0x2ca6871: jne    2ca68eb
    0x2ca6873: mov    rdi,r15
    0x2ca6876: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2ca687b: lea    rdi,[rsp+0x8]
    0x2ca6880: mov    edx,0xffffffff
    0x2ca6885: mov    r9d,0x40
    0x2ca688b: mov    rsi,r13
    0x2ca688e: mov    ecx,eax
    0x2ca6890: mov    r8,r15
    0x2ca6893: call   1edf110 <GameCore::Combat::Manager::GetBestInterceptor(GameCore::PlotCoord const&, GameCore::Unit::Instance const*, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Unit::Instance const*, unsigned int)@plt>
    0x2ca6898: test   rax,rax
    0x2ca689b: je     2ca68af
    0x2ca689d: lea    rdi,[rsp+0x60]
    0x2ca68a2: mov    esi,0x2
    0x2ca68a7: mov    rdx,rax
    0x2ca68aa: call   1ef2640 <GameCore::Combat::Results::SetUnit(GameCore::Combat::CombatMemberTypes, GameCore::Unit::Instance*)@plt>
    0x2ca68af: mov    rdi,r15
    0x2ca68b2: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2ca68b7: lea    rdi,[rsp+0x8]
    0x2ca68bc: mov    edx,0xffffffff
    0x2ca68c1: mov    r9d,0x40
    0x2ca68c7: mov    rsi,r13
    0x2ca68ca: mov    ecx,eax
    0x2ca68cc: mov    r8,r15
    0x2ca68cf: call   1e7f510 <GameCore::Combat::Manager::GetBestAntiAir(GameCore::PlotCoord const&, GameCore::Unit::Instance const*, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Unit::Instance const*, unsigned int)@plt>
    0x2ca68d4: test   rax,rax
    0x2ca68d7: je     2ca68eb
    0x2ca68d9: lea    rdi,[rsp+0x60]
    0x2ca68de: mov    esi,0x3
    0x2ca68e3: mov    rdx,rax
    0x2ca68e6: call   1ef2640 <GameCore::Combat::Results::SetUnit(GameCore::Combat::CombatMemberTypes, GameCore::Unit::Instance*)@plt>
    0x2ca68eb: test   bl,bl
    0x2ca68ed: jne    2ca6a14
    0x2ca68f3: mov    esi,0x2
    0x2ca68f8: mov    rdi,r14
    0x2ca68fb: call   1ee51f0 <GameCore::Lua::Utility::GetDistrictInstance(lua_State*, int)@plt>
    0x2ca6900: mov    rbp,rax
    0x2ca6903: test   rbp,rbp
    0x2ca6906: je     2ca6985
    0x2ca6908: mov    rdi,rbp
    0x2ca690b: call   1fb8bc8 <GameCore::District::Instance::GetOwner() const@plt>
    0x2ca6910: mov    ebx,eax
    0x2ca6912: mov    rdi,r15
    0x2ca6915: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2ca691a: cmp    ebx,eax
    0x2ca691c: je     2ca6985
    0x2ca691e: mov    rdi,rbp
    0x2ca6921: call   1f6bb70 <GameCore::District::Instance::IsDefensible() const@plt>
    0x2ca6926: test   al,al
    0x2ca6928: je     2ca6985
    0x2ca692a: mov    ebx,r12d
    0x2ca692d: mov    rdi,r15
    0x2ca6930: mov    rsi,rbp
    0x2ca6933: call   1f92860 <GameCore::Combat::Manager::GetCombatType(GameCore::Unit::Instance const*, GameCore::District::Instance const*)@plt>
    0x2ca6938: mov    r12d,eax
    0x2ca693b: cmp    ebx,0xffffffff
    0x2ca693e: cmovne r12d,ebx
    0x2ca6942: mov    rdi,rbp
    0x2ca6945: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x2ca694a: mov    rax,QWORD PTR [rax]
    0x2ca694d: mov    QWORD PTR [rsp+0x8],rax
    0x2ca6952: lea    rbx,[rsp+0x60]
    0x2ca6957: lea    rsi,[rsp+0x8]
    0x2ca695c: mov    rdi,rbx
    0x2ca695f: call   1f49ae0 <GameCore::Combat::Results::SetLocation(GameCore::PlotCoord const&)@plt>
    0x2ca6964: mov    esi,0x1
    0x2ca6969: mov    rdi,rbx
    0x2ca696c: mov    rdx,rbp
    0x2ca696f: call   1e9a570 <GameCore::Combat::Results::SetDistrict(GameCore::Combat::CombatMemberTypes, GameCore::District::Instance*)@plt>
    0x2ca6974: lea    rdi,[rsp+0x60]
    0x2ca6979: mov    esi,r12d
    0x2ca697c: call   1e7b4c0 <GameCore::Combat::Results::SetType(GameCore::CombatTypes)@plt>
    0x2ca6981: mov    bl,0x1
    0x2ca6983: jmp    2ca6987
    0x2ca6985: xor    ebx,ebx
    0x2ca6987: mov    rdi,r15
    0x2ca698a: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x2ca698f: cmp    eax,0x1
    0x2ca6992: jne    2ca6a10
    0x2ca6994: mov    rdi,r15
    0x2ca6997: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2ca699c: lea    rdi,[rsp+0x8]
    0x2ca69a1: mov    esi,0x0
    0x2ca69a6: mov    edx,0xffffffff
    0x2ca69ab: mov    r9d,0x40
    0x2ca69b1: mov    ecx,eax
    0x2ca69b3: mov    r8,r15
    0x2ca69b6: call   1edf110 <GameCore::Combat::Manager::GetBestInterceptor(GameCore::PlotCoord const&, GameCore::Unit::Instance const*, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Unit::Instance const*, unsigned int)@plt>
    0x2ca69bb: test   rax,rax
    0x2ca69be: je     2ca69d2
    0x2ca69c0: lea    rdi,[rsp+0x60]
    0x2ca69c5: mov    esi,0x2
    0x2ca69ca: mov    rdx,rax
    0x2ca69cd: call   1ef2640 <GameCore::Combat::Results::SetUnit(GameCore::Combat::CombatMemberTypes, GameCore::Unit::Instance*)@plt>
    0x2ca69d2: mov    rdi,r15
    0x2ca69d5: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2ca69da: lea    rdi,[rsp+0x8]
    0x2ca69df: mov    esi,0x0
    0x2ca69e4: mov    edx,0xffffffff
    0x2ca69e9: mov    r9d,0x40
    0x2ca69ef: mov    ecx,eax
    0x2ca69f1: mov    r8,r15
    0x2ca69f4: call   1e7f510 <GameCore::Combat::Manager::GetBestAntiAir(GameCore::PlotCoord const&, GameCore::Unit::Instance const*, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Unit::Instance const*, unsigned int)@plt>
    0x2ca69f9: test   rax,rax
    0x2ca69fc: je     2ca6a10
    0x2ca69fe: lea    rdi,[rsp+0x60]
    0x2ca6a03: mov    esi,0x3
    0x2ca6a08: mov    rdx,rax
    0x2ca6a0b: call   1ef2640 <GameCore::Combat::Results::SetUnit(GameCore::Combat::CombatMemberTypes, GameCore::Unit::Instance*)@plt>
    0x2ca6a10: test   bl,bl
    0x2ca6a12: je     2ca6a70
    0x2ca6a14: lea    rdi,[rsp+0x60]
    0x2ca6a19: xor    ebx,ebx
    0x2ca6a1b: mov    esi,0x1
    0x2ca6a20: xor    edx,edx
    0x2ca6a22: call   1f58060 <GameCore::Combat::Manager::GenerateCombatResults(GameCore::Combat::Results*, bool, bool)@plt>
    0x2ca6a27: test   al,al
    0x2ca6a29: je     2ca6a72
    0x2ca6a2b: lea    rdi,[rsp+0x8]
    0x2ca6a30: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x2ca6a35: lea    rdi,[rsp+0x60]
    0x2ca6a3a: lea    rsi,[rsp+0x8]
    0x2ca6a3f: call   1f5d230 <GameCore::Combat::Results::Write(Data::TypedVariantMap&)@plt>
    0x2ca6a44: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2ca6a49: mov    rbp,QWORD PTR [rax]
    0x2ca6a4c: lea    rdx,[rsp+0x8]
    0x2ca6a51: xor    ecx,ecx
    0x2ca6a53: mov    rdi,rax
    0x2ca6a56: mov    rsi,r14
    0x2ca6a59: call   QWORD PTR [rbp+0xa8]
    0x2ca6a5f: lea    rdi,[rsp+0x8]
    0x2ca6a64: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x2ca6a69: mov    ebx,0x1
    0x2ca6a6e: jmp    2ca6a72
    0x2ca6a70: xor    ebx,ebx
    0x2ca6a72: lea    rdi,[rsp+0x60]
    0x2ca6a77: call   1f904e0 <GameCore::Combat::Results::~Results()@plt>
    0x2ca6a7c: mov    eax,ebx
    0x2ca6a7e: add    rsp,0x1008
    0x2ca6a85: pop    rbx
    0x2ca6a86: pop    r12
    0x2ca6a88: pop    r13
    0x2ca6a8a: pop    r14
    0x2ca6a8c: pop    r15
    0x2ca6a8e: pop    rbp
    0x2ca6a8f: ret
    0x2ca6a90: jmp    2ca6abf
    0x2ca6a92: jmp    2ca6abf
    0x2ca6a94: jmp    2ca6abf
    0x2ca6a96: jmp    2ca6abf
    0x2ca6a98: jmp    2ca6abf
    0x2ca6a9a: jmp    2ca6abf
    0x2ca6a9c: jmp    2ca6abf
    0x2ca6a9e: jmp    2ca6abf
    0x2ca6aa0: jmp    2ca6abf
    0x2ca6aa2: jmp    2ca6abf
    0x2ca6aa4: mov    rbx,rax
    0x2ca6aa7: lea    rdi,[rsp+0x8]
    0x2ca6aac: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x2ca6ab1: jmp    2ca6ac2
    0x2ca6ab3: jmp    2ca6abf
    0x2ca6ab5: jmp    2ca6abf
    0x2ca6ab7: jmp    2ca6abf
    0x2ca6ab9: jmp    2ca6abf
    0x2ca6abb: jmp    2ca6abf
    0x2ca6abd: jmp    2ca6abf
    0x2ca6abf: mov    rbx,rax
    0x2ca6ac2: lea    rdi,[rsp+0x60]
    0x2ca6ac7: call   1f904e0 <GameCore::Combat::Results::~Results()@plt>
    0x2ca6acc: mov    rdi,rbx
    0x2ca6acf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2ca6600";
}
// XP2 pending 0x2ca6ae0
int32 GameCore::Lua::ICombatManager::lGenerateCombatResults(lua_State * L) {
    /* XP2 assembly
    0x2ca6ae0: push   rbp
    0x2ca6ae1: push   r15
    0x2ca6ae3: push   r14
    0x2ca6ae5: push   r13
    0x2ca6ae7: push   r12
    0x2ca6ae9: push   rbx
    0x2ca6aea: sub    rsp,0x1008
    0x2ca6af1: mov    r14,rdi
    0x2ca6af4: lea    rdi,[rsp+0x60]
    0x2ca6af9: call   1f47560 <GameCore::Combat::Results::Results()@plt>
    0x2ca6afe: mov    rdi,rsp
    0x2ca6b01: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2ca6b06: mov    rsi,rsp
    0x2ca6b09: mov    edx,0x3
    0x2ca6b0e: xor    ecx,ecx
    0x2ca6b10: xor    r8d,r8d
    0x2ca6b13: mov    rdi,r14
    0x2ca6b16: call   1e51eb0 <GameCore::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2ca6b1b: test   al,al
    0x2ca6b1d: je     2ca6b2c
    0x2ca6b1f: lea    rdi,[rsp+0x60]
    0x2ca6b24: mov    rsi,rsp
    0x2ca6b27: call   1f49ae0 <GameCore::Combat::Results::SetLocation(GameCore::PlotCoord const&)@plt>
    0x2ca6b2c: mov    esi,0x1
    0x2ca6b31: mov    rdi,r14
    0x2ca6b34: call   1f17af0 <GameCore::Lua::Utility::GetUnitInstance(lua_State*, int)@plt>
    0x2ca6b39: mov    r12,rax
    0x2ca6b3c: test   r12,r12
    0x2ca6b3f: je     2ca6bf5
    0x2ca6b45: mov    rdi,r12
    0x2ca6b48: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2ca6b4d: mov    edi,eax
    0x2ca6b4f: call   1e0fe80 <GameCore::Context::Globals::GetPlayerVisibility(GameCore::PlayerTypes)@plt>
    0x2ca6b54: mov    r13,rax
    0x2ca6b57: mov    esi,0x2
    0x2ca6b5c: mov    rdi,r14
    0x2ca6b5f: call   1f17af0 <GameCore::Lua::Utility::GetUnitInstance(lua_State*, int)@plt>
    0x2ca6b64: mov    rbx,rax
    0x2ca6b67: test   rbx,rbx
    0x2ca6b6a: je     2ca6cbe
    0x2ca6b70: mov    rdi,r13
    0x2ca6b73: mov    rsi,rbx
    0x2ca6b76: call   1e6a4f0 <GameCore::Map::Player::Visibility::Instance::IsVisible(GameCore::Unit::Instance const*) const@plt>
    0x2ca6b7b: xor    ebp,ebp
    0x2ca6b7d: test   al,al
    0x2ca6b7f: je     2ca6da8
    0x2ca6b85: mov    rdi,r12
    0x2ca6b88: mov    rsi,rbx
    0x2ca6b8b: call   1f561c0 <GameCore::Combat::Manager::GetCombatType(GameCore::Unit::Instance const*, GameCore::Unit::Instance const*)@plt>
    0x2ca6b90: lea    rbp,[rsp+0x60]
    0x2ca6b95: mov    rdi,rbp
    0x2ca6b98: mov    esi,eax
    0x2ca6b9a: call   1e7b4c0 <GameCore::Combat::Results::SetType(GameCore::CombatTypes)@plt>
    0x2ca6b9f: xor    esi,esi
    0x2ca6ba1: mov    rdi,rbp
    0x2ca6ba4: mov    rdx,r12
    0x2ca6ba7: call   1ef2640 <GameCore::Combat::Results::SetUnit(GameCore::Combat::CombatMemberTypes, GameCore::Unit::Instance*)@plt>
    0x2ca6bac: lea    rdi,[rsp+0x60]
    0x2ca6bb1: mov    esi,0x1
    0x2ca6bb6: mov    rdx,rbx
    0x2ca6bb9: call   1ef2640 <GameCore::Combat::Results::SetUnit(GameCore::Combat::CombatMemberTypes, GameCore::Unit::Instance*)@plt>
    0x2ca6bbe: mov    rdi,rsp
    0x2ca6bc1: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2ca6bc6: test   al,al
    0x2ca6bc8: jne    2ca6bdf
    0x2ca6bca: mov    rdi,rbx
    0x2ca6bcd: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2ca6bd2: lea    rdi,[rsp+0x60]
    0x2ca6bd7: mov    rsi,rax
    0x2ca6bda: call   1f49ae0 <GameCore::Combat::Results::SetLocation(GameCore::PlotCoord const&)@plt>
    0x2ca6bdf: lea    rdi,[rsp+0x60]
    0x2ca6be4: mov    esi,0x1
    0x2ca6be9: xor    edx,edx
    0x2ca6beb: call   1f58060 <GameCore::Combat::Manager::GenerateCombatResults(GameCore::Combat::Results*, bool, bool)@plt>
    0x2ca6bf0: jmp    2ca6d5f
    0x2ca6bf5: mov    esi,0x1
    0x2ca6bfa: mov    rdi,r14
    0x2ca6bfd: call   1ee51f0 <GameCore::Lua::Utility::GetDistrictInstance(lua_State*, int)@plt>
    0x2ca6c02: mov    rbx,rax
    0x2ca6c05: xor    ebp,ebp
    0x2ca6c07: test   rbx,rbx
    0x2ca6c0a: je     2ca6da8
    0x2ca6c10: mov    rdi,rbx
    0x2ca6c13: call   1fb8bc8 <GameCore::District::Instance::GetOwner() const@plt>
    0x2ca6c18: mov    edi,eax
    0x2ca6c1a: call   1e0fe80 <GameCore::Context::Globals::GetPlayerVisibility(GameCore::PlayerTypes)@plt>
    0x2ca6c1f: mov    r12,rax
    0x2ca6c22: mov    esi,0x2
    0x2ca6c27: mov    rdi,r14
    0x2ca6c2a: call   1f17af0 <GameCore::Lua::Utility::GetUnitInstance(lua_State*, int)@plt>
    0x2ca6c2f: mov    r15,rax
    0x2ca6c32: test   r15,r15
    0x2ca6c35: je     2ca6da8
    0x2ca6c3b: mov    rdi,r12
    0x2ca6c3e: mov    rsi,r15
    0x2ca6c41: call   1e6a4f0 <GameCore::Map::Player::Visibility::Instance::IsVisible(GameCore::Unit::Instance const*) const@plt>
    0x2ca6c46: test   al,al
    0x2ca6c48: je     2ca6da8
    0x2ca6c4e: mov    rdi,rbx
    0x2ca6c51: mov    rsi,r15
    0x2ca6c54: call   1e75e60 <GameCore::Combat::Manager::GetCombatType(GameCore::District::Instance const*, GameCore::Unit::Instance const*)@plt>
    0x2ca6c59: lea    rbp,[rsp+0x60]
    0x2ca6c5e: mov    rdi,rbp
    0x2ca6c61: mov    esi,eax
    0x2ca6c63: call   1e7b4c0 <GameCore::Combat::Results::SetType(GameCore::CombatTypes)@plt>
    0x2ca6c68: xor    esi,esi
    0x2ca6c6a: mov    rdi,rbp
    0x2ca6c6d: mov    rdx,rbx
    0x2ca6c70: call   1e9a570 <GameCore::Combat::Results::SetDistrict(GameCore::Combat::CombatMemberTypes, GameCore::District::Instance*)@plt>
    0x2ca6c75: lea    rdi,[rsp+0x60]
    0x2ca6c7a: mov    esi,0x1
    0x2ca6c7f: mov    rdx,r15
    0x2ca6c82: call   1ef2640 <GameCore::Combat::Results::SetUnit(GameCore::Combat::CombatMemberTypes, GameCore::Unit::Instance*)@plt>
    0x2ca6c87: mov    rdi,rsp
    0x2ca6c8a: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2ca6c8f: test   al,al
    0x2ca6c91: jne    2ca6ca8
    0x2ca6c93: mov    rdi,r15
    0x2ca6c96: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2ca6c9b: lea    rdi,[rsp+0x60]
    0x2ca6ca0: mov    rsi,rax
    0x2ca6ca3: call   1f49ae0 <GameCore::Combat::Results::SetLocation(GameCore::PlotCoord const&)@plt>
    0x2ca6ca8: lea    rdi,[rsp+0x60]
    0x2ca6cad: mov    esi,0x1
    0x2ca6cb2: xor    edx,edx
    0x2ca6cb4: call   1f58060 <GameCore::Combat::Manager::GenerateCombatResults(GameCore::Combat::Results*, bool, bool)@plt>
    0x2ca6cb9: jmp    2ca6d5f
    0x2ca6cbe: mov    esi,0x2
    0x2ca6cc3: mov    rdi,r14
    0x2ca6cc6: call   1ee51f0 <GameCore::Lua::Utility::GetDistrictInstance(lua_State*, int)@plt>
    0x2ca6ccb: mov    r15,rax
    0x2ca6cce: xor    ebp,ebp
    0x2ca6cd0: test   r15,r15
    0x2ca6cd3: je     2ca6da8
    0x2ca6cd9: mov    rdi,r15
    0x2ca6cdc: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x2ca6ce1: mov    rdi,r13
    0x2ca6ce4: mov    rsi,rax
    0x2ca6ce7: call   1f16c10 <GameCore::Map::Player::Visibility::Instance::IsVisible(GameCore::PlotCoord const&) const@plt>
    0x2ca6cec: test   al,al
    0x2ca6cee: je     2ca6da8
    0x2ca6cf4: mov    rdi,r12
    0x2ca6cf7: mov    rsi,r15
    0x2ca6cfa: call   1f92860 <GameCore::Combat::Manager::GetCombatType(GameCore::Unit::Instance const*, GameCore::District::Instance const*)@plt>
    0x2ca6cff: lea    rbx,[rsp+0x60]
    0x2ca6d04: mov    rdi,rbx
    0x2ca6d07: mov    esi,eax
    0x2ca6d09: call   1e7b4c0 <GameCore::Combat::Results::SetType(GameCore::CombatTypes)@plt>
    0x2ca6d0e: xor    esi,esi
    0x2ca6d10: mov    rdi,rbx
    0x2ca6d13: mov    rdx,r12
    0x2ca6d16: call   1ef2640 <GameCore::Combat::Results::SetUnit(GameCore::Combat::CombatMemberTypes, GameCore::Unit::Instance*)@plt>
    0x2ca6d1b: lea    rdi,[rsp+0x60]
    0x2ca6d20: mov    esi,0x1
    0x2ca6d25: mov    rdx,r15
    0x2ca6d28: call   1e9a570 <GameCore::Combat::Results::SetDistrict(GameCore::Combat::CombatMemberTypes, GameCore::District::Instance*)@plt>
    0x2ca6d2d: mov    rdi,rsp
    0x2ca6d30: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2ca6d35: test   al,al
    0x2ca6d37: jne    2ca6d4e
    0x2ca6d39: mov    rdi,r15
    0x2ca6d3c: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x2ca6d41: lea    rdi,[rsp+0x60]
    0x2ca6d46: mov    rsi,rax
    0x2ca6d49: call   1f49ae0 <GameCore::Combat::Results::SetLocation(GameCore::PlotCoord const&)@plt>
    0x2ca6d4e: lea    rdi,[rsp+0x60]
    0x2ca6d53: mov    esi,0x1
    0x2ca6d58: xor    edx,edx
    0x2ca6d5a: call   1f58060 <GameCore::Combat::Manager::GenerateCombatResults(GameCore::Combat::Results*, bool, bool)@plt>
    0x2ca6d5f: xor    ebp,ebp
    0x2ca6d61: test   al,al
    0x2ca6d63: je     2ca6da8
    0x2ca6d65: lea    rdi,[rsp+0x8]
    0x2ca6d6a: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x2ca6d6f: lea    rdi,[rsp+0x60]
    0x2ca6d74: lea    rsi,[rsp+0x8]
    0x2ca6d79: call   1f5d230 <GameCore::Combat::Results::Write(Data::TypedVariantMap&)@plt>
    0x2ca6d7e: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2ca6d83: mov    rbp,QWORD PTR [rax]
    0x2ca6d86: lea    rdx,[rsp+0x8]
    0x2ca6d8b: xor    ecx,ecx
    0x2ca6d8d: mov    rdi,rax
    0x2ca6d90: mov    rsi,r14
    0x2ca6d93: call   QWORD PTR [rbp+0xa8]
    0x2ca6d99: lea    rdi,[rsp+0x8]
    0x2ca6d9e: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x2ca6da3: mov    ebp,0x1
    0x2ca6da8: lea    rdi,[rsp+0x60]
    0x2ca6dad: call   1f904e0 <GameCore::Combat::Results::~Results()@plt>
    0x2ca6db2: mov    eax,ebp
    0x2ca6db4: add    rsp,0x1008
    0x2ca6dbb: pop    rbx
    0x2ca6dbc: pop    r12
    0x2ca6dbe: pop    r13
    0x2ca6dc0: pop    r14
    0x2ca6dc2: pop    r15
    0x2ca6dc4: pop    rbp
    0x2ca6dc5: ret
    0x2ca6dc6: jmp    2ca6deb
    0x2ca6dc8: mov    rbx,rax
    0x2ca6dcb: lea    rdi,[rsp+0x8]
    0x2ca6dd0: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x2ca6dd5: jmp    2ca6dee
    0x2ca6dd7: jmp    2ca6deb
    0x2ca6dd9: jmp    2ca6deb
    0x2ca6ddb: jmp    2ca6deb
    0x2ca6ddd: jmp    2ca6deb
    0x2ca6ddf: jmp    2ca6deb
    0x2ca6de1: jmp    2ca6deb
    0x2ca6de3: jmp    2ca6deb
    0x2ca6de5: jmp    2ca6deb
    0x2ca6de7: jmp    2ca6deb
    0x2ca6de9: jmp    2ca6deb
    0x2ca6deb: mov    rbx,rax
    0x2ca6dee: lea    rdi,[rsp+0x60]
    0x2ca6df3: call   1f904e0 <GameCore::Combat::Results::~Results()@plt>
    0x2ca6df8: mov    rdi,rbx
    0x2ca6dfb: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2ca6ae0";
}
// XP2 pending 0x2ca6e00
int32 GameCore::Lua::ICombatManager::lGetBestDefender(lua_State * L) {
    /* XP2 assembly
    0x2ca6e00: push   rbp
    0x2ca6e01: push   r15
    0x2ca6e03: push   r14
    0x2ca6e05: push   r13
    0x2ca6e07: push   r12
    0x2ca6e09: push   rbx
    0x2ca6e0a: push   rax
    0x2ca6e0b: mov    r15,rdi
    0x2ca6e0e: mov    esi,0x1
    0x2ca6e13: call   1f17af0 <GameCore::Lua::Utility::GetUnitInstance(lua_State*, int)@plt>
    0x2ca6e18: mov    r12,rax
    0x2ca6e1b: mov    esi,0x1
    0x2ca6e20: mov    rdi,r15
    0x2ca6e23: call   1ee9aa0 <GameCore::Lua::Utility::GetCityInstance(lua_State*, int)@plt>
    0x2ca6e28: test   rax,rax
    0x2ca6e2b: je     2ca6e37
    0x2ca6e2d: mov    rdi,rax
    0x2ca6e30: call   1e3de70 <GameCore::City::Instance::GetDistrict() const@plt>
    0x2ca6e35: jmp    2ca6e44
    0x2ca6e37: mov    esi,0x1
    0x2ca6e3c: mov    rdi,r15
    0x2ca6e3f: call   1ee51f0 <GameCore::Lua::Utility::GetDistrictInstance(lua_State*, int)@plt>
    0x2ca6e44: mov    r14,rax
    0x2ca6e47: test   r12,r12
    0x2ca6e4a: je     2ca6ea0
    0x2ca6e4c: mov    rdi,r12
    0x2ca6e4f: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2ca6e54: mov    r13d,eax
    0x2ca6e57: mov    rbp,rsp
    0x2ca6e5a: mov    rdi,rbp
    0x2ca6e5d: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2ca6e62: xor    ebx,ebx
    0x2ca6e64: mov    edx,0x2
    0x2ca6e69: xor    ecx,ecx
    0x2ca6e6b: xor    r8d,r8d
    0x2ca6e6e: mov    rdi,r15
    0x2ca6e71: mov    rsi,rbp
    0x2ca6e74: call   1e51eb0 <GameCore::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2ca6e79: test   al,al
    0x2ca6e7b: je     2ca6e99
    0x2ca6e7d: mov    rdi,rsp
    0x2ca6e80: mov    esi,0xffffffff
    0x2ca6e85: mov    r8d,0x8
    0x2ca6e8b: mov    edx,r13d
    0x2ca6e8e: mov    rcx,r12
    0x2ca6e91: call   1ee2ad0 <GameCore::Combat::Manager::GetBestDefender(GameCore::PlotCoord const&, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Unit::Instance const*, unsigned int)@plt>
    0x2ca6e96: mov    rbx,rax
    0x2ca6e99: test   r14,r14
    0x2ca6e9c: jne    2ca6ea7
    0x2ca6e9e: jmp    2ca6eeb
    0x2ca6ea0: xor    ebx,ebx
    0x2ca6ea2: test   r14,r14
    0x2ca6ea5: je     2ca6eeb
    0x2ca6ea7: mov    rdi,r14
    0x2ca6eaa: call   1fb8bc8 <GameCore::District::Instance::GetOwner() const@plt>
    0x2ca6eaf: mov    rbp,rsp
    0x2ca6eb2: mov    rdi,rbp
    0x2ca6eb5: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2ca6eba: mov    edx,0x2
    0x2ca6ebf: xor    ecx,ecx
    0x2ca6ec1: xor    r8d,r8d
    0x2ca6ec4: mov    rdi,r15
    0x2ca6ec7: mov    rsi,rbp
    0x2ca6eca: call   1e51eb0 <GameCore::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2ca6ecf: test   al,al
    0x2ca6ed1: je     2ca6eeb
    0x2ca6ed3: mov    rdi,rsp
    0x2ca6ed6: mov    esi,0xffffffff
    0x2ca6edb: mov    ecx,0x8
    0x2ca6ee0: mov    rdx,r14
    0x2ca6ee3: call   1ebc240 <GameCore::Combat::Manager::GetBestDefender(GameCore::PlotCoord const&, GameCore::PlayerTypes, GameCore::District::Instance const*, unsigned int)@plt>
    0x2ca6ee8: mov    rbx,rax
    0x2ca6eeb: test   rbx,rbx
    0x2ca6eee: je     2ca6f1b
    0x2ca6ef0: mov    rdi,rbx
    0x2ca6ef3: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2ca6ef8: mov    rdi,r15
    0x2ca6efb: mov    esi,eax
    0x2ca6efd: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ca6f02: mov    rdi,rbx
    0x2ca6f05: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2ca6f0a: mov    rdi,r15
    0x2ca6f0d: mov    esi,eax
    0x2ca6f0f: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ca6f14: mov    eax,0x2
    0x2ca6f19: jmp    2ca6f1d
    0x2ca6f1b: xor    eax,eax
    0x2ca6f1d: add    rsp,0x8
    0x2ca6f21: pop    rbx
    0x2ca6f22: pop    r12
    0x2ca6f24: pop    r13
    0x2ca6f26: pop    r14
    0x2ca6f28: pop    r15
    0x2ca6f2a: pop    rbp
    0x2ca6f2b: ret
    */
    throw "TODO: reconstruct 0x2ca6e00";
}
// XP2 pending 0x2ca6f30
int32 GameCore::Lua::ICombatManager::lGetBestInterceptor(lua_State * L) {
    /* XP2 assembly
    0x2ca6f30: push   rbp
    0x2ca6f31: push   r15
    0x2ca6f33: push   r14
    0x2ca6f35: push   r12
    0x2ca6f37: push   rbx
    0x2ca6f38: sub    rsp,0x10
    0x2ca6f3c: mov    r14,rdi
    0x2ca6f3f: mov    esi,0x1
    0x2ca6f44: call   1f17af0 <GameCore::Lua::Utility::GetUnitInstance(lua_State*, int)@plt>
    0x2ca6f49: mov    rbx,rax
    0x2ca6f4c: test   rbx,rbx
    0x2ca6f4f: je     2ca6fda
    0x2ca6f55: mov    rdi,rbx
    0x2ca6f58: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2ca6f5d: mov    r12d,eax
    0x2ca6f60: lea    rbp,[rsp+0x8]
    0x2ca6f65: mov    rdi,rbp
    0x2ca6f68: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2ca6f6d: xor    r15d,r15d
    0x2ca6f70: mov    edx,0x2
    0x2ca6f75: xor    ecx,ecx
    0x2ca6f77: xor    r8d,r8d
    0x2ca6f7a: mov    rdi,r14
    0x2ca6f7d: mov    rsi,rbp
    0x2ca6f80: call   1e51eb0 <GameCore::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2ca6f85: test   al,al
    0x2ca6f87: je     2ca6fdd
    0x2ca6f89: lea    rdi,[rsp+0x8]
    0x2ca6f8e: mov    esi,0x0
    0x2ca6f93: mov    edx,0xffffffff
    0x2ca6f98: xor    r9d,r9d
    0x2ca6f9b: mov    ecx,r12d
    0x2ca6f9e: mov    r8,rbx
    0x2ca6fa1: call   1edf110 <GameCore::Combat::Manager::GetBestInterceptor(GameCore::PlotCoord const&, GameCore::Unit::Instance const*, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Unit::Instance const*, unsigned int)@plt>
    0x2ca6fa6: mov    rbx,rax
    0x2ca6fa9: test   rbx,rbx
    0x2ca6fac: je     2ca6fdd
    0x2ca6fae: mov    rdi,rbx
    0x2ca6fb1: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2ca6fb6: mov    rdi,r14
    0x2ca6fb9: mov    esi,eax
    0x2ca6fbb: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ca6fc0: mov    rdi,rbx
    0x2ca6fc3: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2ca6fc8: mov    rdi,r14
    0x2ca6fcb: mov    esi,eax
    0x2ca6fcd: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ca6fd2: mov    r15d,0x2
    0x2ca6fd8: jmp    2ca6fdd
    0x2ca6fda: xor    r15d,r15d
    0x2ca6fdd: mov    eax,r15d
    0x2ca6fe0: add    rsp,0x10
    0x2ca6fe4: pop    rbx
    0x2ca6fe5: pop    r12
    0x2ca6fe7: pop    r14
    0x2ca6fe9: pop    r15
    0x2ca6feb: pop    rbp
    0x2ca6fec: ret
    */
    throw "TODO: reconstruct 0x2ca6f30";
}
// XP2 pending 0x2ca6ff0
int32 GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State * L) {
    /* XP2 assembly
    0x2ca6ff0: push   rbp
    0x2ca6ff1: push   r15
    0x2ca6ff3: push   r14
    0x2ca6ff5: push   r13
    0x2ca6ff7: push   r12
    0x2ca6ff9: push   rbx
    0x2ca6ffa: sub    rsp,0xd8
    0x2ca7001: mov    r14,rdi
    0x2ca7004: mov    esi,0x4
    0x2ca7009: mov    edx,0xffffffff
    0x2ca700e: call   1e0f070 <luaL_optinteger(lua_State*, int, int)@plt>
    0x2ca7013: mov    r13d,eax
    0x2ca7016: lea    rbx,[rsp+0x18]
    0x2ca701b: mov    rdi,rbx
    0x2ca701e: call   1e99540 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2ca7023: mov    esi,0x40
    0x2ca7028: mov    rdi,rbx
    0x2ca702b: call   1f3f360 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x2ca7030: cmp    r13d,0xffffffff
    0x2ca7034: je     2ca705f
    0x2ca7036: mov    esi,0x1
    0x2ca703b: mov    rdi,r14
    0x2ca703e: call   1f17af0 <GameCore::Lua::Utility::GetUnitInstance(lua_State*, int)@plt>
    0x2ca7043: mov    r12,rax
    0x2ca7046: test   r12,r12
    0x2ca7049: je     2ca718c
    0x2ca704f: mov    rdi,r12
    0x2ca7052: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2ca7057: mov    r15d,eax
    0x2ca705a: jmp    2ca7192
    0x2ca705f: mov    esi,0x1
    0x2ca7064: mov    rdi,r14
    0x2ca7067: call   1f17af0 <GameCore::Lua::Utility::GetUnitInstance(lua_State*, int)@plt>
    0x2ca706c: mov    rbp,rax
    0x2ca706f: test   rbp,rbp
    0x2ca7072: je     2ca7534
    0x2ca7078: mov    rdi,rbp
    0x2ca707b: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2ca7080: mov    r15d,eax
    0x2ca7083: lea    rdi,[rsp+0x58]
    0x2ca7088: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2ca708d: lea    rsi,[rsp+0x58]
    0x2ca7092: mov    edx,0x2
    0x2ca7097: xor    ecx,ecx
    0x2ca7099: xor    r8d,r8d
    0x2ca709c: mov    rdi,r14
    0x2ca709f: call   1e51eb0 <GameCore::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2ca70a4: test   al,al
    0x2ca70a6: je     2ca7843
    0x2ca70ac: lea    rdi,[rsp+0x58]
    0x2ca70b1: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2ca70b6: test   al,al
    0x2ca70b8: je     2ca7843
    0x2ca70be: mov    rdi,rbp
    0x2ca70c1: call   1e094b0 <GameCore::Unit::Instance::IsCombat() const@plt>
    0x2ca70c6: test   al,al
    0x2ca70c8: je     2ca7843
    0x2ca70ce: mov    edi,r15d
    0x2ca70d1: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2ca70d6: mov    r13,rax
    0x2ca70d9: lea    rdi,[rsp+0x58]
    0x2ca70de: call   1ec3920 <GameCore::Combat::Manager::GetDefensibleDistrict(GameCore::PlotCoord const&)@plt>
    0x2ca70e3: mov    r12,rax
    0x2ca70e6: test   r12,r12
    0x2ca70e9: je     2ca7702
    0x2ca70ef: cmp    r15d,0xffffffff
    0x2ca70f3: je     2ca7843
    0x2ca70f9: mov    rdi,r12
    0x2ca70fc: call   1fb8bc8 <GameCore::District::Instance::GetOwner() const@plt>
    0x2ca7101: cmp    r15d,eax
    0x2ca7104: je     2ca7843
    0x2ca710a: mov    rdi,r13
    0x2ca710d: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2ca7112: mov    rbp,rax
    0x2ca7115: mov    rdi,r12
    0x2ca7118: call   1fb8bc8 <GameCore::District::Instance::GetOwner() const@plt>
    0x2ca711d: mov    QWORD PTR [rsp],0x0
    0x2ca7125: mov    edx,0x4396d725
    0x2ca712a: xor    ecx,ecx
    0x2ca712c: xor    r8d,r8d
    0x2ca712f: mov    r9d,0xffffffff
    0x2ca7135: mov    rdi,rbp
    0x2ca7138: mov    esi,eax
    0x2ca713a: call   1eabcc0 <GameCore::Player::Diplomacy::CanDeclareWarOn(GameCore::PlayerTypes, GameCore::WarTypes, bool, bool, int, Data::TypedVariantMap*) const@plt>
    0x2ca713f: test   al,al
    0x2ca7141: je     2ca7843
    0x2ca7147: mov    rdi,r13
    0x2ca714a: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2ca714f: mov    rbx,rax
    0x2ca7152: mov    rdi,r12
    0x2ca7155: call   1fb8bc8 <GameCore::District::Instance::GetOwner() const@plt>
    0x2ca715a: mov    rdi,rbx
    0x2ca715d: mov    esi,eax
    0x2ca715f: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x2ca7164: test   al,al
    0x2ca7166: jne    2ca7843
    0x2ca716c: mov    rdi,r12
    0x2ca716f: call   1fb8bc8 <GameCore::District::Instance::GetOwner() const@plt>
    0x2ca7174: mov    DWORD PTR [rsp+0x8],eax
    0x2ca7178: lea    rdi,[rsp+0x18]
    0x2ca717d: lea    rsi,[rsp+0x8]
    0x2ca7182: call   1e11d20 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::PlayerTypes&&)@plt>
    0x2ca7187: jmp    2ca7843
    0x2ca718c: mov    r15d,0xffffffff
    0x2ca7192: mov    esi,0x1
    0x2ca7197: mov    rdi,r14
    0x2ca719a: call   1ee51f0 <GameCore::Lua::Utility::GetDistrictInstance(lua_State*, int)@plt>
    0x2ca719f: mov    rbx,rax
    0x2ca71a2: test   rbx,rbx
    0x2ca71a5: je     2ca71b2
    0x2ca71a7: mov    rdi,rbx
    0x2ca71aa: call   1fb8bc8 <GameCore::District::Instance::GetOwner() const@plt>
    0x2ca71af: mov    r15d,eax
    0x2ca71b2: mov    esi,0x1
    0x2ca71b7: mov    rdi,r14
    0x2ca71ba: call   1ee9aa0 <GameCore::Lua::Utility::GetCityInstance(lua_State*, int)@plt>
    0x2ca71bf: mov    rbp,rax
    0x2ca71c2: test   rbp,rbp
    0x2ca71c5: je     2ca71d2
    0x2ca71c7: mov    rdi,rbp
    0x2ca71ca: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2ca71cf: mov    r15d,eax
    0x2ca71d2: mov    edi,r15d
    0x2ca71d5: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2ca71da: mov    QWORD PTR [rsp+0x30],rax
    0x2ca71df: mov    QWORD PTR [rsp+0x48],rbp
    0x2ca71e4: lea    rdi,[rsp+0x8]
    0x2ca71e9: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2ca71ee: lea    rsi,[rsp+0x8]
    0x2ca71f3: mov    edx,0x2
    0x2ca71f8: mov    ecx,0x1
    0x2ca71fd: xor    r8d,r8d
    0x2ca7200: mov    rdi,r14
    0x2ca7203: call   1e51eb0 <GameCore::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2ca7208: test   al,al
    0x2ca720a: je     2ca7843
    0x2ca7210: lea    rdi,[rsp+0x8]
    0x2ca7215: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2ca721a: test   al,al
    0x2ca721c: je     2ca7843
    0x2ca7222: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2ca7227: mov    rbp,rax
    0x2ca722a: call   1f62f10 <GameCore::Definitions::GetWMDDefinitions()@plt>
    0x2ca722f: mov    rdi,rax
    0x2ca7232: mov    esi,r13d
    0x2ca7235: call   1e57b20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::At(unsigned int) const@plt>
    0x2ca723a: test   rax,rax
    0x2ca723d: je     2ca7843
    0x2ca7243: mov    r13,rbp
    0x2ca7246: mov    QWORD PTR [rsp+0x50],rbx
    0x2ca724b: mov    rdi,rax
    0x2ca724e: call   1eba730 <GameCore::Definition::WMD::GetBlastRadius() const@plt>
    0x2ca7253: mov    ebx,eax
    0x2ca7255: lea    rdi,[rsp+0x58]
    0x2ca725a: call   1f3d5f0 <Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 8u, 51u, 0u> >::Vector()@plt>
    0x2ca725f: lea    rbp,[rsp+0xa0]
    0x2ca7267: lea    rsi,[rsp+0x58]
    0x2ca726c: mov    rdi,rbp
    0x2ca726f: call   2ca8040 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0, void>(GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0)>
    0x2ca7274: lea    rsi,[rsp+0x8]
    0x2ca7279: mov    rdi,r13
    0x2ca727c: mov    edx,ebx
    0x2ca727e: mov    rcx,rbp
    0x2ca7281: call   1f5d740 <GameCore::Map::IInstance::IterateNeighbors(GameCore::PlotCoord const&, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x2ca7286: lea    rdi,[rsp+0xa0]
    0x2ca728e: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x2ca7293: lea    rdi,[rsp+0x58]
    0x2ca7298: call   1eee700 <Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 8u, 51u, 0u> >::size() const@plt>
    0x2ca729d: test   eax,eax
    0x2ca729f: je     2ca7525
    0x2ca72a5: xor    r13d,r13d
    0x2ca72a8: mov    QWORD PTR [rsp+0x40],r12
    0x2ca72ad: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2ca72b2: mov    rbx,rax
    0x2ca72b5: mov    rax,QWORD PTR [rbx]
    0x2ca72b8: mov    rbp,QWORD PTR [rax+0x40]
    0x2ca72bc: lea    rdi,[rsp+0x58]
    0x2ca72c1: mov    rsi,r13
    0x2ca72c4: call   1f3d740 <Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 8u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x2ca72c9: mov    esi,DWORD PTR [rax]
    0x2ca72cb: mov    rdi,rbx
    0x2ca72ce: call   rbp
    0x2ca72d0: mov    rbp,rax
    0x2ca72d3: mov    rdi,rbp
    0x2ca72d6: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2ca72db: cmp    eax,0xffffffff
    0x2ca72de: je     2ca72f1
    0x2ca72e0: mov    rdi,rbp
    0x2ca72e3: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2ca72e8: cmp    eax,r15d
    0x2ca72eb: jne    2ca73fd
    0x2ca72f1: lea    rdi,[rsp+0x10]
    0x2ca72f6: mov    rsi,rbp
    0x2ca72f9: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2ca72fe: test   r12,r12
    0x2ca7301: je     2ca74b0
    0x2ca7307: mov    esi,0xffffffff
    0x2ca730c: mov    r8d,0x8
    0x2ca7312: lea    rdi,[rsp+0x10]
    0x2ca7317: mov    edx,r15d
    0x2ca731a: mov    rcx,r12
    0x2ca731d: call   1ee2ad0 <GameCore::Combat::Manager::GetBestDefender(GameCore::PlotCoord const&, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Unit::Instance const*, unsigned int)@plt>
    0x2ca7322: mov    r12,rax
    0x2ca7325: test   r12,r12
    0x2ca7328: je     2ca7507
    0x2ca732e: mov    rdi,QWORD PTR [rsp+0x30]
    0x2ca7333: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2ca7338: mov    rbx,rax
    0x2ca733b: mov    rdi,r12
    0x2ca733e: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2ca7343: mov    QWORD PTR [rsp],0x0
    0x2ca734b: mov    edx,0x4396d725
    0x2ca7350: xor    ecx,ecx
    0x2ca7352: xor    r8d,r8d
    0x2ca7355: mov    r9d,0xffffffff
    0x2ca735b: mov    rdi,rbx
    0x2ca735e: mov    esi,eax
    0x2ca7360: call   1eabcc0 <GameCore::Player::Diplomacy::CanDeclareWarOn(GameCore::PlayerTypes, GameCore::WarTypes, bool, bool, int, Data::TypedVariantMap*) const@plt>
    0x2ca7365: test   al,al
    0x2ca7367: je     2ca7507
    0x2ca736d: mov    rdi,QWORD PTR [rsp+0x30]
    0x2ca7372: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2ca7377: mov    rbx,rax
    0x2ca737a: mov    rdi,r12
    0x2ca737d: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2ca7382: mov    rdi,rbx
    0x2ca7385: mov    esi,eax
    0x2ca7387: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x2ca738c: test   al,al
    0x2ca738e: jne    2ca7507
    0x2ca7394: lea    rbx,[rsp+0x18]
    0x2ca7399: mov    rdi,rbx
    0x2ca739c: call   1f43c80 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2ca73a1: mov    rbp,rax
    0x2ca73a4: mov    rdi,rbx
    0x2ca73a7: call   1f29740 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2ca73ac: mov    rbx,rax
    0x2ca73af: mov    rdi,r12
    0x2ca73b2: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2ca73b7: cmp    rbp,rbx
    0x2ca73ba: je     2ca73ca
    0x2ca73bc: cmp    DWORD PTR [rbp+0x0],eax
    0x2ca73bf: je     2ca73ca
    0x2ca73c1: add    rbp,0x4
    0x2ca73c5: cmp    rbx,rbp
    0x2ca73c8: jne    2ca73bc
    0x2ca73ca: lea    rdi,[rsp+0x18]
    0x2ca73cf: call   1f29740 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2ca73d4: cmp    rbp,rax
    0x2ca73d7: jne    2ca7507
    0x2ca73dd: mov    rdi,r12
    0x2ca73e0: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2ca73e5: mov    DWORD PTR [rsp+0x3c],eax
    0x2ca73e9: lea    rdi,[rsp+0x18]
    0x2ca73ee: lea    rsi,[rsp+0x3c]
    0x2ca73f3: call   1e11d20 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::PlayerTypes&&)@plt>
    0x2ca73f8: jmp    2ca7507
    0x2ca73fd: mov    rdi,QWORD PTR [rsp+0x30]
    0x2ca7402: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2ca7407: mov    rbx,rax
    0x2ca740a: mov    rdi,rbp
    0x2ca740d: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2ca7412: mov    QWORD PTR [rsp],0x0
    0x2ca741a: mov    edx,0x4396d725
    0x2ca741f: xor    ecx,ecx
    0x2ca7421: xor    r8d,r8d
    0x2ca7424: mov    r9d,0xffffffff
    0x2ca742a: mov    rdi,rbx
    0x2ca742d: mov    esi,eax
    0x2ca742f: call   1eabcc0 <GameCore::Player::Diplomacy::CanDeclareWarOn(GameCore::PlayerTypes, GameCore::WarTypes, bool, bool, int, Data::TypedVariantMap*) const@plt>
    0x2ca7434: test   al,al
    0x2ca7436: je     2ca750c
    0x2ca743c: lea    rbx,[rsp+0x18]
    0x2ca7441: mov    rdi,rbx
    0x2ca7444: call   1f43c80 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2ca7449: mov    r12,rax
    0x2ca744c: mov    rdi,rbx
    0x2ca744f: call   1f29740 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2ca7454: mov    rbx,rax
    0x2ca7457: mov    rdi,rbp
    0x2ca745a: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2ca745f: cmp    r12,rbx
    0x2ca7462: je     2ca747f
    0x2ca7464: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2ca7470: cmp    DWORD PTR [r12],eax
    0x2ca7474: je     2ca747f
    0x2ca7476: add    r12,0x4
    0x2ca747a: cmp    rbx,r12
    0x2ca747d: jne    2ca7470
    0x2ca747f: lea    rdi,[rsp+0x18]
    0x2ca7484: call   1f29740 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2ca7489: cmp    r12,rax
    0x2ca748c: mov    r12,QWORD PTR [rsp+0x40]
    0x2ca7491: jne    2ca750c
    0x2ca7493: mov    rdi,rbp
    0x2ca7496: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2ca749b: mov    DWORD PTR [rsp+0x10],eax
    0x2ca749f: lea    rdi,[rsp+0x18]
    0x2ca74a4: lea    rsi,[rsp+0x10]
    0x2ca74a9: call   1e11d20 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::PlayerTypes&&)@plt>
    0x2ca74ae: jmp    2ca750c
    0x2ca74b0: mov    rdx,QWORD PTR [rsp+0x50]
    0x2ca74b5: test   rdx,rdx
    0x2ca74b8: je     2ca74d6
    0x2ca74ba: mov    esi,0xffffffff
    0x2ca74bf: mov    ecx,0x8
    0x2ca74c4: lea    rdi,[rsp+0x10]
    0x2ca74c9: call   1ebc240 <GameCore::Combat::Manager::GetBestDefender(GameCore::PlotCoord const&, GameCore::PlayerTypes, GameCore::District::Instance const*, unsigned int)@plt>
    0x2ca74ce: mov    r12,rax
    0x2ca74d1: jmp    2ca7325
    0x2ca74d6: cmp    QWORD PTR [rsp+0x48],0x0
    0x2ca74dc: je     2ca7507
    0x2ca74de: mov    rdi,QWORD PTR [rsp+0x48]
    0x2ca74e3: call   1e3de70 <GameCore::City::Instance::GetDistrict() const@plt>
    0x2ca74e8: mov    esi,0xffffffff
    0x2ca74ed: mov    ecx,0x8
    0x2ca74f2: lea    rdi,[rsp+0x10]
    0x2ca74f7: mov    rdx,rax
    0x2ca74fa: call   1ebc240 <GameCore::Combat::Manager::GetBestDefender(GameCore::PlotCoord const&, GameCore::PlayerTypes, GameCore::District::Instance const*, unsigned int)@plt>
    0x2ca74ff: mov    r12,rax
    0x2ca7502: jmp    2ca7325
    0x2ca7507: mov    r12,QWORD PTR [rsp+0x40]
    0x2ca750c: add    r13,0x1
    0x2ca7510: lea    rdi,[rsp+0x58]
    0x2ca7515: call   1eee700 <Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 8u, 51u, 0u> >::size() const@plt>
    0x2ca751a: mov    eax,eax
    0x2ca751c: cmp    r13,rax
    0x2ca751f: jb     2ca72ad
    0x2ca7525: lea    rdi,[rsp+0x58]
    0x2ca752a: call   1efc580 <Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 8u, 51u, 0u> >::~Vector()@plt>
    0x2ca752f: jmp    2ca7843
    0x2ca7534: mov    esi,0x1
    0x2ca7539: mov    rdi,r14
    0x2ca753c: call   1ee51f0 <GameCore::Lua::Utility::GetDistrictInstance(lua_State*, int)@plt>
    0x2ca7541: mov    rbp,rax
    0x2ca7544: test   rbp,rbp
    0x2ca7547: je     2ca7843
    0x2ca754d: mov    rdi,rbp
    0x2ca7550: call   1fb8bc8 <GameCore::District::Instance::GetOwner() const@plt>
    0x2ca7555: mov    r15d,eax
    0x2ca7558: mov    edi,r15d
    0x2ca755b: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2ca7560: mov    r12,rax
    0x2ca7563: lea    rdi,[rsp+0x58]
    0x2ca7568: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2ca756d: lea    rsi,[rsp+0x58]
    0x2ca7572: mov    edx,0x2
    0x2ca7577: xor    ecx,ecx
    0x2ca7579: xor    r8d,r8d
    0x2ca757c: mov    rdi,r14
    0x2ca757f: call   1e51eb0 <GameCore::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2ca7584: test   al,al
    0x2ca7586: je     2ca7843
    0x2ca758c: lea    rdi,[rsp+0x58]
    0x2ca7591: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2ca7596: test   al,al
    0x2ca7598: je     2ca7843
    0x2ca759e: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2ca75a3: mov    rcx,QWORD PTR [rax]
    0x2ca75a6: lea    rsi,[rsp+0x58]
    0x2ca75ab: mov    rdi,rax
    0x2ca75ae: call   QWORD PTR [rcx+0x78]
    0x2ca75b1: mov    rdi,rax
    0x2ca75b4: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2ca75b9: mov    ebx,eax
    0x2ca75bb: mov    DWORD PTR [rsp+0x8],ebx
    0x2ca75bf: cmp    ebx,0xffffffff
    0x2ca75c2: je     2ca7630
    0x2ca75c4: mov    rdi,rbp
    0x2ca75c7: call   1fb8bc8 <GameCore::District::Instance::GetOwner() const@plt>
    0x2ca75cc: cmp    ebx,eax
    0x2ca75ce: je     2ca7630
    0x2ca75d0: mov    edi,DWORD PTR [rsp+0x8]
    0x2ca75d4: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2ca75d9: mov    rdi,r12
    0x2ca75dc: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2ca75e1: mov    esi,DWORD PTR [rsp+0x8]
    0x2ca75e5: mov    QWORD PTR [rsp],0x0
    0x2ca75ed: mov    edx,0x4396d725
    0x2ca75f2: xor    ecx,ecx
    0x2ca75f4: xor    r8d,r8d
    0x2ca75f7: mov    r9d,0xffffffff
    0x2ca75fd: mov    rdi,rax
    0x2ca7600: call   1eabcc0 <GameCore::Player::Diplomacy::CanDeclareWarOn(GameCore::PlayerTypes, GameCore::WarTypes, bool, bool, int, Data::TypedVariantMap*) const@plt>
    0x2ca7605: test   al,al
    0x2ca7607: je     2ca7630
    0x2ca7609: mov    rdi,r12
    0x2ca760c: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2ca7611: mov    esi,DWORD PTR [rsp+0x8]
    0x2ca7615: mov    rdi,rax
    0x2ca7618: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x2ca761d: test   al,al
    0x2ca761f: jne    2ca7630
    0x2ca7621: lea    rdi,[rsp+0x18]
    0x2ca7626: lea    rsi,[rsp+0x8]
    0x2ca762b: call   1f99500 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::PlayerTypes const&)@plt>
    0x2ca7630: lea    rdi,[rsp+0x18]
    0x2ca7635: call   1e9e720 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2ca763a: test   eax,eax
    0x2ca763c: jne    2ca7843
    0x2ca7642: lea    rdi,[rsp+0x58]
    0x2ca7647: mov    esi,0xffffffff
    0x2ca764c: mov    ecx,0x8
    0x2ca7651: mov    rdx,rbp
    0x2ca7654: call   1ebc240 <GameCore::Combat::Manager::GetBestDefender(GameCore::PlotCoord const&, GameCore::PlayerTypes, GameCore::District::Instance const*, unsigned int)@plt>
    0x2ca7659: mov    rbp,rax
    0x2ca765c: cmp    r15d,0xffffffff
    0x2ca7660: je     2ca7843
    0x2ca7666: test   rbp,rbp
    0x2ca7669: je     2ca7843
    0x2ca766f: mov    rdi,rbp
    0x2ca7672: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2ca7677: cmp    r15d,eax
    0x2ca767a: je     2ca7843
    0x2ca7680: mov    rdi,r12
    0x2ca7683: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2ca7688: mov    r15,rax
    0x2ca768b: mov    rdi,rbp
    0x2ca768e: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2ca7693: mov    QWORD PTR [rsp],0x0
    0x2ca769b: mov    edx,0x4396d725
    0x2ca76a0: xor    ecx,ecx
    0x2ca76a2: xor    r8d,r8d
    0x2ca76a5: mov    r9d,0xffffffff
    0x2ca76ab: mov    rdi,r15
    0x2ca76ae: mov    esi,eax
    0x2ca76b0: call   1eabcc0 <GameCore::Player::Diplomacy::CanDeclareWarOn(GameCore::PlayerTypes, GameCore::WarTypes, bool, bool, int, Data::TypedVariantMap*) const@plt>
    0x2ca76b5: test   al,al
    0x2ca76b7: je     2ca7843
    0x2ca76bd: mov    rdi,r12
    0x2ca76c0: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2ca76c5: mov    rbx,rax
    0x2ca76c8: mov    rdi,rbp
    0x2ca76cb: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2ca76d0: mov    rdi,rbx
    0x2ca76d3: mov    esi,eax
    0x2ca76d5: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x2ca76da: test   al,al
    0x2ca76dc: jne    2ca7843
    0x2ca76e2: mov    rdi,rbp
    0x2ca76e5: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2ca76ea: mov    DWORD PTR [rsp+0x10],eax
    0x2ca76ee: lea    rdi,[rsp+0x18]
    0x2ca76f3: lea    rsi,[rsp+0x10]
    0x2ca76f8: call   1e11d20 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::PlayerTypes&&)@plt>
    0x2ca76fd: jmp    2ca7843
    0x2ca7702: mov    rdi,rbp
    0x2ca7705: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2ca770a: lea    rdi,[rsp+0x58]
    0x2ca770f: mov    esi,0xffffffff
    0x2ca7714: mov    r8d,0x8
    0x2ca771a: mov    edx,eax
    0x2ca771c: mov    rcx,rbp
    0x2ca771f: call   1ee2ad0 <GameCore::Combat::Manager::GetBestDefender(GameCore::PlotCoord const&, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Unit::Instance const*, unsigned int)@plt>
    0x2ca7724: mov    r12,rax
    0x2ca7727: test   r12,r12
    0x2ca772a: je     2ca77fc
    0x2ca7730: mov    rdi,rbp
    0x2ca7733: mov    rsi,r12
    0x2ca7736: call   1f561c0 <GameCore::Combat::Manager::GetCombatType(GameCore::Unit::Instance const*, GameCore::Unit::Instance const*)@plt>
    0x2ca773b: mov    ebx,eax
    0x2ca773d: cmp    ebx,0x5e2f7468
    0x2ca7743: je     2ca7843
    0x2ca7749: call   1fa03a0 <GameCore::Rules::Combat::Get()@plt>
    0x2ca774e: mov    rdi,rax
    0x2ca7751: mov    rsi,rbp
    0x2ca7754: mov    rdx,r12
    0x2ca7757: mov    ecx,ebx
    0x2ca7759: call   1f68a10 <GameCore::Rules::Combat::Instance::CanAttackTarget(GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::CombatTypes)@plt>
    0x2ca775e: cmp    r15d,0xffffffff
    0x2ca7762: setne  cl
    0x2ca7765: and    cl,al
    0x2ca7767: cmp    cl,0x1
    0x2ca776a: jne    2ca7843
    0x2ca7770: mov    rdi,r12
    0x2ca7773: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2ca7778: cmp    r15d,eax
    0x2ca777b: je     2ca7843
    0x2ca7781: mov    rdi,r13
    0x2ca7784: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2ca7789: mov    rbp,rax
    0x2ca778c: mov    rdi,r12
    0x2ca778f: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2ca7794: mov    QWORD PTR [rsp],0x0
    0x2ca779c: mov    edx,0x4396d725
    0x2ca77a1: xor    ecx,ecx
    0x2ca77a3: xor    r8d,r8d
    0x2ca77a6: mov    r9d,0xffffffff
    0x2ca77ac: mov    rdi,rbp
    0x2ca77af: mov    esi,eax
    0x2ca77b1: call   1eabcc0 <GameCore::Player::Diplomacy::CanDeclareWarOn(GameCore::PlayerTypes, GameCore::WarTypes, bool, bool, int, Data::TypedVariantMap*) const@plt>
    0x2ca77b6: test   al,al
    0x2ca77b8: je     2ca7843
    0x2ca77be: mov    rdi,r13
    0x2ca77c1: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2ca77c6: mov    rbx,rax
    0x2ca77c9: mov    rdi,r12
    0x2ca77cc: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2ca77d1: mov    rdi,rbx
    0x2ca77d4: mov    esi,eax
    0x2ca77d6: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x2ca77db: test   al,al
    0x2ca77dd: jne    2ca7843
    0x2ca77df: mov    rdi,r12
    0x2ca77e2: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2ca77e7: mov    DWORD PTR [rsp+0x8],eax
    0x2ca77eb: lea    rdi,[rsp+0x18]
    0x2ca77f0: lea    rsi,[rsp+0x8]
    0x2ca77f5: call   1e11d20 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::PlayerTypes&&)@plt>
    0x2ca77fa: jmp    2ca7843
    0x2ca77fc: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2ca7801: mov    rcx,QWORD PTR [rax]
    0x2ca7804: lea    rsi,[rsp+0x58]
    0x2ca7809: mov    rdi,rax
    0x2ca780c: call   QWORD PTR [rcx+0x78]
    0x2ca780f: mov    rdi,rax
    0x2ca7812: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2ca7817: mov    DWORD PTR [rsp+0x8],eax
    0x2ca781b: cmp    eax,0xffffffff
    0x2ca781e: je     2ca7843
    0x2ca7820: mov    edi,eax
    0x2ca7822: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2ca7827: mov    r15,rax
    0x2ca782a: mov    ebx,DWORD PTR [rsp+0x8]
    0x2ca782e: cmp    ebx,0xffffffff
    0x2ca7831: je     2ca7843
    0x2ca7833: mov    rdi,rbp
    0x2ca7836: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2ca783b: cmp    ebx,eax
    0x2ca783d: jne    2ca78c7
    0x2ca7843: lea    rdi,[rsp+0x18]
    0x2ca7848: call   1e9e720 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2ca784d: xor    edx,edx
    0x2ca784f: mov    rdi,r14
    0x2ca7852: mov    esi,eax
    0x2ca7854: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ca7859: lea    rbx,[rsp+0x18]
    0x2ca785e: mov    rdi,rbx
    0x2ca7861: call   1f43c80 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2ca7866: mov    rbp,rax
    0x2ca7869: mov    rdi,rbx
    0x2ca786c: call   1f29740 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2ca7871: mov    r15,rax
    0x2ca7874: cmp    rbp,r15
    0x2ca7877: je     2ca78a6
    0x2ca7879: mov    ebx,0x1
    0x2ca787e: xchg   ax,ax
    0x2ca7880: mov    esi,DWORD PTR [rbp+0x0]
    0x2ca7883: mov    rdi,r14
    0x2ca7886: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ca788b: mov    esi,0xfffffffe
    0x2ca7890: mov    rdi,r14
    0x2ca7893: mov    edx,ebx
    0x2ca7895: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2ca789a: add    ebx,0x1
    0x2ca789d: add    rbp,0x4
    0x2ca78a1: cmp    r15,rbp
    0x2ca78a4: jne    2ca7880
    0x2ca78a6: lea    rdi,[rsp+0x18]
    0x2ca78ab: call   1fb9248 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2ca78b0: mov    eax,0x1
    0x2ca78b5: add    rsp,0xd8
    0x2ca78bc: pop    rbx
    0x2ca78bd: pop    r12
    0x2ca78bf: pop    r13
    0x2ca78c1: pop    r14
    0x2ca78c3: pop    r15
    0x2ca78c5: pop    rbp
    0x2ca78c6: ret
    0x2ca78c7: mov    rdi,rbp
    0x2ca78ca: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x2ca78cf: cmp    eax,0x1
    0x2ca78d2: jne    2ca791c
    0x2ca78d4: mov    rdi,r13
    0x2ca78d7: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2ca78dc: mov    esi,DWORD PTR [rsp+0x8]
    0x2ca78e0: mov    QWORD PTR [rsp],0x0
    0x2ca78e8: mov    edx,0x4396d725
    0x2ca78ed: xor    ecx,ecx
    0x2ca78ef: xor    r8d,r8d
    0x2ca78f2: mov    r9d,0xffffffff
    0x2ca78f8: mov    rdi,rax
    0x2ca78fb: call   1eabcc0 <GameCore::Player::Diplomacy::CanDeclareWarOn(GameCore::PlayerTypes, GameCore::WarTypes, bool, bool, int, Data::TypedVariantMap*) const@plt>
    0x2ca7900: test   al,al
    0x2ca7902: je     2ca7843
    0x2ca7908: lea    rdi,[rsp+0x18]
    0x2ca790d: lea    rsi,[rsp+0x8]
    0x2ca7912: call   1f99500 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::PlayerTypes const&)@plt>
    0x2ca7917: jmp    2ca7843
    0x2ca791c: mov    rdi,r15
    0x2ca791f: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2ca7924: mov    rdi,rax
    0x2ca7927: call   1fa3460 <GameCore::Player::Diplomacy::CanEnforceBorders() const@plt>
    0x2ca792c: test   al,al
    0x2ca792e: je     2ca7843
    0x2ca7934: mov    rdi,r13
    0x2ca7937: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2ca793c: mov    esi,DWORD PTR [rsp+0x8]
    0x2ca7940: mov    rdi,rax
    0x2ca7943: call   1f39730 <GameCore::Player::Diplomacy::HasOpenBordersFrom(GameCore::PlayerTypes) const@plt>
    0x2ca7948: test   al,al
    0x2ca794a: jne    2ca7843
    0x2ca7950: mov    rdi,r13
    0x2ca7953: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2ca7958: mov    esi,DWORD PTR [rsp+0x8]
    0x2ca795c: mov    QWORD PTR [rsp],0x0
    0x2ca7964: mov    edx,0x4396d725
    0x2ca7969: xor    ecx,ecx
    0x2ca796b: xor    r8d,r8d
    0x2ca796e: mov    r9d,0xffffffff
    0x2ca7974: mov    rdi,rax
    0x2ca7977: call   1eabcc0 <GameCore::Player::Diplomacy::CanDeclareWarOn(GameCore::PlayerTypes, GameCore::WarTypes, bool, bool, int, Data::TypedVariantMap*) const@plt>
    0x2ca797c: test   al,al
    0x2ca797e: je     2ca7843
    0x2ca7984: lea    rdi,[rsp+0x18]
    0x2ca7989: lea    rsi,[rsp+0x8]
    0x2ca798e: call   1f99500 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::PlayerTypes const&)@plt>
    0x2ca7993: jmp    2ca7843
    0x2ca7998: jmp    2ca7a01
    0x2ca799a: jmp    2ca7a01
    0x2ca799c: jmp    2ca7a01
    0x2ca799e: jmp    2ca7a01
    0x2ca79a0: jmp    2ca7a01
    0x2ca79a2: jmp    2ca7a01
    0x2ca79a4: jmp    2ca7a01
    0x2ca79a6: jmp    2ca7a01
    0x2ca79a8: jmp    2ca7a01
    0x2ca79aa: jmp    2ca7a01
    0x2ca79ac: jmp    2ca7a01
    0x2ca79ae: jmp    2ca7a01
    0x2ca79b0: jmp    2ca7a01
    0x2ca79b2: jmp    2ca7a01
    0x2ca79b4: jmp    2ca7a01
    0x2ca79b6: jmp    2ca7a01
    0x2ca79b8: mov    rbx,rax
    0x2ca79bb: lea    rdi,[rsp+0xa0]
    0x2ca79c3: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x2ca79c8: jmp    2ca79f5
    0x2ca79ca: jmp    2ca7a01
    0x2ca79cc: jmp    2ca7a01
    0x2ca79ce: jmp    2ca7a01
    0x2ca79d0: jmp    2ca7a01
    0x2ca79d2: jmp    2ca7a01
    0x2ca79d4: jmp    2ca7a01
    0x2ca79d6: jmp    2ca7a01
    0x2ca79d8: jmp    2ca7a01
    0x2ca79da: jmp    2ca7a01
    0x2ca79dc: jmp    2ca7a01
    0x2ca79de: jmp    2ca7a01
    0x2ca79e0: jmp    2ca7a01
    0x2ca79e2: jmp    2ca7a01
    0x2ca79e4: jmp    2ca7a01
    0x2ca79e6: jmp    2ca79f2
    0x2ca79e8: jmp    2ca79f2
    0x2ca79ea: jmp    2ca79f2
    0x2ca79ec: jmp    2ca79f2
    0x2ca79ee: jmp    2ca79f2
    0x2ca79f0: jmp    2ca79f2
    0x2ca79f2: mov    rbx,rax
    0x2ca79f5: lea    rdi,[rsp+0x58]
    0x2ca79fa: call   1efc580 <Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 8u, 51u, 0u> >::~Vector()@plt>
    0x2ca79ff: jmp    2ca7a04
    0x2ca7a01: mov    rbx,rax
    0x2ca7a04: lea    rdi,[rsp+0x18]
    0x2ca7a09: call   1fb9248 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2ca7a0e: mov    rdi,rbx
    0x2ca7a11: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2ca6ff0";
}
// XP2 pending 0x2ca7a20
int32 GameCore::Lua::ICombatManager::lCanAttackTarget(lua_State * L) {
    /* XP2 assembly
    0x2ca7a20: push   rbp
    0x2ca7a21: push   r15
    0x2ca7a23: push   r14
    0x2ca7a25: push   r13
    0x2ca7a27: push   r12
    0x2ca7a29: push   rbx
    0x2ca7a2a: push   rax
    0x2ca7a2b: mov    rbx,rdi
    0x2ca7a2e: mov    esi,0x1
    0x2ca7a33: call   1f17af0 <GameCore::Lua::Utility::GetUnitInstance(lua_State*, int)@plt>
    0x2ca7a38: mov    r13,rax
    0x2ca7a3b: mov    esi,0x1
    0x2ca7a40: mov    rdi,rbx
    0x2ca7a43: call   1ee51f0 <GameCore::Lua::Utility::GetDistrictInstance(lua_State*, int)@plt>
    0x2ca7a48: mov    QWORD PTR [rsp],rax
    0x2ca7a4c: mov    esi,0x2
    0x2ca7a51: mov    rdi,rbx
    0x2ca7a54: call   1f17af0 <GameCore::Lua::Utility::GetUnitInstance(lua_State*, int)@plt>
    0x2ca7a59: mov    r15,rax
    0x2ca7a5c: mov    esi,0x2
    0x2ca7a61: mov    rdi,rbx
    0x2ca7a64: call   1ee51f0 <GameCore::Lua::Utility::GetDistrictInstance(lua_State*, int)@plt>
    0x2ca7a69: mov    r14,rax
    0x2ca7a6c: mov    esi,0x3
    0x2ca7a71: mov    edx,0xffffffff
    0x2ca7a76: mov    rdi,rbx
    0x2ca7a79: call   1e0f070 <luaL_optinteger(lua_State*, int, int)@plt>
    0x2ca7a7e: mov    ebp,eax
    0x2ca7a80: test   r13,r13
    0x2ca7a83: je     2ca7acd
    0x2ca7a85: test   r15,r15
    0x2ca7a88: je     2ca7ad5
    0x2ca7a8a: call   1fa03a0 <GameCore::Rules::Combat::Get()@plt>
    0x2ca7a8f: mov    rdi,rax
    0x2ca7a92: mov    rsi,r13
    0x2ca7a95: mov    rdx,r15
    0x2ca7a98: mov    ecx,ebp
    0x2ca7a9a: call   1f68a10 <GameCore::Rules::Combat::Instance::CanAttackTarget(GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::CombatTypes)@plt>
    0x2ca7a9f: mov    r12d,eax
    0x2ca7aa2: test   r14,r14
    0x2ca7aa5: je     2ca7add
    0x2ca7aa7: call   1fa03a0 <GameCore::Rules::Combat::Get()@plt>
    0x2ca7aac: mov    rdi,rax
    0x2ca7aaf: mov    rsi,r13
    0x2ca7ab2: mov    rdx,r14
    0x2ca7ab5: mov    r14d,ebp
    0x2ca7ab8: mov    ecx,ebp
    0x2ca7aba: call   1fb02b0 <GameCore::Rules::Combat::Instance::CanAttackTarget(GameCore::Unit::Instance const*, GameCore::District::Instance const*, GameCore::CombatTypes)@plt>
    0x2ca7abf: mov    cl,0x1
    0x2ca7ac1: test   al,al
    0x2ca7ac3: jne    2ca7ac8
    0x2ca7ac5: mov    ecx,r12d
    0x2ca7ac8: mov    r12d,ecx
    0x2ca7acb: jmp    2ca7ae0
    0x2ca7acd: mov    r14d,ebp
    0x2ca7ad0: xor    r12d,r12d
    0x2ca7ad3: jmp    2ca7ae0
    0x2ca7ad5: xor    r12d,r12d
    0x2ca7ad8: test   r14,r14
    0x2ca7adb: jne    2ca7aa7
    0x2ca7add: mov    r14d,ebp
    0x2ca7ae0: mov    rbp,QWORD PTR [rsp]
    0x2ca7ae4: test   rbp,rbp
    0x2ca7ae7: je     2ca7b10
    0x2ca7ae9: test   r15,r15
    0x2ca7aec: je     2ca7b10
    0x2ca7aee: call   1fa03a0 <GameCore::Rules::Combat::Get()@plt>
    0x2ca7af3: mov    rdi,rax
    0x2ca7af6: mov    rsi,rbp
    0x2ca7af9: mov    rdx,r15
    0x2ca7afc: mov    ecx,r14d
    0x2ca7aff: call   1e36530 <GameCore::Rules::Combat::Instance::CanAttackTarget(GameCore::District::Instance const*, GameCore::Unit::Instance const*, GameCore::CombatTypes)@plt>
    0x2ca7b04: mov    cl,0x1
    0x2ca7b06: test   al,al
    0x2ca7b08: jne    2ca7b0d
    0x2ca7b0a: mov    ecx,r12d
    0x2ca7b0d: mov    r12d,ecx
    0x2ca7b10: movzx  esi,r12b
    0x2ca7b14: mov    rdi,rbx
    0x2ca7b17: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ca7b1c: mov    eax,0x1
    0x2ca7b21: add    rsp,0x8
    0x2ca7b25: pop    rbx
    0x2ca7b26: pop    r12
    0x2ca7b28: pop    r13
    0x2ca7b2a: pop    r14
    0x2ca7b2c: pop    r15
    0x2ca7b2e: pop    rbp
    0x2ca7b2f: ret
    */
    throw "TODO: reconstruct 0x2ca7a20";
}
// XP2 pending 0x2ca7b30
int GameCore::Lua::ICombatManager::SimulateAttackInto_Internal(lua_State * L, int iAttacker, int iCombatType, int iPlotLocation, bool bPriorityAttack) {
    /* XP2 assembly
    0x2ca7b30: push   rbp
    0x2ca7b31: push   r15
    0x2ca7b33: push   r14
    0x2ca7b35: push   r13
    0x2ca7b37: push   r12
    0x2ca7b39: push   rbx
    0x2ca7b3a: sub    rsp,0x1008
    0x2ca7b41: mov    DWORD PTR [rsp+0x4],r8d
    0x2ca7b46: mov    r15d,ecx
    0x2ca7b49: mov    ebp,edx
    0x2ca7b4b: mov    ebx,esi
    0x2ca7b4d: mov    r14,rdi
    0x2ca7b50: lea    rdi,[rsp+0x60]
    0x2ca7b55: call   1f47560 <GameCore::Combat::Results::Results()@plt>
    0x2ca7b5a: mov    rdi,r14
    0x2ca7b5d: mov    esi,ebx
    0x2ca7b5f: call   1f17af0 <GameCore::Lua::Utility::GetUnitInstance(lua_State*, int)@plt>
    0x2ca7b64: mov    r13,rax
    0x2ca7b67: mov    rdi,r14
    0x2ca7b6a: mov    esi,ebp
    0x2ca7b6c: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2ca7b71: mov    r12d,eax
    0x2ca7b74: test   r13,r13
    0x2ca7b77: je     2ca7ca7
    0x2ca7b7d: lea    rdi,[rsp+0x60]
    0x2ca7b82: xor    esi,esi
    0x2ca7b84: mov    rdx,r13
    0x2ca7b87: call   1ef2640 <GameCore::Combat::Results::SetUnit(GameCore::Combat::CombatMemberTypes, GameCore::Unit::Instance*)@plt>
    0x2ca7b8c: lea    rdi,[rsp+0x8]
    0x2ca7b91: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2ca7b96: lea    rsi,[rsp+0x8]
    0x2ca7b9b: xor    ecx,ecx
    0x2ca7b9d: xor    r8d,r8d
    0x2ca7ba0: mov    rdi,r14
    0x2ca7ba3: mov    edx,r15d
    0x2ca7ba6: call   1e51eb0 <GameCore::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2ca7bab: test   al,al
    0x2ca7bad: je     2ca7fd6
    0x2ca7bb3: lea    rdi,[rsp+0x8]
    0x2ca7bb8: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2ca7bbd: test   al,al
    0x2ca7bbf: je     2ca7fd6
    0x2ca7bc5: lea    rdi,[rsp+0x60]
    0x2ca7bca: lea    rbx,[rsp+0x8]
    0x2ca7bcf: mov    rsi,rbx
    0x2ca7bd2: call   1f49ae0 <GameCore::Combat::Results::SetLocation(GameCore::PlotCoord const&)@plt>
    0x2ca7bd7: mov    rdi,rbx
    0x2ca7bda: call   1ec3920 <GameCore::Combat::Manager::GetDefensibleDistrict(GameCore::PlotCoord const&)@plt>
    0x2ca7bdf: mov    rbp,rax
    0x2ca7be2: test   rbp,rbp
    0x2ca7be5: je     2ca7bf7
    0x2ca7be7: mov    rdi,rbp
    0x2ca7bea: call   1fb8d68 <GameCore::District::Instance::IsPillaged() const@plt>
    0x2ca7bef: test   al,al
    0x2ca7bf1: je     2ca7df8
    0x2ca7bf7: call   1fa03a0 <GameCore::Rules::Combat::Get()@plt>
    0x2ca7bfc: mov    edx,0x1
    0x2ca7c01: xor    ecx,ecx
    0x2ca7c03: mov    rdi,rax
    0x2ca7c06: mov    rsi,r13
    0x2ca7c09: call   1e2b400 <GameCore::Rules::Combat::Instance::CanAttackDomain(GameCore::Unit::Instance const*, GameCore::DomainTypes, unsigned int)@plt>
    0x2ca7c0e: mov    ebx,eax
    0x2ca7c10: mov    rdi,r13
    0x2ca7c13: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2ca7c18: movzx  ecx,BYTE PTR [rsp+0x4]
    0x2ca7c1d: shl    ecx,0x5
    0x2ca7c20: or     ecx,0x8
    0x2ca7c23: mov    r8d,ecx
    0x2ca7c26: or     r8d,0x10
    0x2ca7c2a: test   bl,bl
    0x2ca7c2c: cmovne r8d,ecx
    0x2ca7c30: lea    rdi,[rsp+0x8]
    0x2ca7c35: mov    esi,0xffffffff
    0x2ca7c3a: mov    edx,eax
    0x2ca7c3c: mov    rcx,r13
    0x2ca7c3f: call   1ee2ad0 <GameCore::Combat::Manager::GetBestDefender(GameCore::PlotCoord const&, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Unit::Instance const*, unsigned int)@plt>
    0x2ca7c44: mov    r15,rax
    0x2ca7c47: test   r15,r15
    0x2ca7c4a: je     2ca7d64
    0x2ca7c50: mov    rdi,r13
    0x2ca7c53: mov    rsi,r15
    0x2ca7c56: call   1f561c0 <GameCore::Combat::Manager::GetCombatType(GameCore::Unit::Instance const*, GameCore::Unit::Instance const*)@plt>
    0x2ca7c5b: mov    ebp,eax
    0x2ca7c5d: cmp    r12d,0xffffffff
    0x2ca7c61: cmovne ebp,r12d
    0x2ca7c65: call   1fa03a0 <GameCore::Rules::Combat::Get()@plt>
    0x2ca7c6a: mov    rdi,rax
    0x2ca7c6d: mov    rsi,r13
    0x2ca7c70: mov    rdx,r15
    0x2ca7c73: mov    ecx,ebp
    0x2ca7c75: call   1f68a10 <GameCore::Rules::Combat::Instance::CanAttackTarget(GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::CombatTypes)@plt>
    0x2ca7c7a: test   al,al
    0x2ca7c7c: je     2ca7d64
    0x2ca7c82: lea    rdi,[rsp+0x60]
    0x2ca7c87: mov    esi,0x1
    0x2ca7c8c: mov    rdx,r15
    0x2ca7c8f: call   1ef2640 <GameCore::Combat::Results::SetUnit(GameCore::Combat::CombatMemberTypes, GameCore::Unit::Instance*)@plt>
    0x2ca7c94: lea    rdi,[rsp+0x60]
    0x2ca7c99: mov    esi,ebp
    0x2ca7c9b: call   1e7b4c0 <GameCore::Combat::Results::SetType(GameCore::CombatTypes)@plt>
    0x2ca7ca0: mov    bl,0x1
    0x2ca7ca2: jmp    2ca7d66
    0x2ca7ca7: mov    rdi,r14
    0x2ca7caa: mov    esi,ebx
    0x2ca7cac: call   1ee51f0 <GameCore::Lua::Utility::GetDistrictInstance(lua_State*, int)@plt>
    0x2ca7cb1: mov    rbx,rax
    0x2ca7cb4: test   rbx,rbx
    0x2ca7cb7: je     2ca7fd6
    0x2ca7cbd: lea    rdi,[rsp+0x60]
    0x2ca7cc2: xor    esi,esi
    0x2ca7cc4: mov    rdx,rbx
    0x2ca7cc7: call   1e9a570 <GameCore::Combat::Results::SetDistrict(GameCore::Combat::CombatMemberTypes, GameCore::District::Instance*)@plt>
    0x2ca7ccc: lea    rdi,[rsp+0x8]
    0x2ca7cd1: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2ca7cd6: lea    rsi,[rsp+0x8]
    0x2ca7cdb: xor    ecx,ecx
    0x2ca7cdd: xor    r8d,r8d
    0x2ca7ce0: mov    rdi,r14
    0x2ca7ce3: mov    edx,r15d
    0x2ca7ce6: call   1e51eb0 <GameCore::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2ca7ceb: test   al,al
    0x2ca7ced: je     2ca7fd6
    0x2ca7cf3: lea    rdi,[rsp+0x8]
    0x2ca7cf8: call   1e32940 <GameCore::TPlotCoord2<int>::operator int*()@plt>
    0x2ca7cfd: test   rax,rax
    0x2ca7d00: je     2ca7fd6
    0x2ca7d06: movzx  ebp,BYTE PTR [rsp+0x4]
    0x2ca7d0b: shl    ebp,0x5
    0x2ca7d0e: or     ebp,0x8
    0x2ca7d11: lea    rdi,[rsp+0x60]
    0x2ca7d16: lea    r15,[rsp+0x8]
    0x2ca7d1b: mov    rsi,r15
    0x2ca7d1e: call   1f49ae0 <GameCore::Combat::Results::SetLocation(GameCore::PlotCoord const&)@plt>
    0x2ca7d23: mov    esi,0xffffffff
    0x2ca7d28: mov    rdi,r15
    0x2ca7d2b: mov    rdx,rbx
    0x2ca7d2e: mov    ecx,ebp
    0x2ca7d30: call   1ebc240 <GameCore::Combat::Manager::GetBestDefender(GameCore::PlotCoord const&, GameCore::PlayerTypes, GameCore::District::Instance const*, unsigned int)@plt>
    0x2ca7d35: mov    rbp,rax
    0x2ca7d38: test   rbp,rbp
    0x2ca7d3b: je     2ca7fd6
    0x2ca7d41: mov    rdi,rbp
    0x2ca7d44: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2ca7d49: mov    r15d,eax
    0x2ca7d4c: mov    rdi,rbx
    0x2ca7d4f: call   1fb8bc8 <GameCore::District::Instance::GetOwner() const@plt>
    0x2ca7d54: cmp    r15d,eax
    0x2ca7d57: jne    2ca7f41
    0x2ca7d5d: xor    ebx,ebx
    0x2ca7d5f: jmp    2ca7f64
    0x2ca7d64: xor    ebx,ebx
    0x2ca7d66: mov    rdi,r13
    0x2ca7d69: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x2ca7d6e: cmp    eax,0x1
    0x2ca7d71: jne    2ca7eec
    0x2ca7d77: mov    rdi,r13
    0x2ca7d7a: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2ca7d7f: lea    rdi,[rsp+0x8]
    0x2ca7d84: mov    edx,0xffffffff
    0x2ca7d89: mov    r9d,0x40
    0x2ca7d8f: mov    rsi,r15
    0x2ca7d92: mov    ecx,eax
    0x2ca7d94: mov    r8,r13
    0x2ca7d97: call   1edf110 <GameCore::Combat::Manager::GetBestInterceptor(GameCore::PlotCoord const&, GameCore::Unit::Instance const*, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Unit::Instance const*, unsigned int)@plt>
    0x2ca7d9c: test   rax,rax
    0x2ca7d9f: je     2ca7db3
    0x2ca7da1: lea    rdi,[rsp+0x60]
    0x2ca7da6: mov    esi,0x2
    0x2ca7dab: mov    rdx,rax
    0x2ca7dae: call   1ef2640 <GameCore::Combat::Results::SetUnit(GameCore::Combat::CombatMemberTypes, GameCore::Unit::Instance*)@plt>
    0x2ca7db3: mov    rdi,r13
    0x2ca7db6: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2ca7dbb: lea    rdi,[rsp+0x8]
    0x2ca7dc0: mov    edx,0xffffffff
    0x2ca7dc5: mov    r9d,0x40
    0x2ca7dcb: mov    rsi,r15
    0x2ca7dce: mov    ecx,eax
    0x2ca7dd0: mov    r8,r13
    0x2ca7dd3: call   1e7f510 <GameCore::Combat::Manager::GetBestAntiAir(GameCore::PlotCoord const&, GameCore::Unit::Instance const*, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Unit::Instance const*, unsigned int)@plt>
    0x2ca7dd8: test   rax,rax
    0x2ca7ddb: je     2ca7eec
    0x2ca7de1: lea    rdi,[rsp+0x60]
    0x2ca7de6: mov    esi,0x3
    0x2ca7deb: mov    rdx,rax
    0x2ca7dee: call   1ef2640 <GameCore::Combat::Results::SetUnit(GameCore::Combat::CombatMemberTypes, GameCore::Unit::Instance*)@plt>
    0x2ca7df3: jmp    2ca7eec
    0x2ca7df8: mov    rdi,rbp
    0x2ca7dfb: call   1fb8bc8 <GameCore::District::Instance::GetOwner() const@plt>
    0x2ca7e00: mov    ebx,eax
    0x2ca7e02: mov    rdi,r13
    0x2ca7e05: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2ca7e0a: cmp    ebx,eax
    0x2ca7e0c: je     2ca7e61
    0x2ca7e0e: mov    rdi,r13
    0x2ca7e11: mov    rsi,rbp
    0x2ca7e14: call   1f92860 <GameCore::Combat::Manager::GetCombatType(GameCore::Unit::Instance const*, GameCore::District::Instance const*)@plt>
    0x2ca7e19: mov    r15d,eax
    0x2ca7e1c: cmp    r12d,0xffffffff
    0x2ca7e20: cmovne r15d,r12d
    0x2ca7e24: call   1fa03a0 <GameCore::Rules::Combat::Get()@plt>
    0x2ca7e29: mov    rdi,rax
    0x2ca7e2c: mov    rsi,r13
    0x2ca7e2f: mov    rdx,rbp
    0x2ca7e32: mov    ecx,r15d
    0x2ca7e35: call   1fb02b0 <GameCore::Rules::Combat::Instance::CanAttackTarget(GameCore::Unit::Instance const*, GameCore::District::Instance const*, GameCore::CombatTypes)@plt>
    0x2ca7e3a: test   al,al
    0x2ca7e3c: je     2ca7e61
    0x2ca7e3e: lea    rdi,[rsp+0x60]
    0x2ca7e43: mov    esi,0x1
    0x2ca7e48: mov    rdx,rbp
    0x2ca7e4b: call   1e9a570 <GameCore::Combat::Results::SetDistrict(GameCore::Combat::CombatMemberTypes, GameCore::District::Instance*)@plt>
    0x2ca7e50: lea    rdi,[rsp+0x60]
    0x2ca7e55: mov    esi,r15d
    0x2ca7e58: call   1e7b4c0 <GameCore::Combat::Results::SetType(GameCore::CombatTypes)@plt>
    0x2ca7e5d: mov    bl,0x1
    0x2ca7e5f: jmp    2ca7e63
    0x2ca7e61: xor    ebx,ebx
    0x2ca7e63: mov    rdi,r13
    0x2ca7e66: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x2ca7e6b: cmp    eax,0x1
    0x2ca7e6e: jne    2ca7eec
    0x2ca7e70: mov    rdi,r13
    0x2ca7e73: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2ca7e78: lea    rdi,[rsp+0x8]
    0x2ca7e7d: mov    esi,0x0
    0x2ca7e82: mov    edx,0xffffffff
    0x2ca7e87: mov    r9d,0x40
    0x2ca7e8d: mov    ecx,eax
    0x2ca7e8f: mov    r8,r13
    0x2ca7e92: call   1edf110 <GameCore::Combat::Manager::GetBestInterceptor(GameCore::PlotCoord const&, GameCore::Unit::Instance const*, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Unit::Instance const*, unsigned int)@plt>
    0x2ca7e97: test   rax,rax
    0x2ca7e9a: je     2ca7eae
    0x2ca7e9c: lea    rdi,[rsp+0x60]
    0x2ca7ea1: mov    esi,0x2
    0x2ca7ea6: mov    rdx,rax
    0x2ca7ea9: call   1ef2640 <GameCore::Combat::Results::SetUnit(GameCore::Combat::CombatMemberTypes, GameCore::Unit::Instance*)@plt>
    0x2ca7eae: mov    rdi,r13
    0x2ca7eb1: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2ca7eb6: lea    rdi,[rsp+0x8]
    0x2ca7ebb: mov    esi,0x0
    0x2ca7ec0: mov    edx,0xffffffff
    0x2ca7ec5: mov    r9d,0x40
    0x2ca7ecb: mov    ecx,eax
    0x2ca7ecd: mov    r8,r13
    0x2ca7ed0: call   1e7f510 <GameCore::Combat::Manager::GetBestAntiAir(GameCore::PlotCoord const&, GameCore::Unit::Instance const*, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Unit::Instance const*, unsigned int)@plt>
    0x2ca7ed5: test   rax,rax
    0x2ca7ed8: je     2ca7eec
    0x2ca7eda: lea    rdi,[rsp+0x60]
    0x2ca7edf: mov    esi,0x3
    0x2ca7ee4: mov    rdx,rax
    0x2ca7ee7: call   1ef2640 <GameCore::Combat::Results::SetUnit(GameCore::Combat::CombatMemberTypes, GameCore::Unit::Instance*)@plt>
    0x2ca7eec: test   bl,bl
    0x2ca7eee: jne    2ca7f24
    0x2ca7ef0: mov    rdi,r13
    0x2ca7ef3: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x2ca7ef8: cmp    eax,0x1
    0x2ca7efb: jne    2ca7fd6
    0x2ca7f01: lea    rbx,[rsp+0x60]
    0x2ca7f06: mov    esi,0x46a0d8c5
    0x2ca7f0b: mov    rdi,rbx
    0x2ca7f0e: call   1e7b4c0 <GameCore::Combat::Results::SetType(GameCore::CombatTypes)@plt>
    0x2ca7f13: mov    esi,0x1
    0x2ca7f18: xor    edx,edx
    0x2ca7f1a: mov    rdi,rbx
    0x2ca7f1d: call   1f58060 <GameCore::Combat::Manager::GenerateCombatResults(GameCore::Combat::Results*, bool, bool)@plt>
    0x2ca7f22: jmp    2ca7f35
    0x2ca7f24: lea    rdi,[rsp+0x60]
    0x2ca7f29: mov    esi,0x1
    0x2ca7f2e: xor    edx,edx
    0x2ca7f30: call   1f58060 <GameCore::Combat::Manager::GenerateCombatResults(GameCore::Combat::Results*, bool, bool)@plt>
    0x2ca7f35: xor    ebx,ebx
    0x2ca7f37: test   al,al
    0x2ca7f39: je     2ca7fd8
    0x2ca7f3f: jmp    2ca7f91
    0x2ca7f41: lea    rdi,[rsp+0x60]
    0x2ca7f46: mov    esi,0x1
    0x2ca7f4b: mov    rdx,rbp
    0x2ca7f4e: call   1ef2640 <GameCore::Combat::Results::SetUnit(GameCore::Combat::CombatMemberTypes, GameCore::Unit::Instance*)@plt>
    0x2ca7f53: lea    rdi,[rsp+0x60]
    0x2ca7f58: mov    esi,0x2ec4ce4d
    0x2ca7f5d: call   1e7b4c0 <GameCore::Combat::Results::SetType(GameCore::CombatTypes)@plt>
    0x2ca7f62: mov    bl,0x1
    0x2ca7f64: lea    rdi,[rsp+0x60]
    0x2ca7f69: mov    esi,0x1
    0x2ca7f6e: mov    rdx,rbp
    0x2ca7f71: call   1ef2640 <GameCore::Combat::Results::SetUnit(GameCore::Combat::CombatMemberTypes, GameCore::Unit::Instance*)@plt>
    0x2ca7f76: test   bl,bl
    0x2ca7f78: je     2ca7fd6
    0x2ca7f7a: lea    rdi,[rsp+0x60]
    0x2ca7f7f: xor    ebx,ebx
    0x2ca7f81: mov    esi,0x1
    0x2ca7f86: xor    edx,edx
    0x2ca7f88: call   1f58060 <GameCore::Combat::Manager::GenerateCombatResults(GameCore::Combat::Results*, bool, bool)@plt>
    0x2ca7f8d: test   al,al
    0x2ca7f8f: je     2ca7fd8
    0x2ca7f91: lea    rdi,[rsp+0x8]
    0x2ca7f96: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x2ca7f9b: lea    rdi,[rsp+0x60]
    0x2ca7fa0: lea    rsi,[rsp+0x8]
    0x2ca7fa5: call   1f5d230 <GameCore::Combat::Results::Write(Data::TypedVariantMap&)@plt>
    0x2ca7faa: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2ca7faf: mov    rbp,QWORD PTR [rax]
    0x2ca7fb2: lea    rdx,[rsp+0x8]
    0x2ca7fb7: xor    ecx,ecx
    0x2ca7fb9: mov    rdi,rax
    0x2ca7fbc: mov    rsi,r14
    0x2ca7fbf: call   QWORD PTR [rbp+0xa8]
    0x2ca7fc5: lea    rdi,[rsp+0x8]
    0x2ca7fca: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x2ca7fcf: mov    ebx,0x1
    0x2ca7fd4: jmp    2ca7fd8
    0x2ca7fd6: xor    ebx,ebx
    0x2ca7fd8: lea    rdi,[rsp+0x60]
    0x2ca7fdd: call   1f904e0 <GameCore::Combat::Results::~Results()@plt>
    0x2ca7fe2: mov    eax,ebx
    0x2ca7fe4: add    rsp,0x1008
    0x2ca7feb: pop    rbx
    0x2ca7fec: pop    r12
    0x2ca7fee: pop    r13
    0x2ca7ff0: pop    r14
    0x2ca7ff2: pop    r15
    0x2ca7ff4: pop    rbp
    0x2ca7ff5: ret
    0x2ca7ff6: jmp    2ca8023
    0x2ca7ff8: jmp    2ca8023
    0x2ca7ffa: jmp    2ca8023
    0x2ca7ffc: jmp    2ca8023
    0x2ca7ffe: mov    rbx,rax
    0x2ca8001: lea    rdi,[rsp+0x8]
    0x2ca8006: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x2ca800b: jmp    2ca8026
    0x2ca800d: jmp    2ca8023
    0x2ca800f: jmp    2ca8023
    0x2ca8011: jmp    2ca8023
    0x2ca8013: jmp    2ca8023
    0x2ca8015: jmp    2ca8023
    0x2ca8017: jmp    2ca8023
    0x2ca8019: jmp    2ca8023
    0x2ca801b: jmp    2ca8023
    0x2ca801d: jmp    2ca8023
    0x2ca801f: jmp    2ca8023
    0x2ca8021: jmp    2ca8023
    0x2ca8023: mov    rbx,rax
    0x2ca8026: lea    rdi,[rsp+0x60]
    0x2ca802b: call   1f904e0 <GameCore::Combat::Results::~Results()@plt>
    0x2ca8030: mov    rdi,rbx
    0x2ca8033: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2ca7b30";
}
#endif // XP2 scaffold
