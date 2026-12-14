
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IPlayerWMDs
// XP2 pending 0x27aad20
GameCore::Cache::Lua::IPlayerWMDs::IPlayerWMDs() {
    /* XP2 assembly
    0x27aad20: mov    rax,QWORD PTR [rip+0x1364b11]        # 3b0f838 <vtable for GameCore::Cache::Lua::IPlayerWMDs+0x58128>
    0x27aad27: add    rax,0x10
    0x27aad2b: mov    QWORD PTR [rdi],rax
    0x27aad2e: ret
    */
    throw "TODO: reconstruct 0x27aad20";
}
// XP2 pending 0x27aab80
void GameCore::Cache::Lua::IPlayerWMDs::Register(lua_State * L) {
    /* XP2 assembly
    0x27aab80: push   r14
    0x27aab82: push   rbx
    0x27aab83: push   rax
    0x27aab84: mov    r14,QWORD PTR [rip+0x1375305]        # 3b1fe90 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerWMDs, GameCore::Cache::Player::WMDs>::ms_pkInitializer-0xe2e10>
    0x27aab8b: cmp    QWORD PTR [r14],0x0
    0x27aab8f: je     27aab99
    0x27aab91: add    rsp,0x8
    0x27aab95: pop    rbx
    0x27aab96: pop    r14
    0x27aab98: ret
    0x27aab99: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27aab9e: lea    rdx,[rip+0x768298]        # 2f12e3d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerVisibilityManager, GameCore::Cache::Map::Player::Visibility::Manager>+0x6d>
    0x27aaba5: mov    edi,0x8
    0x27aabaa: mov    ecx,0x1b
    0x27aabaf: mov    r8d,0x33
    0x27aabb5: xor    r9d,r9d
    0x27aabb8: mov    esi,eax
    0x27aabba: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27aabbf: mov    rbx,rax
    0x27aabc2: mov    QWORD PTR [rbx],0x0
    0x27aabc9: mov    rdi,rbx
    0x27aabcc: call   1fa9940 <GameCore::Cache::Lua::IPlayerWMDs::IPlayerWMDs()@plt>
    0x27aabd1: mov    rdi,QWORD PTR [r14]
    0x27aabd4: mov    QWORD PTR [r14],rbx
    0x27aabd7: test   rdi,rdi
    0x27aabda: je     27aab91
    0x27aabdc: add    rsp,0x8
    0x27aabe0: pop    rbx
    0x27aabe1: pop    r14
    0x27aabe3: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x27aab80";
}
// XP2 pending 0x27aac00
void GameCore::Cache::Lua::IPlayerWMDs::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x27aac00: push   rbp
    0x27aac01: push   rbx
    0x27aac02: push   rax
    0x27aac03: mov    ebp,edx
    0x27aac05: mov    rbx,rsi
    0x27aac08: mov    rsi,QWORD PTR [rip+0x1363921]        # 3b0e530 <GameCore::Cache::Lua::IPlayerWMDs::lGetWeaponCount(lua_State*)+0x13638c0>
    0x27aac0f: lea    rcx,[rip+0x76827f]        # 2f12e95 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerVisibilityManager, GameCore::Cache::Map::Player::Visibility::Manager>+0xc5>
    0x27aac16: xor    edx,edx
    0x27aac18: xor    r8d,r8d
    0x27aac1b: mov    rdi,rbx
    0x27aac1e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27aac23: lea    rdx,[rip+0x76826c]        # 2f12e96 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerVisibilityManager, GameCore::Cache::Map::Player::Visibility::Manager>+0xc6>
    0x27aac2a: mov    rdi,rbx
    0x27aac2d: mov    esi,ebp
    0x27aac2f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27aac34: mov    rsi,QWORD PTR [rip+0x136be05]        # 3b16a40 <GameCore::Cache::Lua::IPlayerWMDs::lCanDeployWMD(lua_State*)+0x136bd80>
    0x27aac3b: lea    rcx,[rip+0x768263]        # 2f12ea5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerVisibilityManager, GameCore::Cache::Map::Player::Visibility::Manager>+0xd5>
    0x27aac42: xor    edx,edx
    0x27aac44: xor    r8d,r8d
    0x27aac47: mov    rdi,rbx
    0x27aac4a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27aac4f: lea    rdx,[rip+0x768250]        # 2f12ea6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerVisibilityManager, GameCore::Cache::Map::Player::Visibility::Manager>+0xd6>
    0x27aac56: mov    rdi,rbx
    0x27aac59: mov    esi,ebp
    0x27aac5b: add    rsp,0x8
    0x27aac5f: pop    rbx
    0x27aac60: pop    rbp
    0x27aac61: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x27aac00";
}
// XP2 pending 0x27aabf0
void GameCore::Cache::Lua::IPlayerWMDs::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27aabf0: jmp    1ec68a0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerWMDs, GameCore::Cache::Player::WMDs>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x27aabf0";
}
// XP2 pending 0x279e9d0
const char * GameCore::Cache::Lua::IPlayerWMDs::GetTypeName() {
    /* XP2 assembly
    0x279e9d0: lea    rax,[rip+0x77191c]        # 2f102f3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x333>
    0x279e9d7: ret
    */
    throw "TODO: reconstruct 0x279e9d0";
}
// XP2 pending 0x27aac70
int32 GameCore::Cache::Lua::IPlayerWMDs::lGetWeaponCount(lua_State * L) {
    /* XP2 assembly
    0x27aac70: push   r14
    0x27aac72: push   rbx
    0x27aac73: push   rax
    0x27aac74: mov    rbx,rdi
    0x27aac77: mov    esi,0x1
    0x27aac7c: mov    edx,0x1
    0x27aac81: call   1e85de0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerWMDs, GameCore::Cache::Player::WMDs>::GetInstance(lua_State*, int, bool)@plt>
    0x27aac86: mov    r14,rax
    0x27aac89: mov    esi,0x2
    0x27aac8e: mov    rdi,rbx
    0x27aac91: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27aac96: mov    rdi,r14
    0x27aac99: mov    esi,eax
    0x27aac9b: call   1ee4b50 <GameCore::Cache::Player::WMDs::GetWeaponCount(GameCore::WMDTypes) const@plt>
    0x27aaca0: mov    rdi,rbx
    0x27aaca3: mov    esi,eax
    0x27aaca5: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27aacaa: mov    eax,0x1
    0x27aacaf: add    rsp,0x8
    0x27aacb3: pop    rbx
    0x27aacb4: pop    r14
    0x27aacb6: ret
    */
    throw "TODO: reconstruct 0x27aac70";
}
// XP2 pending 0x27aacc0
int32 GameCore::Cache::Lua::IPlayerWMDs::lCanDeployWMD(lua_State * L) {
    /* XP2 assembly
    0x27aacc0: push   rbp
    0x27aacc1: push   r14
    0x27aacc3: push   rbx
    0x27aacc4: mov    rbx,rdi
    0x27aacc7: mov    esi,0x1
    0x27aaccc: mov    edx,0x1
    0x27aacd1: call   1e85de0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerWMDs, GameCore::Cache::Player::WMDs>::GetInstance(lua_State*, int, bool)@plt>
    0x27aacd6: mov    r14,rax
    0x27aacd9: mov    esi,0x2
    0x27aacde: mov    rdi,rbx
    0x27aace1: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27aace6: mov    ebp,eax
    0x27aace8: mov    rdi,r14
    0x27aaceb: mov    esi,ebp
    0x27aaced: call   1ee4b50 <GameCore::Cache::Player::WMDs::GetWeaponCount(GameCore::WMDTypes) const@plt>
    0x27aacf2: mov    rdi,rbx
    0x27aacf5: mov    esi,eax
    0x27aacf7: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27aacfc: mov    rdi,r14
    0x27aacff: mov    esi,ebp
    0x27aad01: call   1e2f500 <GameCore::Cache::Player::WMDs::CanDeployWMD(GameCore::WMDTypes) const@plt>
    0x27aad06: movzx  esi,al
    0x27aad09: mov    rdi,rbx
    0x27aad0c: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27aad11: mov    eax,0x1
    0x27aad16: pop    rbx
    0x27aad17: pop    r14
    0x27aad19: pop    rbp
    0x27aad1a: ret
    */
    throw "TODO: reconstruct 0x27aacc0";
}
#endif // XP2 scaffold
