
#if 0 // XP2 scaffold
// GameCore::Lua::ITunerManager
// XP2 pending 0x2ce9d50
const char * GameCore::Lua::ITunerManager::GetInstanceName() {
    /* XP2 assembly
    0x2ce9d50: lea    rax,[rip+0x2227e7]        # 2f0c53e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityTrade, GameCore::Cache::City::Trade>+0x15e>
    0x2ce9d57: ret
    */
    throw "TODO: reconstruct 0x2ce9d50";
}
// XP2 pending 0x2d3ec10
GameCore::Tuner::Manager * GameCore::Lua::ITunerManager::GetInstance(lua_State *, int) {
    /* XP2 assembly
    0x2d3ec10: xor    eax,eax
    0x2d3ec12: ret
    */
    throw "TODO: reconstruct 0x2d3ec10";
}
// XP2 pending 0x2d3ec20
void GameCore::Lua::ITunerManager::RegisterMembers(lua_State * L) {
    /* XP2 assembly
    0x2d3ec20: mov    rsi,QWORD PTR [rip+0xdd2659]        # 3b11280 <GameCore::Lua::ITunerManager::lRequestUpdate(lua_State*)+0xdd2640>
    0x2d3ec27: lea    rdx,[rip+0x248a78]        # 2f876a6 <GameSummaryRepository_CurrentVersion+0x36>
    0x2d3ec2e: jmp    1e3c570 <GameCore::Lua::StaticInstance<GameCore::Lua::ITunerManager, GameCore::Tuner::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    */
    throw "TODO: reconstruct 0x2d3ec20";
}
// XP2 pending 0x2d3ec40
int32 GameCore::Lua::ITunerManager::lRequestUpdate(lua_State * L) {
    /* XP2 assembly
    0x2d3ec40: push   rbx
    0x2d3ec41: sub    rsp,0x10
    0x2d3ec45: mov    rbx,rdi
    0x2d3ec48: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d3ec4d: test   eax,eax
    0x2d3ec4f: jle    2d3ec62
    0x2d3ec51: mov    esi,0x1
    0x2d3ec56: mov    rdi,rbx
    0x2d3ec59: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2d3ec5e: mov    edx,eax
    0x2d3ec60: jmp    2d3ec64
    0x2d3ec62: xor    edx,edx
    0x2d3ec64: lea    rdi,[rsp+0x8]
    0x2d3ec69: mov    esi,0x2b5a0873
    0x2d3ec6e: call   1ee2720 <GameCore::Reporting::Event::Type::Type(unsigned int, unsigned int)@plt>
    0x2d3ec73: mov    rdi,QWORD PTR [rsp+0x8]
    0x2d3ec78: call   1ef19d0 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type)@plt>
    0x2d3ec7d: xor    eax,eax
    0x2d3ec7f: add    rsp,0x10
    0x2d3ec83: pop    rbx
    0x2d3ec84: ret
    */
    throw "TODO: reconstruct 0x2d3ec40";
}
#endif // XP2 scaffold
