
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IPlayerVisibilityManager
// XP2 pending 0x27aaa60
GameCore::Cache::Lua::IPlayerVisibilityManager::IPlayerVisibilityManager() {
    /* XP2 assembly
    0x27aaa60: mov    rax,QWORD PTR [rip+0x1364779]        # 3b0f1e0 <vtable for GameCore::Cache::Lua::IPlayerVisibilityManager+0x57b40>
    0x27aaa67: add    rax,0x10
    0x27aaa6b: mov    QWORD PTR [rdi],rax
    0x27aaa6e: ret
    */
    throw "TODO: reconstruct 0x27aaa60";
}
// XP2 pending 0x27aa920
void GameCore::Cache::Lua::IPlayerVisibilityManager::Register(lua_State * L) {
    /* XP2 assembly
    0x27aa920: push   r15
    0x27aa922: push   r14
    0x27aa924: push   rbx
    0x27aa925: mov    r14,rdi
    0x27aa928: mov    r15,QWORD PTR [rip+0x135e009]        # 3b08938 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IPlayerVisibilityManager, GameCore::Cache::Map::Player::Visibility::Manager>::ms_pkInitializer-0xfa3c8>
    0x27aa92f: cmp    QWORD PTR [r15],0x0
    0x27aa933: jne    27aa97d
    0x27aa935: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27aa93a: lea    rdx,[rip+0x768337]        # 2f12c78 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference>+0x58>
    0x27aa941: mov    edi,0x8
    0x27aa946: mov    ecx,0x1d
    0x27aa94b: mov    r8d,0x33
    0x27aa951: xor    r9d,r9d
    0x27aa954: mov    esi,eax
    0x27aa956: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27aa95b: mov    rbx,rax
    0x27aa95e: mov    QWORD PTR [rbx],0x0
    0x27aa965: mov    rdi,rbx
    0x27aa968: call   1f9a8e0 <GameCore::Cache::Lua::IPlayerVisibilityManager::IPlayerVisibilityManager()@plt>
    0x27aa96d: mov    rdi,QWORD PTR [r15]
    0x27aa970: mov    QWORD PTR [r15],rbx
    0x27aa973: test   rdi,rdi
    0x27aa976: je     27aa97d
    0x27aa978: call   1e79f60 <operator delete(void*)@plt>
    0x27aa97d: mov    rdi,r14
    0x27aa980: pop    rbx
    0x27aa981: pop    r14
    0x27aa983: pop    r15
    0x27aa985: jmp    1ed7650 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IPlayerVisibilityManager, GameCore::Cache::Map::Player::Visibility::Manager>::RegisterMethods(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x27aa920";
}
// XP2 pending 0x27aab70
const char * GameCore::Cache::Lua::IPlayerVisibilityManager::GetInstanceName() {
    /* XP2 assembly
    0x27aab70: lea    rax,[rip+0x76818e]        # 2f12d05 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference>+0xe5>
    0x27aab77: ret
    */
    throw "TODO: reconstruct 0x27aab70";
}
// XP2 pending 0x27aa990
GameCore::Cache::Map::Player::Visibility::Manager * GameCore::Cache::Lua::IPlayerVisibilityManager::GetInstance(lua_State *, int) {
    /* XP2 assembly
    0x27aa990: push   rax
    0x27aa991: call   1eaab40 <GameCore::Cache::Map::Player::Visibility::Manager::GetInstance()@plt>
    0x27aa996: pop    rcx
    0x27aa997: ret
    */
    throw "TODO: reconstruct 0x27aa990";
}
// XP2 pending 0x27aa9a0
void GameCore::Cache::Lua::IPlayerVisibilityManager::RegisterMembers(lua_State * L) {
    /* XP2 assembly
    0x27aa9a0: push   rbx
    0x27aa9a1: mov    rbx,rsi
    0x27aa9a4: mov    rsi,QWORD PTR [rip+0x136dbf5]        # 3b185a0 <GameCore::Cache::Lua::IPlayerVisibilityManager::lGetPlayerVisibility(lua_State*)+0x136dbc0>
    0x27aa9ab: lea    rdx,[rip+0x76832b]        # 2f12cdd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference>+0xbd>
    0x27aa9b2: mov    rdi,rbx
    0x27aa9b5: call   1f24c60 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IPlayerVisibilityManager, GameCore::Cache::Map::Player::Visibility::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27aa9ba: mov    rsi,QWORD PTR [rip+0x136f0cf]        # 3b19a90 <GameCore::Cache::Lua::IPlayerVisibilityManager::lIsVisibleToNonOwner(lua_State*)+0x136f080>
    0x27aa9c1: lea    rdx,[rip+0x768329]        # 2f12cf1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference>+0xd1>
    0x27aa9c8: mov    rdi,rbx
    0x27aa9cb: pop    rbx
    0x27aa9cc: jmp    1f24c60 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IPlayerVisibilityManager, GameCore::Cache::Map::Player::Visibility::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    */
    throw "TODO: reconstruct 0x27aa9a0";
}
// XP2 pending 0x27aa9e0
int32 GameCore::Cache::Lua::IPlayerVisibilityManager::lGetPlayerVisibility(lua_State * L) {
    /* XP2 assembly
    0x27aa9e0: push   rbx
    0x27aa9e1: mov    rbx,rdi
    0x27aa9e4: mov    esi,0x1
    0x27aa9e9: call   1f9a860 <GameCore::Cache::Lua::IPlayer::GetPlayerID(lua_State*, int)@plt>
    0x27aa9ee: mov    edi,eax
    0x27aa9f0: call   1e88fc0 <GameCore::Cache::Lua::IPlayer::GetPlayerReference(GameCore::PlayerTypes)@plt>
    0x27aa9f5: mov    rdi,rbx
    0x27aa9f8: mov    rsi,rax
    0x27aa9fb: call   1ec8c60 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference>::Push(lua_State*, GameCore::Lua::PlayerReference*)@plt>
    0x27aaa00: mov    eax,0x1
    0x27aaa05: pop    rbx
    0x27aaa06: ret
    */
    throw "TODO: reconstruct 0x27aa9e0";
}
// XP2 pending 0x27aaa10
int32 GameCore::Cache::Lua::IPlayerVisibilityManager::lIsVisibleToNonOwner(lua_State * L) {
    /* XP2 assembly
    0x27aaa10: push   rbp
    0x27aaa11: push   r14
    0x27aaa13: push   rbx
    0x27aaa14: mov    r14,rdi
    0x27aaa17: mov    ebp,0x1
    0x27aaa1c: mov    esi,0x2
    0x27aaa21: mov    edx,0x1
    0x27aaa26: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27aaa2b: mov    rbx,rax
    0x27aaa2e: test   rbx,rbx
    0x27aaa31: je     27aaa46
    0x27aaa33: call   1e3e700 <GameCore::Cache::Lua::IPlayerVisibilityManager::GetInstance(lua_State*, int)@plt>
    0x27aaa38: mov    rdi,rax
    0x27aaa3b: mov    rsi,rbx
    0x27aaa3e: call   1efc5c0 <GameCore::Cache::Map::Player::Visibility::Manager::IsVisibleToNonOwner(GameCore::Cache::Unit::Instance const*) const@plt>
    0x27aaa43: movzx  ebp,al
    0x27aaa46: mov    rdi,r14
    0x27aaa49: mov    esi,ebp
    0x27aaa4b: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27aaa50: mov    eax,0x1
    0x27aaa55: pop    rbx
    0x27aaa56: pop    r14
    0x27aaa58: pop    rbp
    0x27aaa59: ret
    */
    throw "TODO: reconstruct 0x27aaa10";
}
#endif // XP2 scaffold
