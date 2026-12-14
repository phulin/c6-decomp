
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IQuestsManager
// XP2 pending 0x27ab170
GameCore::Cache::Lua::IQuestsManager::IQuestsManager() {
    /* XP2 assembly
    0x27ab170: mov    rax,QWORD PTR [rip+0x1371091]        # 3b1c208 <vtable for GameCore::Cache::Lua::IQuestsManager+0x64a88>
    0x27ab177: add    rax,0x10
    0x27ab17b: mov    QWORD PTR [rdi],rax
    0x27ab17e: ret
    */
    throw "TODO: reconstruct 0x27ab170";
}
// XP2 pending 0x27aae20
void GameCore::Cache::Lua::IQuestsManager::Register(lua_State * L) {
    /* XP2 assembly
    0x27aae20: push   r14
    0x27aae22: push   rbx
    0x27aae23: push   rax
    0x27aae24: mov    r14,QWORD PTR [rip+0x136305d]        # 3b0de88 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>::ms_pkInitializer-0xf4c78>
    0x27aae2b: cmp    QWORD PTR [r14],0x0
    0x27aae2f: je     27aae39
    0x27aae31: add    rsp,0x8
    0x27aae35: pop    rbx
    0x27aae36: pop    r14
    0x27aae38: ret
    0x27aae39: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27aae3e: lea    rdx,[rip+0x768158]        # 2f12f9d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerWMDs, GameCore::Cache::Player::WMDs>+0x4d>
    0x27aae45: mov    edi,0x8
    0x27aae4a: mov    ecx,0x19
    0x27aae4f: mov    r8d,0x33
    0x27aae55: xor    r9d,r9d
    0x27aae58: mov    esi,eax
    0x27aae5a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27aae5f: mov    rbx,rax
    0x27aae62: mov    QWORD PTR [rbx],0x0
    0x27aae69: mov    rdi,rbx
    0x27aae6c: call   1e40d30 <GameCore::Cache::Lua::IQuestsManager::IQuestsManager()@plt>
    0x27aae71: mov    rdi,QWORD PTR [r14]
    0x27aae74: mov    QWORD PTR [r14],rbx
    0x27aae77: test   rdi,rdi
    0x27aae7a: je     27aae31
    0x27aae7c: add    rsp,0x8
    0x27aae80: pop    rbx
    0x27aae81: pop    r14
    0x27aae83: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x27aae20";
}
// XP2 pending 0x27aaea0
void GameCore::Cache::Lua::IQuestsManager::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x27aaea0: push   rbp
    0x27aaea1: push   rbx
    0x27aaea2: push   rax
    0x27aaea3: mov    ebp,edx
    0x27aaea5: mov    rbx,rsi
    0x27aaea8: mov    rsi,QWORD PTR [rip+0x1370081]        # 3b1af30 <GameCore::Cache::Lua::IQuestsManager::lHasActiveQuestFromPlayer(lua_State*)+0x136fda0>
    0x27aaeaf: lea    rcx,[rip+0x768142]        # 2f12ff8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerWMDs, GameCore::Cache::Player::WMDs>+0xa8>
    0x27aaeb6: xor    edx,edx
    0x27aaeb8: xor    r8d,r8d
    0x27aaebb: mov    rdi,rbx
    0x27aaebe: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27aaec3: lea    rdx,[rip+0x76812f]        # 2f12ff9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerWMDs, GameCore::Cache::Player::WMDs>+0xa9>
    0x27aaeca: mov    rdi,rbx
    0x27aaecd: mov    esi,ebp
    0x27aaecf: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27aaed4: mov    rsi,QWORD PTR [rip+0x13674ad]        # 3b12388 <GameCore::Cache::Lua::IQuestsManager::lGetActiveQuestName(lua_State*)+0x1367428>
    0x27aaedb: lea    rcx,[rip+0x768130]        # 2f13012 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerWMDs, GameCore::Cache::Player::WMDs>+0xc2>
    0x27aaee2: xor    edx,edx
    0x27aaee4: xor    r8d,r8d
    0x27aaee7: mov    rdi,rbx
    0x27aaeea: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27aaeef: lea    rdx,[rip+0x76811d]        # 2f13013 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerWMDs, GameCore::Cache::Player::WMDs>+0xc3>
    0x27aaef6: mov    rdi,rbx
    0x27aaef9: mov    esi,ebp
    0x27aaefb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27aaf00: mov    rsi,QWORD PTR [rip+0x1369ee1]        # 3b14de8 <GameCore::Cache::Lua::IQuestsManager::lGetActiveQuestDescription(lua_State*)+0x1369dd8>
    0x27aaf07: lea    rcx,[rip+0x768118]        # 2f13026 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerWMDs, GameCore::Cache::Player::WMDs>+0xd6>
    0x27aaf0e: xor    edx,edx
    0x27aaf10: xor    r8d,r8d
    0x27aaf13: mov    rdi,rbx
    0x27aaf16: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27aaf1b: lea    rdx,[rip+0x768105]        # 2f13027 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerWMDs, GameCore::Cache::Player::WMDs>+0xd7>
    0x27aaf22: mov    rdi,rbx
    0x27aaf25: mov    esi,ebp
    0x27aaf27: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27aaf2c: mov    rsi,QWORD PTR [rip+0x1360825]        # 3b0b758 <GameCore::Cache::Lua::IQuestsManager::lGetActiveQuestReward(lua_State*)+0x1360698>
    0x27aaf33: lea    rcx,[rip+0x768107]        # 2f13041 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerWMDs, GameCore::Cache::Player::WMDs>+0xf1>
    0x27aaf3a: xor    edx,edx
    0x27aaf3c: xor    r8d,r8d
    0x27aaf3f: mov    rdi,rbx
    0x27aaf42: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27aaf47: lea    rdx,[rip+0x7680f4]        # 2f13042 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerWMDs, GameCore::Cache::Player::WMDs>+0xf2>
    0x27aaf4e: mov    rdi,rbx
    0x27aaf51: mov    esi,ebp
    0x27aaf53: add    rsp,0x8
    0x27aaf57: pop    rbx
    0x27aaf58: pop    rbp
    0x27aaf59: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x27aaea0";
}
// XP2 pending 0x27aae90
void GameCore::Cache::Lua::IQuestsManager::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27aae90: jmp    1f96550 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x27aae90";
}
// XP2 pending 0x278b200
const char * GameCore::Cache::Lua::IQuestsManager::GetTypeName() {
    /* XP2 assembly
    0x278b200: lea    rax,[rip+0x7820e5]        # 2f0d2ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x49c>
    0x278b207: ret
    */
    throw "TODO: reconstruct 0x278b200";
}
// XP2 pending 0x27ab190
int32 GameCore::Cache::Lua::IQuestsManager::lHasActiveQuestFromPlayer(lua_State * L) {
    /* XP2 assembly
    0x27ab190: mov    rsi,QWORD PTR [rip+0x136e4d1]        # 3b19668 <GameCore::Cache::Quests::Manager::HasActiveQuestFromPlayer(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes) const+0x1320938>
    0x27ab197: xor    edx,edx
    0x27ab199: jmp    1e3c660 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>::BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes>(lua_State*, bool (GameCore::Cache::Quests::Manager::*)(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27ab190";
}
// XP2 pending 0x27aaf60
int32 GameCore::Cache::Lua::IQuestsManager::lGetActiveQuestName(lua_State * L) {
    /* XP2 assembly
    0x27aaf60: push   rbp
    0x27aaf61: push   r15
    0x27aaf63: push   r14
    0x27aaf65: push   r12
    0x27aaf67: push   rbx
    0x27aaf68: sub    rsp,0x10
    0x27aaf6c: mov    rbx,rdi
    0x27aaf6f: mov    esi,0x1
    0x27aaf74: mov    edx,0x1
    0x27aaf79: call   1eace10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x27aaf7e: mov    r14,rax
    0x27aaf81: mov    esi,0x2
    0x27aaf86: mov    rdi,rbx
    0x27aaf89: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27aaf8e: mov    r15d,eax
    0x27aaf91: mov    esi,0x3
    0x27aaf96: mov    rdi,rbx
    0x27aaf99: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27aaf9e: mov    ebp,eax
    0x27aafa0: mov    esi,0x4
    0x27aafa5: mov    rdi,rbx
    0x27aafa8: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27aafad: lea    r12,[rsp+0x8]
    0x27aafb2: mov    rdi,r12
    0x27aafb5: mov    rsi,r14
    0x27aafb8: mov    edx,r15d
    0x27aafbb: mov    ecx,ebp
    0x27aafbd: mov    r8d,eax
    0x27aafc0: call   1f6ced0 <GameCore::Cache::Quests::Manager::GetActiveQuestName(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes) const@plt>
    0x27aafc5: mov    rdi,r12
    0x27aafc8: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x27aafcd: mov    rdi,rbx
    0x27aafd0: mov    rsi,rax
    0x27aafd3: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27aafd8: lea    rdi,[rsp+0x8]
    0x27aafdd: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x27aafe2: mov    eax,0x1
    0x27aafe7: add    rsp,0x10
    0x27aafeb: pop    rbx
    0x27aafec: pop    r12
    0x27aafee: pop    r14
    0x27aaff0: pop    r15
    0x27aaff2: pop    rbp
    0x27aaff3: ret
    0x27aaff4: mov    rbx,rax
    0x27aaff7: lea    rdi,[rsp+0x8]
    0x27aaffc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x27ab001: mov    rdi,rbx
    0x27ab004: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27aaf60";
}
// XP2 pending 0x27ab010
int32 GameCore::Cache::Lua::IQuestsManager::lGetActiveQuestDescription(lua_State * L) {
    /* XP2 assembly
    0x27ab010: push   rbp
    0x27ab011: push   r15
    0x27ab013: push   r14
    0x27ab015: push   r12
    0x27ab017: push   rbx
    0x27ab018: sub    rsp,0x10
    0x27ab01c: mov    rbx,rdi
    0x27ab01f: mov    esi,0x1
    0x27ab024: mov    edx,0x1
    0x27ab029: call   1eace10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x27ab02e: mov    r14,rax
    0x27ab031: mov    esi,0x2
    0x27ab036: mov    rdi,rbx
    0x27ab039: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27ab03e: mov    r15d,eax
    0x27ab041: mov    esi,0x3
    0x27ab046: mov    rdi,rbx
    0x27ab049: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27ab04e: mov    ebp,eax
    0x27ab050: mov    esi,0x4
    0x27ab055: mov    rdi,rbx
    0x27ab058: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27ab05d: lea    r12,[rsp+0x8]
    0x27ab062: mov    rdi,r12
    0x27ab065: mov    rsi,r14
    0x27ab068: mov    edx,r15d
    0x27ab06b: mov    ecx,ebp
    0x27ab06d: mov    r8d,eax
    0x27ab070: call   1e4c480 <GameCore::Cache::Quests::Manager::GetActiveQuestDescription(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes) const@plt>
    0x27ab075: mov    rdi,r12
    0x27ab078: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x27ab07d: mov    rdi,rbx
    0x27ab080: mov    rsi,rax
    0x27ab083: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27ab088: lea    rdi,[rsp+0x8]
    0x27ab08d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x27ab092: mov    eax,0x1
    0x27ab097: add    rsp,0x10
    0x27ab09b: pop    rbx
    0x27ab09c: pop    r12
    0x27ab09e: pop    r14
    0x27ab0a0: pop    r15
    0x27ab0a2: pop    rbp
    0x27ab0a3: ret
    0x27ab0a4: mov    rbx,rax
    0x27ab0a7: lea    rdi,[rsp+0x8]
    0x27ab0ac: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x27ab0b1: mov    rdi,rbx
    0x27ab0b4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27ab010";
}
// XP2 pending 0x27ab0c0
int32 GameCore::Cache::Lua::IQuestsManager::lGetActiveQuestReward(lua_State * L) {
    /* XP2 assembly
    0x27ab0c0: push   rbp
    0x27ab0c1: push   r15
    0x27ab0c3: push   r14
    0x27ab0c5: push   r12
    0x27ab0c7: push   rbx
    0x27ab0c8: sub    rsp,0x10
    0x27ab0cc: mov    rbx,rdi
    0x27ab0cf: mov    esi,0x1
    0x27ab0d4: mov    edx,0x1
    0x27ab0d9: call   1eace10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x27ab0de: mov    r14,rax
    0x27ab0e1: mov    esi,0x2
    0x27ab0e6: mov    rdi,rbx
    0x27ab0e9: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27ab0ee: mov    r15d,eax
    0x27ab0f1: mov    esi,0x3
    0x27ab0f6: mov    rdi,rbx
    0x27ab0f9: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27ab0fe: mov    ebp,eax
    0x27ab100: mov    esi,0x4
    0x27ab105: mov    rdi,rbx
    0x27ab108: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27ab10d: lea    r12,[rsp+0x8]
    0x27ab112: mov    rdi,r12
    0x27ab115: mov    rsi,r14
    0x27ab118: mov    edx,r15d
    0x27ab11b: mov    ecx,ebp
    0x27ab11d: mov    r8d,eax
    0x27ab120: call   1f07dd0 <GameCore::Cache::Quests::Manager::GetActiveQuestReward(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes) const@plt>
    0x27ab125: mov    rdi,r12
    0x27ab128: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x27ab12d: mov    rdi,rbx
    0x27ab130: mov    rsi,rax
    0x27ab133: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27ab138: lea    rdi,[rsp+0x8]
    0x27ab13d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x27ab142: mov    eax,0x1
    0x27ab147: add    rsp,0x10
    0x27ab14b: pop    rbx
    0x27ab14c: pop    r12
    0x27ab14e: pop    r14
    0x27ab150: pop    r15
    0x27ab152: pop    rbp
    0x27ab153: ret
    0x27ab154: mov    rbx,rax
    0x27ab157: lea    rdi,[rsp+0x8]
    0x27ab15c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x27ab161: mov    rdi,rbx
    0x27ab164: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27ab0c0";
}
#endif // XP2 scaffold
