
#if 0 // XP2 scaffold
// GameCore::Exports::CityCulture
// XP2 pending 0x2c7b5e0
GameCore::Exports::CityCulture::CityCulture(GameCore::City::Culture * pkCulture) {
    /* XP2 assembly
    0x2c7b5e0: push   r14
    0x2c7b5e2: push   rbx
    0x2c7b5e3: push   rax
    0x2c7b5e4: mov    r14,rsi
    0x2c7b5e7: mov    rbx,rdi
    0x2c7b5ea: call   1fb2050 <GameCore::Interfaces::ICityCulture1::ICityCulture1()@plt>
    0x2c7b5ef: mov    rax,QWORD PTR [rip+0xe9f6e2]        # 3b1acd8 <vtable for GameCore::Exports::CityCulture+0x2f858>
    0x2c7b5f6: add    rax,0x10
    0x2c7b5fa: mov    QWORD PTR [rbx],rax
    0x2c7b5fd: mov    QWORD PTR [rbx+0x8],r14
    0x2c7b601: mov    QWORD PTR [rbx+0x10],0x0
    0x2c7b609: mov    DWORD PTR [rbx+0x18],0x1
    0x2c7b610: add    rsp,0x8
    0x2c7b614: pop    rbx
    0x2c7b615: pop    r14
    0x2c7b617: ret
    */
    throw "TODO: reconstruct 0x2c7b5e0";
}
// XP2 pending 0x2c7b620
GameCore::Exports::CityCulture::CityCulture(const GameCore::Cache::City::Culture * pkCulture) {
    /* XP2 assembly
    0x2c7b620: push   r14
    0x2c7b622: push   rbx
    0x2c7b623: push   rax
    0x2c7b624: mov    r14,rsi
    0x2c7b627: mov    rbx,rdi
    0x2c7b62a: call   1fb2050 <GameCore::Interfaces::ICityCulture1::ICityCulture1()@plt>
    0x2c7b62f: mov    rax,QWORD PTR [rip+0xe9f6a2]        # 3b1acd8 <vtable for GameCore::Exports::CityCulture+0x2f858>
    0x2c7b636: add    rax,0x10
    0x2c7b63a: mov    QWORD PTR [rbx],rax
    0x2c7b63d: mov    QWORD PTR [rbx+0x8],0x0
    0x2c7b645: mov    QWORD PTR [rbx+0x10],r14
    0x2c7b649: mov    DWORD PTR [rbx+0x18],0x1
    0x2c7b650: add    rsp,0x8
    0x2c7b654: pop    rbx
    0x2c7b655: pop    r14
    0x2c7b657: ret
    */
    throw "TODO: reconstruct 0x2c7b620";
}
// XP2 pending 0x2c7b660
GameCore::Exports::CityCulture::~CityCulture() {
    /* XP2 assembly
    0x2c7b660: ret
    */
    throw "TODO: reconstruct 0x2c7b660";
}
// XP2 pending 0x2c7b670
void * GameCore::Exports::CityCulture::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c7b670: push   r15
    0x2c7b672: push   r14
    0x2c7b674: push   rbx
    0x2c7b675: mov    r15,rdx
    0x2c7b678: mov    rbx,rsi
    0x2c7b67b: mov    r14,rdi
    0x2c7b67e: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c7b683: mov    rcx,rdx
    0x2c7b686: mov    rdi,rbx
    0x2c7b689: mov    rsi,r15
    0x2c7b68c: mov    rdx,rax
    0x2c7b68f: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c7b694: test   al,al
    0x2c7b696: jne    2c7b6b2
    0x2c7b698: call   1ef8af0 <GameCore::Interfaces::ICityCulture1::GetInterfaceId()@plt>
    0x2c7b69d: mov    rcx,rdx
    0x2c7b6a0: mov    rdi,rbx
    0x2c7b6a3: mov    rsi,r15
    0x2c7b6a6: mov    rdx,rax
    0x2c7b6a9: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c7b6ae: test   al,al
    0x2c7b6b0: je     2c7b6bc
    0x2c7b6b2: mov    rdi,r14
    0x2c7b6b5: call   1e0b0c0 <GameCore::Exports::CityCulture::IncrementReference()@plt>
    0x2c7b6ba: jmp    2c7b6bf
    0x2c7b6bc: xor    r14d,r14d
    0x2c7b6bf: mov    rax,r14
    0x2c7b6c2: pop    rbx
    0x2c7b6c3: pop    r14
    0x2c7b6c5: pop    r15
    0x2c7b6c7: ret
    */
    throw "TODO: reconstruct 0x2c7b670";
}
// XP2 pending 0x2c7b6e0
void GameCore::Exports::CityCulture::FillCache(GameCore::CityCulture::Reflection::Constants1 * pkData) {
    /* XP2 assembly
    0x2c7b6e0: ret
    */
    throw "TODO: reconstruct 0x2c7b6e0";
}
// XP2 pending 0x2c7b6f0
void GameCore::Exports::CityCulture::FillCache(GameCore::CityCulture::Reflection::Variants1 * pkData, bool bOnlyChanged) {
    /* XP2 assembly
    0x2c7b6f0: ret
    */
    throw "TODO: reconstruct 0x2c7b6f0";
}
// XP2 pending 0x2c7b6d0
void GameCore::Exports::CityCulture::Destroy() {
    /* XP2 assembly
    0x2c7b6d0: jmp    1efa600 <GameCore::Exports::CityCulture::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c7b6d0";
}
// XP2 pending 0x2c7b740
unsigned int GameCore::Exports::CityCulture::IncrementReference() {
    /* XP2 assembly
    0x2c7b740: mov    eax,DWORD PTR [rdi+0x18]
    0x2c7b743: add    eax,0x1
    0x2c7b746: mov    DWORD PTR [rdi+0x18],eax
    0x2c7b749: ret
    */
    throw "TODO: reconstruct 0x2c7b740";
}
// XP2 pending 0x2c7b750
unsigned int GameCore::Exports::CityCulture::DecrementReference() {
    /* XP2 assembly
    0x2c7b750: mov    eax,DWORD PTR [rdi+0x18]
    0x2c7b753: cmp    eax,0x1
    0x2c7b756: jne    2c7b765
    0x2c7b758: push   rax
    0x2c7b759: call   1f136f0 <GameCore::Exports::CityCulture::operator delete(void*)@plt>
    0x2c7b75e: xor    eax,eax
    0x2c7b760: add    rsp,0x8
    0x2c7b764: ret
    0x2c7b765: add    eax,0xffffffff
    0x2c7b768: mov    DWORD PTR [rdi+0x18],eax
    0x2c7b76b: ret
    */
    throw "TODO: reconstruct 0x2c7b750";
}
// XP2 pending 0x2c7b5c0
void GameCore::Exports::CityCulture::operator delete(void * p) {
    /* XP2 assembly
    0x2c7b5c0: push   rax
    0x2c7b5c1: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c7b5c6: pop    rax
    0x2c7b5c7: ret
    0x2c7b5c8: mov    rdi,rax
    0x2c7b5cb: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c7b5c0";
}
// XP2 pending 0x2c7b5d0
void * GameCore::Exports::CityCulture::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c7b5d0: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c7b5d0";
}
#endif // XP2 scaffold
