
#if 0 // XP2 scaffold
// GameCore::Lua::IPlayerEras
// XP2 pending 0x2cd9b20
void GameCore::Lua::IPlayerEras::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2cd9b20: push   rbp
    0x2cd9b21: push   rbx
    0x2cd9b22: push   rax
    0x2cd9b23: mov    ebp,esi
    0x2cd9b25: mov    rbx,rdi
    0x2cd9b28: mov    rsi,QWORD PTR [rip+0xe32249]        # 3b0bd78 <GameCore::Lua::IPlayerEras::lGetEra(lua_State*)+0xe32138>
    0x2cd9b2f: lea    rcx,[rip+0x236564]        # 2f1009a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0xda>
    0x2cd9b36: xor    edx,edx
    0x2cd9b38: xor    r8d,r8d
    0x2cd9b3b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd9b40: lea    rdx,[rip+0x236554]        # 2f1009b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0xdb>
    0x2cd9b47: mov    rdi,rbx
    0x2cd9b4a: mov    esi,ebp
    0x2cd9b4c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd9b51: mov    rsi,QWORD PTR [rip+0xe34f38]        # 3b0ea90 <GameCore::Lua::IPlayerEras::lSetEra(lua_State*)+0xe34ee0>
    0x2cd9b58: lea    rcx,[rip+0x2a856e]        # 2f820cd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDistricts, GameCore::Player::Districts>+0x4d>
    0x2cd9b5f: xor    edx,edx
    0x2cd9b61: xor    r8d,r8d
    0x2cd9b64: mov    rdi,rbx
    0x2cd9b67: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd9b6c: lea    rdx,[rip+0x2a855b]        # 2f820ce <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDistricts, GameCore::Player::Districts>+0x4e>
    0x2cd9b73: mov    rdi,rbx
    0x2cd9b76: mov    esi,ebp
    0x2cd9b78: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd9b7d: mov    rsi,QWORD PTR [rip+0xe416e4]        # 3b1b268 <GameCore::Lua::IPlayerEras::lSetStartingEra(lua_State*)+0xe41678>
    0x2cd9b84: lea    rcx,[rip+0x2a854a]        # 2f820d5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDistricts, GameCore::Player::Districts>+0x55>
    0x2cd9b8b: xor    edx,edx
    0x2cd9b8d: xor    r8d,r8d
    0x2cd9b90: mov    rdi,rbx
    0x2cd9b93: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd9b98: lea    rdx,[rip+0x2a8537]        # 2f820d6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDistricts, GameCore::Player::Districts>+0x56>
    0x2cd9b9f: mov    rdi,rbx
    0x2cd9ba2: mov    esi,ebp
    0x2cd9ba4: add    rsp,0x8
    0x2cd9ba8: pop    rbx
    0x2cd9ba9: pop    rbp
    0x2cd9baa: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2cd9b20";
}
// XP2 pending 0x2cd9c30
void GameCore::Lua::IPlayerEras::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cd9c30: jmp    1e2d330 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerEras, GameCore::Player::Eras>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cd9c30";
}
// XP2 pending 0x2cd62d0
const char * GameCore::Lua::IPlayerEras::GetTypeName() {
    /* XP2 assembly
    0x2cd62d0: lea    rax,[rip+0x287c05]        # 2f5dedc <Serialization::CurrentVersion+0x4>
    0x2cd62d7: ret
    */
    throw "TODO: reconstruct 0x2cd62d0";
}
// XP2 pending 0x2cd9c40
int32 GameCore::Lua::IPlayerEras::lGetEra(lua_State * L) {
    /* XP2 assembly
    0x2cd9c40: mov    rsi,QWORD PTR [rip+0xe361d9]        # 3b0fe20 <GameCore::Player::Eras::GetEra() const+0x16ec830>
    0x2cd9c47: xor    edx,edx
    0x2cd9c49: jmp    1f7b2e0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerEras, GameCore::Player::Eras>::BasicLuaMethod<GameCore::EraTypes>(lua_State*, GameCore::EraTypes (GameCore::Player::Eras::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cd9c40";
}
// XP2 pending 0x2cd9bb0
int32 GameCore::Lua::IPlayerEras::lSetEra(lua_State * L) {
    /* XP2 assembly
    0x2cd9bb0: push   r14
    0x2cd9bb2: push   rbx
    0x2cd9bb3: push   rax
    0x2cd9bb4: mov    rbx,rdi
    0x2cd9bb7: mov    esi,0x1
    0x2cd9bbc: mov    edx,0x1
    0x2cd9bc1: call   1e4f3d0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerEras, GameCore::Player::Eras>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd9bc6: mov    r14,rax
    0x2cd9bc9: mov    esi,0x2
    0x2cd9bce: mov    rdi,rbx
    0x2cd9bd1: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2cd9bd6: mov    rdi,r14
    0x2cd9bd9: mov    esi,eax
    0x2cd9bdb: call   1ebf9c0 <GameCore::Player::Eras::SetEra(GameCore::EraTypes)@plt>
    0x2cd9be0: xor    eax,eax
    0x2cd9be2: add    rsp,0x8
    0x2cd9be6: pop    rbx
    0x2cd9be7: pop    r14
    0x2cd9be9: ret
    */
    throw "TODO: reconstruct 0x2cd9bb0";
}
// XP2 pending 0x2cd9bf0
int32 GameCore::Lua::IPlayerEras::lSetStartingEra(lua_State * L) {
    /* XP2 assembly
    0x2cd9bf0: push   r14
    0x2cd9bf2: push   rbx
    0x2cd9bf3: push   rax
    0x2cd9bf4: mov    rbx,rdi
    0x2cd9bf7: mov    esi,0x1
    0x2cd9bfc: mov    edx,0x1
    0x2cd9c01: call   1e4f3d0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerEras, GameCore::Player::Eras>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd9c06: mov    r14,rax
    0x2cd9c09: mov    esi,0x2
    0x2cd9c0e: mov    rdi,rbx
    0x2cd9c11: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2cd9c16: mov    rdi,r14
    0x2cd9c19: mov    esi,eax
    0x2cd9c1b: call   1ec4100 <GameCore::Player::Eras::SetStartingEra(GameCore::EraTypes)@plt>
    0x2cd9c20: xor    eax,eax
    0x2cd9c22: add    rsp,0x8
    0x2cd9c26: pop    rbx
    0x2cd9c27: pop    r14
    0x2cd9c29: ret
    */
    throw "TODO: reconstruct 0x2cd9bf0";
}
#endif // XP2 scaffold
