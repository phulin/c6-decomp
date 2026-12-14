
#if 0 // XP2 scaffold
// GameCore::Lua::IPlayerVisibilityManager
// XP2 pending 0x2ce9660
const char * GameCore::Lua::IPlayerVisibilityManager::GetInstanceName() {
    /* XP2 assembly
    0x2ce9660: lea    rax,[rip+0x22969e]        # 2f12d05 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference>+0xe5>
    0x2ce9667: ret
    */
    throw "TODO: reconstruct 0x2ce9660";
}
// XP2 pending 0x2cdf270
GameCore::Map::Player::Visibility::Manager * GameCore::Lua::IPlayerVisibilityManager::GetInstance(lua_State *, int) {
    /* XP2 assembly
    0x2cdf270: push   rax
    0x2cdf271: call   1f83ce0 <GameCore::Map::Player::Visibility::Manager::GetInstance()@plt>
    0x2cdf276: pop    rcx
    0x2cdf277: ret
    */
    throw "TODO: reconstruct 0x2cdf270";
}
// XP2 pending 0x2cdf280
void GameCore::Lua::IPlayerVisibilityManager::RegisterMembers(lua_State * L) {
    /* XP2 assembly
    0x2cdf280: push   rbx
    0x2cdf281: mov    rbx,rdi
    0x2cdf284: mov    rsi,QWORD PTR [rip+0xe4258d]        # 3b21818 <GameCore::Lua::IPlayerVisibilityManager::lGetPlayerVisibility(lua_State*)+0xe42568>
    0x2cdf28b: lea    rdx,[rip+0x233a4b]        # 2f12cdd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference>+0xbd>
    0x2cdf292: call   1ef1fc0 <GameCore::Lua::StaticInstance<GameCore::Lua::IPlayerVisibilityManager, GameCore::Map::Player::Visibility::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cdf297: mov    rsi,QWORD PTR [rip+0xe331ea]        # 3b12488 <GameCore::Lua::IPlayerVisibilityManager::lIsVisibleToNonOwner(lua_State*)+0xe331a8>
    0x2cdf29e: lea    rdx,[rip+0x233a4c]        # 2f12cf1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference>+0xd1>
    0x2cdf2a5: mov    rdi,rbx
    0x2cdf2a8: pop    rbx
    0x2cdf2a9: jmp    1ef1fc0 <GameCore::Lua::StaticInstance<GameCore::Lua::IPlayerVisibilityManager, GameCore::Map::Player::Visibility::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    */
    throw "TODO: reconstruct 0x2cdf280";
}
// XP2 pending 0x2cdf2b0
int32 GameCore::Lua::IPlayerVisibilityManager::lGetPlayerVisibility(lua_State * L) {
    /* XP2 assembly
    0x2cdf2b0: push   rbx
    0x2cdf2b1: mov    rbx,rdi
    0x2cdf2b4: mov    esi,0x1
    0x2cdf2b9: call   1f91d30 <GameCore::Lua::IPlayer::GetPlayerID(lua_State*, int)@plt>
    0x2cdf2be: mov    edi,eax
    0x2cdf2c0: call   1ea34d0 <GameCore::Lua::IPlayer::GetPlayerReference(GameCore::PlayerTypes)@plt>
    0x2cdf2c5: mov    rdi,rbx
    0x2cdf2c8: mov    rsi,rax
    0x2cdf2cb: call   1f88280 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference>::Push(lua_State*, GameCore::Lua::PlayerReference*)@plt>
    0x2cdf2d0: mov    eax,0x1
    0x2cdf2d5: pop    rbx
    0x2cdf2d6: ret
    */
    throw "TODO: reconstruct 0x2cdf2b0";
}
// XP2 pending 0x2cdf2e0
int32 GameCore::Lua::IPlayerVisibilityManager::lIsVisibleToNonOwner(lua_State * L) {
    /* XP2 assembly
    0x2cdf2e0: push   rbp
    0x2cdf2e1: push   r14
    0x2cdf2e3: push   rbx
    0x2cdf2e4: mov    r14,rdi
    0x2cdf2e7: mov    ebp,0x1
    0x2cdf2ec: mov    esi,0x2
    0x2cdf2f1: mov    edx,0x1
    0x2cdf2f6: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdf2fb: mov    rbx,rax
    0x2cdf2fe: test   rbx,rbx
    0x2cdf301: je     2cdf316
    0x2cdf303: call   1ee3dd0 <GameCore::Lua::IPlayerVisibilityManager::GetInstance(lua_State*, int)@plt>
    0x2cdf308: mov    rdi,rax
    0x2cdf30b: mov    rsi,rbx
    0x2cdf30e: call   1fb2540 <GameCore::Map::Player::Visibility::Manager::IsVisibleToNonOwner(GameCore::Unit::Instance const*) const@plt>
    0x2cdf313: movzx  ebp,al
    0x2cdf316: mov    rdi,r14
    0x2cdf319: mov    esi,ebp
    0x2cdf31b: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cdf320: mov    eax,0x1
    0x2cdf325: pop    rbx
    0x2cdf326: pop    r14
    0x2cdf328: pop    rbp
    0x2cdf329: ret
    */
    throw "TODO: reconstruct 0x2cdf2e0";
}
#endif // XP2 scaffold
