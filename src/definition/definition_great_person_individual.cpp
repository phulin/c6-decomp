
#if 0 // XP2 scaffold
// GameCore::Definition::GreatPersonIndividual
// XP2 pending 0x2237c20
GameCore::Definition::GreatPersonIndividual::GreatPersonIndividual() {
    /* XP2 assembly
    0x2237c20: push   rbp
    0x2237c21: push   r15
    0x2237c23: push   r14
    0x2237c25: push   r13
    0x2237c27: push   r12
    0x2237c29: push   rbx
    0x2237c2a: sub    rsp,0x68
    0x2237c2e: mov    rbx,rdi
    0x2237c31: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2237c36: mov    rax,QWORD PTR [rip+0x18e4c33]        # 3b1c870 <vtable for GameCore::Definition::GreatPersonIndividual+0xf7208>
    0x2237c3d: add    rax,0x10
    0x2237c41: mov    QWORD PTR [rbx],rax
    0x2237c44: lea    rdi,[rbx+0x4c]
    0x2237c48: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2237c4d: lea    rdi,[rbx+0x54]
    0x2237c51: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2237c56: lea    rdi,[rbx+0x5c]
    0x2237c5a: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2237c5f: lea    rdi,[rbx+0x64]
    0x2237c63: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2237c68: lea    r14,[rbx+0x70]
    0x2237c6c: mov    rdi,r14
    0x2237c6f: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2237c74: lea    r15,[rbx+0x78]
    0x2237c78: mov    rdi,r15
    0x2237c7b: mov    QWORD PTR [rsp+0x60],r14
    0x2237c80: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2237c85: mov    rbp,rbx
    0x2237c88: sub    rbp,0xffffffffffffff80
    0x2237c8c: mov    rdi,rbp
    0x2237c8f: mov    QWORD PTR [rsp+0x58],r15
    0x2237c94: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2237c99: lea    r12,[rbx+0x88]
    0x2237ca0: mov    rdi,r12
    0x2237ca3: mov    QWORD PTR [rsp+0x50],rbp
    0x2237ca8: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2237cad: lea    r13,[rbx+0x90]
    0x2237cb4: mov    rdi,r13
    0x2237cb7: mov    QWORD PTR [rsp+0x48],r12
    0x2237cbc: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2237cc1: lea    rdi,[rbx+0x98]
    0x2237cc8: mov    QWORD PTR [rsp+0x38],rdi
    0x2237ccd: mov    QWORD PTR [rsp+0x40],r13
    0x2237cd2: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2237cd7: lea    rdi,[rbx+0xa8]
    0x2237cde: mov    QWORD PTR [rsp+0x30],rdi
    0x2237ce3: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2237ce8: lea    rdi,[rbx+0xb8]
    0x2237cef: mov    QWORD PTR [rsp+0x28],rdi
    0x2237cf4: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2237cf9: lea    rdi,[rbx+0xc8]
    0x2237d00: mov    QWORD PTR [rsp+0x20],rdi
    0x2237d05: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2237d0a: lea    rdi,[rbx+0xd8]
    0x2237d11: mov    QWORD PTR [rsp+0x18],rdi
    0x2237d16: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2237d1b: lea    rdi,[rbx+0xe8]
    0x2237d22: mov    QWORD PTR [rsp+0x10],rdi
    0x2237d27: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2237d2c: lea    rdi,[rbx+0xf8]
    0x2237d33: mov    QWORD PTR [rsp+0x8],rdi
    0x2237d38: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2237d3d: lea    r13,[rbx+0x108]
    0x2237d44: mov    rdi,r13
    0x2237d47: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2237d4c: lea    r14,[rbx+0x118]
    0x2237d53: mov    rdi,r14
    0x2237d56: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2237d5b: lea    r12,[rbx+0x128]
    0x2237d62: mov    rdi,r12
    0x2237d65: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2237d6a: lea    r15,[rbx+0x138]
    0x2237d71: mov    rdi,r15
    0x2237d74: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2237d79: lea    rdi,[rbx+0x148]
    0x2237d80: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2237d85: add    rbx,0x190
    0x2237d8c: mov    rdi,rbx
    0x2237d8f: add    rsp,0x68
    0x2237d93: pop    rbx
    0x2237d94: pop    r12
    0x2237d96: pop    r13
    0x2237d98: pop    r14
    0x2237d9a: pop    r15
    0x2237d9c: pop    rbp
    0x2237d9d: jmp    1eae810 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork>::DefinitionReferenceCollection()@plt>
    0x2237da2: mov    rbp,rax
    0x2237da5: mov    rdi,r15
    0x2237da8: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2237dad: jmp    2237db2
    0x2237daf: mov    rbp,rax
    0x2237db2: mov    rdi,r12
    0x2237db5: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2237dba: jmp    2237dbf
    0x2237dbc: mov    rbp,rax
    0x2237dbf: mov    rdi,r14
    0x2237dc2: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2237dc7: jmp    2237dcc
    0x2237dc9: mov    rbp,rax
    0x2237dcc: mov    rdi,r13
    0x2237dcf: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2237dd4: jmp    2237dd9
    0x2237dd6: mov    rbp,rax
    0x2237dd9: mov    rdi,QWORD PTR [rsp+0x8]
    0x2237dde: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2237de3: mov    rdi,QWORD PTR [rsp+0x10]
    0x2237de8: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2237ded: mov    rdi,QWORD PTR [rsp+0x18]
    0x2237df2: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2237df7: mov    rdi,QWORD PTR [rsp+0x20]
    0x2237dfc: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2237e01: mov    rdi,QWORD PTR [rsp+0x28]
    0x2237e06: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2237e0b: mov    rdi,QWORD PTR [rsp+0x30]
    0x2237e10: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2237e15: mov    rdi,QWORD PTR [rsp+0x38]
    0x2237e1a: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2237e1f: mov    rdi,QWORD PTR [rsp+0x40]
    0x2237e24: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2237e29: mov    rdi,QWORD PTR [rsp+0x48]
    0x2237e2e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2237e33: mov    rdi,QWORD PTR [rsp+0x50]
    0x2237e38: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2237e3d: mov    rdi,QWORD PTR [rsp+0x58]
    0x2237e42: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2237e47: mov    rdi,QWORD PTR [rsp+0x60]
    0x2237e4c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2237e51: mov    rdi,rbx
    0x2237e54: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2237e59: mov    rdi,rbp
    0x2237e5c: call   1f76d40 <_Unwind_Resume@plt>
    0x2237e61: mov    rbp,rax
    0x2237e64: jmp    2237de3
    0x2237e69: mov    rbp,rax
    0x2237e6c: jmp    2237ded
    0x2237e71: mov    rbp,rax
    0x2237e74: jmp    2237df7
    0x2237e76: mov    rbp,rax
    0x2237e79: jmp    2237e01
    0x2237e7b: mov    rbp,rax
    0x2237e7e: jmp    2237e0b
    0x2237e80: mov    rbp,rax
    0x2237e83: jmp    2237e15
    0x2237e85: mov    rbp,rax
    0x2237e88: jmp    2237e1f
    0x2237e8a: mov    rbp,rax
    0x2237e8d: jmp    2237e29
    0x2237e8f: mov    rbp,rax
    0x2237e92: jmp    2237e33
    0x2237e94: mov    rbp,rax
    0x2237e97: jmp    2237e3d
    0x2237e99: mov    rbp,rax
    0x2237e9c: jmp    2237e47
    0x2237e9e: mov    rbp,rax
    0x2237ea1: jmp    2237e51
    */
    throw "TODO: reconstruct 0x2237c20";
}
// XP2 pending 0x227cc60
GameCore::Definition::GreatPersonIndividual::~GreatPersonIndividual() {
    /* XP2 assembly
    0x227cc60: push   rbx
    0x227cc61: mov    rbx,rdi
    0x227cc64: mov    rax,QWORD PTR [rip+0x189fc05]        # 3b1c870 <vtable for GameCore::Definition::GreatPersonIndividual+0xf7208>
    0x227cc6b: add    rax,0x10
    0x227cc6f: mov    QWORD PTR [rbx],rax
    0x227cc72: lea    rdi,[rbx+0x190]
    0x227cc79: call   1f9c480 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork>::~DefinitionReferenceCollection()@plt>
    0x227cc7e: lea    rdi,[rbx+0x148]
    0x227cc85: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227cc8a: lea    rdi,[rbx+0x138]
    0x227cc91: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227cc96: lea    rdi,[rbx+0x128]
    0x227cc9d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227cca2: lea    rdi,[rbx+0x118]
    0x227cca9: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227ccae: lea    rdi,[rbx+0x108]
    0x227ccb5: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227ccba: lea    rdi,[rbx+0xf8]
    0x227ccc1: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227ccc6: lea    rdi,[rbx+0xe8]
    0x227cccd: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227ccd2: lea    rdi,[rbx+0xd8]
    0x227ccd9: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227ccde: lea    rdi,[rbx+0xc8]
    0x227cce5: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227ccea: lea    rdi,[rbx+0xb8]
    0x227ccf1: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227ccf6: lea    rdi,[rbx+0xa8]
    0x227ccfd: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227cd02: lea    rdi,[rbx+0x98]
    0x227cd09: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227cd0e: lea    rdi,[rbx+0x90]
    0x227cd15: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227cd1a: lea    rdi,[rbx+0x88]
    0x227cd21: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227cd26: mov    rdi,rbx
    0x227cd29: sub    rdi,0xffffffffffffff80
    0x227cd2d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227cd32: lea    rdi,[rbx+0x78]
    0x227cd36: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227cd3b: lea    rdi,[rbx+0x70]
    0x227cd3f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227cd44: mov    rdi,rbx
    0x227cd47: pop    rbx
    0x227cd48: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227cc60";
}
// XP2 pending 0x227cd50
GameCore::Definition::GreatPersonIndividual::~GreatPersonIndividual() {
    /* XP2 assembly
    0x227cd50: push   rbx
    0x227cd51: mov    rbx,rdi
    0x227cd54: call   1e39320 <GameCore::Definition::GreatPersonIndividual::~GreatPersonIndividual()@plt>
    0x227cd59: mov    rdi,rbx
    0x227cd5c: pop    rbx
    0x227cd5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227cd50";
}
// XP2 pending 0x228cce0
int32 GameCore::Definition::GreatPersonIndividual::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228cce0: mov    eax,DWORD PTR [rdi+0x10]
    0x228cce3: ret
    */
    throw "TODO: reconstruct 0x228cce0";
}
// XP2 pending 0x2237eb0
void GameCore::Definition::GreatPersonIndividual::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2237eb0: mov    DWORD PTR [rdi+0x10],esi
    0x2237eb3: ret
    */
    throw "TODO: reconstruct 0x2237eb0";
}
// XP2 pending 0x22d8020
void GameCore::Definition::GreatPersonIndividual::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22d8020: mov    DWORD PTR [rdi+0x14],esi
    0x22d8023: ret
    */
    throw "TODO: reconstruct 0x22d8020";
}
// XP2 pending 0x231c730
const char * GameCore::Definition::GreatPersonIndividual::GetTypeName() const {
    /* XP2 assembly
    0x231c730: add    rdi,0x88
    0x231c737: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231c730";
}
// XP2 pending 0x2237ec0
void GameCore::Definition::GreatPersonIndividual::SetActionCharges(int32 actionCharges) {
    /* XP2 assembly
    0x2237ec0: mov    DWORD PTR [rdi+0x48],esi
    0x2237ec3: ret
    */
    throw "TODO: reconstruct 0x2237ec0";
}
// XP2 pending 0x21fc5d0
void GameCore::Definition::GreatPersonIndividual::SetActionEffectTextOverride(const char * actionEffectTextOverride) {
    /* XP2 assembly
    0x21fc5d0: push   r15
    0x21fc5d2: push   r14
    0x21fc5d4: push   rbx
    0x21fc5d5: sub    rsp,0x10
    0x21fc5d9: mov    rbx,rsi
    0x21fc5dc: mov    r14,rdi
    0x21fc5df: test   rbx,rbx
    0x21fc5e2: je     21fc617
    0x21fc5e4: lea    r15,[rsp+0x8]
    0x21fc5e9: mov    rdi,r15
    0x21fc5ec: mov    rsi,rbx
    0x21fc5ef: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21fc5f4: lea    rdi,[r14+0x98]
    0x21fc5fb: mov    rsi,r15
    0x21fc5fe: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21fc603: lea    rdi,[rsp+0x8]
    0x21fc608: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fc60d: mov    rdi,rbx
    0x21fc610: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fc615: jmp    21fc625
    0x21fc617: lea    rdi,[r14+0x98]
    0x21fc61e: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21fc623: xor    eax,eax
    0x21fc625: mov    DWORD PTR [r14+0x20],eax
    0x21fc629: add    rsp,0x10
    0x21fc62d: pop    rbx
    0x21fc62e: pop    r14
    0x21fc630: pop    r15
    0x21fc632: ret
    0x21fc633: mov    rbx,rax
    0x21fc636: lea    rdi,[rsp+0x8]
    0x21fc63b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fc640: mov    rdi,rbx
    0x21fc643: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21fc5d0";
}
// XP2 pending 0x2237ed0
void GameCore::Definition::GreatPersonIndividual::SetIsActionEffectTileHighlighting(bool actionEffectTileHighlighting) {
    /* XP2 assembly
    0x2237ed0: mov    eax,DWORD PTR [rdi+0x158]
    0x2237ed6: and    eax,0xfffffffe
    0x2237ed9: or     eax,esi
    0x2237edb: mov    DWORD PTR [rdi+0x158],eax
    0x2237ee1: ret
    */
    throw "TODO: reconstruct 0x2237ed0";
}
// XP2 pending 0x21fc650
void GameCore::Definition::GreatPersonIndividual::SetActionNameTextOverride(const char * actionNameTextOverride) {
    /* XP2 assembly
    0x21fc650: push   r15
    0x21fc652: push   r14
    0x21fc654: push   rbx
    0x21fc655: sub    rsp,0x10
    0x21fc659: mov    rbx,rsi
    0x21fc65c: mov    r14,rdi
    0x21fc65f: test   rbx,rbx
    0x21fc662: je     21fc697
    0x21fc664: lea    r15,[rsp+0x8]
    0x21fc669: mov    rdi,r15
    0x21fc66c: mov    rsi,rbx
    0x21fc66f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21fc674: lea    rdi,[r14+0xa8]
    0x21fc67b: mov    rsi,r15
    0x21fc67e: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21fc683: lea    rdi,[rsp+0x8]
    0x21fc688: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fc68d: mov    rdi,rbx
    0x21fc690: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fc695: jmp    21fc6a5
    0x21fc697: lea    rdi,[r14+0xa8]
    0x21fc69e: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21fc6a3: xor    eax,eax
    0x21fc6a5: mov    DWORD PTR [r14+0x24],eax
    0x21fc6a9: add    rsp,0x10
    0x21fc6ad: pop    rbx
    0x21fc6ae: pop    r14
    0x21fc6b0: pop    r15
    0x21fc6b2: ret
    0x21fc6b3: mov    rbx,rax
    0x21fc6b6: lea    rdi,[rsp+0x8]
    0x21fc6bb: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fc6c0: mov    rdi,rbx
    0x21fc6c3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21fc650";
}
// XP2 pending 0x2237ef0
void GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresAdjacentBarbarianUnit(bool actionRequiresAdjacentBarbarianUnit) {
    /* XP2 assembly
    0x2237ef0: mov    eax,DWORD PTR [rdi+0x158]
    0x2237ef6: and    eax,0xfffffffd
    0x2237ef9: lea    eax,[rax+rsi*2]
    0x2237efc: mov    DWORD PTR [rdi+0x158],eax
    0x2237f02: ret
    */
    throw "TODO: reconstruct 0x2237ef0";
}
// XP2 pending 0x2237f10
void GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresAdjacentMountain(bool actionRequiresAdjacentMountain) {
    /* XP2 assembly
    0x2237f10: mov    eax,DWORD PTR [rdi+0x158]
    0x2237f16: and    eax,0xfffffffb
    0x2237f19: lea    eax,[rax+rsi*4]
    0x2237f1c: mov    DWORD PTR [rdi+0x158],eax
    0x2237f22: ret
    */
    throw "TODO: reconstruct 0x2237f10";
}
// XP2 pending 0x2237f30
void GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresAdjacentOwnedTile(bool actionRequiresAdjacentOwnedTile) {
    /* XP2 assembly
    0x2237f30: mov    eax,DWORD PTR [rdi+0x158]
    0x2237f36: and    eax,0xfffffff7
    0x2237f39: lea    eax,[rax+rsi*8]
    0x2237f3c: mov    DWORD PTR [rdi+0x158],eax
    0x2237f42: ret
    */
    throw "TODO: reconstruct 0x2237f30";
}
// XP2 pending 0x21fc6d0
void GameCore::Definition::GreatPersonIndividual::SetActionRequiresCityGreatWorkObjectType(const char * actionRequiresCityGreatWorkObjectType) {
    /* XP2 assembly
    0x21fc6d0: push   r15
    0x21fc6d2: push   r14
    0x21fc6d4: push   rbx
    0x21fc6d5: sub    rsp,0x10
    0x21fc6d9: mov    rbx,rsi
    0x21fc6dc: mov    r14,rdi
    0x21fc6df: test   rbx,rbx
    0x21fc6e2: je     21fc717
    0x21fc6e4: lea    r15,[rsp+0x8]
    0x21fc6e9: mov    rdi,r15
    0x21fc6ec: mov    rsi,rbx
    0x21fc6ef: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21fc6f4: lea    rdi,[r14+0xb8]
    0x21fc6fb: mov    rsi,r15
    0x21fc6fe: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21fc703: lea    rdi,[rsp+0x8]
    0x21fc708: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fc70d: mov    rdi,rbx
    0x21fc710: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fc715: jmp    21fc725
    0x21fc717: lea    rdi,[r14+0xb8]
    0x21fc71e: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21fc723: xor    eax,eax
    0x21fc725: mov    DWORD PTR [r14+0x28],eax
    0x21fc729: add    rsp,0x10
    0x21fc72d: pop    rbx
    0x21fc72e: pop    r14
    0x21fc730: pop    r15
    0x21fc732: ret
    0x21fc733: mov    rbx,rax
    0x21fc736: lea    rdi,[rsp+0x8]
    0x21fc73b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fc740: mov    rdi,rbx
    0x21fc743: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21fc6d0";
}
// XP2 pending 0x2237f50
void GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresCityStateTerritory(bool actionRequiresCityStateTerritory) {
    /* XP2 assembly
    0x2237f50: mov    eax,DWORD PTR [rdi+0x158]
    0x2237f56: shl    esi,0x4
    0x2237f59: and    eax,0xffffffef
    0x2237f5c: or     eax,esi
    0x2237f5e: mov    DWORD PTR [rdi+0x158],eax
    0x2237f64: ret
    */
    throw "TODO: reconstruct 0x2237f50";
}
// XP2 pending 0x21fc750
void GameCore::Definition::GreatPersonIndividual::SetActionRequiresCompletedDistrictType(const char * actionRequiresCompletedDistrictType) {
    /* XP2 assembly
    0x21fc750: push   r15
    0x21fc752: push   r14
    0x21fc754: push   rbx
    0x21fc755: sub    rsp,0x10
    0x21fc759: mov    rbx,rsi
    0x21fc75c: mov    r14,rdi
    0x21fc75f: test   rbx,rbx
    0x21fc762: je     21fc797
    0x21fc764: lea    r15,[rsp+0x8]
    0x21fc769: mov    rdi,r15
    0x21fc76c: mov    rsi,rbx
    0x21fc76f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21fc774: lea    rdi,[r14+0xc8]
    0x21fc77b: mov    rsi,r15
    0x21fc77e: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21fc783: lea    rdi,[rsp+0x8]
    0x21fc788: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fc78d: mov    rdi,rbx
    0x21fc790: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fc795: jmp    21fc7a5
    0x21fc797: lea    rdi,[r14+0xc8]
    0x21fc79e: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21fc7a3: xor    eax,eax
    0x21fc7a5: mov    DWORD PTR [r14+0x2c],eax
    0x21fc7a9: add    rsp,0x10
    0x21fc7ad: pop    rbx
    0x21fc7ae: pop    r14
    0x21fc7b0: pop    r15
    0x21fc7b2: ret
    0x21fc7b3: mov    rbx,rax
    0x21fc7b6: lea    rdi,[rsp+0x8]
    0x21fc7bb: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fc7c0: mov    rdi,rbx
    0x21fc7c3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21fc750";
}
// XP2 pending 0x2237f70
void GameCore::Definition::GreatPersonIndividual::SetActionRequiresEnemyMilitaryUnitWithinXTiles(const GameCore::Optional<int> & actionRequiresEnemyMilitaryUnitWithinXTiles) {
    /* XP2 assembly
    0x2237f70: add    rdi,0x4c
    0x2237f74: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    throw "TODO: reconstruct 0x2237f70";
}
// XP2 pending 0x2237f80
void GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresEnemyTerritory(bool actionRequiresEnemyTerritory) {
    /* XP2 assembly
    0x2237f80: mov    eax,DWORD PTR [rdi+0x158]
    0x2237f86: shl    esi,0x5
    0x2237f89: and    eax,0xffffffdf
    0x2237f8c: or     eax,esi
    0x2237f8e: mov    DWORD PTR [rdi+0x158],eax
    0x2237f94: ret
    */
    throw "TODO: reconstruct 0x2237f80";
}
// XP2 pending 0x2237fa0
void GameCore::Definition::GreatPersonIndividual::SetActionRequiresGoldCost(const GameCore::Optional<int> & actionRequiresGoldCost) {
    /* XP2 assembly
    0x2237fa0: add    rdi,0x54
    0x2237fa4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    throw "TODO: reconstruct 0x2237fa0";
}
// XP2 pending 0x2237fb0
void GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresIncompleteSpaceRaceProject(bool actionRequiresIncompleteSpaceRaceProject) {
    /* XP2 assembly
    0x2237fb0: mov    eax,DWORD PTR [rdi+0x158]
    0x2237fb6: shl    esi,0x6
    0x2237fb9: and    eax,0xffffffbf
    0x2237fbc: or     eax,esi
    0x2237fbe: mov    DWORD PTR [rdi+0x158],eax
    0x2237fc4: ret
    */
    throw "TODO: reconstruct 0x2237fb0";
}
// XP2 pending 0x2237fd0
void GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresIncompleteWonder(bool actionRequiresIncompleteWonder) {
    /* XP2 assembly
    0x2237fd0: mov    eax,0xffffff7f
    0x2237fd5: and    eax,DWORD PTR [rdi+0x158]
    0x2237fdb: shl    esi,0x7
    0x2237fde: or     eax,esi
    0x2237fe0: mov    DWORD PTR [rdi+0x158],eax
    0x2237fe6: ret
    */
    throw "TODO: reconstruct 0x2237fd0";
}
// XP2 pending 0x2237ff0
void GameCore::Definition::GreatPersonIndividual::SetActionRequiresLandMilitaryUnitWithinXTiles(const GameCore::Optional<int> & actionRequiresLandMilitaryUnitWithinXTiles) {
    /* XP2 assembly
    0x2237ff0: add    rdi,0x5c
    0x2237ff4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    throw "TODO: reconstruct 0x2237ff0";
}
// XP2 pending 0x21fc7d0
void GameCore::Definition::GreatPersonIndividual::SetActionRequiresMilitaryUnitDomain(const char * actionRequiresMilitaryUnitDomain) {
    /* XP2 assembly
    0x21fc7d0: push   r15
    0x21fc7d2: push   r14
    0x21fc7d4: push   rbx
    0x21fc7d5: sub    rsp,0x10
    0x21fc7d9: mov    rbx,rsi
    0x21fc7dc: mov    r14,rdi
    0x21fc7df: test   rbx,rbx
    0x21fc7e2: je     21fc817
    0x21fc7e4: lea    r15,[rsp+0x8]
    0x21fc7e9: mov    rdi,r15
    0x21fc7ec: mov    rsi,rbx
    0x21fc7ef: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21fc7f4: lea    rdi,[r14+0xd8]
    0x21fc7fb: mov    rsi,r15
    0x21fc7fe: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21fc803: lea    rdi,[rsp+0x8]
    0x21fc808: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fc80d: mov    rdi,rbx
    0x21fc810: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fc815: jmp    21fc825
    0x21fc817: lea    rdi,[r14+0xd8]
    0x21fc81e: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21fc823: xor    eax,eax
    0x21fc825: mov    DWORD PTR [r14+0x30],eax
    0x21fc829: add    rsp,0x10
    0x21fc82d: pop    rbx
    0x21fc82e: pop    r14
    0x21fc830: pop    r15
    0x21fc832: ret
    0x21fc833: mov    rbx,rax
    0x21fc836: lea    rdi,[rsp+0x8]
    0x21fc83b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fc840: mov    rdi,rbx
    0x21fc843: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21fc7d0";
}
// XP2 pending 0x21fc850
void GameCore::Definition::GreatPersonIndividual::SetActionRequiresMissingBuildingType(const char * actionRequiresMissingBuildingType) {
    /* XP2 assembly
    0x21fc850: push   r15
    0x21fc852: push   r14
    0x21fc854: push   rbx
    0x21fc855: sub    rsp,0x10
    0x21fc859: mov    rbx,rsi
    0x21fc85c: mov    r14,rdi
    0x21fc85f: test   rbx,rbx
    0x21fc862: je     21fc897
    0x21fc864: lea    r15,[rsp+0x8]
    0x21fc869: mov    rdi,r15
    0x21fc86c: mov    rsi,rbx
    0x21fc86f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21fc874: lea    rdi,[r14+0xe8]
    0x21fc87b: mov    rsi,r15
    0x21fc87e: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21fc883: lea    rdi,[rsp+0x8]
    0x21fc888: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fc88d: mov    rdi,rbx
    0x21fc890: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fc895: jmp    21fc8a5
    0x21fc897: lea    rdi,[r14+0xe8]
    0x21fc89e: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21fc8a3: xor    eax,eax
    0x21fc8a5: mov    DWORD PTR [r14+0x34],eax
    0x21fc8a9: add    rsp,0x10
    0x21fc8ad: pop    rbx
    0x21fc8ae: pop    r14
    0x21fc8b0: pop    r15
    0x21fc8b2: ret
    0x21fc8b3: mov    rbx,rax
    0x21fc8b6: lea    rdi,[rsp+0x8]
    0x21fc8bb: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fc8c0: mov    rdi,rbx
    0x21fc8c3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21fc850";
}
// XP2 pending 0x21fc8d0
void GameCore::Definition::GreatPersonIndividual::SetActionRequiresNearbyUnitWithTagA(const char * actionRequiresNearbyUnitWithTagA) {
    /* XP2 assembly
    0x21fc8d0: push   r14
    0x21fc8d2: push   rbx
    0x21fc8d3: push   rax
    0x21fc8d4: mov    rbx,rdi
    0x21fc8d7: test   rsi,rsi
    0x21fc8da: je     21fc909
    0x21fc8dc: mov    r14,rsp
    0x21fc8df: mov    rdi,r14
    0x21fc8e2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21fc8e7: add    rbx,0xf8
    0x21fc8ee: mov    rdi,rbx
    0x21fc8f1: mov    rsi,r14
    0x21fc8f4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21fc8f9: mov    rdi,rsp
    0x21fc8fc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fc901: add    rsp,0x8
    0x21fc905: pop    rbx
    0x21fc906: pop    r14
    0x21fc908: ret
    0x21fc909: add    rbx,0xf8
    0x21fc910: mov    rdi,rbx
    0x21fc913: add    rsp,0x8
    0x21fc917: pop    rbx
    0x21fc918: pop    r14
    0x21fc91a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21fc91f: mov    rbx,rax
    0x21fc922: mov    rdi,rsp
    0x21fc925: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fc92a: mov    rdi,rbx
    0x21fc92d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21fc8d0";
}
// XP2 pending 0x21fc940
void GameCore::Definition::GreatPersonIndividual::SetActionRequiresNearbyUnitWithTagB(const char * actionRequiresNearbyUnitWithTagB) {
    /* XP2 assembly
    0x21fc940: push   r14
    0x21fc942: push   rbx
    0x21fc943: push   rax
    0x21fc944: mov    rbx,rdi
    0x21fc947: test   rsi,rsi
    0x21fc94a: je     21fc979
    0x21fc94c: mov    r14,rsp
    0x21fc94f: mov    rdi,r14
    0x21fc952: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21fc957: add    rbx,0x108
    0x21fc95e: mov    rdi,rbx
    0x21fc961: mov    rsi,r14
    0x21fc964: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21fc969: mov    rdi,rsp
    0x21fc96c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fc971: add    rsp,0x8
    0x21fc975: pop    rbx
    0x21fc976: pop    r14
    0x21fc978: ret
    0x21fc979: add    rbx,0x108
    0x21fc980: mov    rdi,rbx
    0x21fc983: add    rsp,0x8
    0x21fc987: pop    rbx
    0x21fc988: pop    r14
    0x21fc98a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21fc98f: mov    rbx,rax
    0x21fc992: mov    rdi,rsp
    0x21fc995: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fc99a: mov    rdi,rbx
    0x21fc99d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21fc940";
}
// XP2 pending 0x2238000
void GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresNoMilitaryUnit(bool actionRequiresNoMilitaryUnit) {
    /* XP2 assembly
    0x2238000: mov    eax,0xfffffeff
    0x2238005: and    eax,DWORD PTR [rdi+0x158]
    0x223800b: shl    esi,0x8
    0x223800e: or     eax,esi
    0x2238010: mov    DWORD PTR [rdi+0x158],eax
    0x2238016: ret
    */
    throw "TODO: reconstruct 0x2238000";
}
// XP2 pending 0x2238020
void GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresNonHostileTerritory(bool actionRequiresNonHostileTerritory) {
    /* XP2 assembly
    0x2238020: mov    eax,0xfffffdff
    0x2238025: and    eax,DWORD PTR [rdi+0x158]
    0x223802b: shl    esi,0x9
    0x223802e: or     eax,esi
    0x2238030: mov    DWORD PTR [rdi+0x158],eax
    0x2238036: ret
    */
    throw "TODO: reconstruct 0x2238020";
}
// XP2 pending 0x21fc9b0
void GameCore::Definition::GreatPersonIndividual::SetActionRequiresOnOrAdjacentFeatureType(const char * actionRequiresOnOrAdjacentFeatureType) {
    /* XP2 assembly
    0x21fc9b0: push   r15
    0x21fc9b2: push   r14
    0x21fc9b4: push   rbx
    0x21fc9b5: sub    rsp,0x10
    0x21fc9b9: mov    rbx,rsi
    0x21fc9bc: mov    r14,rdi
    0x21fc9bf: test   rbx,rbx
    0x21fc9c2: je     21fc9f7
    0x21fc9c4: lea    r15,[rsp+0x8]
    0x21fc9c9: mov    rdi,r15
    0x21fc9cc: mov    rsi,rbx
    0x21fc9cf: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21fc9d4: lea    rdi,[r14+0x118]
    0x21fc9db: mov    rsi,r15
    0x21fc9de: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21fc9e3: lea    rdi,[rsp+0x8]
    0x21fc9e8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fc9ed: mov    rdi,rbx
    0x21fc9f0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fc9f5: jmp    21fca05
    0x21fc9f7: lea    rdi,[r14+0x118]
    0x21fc9fe: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21fca03: xor    eax,eax
    0x21fca05: mov    DWORD PTR [r14+0x38],eax
    0x21fca09: add    rsp,0x10
    0x21fca0d: pop    rbx
    0x21fca0e: pop    r14
    0x21fca10: pop    r15
    0x21fca12: ret
    0x21fca13: mov    rbx,rax
    0x21fca16: lea    rdi,[rsp+0x8]
    0x21fca1b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fca20: mov    rdi,rbx
    0x21fca23: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21fc9b0";
}
// XP2 pending 0x2238040
void GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresOnOrAdjacentNaturalWonder(bool actionRequiresOnOrAdjacentNaturalWonder) {
    /* XP2 assembly
    0x2238040: mov    eax,0xfffffbff
    0x2238045: and    eax,DWORD PTR [rdi+0x158]
    0x223804b: shl    esi,0xa
    0x223804e: or     eax,esi
    0x2238050: mov    DWORD PTR [rdi+0x158],eax
    0x2238056: ret
    */
    throw "TODO: reconstruct 0x2238040";
}
// XP2 pending 0x2238060
void GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresOwnedTile(bool actionRequiresOwnedTile) {
    /* XP2 assembly
    0x2238060: mov    eax,0xfffff7ff
    0x2238065: and    eax,DWORD PTR [rdi+0x158]
    0x223806b: shl    esi,0xb
    0x223806e: or     eax,esi
    0x2238070: mov    DWORD PTR [rdi+0x158],eax
    0x2238076: ret
    */
    throw "TODO: reconstruct 0x2238060";
}
// XP2 pending 0x2238080
void GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresPlayerRelicSlot(bool actionRequiresPlayerRelicSlot) {
    /* XP2 assembly
    0x2238080: mov    eax,0xffffefff
    0x2238085: and    eax,DWORD PTR [rdi+0x158]
    0x223808b: shl    esi,0xc
    0x223808e: or     eax,esi
    0x2238090: mov    DWORD PTR [rdi+0x158],eax
    0x2238096: ret
    */
    throw "TODO: reconstruct 0x2238080";
}
// XP2 pending 0x22380a0
void GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresSuzerainTerritory(bool actionRequiresSuzerainTerritory) {
    /* XP2 assembly
    0x22380a0: mov    eax,0xffffdfff
    0x22380a5: and    eax,DWORD PTR [rdi+0x158]
    0x22380ab: shl    esi,0xd
    0x22380ae: or     eax,esi
    0x22380b0: mov    DWORD PTR [rdi+0x158],eax
    0x22380b6: ret
    */
    throw "TODO: reconstruct 0x22380a0";
}
// XP2 pending 0x22380c0
void GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresUnitCanGainExperience(bool actionRequiresUnitCanGainExperience) {
    /* XP2 assembly
    0x22380c0: mov    eax,0xffffbfff
    0x22380c5: and    eax,DWORD PTR [rdi+0x158]
    0x22380cb: shl    esi,0xe
    0x22380ce: or     eax,esi
    0x22380d0: mov    DWORD PTR [rdi+0x158],eax
    0x22380d6: ret
    */
    throw "TODO: reconstruct 0x22380c0";
}
// XP2 pending 0x21fca30
void GameCore::Definition::GreatPersonIndividual::SetActionRequiresUnitMilitaryFormation(const char * actionRequiresUnitMilitaryFormation) {
    /* XP2 assembly
    0x21fca30: push   r15
    0x21fca32: push   r14
    0x21fca34: push   rbx
    0x21fca35: sub    rsp,0x10
    0x21fca39: mov    rbx,rsi
    0x21fca3c: mov    r14,rdi
    0x21fca3f: test   rbx,rbx
    0x21fca42: je     21fca77
    0x21fca44: lea    r15,[rsp+0x8]
    0x21fca49: mov    rdi,r15
    0x21fca4c: mov    rsi,rbx
    0x21fca4f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21fca54: lea    rdi,[r14+0x128]
    0x21fca5b: mov    rsi,r15
    0x21fca5e: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21fca63: lea    rdi,[rsp+0x8]
    0x21fca68: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fca6d: mov    rdi,rbx
    0x21fca70: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fca75: jmp    21fca85
    0x21fca77: lea    rdi,[r14+0x128]
    0x21fca7e: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21fca83: xor    eax,eax
    0x21fca85: mov    DWORD PTR [r14+0x3c],eax
    0x21fca89: add    rsp,0x10
    0x21fca8d: pop    rbx
    0x21fca8e: pop    r14
    0x21fca90: pop    r15
    0x21fca92: ret
    0x21fca93: mov    rbx,rax
    0x21fca96: lea    rdi,[rsp+0x8]
    0x21fca9b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fcaa0: mov    rdi,rbx
    0x21fcaa3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21fca30";
}
// XP2 pending 0x22380e0
void GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresUnownedTile(bool actionRequiresUnownedTile) {
    /* XP2 assembly
    0x22380e0: mov    eax,0xffff7fff
    0x22380e5: and    eax,DWORD PTR [rdi+0x158]
    0x22380eb: shl    esi,0xf
    0x22380ee: or     eax,esi
    0x22380f0: mov    DWORD PTR [rdi+0x158],eax
    0x22380f6: ret
    */
    throw "TODO: reconstruct 0x22380e0";
}
// XP2 pending 0x2238100
void GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresVisibleLuxury(bool actionRequiresVisibleLuxury) {
    /* XP2 assembly
    0x2238100: mov    eax,0xfffeffff
    0x2238105: and    eax,DWORD PTR [rdi+0x158]
    0x223810b: shl    esi,0x10
    0x223810e: or     eax,esi
    0x2238110: mov    DWORD PTR [rdi+0x158],eax
    0x2238116: ret
    */
    throw "TODO: reconstruct 0x2238100";
}
// XP2 pending 0x2803540
GameCore::Optional<int> GameCore::Definition::GreatPersonIndividual::GetAreaHighlightRadius() const {
    /* XP2 assembly
    0x2803540: push   rbx
    0x2803541: mov    rbx,rdi
    0x2803544: add    rsi,0x64
    0x2803548: call   1ea72a0 <GameCore::Optional<int>::Optional(GameCore::Optional<int> const&)@plt>
    0x280354d: mov    rax,rbx
    0x2803550: pop    rbx
    0x2803551: ret
    */
    throw "TODO: reconstruct 0x2803540";
}
// XP2 pending 0x2238120
void GameCore::Definition::GreatPersonIndividual::SetAreaHighlightRadius(const GameCore::Optional<int> & areaHighlightRadius) {
    /* XP2 assembly
    0x2238120: add    rdi,0x64
    0x2238124: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    throw "TODO: reconstruct 0x2238120";
}
// XP2 pending 0x29d40e0
const char * GameCore::Definition::GreatPersonIndividual::GetBirthEffectTextOverride() const {
    /* XP2 assembly
    0x29d40e0: push   rbx
    0x29d40e1: mov    rbx,rdi
    0x29d40e4: add    rbx,0x138
    0x29d40eb: mov    rdi,rbx
    0x29d40ee: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x29d40f3: test   al,al
    0x29d40f5: je     29d4108
    0x29d40f7: mov    rdi,rbx
    0x29d40fa: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x29d40ff: mov    rdi,rax
    0x29d4102: pop    rbx
    0x29d4103: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x29d4108: xor    eax,eax
    0x29d410a: pop    rbx
    0x29d410b: ret
    */
    throw "TODO: reconstruct 0x29d40e0";
}
// XP2 pending 0x21fcab0
void GameCore::Definition::GreatPersonIndividual::SetBirthEffectTextOverride(const char * birthEffectTextOverride) {
    /* XP2 assembly
    0x21fcab0: push   r15
    0x21fcab2: push   r14
    0x21fcab4: push   rbx
    0x21fcab5: sub    rsp,0x10
    0x21fcab9: mov    rbx,rsi
    0x21fcabc: mov    r14,rdi
    0x21fcabf: test   rbx,rbx
    0x21fcac2: je     21fcaf7
    0x21fcac4: lea    r15,[rsp+0x8]
    0x21fcac9: mov    rdi,r15
    0x21fcacc: mov    rsi,rbx
    0x21fcacf: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21fcad4: lea    rdi,[r14+0x138]
    0x21fcadb: mov    rsi,r15
    0x21fcade: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21fcae3: lea    rdi,[rsp+0x8]
    0x21fcae8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fcaed: mov    rdi,rbx
    0x21fcaf0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fcaf5: jmp    21fcb05
    0x21fcaf7: lea    rdi,[r14+0x138]
    0x21fcafe: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21fcb03: xor    eax,eax
    0x21fcb05: mov    DWORD PTR [r14+0x40],eax
    0x21fcb09: add    rsp,0x10
    0x21fcb0d: pop    rbx
    0x21fcb0e: pop    r14
    0x21fcb10: pop    r15
    0x21fcb12: ret
    0x21fcb13: mov    rbx,rax
    0x21fcb16: lea    rdi,[rsp+0x8]
    0x21fcb1b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fcb20: mov    rdi,rbx
    0x21fcb23: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21fcab0";
}
// XP2 pending 0x29d40b0
const char * GameCore::Definition::GreatPersonIndividual::GetBirthNameTextOverride() const {
    /* XP2 assembly
    0x29d40b0: push   rbx
    0x29d40b1: mov    rbx,rdi
    0x29d40b4: add    rbx,0x148
    0x29d40bb: mov    rdi,rbx
    0x29d40be: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x29d40c3: test   al,al
    0x29d40c5: je     29d40d8
    0x29d40c7: mov    rdi,rbx
    0x29d40ca: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x29d40cf: mov    rdi,rax
    0x29d40d2: pop    rbx
    0x29d40d3: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x29d40d8: xor    eax,eax
    0x29d40da: pop    rbx
    0x29d40db: ret
    */
    throw "TODO: reconstruct 0x29d40b0";
}
// XP2 pending 0x21fcb30
void GameCore::Definition::GreatPersonIndividual::SetBirthNameTextOverride(const char * birthNameTextOverride) {
    /* XP2 assembly
    0x21fcb30: push   r15
    0x21fcb32: push   r14
    0x21fcb34: push   rbx
    0x21fcb35: sub    rsp,0x10
    0x21fcb39: mov    rbx,rsi
    0x21fcb3c: mov    r14,rdi
    0x21fcb3f: test   rbx,rbx
    0x21fcb42: je     21fcb77
    0x21fcb44: lea    r15,[rsp+0x8]
    0x21fcb49: mov    rdi,r15
    0x21fcb4c: mov    rsi,rbx
    0x21fcb4f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21fcb54: lea    rdi,[r14+0x148]
    0x21fcb5b: mov    rsi,r15
    0x21fcb5e: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21fcb63: lea    rdi,[rsp+0x8]
    0x21fcb68: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fcb6d: mov    rdi,rbx
    0x21fcb70: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fcb75: jmp    21fcb85
    0x21fcb77: lea    rdi,[r14+0x148]
    0x21fcb7e: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21fcb83: xor    eax,eax
    0x21fcb85: mov    DWORD PTR [r14+0x44],eax
    0x21fcb89: add    rsp,0x10
    0x21fcb8d: pop    rbx
    0x21fcb8e: pop    r14
    0x21fcb90: pop    r15
    0x21fcb92: ret
    0x21fcb93: mov    rbx,rax
    0x21fcb96: lea    rdi,[rsp+0x8]
    0x21fcb9b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fcba0: mov    rdi,rbx
    0x21fcba3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21fcb30";
}
// XP2 pending 0x21fcbb0
void GameCore::Definition::GreatPersonIndividual::SetEraType(const char * eraType) {
    /* XP2 assembly
    0x21fcbb0: add    rdi,0x70
    0x21fcbb4: test   rsi,rsi
    0x21fcbb7: je     21fcbbe
    0x21fcbb9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fcbbe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21fcbb0";
}
// XP2 pending 0x21fcbd0
void GameCore::Definition::GreatPersonIndividual::SetGender(const char * gender) {
    /* XP2 assembly
    0x21fcbd0: push   r14
    0x21fcbd2: push   rbx
    0x21fcbd3: push   rax
    0x21fcbd4: mov    rbx,rsi
    0x21fcbd7: mov    r14,rdi
    0x21fcbda: lea    rdi,[r14+0x78]
    0x21fcbde: test   rbx,rbx
    0x21fcbe1: je     21fcbf5
    0x21fcbe3: mov    rsi,rbx
    0x21fcbe6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fcbeb: mov    rdi,rbx
    0x21fcbee: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fcbf3: jmp    21fcbfc
    0x21fcbf5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21fcbfa: xor    eax,eax
    0x21fcbfc: mov    DWORD PTR [r14+0x18],eax
    0x21fcc00: add    rsp,0x8
    0x21fcc04: pop    rbx
    0x21fcc05: pop    r14
    0x21fcc07: ret
    */
    throw "TODO: reconstruct 0x21fcbd0";
}
// XP2 pending 0x29074b0
const char * GameCore::Definition::GreatPersonIndividual::GetGreatPersonClassType() const {
    /* XP2 assembly
    0x29074b0: sub    rdi,0xffffffffffffff80
    0x29074b4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x29074b0";
}
// XP2 pending 0x21fcc10
void GameCore::Definition::GreatPersonIndividual::SetGreatPersonClassType(const char * greatPersonClassType) {
    /* XP2 assembly
    0x21fcc10: sub    rdi,0xffffffffffffff80
    0x21fcc14: test   rsi,rsi
    0x21fcc17: je     21fcc1e
    0x21fcc19: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fcc1e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21fcc10";
}
// XP2 pending 0x21fcc30
void GameCore::Definition::GreatPersonIndividual::SetGreatPersonIndividualType(const char * greatPersonIndividualType) {
    /* XP2 assembly
    0x21fcc30: push   r14
    0x21fcc32: push   rbx
    0x21fcc33: push   rax
    0x21fcc34: mov    rbx,rsi
    0x21fcc37: mov    r14,rdi
    0x21fcc3a: lea    rdi,[r14+0x88]
    0x21fcc41: test   rbx,rbx
    0x21fcc44: je     21fcc58
    0x21fcc46: mov    rsi,rbx
    0x21fcc49: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fcc4e: mov    rdi,rbx
    0x21fcc51: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fcc56: jmp    21fcc5f
    0x21fcc58: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21fcc5d: xor    eax,eax
    0x21fcc5f: mov    DWORD PTR [r14+0x1c],eax
    0x21fcc63: add    rsp,0x8
    0x21fcc67: pop    rbx
    0x21fcc68: pop    r14
    0x21fcc6a: ret
    */
    throw "TODO: reconstruct 0x21fcc30";
}
// XP2 pending 0x21fcc70
void GameCore::Definition::GreatPersonIndividual::SetName(const char * name) {
    /* XP2 assembly
    0x21fcc70: add    rdi,0x90
    0x21fcc77: test   rsi,rsi
    0x21fcc7a: je     21fcc81
    0x21fcc7c: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fcc81: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21fcc70";
}
// XP2 pending 0x2295fa0
void GameCore::Definition::GreatPersonIndividual::SetActionRequiresCityGreatWorkObjectTypeReference(const GameCore::Definition::GreatWorkObjectType * actionRequiresCityGreatWorkObjectTypeReference) {
    /* XP2 assembly
    0x2295fa0: mov    QWORD PTR [rdi+0x160],rsi
    0x2295fa7: ret
    */
    throw "TODO: reconstruct 0x2295fa0";
}
// XP2 pending 0x2295fd0
void GameCore::Definition::GreatPersonIndividual::SetActionRequiresCompletedDistrictReference(const GameCore::Definition::District * actionRequiresCompletedDistrictReference) {
    /* XP2 assembly
    0x2295fd0: mov    QWORD PTR [rdi+0x168],rsi
    0x2295fd7: ret
    */
    throw "TODO: reconstruct 0x2295fd0";
}
// XP2 pending 0x2296000
void GameCore::Definition::GreatPersonIndividual::SetActionRequiresMissingBuildingTypeReference(const GameCore::Definition::Building * actionRequiresMissingBuildingTypeReference) {
    /* XP2 assembly
    0x2296000: mov    QWORD PTR [rdi+0x170],rsi
    0x2296007: ret
    */
    throw "TODO: reconstruct 0x2296000";
}
// XP2 pending 0x2296030
void GameCore::Definition::GreatPersonIndividual::SetActionRequiresOnOrAdjacentFeatureTypeReference(const GameCore::Definition::Feature * actionRequiresOnOrAdjacentFeatureTypeReference) {
    /* XP2 assembly
    0x2296030: mov    QWORD PTR [rdi+0x178],rsi
    0x2296037: ret
    */
    throw "TODO: reconstruct 0x2296030";
}
// XP2 pending 0x2296060
void GameCore::Definition::GreatPersonIndividual::SetEraReference(const GameCore::Definition::Era * eraReference) {
    /* XP2 assembly
    0x2296060: mov    QWORD PTR [rdi+0x180],rsi
    0x2296067: ret
    */
    throw "TODO: reconstruct 0x2296060";
}
// XP2 pending 0x2296090
void GameCore::Definition::GreatPersonIndividual::SetGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * greatPersonClassReference) {
    /* XP2 assembly
    0x2296090: mov    QWORD PTR [rdi+0x188],rsi
    0x2296097: ret
    */
    throw "TODO: reconstruct 0x2296090";
}
// XP2 pending 0x2296380
void GameCore::Definition::GreatPersonIndividual::SetGreatWorkCollection(GameCore::Definition::GreatWorkReferenceCollection && greatWorkCollection) {
    /* XP2 assembly
    0x2296380: add    rdi,0x190
    0x2296387: jmp    1e05560 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork>&&)@plt>
    */
    throw "TODO: reconstruct 0x2296380";
}
// XP2 pending 0x231c700
void GameCore::Definition::GreatPersonIndividual::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c700: push   r14
    0x231c702: push   rbx
    0x231c703: push   rax
    0x231c704: mov    r14,rsi
    0x231c707: mov    rbx,rdi
    0x231c70a: call   1ecced0 <GameCore::Definition::GreatPersonIndividual::GetTypeName() const@plt>
    0x231c70f: mov    rdi,rbx
    0x231c712: mov    rsi,r14
    0x231c715: mov    rdx,rax
    0x231c718: add    rsp,0x8
    0x231c71c: pop    rbx
    0x231c71d: pop    r14
    0x231c71f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231c700";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GreatPersonIndividualActionRequiresCityGreatWorkObjectTypeReferencePropertyBuilder
