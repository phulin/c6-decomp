
#if 0 // XP2 scaffold
// GameCore::Exports::FeatureLayout
// XP2 pending 0x2c85b30
GameCore::Exports::FeatureLayout::FeatureLayout(GameCore::Map::FeatureLayout * pkFeatureLayout) {
    /* XP2 assembly
    0x2c85b30: push   r14
    0x2c85b32: push   rbx
    0x2c85b33: push   rax
    0x2c85b34: mov    r14,rsi
    0x2c85b37: mov    rbx,rdi
    0x2c85b3a: call   1f4b600 <GameCore::Interfaces::IFeatureLayout1::IFeatureLayout1()@plt>
    0x2c85b3f: mov    rax,QWORD PTR [rip+0xe8d19a]        # 3b12ce0 <vtable for GameCore::Exports::FeatureLayout+0x25e40>
    0x2c85b46: add    rax,0x10
    0x2c85b4a: mov    QWORD PTR [rbx],rax
    0x2c85b4d: mov    QWORD PTR [rbx+0x8],r14
    0x2c85b51: mov    DWORD PTR [rbx+0x10],0x1
    0x2c85b58: add    rsp,0x8
    0x2c85b5c: pop    rbx
    0x2c85b5d: pop    r14
    0x2c85b5f: ret
    */
    throw "TODO: reconstruct 0x2c85b30";
}
// XP2 pending 0x2c85b60
GameCore::Exports::FeatureLayout::~FeatureLayout() {
    /* XP2 assembly
    0x2c85b60: ret
    */
    throw "TODO: reconstruct 0x2c85b60";
}
// XP2 pending 0x2c85b70
void * GameCore::Exports::FeatureLayout::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c85b70: push   r15
    0x2c85b72: push   r14
    0x2c85b74: push   rbx
    0x2c85b75: mov    r15,rdx
    0x2c85b78: mov    rbx,rsi
    0x2c85b7b: mov    r14,rdi
    0x2c85b7e: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c85b83: mov    rcx,rdx
    0x2c85b86: mov    rdi,rbx
    0x2c85b89: mov    rsi,r15
    0x2c85b8c: mov    rdx,rax
    0x2c85b8f: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c85b94: test   al,al
    0x2c85b96: jne    2c85bb2
    0x2c85b98: call   1eb3430 <GameCore::Interfaces::IFeatureLayout1::GetInterfaceId()@plt>
    0x2c85b9d: mov    rcx,rdx
    0x2c85ba0: mov    rdi,rbx
    0x2c85ba3: mov    rsi,r15
    0x2c85ba6: mov    rdx,rax
    0x2c85ba9: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c85bae: test   al,al
    0x2c85bb0: je     2c85bbc
    0x2c85bb2: mov    rdi,r14
    0x2c85bb5: call   1e39960 <GameCore::Exports::FeatureLayout::IncrementReference()@plt>
    0x2c85bba: jmp    2c85bbf
    0x2c85bbc: xor    r14d,r14d
    0x2c85bbf: mov    rax,r14
    0x2c85bc2: pop    rbx
    0x2c85bc3: pop    r14
    0x2c85bc5: pop    r15
    0x2c85bc7: ret
    */
    throw "TODO: reconstruct 0x2c85b70";
}
// XP2 pending 0x2c85be0
const uint16 * GameCore::Exports::FeatureLayout::GetPlots() const {
    /* XP2 assembly
    0x2c85be0: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c85be4: test   rdi,rdi
    0x2c85be7: je     2c85bf8
    0x2c85be9: push   rax
    0x2c85bea: call   1f9d2b0 <GameCore::Map::FeatureLayout::GetPlots() const@plt>
    0x2c85bef: mov    rdi,rax
    0x2c85bf2: pop    rax
    0x2c85bf3: jmp    1e651a0 <eastl::vector<unsigned short, eastl::allocator>::data() const@plt>
    0x2c85bf8: xor    eax,eax
    0x2c85bfa: ret
    */
    throw "TODO: reconstruct 0x2c85be0";
}
// XP2 pending 0x2c85c00
uint GameCore::Exports::FeatureLayout::GetPlotCount() const {
    /* XP2 assembly
    0x2c85c00: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c85c04: test   rdi,rdi
    0x2c85c07: je     2c85c18
    0x2c85c09: push   rax
    0x2c85c0a: call   1f9d2b0 <GameCore::Map::FeatureLayout::GetPlots() const@plt>
    0x2c85c0f: mov    rdi,rax
    0x2c85c12: pop    rax
    0x2c85c13: jmp    1e67300 <eastl::vector<unsigned short, eastl::allocator>::size() const@plt>
    0x2c85c18: xor    eax,eax
    0x2c85c1a: ret
    */
    throw "TODO: reconstruct 0x2c85c00";
}
// XP2 pending 0x2c85c20
uint GameCore::Exports::FeatureLayout::GetLowestPlotIndex() const {
    /* XP2 assembly
    0x2c85c20: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c85c24: test   rdi,rdi
    0x2c85c27: je     2c85c2e
    0x2c85c29: jmp    1e45200 <GameCore::Map::FeatureLayout::GetLowestPlotIndex() const@plt>
    0x2c85c2e: mov    eax,0xffffffff
    0x2c85c33: ret
    */
    throw "TODO: reconstruct 0x2c85c20";
}
// XP2 pending 0x2c85bd0
void GameCore::Exports::FeatureLayout::Destroy() {
    /* XP2 assembly
    0x2c85bd0: jmp    1f01bb0 <GameCore::Exports::FeatureLayout::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c85bd0";
}
// XP2 pending 0x2c85c80
unsigned int GameCore::Exports::FeatureLayout::IncrementReference() {
    /* XP2 assembly
    0x2c85c80: mov    eax,DWORD PTR [rdi+0x10]
    0x2c85c83: add    eax,0x1
    0x2c85c86: mov    DWORD PTR [rdi+0x10],eax
    0x2c85c89: ret
    */
    throw "TODO: reconstruct 0x2c85c80";
}
// XP2 pending 0x2c85c90
unsigned int GameCore::Exports::FeatureLayout::DecrementReference() {
    /* XP2 assembly
    0x2c85c90: mov    eax,DWORD PTR [rdi+0x10]
    0x2c85c93: cmp    eax,0x1
    0x2c85c96: jne    2c85ca5
    0x2c85c98: push   rax
    0x2c85c99: call   1fb0bf0 <GameCore::Exports::FeatureLayout::operator delete(void*)@plt>
    0x2c85c9e: xor    eax,eax
    0x2c85ca0: add    rsp,0x8
    0x2c85ca4: ret
    0x2c85ca5: add    eax,0xffffffff
    0x2c85ca8: mov    DWORD PTR [rdi+0x10],eax
    0x2c85cab: ret
    */
    throw "TODO: reconstruct 0x2c85c90";
}
// XP2 pending 0x2c85b10
void GameCore::Exports::FeatureLayout::operator delete(void * p) {
    /* XP2 assembly
    0x2c85b10: push   rax
    0x2c85b11: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c85b16: pop    rax
    0x2c85b17: ret
    0x2c85b18: mov    rdi,rax
    0x2c85b1b: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c85b10";
}
// XP2 pending 0x2c85b20
void * GameCore::Exports::FeatureLayout::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c85b20: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c85b20";
}
#endif // XP2 scaffold
