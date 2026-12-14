
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::XP2::IPlayerCulture
// XP2 pending 0x28137f0
GameCore::Cache::Lua::XP2::IPlayerCulture::IPlayerCulture() {
    /* XP2 assembly
    0x28137f0: push   rbx
    0x28137f1: mov    rbx,rdi
    0x28137f4: call   1f52f90 <GameCore::Cache::Lua::XP1::IPlayerCulture::IPlayerCulture()@plt>
    0x28137f9: mov    rax,QWORD PTR [rip+0x1301e50]        # 3b15650 <vtable for GameCore::Cache::Lua::XP2::IPlayerCulture+0x5c8e0>
    0x2813800: add    rax,0x10
    0x2813804: mov    QWORD PTR [rbx],rax
    0x2813807: pop    rbx
    0x2813808: ret
    */
    throw "TODO: reconstruct 0x28137f0";
}
// XP2 pending 0x28134d0
void GameCore::Cache::Lua::XP2::IPlayerCulture::Register(lua_State * L) {
    /* XP2 assembly
    0x28134d0: push   r14
    0x28134d2: push   rbx
    0x28134d3: push   rax
    0x28134d4: mov    r14,QWORD PTR [rip+0x12fc39d]        # 3b0f878 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::ms_pkInitializer-0xf3388>
    0x28134db: cmp    QWORD PTR [r14],0x0
    0x28134df: je     28134e9
    0x28134e1: add    rsp,0x8
    0x28134e5: pop    rbx
    0x28134e6: pop    r14
    0x28134e8: ret
    0x28134e9: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x28134ee: lea    rdx,[rip+0x70383d]        # 2f16d32 <typeinfo name for GameCore::Cache::Lua::XP2::IPlayer+0x22>
    0x28134f5: mov    edi,0x8
    0x28134fa: mov    ecx,0x18
    0x28134ff: mov    r8d,0x33
    0x2813505: xor    r9d,r9d
    0x2813508: mov    esi,eax
    0x281350a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x281350f: mov    rbx,rax
    0x2813512: mov    QWORD PTR [rbx],0x0
    0x2813519: mov    rdi,rbx
    0x281351c: call   1fa34c0 <GameCore::Cache::Lua::XP2::IPlayerCulture::IPlayerCulture()@plt>
    0x2813521: mov    rdi,QWORD PTR [r14]
    0x2813524: mov    QWORD PTR [r14],rbx
    0x2813527: test   rdi,rdi
    0x281352a: je     28134e1
    0x281352c: add    rsp,0x8
    0x2813530: pop    rbx
    0x2813531: pop    r14
    0x2813533: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x28134d0";
}
// XP2 pending 0x2813540
void GameCore::Cache::Lua::XP2::IPlayerCulture::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2813540: push   rbp
    0x2813541: push   rbx
    0x2813542: push   rax
    0x2813543: mov    ebp,edx
    0x2813545: mov    rbx,rsi
    0x2813548: call   1e50980 <GameCore::Cache::Lua::XP1::IPlayerCulture::PushMethods(lua_State*, int)@plt>
    0x281354d: mov    rsi,QWORD PTR [rip+0x1304d64]        # 3b182b8 <GameCore::Cache::Lua::XP2::IPlayerCulture::lGetTurnsUntilDominant(lua_State*)+0x1304c58>
    0x2813554: lea    rcx,[rip+0x703835]        # 2f16d90 <typeinfo name for GameCore::Cache::Lua::XP2::IPlayer+0x80>
    0x281355b: xor    edx,edx
    0x281355d: xor    r8d,r8d
    0x2813560: mov    rdi,rbx
    0x2813563: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2813568: lea    rdx,[rip+0x703822]        # 2f16d91 <typeinfo name for GameCore::Cache::Lua::XP2::IPlayer+0x81>
    0x281356f: mov    rdi,rbx
    0x2813572: mov    esi,ebp
    0x2813574: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2813579: mov    rsi,QWORD PTR [rip+0x12fce78]        # 3b103f8 <GameCore::Cache::Lua::XP2::IPlayerCulture::lGetTurnsUntilVictory(lua_State*)+0x12fcd48>
    0x2813580: lea    rcx,[rip+0x703820]        # 2f16da7 <typeinfo name for GameCore::Cache::Lua::XP2::IPlayer+0x97>
    0x2813587: xor    edx,edx
    0x2813589: xor    r8d,r8d
    0x281358c: mov    rdi,rbx
    0x281358f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2813594: lea    rdx,[rip+0x70380d]        # 2f16da8 <typeinfo name for GameCore::Cache::Lua::XP2::IPlayer+0x98>
    0x281359b: mov    rdi,rbx
    0x281359e: mov    esi,ebp
    0x28135a0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x28135a5: mov    rsi,QWORD PTR [rip+0x130d8f4]        # 3b20ea0 <GameCore::Cache::Lua::XP2::IPlayerCulture::lCanPolicyBeSlotted(lua_State*)+0x130d7c0>
    0x28135ac: lea    rcx,[rip+0x70380a]        # 2f16dbd <typeinfo name for GameCore::Cache::Lua::XP2::IPlayer+0xad>
    0x28135b3: xor    edx,edx
    0x28135b5: xor    r8d,r8d
    0x28135b8: mov    rdi,rbx
    0x28135bb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x28135c0: lea    rdx,[rip+0x7037f7]        # 2f16dbe <typeinfo name for GameCore::Cache::Lua::XP2::IPlayer+0xae>
    0x28135c7: mov    rdi,rbx
    0x28135ca: mov    esi,ebp
    0x28135cc: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x28135d1: mov    rsi,QWORD PTR [rip+0x1306fe8]        # 3b1a5c0 <GameCore::Cache::Lua::XP2::IPlayerCulture::lIsPolicyBanned(lua_State*)+0x1306e80>
    0x28135d8: lea    rcx,[rip+0x7037f2]        # 2f16dd1 <typeinfo name for GameCore::Cache::Lua::XP2::IPlayer+0xc1>
    0x28135df: xor    edx,edx
    0x28135e1: xor    r8d,r8d
    0x28135e4: mov    rdi,rbx
    0x28135e7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x28135ec: lea    rdx,[rip+0x7037df]        # 2f16dd2 <typeinfo name for GameCore::Cache::Lua::XP2::IPlayer+0xc2>
    0x28135f3: mov    rdi,rbx
    0x28135f6: mov    esi,ebp
    0x28135f8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x28135fd: mov    rsi,QWORD PTR [rip+0x1308254]        # 3b1b858 <GameCore::Cache::Lua::XP2::IPlayerCulture::lIsEverAutoThemable(lua_State*)+0x1308048>
    0x2813604: lea    rcx,[rip+0x7037d6]        # 2f16de1 <typeinfo name for GameCore::Cache::Lua::XP2::IPlayer+0xd1>
    0x281360b: xor    edx,edx
    0x281360d: xor    r8d,r8d
    0x2813610: mov    rdi,rbx
    0x2813613: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2813618: lea    rdx,[rip+0x7037c3]        # 2f16de2 <typeinfo name for GameCore::Cache::Lua::XP2::IPlayer+0xd2>
    0x281361f: mov    rdi,rbx
    0x2813622: mov    esi,ebp
    0x2813624: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2813629: mov    rsi,QWORD PTR [rip+0x1308720]        # 3b1bd50 <GameCore::Cache::Lua::XP2::IPlayerCulture::lIsAutoThemedEligible(lua_State*)+0x13085b0>
    0x2813630: lea    rcx,[rip+0x7037be]        # 2f16df5 <typeinfo name for GameCore::Cache::Lua::XP2::IPlayer+0xe5>
    0x2813637: xor    edx,edx
    0x2813639: xor    r8d,r8d
    0x281363c: mov    rdi,rbx
    0x281363f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2813644: lea    rdx,[rip+0x7037ab]        # 2f16df6 <typeinfo name for GameCore::Cache::Lua::XP2::IPlayer+0xe6>
    0x281364b: mov    rdi,rbx
    0x281364e: mov    esi,ebp
    0x2813650: add    rsp,0x8
    0x2813654: pop    rbx
    0x2813655: pop    rbp
    0x2813656: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2813540";
}
// XP2 pending 0x2813660
int32 GameCore::Cache::Lua::XP2::IPlayerCulture::lGetTurnsUntilDominant(lua_State * L) {
    /* XP2 assembly
    0x2813660: push   r14
    0x2813662: push   rbx
    0x2813663: push   rax
    0x2813664: mov    rbx,rdi
    0x2813667: mov    esi,0x1
    0x281366c: mov    edx,0x1
    0x2813671: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x2813676: mov    r14,rax
    0x2813679: mov    esi,0x2
    0x281367e: mov    rdi,rbx
    0x2813681: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2813686: mov    rdi,r14
    0x2813689: mov    esi,eax
    0x281368b: call   1fabc60 <GameCore::Cache::Player::Culture::GetTurnsUntilDominant(GameCore::PlayerTypes) const@plt>
    0x2813690: mov    rdi,rbx
    0x2813693: mov    esi,eax
    0x2813695: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x281369a: mov    eax,0x1
    0x281369f: add    rsp,0x8
    0x28136a3: pop    rbx
    0x28136a4: pop    r14
    0x28136a6: ret
    */
    throw "TODO: reconstruct 0x2813660";
}
// XP2 pending 0x28136b0
int32 GameCore::Cache::Lua::XP2::IPlayerCulture::lGetTurnsUntilVictory(lua_State * L) {
    /* XP2 assembly
    0x28136b0: push   rbx
    0x28136b1: mov    rbx,rdi
    0x28136b4: mov    esi,0x1
    0x28136b9: mov    edx,0x1
    0x28136be: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x28136c3: mov    rdi,rax
    0x28136c6: call   1fb6f80 <GameCore::Cache::Player::Culture::GetTurnsUntilVictory() const@plt>
    0x28136cb: mov    rdi,rbx
    0x28136ce: mov    esi,eax
    0x28136d0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x28136d5: mov    eax,0x1
    0x28136da: pop    rbx
    0x28136db: ret
    */
    throw "TODO: reconstruct 0x28136b0";
}
// XP2 pending 0x28136e0
int32 GameCore::Cache::Lua::XP2::IPlayerCulture::lCanPolicyBeSlotted(lua_State * L) {
    /* XP2 assembly
    0x28136e0: push   r14
    0x28136e2: push   rbx
    0x28136e3: push   rax
    0x28136e4: mov    rbx,rdi
    0x28136e7: mov    esi,0x1
    0x28136ec: mov    edx,0x1
    0x28136f1: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x28136f6: mov    r14,rax
    0x28136f9: mov    esi,0x2
    0x28136fe: mov    rdi,rbx
    0x2813701: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x2813706: mov    rdi,rsp
    0x2813709: mov    esi,eax
    0x281370b: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2813710: mov    esi,DWORD PTR [rsp]
    0x2813713: mov    rdi,r14
    0x2813716: call   1e4bc20 <GameCore::Cache::Player::Culture::CanPolicyBeSlotted(GameCore::HashID) const@plt>
    0x281371b: movzx  esi,al
    0x281371e: mov    rdi,rbx
    0x2813721: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2813726: mov    eax,0x1
    0x281372b: add    rsp,0x8
    0x281372f: pop    rbx
    0x2813730: pop    r14
    0x2813732: ret
    */
    throw "TODO: reconstruct 0x28136e0";
}
// XP2 pending 0x2813740
int32 GameCore::Cache::Lua::XP2::IPlayerCulture::lIsPolicyBanned(lua_State * L) {
    /* XP2 assembly
    0x2813740: push   r14
    0x2813742: push   rbx
    0x2813743: push   rax
    0x2813744: mov    rbx,rdi
    0x2813747: mov    esi,0x1
    0x281374c: mov    edx,0x1
    0x2813751: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x2813756: mov    r14,rax
    0x2813759: mov    esi,0x2
    0x281375e: mov    rdi,rbx
    0x2813761: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x2813766: mov    rdi,rsp
    0x2813769: mov    esi,eax
    0x281376b: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2813770: mov    esi,DWORD PTR [rsp]
    0x2813773: mov    rdi,r14
    0x2813776: call   1f74240 <GameCore::Cache::Player::Culture::IsPolicyBanned(GameCore::HashID) const@plt>
    0x281377b: movzx  esi,al
    0x281377e: mov    rdi,rbx
    0x2813781: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2813786: mov    eax,0x1
    0x281378b: add    rsp,0x8
    0x281378f: pop    rbx
    0x2813790: pop    r14
    0x2813792: ret
    */
    throw "TODO: reconstruct 0x2813740";
}
// XP2 pending 0x2813810
int32 GameCore::Cache::Lua::XP2::IPlayerCulture::lIsEverAutoThemable(lua_State * L) {
    /* XP2 assembly
    0x2813810: mov    rsi,QWORD PTR [rip+0x13040e9]        # 3b17900 <GameCore::Cache::Player::Culture::IsEverAutoThemable(GameCore::BuildingTypes) const+0x134c7b0>
    0x2813817: xor    edx,edx
    0x2813819: jmp    1e299a0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<bool, GameCore::BuildingTypes>(lua_State*, bool (GameCore::Cache::Player::Culture::*)(GameCore::BuildingTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2813810";
}
// XP2 pending 0x28137a0
int32 GameCore::Cache::Lua::XP2::IPlayerCulture::lIsAutoThemedEligible(lua_State * L) {
    /* XP2 assembly
    0x28137a0: push   r14
    0x28137a2: push   rbx
    0x28137a3: push   rax
    0x28137a4: mov    rbx,rdi
    0x28137a7: mov    esi,0x1
    0x28137ac: mov    edx,0x1
    0x28137b1: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x28137b6: mov    r14,rax
    0x28137b9: mov    esi,0x2
    0x28137be: mov    rdi,rbx
    0x28137c1: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x28137c6: mov    rdi,r14
    0x28137c9: mov    esi,eax
    0x28137cb: call   1fb91e8 <GameCore::Cache::Player::Culture::IsEverAutoThemable(GameCore::BuildingTypes) const@plt>
    0x28137d0: movzx  esi,al
    0x28137d3: mov    rdi,rbx
    0x28137d6: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x28137db: mov    eax,0x1
    0x28137e0: add    rsp,0x8
    0x28137e4: pop    rbx
    0x28137e5: pop    r14
    0x28137e7: ret
    */
    throw "TODO: reconstruct 0x28137a0";
}
#endif // XP2 scaffold
