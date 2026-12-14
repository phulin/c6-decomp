
#if 0 // XP2 scaffold
// GameCore::Exports::ScriptSystemUtility
// XP2 pending 0x2c92b80
GameCore::Exports::ScriptSystemUtility::ScriptSystemUtility() {
    /* XP2 assembly
    0x2c92b80: push   rbx
    0x2c92b81: mov    rbx,rdi
    0x2c92b84: call   1fa0bd0 <GameCore::Interfaces::IScriptSystemUtility1::IScriptSystemUtility1()@plt>
    0x2c92b89: mov    rax,QWORD PTR [rip+0xe7ce80]        # 3b0fa10 <vtable for GameCore::Exports::ScriptSystemUtility+0x1f500>
    0x2c92b90: add    rax,0x10
    0x2c92b94: mov    QWORD PTR [rbx],rax
    0x2c92b97: pop    rbx
    0x2c92b98: ret
    */
    throw "TODO: reconstruct 0x2c92b80";
}
// XP2 pending 0x2c92ba0
GameCore::Exports::ScriptSystemUtility::~ScriptSystemUtility() {
    /* XP2 assembly
    0x2c92ba0: ret
    */
    throw "TODO: reconstruct 0x2c92ba0";
}
// XP2 pending 0x2c92bb0
void * GameCore::Exports::ScriptSystemUtility::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c92bb0: push   r15
    0x2c92bb2: push   r14
    0x2c92bb4: push   rbx
    0x2c92bb5: mov    r15,rdx
    0x2c92bb8: mov    rbx,rsi
    0x2c92bbb: mov    r14,rdi
    0x2c92bbe: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c92bc3: mov    rcx,rdx
    0x2c92bc6: mov    rdi,rbx
    0x2c92bc9: mov    rsi,r15
    0x2c92bcc: mov    rdx,rax
    0x2c92bcf: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c92bd4: test   al,al
    0x2c92bd6: jne    2c92bf5
    0x2c92bd8: call   1e395d0 <GameCore::Interfaces::IScriptSystemUtility1::GetInterfaceId()@plt>
    0x2c92bdd: mov    rcx,rdx
    0x2c92be0: mov    rdi,rbx
    0x2c92be3: mov    rsi,r15
    0x2c92be6: mov    rdx,rax
    0x2c92be9: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c92bee: test   al,al
    0x2c92bf0: jne    2c92bf5
    0x2c92bf2: xor    r14d,r14d
    0x2c92bf5: mov    rax,r14
    0x2c92bf8: pop    rbx
    0x2c92bf9: pop    r14
    0x2c92bfb: pop    r15
    0x2c92bfd: ret
    */
    throw "TODO: reconstruct 0x2c92bb0";
}
// XP2 pending 0x2c92c10
void GameCore::Exports::ScriptSystemUtility::RegisterScriptLibraries(lua_State * L) {
    /* XP2 assembly
    0x2c92c10: mov    rdi,rsi
    0x2c92c13: jmp    1e963e0 <GameCore::Lua::Utility::RegisterScriptData(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2c92c10";
}
// XP2 pending 0x2c92c20
void GameCore::Exports::ScriptSystemUtility::RegisterScriptLibrariesForUI(lua_State * pkMainState, lua_State * pkThreadState) {
    /* XP2 assembly
    0x2c92c20: mov    rdi,rsi
    0x2c92c23: mov    rsi,rdx
    0x2c92c26: jmp    1e1d320 <GameCore::Lua::Utility::RegisterScriptDataForUI(lua_State*, lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2c92c20";
}
// XP2 pending 0x2c92c30
const GameCore::Interfaces::IPlayer1 * GameCore::Exports::ScriptSystemUtility::GetPlayer(lua_State * L, int idx) {
    /* XP2 assembly
    0x2c92c30: push   r14
    0x2c92c32: push   rbx
    0x2c92c33: push   rax
    0x2c92c34: mov    rdi,rsi
    0x2c92c37: mov    esi,edx
    0x2c92c39: call   1f8d6c0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*, int)@plt>
    0x2c92c3e: mov    rbx,rax
    0x2c92c41: test   rbx,rbx
    0x2c92c44: je     2c92c60
    0x2c92c46: mov    edi,0x20
    0x2c92c4b: call   1faacf0 <GameCore::Exports::Player::operator new(unsigned long)@plt>
    0x2c92c50: mov    r14,rax
    0x2c92c53: mov    rdi,r14
    0x2c92c56: mov    rsi,rbx
    0x2c92c59: call   1e26df0 <GameCore::Exports::Player::Player(GameCore::Cache::Player::Instance const*)@plt>
    0x2c92c5e: jmp    2c92c63
    0x2c92c60: xor    r14d,r14d
    0x2c92c63: mov    rax,r14
    0x2c92c66: add    rsp,0x8
    0x2c92c6a: pop    rbx
    0x2c92c6b: pop    r14
    0x2c92c6d: ret
    0x2c92c6e: mov    rbx,rax
    0x2c92c71: mov    rdi,r14
    0x2c92c74: call   1f0efa0 <GameCore::Exports::Player::operator delete(void*)@plt>
    0x2c92c79: mov    rdi,rbx
    0x2c92c7c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c92c30";
}
// XP2 pending 0x2c92c90
const GameCore::Interfaces::IPlot1 * GameCore::Exports::ScriptSystemUtility::GetPlot(lua_State * L, int idx) {
    /* XP2 assembly
    0x2c92c90: push   r14
    0x2c92c92: push   rbx
    0x2c92c93: push   rax
    0x2c92c94: mov    eax,edx
    0x2c92c96: xor    r14d,r14d
    0x2c92c99: xor    edx,edx
    0x2c92c9b: mov    rdi,rsi
    0x2c92c9e: mov    esi,eax
    0x2c92ca0: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2c92ca5: mov    rbx,rax
    0x2c92ca8: test   rbx,rbx
    0x2c92cab: je     2c92cc5
    0x2c92cad: mov    edi,0x20
    0x2c92cb2: call   1e9db70 <GameCore::Exports::Plot::operator new(unsigned long)@plt>
    0x2c92cb7: mov    r14,rax
    0x2c92cba: mov    rdi,r14
    0x2c92cbd: mov    rsi,rbx
    0x2c92cc0: call   1f9dfd0 <GameCore::Exports::Plot::Plot(GameCore::Cache::Map::Plot::Instance const*)@plt>
    0x2c92cc5: mov    rax,r14
    0x2c92cc8: add    rsp,0x8
    0x2c92ccc: pop    rbx
    0x2c92ccd: pop    r14
    0x2c92ccf: ret
    0x2c92cd0: mov    rbx,rax
    0x2c92cd3: mov    rdi,r14
    0x2c92cd6: call   1f25c40 <GameCore::Exports::Plot::operator delete(void*)@plt>
    0x2c92cdb: mov    rdi,rbx
    0x2c92cde: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c92c90";
}
// XP2 pending 0x2c92cf0
const GameCore::Interfaces::IUnit1 * GameCore::Exports::ScriptSystemUtility::GetUnit(lua_State * L, int idx) {
    /* XP2 assembly
    0x2c92cf0: push   r14
    0x2c92cf2: push   rbx
    0x2c92cf3: push   rax
    0x2c92cf4: mov    eax,edx
    0x2c92cf6: xor    r14d,r14d
    0x2c92cf9: xor    edx,edx
    0x2c92cfb: mov    rdi,rsi
    0x2c92cfe: mov    esi,eax
    0x2c92d00: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2c92d05: mov    rbx,rax
    0x2c92d08: test   rbx,rbx
    0x2c92d0b: je     2c92d25
    0x2c92d0d: mov    edi,0x28
    0x2c92d12: call   1eb5ea0 <GameCore::Exports::Unit::operator new(unsigned long)@plt>
    0x2c92d17: mov    r14,rax
    0x2c92d1a: mov    rdi,r14
    0x2c92d1d: mov    rsi,rbx
    0x2c92d20: call   1e5a220 <GameCore::Exports::Unit::Unit(GameCore::Cache::Unit::Instance const*)@plt>
    0x2c92d25: mov    rax,r14
    0x2c92d28: add    rsp,0x8
    0x2c92d2c: pop    rbx
    0x2c92d2d: pop    r14
    0x2c92d2f: ret
    0x2c92d30: mov    rbx,rax
    0x2c92d33: mov    rdi,r14
    0x2c92d36: call   1ec3980 <GameCore::Exports::Unit::operator delete(void*)@plt>
    0x2c92d3b: mov    rdi,rbx
    0x2c92d3e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c92cf0";
}
// XP2 pending 0x2c92d50
const GameCore::Interfaces::ICity1 * GameCore::Exports::ScriptSystemUtility::GetCity(lua_State * L, int idx) {
    /* XP2 assembly
    0x2c92d50: push   r14
    0x2c92d52: push   rbx
    0x2c92d53: push   rax
    0x2c92d54: mov    eax,edx
    0x2c92d56: xor    r14d,r14d
    0x2c92d59: xor    edx,edx
    0x2c92d5b: mov    rdi,rsi
    0x2c92d5e: mov    esi,eax
    0x2c92d60: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2c92d65: mov    rbx,rax
    0x2c92d68: test   rbx,rbx
    0x2c92d6b: je     2c92d85
    0x2c92d6d: mov    edi,0x20
    0x2c92d72: call   1f7c910 <GameCore::Exports::City::operator new(unsigned long)@plt>
    0x2c92d77: mov    r14,rax
    0x2c92d7a: mov    rdi,r14
    0x2c92d7d: mov    rsi,rbx
    0x2c92d80: call   1dffbb0 <GameCore::Exports::City::City(GameCore::Cache::City::Instance const*)@plt>
    0x2c92d85: mov    rax,r14
    0x2c92d88: add    rsp,0x8
    0x2c92d8c: pop    rbx
    0x2c92d8d: pop    r14
    0x2c92d8f: ret
    0x2c92d90: mov    rbx,rax
    0x2c92d93: mov    rdi,r14
    0x2c92d96: call   1e340d0 <GameCore::Exports::City::operator delete(void*)@plt>
    0x2c92d9b: mov    rdi,rbx
    0x2c92d9e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c92d50";
}
// XP2 pending 0x2c92db0
const GameCore::Interfaces::IDistrict1 * GameCore::Exports::ScriptSystemUtility::GetDistrict(lua_State * L, int idx) {
    /* XP2 assembly
    0x2c92db0: push   r14
    0x2c92db2: push   rbx
    0x2c92db3: push   rax
    0x2c92db4: mov    eax,edx
    0x2c92db6: xor    r14d,r14d
    0x2c92db9: xor    edx,edx
    0x2c92dbb: mov    rdi,rsi
    0x2c92dbe: mov    esi,eax
    0x2c92dc0: call   1fa9600 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2c92dc5: mov    rbx,rax
    0x2c92dc8: test   rbx,rbx
    0x2c92dcb: je     2c92de5
    0x2c92dcd: mov    edi,0x20
    0x2c92dd2: call   1e09230 <GameCore::Exports::District::operator new(unsigned long)@plt>
    0x2c92dd7: mov    r14,rax
    0x2c92dda: mov    rdi,r14
    0x2c92ddd: mov    rsi,rbx
    0x2c92de0: call   1e73450 <GameCore::Exports::District::District(GameCore::Cache::District::Instance const*)@plt>
    0x2c92de5: mov    rax,r14
    0x2c92de8: add    rsp,0x8
    0x2c92dec: pop    rbx
    0x2c92ded: pop    r14
    0x2c92def: ret
    0x2c92df0: mov    rbx,rax
    0x2c92df3: mov    rdi,r14
    0x2c92df6: call   1f90a60 <GameCore::Exports::District::operator delete(void*)@plt>
    0x2c92dfb: mov    rdi,rbx
    0x2c92dfe: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c92db0";
}
// XP2 pending 0x2c92c00
void GameCore::Exports::ScriptSystemUtility::Destroy() {
    /* XP2 assembly
    0x2c92c00: ret
    */
    throw "TODO: reconstruct 0x2c92c00";
}
// XP2 pending 0x2c92b60
void GameCore::Exports::ScriptSystemUtility::operator delete(void * p) {
    /* XP2 assembly
    0x2c92b60: push   rax
    0x2c92b61: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c92b66: pop    rax
    0x2c92b67: ret
    0x2c92b68: mov    rdi,rax
    0x2c92b6b: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c92b60";
}
// XP2 pending 0x2c92b70
void * GameCore::Exports::ScriptSystemUtility::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c92b70: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c92b70";
}
#endif // XP2 scaffold
