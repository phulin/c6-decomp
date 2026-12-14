
#if 0 // XP2 scaffold
// GameCore::Exports::GameCulture
// XP2 pending 0x2c87eb0
GameCore::Exports::GameCulture::GameCulture(const GameCore::Game::Culture & kGameCulture) {
    /* XP2 assembly
    0x2c87eb0: push   r14
    0x2c87eb2: push   rbx
    0x2c87eb3: push   rax
    0x2c87eb4: mov    r14,rsi
    0x2c87eb7: mov    rbx,rdi
    0x2c87eba: call   1eb31f0 <GameCore::Interfaces::IGameCulture1::IGameCulture1()@plt>
    0x2c87ebf: mov    rax,QWORD PTR [rip+0xe96442]        # 3b1e308 <vtable for GameCore::Exports::GameCulture+0x30c48>
    0x2c87ec6: add    rax,0x10
    0x2c87eca: mov    QWORD PTR [rbx],rax
    0x2c87ecd: mov    DWORD PTR [rbx+0x8],0x1
    0x2c87ed4: mov    QWORD PTR [rbx+0x10],r14
    0x2c87ed8: mov    QWORD PTR [rbx+0x18],0x0
    0x2c87ee0: add    rsp,0x8
    0x2c87ee4: pop    rbx
    0x2c87ee5: pop    r14
    0x2c87ee7: ret
    */
    throw "TODO: reconstruct 0x2c87eb0";
}
// XP2 pending 0x2c87ef0
GameCore::Exports::GameCulture::GameCulture(const GameCore::Cache::Game::Culture & kCacheGameCulture) {
    /* XP2 assembly
    0x2c87ef0: push   r14
    0x2c87ef2: push   rbx
    0x2c87ef3: push   rax
    0x2c87ef4: mov    r14,rsi
    0x2c87ef7: mov    rbx,rdi
    0x2c87efa: call   1eb31f0 <GameCore::Interfaces::IGameCulture1::IGameCulture1()@plt>
    0x2c87eff: mov    rax,QWORD PTR [rip+0xe96402]        # 3b1e308 <vtable for GameCore::Exports::GameCulture+0x30c48>
    0x2c87f06: add    rax,0x10
    0x2c87f0a: mov    QWORD PTR [rbx],rax
    0x2c87f0d: mov    DWORD PTR [rbx+0x8],0x1
    0x2c87f14: mov    QWORD PTR [rbx+0x10],0x0
    0x2c87f1c: mov    QWORD PTR [rbx+0x18],r14
    0x2c87f20: add    rsp,0x8
    0x2c87f24: pop    rbx
    0x2c87f25: pop    r14
    0x2c87f27: ret
    */
    throw "TODO: reconstruct 0x2c87ef0";
}
// XP2 pending 0x2c87f30
void * GameCore::Exports::GameCulture::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c87f30: push   r15
    0x2c87f32: push   r14
    0x2c87f34: push   rbx
    0x2c87f35: mov    r15,rdx
    0x2c87f38: mov    rbx,rsi
    0x2c87f3b: mov    r14,rdi
    0x2c87f3e: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c87f43: mov    rcx,rdx
    0x2c87f46: mov    rdi,rbx
    0x2c87f49: mov    rsi,r15
    0x2c87f4c: mov    rdx,rax
    0x2c87f4f: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c87f54: test   al,al
    0x2c87f56: jne    2c87f72
    0x2c87f58: call   1f0f830 <GameCore::Interfaces::IGameCulture1::GetInterfaceId()@plt>
    0x2c87f5d: mov    rcx,rdx
    0x2c87f60: mov    rdi,rbx
    0x2c87f63: mov    rsi,r15
    0x2c87f66: mov    rdx,rax
    0x2c87f69: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c87f6e: test   al,al
    0x2c87f70: je     2c87f7c
    0x2c87f72: mov    rdi,r14
    0x2c87f75: call   1e14c30 <GameCore::Exports::GameCulture::IncrementReference()@plt>
    0x2c87f7a: jmp    2c87f7f
    0x2c87f7c: xor    r14d,r14d
    0x2c87f7f: mov    rax,r14
    0x2c87f82: pop    rbx
    0x2c87f83: pop    r14
    0x2c87f85: pop    r15
    0x2c87f87: ret
    */
    throw "TODO: reconstruct 0x2c87f30";
}
// XP2 pending 0x2c87fa0
bool GameCore::Exports::GameCulture::HasCivic(GameCore::CivicTypes eCivic) const {
    /* XP2 assembly
    0x2c87fa0: mov    rax,QWORD PTR [rdi+0x10]
    0x2c87fa4: test   rax,rax
    0x2c87fa7: je     2c87fb1
    0x2c87fa9: mov    rdi,rax
    0x2c87fac: jmp    1ea7590 <GameCore::Game::Culture::HasCivic(GameCore::CivicTypes) const@plt>
    0x2c87fb1: mov    rdi,QWORD PTR [rdi+0x18]
    0x2c87fb5: test   rdi,rdi
    0x2c87fb8: je     2c87fbf
    0x2c87fba: jmp    1ed1460 <GameCore::Cache::Game::Culture::HasCivic(GameCore::CivicTypes) const@plt>
    0x2c87fbf: xor    eax,eax
    0x2c87fc1: ret
    */
    throw "TODO: reconstruct 0x2c87fa0";
}
// XP2 pending 0x2c87fd0
uint GameCore::Exports::GameCulture::GetNumCivics() const {
    /* XP2 assembly
    0x2c87fd0: mov    rax,QWORD PTR [rdi+0x10]
    0x2c87fd4: test   rax,rax
    0x2c87fd7: je     2c87fe1
    0x2c87fd9: mov    rdi,rax
    0x2c87fdc: jmp    1e21370 <GameCore::Game::Culture::GetNumCivics() const@plt>
    0x2c87fe1: mov    rdi,QWORD PTR [rdi+0x18]
    0x2c87fe5: test   rdi,rdi
    0x2c87fe8: je     2c87fef
    0x2c87fea: jmp    1f24380 <GameCore::Cache::Game::Culture::GetNumCivics() const@plt>
    0x2c87fef: xor    eax,eax
    0x2c87ff1: ret
    */
    throw "TODO: reconstruct 0x2c87fd0";
}
// XP2 pending 0x2c88000
int GameCore::Exports::GameCulture::GetCivicCost(GameCore::CivicTypes eCivic) const {
    /* XP2 assembly
    0x2c88000: mov    rax,rdi
    0x2c88003: mov    rdi,QWORD PTR [rax+0x10]
    0x2c88007: test   rdi,rdi
    0x2c8800a: je     2c88016
    0x2c8800c: mov    edx,0x1
    0x2c88011: jmp    1ed4bd0 <GameCore::Game::Culture::GetCivicCost(GameCore::CivicTypes, bool) const@plt>
    0x2c88016: mov    rdi,QWORD PTR [rax+0x18]
    0x2c8801a: test   rdi,rdi
    0x2c8801d: je     2c88024
    0x2c8801f: jmp    1f6a9f0 <GameCore::Cache::Game::Culture::GetCivicCost(GameCore::CivicTypes) const@plt>
    0x2c88024: xor    eax,eax
    0x2c88026: ret
    */
    throw "TODO: reconstruct 0x2c88000";
}
// XP2 pending 0x2c88030
int GameCore::Exports::GameCulture::GetActiveCivics(GameCore::Interfaces::CivicList * pkOuput) const {
    /* XP2 assembly
    0x2c88030: push   r15
    0x2c88032: push   r14
    0x2c88034: push   r13
    0x2c88036: push   r12
    0x2c88038: push   rbx
    0x2c88039: sub    rsp,0x10
    0x2c8803d: mov    r15,rsi
    0x2c88040: mov    r14,rdi
    0x2c88043: cmp    QWORD PTR [r14+0x10],0x0
    0x2c88048: je     2c880b5
    0x2c8804a: test   r15,r15
    0x2c8804d: je     2c880aa
    0x2c8804f: mov    rdi,r15
    0x2c88052: call   1fb6d90 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::clear()@plt>
    0x2c88057: mov    rdi,QWORD PTR [r14+0x10]
    0x2c8805b: call   1e21370 <GameCore::Game::Culture::GetNumCivics() const@plt>
    0x2c88060: mov    rdi,r15
    0x2c88063: mov    esi,eax
    0x2c88065: call   1e27520 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::reserve(unsigned int)@plt>
    0x2c8806a: mov    r12,QWORD PTR [r14+0x10]
    0x2c8806e: mov    rdi,r12
    0x2c88071: call   1f53e60 <GameCore::Game::Culture::begin() const@plt>
    0x2c88076: mov    rbx,rax
    0x2c88079: mov    rdi,r12
    0x2c8807c: call   1f7b160 <GameCore::Game::Culture::end() const@plt>
    0x2c88081: mov    r12,rax
    0x2c88084: cmp    rbx,r12
    0x2c88087: je     2c880aa
    0x2c88089: lea    r13,[rsp+0xc]
    0x2c8808e: xchg   ax,ax
    0x2c88090: mov    eax,DWORD PTR [rbx]
    0x2c88092: mov    DWORD PTR [rsp+0xc],eax
    0x2c88096: mov    rdi,r15
    0x2c88099: mov    rsi,r13
    0x2c8809c: call   1fad650 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::push_back(GameCore::CivicTypes const&)@plt>
    0x2c880a1: add    rbx,0x4
    0x2c880a5: cmp    r12,rbx
    0x2c880a8: jne    2c88090
    0x2c880aa: mov    rdi,QWORD PTR [r14+0x10]
    0x2c880ae: call   1e21370 <GameCore::Game::Culture::GetNumCivics() const@plt>
    0x2c880b3: jmp    2c880b7
    0x2c880b5: xor    eax,eax
    0x2c880b7: add    rsp,0x10
    0x2c880bb: pop    rbx
    0x2c880bc: pop    r12
    0x2c880be: pop    r13
    0x2c880c0: pop    r14
    0x2c880c2: pop    r15
    0x2c880c4: ret
    */
    throw "TODO: reconstruct 0x2c88030";
}
// XP2 pending 0x2c880d0
int GameCore::Exports::GameCulture::GetCivicPrerequisites(GameCore::CivicTypes eCivic, GameCore::Interfaces::CivicList * pkOuput) const {
    /* XP2 assembly
    0x2c880d0: push   r15
    0x2c880d2: push   r14
    0x2c880d4: push   r13
    0x2c880d6: push   r12
    0x2c880d8: push   rbx
    0x2c880d9: sub    rsp,0x10
    0x2c880dd: mov    r15,rdx
    0x2c880e0: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c880e4: test   rdi,rdi
    0x2c880e7: je     2c88154
    0x2c880e9: call   1e60970 <GameCore::Game::Culture::GetCivicPrerequisites(GameCore::CivicTypes) const@plt>
    0x2c880ee: mov    r14,rax
    0x2c880f1: test   r15,r15
    0x2c880f4: je     2c8814a
    0x2c880f6: mov    rdi,r15
    0x2c880f9: call   1fb6d90 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::clear()@plt>
    0x2c880fe: mov    rdi,r14
    0x2c88101: call   1ed7cd0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::size() const@plt>
    0x2c88106: mov    rdi,r15
    0x2c88109: mov    esi,eax
    0x2c8810b: call   1e27520 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::reserve(unsigned int)@plt>
    0x2c88110: mov    rdi,r14
    0x2c88113: call   1e6c440 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::begin() const@plt>
    0x2c88118: mov    rbx,rax
    0x2c8811b: mov    rdi,r14
    0x2c8811e: call   1f493c0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::end() const@plt>
    0x2c88123: mov    r12,rax
    0x2c88126: cmp    rbx,r12
    0x2c88129: je     2c8814a
    0x2c8812b: lea    r13,[rsp+0xc]
    0x2c88130: mov    eax,DWORD PTR [rbx]
    0x2c88132: mov    DWORD PTR [rsp+0xc],eax
    0x2c88136: mov    rdi,r15
    0x2c88139: mov    rsi,r13
    0x2c8813c: call   1fad650 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::push_back(GameCore::CivicTypes const&)@plt>
    0x2c88141: add    rbx,0x4
    0x2c88145: cmp    r12,rbx
    0x2c88148: jne    2c88130
    0x2c8814a: mov    rdi,r14
    0x2c8814d: call   1ed7cd0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::size() const@plt>
    0x2c88152: jmp    2c88156
    0x2c88154: xor    eax,eax
    0x2c88156: add    rsp,0x10
    0x2c8815a: pop    rbx
    0x2c8815b: pop    r12
    0x2c8815d: pop    r13
    0x2c8815f: pop    r14
    0x2c88161: pop    r15
    0x2c88163: ret
    */
    throw "TODO: reconstruct 0x2c880d0";
}
// XP2 pending 0x2c87f90
void GameCore::Exports::GameCulture::Destroy() {
    /* XP2 assembly
    0x2c87f90: jmp    1f035f0 <GameCore::Exports::GameCulture::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c87f90";
}
// XP2 pending 0x2c88190
unsigned int GameCore::Exports::GameCulture::IncrementReference() {
    /* XP2 assembly
    0x2c88190: mov    eax,DWORD PTR [rdi+0x8]
    0x2c88193: add    eax,0x1
    0x2c88196: mov    DWORD PTR [rdi+0x8],eax
    0x2c88199: ret
    */
    throw "TODO: reconstruct 0x2c88190";
}
// XP2 pending 0x2c881a0
unsigned int GameCore::Exports::GameCulture::DecrementReference() {
    /* XP2 assembly
    0x2c881a0: mov    eax,DWORD PTR [rdi+0x8]
    0x2c881a3: cmp    eax,0x1
    0x2c881a6: jne    2c881b5
    0x2c881a8: push   rax
    0x2c881a9: call   1f30880 <GameCore::Exports::GameCulture::operator delete(void*)@plt>
    0x2c881ae: xor    eax,eax
    0x2c881b0: add    rsp,0x8
    0x2c881b4: ret
    0x2c881b5: add    eax,0xffffffff
    0x2c881b8: mov    DWORD PTR [rdi+0x8],eax
    0x2c881bb: ret
    */
    throw "TODO: reconstruct 0x2c881a0";
}
// XP2 pending 0x2c87e90
void GameCore::Exports::GameCulture::operator delete(void * p) {
    /* XP2 assembly
    0x2c87e90: push   rax
    0x2c87e91: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c87e96: pop    rax
    0x2c87e97: ret
    0x2c87e98: mov    rdi,rax
    0x2c87e9b: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c87e90";
}
// XP2 pending 0x2c87ea0
void * GameCore::Exports::GameCulture::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c87ea0: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c87ea0";
}
#endif // XP2 scaffold
