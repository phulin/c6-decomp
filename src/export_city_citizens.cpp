
#if 0 // XP2 scaffold
// GameCore::Exports::CityCitizens
// XP2 pending 0x2c7b0a0
GameCore::Exports::CityCitizens::CityCitizens(GameCore::City::Citizens * pkCityCitizens) {
    /* XP2 assembly
    0x2c7b0a0: push   r14
    0x2c7b0a2: push   rbx
    0x2c7b0a3: push   rax
    0x2c7b0a4: mov    r14,rsi
    0x2c7b0a7: mov    rbx,rdi
    0x2c7b0aa: call   1e757c0 <GameCore::Interfaces::ICityCitizens1::ICityCitizens1()@plt>
    0x2c7b0af: mov    rax,QWORD PTR [rip+0xe8e262]        # 3b09318 <vtable for GameCore::Exports::CityCitizens+0x1dfe8>
    0x2c7b0b6: add    rax,0x10
    0x2c7b0ba: mov    QWORD PTR [rbx],rax
    0x2c7b0bd: mov    QWORD PTR [rbx+0x8],r14
    0x2c7b0c1: mov    QWORD PTR [rbx+0x10],0x0
    0x2c7b0c9: mov    DWORD PTR [rbx+0x18],0x1
    0x2c7b0d0: add    rsp,0x8
    0x2c7b0d4: pop    rbx
    0x2c7b0d5: pop    r14
    0x2c7b0d7: ret
    */
    throw "TODO: reconstruct 0x2c7b0a0";
}
// XP2 pending 0x2c7b0e0
GameCore::Exports::CityCitizens::CityCitizens(const GameCore::Cache::City::Citizens * pkCityCitizens) {
    /* XP2 assembly
    0x2c7b0e0: push   r14
    0x2c7b0e2: push   rbx
    0x2c7b0e3: push   rax
    0x2c7b0e4: mov    r14,rsi
    0x2c7b0e7: mov    rbx,rdi
    0x2c7b0ea: call   1e757c0 <GameCore::Interfaces::ICityCitizens1::ICityCitizens1()@plt>
    0x2c7b0ef: mov    rax,QWORD PTR [rip+0xe8e222]        # 3b09318 <vtable for GameCore::Exports::CityCitizens+0x1dfe8>
    0x2c7b0f6: add    rax,0x10
    0x2c7b0fa: mov    QWORD PTR [rbx],rax
    0x2c7b0fd: mov    QWORD PTR [rbx+0x8],0x0
    0x2c7b105: mov    QWORD PTR [rbx+0x10],r14
    0x2c7b109: mov    DWORD PTR [rbx+0x18],0x1
    0x2c7b110: add    rsp,0x8
    0x2c7b114: pop    rbx
    0x2c7b115: pop    r14
    0x2c7b117: ret
    */
    throw "TODO: reconstruct 0x2c7b0e0";
}
// XP2 pending 0x2c7b120
GameCore::Exports::CityCitizens::~CityCitizens() {
    /* XP2 assembly
    0x2c7b120: ret
    */
    throw "TODO: reconstruct 0x2c7b120";
}
// XP2 pending 0x2c7b130
void * GameCore::Exports::CityCitizens::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c7b130: push   r15
    0x2c7b132: push   r14
    0x2c7b134: push   rbx
    0x2c7b135: mov    r15,rdx
    0x2c7b138: mov    rbx,rsi
    0x2c7b13b: mov    r14,rdi
    0x2c7b13e: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c7b143: mov    rcx,rdx
    0x2c7b146: mov    rdi,rbx
    0x2c7b149: mov    rsi,r15
    0x2c7b14c: mov    rdx,rax
    0x2c7b14f: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c7b154: test   al,al
    0x2c7b156: jne    2c7b172
    0x2c7b158: call   1f218d0 <GameCore::Interfaces::ICityCitizens1::GetInterfaceId()@plt>
    0x2c7b15d: mov    rcx,rdx
    0x2c7b160: mov    rdi,rbx
    0x2c7b163: mov    rsi,r15
    0x2c7b166: mov    rdx,rax
    0x2c7b169: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c7b16e: test   al,al
    0x2c7b170: je     2c7b17c
    0x2c7b172: mov    rdi,r14
    0x2c7b175: call   1f21ef0 <GameCore::Exports::CityCitizens::IncrementReference()@plt>
    0x2c7b17a: jmp    2c7b17f
    0x2c7b17c: xor    r14d,r14d
    0x2c7b17f: mov    rax,r14
    0x2c7b182: pop    rbx
    0x2c7b183: pop    r14
    0x2c7b185: pop    r15
    0x2c7b187: ret
    */
    throw "TODO: reconstruct 0x2c7b130";
}
// XP2 pending 0x2c7b1a0
bool GameCore::Exports::CityCitizens::IsPlotWorked(const GameCore::PlotCoord & kLocation) const {
    /* XP2 assembly
    0x2c7b1a0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7b1a4: test   rax,rax
    0x2c7b1a7: je     2c7b1b1
    0x2c7b1a9: mov    rdi,rax
    0x2c7b1ac: jmp    1f118a0 <GameCore::City::Citizens::IsPlotWorked(GameCore::PlotCoord const&) const@plt>
    0x2c7b1b1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7b1b5: jmp    1e6b6f0 <GameCore::Cache::City::Citizens::IsPlotWorked(GameCore::PlotCoord const&) const@plt>
    */
    throw "TODO: reconstruct 0x2c7b1a0";
}
// XP2 pending 0x2c7b1c0
void GameCore::Exports::CityCitizens::FillCache(GameCore::CityCitizens::Reflection::Constants1 * pkData) {
    /* XP2 assembly
    0x2c7b1c0: ret
    */
    throw "TODO: reconstruct 0x2c7b1c0";
}
// XP2 pending 0x2c7b1d0
void GameCore::Exports::CityCitizens::FillCache(GameCore::CityCitizens::Reflection::Variants1 * pkData, bool bOnlyChanged) {
    /* XP2 assembly
    0x2c7b1d0: ret
    */
    throw "TODO: reconstruct 0x2c7b1d0";
}
// XP2 pending 0x2c7b190
void GameCore::Exports::CityCitizens::Destroy() {
    /* XP2 assembly
    0x2c7b190: jmp    1e26320 <GameCore::Exports::CityCitizens::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c7b190";
}
// XP2 pending 0x2c7b220
unsigned int GameCore::Exports::CityCitizens::IncrementReference() {
    /* XP2 assembly
    0x2c7b220: mov    eax,DWORD PTR [rdi+0x18]
    0x2c7b223: add    eax,0x1
    0x2c7b226: mov    DWORD PTR [rdi+0x18],eax
    0x2c7b229: ret
    */
    throw "TODO: reconstruct 0x2c7b220";
}
// XP2 pending 0x2c7b230
unsigned int GameCore::Exports::CityCitizens::DecrementReference() {
    /* XP2 assembly
    0x2c7b230: mov    eax,DWORD PTR [rdi+0x18]
    0x2c7b233: cmp    eax,0x1
    0x2c7b236: jne    2c7b245
    0x2c7b238: push   rax
    0x2c7b239: call   1e64530 <GameCore::Exports::CityCitizens::operator delete(void*)@plt>
    0x2c7b23e: xor    eax,eax
    0x2c7b240: add    rsp,0x8
    0x2c7b244: ret
    0x2c7b245: add    eax,0xffffffff
    0x2c7b248: mov    DWORD PTR [rdi+0x18],eax
    0x2c7b24b: ret
    */
    throw "TODO: reconstruct 0x2c7b230";
}
// XP2 pending 0x2c7b080
void GameCore::Exports::CityCitizens::operator delete(void * p) {
    /* XP2 assembly
    0x2c7b080: push   rax
    0x2c7b081: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c7b086: pop    rax
    0x2c7b087: ret
    0x2c7b088: mov    rdi,rax
    0x2c7b08b: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c7b080";
}
// XP2 pending 0x2c7b090
void * GameCore::Exports::CityCitizens::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c7b090: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c7b090";
}
#endif // XP2 scaffold