// XP2 pending 0x2295f60
const char * GameCore::Definition::GreatPersonIndividualActionRequiresCityGreatWorkObjectTypeReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2295f60: lea    rax,[rip+0xbb7da5]        # 2e4dd0c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x180ec>
    0x2295f67: ret
    */
    throw "TODO: reconstruct 0x2295f60";
}
// XP2 pending 0x2295f90
void GameCore::Definition::GreatPersonIndividualActionRequiresCityGreatWorkObjectTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatPersonIndividual * greatPersonIndividual, const GameCore::Definition::GreatWorkObjectType * actionRequiresCityGreatWorkObjectTypeReference) {
    /* XP2 assembly
    0x2295f90: jmp    1f05020 <GameCore::Definition::GreatPersonIndividual::SetActionRequiresCityGreatWorkObjectTypeReference(GameCore::Definition::GreatWorkObjectType const*)@plt>
    */
    throw "TODO: reconstruct 0x2295f90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GreatPersonIndividualActionRequiresCompletedDistrictReferencePropertyBuilder
// XP2 pending 0x2295fb0
const char * GameCore::Definition::GreatPersonIndividualActionRequiresCompletedDistrictReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2295fb0: lea    rax,[rip+0xbb7e23]        # 2e4ddda <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x181ba>
    0x2295fb7: ret
    */
    throw "TODO: reconstruct 0x2295fb0";
}
// XP2 pending 0x2295fc0
void GameCore::Definition::GreatPersonIndividualActionRequiresCompletedDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatPersonIndividual * greatPersonIndividual, const GameCore::Definition::District * actionRequiresCompletedDistrictReference) {
    /* XP2 assembly
    0x2295fc0: jmp    1e40480 <GameCore::Definition::GreatPersonIndividual::SetActionRequiresCompletedDistrictReference(GameCore::Definition::District const*)@plt>
    */
    throw "TODO: reconstruct 0x2295fc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GreatPersonIndividualActionRequiresMissingBuildingTypeReferencePropertyBuilder
// XP2 pending 0x2295fe0
const char * GameCore::Definition::GreatPersonIndividualActionRequiresMissingBuildingTypeReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2295fe0: lea    rax,[rip+0xbb7ead]        # 2e4de94 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x18274>
    0x2295fe7: ret
    */
    throw "TODO: reconstruct 0x2295fe0";
}
// XP2 pending 0x2295ff0
void GameCore::Definition::GreatPersonIndividualActionRequiresMissingBuildingTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatPersonIndividual * greatPersonIndividual, const GameCore::Definition::Building * actionRequiresMissingBuildingTypeReference) {
    /* XP2 assembly
    0x2295ff0: jmp    1f99f60 <GameCore::Definition::GreatPersonIndividual::SetActionRequiresMissingBuildingTypeReference(GameCore::Definition::Building const*)@plt>
    */
    throw "TODO: reconstruct 0x2295ff0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GreatPersonIndividualActionRequiresOnOrAdjacentFeatureTypeReferencePropertyBuilder
// XP2 pending 0x2296010
const char * GameCore::Definition::GreatPersonIndividualActionRequiresOnOrAdjacentFeatureTypeReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2296010: lea    rax,[rip+0xbb7f35]        # 2e4df4c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1832c>
    0x2296017: ret
    */
    throw "TODO: reconstruct 0x2296010";
}
// XP2 pending 0x2296020
void GameCore::Definition::GreatPersonIndividualActionRequiresOnOrAdjacentFeatureTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatPersonIndividual * greatPersonIndividual, const GameCore::Definition::Feature * actionRequiresOnOrAdjacentFeatureTypeReference) {
    /* XP2 assembly
    0x2296020: jmp    1e59db0 <GameCore::Definition::GreatPersonIndividual::SetActionRequiresOnOrAdjacentFeatureTypeReference(GameCore::Definition::Feature const*)@plt>
    */
    throw "TODO: reconstruct 0x2296020";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GreatPersonIndividualCollectionBuilder
// XP2 pending 0x21fcc90
GameCore::Definition::GreatPersonIndividual * GameCore::Definition::GreatPersonIndividualCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fcc90: push   r15
    0x21fcc92: push   r14
    0x21fcc94: push   rbx
    0x21fcc95: sub    rsp,0x10
    0x21fcc99: mov    rbx,rdi
    0x21fcc9c: mov    edi,0x1a8
    0x21fcca1: call   1e72570 <operator new(unsigned long)@plt>
    0x21fcca6: mov    r14,rax
    0x21fcca9: xor    esi,esi
    0x21fccab: mov    edx,0x1a8
    0x21fccb0: mov    rdi,r14
    0x21fccb3: call   1f59c70 <memset@plt>
    0x21fccb8: mov    rdi,r14
    0x21fccbb: call   1e93580 <GameCore::Definition::GreatPersonIndividual::GreatPersonIndividual()@plt>
    0x21fccc0: mov    rax,QWORD PTR [rbx]
    0x21fccc3: xor    esi,esi
    0x21fccc5: mov    rdi,rbx
    0x21fccc8: call   QWORD PTR [rax+0xf8]
    0x21fccce: mov    rdi,r14
    0x21fccd1: mov    esi,eax
    0x21fccd3: call   1ec21c0 <GameCore::Definition::GreatPersonIndividual::SetDatabaseRowId(int)@plt>
    0x21fccd8: mov    rax,QWORD PTR [rbx]
    0x21fccdb: mov    esi,0x1
    0x21fcce0: mov    rdi,rbx
    0x21fcce3: call   QWORD PTR [rax+0xf8]
    0x21fcce9: mov    rdi,r14
    0x21fccec: mov    esi,eax
    0x21fccee: call   1e510f0 <GameCore::Definition::GreatPersonIndividual::SetActionCharges(int)@plt>
    0x21fccf3: mov    rax,QWORD PTR [rbx]
    0x21fccf6: mov    esi,0x2
    0x21fccfb: mov    rdi,rbx
    0x21fccfe: call   QWORD PTR [rax+0xd0]
    0x21fcd04: cmp    eax,0x5
    0x21fcd07: jne    21fcd10
    0x21fcd09: xor    esi,esi
    0x21fcd0b: mov    rdi,r14
    0x21fcd0e: jmp    21fcd27
    0x21fcd10: mov    rax,QWORD PTR [rbx]
    0x21fcd13: mov    esi,0x2
    0x21fcd18: mov    rdi,rbx
    0x21fcd1b: call   QWORD PTR [rax+0xe8]
    0x21fcd21: mov    rdi,r14
    0x21fcd24: mov    rsi,rax
    0x21fcd27: call   1efd3e0 <GameCore::Definition::GreatPersonIndividual::SetActionEffectTextOverride(char const*)@plt>
    0x21fcd2c: mov    rax,QWORD PTR [rbx]
    0x21fcd2f: mov    esi,0x3
    0x21fcd34: mov    rdi,rbx
    0x21fcd37: call   QWORD PTR [rax+0xf0]
    0x21fcd3d: movzx  esi,al
    0x21fcd40: mov    rdi,r14
    0x21fcd43: call   1f94650 <GameCore::Definition::GreatPersonIndividual::SetIsActionEffectTileHighlighting(bool)@plt>
    0x21fcd48: mov    rax,QWORD PTR [rbx]
    0x21fcd4b: mov    esi,0x4
    0x21fcd50: mov    rdi,rbx
    0x21fcd53: call   QWORD PTR [rax+0xd0]
    0x21fcd59: cmp    eax,0x5
    0x21fcd5c: jne    21fcd65
    0x21fcd5e: xor    esi,esi
    0x21fcd60: mov    rdi,r14
    0x21fcd63: jmp    21fcd7c
    0x21fcd65: mov    rax,QWORD PTR [rbx]
    0x21fcd68: mov    esi,0x4
    0x21fcd6d: mov    rdi,rbx
    0x21fcd70: call   QWORD PTR [rax+0xe8]
    0x21fcd76: mov    rdi,r14
    0x21fcd79: mov    rsi,rax
    0x21fcd7c: call   1fb5690 <GameCore::Definition::GreatPersonIndividual::SetActionNameTextOverride(char const*)@plt>
    0x21fcd81: mov    rax,QWORD PTR [rbx]
    0x21fcd84: mov    esi,0x5
    0x21fcd89: mov    rdi,rbx
    0x21fcd8c: call   QWORD PTR [rax+0xf0]
    0x21fcd92: movzx  esi,al
    0x21fcd95: mov    rdi,r14
    0x21fcd98: call   1f74d60 <GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresAdjacentBarbarianUnit(bool)@plt>
    0x21fcd9d: mov    rax,QWORD PTR [rbx]
    0x21fcda0: mov    esi,0x6
    0x21fcda5: mov    rdi,rbx
    0x21fcda8: call   QWORD PTR [rax+0xf0]
    0x21fcdae: movzx  esi,al
    0x21fcdb1: mov    rdi,r14
    0x21fcdb4: call   1f4b5c0 <GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresAdjacentMountain(bool)@plt>
    0x21fcdb9: mov    rax,QWORD PTR [rbx]
    0x21fcdbc: mov    esi,0x7
    0x21fcdc1: mov    rdi,rbx
    0x21fcdc4: call   QWORD PTR [rax+0xf0]
    0x21fcdca: movzx  esi,al
    0x21fcdcd: mov    rdi,r14
    0x21fcdd0: call   1f01280 <GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresAdjacentOwnedTile(bool)@plt>
    0x21fcdd5: mov    rax,QWORD PTR [rbx]
    0x21fcdd8: mov    esi,0x8
    0x21fcddd: mov    rdi,rbx
    0x21fcde0: call   QWORD PTR [rax+0xd0]
    0x21fcde6: cmp    eax,0x5
    0x21fcde9: jne    21fcdf2
    0x21fcdeb: xor    esi,esi
    0x21fcded: mov    rdi,r14
    0x21fcdf0: jmp    21fce09
    0x21fcdf2: mov    rax,QWORD PTR [rbx]
    0x21fcdf5: mov    esi,0x8
    0x21fcdfa: mov    rdi,rbx
    0x21fcdfd: call   QWORD PTR [rax+0xe8]
    0x21fce03: mov    rdi,r14
    0x21fce06: mov    rsi,rax
    0x21fce09: call   1e47660 <GameCore::Definition::GreatPersonIndividual::SetActionRequiresCityGreatWorkObjectType(char const*)@plt>
    0x21fce0e: mov    rax,QWORD PTR [rbx]
    0x21fce11: mov    esi,0x9
    0x21fce16: mov    rdi,rbx
    0x21fce19: call   QWORD PTR [rax+0xf0]
    0x21fce1f: movzx  esi,al
    0x21fce22: mov    rdi,r14
    0x21fce25: call   1f44fa0 <GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresCityStateTerritory(bool)@plt>
    0x21fce2a: mov    rax,QWORD PTR [rbx]
    0x21fce2d: mov    esi,0xa
    0x21fce32: mov    rdi,rbx
    0x21fce35: call   QWORD PTR [rax+0xd0]
    0x21fce3b: cmp    eax,0x5
    0x21fce3e: jne    21fce47
    0x21fce40: xor    esi,esi
    0x21fce42: mov    rdi,r14
    0x21fce45: jmp    21fce5e
    0x21fce47: mov    rax,QWORD PTR [rbx]
    0x21fce4a: mov    esi,0xa
    0x21fce4f: mov    rdi,rbx
    0x21fce52: call   QWORD PTR [rax+0xe8]
    0x21fce58: mov    rdi,r14
    0x21fce5b: mov    rsi,rax
    0x21fce5e: call   1e087d0 <GameCore::Definition::GreatPersonIndividual::SetActionRequiresCompletedDistrictType(char const*)@plt>
    0x21fce63: mov    rax,QWORD PTR [rbx]
    0x21fce66: mov    esi,0xb
    0x21fce6b: mov    rdi,rbx
    0x21fce6e: call   QWORD PTR [rax+0xd0]
    0x21fce74: cmp    eax,0x5
    0x21fce77: jne    21fce93
    0x21fce79: mov    QWORD PTR [rsp],0x0
    0x21fce81: lea    r15,[rsp+0x8]
    0x21fce86: mov    rsi,rsp
    0x21fce89: mov    rdi,r15
    0x21fce8c: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21fce91: jmp    21fceb7
    0x21fce93: mov    rax,QWORD PTR [rbx]
    0x21fce96: mov    esi,0xb
    0x21fce9b: mov    rdi,rbx
    0x21fce9e: call   QWORD PTR [rax+0xf8]
    0x21fcea4: mov    DWORD PTR [rsp],eax
    0x21fcea7: lea    r15,[rsp+0x8]
    0x21fceac: mov    rsi,rsp
    0x21fceaf: mov    rdi,r15
    0x21fceb2: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21fceb7: mov    rdi,r14
    0x21fceba: mov    rsi,r15
    0x21fcebd: call   1e9ed80 <GameCore::Definition::GreatPersonIndividual::SetActionRequiresEnemyMilitaryUnitWithinXTiles(GameCore::Optional<int> const&)@plt>
    0x21fcec2: mov    rax,QWORD PTR [rbx]
    0x21fcec5: mov    esi,0xc
    0x21fceca: mov    rdi,rbx
    0x21fcecd: call   QWORD PTR [rax+0xf0]
    0x21fced3: movzx  esi,al
    0x21fced6: mov    rdi,r14
    0x21fced9: call   1f929e0 <GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresEnemyTerritory(bool)@plt>
    0x21fcede: mov    rax,QWORD PTR [rbx]
    0x21fcee1: mov    esi,0xd
    0x21fcee6: mov    rdi,rbx
    0x21fcee9: call   QWORD PTR [rax+0xd0]
    0x21fceef: cmp    eax,0x5
    0x21fcef2: jne    21fcf0e
    0x21fcef4: mov    QWORD PTR [rsp],0x0
    0x21fcefc: lea    r15,[rsp+0x8]
    0x21fcf01: mov    rsi,rsp
    0x21fcf04: mov    rdi,r15
    0x21fcf07: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21fcf0c: jmp    21fcf32
    0x21fcf0e: mov    rax,QWORD PTR [rbx]
    0x21fcf11: mov    esi,0xd
    0x21fcf16: mov    rdi,rbx
    0x21fcf19: call   QWORD PTR [rax+0xf8]
    0x21fcf1f: mov    DWORD PTR [rsp],eax
    0x21fcf22: lea    r15,[rsp+0x8]
    0x21fcf27: mov    rsi,rsp
    0x21fcf2a: mov    rdi,r15
    0x21fcf2d: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21fcf32: mov    rdi,r14
    0x21fcf35: mov    rsi,r15
    0x21fcf38: call   1eeb920 <GameCore::Definition::GreatPersonIndividual::SetActionRequiresGoldCost(GameCore::Optional<int> const&)@plt>
    0x21fcf3d: mov    rax,QWORD PTR [rbx]
    0x21fcf40: mov    esi,0xe
    0x21fcf45: mov    rdi,rbx
    0x21fcf48: call   QWORD PTR [rax+0xf0]
    0x21fcf4e: movzx  esi,al
    0x21fcf51: mov    rdi,r14
    0x21fcf54: call   1ecf220 <GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresIncompleteSpaceRaceProject(bool)@plt>
    0x21fcf59: mov    rax,QWORD PTR [rbx]
    0x21fcf5c: mov    esi,0xf
    0x21fcf61: mov    rdi,rbx
    0x21fcf64: call   QWORD PTR [rax+0xf0]
    0x21fcf6a: movzx  esi,al
    0x21fcf6d: mov    rdi,r14
    0x21fcf70: call   1e15a70 <GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresIncompleteWonder(bool)@plt>
    0x21fcf75: mov    rax,QWORD PTR [rbx]
    0x21fcf78: mov    esi,0x10
    0x21fcf7d: mov    rdi,rbx
    0x21fcf80: call   QWORD PTR [rax+0xd0]
    0x21fcf86: cmp    eax,0x5
    0x21fcf89: jne    21fcfa5
    0x21fcf8b: mov    QWORD PTR [rsp],0x0
    0x21fcf93: lea    r15,[rsp+0x8]
    0x21fcf98: mov    rsi,rsp
    0x21fcf9b: mov    rdi,r15
    0x21fcf9e: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21fcfa3: jmp    21fcfc9
    0x21fcfa5: mov    rax,QWORD PTR [rbx]
    0x21fcfa8: mov    esi,0x10
    0x21fcfad: mov    rdi,rbx
    0x21fcfb0: call   QWORD PTR [rax+0xf8]
    0x21fcfb6: mov    DWORD PTR [rsp],eax
    0x21fcfb9: lea    r15,[rsp+0x8]
    0x21fcfbe: mov    rsi,rsp
    0x21fcfc1: mov    rdi,r15
    0x21fcfc4: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21fcfc9: mov    rdi,r14
    0x21fcfcc: mov    rsi,r15
    0x21fcfcf: call   1e957c0 <GameCore::Definition::GreatPersonIndividual::SetActionRequiresLandMilitaryUnitWithinXTiles(GameCore::Optional<int> const&)@plt>
    0x21fcfd4: mov    rax,QWORD PTR [rbx]
    0x21fcfd7: mov    esi,0x11
    0x21fcfdc: mov    rdi,rbx
    0x21fcfdf: call   QWORD PTR [rax+0xd0]
    0x21fcfe5: cmp    eax,0x5
    0x21fcfe8: jne    21fcff1
    0x21fcfea: xor    esi,esi
    0x21fcfec: mov    rdi,r14
    0x21fcfef: jmp    21fd008
    0x21fcff1: mov    rax,QWORD PTR [rbx]
    0x21fcff4: mov    esi,0x11
    0x21fcff9: mov    rdi,rbx
    0x21fcffc: call   QWORD PTR [rax+0xe8]
    0x21fd002: mov    rdi,r14
    0x21fd005: mov    rsi,rax
    0x21fd008: call   1faff60 <GameCore::Definition::GreatPersonIndividual::SetActionRequiresMilitaryUnitDomain(char const*)@plt>
    0x21fd00d: mov    rax,QWORD PTR [rbx]
    0x21fd010: mov    esi,0x12
    0x21fd015: mov    rdi,rbx
    0x21fd018: call   QWORD PTR [rax+0xd0]
    0x21fd01e: cmp    eax,0x5
    0x21fd021: jne    21fd02a
    0x21fd023: xor    esi,esi
    0x21fd025: mov    rdi,r14
    0x21fd028: jmp    21fd041
    0x21fd02a: mov    rax,QWORD PTR [rbx]
    0x21fd02d: mov    esi,0x12
    0x21fd032: mov    rdi,rbx
    0x21fd035: call   QWORD PTR [rax+0xe8]
    0x21fd03b: mov    rdi,r14
    0x21fd03e: mov    rsi,rax
    0x21fd041: call   1fa10d0 <GameCore::Definition::GreatPersonIndividual::SetActionRequiresMissingBuildingType(char const*)@plt>
    0x21fd046: mov    rax,QWORD PTR [rbx]
    0x21fd049: mov    esi,0x13
    0x21fd04e: mov    rdi,rbx
    0x21fd051: call   QWORD PTR [rax+0xd0]
    0x21fd057: cmp    eax,0x5
    0x21fd05a: jne    21fd063
    0x21fd05c: xor    esi,esi
    0x21fd05e: mov    rdi,r14
    0x21fd061: jmp    21fd07a
    0x21fd063: mov    rax,QWORD PTR [rbx]
    0x21fd066: mov    esi,0x13
    0x21fd06b: mov    rdi,rbx
    0x21fd06e: call   QWORD PTR [rax+0xe8]
    0x21fd074: mov    rdi,r14
    0x21fd077: mov    rsi,rax
    0x21fd07a: call   1fad3f0 <GameCore::Definition::GreatPersonIndividual::SetActionRequiresNearbyUnitWithTagA(char const*)@plt>
    0x21fd07f: mov    rax,QWORD PTR [rbx]
    0x21fd082: mov    esi,0x14
    0x21fd087: mov    rdi,rbx
    0x21fd08a: call   QWORD PTR [rax+0xd0]
    0x21fd090: cmp    eax,0x5
    0x21fd093: jne    21fd09c
    0x21fd095: xor    esi,esi
    0x21fd097: mov    rdi,r14
    0x21fd09a: jmp    21fd0b3
    0x21fd09c: mov    rax,QWORD PTR [rbx]
    0x21fd09f: mov    esi,0x14
    0x21fd0a4: mov    rdi,rbx
    0x21fd0a7: call   QWORD PTR [rax+0xe8]
    0x21fd0ad: mov    rdi,r14
    0x21fd0b0: mov    rsi,rax
    0x21fd0b3: call   1f64780 <GameCore::Definition::GreatPersonIndividual::SetActionRequiresNearbyUnitWithTagB(char const*)@plt>
    0x21fd0b8: mov    rax,QWORD PTR [rbx]
    0x21fd0bb: mov    esi,0x15
    0x21fd0c0: mov    rdi,rbx
    0x21fd0c3: call   QWORD PTR [rax+0xf0]
    0x21fd0c9: movzx  esi,al
    0x21fd0cc: mov    rdi,r14
    0x21fd0cf: call   1faf660 <GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresNoMilitaryUnit(bool)@plt>
    0x21fd0d4: mov    rax,QWORD PTR [rbx]
    0x21fd0d7: mov    esi,0x16
    0x21fd0dc: mov    rdi,rbx
    0x21fd0df: call   QWORD PTR [rax+0xf0]
    0x21fd0e5: movzx  esi,al
    0x21fd0e8: mov    rdi,r14
    0x21fd0eb: call   1e5b780 <GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresNonHostileTerritory(bool)@plt>
    0x21fd0f0: mov    rax,QWORD PTR [rbx]
    0x21fd0f3: mov    esi,0x17
    0x21fd0f8: mov    rdi,rbx
    0x21fd0fb: call   QWORD PTR [rax+0xd0]
    0x21fd101: cmp    eax,0x5
    0x21fd104: jne    21fd10d
    0x21fd106: xor    esi,esi
    0x21fd108: mov    rdi,r14
    0x21fd10b: jmp    21fd124
    0x21fd10d: mov    rax,QWORD PTR [rbx]
    0x21fd110: mov    esi,0x17
    0x21fd115: mov    rdi,rbx
    0x21fd118: call   QWORD PTR [rax+0xe8]
    0x21fd11e: mov    rdi,r14
    0x21fd121: mov    rsi,rax
    0x21fd124: call   1e41220 <GameCore::Definition::GreatPersonIndividual::SetActionRequiresOnOrAdjacentFeatureType(char const*)@plt>
    0x21fd129: mov    rax,QWORD PTR [rbx]
    0x21fd12c: mov    esi,0x18
    0x21fd131: mov    rdi,rbx
    0x21fd134: call   QWORD PTR [rax+0xf0]
    0x21fd13a: movzx  esi,al
    0x21fd13d: mov    rdi,r14
    0x21fd140: call   1e91900 <GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresOnOrAdjacentNaturalWonder(bool)@plt>
    0x21fd145: mov    rax,QWORD PTR [rbx]
    0x21fd148: mov    esi,0x19
    0x21fd14d: mov    rdi,rbx
    0x21fd150: call   QWORD PTR [rax+0xf0]
    0x21fd156: movzx  esi,al
    0x21fd159: mov    rdi,r14
    0x21fd15c: call   1f76190 <GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresOwnedTile(bool)@plt>
    0x21fd161: mov    rax,QWORD PTR [rbx]
    0x21fd164: mov    esi,0x1a
    0x21fd169: mov    rdi,rbx
    0x21fd16c: call   QWORD PTR [rax+0xf0]
    0x21fd172: movzx  esi,al
    0x21fd175: mov    rdi,r14
    0x21fd178: call   1f13090 <GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresPlayerRelicSlot(bool)@plt>
    0x21fd17d: mov    rax,QWORD PTR [rbx]
    0x21fd180: mov    esi,0x1b
    0x21fd185: mov    rdi,rbx
    0x21fd188: call   QWORD PTR [rax+0xf0]
    0x21fd18e: movzx  esi,al
    0x21fd191: mov    rdi,r14
    0x21fd194: call   1e9cc40 <GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresSuzerainTerritory(bool)@plt>
    0x21fd199: mov    rax,QWORD PTR [rbx]
    0x21fd19c: mov    esi,0x1c
    0x21fd1a1: mov    rdi,rbx
    0x21fd1a4: call   QWORD PTR [rax+0xf0]
    0x21fd1aa: movzx  esi,al
    0x21fd1ad: mov    rdi,r14
    0x21fd1b0: call   1f4b790 <GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresUnitCanGainExperience(bool)@plt>
    0x21fd1b5: mov    rax,QWORD PTR [rbx]
    0x21fd1b8: mov    esi,0x1d
    0x21fd1bd: mov    rdi,rbx
    0x21fd1c0: call   QWORD PTR [rax+0xd0]
    0x21fd1c6: cmp    eax,0x5
    0x21fd1c9: jne    21fd1d2
    0x21fd1cb: xor    esi,esi
    0x21fd1cd: mov    rdi,r14
    0x21fd1d0: jmp    21fd1e9
    0x21fd1d2: mov    rax,QWORD PTR [rbx]
    0x21fd1d5: mov    esi,0x1d
    0x21fd1da: mov    rdi,rbx
    0x21fd1dd: call   QWORD PTR [rax+0xe8]
    0x21fd1e3: mov    rdi,r14
    0x21fd1e6: mov    rsi,rax
    0x21fd1e9: call   1f53f80 <GameCore::Definition::GreatPersonIndividual::SetActionRequiresUnitMilitaryFormation(char const*)@plt>
    0x21fd1ee: mov    rax,QWORD PTR [rbx]
    0x21fd1f1: mov    esi,0x1e
    0x21fd1f6: mov    rdi,rbx
    0x21fd1f9: call   QWORD PTR [rax+0xf0]
    0x21fd1ff: movzx  esi,al
    0x21fd202: mov    rdi,r14
    0x21fd205: call   1f99840 <GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresUnownedTile(bool)@plt>
    0x21fd20a: mov    rax,QWORD PTR [rbx]
    0x21fd20d: mov    esi,0x1f
    0x21fd212: mov    rdi,rbx
    0x21fd215: call   QWORD PTR [rax+0xf0]
    0x21fd21b: movzx  esi,al
    0x21fd21e: mov    rdi,r14
    0x21fd221: call   1eb6bb0 <GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresVisibleLuxury(bool)@plt>
    0x21fd226: mov    rax,QWORD PTR [rbx]
    0x21fd229: mov    esi,0x20
    0x21fd22e: mov    rdi,rbx
    0x21fd231: call   QWORD PTR [rax+0xd0]
    0x21fd237: cmp    eax,0x5
    0x21fd23a: jne    21fd256
    0x21fd23c: mov    QWORD PTR [rsp],0x0
    0x21fd244: lea    r15,[rsp+0x8]
    0x21fd249: mov    rsi,rsp
    0x21fd24c: mov    rdi,r15
    0x21fd24f: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21fd254: jmp    21fd27a
    0x21fd256: mov    rax,QWORD PTR [rbx]
    0x21fd259: mov    esi,0x20
    0x21fd25e: mov    rdi,rbx
    0x21fd261: call   QWORD PTR [rax+0xf8]
    0x21fd267: mov    DWORD PTR [rsp],eax
    0x21fd26a: lea    r15,[rsp+0x8]
    0x21fd26f: mov    rsi,rsp
    0x21fd272: mov    rdi,r15
    0x21fd275: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21fd27a: mov    rdi,r14
    0x21fd27d: mov    rsi,r15
    0x21fd280: call   1ea7930 <GameCore::Definition::GreatPersonIndividual::SetAreaHighlightRadius(GameCore::Optional<int> const&)@plt>
    0x21fd285: mov    rax,QWORD PTR [rbx]
    0x21fd288: mov    esi,0x21
    0x21fd28d: mov    rdi,rbx
    0x21fd290: call   QWORD PTR [rax+0xd0]
    0x21fd296: cmp    eax,0x5
    0x21fd299: jne    21fd2a2
    0x21fd29b: xor    esi,esi
    0x21fd29d: mov    rdi,r14
    0x21fd2a0: jmp    21fd2b9
    0x21fd2a2: mov    rax,QWORD PTR [rbx]
    0x21fd2a5: mov    esi,0x21
    0x21fd2aa: mov    rdi,rbx
    0x21fd2ad: call   QWORD PTR [rax+0xe8]
    0x21fd2b3: mov    rdi,r14
    0x21fd2b6: mov    rsi,rax
    0x21fd2b9: call   1f23f70 <GameCore::Definition::GreatPersonIndividual::SetBirthEffectTextOverride(char const*)@plt>
    0x21fd2be: mov    rax,QWORD PTR [rbx]
    0x21fd2c1: mov    esi,0x22
    0x21fd2c6: mov    rdi,rbx
    0x21fd2c9: call   QWORD PTR [rax+0xd0]
    0x21fd2cf: cmp    eax,0x5
    0x21fd2d2: jne    21fd2db
    0x21fd2d4: xor    esi,esi
    0x21fd2d6: mov    rdi,r14
    0x21fd2d9: jmp    21fd2f2
    0x21fd2db: mov    rax,QWORD PTR [rbx]
    0x21fd2de: mov    esi,0x22
    0x21fd2e3: mov    rdi,rbx
    0x21fd2e6: call   QWORD PTR [rax+0xe8]
    0x21fd2ec: mov    rdi,r14
    0x21fd2ef: mov    rsi,rax
    0x21fd2f2: call   1e62020 <GameCore::Definition::GreatPersonIndividual::SetBirthNameTextOverride(char const*)@plt>
    0x21fd2f7: mov    rax,QWORD PTR [rbx]
    0x21fd2fa: mov    esi,0x23
    0x21fd2ff: mov    rdi,rbx
    0x21fd302: call   QWORD PTR [rax+0xe8]
    0x21fd308: mov    rdi,r14
    0x21fd30b: mov    rsi,rax
    0x21fd30e: call   1ec8b10 <GameCore::Definition::GreatPersonIndividual::SetEraType(char const*)@plt>
    0x21fd313: mov    rax,QWORD PTR [rbx]
    0x21fd316: mov    esi,0x24
    0x21fd31b: mov    rdi,rbx
    0x21fd31e: call   QWORD PTR [rax+0xe8]
    0x21fd324: mov    rdi,r14
    0x21fd327: mov    rsi,rax
    0x21fd32a: call   1ecc590 <GameCore::Definition::GreatPersonIndividual::SetGender(char const*)@plt>
    0x21fd32f: mov    rax,QWORD PTR [rbx]
    0x21fd332: mov    esi,0x25
    0x21fd337: mov    rdi,rbx
    0x21fd33a: call   QWORD PTR [rax+0xe8]
    0x21fd340: mov    rdi,r14
    0x21fd343: mov    rsi,rax
    0x21fd346: call   1f86180 <GameCore::Definition::GreatPersonIndividual::SetGreatPersonClassType(char const*)@plt>
    0x21fd34b: mov    rax,QWORD PTR [rbx]
    0x21fd34e: mov    esi,0x26
    0x21fd353: mov    rdi,rbx
    0x21fd356: call   QWORD PTR [rax+0xe8]
    0x21fd35c: mov    rdi,r14
    0x21fd35f: mov    rsi,rax
    0x21fd362: call   1fb5e20 <GameCore::Definition::GreatPersonIndividual::SetGreatPersonIndividualType(char const*)@plt>
    0x21fd367: mov    rax,QWORD PTR [rbx]
    0x21fd36a: mov    esi,0x27
    0x21fd36f: mov    rdi,rbx
    0x21fd372: call   QWORD PTR [rax+0xe8]
    0x21fd378: mov    rdi,r14
    0x21fd37b: mov    rsi,rax
    0x21fd37e: call   1f52510 <GameCore::Definition::GreatPersonIndividual::SetName(char const*)@plt>
    0x21fd383: mov    rax,r14
    0x21fd386: add    rsp,0x10
    0x21fd38a: pop    rbx
    0x21fd38b: pop    r14
    0x21fd38d: pop    r15
    0x21fd38f: ret
    0x21fd390: mov    rbx,rax
    0x21fd393: mov    rdi,r14
    0x21fd396: call   1e79f60 <operator delete(void*)@plt>
    0x21fd39b: mov    rdi,rbx
    0x21fd39e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21fcc90";
}
// XP2 pending 0x21fd3b0
const char * GameCore::Definition::GreatPersonIndividualCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fd3b0: lea    rax,[rip+0xc3ed12]        # 2e3c0c9 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x64a9>
    0x21fd3b7: ret
    */
    throw "TODO: reconstruct 0x21fd3b0";
}
// XP2 pending 0x21fd3c0
const char * GameCore::Definition::GreatPersonIndividualCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fd3c0: lea    rax,[rip+0xc3ed2e]        # 2e3c0f5 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x64d5>
    0x21fd3c7: ret
    */
    throw "TODO: reconstruct 0x21fd3c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GreatPersonIndividualEraReferencePropertyBuilder
