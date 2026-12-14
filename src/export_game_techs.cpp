
#if 0 // XP2 scaffold
// GameCore::Exports::GameTechs
// XP2 pending 0x2c89330
GameCore::Exports::GameTechs::GameTechs(const GameCore::Game::Techs & kGameTechs) {
    /* XP2 assembly
    0x2c89330: push   r14
    0x2c89332: push   rbx
    0x2c89333: push   rax
    0x2c89334: mov    r14,rsi
    0x2c89337: mov    rbx,rdi
    0x2c8933a: call   1efc1f0 <GameCore::Interfaces::IGameTechs1::IGameTechs1()@plt>
    0x2c8933f: mov    rax,QWORD PTR [rip+0xe7dd62]        # 3b070a8 <vtable for GameCore::Exports::GameTechs+0x19268>
    0x2c89346: add    rax,0x10
    0x2c8934a: mov    QWORD PTR [rbx],rax
    0x2c8934d: mov    DWORD PTR [rbx+0x8],0x1
    0x2c89354: mov    QWORD PTR [rbx+0x10],r14
    0x2c89358: mov    QWORD PTR [rbx+0x18],0x0
    0x2c89360: add    rsp,0x8
    0x2c89364: pop    rbx
    0x2c89365: pop    r14
    0x2c89367: ret
    */
    throw "TODO: reconstruct 0x2c89330";
}
// XP2 pending 0x2c89370
GameCore::Exports::GameTechs::GameTechs(const GameCore::Cache::Game::Techs & kCacheGameTechs) {
    /* XP2 assembly
    0x2c89370: push   r14
    0x2c89372: push   rbx
    0x2c89373: push   rax
    0x2c89374: mov    r14,rsi
    0x2c89377: mov    rbx,rdi
    0x2c8937a: call   1efc1f0 <GameCore::Interfaces::IGameTechs1::IGameTechs1()@plt>
    0x2c8937f: mov    rax,QWORD PTR [rip+0xe7dd22]        # 3b070a8 <vtable for GameCore::Exports::GameTechs+0x19268>
    0x2c89386: add    rax,0x10
    0x2c8938a: mov    QWORD PTR [rbx],rax
    0x2c8938d: mov    DWORD PTR [rbx+0x8],0x1
    0x2c89394: mov    QWORD PTR [rbx+0x10],0x0
    0x2c8939c: mov    QWORD PTR [rbx+0x18],r14
    0x2c893a0: add    rsp,0x8
    0x2c893a4: pop    rbx
    0x2c893a5: pop    r14
    0x2c893a7: ret
    */
    throw "TODO: reconstruct 0x2c89370";
}
// XP2 pending 0x2c893b0
void * GameCore::Exports::GameTechs::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c893b0: push   r15
    0x2c893b2: push   r14
    0x2c893b4: push   rbx
    0x2c893b5: mov    r15,rdx
    0x2c893b8: mov    rbx,rsi
    0x2c893bb: mov    r14,rdi
    0x2c893be: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c893c3: mov    rcx,rdx
    0x2c893c6: mov    rdi,rbx
    0x2c893c9: mov    rsi,r15
    0x2c893cc: mov    rdx,rax
    0x2c893cf: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c893d4: test   al,al
    0x2c893d6: jne    2c893f2
    0x2c893d8: call   1efb320 <GameCore::Interfaces::IGameTechs1::GetInterfaceId()@plt>
    0x2c893dd: mov    rcx,rdx
    0x2c893e0: mov    rdi,rbx
    0x2c893e3: mov    rsi,r15
    0x2c893e6: mov    rdx,rax
    0x2c893e9: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c893ee: test   al,al
    0x2c893f0: je     2c893fc
    0x2c893f2: mov    rdi,r14
    0x2c893f5: call   1e50270 <GameCore::Exports::GameTechs::IncrementReference()@plt>
    0x2c893fa: jmp    2c893ff
    0x2c893fc: xor    r14d,r14d
    0x2c893ff: mov    rax,r14
    0x2c89402: pop    rbx
    0x2c89403: pop    r14
    0x2c89405: pop    r15
    0x2c89407: ret
    */
    throw "TODO: reconstruct 0x2c893b0";
}
// XP2 pending 0x2c89420
bool GameCore::Exports::GameTechs::HasTech(GameCore::TechTypes eTech) const {
    /* XP2 assembly
    0x2c89420: mov    rax,QWORD PTR [rdi+0x10]
    0x2c89424: test   rax,rax
    0x2c89427: je     2c89431
    0x2c89429: mov    rdi,rax
    0x2c8942c: jmp    1e19410 <GameCore::Game::Techs::HasTech(GameCore::TechTypes) const@plt>
    0x2c89431: mov    rdi,QWORD PTR [rdi+0x18]
    0x2c89435: test   rdi,rdi
    0x2c89438: je     2c8943f
    0x2c8943a: jmp    1ea9090 <GameCore::Cache::Game::Techs::HasTech(GameCore::TechTypes) const@plt>
    0x2c8943f: xor    eax,eax
    0x2c89441: ret
    */
    throw "TODO: reconstruct 0x2c89420";
}
// XP2 pending 0x2c89450
uint GameCore::Exports::GameTechs::GetNumTechs() const {
    /* XP2 assembly
    0x2c89450: mov    rax,QWORD PTR [rdi+0x10]
    0x2c89454: test   rax,rax
    0x2c89457: je     2c89461
    0x2c89459: mov    rdi,rax
    0x2c8945c: jmp    1e4c6d0 <GameCore::Game::Techs::GetNumTechs() const@plt>
    0x2c89461: mov    rdi,QWORD PTR [rdi+0x18]
    0x2c89465: test   rdi,rdi
    0x2c89468: je     2c8946f
    0x2c8946a: jmp    1f5a490 <GameCore::Cache::Game::Techs::GetNumTechs() const@plt>
    0x2c8946f: xor    eax,eax
    0x2c89471: ret
    */
    throw "TODO: reconstruct 0x2c89450";
}
// XP2 pending 0x2c89480
int GameCore::Exports::GameTechs::GetTechCost(GameCore::TechTypes eTech) const {
    /* XP2 assembly
    0x2c89480: mov    rax,rdi
    0x2c89483: mov    rdi,QWORD PTR [rax+0x10]
    0x2c89487: test   rdi,rdi
    0x2c8948a: je     2c89496
    0x2c8948c: mov    edx,0x1
    0x2c89491: jmp    1f4cff0 <GameCore::Game::Techs::GetTechCost(GameCore::TechTypes, bool) const@plt>
    0x2c89496: mov    rdi,QWORD PTR [rax+0x18]
    0x2c8949a: test   rdi,rdi
    0x2c8949d: je     2c894a4
    0x2c8949f: jmp    1ebe9f0 <GameCore::Cache::Game::Techs::GetTechCost(GameCore::TechTypes) const@plt>
    0x2c894a4: xor    eax,eax
    0x2c894a6: ret
    */
    throw "TODO: reconstruct 0x2c89480";
}
// XP2 pending 0x2c894b0
int GameCore::Exports::GameTechs::GetActiveTechs(GameCore::Interfaces::TechList * pkOuput) const {
    /* XP2 assembly
    0x2c894b0: push   r15
    0x2c894b2: push   r14
    0x2c894b4: push   r13
    0x2c894b6: push   r12
    0x2c894b8: push   rbx
    0x2c894b9: sub    rsp,0x10
    0x2c894bd: mov    r15,rsi
    0x2c894c0: mov    r14,rdi
    0x2c894c3: cmp    QWORD PTR [r14+0x10],0x0
    0x2c894c8: je     2c89535
    0x2c894ca: test   r15,r15
    0x2c894cd: je     2c8952a
    0x2c894cf: mov    rdi,r15
    0x2c894d2: call   1eeedd0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::clear()@plt>
    0x2c894d7: mov    rdi,QWORD PTR [r14+0x10]
    0x2c894db: call   1e4c6d0 <GameCore::Game::Techs::GetNumTechs() const@plt>
    0x2c894e0: mov    rdi,r15
    0x2c894e3: mov    esi,eax
    0x2c894e5: call   1e049c0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::reserve(unsigned int)@plt>
    0x2c894ea: mov    r12,QWORD PTR [r14+0x10]
    0x2c894ee: mov    rdi,r12
    0x2c894f1: call   1e2f8d0 <GameCore::Game::Techs::begin() const@plt>
    0x2c894f6: mov    rbx,rax
    0x2c894f9: mov    rdi,r12
    0x2c894fc: call   1ebbc70 <GameCore::Game::Techs::end() const@plt>
    0x2c89501: mov    r12,rax
    0x2c89504: cmp    rbx,r12
    0x2c89507: je     2c8952a
    0x2c89509: lea    r13,[rsp+0xc]
    0x2c8950e: xchg   ax,ax
    0x2c89510: mov    eax,DWORD PTR [rbx]
    0x2c89512: mov    DWORD PTR [rsp+0xc],eax
    0x2c89516: mov    rdi,r15
    0x2c89519: mov    rsi,r13
    0x2c8951c: call   1f12240 <eastl::vector<GameCore::TechTypes, eastl::allocator>::push_back(GameCore::TechTypes const&)@plt>
    0x2c89521: add    rbx,0x4
    0x2c89525: cmp    r12,rbx
    0x2c89528: jne    2c89510
    0x2c8952a: mov    rdi,QWORD PTR [r14+0x10]
    0x2c8952e: call   1e4c6d0 <GameCore::Game::Techs::GetNumTechs() const@plt>
    0x2c89533: jmp    2c89537
    0x2c89535: xor    eax,eax
    0x2c89537: add    rsp,0x10
    0x2c8953b: pop    rbx
    0x2c8953c: pop    r12
    0x2c8953e: pop    r13
    0x2c89540: pop    r14
    0x2c89542: pop    r15
    0x2c89544: ret
    */
    throw "TODO: reconstruct 0x2c894b0";
}
// XP2 pending 0x2c89550
int GameCore::Exports::GameTechs::GetTechPrerequisites(GameCore::TechTypes eTech, GameCore::Interfaces::TechList * pkOuput) const {
    /* XP2 assembly
    0x2c89550: push   r15
    0x2c89552: push   r14
    0x2c89554: push   r13
    0x2c89556: push   r12
    0x2c89558: push   rbx
    0x2c89559: sub    rsp,0x10
    0x2c8955d: mov    r15,rdx
    0x2c89560: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c89564: test   rdi,rdi
    0x2c89567: je     2c895d4
    0x2c89569: call   1e47180 <GameCore::Game::Techs::GetTechPrerequisites(GameCore::TechTypes) const@plt>
    0x2c8956e: mov    r14,rax
    0x2c89571: test   r15,r15
    0x2c89574: je     2c895ca
    0x2c89576: mov    rdi,r15
    0x2c89579: call   1eeedd0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::clear()@plt>
    0x2c8957e: mov    rdi,r14
    0x2c89581: call   1e9c8b0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::size() const@plt>
    0x2c89586: mov    rdi,r15
    0x2c89589: mov    esi,eax
    0x2c8958b: call   1e049c0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::reserve(unsigned int)@plt>
    0x2c89590: mov    rdi,r14
    0x2c89593: call   1e0ed30 <eastl::vector<GameCore::TechTypes, eastl::allocator>::begin() const@plt>
    0x2c89598: mov    rbx,rax
    0x2c8959b: mov    rdi,r14
    0x2c8959e: call   1f7d9b0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::end() const@plt>
    0x2c895a3: mov    r12,rax
    0x2c895a6: cmp    rbx,r12
    0x2c895a9: je     2c895ca
    0x2c895ab: lea    r13,[rsp+0xc]
    0x2c895b0: mov    eax,DWORD PTR [rbx]
    0x2c895b2: mov    DWORD PTR [rsp+0xc],eax
    0x2c895b6: mov    rdi,r15
    0x2c895b9: mov    rsi,r13
    0x2c895bc: call   1f12240 <eastl::vector<GameCore::TechTypes, eastl::allocator>::push_back(GameCore::TechTypes const&)@plt>
    0x2c895c1: add    rbx,0x4
    0x2c895c5: cmp    r12,rbx
    0x2c895c8: jne    2c895b0
    0x2c895ca: mov    rdi,r14
    0x2c895cd: call   1e9c8b0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::size() const@plt>
    0x2c895d2: jmp    2c895d6
    0x2c895d4: xor    eax,eax
    0x2c895d6: add    rsp,0x10
    0x2c895da: pop    rbx
    0x2c895db: pop    r12
    0x2c895dd: pop    r13
    0x2c895df: pop    r14
    0x2c895e1: pop    r15
    0x2c895e3: ret
    */
    throw "TODO: reconstruct 0x2c89550";
}
// XP2 pending 0x2c89410
void GameCore::Exports::GameTechs::Destroy() {
    /* XP2 assembly
    0x2c89410: jmp    1e2c820 <GameCore::Exports::GameTechs::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c89410";
}
// XP2 pending 0x2c89610
unsigned int GameCore::Exports::GameTechs::IncrementReference() {
    /* XP2 assembly
    0x2c89610: mov    eax,DWORD PTR [rdi+0x8]
    0x2c89613: add    eax,0x1
    0x2c89616: mov    DWORD PTR [rdi+0x8],eax
    0x2c89619: ret
    */
    throw "TODO: reconstruct 0x2c89610";
}
// XP2 pending 0x2c89620
unsigned int GameCore::Exports::GameTechs::DecrementReference() {
    /* XP2 assembly
    0x2c89620: mov    eax,DWORD PTR [rdi+0x8]
    0x2c89623: cmp    eax,0x1
    0x2c89626: jne    2c89635
    0x2c89628: push   rax
    0x2c89629: call   1ec46d0 <GameCore::Exports::GameTechs::operator delete(void*)@plt>
    0x2c8962e: xor    eax,eax
    0x2c89630: add    rsp,0x8
    0x2c89634: ret
    0x2c89635: add    eax,0xffffffff
    0x2c89638: mov    DWORD PTR [rdi+0x8],eax
    0x2c8963b: ret
    */
    throw "TODO: reconstruct 0x2c89620";
}
// XP2 pending 0x2c89310
void GameCore::Exports::GameTechs::operator delete(void * p) {
    /* XP2 assembly
    0x2c89310: push   rax
    0x2c89311: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c89316: pop    rax
    0x2c89317: ret
    0x2c89318: mov    rdi,rax
    0x2c8931b: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c89310";
}
// XP2 pending 0x2c89320
void * GameCore::Exports::GameTechs::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c89320: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c89320";
}
#endif // XP2 scaffold
