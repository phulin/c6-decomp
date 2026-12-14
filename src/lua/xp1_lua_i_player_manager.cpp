
#if 0 // XP2 scaffold
// GameCore::Lua::XP1::IPlayerManager
// XP2 pending 0x2cead30
GameCore::Lua::XP1::IPlayerManager::IPlayerManager() {
    /* XP2 assembly
    0x2cead30: push   rbx
    0x2cead31: mov    rbx,rdi
    0x2cead34: call   1e26d40 <GameCore::Lua::IPlayerManager::IPlayerManager()@plt>
    0x2cead39: mov    rax,QWORD PTR [rip+0xe2d460]        # 3b181a0 <vtable for GameCore::Lua::XP1::IPlayerManager+0x24990>
    0x2cead40: add    rax,0x10
    0x2cead44: mov    QWORD PTR [rbx],rax
    0x2cead47: pop    rbx
    0x2cead48: ret
    */
    throw "TODO: reconstruct 0x2cead30";
}
// XP2 pending 0x2ceac20
void GameCore::Lua::XP1::IPlayerManager::Register(lua_State * L) {
    /* XP2 assembly
    0x2ceac20: push   r15
    0x2ceac22: push   r14
    0x2ceac24: push   rbx
    0x2ceac25: mov    r14,rdi
    0x2ceac28: mov    r15,QWORD PTR [rip+0xe23d51]        # 3b0e980 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>::ms_pkInitializer-0xf8868>
    0x2ceac2f: cmp    QWORD PTR [r15],0x0
    0x2ceac33: jne    2ceac7d
    0x2ceac35: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2ceac3a: lea    rdx,[rip+0x298673]        # 2f832b4 <typeinfo name for GameCore::Lua::XP1::IPlayerCulture+0x24>
    0x2ceac41: mov    edi,0x8
    0x2ceac46: mov    ecx,0x18
    0x2ceac4b: mov    r8d,0x33
    0x2ceac51: xor    r9d,r9d
    0x2ceac54: mov    esi,eax
    0x2ceac56: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2ceac5b: mov    rbx,rax
    0x2ceac5e: mov    QWORD PTR [rbx],0x0
    0x2ceac65: mov    rdi,rbx
    0x2ceac68: call   1f8b140 <GameCore::Lua::XP1::IPlayerManager::IPlayerManager()@plt>
    0x2ceac6d: mov    rdi,QWORD PTR [r15]
    0x2ceac70: mov    QWORD PTR [r15],rbx
    0x2ceac73: test   rdi,rdi
    0x2ceac76: je     2ceac7d
    0x2ceac78: call   1e79f60 <operator delete(void*)@plt>
    0x2ceac7d: mov    rdi,r14
    0x2ceac80: pop    rbx
    0x2ceac81: pop    r14
    0x2ceac83: pop    r15
    0x2ceac85: jmp    1ea9250 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>::RegisterMethods(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2ceac20";
}
// XP2 pending 0x2ceac90
void GameCore::Lua::XP1::IPlayerManager::RegisterMembers(lua_State * L) {
    /* XP2 assembly
    0x2ceac90: push   rbx
    0x2ceac91: mov    rbx,rsi
    0x2ceac94: call   1f7d160 <GameCore::Lua::IPlayerManager::RegisterMembers(lua_State*)@plt>
    0x2ceac99: mov    rsi,QWORD PTR [rip+0xe2ed38]        # 3b199d8 <GameCore::Lua::XP1::IPlayerManager::lGetFreeCitiesPlayer(lua_State*)+0xe2ed08>
    0x2ceaca0: lea    rdx,[rip+0x298663]        # 2f8330a <typeinfo name for GameCore::Lua::XP1::IPlayerCulture+0x7a>
    0x2ceaca7: mov    rdi,rbx
    0x2ceacaa: call   1fb50b0 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ceacaf: mov    rsi,QWORD PTR [rip+0xe2c9e2]        # 3b17698 <GameCore::Lua::XP1::IPlayerManager::lGetFreeCitiesPlayerID(lua_State*)+0xe2c998>
    0x2ceacb6: lea    rdx,[rip+0x298661]        # 2f8331e <typeinfo name for GameCore::Lua::XP1::IPlayerCulture+0x8e>
    0x2ceacbd: mov    rdi,rbx
    0x2ceacc0: pop    rbx
    0x2ceacc1: jmp    1fb50b0 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    */
    throw "TODO: reconstruct 0x2ceac90";
}
// XP2 pending 0x2ceacd0
int32 GameCore::Lua::XP1::IPlayerManager::lGetFreeCitiesPlayer(lua_State * L) {
    /* XP2 assembly
    0x2ceacd0: push   rbx
    0x2ceacd1: mov    rbx,rdi
    0x2ceacd4: call   1e606c0 <GameCore::FreeCities::Manager::Get()@plt>
    0x2ceacd9: mov    rdi,rax
    0x2ceacdc: call   1e44840 <GameCore::FreeCities::Manager::GetPlayer() const@plt>
    0x2ceace1: mov    rdi,rax
    0x2ceace4: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2ceace9: mov    rdi,rbx
    0x2ceacec: mov    esi,eax
    0x2ceacee: call   1fabf00 <GameCore::Lua::IPlayer::PushPlayer(lua_State*, GameCore::PlayerTypes)@plt>
    0x2ceacf3: mov    eax,0x1
    0x2ceacf8: pop    rbx
    0x2ceacf9: ret
    */
    throw "TODO: reconstruct 0x2ceacd0";
}
// XP2 pending 0x2cead00
int32 GameCore::Lua::XP1::IPlayerManager::lGetFreeCitiesPlayerID(lua_State * L) {
    /* XP2 assembly
    0x2cead00: push   rbx
    0x2cead01: mov    rbx,rdi
    0x2cead04: call   1e606c0 <GameCore::FreeCities::Manager::Get()@plt>
    0x2cead09: mov    rdi,rax
    0x2cead0c: call   1e44840 <GameCore::FreeCities::Manager::GetPlayer() const@plt>
    0x2cead11: mov    rdi,rax
    0x2cead14: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2cead19: mov    rdi,rbx
    0x2cead1c: mov    esi,eax
    0x2cead1e: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cead23: mov    eax,0x1
    0x2cead28: pop    rbx
    0x2cead29: ret
    */
    throw "TODO: reconstruct 0x2cead00";
}
#endif // XP2 scaffold
