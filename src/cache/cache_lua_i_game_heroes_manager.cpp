
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IGameHeroesManager
// XP2 pending 0x278fd90
GameCore::Cache::Lua::IGameHeroesManager::IGameHeroesManager() {
    /* XP2 assembly
    0x278fd90: mov    rax,QWORD PTR [rip+0x137f6c1]        # 3b0f458 <vtable for GameCore::Cache::Lua::IGameHeroesManager+0x58a08>
    0x278fd97: add    rax,0x10
    0x278fd9b: mov    QWORD PTR [rdi],rax
    0x278fd9e: ret
    */
    throw "TODO: reconstruct 0x278fd90";
}
// XP2 pending 0x278fae0
void GameCore::Cache::Lua::IGameHeroesManager::Register(lua_State * L) {
    /* XP2 assembly
    0x278fae0: push   r14
    0x278fae2: push   rbx
    0x278fae3: push   rax
    0x278fae4: mov    r14,QWORD PTR [rip+0x13865c5]        # 3b160b0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>::ms_pkInitializer-0xeca70>
    0x278faeb: cmp    QWORD PTR [r14],0x0
    0x278faef: je     278faf9
    0x278faf1: add    rsp,0x8
    0x278faf5: pop    rbx
    0x278faf6: pop    r14
    0x278faf8: ret
    0x278faf9: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x278fafe: lea    rdx,[rip+0x77ec63]        # 2f0e768 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>+0x58>
    0x278fb05: mov    edi,0x8
    0x278fb0a: mov    ecx,0x19
    0x278fb0f: mov    r8d,0x33
    0x278fb15: xor    r9d,r9d
    0x278fb18: mov    esi,eax
    0x278fb1a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x278fb1f: mov    rbx,rax
    0x278fb22: mov    QWORD PTR [rbx],0x0
    0x278fb29: mov    rdi,rbx
    0x278fb2c: call   1fb4740 <GameCore::Cache::Lua::IGameHeroesManager::IGameHeroesManager()@plt>
    0x278fb31: mov    rdi,QWORD PTR [r14]
    0x278fb34: mov    QWORD PTR [r14],rbx
    0x278fb37: test   rdi,rdi
    0x278fb3a: je     278faf1
    0x278fb3c: add    rsp,0x8
    0x278fb40: pop    rbx
    0x278fb41: pop    r14
    0x278fb43: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x278fae0";
}
// XP2 pending 0x278fb60
void GameCore::Cache::Lua::IGameHeroesManager::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x278fb60: push   rbp
    0x278fb61: push   rbx
    0x278fb62: push   rax
    0x278fb63: mov    ebp,edx
    0x278fb65: mov    rbx,rsi
    0x278fb68: mov    rsi,QWORD PTR [rip+0x1379681]        # 3b091f0 <GameCore::Cache::Lua::IGameHeroesManager::lGetUnitHeroClass(lua_State*)+0x1379440>
    0x278fb6f: lea    rcx,[rip+0x77ec51]        # 2f0e7c7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>+0xb7>
    0x278fb76: xor    edx,edx
    0x278fb78: xor    r8d,r8d
    0x278fb7b: mov    rdi,rbx
    0x278fb7e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278fb83: lea    rdx,[rip+0x77ec3e]        # 2f0e7c8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>+0xb8>
    0x278fb8a: mov    rdi,rbx
    0x278fb8d: mov    esi,ebp
    0x278fb8f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278fb94: mov    rsi,QWORD PTR [rip+0x138dc35]        # 3b1d7d0 <GameCore::Cache::Lua::IGameHeroesManager::lIsHeroDiscovered(lua_State*)+0x138da10>
    0x278fb9b: lea    rcx,[rip+0x77ec37]        # 2f0e7d9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>+0xc9>
    0x278fba2: xor    edx,edx
    0x278fba4: xor    r8d,r8d
    0x278fba7: mov    rdi,rbx
    0x278fbaa: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278fbaf: lea    rdx,[rip+0x77ec24]        # 2f0e7da <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>+0xca>
    0x278fbb6: mov    rdi,rbx
    0x278fbb9: mov    esi,ebp
    0x278fbbb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278fbc0: mov    rsi,QWORD PTR [rip+0x1376679]        # 3b06240 <GameCore::Cache::Lua::IGameHeroesManager::lGetHeroClaimPlayer(lua_State*)+0x1376470>
    0x278fbc7: lea    rcx,[rip+0x77ec1d]        # 2f0e7eb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>+0xdb>
    0x278fbce: xor    edx,edx
    0x278fbd0: xor    r8d,r8d
    0x278fbd3: mov    rdi,rbx
    0x278fbd6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278fbdb: lea    rdx,[rip+0x77ec0a]        # 2f0e7ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>+0xdc>
    0x278fbe2: mov    rdi,rbx
    0x278fbe5: mov    esi,ebp
    0x278fbe7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278fbec: mov    rsi,QWORD PTR [rip+0x137eded]        # 3b0e9e0 <GameCore::Cache::Lua::IGameHeroesManager::lGetHeroOriginCityID(lua_State*)+0x137ed60>
    0x278fbf3: lea    rcx,[rip+0x77ec05]        # 2f0e7ff <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>+0xef>
    0x278fbfa: xor    edx,edx
    0x278fbfc: xor    r8d,r8d
    0x278fbff: mov    rdi,rbx
    0x278fc02: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278fc07: lea    rdx,[rip+0x77ebf2]        # 2f0e800 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>+0xf0>
    0x278fc0e: mov    rdi,rbx
    0x278fc11: mov    esi,ebp
    0x278fc13: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278fc18: mov    rsi,QWORD PTR [rip+0x1383159]        # 3b12d78 <GameCore::Cache::Lua::IGameHeroesManager::lGetPlayerHeroOriginBuildingType(lua_State*)+0x1383078>
    0x278fc1f: lea    rcx,[rip+0x77ebee]        # 2f0e814 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>+0x104>
    0x278fc26: xor    edx,edx
    0x278fc28: xor    r8d,r8d
    0x278fc2b: mov    rdi,rbx
    0x278fc2e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278fc33: lea    rdx,[rip+0x77ebdb]        # 2f0e815 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>+0x105>
    0x278fc3a: mov    rdi,rbx
    0x278fc3d: mov    esi,ebp
    0x278fc3f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278fc44: mov    rsi,QWORD PTR [rip+0x137b01d]        # 3b0ac68 <GameCore::Cache::Lua::IGameHeroesManager::lGetHeroClassBaseCharges(lua_State*)+0x137af18>
    0x278fc4b: lea    rcx,[rip+0x77ebe3]        # 2f0e835 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>+0x125>
    0x278fc52: xor    edx,edx
    0x278fc54: xor    r8d,r8d
    0x278fc57: mov    rdi,rbx
    0x278fc5a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278fc5f: lea    rdx,[rip+0x77ebd0]        # 2f0e836 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>+0x126>
    0x278fc66: mov    rdi,rbx
    0x278fc69: mov    esi,ebp
    0x278fc6b: add    rsp,0x8
    0x278fc6f: pop    rbx
    0x278fc70: pop    rbp
    0x278fc71: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x278fb60";
}
// XP2 pending 0x278fb50
void GameCore::Cache::Lua::IGameHeroesManager::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x278fb50: jmp    1e874f0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x278fb50";
}
// XP2 pending 0x278b220
const char * GameCore::Cache::Lua::IGameHeroesManager::GetTypeName() {
    /* XP2 assembly
    0x278b220: lea    rax,[rip+0x7820ef]        # 2f0d316 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x4c6>
    0x278b227: ret
    */
    throw "TODO: reconstruct 0x278b220";
}
// XP2 pending 0x278fdb0
int32 GameCore::Cache::Lua::IGameHeroesManager::lGetUnitHeroClass(lua_State * L) {
    /* XP2 assembly
    0x278fdb0: mov    rsi,QWORD PTR [rip+0x138bec1]        # 3b1bc78 <GameCore::Cache::Game::HeroesManager::GetUnitHeroClass(GameCore::UnitTypes) const+0x13c0eb8>
    0x278fdb7: xor    edx,edx
    0x278fdb9: jmp    1f238f0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>::BasicLuaMethod<GameCore::HeroClassTypes, GameCore::UnitTypes>(lua_State*, GameCore::HeroClassTypes (GameCore::Cache::Game::HeroesManager::*)(GameCore::UnitTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x278fdb0";
}
// XP2 pending 0x278fdc0
int32 GameCore::Cache::Lua::IGameHeroesManager::lIsHeroDiscovered(lua_State * L) {
    /* XP2 assembly
    0x278fdc0: mov    rsi,QWORD PTR [rip+0x137d0f9]        # 3b0cec0 <GameCore::Cache::Game::HeroesManager::IsHeroDiscovered(GameCore::PlayerTypes, GameCore::HeroClassTypes)+0x13b2090>
    0x278fdc7: xor    edx,edx
    0x278fdc9: jmp    1f38df0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>::BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::HeroClassTypes>(lua_State*, bool (GameCore::Cache::Game::HeroesManager::*)(GameCore::PlayerTypes, GameCore::HeroClassTypes))@plt>
    */
    throw "TODO: reconstruct 0x278fdc0";
}
// XP2 pending 0x278fdd0
int32 GameCore::Cache::Lua::IGameHeroesManager::lGetHeroClaimPlayer(lua_State * L) {
    /* XP2 assembly
    0x278fdd0: mov    rsi,QWORD PTR [rip+0x1377d69]        # 3b07b40 <GameCore::Cache::Game::HeroesManager::GetHeroClaimPlayer(GameCore::HeroClassTypes)+0x13accb0>
    0x278fdd7: xor    edx,edx
    0x278fdd9: jmp    1ead110 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>::BasicLuaMethod<GameCore::PlayerTypes, GameCore::HeroClassTypes>(lua_State*, GameCore::PlayerTypes (GameCore::Cache::Game::HeroesManager::*)(GameCore::HeroClassTypes))@plt>
    */
    throw "TODO: reconstruct 0x278fdd0";
}
// XP2 pending 0x278fc80
int32 GameCore::Cache::Lua::IGameHeroesManager::lGetHeroOriginCityID(lua_State * L) {
    /* XP2 assembly
    0x278fc80: push   rbp
    0x278fc81: push   r15
    0x278fc83: push   r14
    0x278fc85: push   rbx
    0x278fc86: sub    rsp,0x18
    0x278fc8a: mov    rbx,rdi
    0x278fc8d: mov    esi,0x1
    0x278fc92: mov    edx,0x1
    0x278fc97: call   1f20bd0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>::GetInstance(lua_State*, int, bool)@plt>
    0x278fc9c: mov    r14,rax
    0x278fc9f: mov    esi,0x2
    0x278fca4: mov    rdi,rbx
    0x278fca7: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x278fcac: mov    ebp,eax
    0x278fcae: lea    rdi,[rsp+0x8]
    0x278fcb3: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x278fcb8: test   r14,r14
    0x278fcbb: je     278fce1
    0x278fcbd: cmp    ebp,0xffffffff
    0x278fcc0: je     278fce1
    0x278fcc2: lea    r15,[rsp+0x10]
    0x278fcc7: mov    rdi,r15
    0x278fcca: mov    rsi,r14
    0x278fccd: mov    edx,ebp
    0x278fccf: call   1f367e0 <GameCore::Cache::Game::HeroesManager::GetHeroOriginCityID(GameCore::HeroClassTypes) const@plt>
    0x278fcd4: lea    rdi,[rsp+0x8]
    0x278fcd9: mov    rsi,r15
    0x278fcdc: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x278fce1: lea    rsi,[rsp+0x8]
    0x278fce6: mov    rdi,rbx
    0x278fce9: call   1e220b0 <Lua::Details::Push(lua_State*, GameCore::Player::ComponentID const&)@plt>
    0x278fcee: mov    eax,0x1
    0x278fcf3: add    rsp,0x18
    0x278fcf7: pop    rbx
    0x278fcf8: pop    r14
    0x278fcfa: pop    r15
    0x278fcfc: pop    rbp
    0x278fcfd: ret
    */
    throw "TODO: reconstruct 0x278fc80";
}
// XP2 pending 0x278fd00
int32 GameCore::Cache::Lua::IGameHeroesManager::lGetPlayerHeroOriginBuildingType(lua_State * L) {
    /* XP2 assembly
    0x278fd00: push   r14
    0x278fd02: push   rbx
    0x278fd03: push   rax
    0x278fd04: mov    rbx,rdi
    0x278fd07: mov    esi,0x1
    0x278fd0c: mov    edx,0x1
    0x278fd11: call   1f20bd0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>::GetInstance(lua_State*, int, bool)@plt>
    0x278fd16: mov    r14,rax
    0x278fd19: mov    esi,0x2
    0x278fd1e: mov    rdi,rbx
    0x278fd21: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x278fd26: mov    rdi,r14
    0x278fd29: mov    esi,eax
    0x278fd2b: call   1f6b300 <GameCore::Cache::Game::HeroesManager::GetPlayerHeroOriginBuildingType(GameCore::PlayerTypes) const@plt>
    0x278fd30: mov    rdi,rbx
    0x278fd33: mov    esi,eax
    0x278fd35: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x278fd3a: mov    eax,0x1
    0x278fd3f: add    rsp,0x8
    0x278fd43: pop    rbx
    0x278fd44: pop    r14
    0x278fd46: ret
    */
    throw "TODO: reconstruct 0x278fd00";
}
// XP2 pending 0x278fd50
int32 GameCore::Cache::Lua::IGameHeroesManager::lGetHeroClassBaseCharges(lua_State * L) {
    /* XP2 assembly
    0x278fd50: push   rbx
    0x278fd51: mov    rbx,rdi
    0x278fd54: mov    esi,0x1
    0x278fd59: mov    edx,0x1
    0x278fd5e: call   1f20bd0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>::GetInstance(lua_State*, int, bool)@plt>
    0x278fd63: mov    esi,0x2
    0x278fd68: mov    rdi,rbx
    0x278fd6b: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x278fd70: mov    edi,eax
    0x278fd72: call   1f07ee0 <GameCore::Game::HeroesManager::GetHeroClassBaseCharges(GameCore::HeroClassTypes)@plt>
    0x278fd77: mov    rdi,rbx
    0x278fd7a: mov    esi,eax
    0x278fd7c: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x278fd81: mov    eax,0x1
    0x278fd86: pop    rbx
    0x278fd87: ret
    */
    throw "TODO: reconstruct 0x278fd50";
}
#endif // XP2 scaffold
