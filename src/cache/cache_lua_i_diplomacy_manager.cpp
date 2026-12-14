
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IDiplomacyManager
// XP2 pending 0x2781400
GameCore::Cache::Lua::IDiplomacyManager::IDiplomacyManager() {
    /* XP2 assembly
    0x2781400: mov    rax,QWORD PTR [rip+0x139fbe1]        # 3b20fe8 <vtable for GameCore::Cache::Lua::IDiplomacyManager+0x6a918>
    0x2781407: add    rax,0x10
    0x278140b: mov    QWORD PTR [rdi],rax
    0x278140e: ret
    */
    throw "TODO: reconstruct 0x2781400";
}
// XP2 pending 0x2780890
void GameCore::Cache::Lua::IDiplomacyManager::Register(lua_State * L) {
    /* XP2 assembly
    0x2780890: push   r15
    0x2780892: push   r14
    0x2780894: push   rbx
    0x2780895: mov    r14,rdi
    0x2780898: mov    r15,QWORD PTR [rip+0x13944b1]        # 3b14d50 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>::ms_pkInitializer-0xedcf0>
    0x278089f: cmp    QWORD PTR [r15],0x0
    0x27808a3: jne    27808ed
    0x27808a5: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27808aa: lea    rdx,[rip+0x78bdb2]        # 2f0c663 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>+0x73>
    0x27808b1: mov    edi,0x8
    0x27808b6: mov    ecx,0x1e
    0x27808bb: mov    r8d,0x33
    0x27808c1: xor    r9d,r9d
    0x27808c4: mov    esi,eax
    0x27808c6: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27808cb: mov    rbx,rax
    0x27808ce: mov    QWORD PTR [rbx],0x0
    0x27808d5: mov    rdi,rbx
    0x27808d8: call   1f34dd0 <GameCore::Cache::Lua::IDiplomacyManager::IDiplomacyManager()@plt>
    0x27808dd: mov    rdi,QWORD PTR [r15]
    0x27808e0: mov    QWORD PTR [r15],rbx
    0x27808e3: test   rdi,rdi
    0x27808e6: je     27808ed
    0x27808e8: call   1e79f60 <operator delete(void*)@plt>
    0x27808ed: mov    rdi,r14
    0x27808f0: pop    rbx
    0x27808f1: pop    r14
    0x27808f3: pop    r15
    0x27808f5: jmp    1eda7b0 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>::RegisterMethods(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2780890";
}
// XP2 pending 0x2781580
const char * GameCore::Cache::Lua::IDiplomacyManager::GetInstanceName() {
    /* XP2 assembly
    0x2781580: lea    rax,[rip+0x78b213]        # 2f0c79a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>+0x1aa>
    0x2781587: ret
    */
    throw "TODO: reconstruct 0x2781580";
}
// XP2 pending 0x2780900
GameCore::Cache::Diplomacy::Manager * GameCore::Cache::Lua::IDiplomacyManager::GetInstance(lua_State *, int) {
    /* XP2 assembly
    0x2780900: xor    eax,eax
    0x2780902: ret
    */
    throw "TODO: reconstruct 0x2780900";
}
// XP2 pending 0x2780910
void GameCore::Cache::Lua::IDiplomacyManager::RegisterMembers(lua_State * L) {
    /* XP2 assembly
    0x2780910: push   rbx
    0x2780911: mov    rbx,rsi
    0x2780914: mov    rsi,QWORD PTR [rip+0x13869d5]        # 3b072f0 <GameCore::Cache::Lua::IDiplomacyManager::lGetKeyName(lua_State*)+0x1386890>
    0x278091b: lea    rdx,[rip+0x78bd9f]        # 2f0c6c1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>+0xd1>
    0x2780922: mov    rdi,rbx
    0x2780925: call   1eae500 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x278092a: mov    rsi,QWORD PTR [rip+0x139794f]        # 3b18280 <GameCore::Cache::Lua::IDiplomacyManager::lFindTextKey(lua_State*)+0x13977f0>
    0x2780931: lea    rdx,[rip+0x78bd94]        # 2f0c6cc <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>+0xdc>
    0x2780938: mov    rdi,rbx
    0x278093b: call   1eae500 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2780940: mov    rsi,QWORD PTR [rip+0x138d1c1]        # 3b0db08 <GameCore::Cache::Lua::IDiplomacyManager::lFindReasonTextKey(lua_State*)+0x138cf78>
    0x2780947: lea    rdx,[rip+0x78bd8a]        # 2f0c6d8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>+0xe8>
    0x278094e: mov    rdi,rbx
    0x2780951: call   1eae500 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2780956: mov    rsi,QWORD PTR [rip+0x138cf8b]        # 3b0d8e8 <GameCore::Cache::Lua::IDiplomacyManager::lFindReasonAgendaTextKey(lua_State*)+0x138cc48>
    0x278095d: lea    rdx,[rip+0x78bd86]        # 2f0c6ea <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>+0xfa>
    0x2780964: mov    rdi,rbx
    0x2780967: call   1eae500 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x278096c: mov    rsi,QWORD PTR [rip+0x139485d]        # 3b151d0 <GameCore::Cache::Lua::IDiplomacyManager::lRequestSession(lua_State*)+0x1394420>
    0x2780973: lea    rdx,[rip+0x78bd88]        # 2f0c702 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>+0x112>
    0x278097a: mov    rdi,rbx
    0x278097d: call   1eae500 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2780982: mov    rsi,QWORD PTR [rip+0x138bae7]        # 3b0c470 <GameCore::Cache::Lua::IDiplomacyManager::lAddCommand(lua_State*)+0x138b630>
    0x2780989: lea    rdx,[rip+0x78bd81]        # 2f0c711 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>+0x121>
    0x2780990: mov    rdi,rbx
    0x2780993: call   1eae500 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2780998: mov    rsi,QWORD PTR [rip+0x1392429]        # 3b12dc8 <GameCore::Cache::Lua::IDiplomacyManager::lAddResponse(lua_State*)+0x1391f18>
    0x278099f: lea    rdx,[rip+0x78bd76]        # 2f0c71c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>+0x12c>
    0x27809a6: mov    rdi,rbx
    0x27809a9: call   1eae500 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27809ae: mov    rsi,QWORD PTR [rip+0x138d623]        # 3b0dfd8 <GameCore::Cache::Lua::IDiplomacyManager::lAddStatement(lua_State*)+0x138d098>
    0x27809b5: lea    rdx,[rip+0x78bd6c]        # 2f0c728 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>+0x138>
    0x27809bc: mov    rdi,rbx
    0x27809bf: call   1eae500 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27809c4: mov    rsi,QWORD PTR [rip+0x1397f7d]        # 3b18948 <GameCore::Cache::Lua::IDiplomacyManager::lCloseSession(lua_State*)+0x1397978>
    0x27809cb: lea    rdx,[rip+0x78bd63]        # 2f0c735 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>+0x145>
    0x27809d2: mov    rdi,rbx
    0x27809d5: call   1eae500 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27809da: mov    rsi,QWORD PTR [rip+0x1389f4f]        # 3b0a930 <GameCore::Cache::Lua::IDiplomacyManager::lSendAction(lua_State*)+0x1389930>
    0x27809e1: lea    rdx,[rip+0x78bd5a]        # 2f0c742 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>+0x152>
    0x27809e8: mov    rdi,rbx
    0x27809eb: call   1eae500 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27809f0: mov    rsi,QWORD PTR [rip+0x1397ab9]        # 3b184b0 <GameCore::Cache::Lua::IDiplomacyManager::lTestAction(lua_State*)+0x13973d0>
    0x27809f7: lea    rdx,[rip+0x78bd4f]        # 2f0c74d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>+0x15d>
    0x27809fe: mov    rdi,rbx
    0x2780a01: call   1eae500 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2780a06: mov    rsi,QWORD PTR [rip+0x1385d9b]        # 3b067a8 <GameCore::Cache::Lua::IDiplomacyManager::lFindOpenSessionID(lua_State*)+0x1385588>
    0x2780a0d: lea    rdx,[rip+0x78bd44]        # 2f0c758 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>+0x168>
    0x2780a14: mov    rdi,rbx
    0x2780a17: call   1eae500 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2780a1c: mov    rsi,QWORD PTR [rip+0x139fd2d]        # 3b20750 <GameCore::Cache::Lua::IDiplomacyManager::lGetSessionInfo(lua_State*)+0x139f4d0>
    0x2780a23: lea    rdx,[rip+0x78bd40]        # 2f0c76a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>+0x17a>
    0x2780a2a: mov    rdi,rbx
    0x2780a2d: call   1eae500 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2780a32: mov    rsi,QWORD PTR [rip+0x1388aa7]        # 3b094e0 <GameCore::Cache::Lua::IDiplomacyManager::lHasQueuedSession(lua_State*)+0x1388160>
    0x2780a39: lea    rdx,[rip+0x78bd39]        # 2f0c779 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>+0x189>
    0x2780a40: mov    rdi,rbx
    0x2780a43: call   1eae500 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2780a48: mov    rsi,QWORD PTR [rip+0x1395359]        # 3b15da8 <GameCore::Cache::Lua::IDiplomacyManager::lIsSessionIDOpen(lua_State*)+0x13949f8>
    0x2780a4f: lea    rdx,[rip+0x78bd34]        # 2f0c78a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>+0x19a>
    0x2780a56: mov    rdi,rbx
    0x2780a59: pop    rbx
    0x2780a5a: jmp    1eae500 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    */
    throw "TODO: reconstruct 0x2780910";
}
// XP2 pending 0x2780a60
int32 GameCore::Cache::Lua::IDiplomacyManager::lGetKeyName(lua_State * L) {
    /* XP2 assembly
    0x2780a60: push   rbx
    0x2780a61: mov    rbx,rdi
    0x2780a64: mov    esi,0x1
    0x2780a69: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2780a6e: mov    edi,eax
    0x2780a70: call   1fa3bb0 <GameCore::Cache::Diplomacy::Manager::GetKeyName(unsigned int)@plt>
    0x2780a75: mov    rdi,rbx
    0x2780a78: mov    rsi,rax
    0x2780a7b: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2780a80: mov    eax,0x1
    0x2780a85: pop    rbx
    0x2780a86: ret
    */
    throw "TODO: reconstruct 0x2780a60";
}
// XP2 pending 0x2780a90
int32 GameCore::Cache::Lua::IDiplomacyManager::lFindTextKey(lua_State * L) {
    /* XP2 assembly
    0x2780a90: push   rbp
    0x2780a91: push   r15
    0x2780a93: push   r14
    0x2780a95: push   r13
    0x2780a97: push   r12
    0x2780a99: push   rbx
    0x2780a9a: sub    rsp,0x118
    0x2780aa1: mov    rbx,rdi
    0x2780aa4: mov    esi,0x1
    0x2780aa9: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2780aae: mov    r14,rax
    0x2780ab1: mov    esi,0x2
    0x2780ab6: mov    rdi,rbx
    0x2780ab9: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2780abe: mov    r15d,eax
    0x2780ac1: mov    esi,0x3
    0x2780ac6: mov    rdi,rbx
    0x2780ac9: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2780ace: mov    r12d,eax
    0x2780ad1: mov    esi,0x4
    0x2780ad6: mov    rdi,rbx
    0x2780ad9: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2780ade: mov    r13d,eax
    0x2780ae1: lea    rbp,[rsp+0x8]
    0x2780ae6: mov    rdi,rbp
    0x2780ae9: call   1f22c30 <String::Buffer<256u, (String::Encoding)0>::Buffer()@plt>
    0x2780aee: mov    rdi,rsp
    0x2780af1: mov    rsi,rbp
    0x2780af4: call   1f7adf0 <String::Buffer<256u, (String::Encoding)0>::GetBufferWriter()@plt>
    0x2780af9: mov    rdi,rsp
    0x2780afc: call   1eafae0 <String::Buffer<256u, (String::Encoding)0>::Writer::operator char*()@plt>
    0x2780b01: mov    rbp,rax
    0x2780b04: lea    rdi,[rsp+0x8]
    0x2780b09: call   1e54630 <String::Buffer<256u, (String::Encoding)0>::GetBufferSize() const@plt>
    0x2780b0e: mov    rdi,rbp
    0x2780b11: mov    esi,eax
    0x2780b13: mov    rdx,r14
    0x2780b16: mov    ecx,r15d
    0x2780b19: mov    r8d,r12d
    0x2780b1c: mov    r9d,r13d
    0x2780b1f: call   1e635f0 <GameCore::Cache::Diplomacy::Manager::FindTextKey(char*, unsigned int, char const*, GameCore::PlayerTypes, GameCore::Diplomacy::MoodTypes::Type, GameCore::PlayerTypes)@plt>
    0x2780b24: mov    rdi,rsp
    0x2780b27: call   1f5d420 <String::Buffer<256u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2780b2c: lea    rdi,[rsp+0x8]
    0x2780b31: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2780b36: mov    rdi,rbx
    0x2780b39: mov    rsi,rax
    0x2780b3c: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2780b41: lea    rdi,[rsp+0x8]
    0x2780b46: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2780b4b: mov    eax,0x1
    0x2780b50: add    rsp,0x118
    0x2780b57: pop    rbx
    0x2780b58: pop    r12
    0x2780b5a: pop    r13
    0x2780b5c: pop    r14
    0x2780b5e: pop    r15
    0x2780b60: pop    rbp
    0x2780b61: ret
    0x2780b62: mov    rbx,rax
    0x2780b65: mov    rdi,rsp
    0x2780b68: call   1f5d420 <String::Buffer<256u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2780b6d: jmp    2780b72
    0x2780b6f: mov    rbx,rax
    0x2780b72: lea    rdi,[rsp+0x8]
    0x2780b77: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2780b7c: mov    rdi,rbx
    0x2780b7f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2780a90";
}
// XP2 pending 0x2780b90
int32 GameCore::Cache::Lua::IDiplomacyManager::lFindReasonTextKey(lua_State * L) {
    /* XP2 assembly
    0x2780b90: push   rbp
    0x2780b91: push   r15
    0x2780b93: push   r14
    0x2780b95: push   r13
    0x2780b97: push   r12
    0x2780b99: push   rbx
    0x2780b9a: sub    rsp,0x118
    0x2780ba1: mov    rbp,rdi
    0x2780ba4: mov    esi,0x1
    0x2780ba9: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2780bae: mov    r14,rax
    0x2780bb1: mov    esi,0x2
    0x2780bb6: mov    rdi,rbp
    0x2780bb9: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2780bbe: mov    r15d,eax
    0x2780bc1: mov    esi,0x3
    0x2780bc6: mov    rdi,rbp
    0x2780bc9: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2780bce: mov    r12d,eax
    0x2780bd1: mov    esi,0x4
    0x2780bd6: mov    rdi,rbp
    0x2780bd9: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2780bde: mov    r13d,eax
    0x2780be1: lea    rbx,[rsp+0x8]
    0x2780be6: mov    rdi,rbx
    0x2780be9: call   1f22c30 <String::Buffer<256u, (String::Encoding)0>::Buffer()@plt>
    0x2780bee: mov    rdi,rsp
    0x2780bf1: mov    rsi,rbx
    0x2780bf4: call   1f7adf0 <String::Buffer<256u, (String::Encoding)0>::GetBufferWriter()@plt>
    0x2780bf9: mov    rdi,rsp
    0x2780bfc: call   1eafae0 <String::Buffer<256u, (String::Encoding)0>::Writer::operator char*()@plt>
    0x2780c01: mov    rbx,rax
    0x2780c04: lea    rdi,[rsp+0x8]
    0x2780c09: call   1e54630 <String::Buffer<256u, (String::Encoding)0>::GetBufferSize() const@plt>
    0x2780c0e: mov    rdi,rbx
    0x2780c11: mov    esi,eax
    0x2780c13: mov    rdx,r14
    0x2780c16: mov    ecx,r15d
    0x2780c19: mov    r8d,r12d
    0x2780c1c: mov    r9d,r13d
    0x2780c1f: call   1e3f150 <GameCore::Cache::Diplomacy::Manager::FindReasonTextKey(char*, unsigned int, char const*, GameCore::PlayerTypes, GameCore::Diplomacy::AI::AiReasonTypes::Type, unsigned int)@plt>
    0x2780c24: mov    ebx,eax
    0x2780c26: mov    rdi,rsp
    0x2780c29: call   1f5d420 <String::Buffer<256u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2780c2e: test   bl,bl
    0x2780c30: je     2780c49
    0x2780c32: lea    rdi,[rsp+0x8]
    0x2780c37: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2780c3c: mov    rdi,rbp
    0x2780c3f: mov    rsi,rax
    0x2780c42: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2780c47: jmp    2780c53
    0x2780c49: xor    esi,esi
    0x2780c4b: mov    rdi,rbp
    0x2780c4e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2780c53: lea    rdi,[rsp+0x8]
    0x2780c58: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2780c5d: mov    eax,0x1
    0x2780c62: add    rsp,0x118
    0x2780c69: pop    rbx
    0x2780c6a: pop    r12
    0x2780c6c: pop    r13
    0x2780c6e: pop    r14
    0x2780c70: pop    r15
    0x2780c72: pop    rbp
    0x2780c73: ret
    0x2780c74: mov    rbx,rax
    0x2780c77: mov    rdi,rsp
    0x2780c7a: call   1f5d420 <String::Buffer<256u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2780c7f: jmp    2780c84
    0x2780c81: mov    rbx,rax
    0x2780c84: lea    rdi,[rsp+0x8]
    0x2780c89: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2780c8e: mov    rdi,rbx
    0x2780c91: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2780b90";
}
// XP2 pending 0x2780ca0
int32 GameCore::Cache::Lua::IDiplomacyManager::lFindReasonAgendaTextKey(lua_State * L) {
    /* XP2 assembly
    0x2780ca0: push   rbp
    0x2780ca1: push   r15
    0x2780ca3: push   r14
    0x2780ca5: push   r12
    0x2780ca7: push   rbx
    0x2780ca8: sub    rsp,0x190
    0x2780caf: mov    rbx,rdi
    0x2780cb2: mov    esi,0x1
    0x2780cb7: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2780cbc: mov    r14d,eax
    0x2780cbf: mov    esi,0x2
    0x2780cc4: mov    rdi,rbx
    0x2780cc7: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2780ccc: mov    r15d,eax
    0x2780ccf: mov    esi,0x3
    0x2780cd4: mov    rdi,rbx
    0x2780cd7: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2780cdc: mov    r12d,eax
    0x2780cdf: mov    esi,0x4
    0x2780ce4: mov    rdi,rbx
    0x2780ce7: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2780cec: mov    ebp,eax
    0x2780cee: lea    rdi,[rsp+0x80]
    0x2780cf6: call   1f22c30 <String::Buffer<256u, (String::Encoding)0>::Buffer()@plt>
    0x2780cfb: mov    rdi,rsp
    0x2780cfe: mov    esi,r14d
    0x2780d01: mov    edx,r15d
    0x2780d04: mov    ecx,r12d
    0x2780d07: mov    r8d,ebp
    0x2780d0a: call   1eb3790 <GameCore::Cache::Diplomacy::Manager::FindReasonAgendaTextKey(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::AI::AiReasonTypes::Type, unsigned int)@plt>
    0x2780d0f: mov    rdi,rsp
    0x2780d12: call   1f0edf0 <Localization::String::IsEmpty() const@plt>
    0x2780d17: test   al,al
    0x2780d19: je     2780d27
    0x2780d1b: xor    esi,esi
    0x2780d1d: mov    rdi,rbx
    0x2780d20: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2780d25: jmp    2780d57
    0x2780d27: mov    rdi,rsp
    0x2780d2a: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2780d2f: lea    rdi,[rsp+0x80]
    0x2780d37: mov    rsi,rax
    0x2780d3a: call   1f473b0 <String::Buffer<256u, (String::Encoding)0>::operator=(char const*)@plt>
    0x2780d3f: lea    rdi,[rsp+0x80]
    0x2780d47: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2780d4c: mov    rdi,rbx
    0x2780d4f: mov    rsi,rax
    0x2780d52: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2780d57: mov    rdi,rsp
    0x2780d5a: call   1e2f960 <Localization::String::~String()@plt>
    0x2780d5f: lea    rdi,[rsp+0x80]
    0x2780d67: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2780d6c: mov    eax,0x1
    0x2780d71: add    rsp,0x190
    0x2780d78: pop    rbx
    0x2780d79: pop    r12
    0x2780d7b: pop    r14
    0x2780d7d: pop    r15
    0x2780d7f: pop    rbp
    0x2780d80: ret
    0x2780d81: mov    rbx,rax
    0x2780d84: jmp    2780d91
    0x2780d86: mov    rbx,rax
    0x2780d89: mov    rdi,rsp
    0x2780d8c: call   1e2f960 <Localization::String::~String()@plt>
    0x2780d91: lea    rdi,[rsp+0x80]
    0x2780d99: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2780d9e: mov    rdi,rbx
    0x2780da1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2780ca0";
}
// XP2 pending 0x2780db0
int32 GameCore::Cache::Lua::IDiplomacyManager::lRequestSession(lua_State * L) {
    /* XP2 assembly
    0x2780db0: push   rbp
    0x2780db1: push   r14
    0x2780db3: push   rbx
    0x2780db4: mov    rbx,rdi
    0x2780db7: mov    esi,0x1
    0x2780dbc: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2780dc1: mov    r14d,eax
    0x2780dc4: mov    esi,0x2
    0x2780dc9: mov    rdi,rbx
    0x2780dcc: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2780dd1: mov    ebp,eax
    0x2780dd3: mov    esi,0x3
    0x2780dd8: mov    rdi,rbx
    0x2780ddb: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x2780de0: mov    esi,0x3
    0x2780de5: mov    rdi,rbx
    0x2780de8: test   eax,eax
    0x2780dea: je     2780df3
    0x2780dec: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2780df1: jmp    2780e11
    0x2780df3: call   1f90940 <lua_isstring(lua_State*, int)@plt>
    0x2780df8: test   eax,eax
    0x2780dfa: je     2780e34
    0x2780dfc: mov    esi,0x3
    0x2780e01: mov    rdi,rbx
    0x2780e04: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2780e09: mov    rdi,rax
    0x2780e0c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2780e11: mov    edx,eax
    0x2780e13: xor    ecx,ecx
    0x2780e15: mov    edi,r14d
    0x2780e18: mov    esi,ebp
    0x2780e1a: call   1f4b190 <GameCore::Cache::Diplomacy::Manager::RequestSession(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Statement::Types::Type, Data::TypedVariantVectorMap const*)@plt>
    0x2780e1f: movzx  esi,al
    0x2780e22: mov    rdi,rbx
    0x2780e25: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2780e2a: mov    eax,0x1
    0x2780e2f: pop    rbx
    0x2780e30: pop    r14
    0x2780e32: pop    rbp
    0x2780e33: ret
    0x2780e34: mov    edx,0xffffffff
    0x2780e39: jmp    2780e13
    */
    throw "TODO: reconstruct 0x2780db0";
}
// XP2 pending 0x2780eb0
int32 GameCore::Cache::Lua::IDiplomacyManager::lAddResponse(lua_State * L) {
    /* XP2 assembly
    0x2780eb0: push   rbp
    0x2780eb1: push   r14
    0x2780eb3: push   rbx
    0x2780eb4: mov    rbx,rdi
    0x2780eb7: mov    esi,0x1
    0x2780ebc: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2780ec1: mov    r14d,eax
    0x2780ec4: mov    esi,0x2
    0x2780ec9: mov    rdi,rbx
    0x2780ecc: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2780ed1: mov    ebp,eax
    0x2780ed3: mov    esi,0x3
    0x2780ed8: mov    rdi,rbx
    0x2780edb: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x2780ee0: mov    esi,0x3
    0x2780ee5: mov    rdi,rbx
    0x2780ee8: test   eax,eax
    0x2780eea: je     2780ef3
    0x2780eec: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2780ef1: jmp    2780f11
    0x2780ef3: call   1f90940 <lua_isstring(lua_State*, int)@plt>
    0x2780ef8: test   eax,eax
    0x2780efa: je     2780f34
    0x2780efc: mov    esi,0x3
    0x2780f01: mov    rdi,rbx
    0x2780f04: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2780f09: mov    rdi,rax
    0x2780f0c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2780f11: mov    edx,eax
    0x2780f13: xor    ecx,ecx
    0x2780f15: mov    edi,r14d
    0x2780f18: mov    esi,ebp
    0x2780f1a: call   1f24410 <GameCore::Cache::Diplomacy::Manager::AddResponse(unsigned int, GameCore::PlayerTypes, unsigned int, Data::TypedVariantVectorMap const*)@plt>
    0x2780f1f: movzx  esi,al
    0x2780f22: mov    rdi,rbx
    0x2780f25: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2780f2a: mov    eax,0x1
    0x2780f2f: pop    rbx
    0x2780f30: pop    r14
    0x2780f32: pop    rbp
    0x2780f33: ret
    0x2780f34: xor    edx,edx
    0x2780f36: jmp    2780f13
    */
    throw "TODO: reconstruct 0x2780eb0";
}
// XP2 pending 0x2780f40
int32 GameCore::Cache::Lua::IDiplomacyManager::lAddStatement(lua_State * L) {
    /* XP2 assembly
    0x2780f40: push   rbp
    0x2780f41: push   r14
    0x2780f43: push   rbx
    0x2780f44: mov    rbx,rdi
    0x2780f47: mov    esi,0x1
    0x2780f4c: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2780f51: mov    r14d,eax
    0x2780f54: mov    esi,0x2
    0x2780f59: mov    rdi,rbx
    0x2780f5c: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2780f61: mov    ebp,eax
    0x2780f63: mov    esi,0x3
    0x2780f68: mov    rdi,rbx
    0x2780f6b: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x2780f70: mov    esi,0x3
    0x2780f75: mov    rdi,rbx
    0x2780f78: test   eax,eax
    0x2780f7a: je     2780f83
    0x2780f7c: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2780f81: jmp    2780fa1
    0x2780f83: call   1f90940 <lua_isstring(lua_State*, int)@plt>
    0x2780f88: test   eax,eax
    0x2780f8a: je     2780fc4
    0x2780f8c: mov    esi,0x3
    0x2780f91: mov    rdi,rbx
    0x2780f94: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2780f99: mov    rdi,rax
    0x2780f9c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2780fa1: mov    edx,eax
    0x2780fa3: xor    ecx,ecx
    0x2780fa5: mov    edi,r14d
    0x2780fa8: mov    esi,ebp
    0x2780faa: call   1e68980 <GameCore::Cache::Diplomacy::Manager::AddStatement(unsigned int, GameCore::PlayerTypes, GameCore::Diplomacy::Statement::Types::Type, Data::TypedVariantVectorMap const*)@plt>
    0x2780faf: movzx  esi,al
    0x2780fb2: mov    rdi,rbx
    0x2780fb5: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2780fba: mov    eax,0x1
    0x2780fbf: pop    rbx
    0x2780fc0: pop    r14
    0x2780fc2: pop    rbp
    0x2780fc3: ret
    0x2780fc4: mov    edx,0xffffffff
    0x2780fc9: jmp    2780fa3
    */
    throw "TODO: reconstruct 0x2780f40";
}
// XP2 pending 0x2780e40
int32 GameCore::Cache::Lua::IDiplomacyManager::lAddCommand(lua_State * L) {
    /* XP2 assembly
    0x2780e40: push   rbp
    0x2780e41: push   r14
    0x2780e43: push   rbx
    0x2780e44: mov    rbx,rdi
    0x2780e47: mov    esi,0x1
    0x2780e4c: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2780e51: mov    r14d,eax
    0x2780e54: mov    esi,0x2
    0x2780e59: mov    rdi,rbx
    0x2780e5c: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2780e61: mov    ebp,eax
    0x2780e63: mov    rdi,rbx
    0x2780e66: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2780e6b: mov    edx,0xffffffff
    0x2780e70: cmp    eax,0x3
    0x2780e73: jl     2780e84
    0x2780e75: mov    esi,0x3
    0x2780e7a: mov    rdi,rbx
    0x2780e7d: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2780e82: mov    edx,eax
    0x2780e84: xor    ecx,ecx
    0x2780e86: mov    edi,r14d
    0x2780e89: mov    esi,ebp
    0x2780e8b: call   1e69310 <GameCore::Cache::Diplomacy::Manager::AddCommand(unsigned int, GameCore::Diplomacy::Session::CommandTypes::Type, GameCore::PlayerTypes, Data::TypedVariantVectorMap const*)@plt>
    0x2780e90: movzx  esi,al
    0x2780e93: mov    rdi,rbx
    0x2780e96: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2780e9b: mov    eax,0x1
    0x2780ea0: pop    rbx
    0x2780ea1: pop    r14
    0x2780ea3: pop    rbp
    0x2780ea4: ret
    */
    throw "TODO: reconstruct 0x2780e40";
}
// XP2 pending 0x2780fd0
int32 GameCore::Cache::Lua::IDiplomacyManager::lCloseSession(lua_State * L) {
    /* XP2 assembly
    0x2780fd0: push   rbx
    0x2780fd1: mov    rbx,rdi
    0x2780fd4: mov    esi,0x1
    0x2780fd9: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2780fde: mov    edi,eax
    0x2780fe0: call   1e58110 <GameCore::Cache::Diplomacy::Manager::CloseSession(unsigned int)@plt>
    0x2780fe5: movzx  esi,al
    0x2780fe8: mov    rdi,rbx
    0x2780feb: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2780ff0: mov    eax,0x1
    0x2780ff5: pop    rbx
    0x2780ff6: ret
    */
    throw "TODO: reconstruct 0x2780fd0";
}
// XP2 pending 0x2781000
int32 GameCore::Cache::Lua::IDiplomacyManager::lSendAction(lua_State * L) {
    /* XP2 assembly
    0x2781000: push   rbp
    0x2781001: push   r15
    0x2781003: push   r14
    0x2781005: push   rbx
    0x2781006: sub    rsp,0x58
    0x278100a: mov    rbx,rdi
    0x278100d: mov    esi,0x1
    0x2781012: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2781017: mov    r14d,eax
    0x278101a: mov    esi,0x2
    0x278101f: mov    rdi,rbx
    0x2781022: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2781027: mov    r15d,eax
    0x278102a: mov    esi,0x3
    0x278102f: mov    rdi,rbx
    0x2781032: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x2781037: mov    esi,0x3
    0x278103c: mov    rdi,rbx
    0x278103f: test   eax,eax
    0x2781041: je     278104a
    0x2781043: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2781048: jmp    2781068
    0x278104a: call   1f90940 <lua_isstring(lua_State*, int)@plt>
    0x278104f: test   eax,eax
    0x2781051: je     27810c2
    0x2781053: mov    esi,0x3
    0x2781058: mov    rdi,rbx
    0x278105b: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2781060: mov    rdi,rax
    0x2781063: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2781068: mov    ebp,eax
    0x278106a: mov    rdi,rsp
    0x278106d: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x2781072: mov    rdi,rbx
    0x2781075: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x278107a: cmp    eax,0x4
    0x278107d: jl     278108f
    0x278107f: mov    rdx,rsp
    0x2781082: mov    esi,0x4
    0x2781087: mov    rdi,rbx
    0x278108a: call   1f2d2a0 <Lua::Details::TableToTypedVariantMap(lua_State*, int, Data::TypedVariantMap*)@plt>
    0x278108f: mov    rcx,rsp
    0x2781092: mov    edi,r14d
    0x2781095: mov    esi,r15d
    0x2781098: mov    edx,ebp
    0x278109a: call   1f47670 <GameCore::Cache::Diplomacy::Manager::SendAction(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Action::Types::Type, Data::TypedVariantMap const*)@plt>
    0x278109f: movzx  esi,al
    0x27810a2: mov    rdi,rbx
    0x27810a5: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27810aa: mov    rdi,rsp
    0x27810ad: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x27810b2: mov    eax,0x1
    0x27810b7: add    rsp,0x58
    0x27810bb: pop    rbx
    0x27810bc: pop    r14
    0x27810be: pop    r15
    0x27810c0: pop    rbp
    0x27810c1: ret
    0x27810c2: mov    ebp,0xffffffff
    0x27810c7: jmp    278106a
    0x27810c9: jmp    27810cb
    0x27810cb: mov    rbx,rax
    0x27810ce: mov    rdi,rsp
    0x27810d1: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x27810d6: mov    rdi,rbx
    0x27810d9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2781000";
}
// XP2 pending 0x27810e0
int32 GameCore::Cache::Lua::IDiplomacyManager::lTestAction(lua_State * L) {
    /* XP2 assembly
    0x27810e0: push   rbp
    0x27810e1: push   r15
    0x27810e3: push   r14
    0x27810e5: push   rbx
    0x27810e6: sub    rsp,0xb8
    0x27810ed: mov    rbx,rdi
    0x27810f0: mov    esi,0x1
    0x27810f5: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27810fa: mov    r14d,eax
    0x27810fd: mov    esi,0x2
    0x2781102: mov    rdi,rbx
    0x2781105: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x278110a: mov    r15d,eax
    0x278110d: mov    esi,0x3
    0x2781112: mov    rdi,rbx
    0x2781115: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x278111a: mov    esi,0x3
    0x278111f: mov    rdi,rbx
    0x2781122: test   eax,eax
    0x2781124: je     278112d
    0x2781126: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x278112b: jmp    278114f
    0x278112d: call   1f90940 <lua_isstring(lua_State*, int)@plt>
    0x2781132: test   eax,eax
    0x2781134: je     27811eb
    0x278113a: mov    esi,0x3
    0x278113f: mov    rdi,rbx
    0x2781142: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2781147: mov    rdi,rax
    0x278114a: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x278114f: mov    ebp,eax
    0x2781151: lea    rdi,[rsp+0x60]
    0x2781156: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x278115b: mov    rdi,rbx
    0x278115e: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2781163: cmp    eax,0x4
    0x2781166: jl     278117a
    0x2781168: lea    rdx,[rsp+0x60]
    0x278116d: mov    esi,0x4
    0x2781172: mov    rdi,rbx
    0x2781175: call   1f2d2a0 <Lua::Details::TableToTypedVariantMap(lua_State*, int, Data::TypedVariantMap*)@plt>
    0x278117a: lea    rdi,[rsp+0x8]
    0x278117f: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x2781184: lea    rcx,[rsp+0x60]
    0x2781189: lea    r8,[rsp+0x8]
    0x278118e: mov    edi,r14d
    0x2781191: mov    esi,r15d
    0x2781194: mov    edx,ebp
    0x2781196: call   1f9f0c0 <GameCore::Cache::Diplomacy::Manager::TestAction(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Action::Types::Type, Data::TypedVariantMap const*, Data::TypedVariantMap*)@plt>
    0x278119b: movzx  esi,al
    0x278119e: mov    rdi,rbx
    0x27811a1: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27811a6: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x27811ab: mov    rbp,QWORD PTR [rax]
    0x27811ae: lea    rdx,[rsp+0x8]
    0x27811b3: mov    ecx,0x1
    0x27811b8: mov    rdi,rax
    0x27811bb: mov    rsi,rbx
    0x27811be: call   QWORD PTR [rbp+0xb0]
    0x27811c4: lea    rdi,[rsp+0x8]
    0x27811c9: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x27811ce: lea    rdi,[rsp+0x60]
    0x27811d3: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x27811d8: mov    eax,0x2
    0x27811dd: add    rsp,0xb8
    0x27811e4: pop    rbx
    0x27811e5: pop    r14
    0x27811e7: pop    r15
    0x27811e9: pop    rbp
    0x27811ea: ret
    0x27811eb: mov    ebp,0xffffffff
    0x27811f0: jmp    2781151
    0x27811f5: mov    rbx,rax
    0x27811f8: jmp    278120c
    0x27811fa: mov    rbx,rax
    0x27811fd: jmp    278120c
    0x27811ff: mov    rbx,rax
    0x2781202: lea    rdi,[rsp+0x8]
    0x2781207: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x278120c: lea    rdi,[rsp+0x60]
    0x2781211: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x2781216: mov    rdi,rbx
    0x2781219: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27810e0";
}
// XP2 pending 0x2781220
int32 GameCore::Cache::Lua::IDiplomacyManager::lFindOpenSessionID(lua_State * L) {
    /* XP2 assembly
    0x2781220: push   rbp
    0x2781221: push   r14
    0x2781223: push   rbx
    0x2781224: mov    rbx,rdi
    0x2781227: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x278122c: xor    ebp,ebp
    0x278122e: cmp    eax,0x2
    0x2781231: jl     278126e
    0x2781233: mov    esi,0x1
    0x2781238: mov    rdi,rbx
    0x278123b: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2781240: mov    r14d,eax
    0x2781243: mov    esi,0x2
    0x2781248: mov    rdi,rbx
    0x278124b: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2781250: mov    edi,r14d
    0x2781253: mov    esi,eax
    0x2781255: call   1e0c6d0 <GameCore::Cache::Diplomacy::Manager::FindOpenSessionID(GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    0x278125a: cmp    eax,0xffffffff
    0x278125d: je     278126e
    0x278125f: mov    rdi,rbx
    0x2781262: mov    esi,eax
    0x2781264: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2781269: mov    ebp,0x1
    0x278126e: mov    eax,ebp
    0x2781270: pop    rbx
    0x2781271: pop    r14
    0x2781273: pop    rbp
    0x2781274: ret
    */
    throw "TODO: reconstruct 0x2781220";
}
// XP2 pending 0x2781280
int32 GameCore::Cache::Lua::IDiplomacyManager::lGetSessionInfo(lua_State * L) {
    /* XP2 assembly
    0x2781280: push   rbp
    0x2781281: push   r15
    0x2781283: push   r14
    0x2781285: push   rbx
    0x2781286: push   rax
    0x2781287: mov    rbx,rdi
    0x278128a: mov    r14d,0x1
    0x2781290: mov    esi,0x1
    0x2781295: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x278129a: mov    ebp,eax
    0x278129c: mov    edi,ebp
    0x278129e: call   1e09470 <GameCore::Cache::Diplomacy::Manager::FindOpenSession(unsigned int)@plt>
    0x27812a3: mov    r15,rax
    0x27812a6: test   r15,r15
    0x27812a9: jne    27812be
    0x27812ab: mov    edi,ebp
    0x27812ad: call   1f3c830 <GameCore::Cache::Diplomacy::Manager::FindClosedSession(unsigned int)@plt>
    0x27812b2: mov    r15,rax
    0x27812b5: test   r15,r15
    0x27812b8: je     278136f
    0x27812be: xor    esi,esi
    0x27812c0: mov    edx,0x2
    0x27812c5: mov    rdi,rbx
    0x27812c8: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27812cd: lea    rsi,[rip+0x791d33]        # 2f13007 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerWMDs, GameCore::Cache::Player::WMDs>+0xb7>
    0x27812d4: mov    edx,0xa
    0x27812d9: mov    ecx,0x2659b4f0
    0x27812de: mov    rdi,rbx
    0x27812e1: call   1e37120 <hks_obj_newlstringhashed(lua_State*, char const*, unsigned long, unsigned int)@plt>
    0x27812e6: mov    rcx,QWORD PTR [rbx+0x48]
    0x27812ea: mov    DWORD PTR [rcx],eax
    0x27812ec: mov    QWORD PTR [rcx+0x8],rdx
    0x27812f0: add    rcx,0x10
    0x27812f4: mov    QWORD PTR [rbx+0x48],rcx
    0x27812f8: mov    rdi,r15
    0x27812fb: call   1f72a00 <GameCore::Diplomacy::Session::Instance::GetFromPlayer() const@plt>
    0x2781300: mov    rdi,rbx
    0x2781303: mov    esi,eax
    0x2781305: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x278130a: mov    esi,0xfffffffd
    0x278130f: mov    rdi,rbx
    0x2781312: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2781317: lea    rsi,[rip+0x800f58]        # 2f82276 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerGovernors, GameCore::Player::Governors>+0x96>
    0x278131e: mov    edx,0x8
    0x2781323: mov    ecx,0x80c482d4
    0x2781328: mov    rdi,rbx
    0x278132b: call   1e37120 <hks_obj_newlstringhashed(lua_State*, char const*, unsigned long, unsigned int)@plt>
    0x2781330: mov    rcx,QWORD PTR [rbx+0x48]
    0x2781334: mov    DWORD PTR [rcx],eax
    0x2781336: mov    QWORD PTR [rcx+0x8],rdx
    0x278133a: add    rcx,0x10
    0x278133e: mov    QWORD PTR [rbx+0x48],rcx
    0x2781342: mov    rdi,r15
    0x2781345: call   1e6f920 <GameCore::Diplomacy::Session::Instance::GetToPlayer() const@plt>
    0x278134a: mov    rdi,rbx
    0x278134d: mov    esi,eax
    0x278134f: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2781354: mov    esi,0xfffffffd
    0x2781359: mov    rdi,rbx
    0x278135c: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2781361: mov    eax,r14d
    0x2781364: add    rsp,0x8
    0x2781368: pop    rbx
    0x2781369: pop    r14
    0x278136b: pop    r15
    0x278136d: pop    rbp
    0x278136e: ret
    0x278136f: xor    r14d,r14d
    0x2781372: jmp    2781361
    */
    throw "TODO: reconstruct 0x2781280";
}
// XP2 pending 0x2781380
int32 GameCore::Cache::Lua::IDiplomacyManager::lHasQueuedSession(lua_State * L) {
    /* XP2 assembly
    0x2781380: push   rbx
    0x2781381: mov    rbx,rdi
    0x2781384: mov    esi,0x1
    0x2781389: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x278138e: mov    edi,eax
    0x2781390: call   1e58aa0 <GameCore::Cache::Diplomacy::Manager::HasQueuedSession(GameCore::PlayerTypes)@plt>
    0x2781395: movzx  esi,al
    0x2781398: mov    rdi,rbx
    0x278139b: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27813a0: mov    eax,0x1
    0x27813a5: pop    rbx
    0x27813a6: ret
    */
    throw "TODO: reconstruct 0x2781380";
}
// XP2 pending 0x27813b0
int32 GameCore::Cache::Lua::IDiplomacyManager::lIsSessionIDOpen(lua_State * L) {
    /* XP2 assembly
    0x27813b0: push   rbx
    0x27813b1: mov    rbx,rdi
    0x27813b4: mov    esi,0x1
    0x27813b9: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27813be: mov    edi,eax
    0x27813c0: call   1e09470 <GameCore::Cache::Diplomacy::Manager::FindOpenSession(unsigned int)@plt>
    0x27813c5: xor    esi,esi
    0x27813c7: test   rax,rax
    0x27813ca: setne  sil
    0x27813ce: mov    rdi,rbx
    0x27813d1: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27813d6: mov    eax,0x1
    0x27813db: pop    rbx
    0x27813dc: ret
    */
    throw "TODO: reconstruct 0x27813b0";
}
#endif // XP2 scaffold
