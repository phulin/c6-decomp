
#if 0 // XP2 scaffold
// GameCore::Exports::UnitGreatPerson
// XP2 pending 0x2c94120
GameCore::Exports::UnitGreatPerson::UnitGreatPerson(GameCore::Unit::GreatPerson * pkGreatPerson) {
    /* XP2 assembly
    0x2c94120: push   r14
    0x2c94122: push   rbx
    0x2c94123: push   rax
    0x2c94124: mov    r14,rsi
    0x2c94127: mov    rbx,rdi
    0x2c9412a: call   1e66660 <GameCore::Interfaces::IUnitGreatPerson1::IUnitGreatPerson1()@plt>
    0x2c9412f: mov    rax,QWORD PTR [rip+0xe8a002]        # 3b1e138 <vtable for GameCore::Exports::UnitGreatPerson+0x2d588>
    0x2c94136: add    rax,0x10
    0x2c9413a: mov    QWORD PTR [rbx],rax
    0x2c9413d: mov    QWORD PTR [rbx+0x8],r14
    0x2c94141: mov    DWORD PTR [rbx+0x10],0x1
    0x2c94148: add    rsp,0x8
    0x2c9414c: pop    rbx
    0x2c9414d: pop    r14
    0x2c9414f: ret
    */
    throw "TODO: reconstruct 0x2c94120";
}
// XP2 pending 0x2c94150
GameCore::Exports::UnitGreatPerson::~UnitGreatPerson() {
    /* XP2 assembly
    0x2c94150: ret
    */
    throw "TODO: reconstruct 0x2c94150";
}
// XP2 pending 0x2c94160
void * GameCore::Exports::UnitGreatPerson::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c94160: push   r15
    0x2c94162: push   r14
    0x2c94164: push   rbx
    0x2c94165: mov    r15,rdx
    0x2c94168: mov    rbx,rsi
    0x2c9416b: mov    r14,rdi
    0x2c9416e: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c94173: mov    rcx,rdx
    0x2c94176: mov    rdi,rbx
    0x2c94179: mov    rsi,r15
    0x2c9417c: mov    rdx,rax
    0x2c9417f: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c94184: test   al,al
    0x2c94186: jne    2c941a2
    0x2c94188: call   1e1eff0 <GameCore::Interfaces::IUnitGreatPerson1::GetInterfaceId()@plt>
    0x2c9418d: mov    rcx,rdx
    0x2c94190: mov    rdi,rbx
    0x2c94193: mov    rsi,r15
    0x2c94196: mov    rdx,rax
    0x2c94199: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c9419e: test   al,al
    0x2c941a0: je     2c941ac
    0x2c941a2: mov    rdi,r14
    0x2c941a5: call   1ef5650 <GameCore::Exports::UnitGreatPerson::IncrementReference()@plt>
    0x2c941aa: jmp    2c941af
    0x2c941ac: xor    r14d,r14d
    0x2c941af: mov    rax,r14
    0x2c941b2: pop    rbx
    0x2c941b3: pop    r14
    0x2c941b5: pop    r15
    0x2c941b7: ret
    */
    throw "TODO: reconstruct 0x2c94160";
}
// XP2 pending 0x2c941d0
GameCore::GreatPersonIndividualTypes GameCore::Exports::UnitGreatPerson::GetIndividual() const {
    /* XP2 assembly
    0x2c941d0: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c941d4: jmp    1fb93b0 <GameCore::Unit::GreatPerson::GetIndividual() const@plt>
    */
    throw "TODO: reconstruct 0x2c941d0";
}
// XP2 pending 0x2c941e0
GameCore::GreatPersonClassTypes GameCore::Exports::UnitGreatPerson::GetClass() const {
    /* XP2 assembly
    0x2c941e0: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c941e4: jmp    1fb8d78 <GameCore::Unit::GreatPerson::GetClass() const@plt>
    */
    throw "TODO: reconstruct 0x2c941e0";
}
// XP2 pending 0x2c941f0
int GameCore::Exports::UnitGreatPerson::GetActionCharges() const {
    /* XP2 assembly
    0x2c941f0: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c941f4: jmp    1fb9430 <GameCore::Unit::GreatPerson::GetActionCharges() const@plt>
    */
    throw "TODO: reconstruct 0x2c941f0";
}
// XP2 pending 0x2c94200
void GameCore::Exports::UnitGreatPerson::FillCache(GameCore::UnitGreatPerson::Reflection::Variants1 * pkBuffer) {
    /* XP2 assembly
    0x2c94200: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c94204: jmp    1f9dc20 <GameCore::Cache::Unit::GreatPerson::Fill(GameCore::Unit::GreatPerson const*, GameCore::UnitGreatPerson::Reflection::Variants1*)@plt>
    */
    throw "TODO: reconstruct 0x2c94200";
}
// XP2 pending 0x2c941c0
void GameCore::Exports::UnitGreatPerson::Destroy() {
    /* XP2 assembly
    0x2c941c0: jmp    1fa61b0 <GameCore::Exports::UnitGreatPerson::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c941c0";
}
// XP2 pending 0x2c94250
unsigned int GameCore::Exports::UnitGreatPerson::IncrementReference() {
    /* XP2 assembly
    0x2c94250: mov    eax,DWORD PTR [rdi+0x10]
    0x2c94253: add    eax,0x1
    0x2c94256: mov    DWORD PTR [rdi+0x10],eax
    0x2c94259: ret
    */
    throw "TODO: reconstruct 0x2c94250";
}
// XP2 pending 0x2c94260
unsigned int GameCore::Exports::UnitGreatPerson::DecrementReference() {
    /* XP2 assembly
    0x2c94260: mov    eax,DWORD PTR [rdi+0x10]
    0x2c94263: cmp    eax,0x1
    0x2c94266: jne    2c94275
    0x2c94268: push   rax
    0x2c94269: call   1f92090 <GameCore::Exports::UnitGreatPerson::operator delete(void*)@plt>
    0x2c9426e: xor    eax,eax
    0x2c94270: add    rsp,0x8
    0x2c94274: ret
    0x2c94275: add    eax,0xffffffff
    0x2c94278: mov    DWORD PTR [rdi+0x10],eax
    0x2c9427b: ret
    */
    throw "TODO: reconstruct 0x2c94260";
}
// XP2 pending 0x2c94100
void GameCore::Exports::UnitGreatPerson::operator delete(void * p) {
    /* XP2 assembly
    0x2c94100: push   rax
    0x2c94101: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c94106: pop    rax
    0x2c94107: ret
    0x2c94108: mov    rdi,rax
    0x2c9410b: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c94100";
}
// XP2 pending 0x2c94110
void * GameCore::Exports::UnitGreatPerson::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c94110: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c94110";
}
#endif // XP2 scaffold