// XP2 pending 0x2296040
const char * GameCore::Definition::GreatPersonIndividualEraReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2296040: lea    rax,[rip+0xbb7fbf]        # 2e4e006 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x183e6>
    0x2296047: ret
    */
    throw "TODO: reconstruct 0x2296040";
}
// XP2 pending 0x2296050
void GameCore::Definition::GreatPersonIndividualEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatPersonIndividual * greatPersonIndividual, const GameCore::Definition::Era * eraReference) {
    /* XP2 assembly
    0x2296050: jmp    1e79060 <GameCore::Definition::GreatPersonIndividual::SetEraReference(GameCore::Definition::Era const*)@plt>
    */
    throw "TODO: reconstruct 0x2296050";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GreatPersonIndividualGreatPersonClassReferencePropertyBuilder
// XP2 pending 0x2296070
const char * GameCore::Definition::GreatPersonIndividualGreatPersonClassReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2296070: lea    rax,[rip+0xbb8023]        # 2e4e09a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1847a>
    0x2296077: ret
    */
    throw "TODO: reconstruct 0x2296070";
}
// XP2 pending 0x2296080
void GameCore::Definition::GreatPersonIndividualGreatPersonClassReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatPersonIndividual * greatPersonIndividual, const GameCore::Definition::GreatPersonClass * greatPersonClassReference) {
    /* XP2 assembly
    0x2296080: jmp    1f66690 <GameCore::Definition::GreatPersonIndividual::SetGreatPersonClassReference(GameCore::Definition::GreatPersonClass const*)@plt>
    */
    throw "TODO: reconstruct 0x2296080";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GreatPersonIndividualGreatWorkCollectionPropertyBuilder
// XP2 pending 0x22960a0
const char * GameCore::Definition::GreatPersonIndividualGreatWorkCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22960a0: lea    rax,[rip+0xbb80af]        # 2e4e156 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x18536>
    0x22960a7: ret
    */
    throw "TODO: reconstruct 0x22960a0";
}
// XP2 pending 0x2296130
void GameCore::Definition::GreatPersonIndividualGreatWorkCollectionPropertyBuilder::AssignProperty(GameCore::Definition::GreatPersonIndividual * greatPersonIndividual, GameCore::Definition::GreatWorkReferenceCollection && greatWorkCollection) {
    /* XP2 assembly
    0x2296130: jmp    1e9fc30 <GameCore::Definition::GreatPersonIndividual::SetGreatWorkCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork>&&)@plt>
    */
    throw "TODO: reconstruct 0x2296130";
}
#endif // XP2 scaffold
