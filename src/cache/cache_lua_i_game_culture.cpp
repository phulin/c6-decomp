
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IGameCulture
// XP2 pending 0x278b370
void GameCore::Cache::Lua::IGameCulture::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x278b370: push   rbp
    0x278b371: push   rbx
    0x278b372: push   rax
    0x278b373: mov    ebp,esi
    0x278b375: mov    rbx,rdi
    0x278b378: mov    rsi,QWORD PTR [rip+0x1385ad9]        # 3b10e58 <GameCore::Cache::Lua::IGameCulture::lGetActiveCivicNodes(lua_State*)+0x1385aa8>
    0x278b37f: lea    rcx,[rip+0x7820e2]        # 2f0d468 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>+0x48>
    0x278b386: xor    edx,edx
    0x278b388: xor    r8d,r8d
    0x278b38b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278b390: lea    rdx,[rip+0x7820d2]        # 2f0d469 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>+0x49>
    0x278b397: mov    rdi,rbx
    0x278b39a: mov    esi,ebp
    0x278b39c: add    rsp,0x8
    0x278b3a0: pop    rbx
    0x278b3a1: pop    rbp
    0x278b3a2: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x278b370";
}
// XP2 pending 0x278b500
void GameCore::Cache::Lua::IGameCulture::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x278b500: jmp    1e6ba90 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IGameCulture, GameCore::Cache::Game::Culture>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x278b500";
}
// XP2 pending 0x278b360
const char * GameCore::Cache::Lua::IGameCulture::GetTypeName() {
    /* XP2 assembly
    0x278b360: lea    rax,[rip+0x78202a]        # 2f0d391 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x541>
    0x278b367: ret
    */
    throw "TODO: reconstruct 0x278b360";
}
// XP2 pending 0x278b3b0
int32 GameCore::Cache::Lua::IGameCulture::lGetActiveCivicNodes(lua_State * L) {
    /* XP2 assembly
    0x278b3b0: push   rbp
    0x278b3b1: push   r15
    0x278b3b3: push   r14
    0x278b3b5: push   r13
    0x278b3b7: push   r12
    0x278b3b9: push   rbx
    0x278b3ba: sub    rsp,0x58
    0x278b3be: mov    rbx,rdi
    0x278b3c1: lea    rdi,[rsp+0x8]
    0x278b3c6: xor    edx,edx
    0x278b3c8: xor    ecx,ecx
    0x278b3ca: mov    rsi,rbx
    0x278b3cd: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x278b3d2: mov    esi,0x1
    0x278b3d7: mov    edx,0x1
    0x278b3dc: mov    QWORD PTR [rsp+0x18],rbx
    0x278b3e1: mov    rdi,rbx
    0x278b3e4: call   1e38510 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IGameCulture, GameCore::Cache::Game::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x278b3e9: mov    rdi,rax
    0x278b3ec: call   1e4bed0 <GameCore::Cache::Game::Culture::GetActiveCivicNodes() const@plt>
    0x278b3f1: mov    rbp,rax
    0x278b3f4: mov    rdi,rbp
    0x278b3f7: call   1f2e360 <eastl::vector<GameCore::GameCulture::Reflection::CivicNode1, eastl::allocator>::begin() const@plt>
    0x278b3fc: mov    rbx,rax
    0x278b3ff: mov    rdi,rbp
    0x278b402: call   1ebc2f0 <eastl::vector<GameCore::GameCulture::Reflection::CivicNode1, eastl::allocator>::end() const@plt>
    0x278b407: mov    r15,rax
    0x278b40a: cmp    rbx,r15
    0x278b40d: je     278b489
    0x278b40f: mov    ebp,0x1
    0x278b414: lea    r12,[rsp+0x30]
    0x278b419: lea    r13,[rsp+0x20]
    0x278b41e: lea    r14,[rsp+0x40]
    0x278b423: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x278b430: mov    rdi,r12
    0x278b433: mov    rsi,QWORD PTR [rsp+0x18]
    0x278b438: mov    rdx,rbx
    0x278b43b: call   1e54400 <GameCore::Cache::Lua::IGameCulture::ExposeCivicNode(lua_State*, GameCore::GameCulture::Reflection::CivicNode1 const&)@plt>
    0x278b440: mov    rdi,r13
    0x278b443: mov    rsi,r12
    0x278b446: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x278b44b: mov    rdi,r14
    0x278b44e: lea    rsi,[rsp+0x8]
    0x278b453: mov    edx,ebp
    0x278b455: call   1f28770 <Lua::Table::Field Lua::Table::operator[]<int>(int)@plt>
    0x278b45a: mov    rdi,r14
    0x278b45d: mov    rsi,r13
    0x278b460: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x278b465: add    ebp,0x1
    0x278b468: mov    rdi,r14
    0x278b46b: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x278b470: mov    rdi,r13
    0x278b473: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278b478: mov    rdi,r12
    0x278b47b: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278b480: add    rbx,0x28
    0x278b484: cmp    r15,rbx
    0x278b487: jne    278b430
    0x278b489: lea    rdi,[rsp+0x8]
    0x278b48e: call   1e6ce00 <Lua::Table::Push() const@plt>
    0x278b493: lea    rdi,[rsp+0x8]
    0x278b498: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278b49d: mov    eax,0x1
    0x278b4a2: add    rsp,0x58
    0x278b4a6: pop    rbx
    0x278b4a7: pop    r12
    0x278b4a9: pop    r13
    0x278b4ab: pop    r14
    0x278b4ad: pop    r15
    0x278b4af: pop    rbp
    0x278b4b0: ret
    0x278b4b1: jmp    278b4e4
    0x278b4b3: jmp    278b4e4
    0x278b4b5: jmp    278b4e4
    0x278b4b7: mov    rbx,rax
    0x278b4ba: lea    rdi,[rsp+0x40]
    0x278b4bf: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x278b4c4: jmp    278b4c9
    0x278b4c6: mov    rbx,rax
    0x278b4c9: lea    rdi,[rsp+0x20]
    0x278b4ce: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278b4d3: jmp    278b4d8
    0x278b4d5: mov    rbx,rax
    0x278b4d8: lea    rdi,[rsp+0x30]
    0x278b4dd: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278b4e2: jmp    278b4e7
    0x278b4e4: mov    rbx,rax
    0x278b4e7: lea    rdi,[rsp+0x8]
    0x278b4ec: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278b4f1: mov    rdi,rbx
    0x278b4f4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x278b3b0";
}
// XP2 pending 0x278b510
Lua::Table GameCore::Cache::Lua::IGameCulture::ExposeCivicNode(lua_State * L, const GameCore::Cache::Game::Culture::CivicNode & kCivicNode) {
    /* XP2 assembly
    0x278b510: push   rbp
    0x278b511: push   r15
    0x278b513: push   r14
    0x278b515: push   r13
    0x278b517: push   r12
    0x278b519: push   rbx
    0x278b51a: sub    rsp,0x88
    0x278b521: mov    rbx,rdx
    0x278b524: mov    rbp,rsi
    0x278b527: mov    r14,rdi
    0x278b52a: xor    edx,edx
    0x278b52c: mov    ecx,0x2
    0x278b531: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x278b536: lea    r15,[rbx+0x8]
    0x278b53a: mov    rdi,r15
    0x278b53d: call   1ed7cd0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::size() const@plt>
    0x278b542: lea    rdi,[rsp+0x8]
    0x278b547: xor    ecx,ecx
    0x278b549: mov    rsi,rbp
    0x278b54c: mov    edx,eax
    0x278b54e: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x278b553: mov    ebp,DWORD PTR [rbx]
    0x278b555: lea    rdx,[rip+0x68b841]        # 2e16d9d <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x32d>
    0x278b55c: lea    rdi,[rsp+0x58]
    0x278b561: mov    rsi,r14
    0x278b564: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x278b569: lea    rdi,[rsp+0x58]
    0x278b56e: mov    esi,ebp
    0x278b570: call   1e0c600 <Lua::Table::Field const& Lua::Table::Field::operator=<GameCore::CivicTypes>(GameCore::CivicTypes)@plt>
    0x278b575: lea    rdi,[rsp+0x58]
    0x278b57a: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x278b57f: add    rbx,0x4
    0x278b583: mov    rdi,rbx
    0x278b586: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x278b58b: mov    ebx,eax
    0x278b58d: lea    rdx,[rip+0x78bde9]        # 2f1737d <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerTrade+0x9d>
    0x278b594: lea    rdi,[rsp+0x40]
    0x278b599: mov    rsi,r14
    0x278b59c: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x278b5a1: lea    rdi,[rsp+0x40]
    0x278b5a6: mov    esi,ebx
    0x278b5a8: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x278b5ad: lea    rdi,[rsp+0x40]
    0x278b5b2: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x278b5b7: lea    rdi,[rsp+0x18]
    0x278b5bc: lea    rsi,[rsp+0x8]
    0x278b5c1: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x278b5c6: lea    rdx,[rip+0x781eb0]        # 2f0d47d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>+0x5d>
    0x278b5cd: lea    rdi,[rsp+0x28]
    0x278b5d2: mov    rsi,r14
    0x278b5d5: mov    QWORD PTR [rsp],r14
    0x278b5d9: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x278b5de: lea    rdi,[rsp+0x28]
    0x278b5e3: lea    rsi,[rsp+0x18]
    0x278b5e8: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x278b5ed: lea    rdi,[rsp+0x28]
    0x278b5f2: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x278b5f7: lea    rdi,[rsp+0x18]
    0x278b5fc: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278b601: mov    rdi,r15
    0x278b604: call   1e6c440 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::begin() const@plt>
    0x278b609: mov    rbx,rax
    0x278b60c: mov    rdi,r15
    0x278b60f: call   1f493c0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::end() const@plt>
    0x278b614: mov    r15,rax
    0x278b617: cmp    rbx,r15
    0x278b61a: je     278b65f
    0x278b61c: mov    ebp,0x1
    0x278b621: lea    r12,[rsp+0x70]
    0x278b626: lea    r13,[rsp+0x8]
    0x278b62b: nop    DWORD PTR [rax+rax*1+0x0]
    0x278b630: mov    r14d,DWORD PTR [rbx]
    0x278b633: mov    rdi,r12
    0x278b636: mov    rsi,r13
    0x278b639: mov    edx,ebp
    0x278b63b: call   1f28770 <Lua::Table::Field Lua::Table::operator[]<int>(int)@plt>
    0x278b640: mov    rdi,r12
    0x278b643: mov    esi,r14d
    0x278b646: call   1e0c600 <Lua::Table::Field const& Lua::Table::Field::operator=<GameCore::CivicTypes>(GameCore::CivicTypes)@plt>
    0x278b64b: add    ebp,0x1
    0x278b64e: mov    rdi,r12
    0x278b651: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x278b656: add    rbx,0x4
    0x278b65a: cmp    r15,rbx
    0x278b65d: jne    278b630
    0x278b65f: lea    rdi,[rsp+0x8]
    0x278b664: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278b669: mov    rax,QWORD PTR [rsp]
    0x278b66d: add    rsp,0x88
    0x278b674: pop    rbx
    0x278b675: pop    r12
    0x278b677: pop    r13
    0x278b679: pop    r14
    0x278b67b: pop    r15
    0x278b67d: pop    rbp
    0x278b67e: ret
    0x278b67f: mov    rbx,rax
    0x278b682: lea    rdi,[rsp+0x28]
    0x278b687: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x278b68c: jmp    278b691
    0x278b68e: mov    rbx,rax
    0x278b691: lea    rdi,[rsp+0x18]
    0x278b696: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278b69b: jmp    278b6d7
    0x278b69d: mov    rbx,rax
    0x278b6a0: lea    rdi,[rsp+0x40]
    0x278b6a5: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x278b6aa: jmp    278b6db
    0x278b6ac: mov    rbx,rax
    0x278b6af: lea    rdi,[rsp+0x58]
    0x278b6b4: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x278b6b9: jmp    278b6db
    0x278b6bb: mov    rbx,rax
    0x278b6be: jmp    278b6e5
    0x278b6c0: mov    rbx,rax
    0x278b6c3: jmp    278b6db
    0x278b6c5: mov    rbx,rax
    0x278b6c8: lea    rdi,[rsp+0x70]
    0x278b6cd: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x278b6d2: jmp    278b6d7
    0x278b6d4: mov    rbx,rax
    0x278b6d7: mov    r14,QWORD PTR [rsp]
    0x278b6db: lea    rdi,[rsp+0x8]
    0x278b6e0: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278b6e5: mov    rdi,r14
    0x278b6e8: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278b6ed: mov    rdi,rbx
    0x278b6f0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x278b510";
}
#endif // XP2 scaffold
