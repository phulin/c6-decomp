
#if 0 // XP2 scaffold
// GameCore::Lua::IPlayerWMDs
// XP2 pending 0x2cdf370
void GameCore::Lua::IPlayerWMDs::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2cdf370: push   rbp
    0x2cdf371: push   rbx
    0x2cdf372: push   rax
    0x2cdf373: mov    ebp,esi
    0x2cdf375: mov    rbx,rdi
    0x2cdf378: mov    rsi,QWORD PTR [rip+0xe362d9]        # 3b15658 <GameCore::Lua::IPlayerWMDs::lGetWeaponCount(lua_State*)+0xe36258>
    0x2cdf37f: lea    rcx,[rip+0x233b0f]        # 2f12e95 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerVisibilityManager, GameCore::Cache::Map::Player::Visibility::Manager>+0xc5>
    0x2cdf386: xor    edx,edx
    0x2cdf388: xor    r8d,r8d
    0x2cdf38b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdf390: lea    rdx,[rip+0x233aff]        # 2f12e96 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerVisibilityManager, GameCore::Cache::Map::Player::Visibility::Manager>+0xc6>
    0x2cdf397: mov    rdi,rbx
    0x2cdf39a: mov    esi,ebp
    0x2cdf39c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdf3a1: mov    rsi,QWORD PTR [rip+0xe32ee8]        # 3b12290 <GameCore::Lua::IPlayerWMDs::lCanDeployWMD(lua_State*)+0xe32e40>
    0x2cdf3a8: lea    rcx,[rip+0x233af6]        # 2f12ea5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerVisibilityManager, GameCore::Cache::Map::Player::Visibility::Manager>+0xd5>
    0x2cdf3af: xor    edx,edx
    0x2cdf3b1: xor    r8d,r8d
    0x2cdf3b4: mov    rdi,rbx
    0x2cdf3b7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdf3bc: lea    rdx,[rip+0x233ae3]        # 2f12ea6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerVisibilityManager, GameCore::Cache::Map::Player::Visibility::Manager>+0xd6>
    0x2cdf3c3: mov    rdi,rbx
    0x2cdf3c6: mov    esi,ebp
    0x2cdf3c8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdf3cd: mov    rsi,QWORD PTR [rip+0xe2e9ec]        # 3b0ddc0 <GameCore::Lua::IPlayerWMDs::lChangeWeaponCount(lua_State*)+0xe2e910>
    0x2cdf3d4: lea    rcx,[rip+0x2a3672]        # 2f82a4d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x14d>
    0x2cdf3db: xor    edx,edx
    0x2cdf3dd: xor    r8d,r8d
    0x2cdf3e0: mov    rdi,rbx
    0x2cdf3e3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdf3e8: lea    rdx,[rip+0x2a365f]        # 2f82a4e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x14e>
    0x2cdf3ef: mov    rdi,rbx
    0x2cdf3f2: mov    esi,ebp
    0x2cdf3f4: add    rsp,0x8
    0x2cdf3f8: pop    rbx
    0x2cdf3f9: pop    rbp
    0x2cdf3fa: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2cdf370";
}
// XP2 pending 0x2cdf500
void GameCore::Lua::IPlayerWMDs::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cdf500: jmp    1f5ee60 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerWMDs, GameCore::Player::WMDs>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cdf500";
}
// XP2 pending 0x2cd6290
const char * GameCore::Lua::IPlayerWMDs::GetTypeName() {
    /* XP2 assembly
    0x2cd6290: lea    rax,[rip+0x23a061]        # 2f102f8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x338>
    0x2cd6297: ret
    */
    throw "TODO: reconstruct 0x2cd6290";
}
// XP2 pending 0x2cdf400
int32 GameCore::Lua::IPlayerWMDs::lGetWeaponCount(lua_State * L) {
    /* XP2 assembly
    0x2cdf400: push   r14
    0x2cdf402: push   rbx
    0x2cdf403: push   rax
    0x2cdf404: mov    rbx,rdi
    0x2cdf407: mov    esi,0x1
    0x2cdf40c: mov    edx,0x1
    0x2cdf411: call   1f542e0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerWMDs, GameCore::Player::WMDs>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdf416: mov    r14,rax
    0x2cdf419: mov    esi,0x2
    0x2cdf41e: mov    rdi,rbx
    0x2cdf421: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2cdf426: mov    rdi,r14
    0x2cdf429: mov    esi,eax
    0x2cdf42b: call   1f226d0 <GameCore::Player::WMDs::GetWeaponCount(GameCore::WMDTypes) const@plt>
    0x2cdf430: mov    rdi,rbx
    0x2cdf433: mov    esi,eax
    0x2cdf435: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cdf43a: mov    eax,0x1
    0x2cdf43f: add    rsp,0x8
    0x2cdf443: pop    rbx
    0x2cdf444: pop    r14
    0x2cdf446: ret
    */
    throw "TODO: reconstruct 0x2cdf400";
}
// XP2 pending 0x2cdf450
int32 GameCore::Lua::IPlayerWMDs::lCanDeployWMD(lua_State * L) {
    /* XP2 assembly
    0x2cdf450: push   rbp
    0x2cdf451: push   r14
    0x2cdf453: push   rbx
    0x2cdf454: mov    rbx,rdi
    0x2cdf457: mov    esi,0x1
    0x2cdf45c: mov    edx,0x1
    0x2cdf461: call   1f542e0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerWMDs, GameCore::Player::WMDs>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdf466: mov    r14,rax
    0x2cdf469: mov    esi,0x2
    0x2cdf46e: mov    rdi,rbx
    0x2cdf471: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2cdf476: mov    ebp,eax
    0x2cdf478: mov    rdi,r14
    0x2cdf47b: mov    esi,ebp
    0x2cdf47d: call   1f226d0 <GameCore::Player::WMDs::GetWeaponCount(GameCore::WMDTypes) const@plt>
    0x2cdf482: mov    rdi,rbx
    0x2cdf485: mov    esi,eax
    0x2cdf487: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cdf48c: mov    rdi,r14
    0x2cdf48f: mov    esi,ebp
    0x2cdf491: call   1f29520 <GameCore::Player::WMDs::CanDeployWMD(GameCore::WMDTypes) const@plt>
    0x2cdf496: movzx  esi,al
    0x2cdf499: mov    rdi,rbx
    0x2cdf49c: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cdf4a1: mov    eax,0x1
    0x2cdf4a6: pop    rbx
    0x2cdf4a7: pop    r14
    0x2cdf4a9: pop    rbp
    0x2cdf4aa: ret
    */
    throw "TODO: reconstruct 0x2cdf450";
}
// XP2 pending 0x2cdf4b0
int32 GameCore::Lua::IPlayerWMDs::lChangeWeaponCount(lua_State * L) {
    /* XP2 assembly
    0x2cdf4b0: push   rbp
    0x2cdf4b1: push   r14
    0x2cdf4b3: push   rbx
    0x2cdf4b4: mov    rbx,rdi
    0x2cdf4b7: mov    esi,0x1
    0x2cdf4bc: mov    edx,0x1
    0x2cdf4c1: call   1f542e0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerWMDs, GameCore::Player::WMDs>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdf4c6: mov    r14,rax
    0x2cdf4c9: mov    esi,0x2
    0x2cdf4ce: mov    rdi,rbx
    0x2cdf4d1: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2cdf4d6: mov    ebp,eax
    0x2cdf4d8: mov    esi,0x3
    0x2cdf4dd: mov    rdi,rbx
    0x2cdf4e0: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cdf4e5: mov    rdi,r14
    0x2cdf4e8: mov    esi,ebp
    0x2cdf4ea: mov    edx,eax
    0x2cdf4ec: call   1ea5300 <GameCore::Player::WMDs::ChangeWeaponCount(GameCore::WMDTypes, int)@plt>
    0x2cdf4f1: xor    eax,eax
    0x2cdf4f3: pop    rbx
    0x2cdf4f4: pop    r14
    0x2cdf4f6: pop    rbp
    0x2cdf4f7: ret
    */
    throw "TODO: reconstruct 0x2cdf4b0";
}
#endif // XP2 scaffold
