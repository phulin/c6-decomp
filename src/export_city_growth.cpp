
#if 0 // XP2 scaffold
// GameCore::Exports::CityGrowth
// XP2 pending 0x2c7bcd0
GameCore::Exports::CityGrowth::CityGrowth(GameCore::City::Growth * pkGrowth) {
    /* XP2 assembly
    0x2c7bcd0: push   r14
    0x2c7bcd2: push   rbx
    0x2c7bcd3: push   rax
    0x2c7bcd4: mov    r14,rsi
    0x2c7bcd7: mov    rbx,rdi
    0x2c7bcda: call   1fadd80 <GameCore::Interfaces::ICityGrowth1::ICityGrowth1()@plt>
    0x2c7bcdf: mov    rax,QWORD PTR [rip+0xe8fc5a]        # 3b0b940 <vtable for GameCore::Exports::CityGrowth+0x20280>
    0x2c7bce6: add    rax,0x10
    0x2c7bcea: mov    QWORD PTR [rbx],rax
    0x2c7bced: mov    QWORD PTR [rbx+0x8],r14
    0x2c7bcf1: mov    QWORD PTR [rbx+0x10],0x0
    0x2c7bcf9: mov    DWORD PTR [rbx+0x18],0x1
    0x2c7bd00: add    rsp,0x8
    0x2c7bd04: pop    rbx
    0x2c7bd05: pop    r14
    0x2c7bd07: ret
    */
    throw "TODO: reconstruct 0x2c7bcd0";
}
// XP2 pending 0x2c7bd10
GameCore::Exports::CityGrowth::CityGrowth(const GameCore::Cache::City::Growth * pkGrowth) {
    /* XP2 assembly
    0x2c7bd10: push   r14
    0x2c7bd12: push   rbx
    0x2c7bd13: push   rax
    0x2c7bd14: mov    r14,rsi
    0x2c7bd17: mov    rbx,rdi
    0x2c7bd1a: call   1fadd80 <GameCore::Interfaces::ICityGrowth1::ICityGrowth1()@plt>
    0x2c7bd1f: mov    rax,QWORD PTR [rip+0xe8fc1a]        # 3b0b940 <vtable for GameCore::Exports::CityGrowth+0x20280>
    0x2c7bd26: add    rax,0x10
    0x2c7bd2a: mov    QWORD PTR [rbx],rax
    0x2c7bd2d: mov    QWORD PTR [rbx+0x8],0x0
    0x2c7bd35: mov    QWORD PTR [rbx+0x10],r14
    0x2c7bd39: mov    DWORD PTR [rbx+0x18],0x1
    0x2c7bd40: add    rsp,0x8
    0x2c7bd44: pop    rbx
    0x2c7bd45: pop    r14
    0x2c7bd47: ret
    */
    throw "TODO: reconstruct 0x2c7bd10";
}
// XP2 pending 0x2c7bd50
GameCore::Exports::CityGrowth::~CityGrowth() {
    /* XP2 assembly
    0x2c7bd50: ret
    */
    throw "TODO: reconstruct 0x2c7bd50";
}
// XP2 pending 0x2c7bd60
void * GameCore::Exports::CityGrowth::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c7bd60: push   r15
    0x2c7bd62: push   r14
    0x2c7bd64: push   rbx
    0x2c7bd65: mov    r15,rdx
    0x2c7bd68: mov    rbx,rsi
    0x2c7bd6b: mov    r14,rdi
    0x2c7bd6e: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c7bd73: mov    rcx,rdx
    0x2c7bd76: mov    rdi,rbx
    0x2c7bd79: mov    rsi,r15
    0x2c7bd7c: mov    rdx,rax
    0x2c7bd7f: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c7bd84: test   al,al
    0x2c7bd86: jne    2c7bda2
    0x2c7bd88: call   1f85950 <GameCore::Interfaces::ICityGrowth1::GetInterfaceId()@plt>
    0x2c7bd8d: mov    rcx,rdx
    0x2c7bd90: mov    rdi,rbx
    0x2c7bd93: mov    rsi,r15
    0x2c7bd96: mov    rdx,rax
    0x2c7bd99: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c7bd9e: test   al,al
    0x2c7bda0: je     2c7bdac
    0x2c7bda2: mov    rdi,r14
    0x2c7bda5: call   1ea38e0 <GameCore::Exports::CityGrowth::IncrementReference()@plt>
    0x2c7bdaa: jmp    2c7bdaf
    0x2c7bdac: xor    r14d,r14d
    0x2c7bdaf: mov    rax,r14
    0x2c7bdb2: pop    rbx
    0x2c7bdb3: pop    r14
    0x2c7bdb5: pop    r15
    0x2c7bdb7: ret
    */
    throw "TODO: reconstruct 0x2c7bd60";
}
// XP2 pending 0x2c7bdd0
void GameCore::Exports::CityGrowth::FillCache(GameCore::CityGrowth::Reflection::Constants1 * pkData) {
    /* XP2 assembly
    0x2c7bdd0: ret
    */
    throw "TODO: reconstruct 0x2c7bdd0";
}
// XP2 pending 0x2c7bde0
void GameCore::Exports::CityGrowth::FillCache(GameCore::CityGrowth::Reflection::Variants1 * pkData, bool bOnlyChanged) {
    /* XP2 assembly
    0x2c7bde0: ret
    */
    throw "TODO: reconstruct 0x2c7bde0";
}
// XP2 pending 0x2c7bdc0
void GameCore::Exports::CityGrowth::Destroy() {
    /* XP2 assembly
    0x2c7bdc0: jmp    1ed9930 <GameCore::Exports::CityGrowth::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c7bdc0";
}
// XP2 pending 0x2c7be30
unsigned int GameCore::Exports::CityGrowth::IncrementReference() {
    /* XP2 assembly
    0x2c7be30: mov    eax,DWORD PTR [rdi+0x18]
    0x2c7be33: add    eax,0x1
    0x2c7be36: mov    DWORD PTR [rdi+0x18],eax
    0x2c7be39: ret
    */
    throw "TODO: reconstruct 0x2c7be30";
}
// XP2 pending 0x2c7be40
unsigned int GameCore::Exports::CityGrowth::DecrementReference() {
    /* XP2 assembly
    0x2c7be40: mov    eax,DWORD PTR [rdi+0x18]
    0x2c7be43: cmp    eax,0x1
    0x2c7be46: jne    2c7be55
    0x2c7be48: push   rax
    0x2c7be49: call   1f292c0 <GameCore::Exports::CityGrowth::operator delete(void*)@plt>
    0x2c7be4e: xor    eax,eax
    0x2c7be50: add    rsp,0x8
    0x2c7be54: ret
    0x2c7be55: add    eax,0xffffffff
    0x2c7be58: mov    DWORD PTR [rdi+0x18],eax
    0x2c7be5b: ret
    */
    throw "TODO: reconstruct 0x2c7be40";
}
// XP2 pending 0x2c7bcb0
void GameCore::Exports::CityGrowth::operator delete(void * p) {
    /* XP2 assembly
    0x2c7bcb0: push   rax
    0x2c7bcb1: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c7bcb6: pop    rax
    0x2c7bcb7: ret
    0x2c7bcb8: mov    rdi,rax
    0x2c7bcbb: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c7bcb0";
}
// XP2 pending 0x2c7bcc0
void * GameCore::Exports::CityGrowth::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c7bcc0: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c7bcc0";
}
#endif // XP2 scaffold
