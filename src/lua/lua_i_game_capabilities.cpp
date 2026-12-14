
#if 0 // XP2 scaffold
// GameCore::Lua::IGameCapabilities
// XP2 pending 0x2ce9ad0
const char * GameCore::Lua::IGameCapabilities::GetInstanceName() {
    /* XP2 assembly
    0x2ce9ad0: lea    rax,[rip+0x24c445]        # 2f35f1c <typeinfo name for FAutoVariable<bool, GameCore::Game::Archaeology>+0xac>
    0x2ce9ad7: ret
    */
    throw "TODO: reconstruct 0x2ce9ad0";
}
// XP2 pending 0x2d3e7e0
GameCore::Game::Capabilities::Manager * GameCore::Lua::IGameCapabilities::GetInstance(lua_State *, int) {
    /* XP2 assembly
    0x2d3e7e0: push   rax
    0x2d3e7e1: call   1e7beb0 <GameCore::Game::Capabilities::Get()@plt>
    0x2d3e7e6: pop    rcx
    0x2d3e7e7: ret
    */
    throw "TODO: reconstruct 0x2d3e7e0";
}
// XP2 pending 0x2d3e7f0
void GameCore::Lua::IGameCapabilities::RegisterMembers(lua_State * L) {
    /* XP2 assembly
    0x2d3e7f0: mov    rsi,QWORD PTR [rip+0xdd7469]        # 3b15c60 <GameCore::Lua::IGameCapabilities::lHasCapability(lua_State*)+0xdd7450>
    0x2d3e7f7: lea    rdx,[rip+0x248e76]        # 2f87674 <GameSummaryRepository_CurrentVersion+0x4>
    0x2d3e7fe: jmp    1e6f2d0 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameCapabilities, GameCore::Game::Capabilities::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    */
    throw "TODO: reconstruct 0x2d3e7f0";
}
// XP2 pending 0x2d3e810
int32 GameCore::Lua::IGameCapabilities::lHasCapability(lua_State * L) {
    /* XP2 assembly
    0x2d3e810: push   rbp
    0x2d3e811: push   r14
    0x2d3e813: push   rbx
    0x2d3e814: mov    rbx,rdi
    0x2d3e817: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d3e81c: test   eax,eax
    0x2d3e81e: jle    2d3e882
    0x2d3e820: mov    esi,0x1
    0x2d3e825: mov    rdi,rbx
    0x2d3e828: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x2d3e82d: mov    esi,0x1
    0x2d3e832: mov    rdi,rbx
    0x2d3e835: test   eax,eax
    0x2d3e837: je     2d3e851
    0x2d3e839: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2d3e83e: mov    ebp,eax
    0x2d3e840: call   1ec7670 <GameCore::Lua::IGameCapabilities::GetInstance(lua_State*, int)@plt>
    0x2d3e845: mov    rdi,rax
    0x2d3e848: mov    esi,ebp
    0x2d3e84a: call   1f2d3b0 <GameCore::Game::Capabilities::Manager::HasCapability(unsigned int) const@plt>
    0x2d3e84f: jmp    2d3e884
    0x2d3e851: call   1f90940 <lua_isstring(lua_State*, int)@plt>
    0x2d3e856: test   eax,eax
    0x2d3e858: je     2d3e882
    0x2d3e85a: mov    esi,0x1
    0x2d3e85f: mov    rdi,rbx
    0x2d3e862: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2d3e867: mov    r14,rax
    0x2d3e86a: cmp    BYTE PTR [r14],0x0
    0x2d3e86e: je     2d3e882
    0x2d3e870: call   1ec7670 <GameCore::Lua::IGameCapabilities::GetInstance(lua_State*, int)@plt>
    0x2d3e875: mov    rdi,rax
    0x2d3e878: mov    rsi,r14
    0x2d3e87b: call   1eb7780 <GameCore::Game::Capabilities::Manager::HasCapability(char const*) const@plt>
    0x2d3e880: jmp    2d3e84f
    0x2d3e882: xor    eax,eax
    0x2d3e884: movzx  esi,al
    0x2d3e887: mov    rdi,rbx
    0x2d3e88a: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d3e88f: mov    eax,0x1
    0x2d3e894: pop    rbx
    0x2d3e895: pop    r14
    0x2d3e897: pop    rbp
    0x2d3e898: ret
    */
    throw "TODO: reconstruct 0x2d3e810";
}
#endif // XP2 scaffold
