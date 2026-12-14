
#if 0 // XP2 scaffold
// GameCore::Definition::Adjacency_YieldChange
// XP2 pending 0x221f9f0
GameCore::Definition::Adjacency_YieldChange::Adjacency_YieldChange() {
    /* XP2 assembly
    0x221f9f0: push   rbp
    0x221f9f1: push   r15
    0x221f9f3: push   r14
    0x221f9f5: push   r13
    0x221f9f7: push   r12
    0x221f9f9: push   rbx
    0x221f9fa: sub    rsp,0x38
    0x221f9fe: mov    r12,rdi
    0x221fa01: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x221fa06: mov    rax,QWORD PTR [rip+0x18f0d13]        # 3b10720 <vtable for GameCore::Definition::Adjacency_YieldChange+0xed378>
    0x221fa0d: add    rax,0x10
    0x221fa11: mov    QWORD PTR [r12],rax
    0x221fa15: lea    rbp,[r12+0x20]
    0x221fa1a: mov    rdi,rbp
    0x221fa1d: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x221fa22: lea    r15,[r12+0x28]
    0x221fa27: mov    rdi,r15
    0x221fa2a: mov    QWORD PTR [rsp+0x30],rbp
    0x221fa2f: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x221fa34: lea    r13,[r12+0x30]
    0x221fa39: mov    rdi,r13
    0x221fa3c: mov    QWORD PTR [rsp+0x28],r15
    0x221fa41: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x221fa46: lea    rbx,[r12+0x38]
    0x221fa4b: mov    rdi,rbx
    0x221fa4e: mov    QWORD PTR [rsp+0x20],r13
    0x221fa53: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x221fa58: lea    r14,[r12+0x40]
    0x221fa5d: mov    rdi,r14
    0x221fa60: mov    QWORD PTR [rsp+0x18],rbx
    0x221fa65: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x221fa6a: lea    rbp,[r12+0x50]
    0x221fa6f: mov    rdi,rbp
    0x221fa72: mov    QWORD PTR [rsp+0x10],r14
    0x221fa77: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x221fa7c: lea    rbx,[r12+0x60]
    0x221fa81: mov    rdi,rbx
    0x221fa84: mov    QWORD PTR [rsp+0x8],rbp
    0x221fa89: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x221fa8e: mov    QWORD PTR [rsp],rbx
    0x221fa92: lea    rbx,[r12+0x70]
    0x221fa97: mov    rdi,rbx
    0x221fa9a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x221fa9f: mov    r13,r12
    0x221faa2: sub    r13,0xffffffffffffff80
    0x221faa6: mov    rdi,r13
    0x221faa9: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x221faae: lea    rbp,[r12+0x90]
    0x221fab6: mov    rdi,rbp
    0x221fab9: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x221fabe: lea    r14,[r12+0xa0]
    0x221fac6: mov    rdi,r14
    0x221fac9: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x221face: lea    rdi,[r12+0xb0]
    0x221fad6: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x221fadb: add    rsp,0x38
    0x221fadf: pop    rbx
    0x221fae0: pop    r12
    0x221fae2: pop    r13
    0x221fae4: pop    r14
    0x221fae6: pop    r15
    0x221fae8: pop    rbp
    0x221fae9: ret
    0x221faea: mov    r15,rax
    0x221faed: mov    rdi,r14
    0x221faf0: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x221faf5: jmp    221fafa
    0x221faf7: mov    r15,rax
    0x221fafa: mov    rdi,rbp
    0x221fafd: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x221fb02: jmp    221fb07
    0x221fb04: mov    r15,rax
    0x221fb07: mov    rdi,r13
    0x221fb0a: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x221fb0f: jmp    221fb14
    0x221fb11: mov    r15,rax
    0x221fb14: mov    rdi,rbx
    0x221fb17: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x221fb1c: jmp    221fb21
    0x221fb1e: mov    r15,rax
    0x221fb21: mov    rdi,QWORD PTR [rsp]
    0x221fb25: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x221fb2a: mov    rdi,QWORD PTR [rsp+0x8]
    0x221fb2f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x221fb34: mov    rdi,QWORD PTR [rsp+0x10]
    0x221fb39: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x221fb3e: mov    rdi,QWORD PTR [rsp+0x18]
    0x221fb43: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221fb48: mov    rdi,QWORD PTR [rsp+0x20]
    0x221fb4d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221fb52: mov    rdi,QWORD PTR [rsp+0x28]
    0x221fb57: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221fb5c: mov    rdi,QWORD PTR [rsp+0x30]
    0x221fb61: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221fb66: mov    rdi,r12
    0x221fb69: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x221fb6e: mov    rdi,r15
    0x221fb71: call   1f76d40 <_Unwind_Resume@plt>
    0x221fb76: mov    r15,rax
    0x221fb79: jmp    221fb2a
    0x221fb7b: mov    r15,rax
    0x221fb7e: jmp    221fb34
    0x221fb80: mov    r15,rax
    0x221fb83: jmp    221fb3e
    0x221fb85: mov    r15,rax
    0x221fb88: jmp    221fb48
    0x221fb8a: mov    r15,rax
    0x221fb8d: jmp    221fb52
    0x221fb8f: mov    r15,rax
    0x221fb92: jmp    221fb5c
    0x221fb94: mov    r15,rax
    0x221fb97: jmp    221fb66
    */
    throw "TODO: reconstruct 0x221f9f0";
}
// XP2 pending 0x2278030
GameCore::Definition::Adjacency_YieldChange::~Adjacency_YieldChange() {
    /* XP2 assembly
    0x2278030: push   rbx
    0x2278031: mov    rbx,rdi
    0x2278034: mov    rax,QWORD PTR [rip+0x18986e5]        # 3b10720 <vtable for GameCore::Definition::Adjacency_YieldChange+0xed378>
    0x227803b: add    rax,0x10
    0x227803f: mov    QWORD PTR [rbx],rax
    0x2278042: lea    rdi,[rbx+0xb0]
    0x2278049: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227804e: lea    rdi,[rbx+0xa0]
    0x2278055: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227805a: lea    rdi,[rbx+0x90]
    0x2278061: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278066: mov    rdi,rbx
    0x2278069: sub    rdi,0xffffffffffffff80
    0x227806d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278072: lea    rdi,[rbx+0x70]
    0x2278076: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227807b: lea    rdi,[rbx+0x60]
    0x227807f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278084: lea    rdi,[rbx+0x50]
    0x2278088: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227808d: lea    rdi,[rbx+0x40]
    0x2278091: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278096: lea    rdi,[rbx+0x38]
    0x227809a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227809f: lea    rdi,[rbx+0x30]
    0x22780a3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22780a8: lea    rdi,[rbx+0x28]
    0x22780ac: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22780b1: lea    rdi,[rbx+0x20]
    0x22780b5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22780ba: mov    rdi,rbx
    0x22780bd: pop    rbx
    0x22780be: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2278030";
}
// XP2 pending 0x22780d0
GameCore::Definition::Adjacency_YieldChange::~Adjacency_YieldChange() {
    /* XP2 assembly
    0x22780d0: push   rbx
    0x22780d1: mov    rbx,rdi
    0x22780d4: call   1f35ed0 <GameCore::Definition::Adjacency_YieldChange::~Adjacency_YieldChange()@plt>
    0x22780d9: mov    rdi,rbx
    0x22780dc: pop    rbx
    0x22780dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x22780d0";
}
// XP2 pending 0x2281f40
int32 GameCore::Definition::Adjacency_YieldChange::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2281f40: mov    eax,DWORD PTR [rdi+0x10]
    0x2281f43: ret
    */
    throw "TODO: reconstruct 0x2281f40";
}
// XP2 pending 0x221fba0
void GameCore::Definition::Adjacency_YieldChange::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x221fba0: mov    DWORD PTR [rdi+0x10],esi
    0x221fba3: ret
    */
    throw "TODO: reconstruct 0x221fba0";
}
// XP2 pending 0x22a6810
void GameCore::Definition::Adjacency_YieldChange::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22a6810: mov    DWORD PTR [rdi+0x14],esi
    0x22a6813: ret
    */
    throw "TODO: reconstruct 0x22a6810";
}
// XP2 pending 0x21e7550
void GameCore::Definition::Adjacency_YieldChange::SetAdjacentDistrict(const char * adjacentDistrict) {
    /* XP2 assembly
    0x21e7550: push   r14
    0x21e7552: push   rbx
    0x21e7553: push   rax
    0x21e7554: mov    rbx,rdi
    0x21e7557: test   rsi,rsi
    0x21e755a: je     21e7586
    0x21e755c: mov    r14,rsp
    0x21e755f: mov    rdi,r14
    0x21e7562: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21e7567: add    rbx,0x40
    0x21e756b: mov    rdi,rbx
    0x21e756e: mov    rsi,r14
    0x21e7571: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21e7576: mov    rdi,rsp
    0x21e7579: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e757e: add    rsp,0x8
    0x21e7582: pop    rbx
    0x21e7583: pop    r14
    0x21e7585: ret
    0x21e7586: add    rbx,0x40
    0x21e758a: mov    rdi,rbx
    0x21e758d: add    rsp,0x8
    0x21e7591: pop    rbx
    0x21e7592: pop    r14
    0x21e7594: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21e7599: mov    rbx,rax
    0x21e759c: mov    rdi,rsp
    0x21e759f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e75a4: mov    rdi,rbx
    0x21e75a7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21e7550";
}
// XP2 pending 0x21e75b0
void GameCore::Definition::Adjacency_YieldChange::SetAdjacentFeature(const char * adjacentFeature) {
    /* XP2 assembly
    0x21e75b0: push   r14
    0x21e75b2: push   rbx
    0x21e75b3: push   rax
    0x21e75b4: mov    rbx,rdi
    0x21e75b7: test   rsi,rsi
    0x21e75ba: je     21e75e6
    0x21e75bc: mov    r14,rsp
    0x21e75bf: mov    rdi,r14
    0x21e75c2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21e75c7: add    rbx,0x50
    0x21e75cb: mov    rdi,rbx
    0x21e75ce: mov    rsi,r14
    0x21e75d1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21e75d6: mov    rdi,rsp
    0x21e75d9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e75de: add    rsp,0x8
    0x21e75e2: pop    rbx
    0x21e75e3: pop    r14
    0x21e75e5: ret
    0x21e75e6: add    rbx,0x50
    0x21e75ea: mov    rdi,rbx
    0x21e75ed: add    rsp,0x8
    0x21e75f1: pop    rbx
    0x21e75f2: pop    r14
    0x21e75f4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21e75f9: mov    rbx,rax
    0x21e75fc: mov    rdi,rsp
    0x21e75ff: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e7604: mov    rdi,rbx
    0x21e7607: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21e75b0";
}
// XP2 pending 0x21e7610
void GameCore::Definition::Adjacency_YieldChange::SetAdjacentImprovement(const char * adjacentImprovement) {
    /* XP2 assembly
    0x21e7610: push   r14
    0x21e7612: push   rbx
    0x21e7613: push   rax
    0x21e7614: mov    rbx,rdi
    0x21e7617: test   rsi,rsi
    0x21e761a: je     21e7646
    0x21e761c: mov    r14,rsp
    0x21e761f: mov    rdi,r14
    0x21e7622: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21e7627: add    rbx,0x60
    0x21e762b: mov    rdi,rbx
    0x21e762e: mov    rsi,r14
    0x21e7631: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21e7636: mov    rdi,rsp
    0x21e7639: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e763e: add    rsp,0x8
    0x21e7642: pop    rbx
    0x21e7643: pop    r14
    0x21e7645: ret
    0x21e7646: add    rbx,0x60
    0x21e764a: mov    rdi,rbx
    0x21e764d: add    rsp,0x8
    0x21e7651: pop    rbx
    0x21e7652: pop    r14
    0x21e7654: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21e7659: mov    rbx,rax
    0x21e765c: mov    rdi,rsp
    0x21e765f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e7664: mov    rdi,rbx
    0x21e7667: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21e7610";
}
// XP2 pending 0x221fbb0
void GameCore::Definition::Adjacency_YieldChange::SetIsAdjacentNaturalWonder(bool adjacentNaturalWonder) {
    /* XP2 assembly
    0x221fbb0: mov    al,BYTE PTR [rdi+0xc0]
    0x221fbb6: and    al,0xfe
    0x221fbb8: or     al,sil
    0x221fbbb: mov    BYTE PTR [rdi+0xc0],al
    0x221fbc1: ret
    */
    throw "TODO: reconstruct 0x221fbb0";
}
// XP2 pending 0x221fbd0
void GameCore::Definition::Adjacency_YieldChange::SetIsAdjacentResource(bool adjacentResource) {
    /* XP2 assembly
    0x221fbd0: mov    al,BYTE PTR [rdi+0xc0]
    0x221fbd6: add    sil,sil
    0x221fbd9: and    al,0xfd
    0x221fbdb: or     al,sil
    0x221fbde: mov    BYTE PTR [rdi+0xc0],al
    0x221fbe4: ret
    */
    throw "TODO: reconstruct 0x221fbd0";
}
// XP2 pending 0x21e7670
void GameCore::Definition::Adjacency_YieldChange::SetAdjacentResourceClass(const char * adjacentResourceClass) {
    /* XP2 assembly
    0x21e7670: add    rdi,0x20
    0x21e7674: test   rsi,rsi
    0x21e7677: je     21e767e
    0x21e7679: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e767e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21e7670";
}
// XP2 pending 0x221fbf0
void GameCore::Definition::Adjacency_YieldChange::SetIsAdjacentRiver(bool adjacentRiver) {
    /* XP2 assembly
    0x221fbf0: mov    al,BYTE PTR [rdi+0xc0]
    0x221fbf6: shl    sil,0x2
    0x221fbfa: and    al,0xfb
    0x221fbfc: or     al,sil
    0x221fbff: mov    BYTE PTR [rdi+0xc0],al
    0x221fc05: ret
    */
    throw "TODO: reconstruct 0x221fbf0";
}
// XP2 pending 0x221fc10
void GameCore::Definition::Adjacency_YieldChange::SetIsAdjacentSeaResource(bool adjacentSeaResource) {
    /* XP2 assembly
    0x221fc10: mov    al,BYTE PTR [rdi+0xc0]
    0x221fc16: shl    sil,0x3
    0x221fc1a: and    al,0xf7
    0x221fc1c: or     al,sil
    0x221fc1f: mov    BYTE PTR [rdi+0xc0],al
    0x221fc25: ret
    */
    throw "TODO: reconstruct 0x221fc10";
}
// XP2 pending 0x21e7690
void GameCore::Definition::Adjacency_YieldChange::SetAdjacentTerrain(const char * adjacentTerrain) {
    /* XP2 assembly
    0x21e7690: push   r14
    0x21e7692: push   rbx
    0x21e7693: push   rax
    0x21e7694: mov    rbx,rdi
    0x21e7697: test   rsi,rsi
    0x21e769a: je     21e76c6
    0x21e769c: mov    r14,rsp
    0x21e769f: mov    rdi,r14
    0x21e76a2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21e76a7: add    rbx,0x70
    0x21e76ab: mov    rdi,rbx
    0x21e76ae: mov    rsi,r14
    0x21e76b1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21e76b6: mov    rdi,rsp
    0x21e76b9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e76be: add    rsp,0x8
    0x21e76c2: pop    rbx
    0x21e76c3: pop    r14
    0x21e76c5: ret
    0x21e76c6: add    rbx,0x70
    0x21e76ca: mov    rdi,rbx
    0x21e76cd: add    rsp,0x8
    0x21e76d1: pop    rbx
    0x21e76d2: pop    r14
    0x21e76d4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21e76d9: mov    rbx,rax
    0x21e76dc: mov    rdi,rsp
    0x21e76df: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e76e4: mov    rdi,rbx
    0x21e76e7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21e7690";
}
// XP2 pending 0x221fc30
void GameCore::Definition::Adjacency_YieldChange::SetIsAdjacentWonder(bool adjacentWonder) {
    /* XP2 assembly
    0x221fc30: mov    al,BYTE PTR [rdi+0xc0]
    0x221fc36: shl    sil,0x4
    0x221fc3a: and    al,0xef
    0x221fc3c: or     al,sil
    0x221fc3f: mov    BYTE PTR [rdi+0xc0],al
    0x221fc45: ret
    */
    throw "TODO: reconstruct 0x221fc30";
}
// XP2 pending 0x2a41420
const char * GameCore::Definition::Adjacency_YieldChange::GetDescription() const {
    /* XP2 assembly
    0x2a41420: add    rdi,0x28
    0x2a41424: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x2a41420";
}
// XP2 pending 0x21e76f0
void GameCore::Definition::Adjacency_YieldChange::SetDescription(const char * description) {
    /* XP2 assembly
    0x21e76f0: add    rdi,0x28
    0x21e76f4: test   rsi,rsi
    0x21e76f7: je     21e76fe
    0x21e76f9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e76fe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21e76f0";
}
// XP2 pending 0x21e7710
void GameCore::Definition::Adjacency_YieldChange::SetID(const char * iD) {
    /* XP2 assembly
    0x21e7710: add    rdi,0x30
    0x21e7714: test   rsi,rsi
    0x21e7717: je     21e771e
    0x21e7719: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e771e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21e7710";
}
// XP2 pending 0x21e7730
void GameCore::Definition::Adjacency_YieldChange::SetObsoleteCivic(const char * obsoleteCivic) {
    /* XP2 assembly
    0x21e7730: push   r14
    0x21e7732: push   rbx
    0x21e7733: push   rax
    0x21e7734: mov    rbx,rdi
    0x21e7737: test   rsi,rsi
    0x21e773a: je     21e7766
    0x21e773c: mov    r14,rsp
    0x21e773f: mov    rdi,r14
    0x21e7742: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21e7747: sub    rbx,0xffffffffffffff80
    0x21e774b: mov    rdi,rbx
    0x21e774e: mov    rsi,r14
    0x21e7751: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21e7756: mov    rdi,rsp
    0x21e7759: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e775e: add    rsp,0x8
    0x21e7762: pop    rbx
    0x21e7763: pop    r14
    0x21e7765: ret
    0x21e7766: sub    rbx,0xffffffffffffff80
    0x21e776a: mov    rdi,rbx
    0x21e776d: add    rsp,0x8
    0x21e7771: pop    rbx
    0x21e7772: pop    r14
    0x21e7774: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21e7779: mov    rbx,rax
    0x21e777c: mov    rdi,rsp
    0x21e777f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e7784: mov    rdi,rbx
    0x21e7787: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21e7730";
}
// XP2 pending 0x21e7790
void GameCore::Definition::Adjacency_YieldChange::SetObsoleteTech(const char * obsoleteTech) {
    /* XP2 assembly
    0x21e7790: push   r14
    0x21e7792: push   rbx
    0x21e7793: push   rax
    0x21e7794: mov    rbx,rdi
    0x21e7797: test   rsi,rsi
    0x21e779a: je     21e77c9
    0x21e779c: mov    r14,rsp
    0x21e779f: mov    rdi,r14
    0x21e77a2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21e77a7: add    rbx,0x90
    0x21e77ae: mov    rdi,rbx
    0x21e77b1: mov    rsi,r14
    0x21e77b4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21e77b9: mov    rdi,rsp
    0x21e77bc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e77c1: add    rsp,0x8
    0x21e77c5: pop    rbx
    0x21e77c6: pop    r14
    0x21e77c8: ret
    0x21e77c9: add    rbx,0x90
    0x21e77d0: mov    rdi,rbx
    0x21e77d3: add    rsp,0x8
    0x21e77d7: pop    rbx
    0x21e77d8: pop    r14
    0x21e77da: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21e77df: mov    rbx,rax
    0x21e77e2: mov    rdi,rsp
    0x21e77e5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e77ea: mov    rdi,rbx
    0x21e77ed: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21e7790";
}
// XP2 pending 0x221fc50
void GameCore::Definition::Adjacency_YieldChange::SetIsOtherDistrictAdjacent(bool otherDistrictAdjacent) {
    /* XP2 assembly
    0x221fc50: mov    al,BYTE PTR [rdi+0xc0]
    0x221fc56: shl    sil,0x5
    0x221fc5a: and    al,0xdf
    0x221fc5c: or     al,sil
    0x221fc5f: mov    BYTE PTR [rdi+0xc0],al
    0x221fc65: ret
    */
    throw "TODO: reconstruct 0x221fc50";
}
// XP2 pending 0x21e7800
void GameCore::Definition::Adjacency_YieldChange::SetPrereqCivic(const char * prereqCivic) {
    /* XP2 assembly
    0x21e7800: push   r14
    0x21e7802: push   rbx
    0x21e7803: push   rax
    0x21e7804: mov    rbx,rdi
    0x21e7807: test   rsi,rsi
    0x21e780a: je     21e7839
    0x21e780c: mov    r14,rsp
    0x21e780f: mov    rdi,r14
    0x21e7812: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21e7817: add    rbx,0xa0
    0x21e781e: mov    rdi,rbx
    0x21e7821: mov    rsi,r14
    0x21e7824: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21e7829: mov    rdi,rsp
    0x21e782c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e7831: add    rsp,0x8
    0x21e7835: pop    rbx
    0x21e7836: pop    r14
    0x21e7838: ret
    0x21e7839: add    rbx,0xa0
    0x21e7840: mov    rdi,rbx
    0x21e7843: add    rsp,0x8
    0x21e7847: pop    rbx
    0x21e7848: pop    r14
    0x21e784a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21e784f: mov    rbx,rax
    0x21e7852: mov    rdi,rsp
    0x21e7855: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e785a: mov    rdi,rbx
    0x21e785d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21e7800";
}
// XP2 pending 0x21e7870
void GameCore::Definition::Adjacency_YieldChange::SetPrereqTech(const char * prereqTech) {
    /* XP2 assembly
    0x21e7870: push   r14
    0x21e7872: push   rbx
    0x21e7873: push   rax
    0x21e7874: mov    rbx,rdi
    0x21e7877: test   rsi,rsi
    0x21e787a: je     21e78a9
    0x21e787c: mov    r14,rsp
    0x21e787f: mov    rdi,r14
    0x21e7882: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21e7887: add    rbx,0xb0
    0x21e788e: mov    rdi,rbx
    0x21e7891: mov    rsi,r14
    0x21e7894: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21e7899: mov    rdi,rsp
    0x21e789c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e78a1: add    rsp,0x8
    0x21e78a5: pop    rbx
    0x21e78a6: pop    r14
    0x21e78a8: ret
    0x21e78a9: add    rbx,0xb0
    0x21e78b0: mov    rdi,rbx
    0x21e78b3: add    rsp,0x8
    0x21e78b7: pop    rbx
    0x21e78b8: pop    r14
    0x21e78ba: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21e78bf: mov    rbx,rax
    0x21e78c2: mov    rdi,rsp
    0x21e78c5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e78ca: mov    rdi,rbx
    0x21e78cd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21e7870";
}
// XP2 pending 0x221fc70
void GameCore::Definition::Adjacency_YieldChange::SetIsSelf(bool self) {
    /* XP2 assembly
    0x221fc70: mov    al,BYTE PTR [rdi+0xc0]
    0x221fc76: shl    sil,0x6
    0x221fc7a: and    al,0xbf
    0x221fc7c: or     al,sil
    0x221fc7f: mov    BYTE PTR [rdi+0xc0],al
    0x221fc85: ret
    */
    throw "TODO: reconstruct 0x221fc70";
}
// XP2 pending 0x221fc90
void GameCore::Definition::Adjacency_YieldChange::SetTilesRequired(int32 tilesRequired) {
    /* XP2 assembly
    0x221fc90: mov    DWORD PTR [rdi+0x18],esi
    0x221fc93: ret
    */
    throw "TODO: reconstruct 0x221fc90";
}
// XP2 pending 0x221fca0
void GameCore::Definition::Adjacency_YieldChange::SetYieldChange(int32 yieldChange) {
    /* XP2 assembly
    0x221fca0: mov    DWORD PTR [rdi+0x1c],esi
    0x221fca3: ret
    */
    throw "TODO: reconstruct 0x221fca0";
}
// XP2 pending 0x21e78e0
void GameCore::Definition::Adjacency_YieldChange::SetYieldType(const char * yieldType) {
    /* XP2 assembly
    0x21e78e0: add    rdi,0x38
    0x21e78e4: test   rsi,rsi
    0x21e78e7: je     21e78ee
    0x21e78e9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e78ee: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21e78e0";
}
// XP2 pending 0x2281f60
void GameCore::Definition::Adjacency_YieldChange::SetDistrictReference(const GameCore::Definition::District * districtReference) {
    /* XP2 assembly
    0x2281f60: mov    QWORD PTR [rdi+0xc8],rsi
    0x2281f67: ret
    */
    throw "TODO: reconstruct 0x2281f60";
}
// XP2 pending 0x2281ff0
void GameCore::Definition::Adjacency_YieldChange::SetFeatureReference(const GameCore::Definition::Feature * featureReference) {
    /* XP2 assembly
    0x2281ff0: mov    QWORD PTR [rdi+0xd0],rsi
    0x2281ff7: ret
    */
    throw "TODO: reconstruct 0x2281ff0";
}
// XP2 pending 0x2282080
void GameCore::Definition::Adjacency_YieldChange::SetImprovementReference(const GameCore::Definition::Improvement * improvementReference) {
    /* XP2 assembly
    0x2282080: mov    QWORD PTR [rdi+0xd8],rsi
    0x2282087: ret
    */
    throw "TODO: reconstruct 0x2282080";
}
// XP2 pending 0x22820b0
void GameCore::Definition::Adjacency_YieldChange::SetObsoleteCivicReference(const GameCore::Definition::Civic * obsoleteCivicReference) {
    /* XP2 assembly
    0x22820b0: mov    QWORD PTR [rdi+0xe0],rsi
    0x22820b7: ret
    */
    throw "TODO: reconstruct 0x22820b0";
}
// XP2 pending 0x22820e0
void GameCore::Definition::Adjacency_YieldChange::SetObsoleteTechReference(const GameCore::Definition::Technology * obsoleteTechReference) {
    /* XP2 assembly
    0x22820e0: mov    QWORD PTR [rdi+0xe8],rsi
    0x22820e7: ret
    */
    throw "TODO: reconstruct 0x22820e0";
}
// XP2 pending 0x2282110
void GameCore::Definition::Adjacency_YieldChange::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) {
    /* XP2 assembly
    0x2282110: mov    QWORD PTR [rdi+0xf0],rsi
    0x2282117: ret
    */
    throw "TODO: reconstruct 0x2282110";
}
// XP2 pending 0x2282140
void GameCore::Definition::Adjacency_YieldChange::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x2282140: mov    QWORD PTR [rdi+0xf8],rsi
    0x2282147: ret
    */
    throw "TODO: reconstruct 0x2282140";
}
// XP2 pending 0x22821d0
void GameCore::Definition::Adjacency_YieldChange::SetTerrainReference(const GameCore::Definition::Terrain * terrainReference) {
    /* XP2 assembly
    0x22821d0: mov    QWORD PTR [rdi+0x100],rsi
    0x22821d7: ret
    */
    throw "TODO: reconstruct 0x22821d0";
}
// XP2 pending 0x2282200
void GameCore::Definition::Adjacency_YieldChange::SetYieldTypeReference(const GameCore::Definition::Yield * yieldTypeReference) {
    /* XP2 assembly
    0x2282200: mov    QWORD PTR [rdi+0x108],rsi
    0x2282207: ret
    */
    throw "TODO: reconstruct 0x2282200";
}
// XP2 pending 0x231a970
void GameCore::Definition::Adjacency_YieldChange::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231a970: ret
    */
    throw "TODO: reconstruct 0x231a970";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Adjacency_YieldChangeCollectionBuilder
// XP2 pending 0x21e7900
GameCore::Definition::Adjacency_YieldChange * GameCore::Definition::Adjacency_YieldChangeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21e7900: push   r14
    0x21e7902: push   rbx
    0x21e7903: push   rax
    0x21e7904: mov    rbx,rdi
    0x21e7907: mov    edi,0x110
    0x21e790c: call   1e72570 <operator new(unsigned long)@plt>
    0x21e7911: mov    r14,rax
    0x21e7914: xor    esi,esi
    0x21e7916: mov    edx,0x110
    0x21e791b: mov    rdi,r14
    0x21e791e: call   1f59c70 <memset@plt>
    0x21e7923: mov    rdi,r14
    0x21e7926: call   1e810d0 <GameCore::Definition::Adjacency_YieldChange::Adjacency_YieldChange()@plt>
    0x21e792b: mov    rax,QWORD PTR [rbx]
    0x21e792e: xor    esi,esi
    0x21e7930: mov    rdi,rbx
    0x21e7933: call   QWORD PTR [rax+0xf8]
    0x21e7939: mov    rdi,r14
    0x21e793c: mov    esi,eax
    0x21e793e: call   1e77df0 <GameCore::Definition::Adjacency_YieldChange::SetDatabaseRowId(int)@plt>
    0x21e7943: mov    rax,QWORD PTR [rbx]
    0x21e7946: mov    esi,0x1
    0x21e794b: mov    rdi,rbx
    0x21e794e: call   QWORD PTR [rax+0xd0]
    0x21e7954: cmp    eax,0x5
    0x21e7957: jne    21e7960
    0x21e7959: xor    esi,esi
    0x21e795b: mov    rdi,r14
    0x21e795e: jmp    21e7977
    0x21e7960: mov    rax,QWORD PTR [rbx]
    0x21e7963: mov    esi,0x1
    0x21e7968: mov    rdi,rbx
    0x21e796b: call   QWORD PTR [rax+0xe8]
    0x21e7971: mov    rdi,r14
    0x21e7974: mov    rsi,rax
    0x21e7977: call   1f30be0 <GameCore::Definition::Adjacency_YieldChange::SetAdjacentDistrict(char const*)@plt>
    0x21e797c: mov    rax,QWORD PTR [rbx]
    0x21e797f: mov    esi,0x2
    0x21e7984: mov    rdi,rbx
    0x21e7987: call   QWORD PTR [rax+0xd0]
    0x21e798d: cmp    eax,0x5
    0x21e7990: jne    21e7999
    0x21e7992: xor    esi,esi
    0x21e7994: mov    rdi,r14
    0x21e7997: jmp    21e79b0
    0x21e7999: mov    rax,QWORD PTR [rbx]
    0x21e799c: mov    esi,0x2
    0x21e79a1: mov    rdi,rbx
    0x21e79a4: call   QWORD PTR [rax+0xe8]
    0x21e79aa: mov    rdi,r14
    0x21e79ad: mov    rsi,rax
    0x21e79b0: call   1f0afb0 <GameCore::Definition::Adjacency_YieldChange::SetAdjacentFeature(char const*)@plt>
    0x21e79b5: mov    rax,QWORD PTR [rbx]
    0x21e79b8: mov    esi,0x3
    0x21e79bd: mov    rdi,rbx
    0x21e79c0: call   QWORD PTR [rax+0xd0]
    0x21e79c6: cmp    eax,0x5
    0x21e79c9: jne    21e79d2
    0x21e79cb: xor    esi,esi
    0x21e79cd: mov    rdi,r14
    0x21e79d0: jmp    21e79e9
    0x21e79d2: mov    rax,QWORD PTR [rbx]
    0x21e79d5: mov    esi,0x3
    0x21e79da: mov    rdi,rbx
    0x21e79dd: call   QWORD PTR [rax+0xe8]
    0x21e79e3: mov    rdi,r14
    0x21e79e6: mov    rsi,rax
    0x21e79e9: call   1e40340 <GameCore::Definition::Adjacency_YieldChange::SetAdjacentImprovement(char const*)@plt>
    0x21e79ee: mov    rax,QWORD PTR [rbx]
    0x21e79f1: mov    esi,0x4
    0x21e79f6: mov    rdi,rbx
    0x21e79f9: call   QWORD PTR [rax+0xf0]
    0x21e79ff: movzx  esi,al
    0x21e7a02: mov    rdi,r14
    0x21e7a05: call   1faebc0 <GameCore::Definition::Adjacency_YieldChange::SetIsAdjacentNaturalWonder(bool)@plt>
    0x21e7a0a: mov    rax,QWORD PTR [rbx]
    0x21e7a0d: mov    esi,0x5
    0x21e7a12: mov    rdi,rbx
    0x21e7a15: call   QWORD PTR [rax+0xf0]
    0x21e7a1b: movzx  esi,al
    0x21e7a1e: mov    rdi,r14
    0x21e7a21: call   1e06910 <GameCore::Definition::Adjacency_YieldChange::SetIsAdjacentResource(bool)@plt>
    0x21e7a26: mov    rax,QWORD PTR [rbx]
    0x21e7a29: mov    esi,0x6
    0x21e7a2e: mov    rdi,rbx
    0x21e7a31: call   QWORD PTR [rax+0xe8]
    0x21e7a37: mov    rdi,r14
    0x21e7a3a: mov    rsi,rax
    0x21e7a3d: call   1ed1f80 <GameCore::Definition::Adjacency_YieldChange::SetAdjacentResourceClass(char const*)@plt>
    0x21e7a42: mov    rax,QWORD PTR [rbx]
    0x21e7a45: mov    esi,0x7
    0x21e7a4a: mov    rdi,rbx
    0x21e7a4d: call   QWORD PTR [rax+0xf0]
    0x21e7a53: movzx  esi,al
    0x21e7a56: mov    rdi,r14
    0x21e7a59: call   1ed5710 <GameCore::Definition::Adjacency_YieldChange::SetIsAdjacentRiver(bool)@plt>
    0x21e7a5e: mov    rax,QWORD PTR [rbx]
    0x21e7a61: mov    esi,0x8
    0x21e7a66: mov    rdi,rbx
    0x21e7a69: call   QWORD PTR [rax+0xf0]
    0x21e7a6f: movzx  esi,al
    0x21e7a72: mov    rdi,r14
    0x21e7a75: call   1f58660 <GameCore::Definition::Adjacency_YieldChange::SetIsAdjacentSeaResource(bool)@plt>
    0x21e7a7a: mov    rax,QWORD PTR [rbx]
    0x21e7a7d: mov    esi,0x9
    0x21e7a82: mov    rdi,rbx
    0x21e7a85: call   QWORD PTR [rax+0xd0]
    0x21e7a8b: cmp    eax,0x5
    0x21e7a8e: jne    21e7a97
    0x21e7a90: xor    esi,esi
    0x21e7a92: mov    rdi,r14
    0x21e7a95: jmp    21e7aae
    0x21e7a97: mov    rax,QWORD PTR [rbx]
    0x21e7a9a: mov    esi,0x9
    0x21e7a9f: mov    rdi,rbx
    0x21e7aa2: call   QWORD PTR [rax+0xe8]
    0x21e7aa8: mov    rdi,r14
    0x21e7aab: mov    rsi,rax
    0x21e7aae: call   1e15eb0 <GameCore::Definition::Adjacency_YieldChange::SetAdjacentTerrain(char const*)@plt>
    0x21e7ab3: mov    rax,QWORD PTR [rbx]
    0x21e7ab6: mov    esi,0xa
    0x21e7abb: mov    rdi,rbx
    0x21e7abe: call   QWORD PTR [rax+0xf0]
    0x21e7ac4: movzx  esi,al
    0x21e7ac7: mov    rdi,r14
    0x21e7aca: call   1f5e190 <GameCore::Definition::Adjacency_YieldChange::SetIsAdjacentWonder(bool)@plt>
    0x21e7acf: mov    rax,QWORD PTR [rbx]
    0x21e7ad2: mov    esi,0xb
    0x21e7ad7: mov    rdi,rbx
    0x21e7ada: call   QWORD PTR [rax+0xe8]
    0x21e7ae0: mov    rdi,r14
    0x21e7ae3: mov    rsi,rax
    0x21e7ae6: call   1f3a690 <GameCore::Definition::Adjacency_YieldChange::SetDescription(char const*)@plt>
    0x21e7aeb: mov    rax,QWORD PTR [rbx]
    0x21e7aee: mov    esi,0xc
    0x21e7af3: mov    rdi,rbx
    0x21e7af6: call   QWORD PTR [rax+0xe8]
    0x21e7afc: mov    rdi,r14
    0x21e7aff: mov    rsi,rax
    0x21e7b02: call   1eaf670 <GameCore::Definition::Adjacency_YieldChange::SetID(char const*)@plt>
    0x21e7b07: mov    rax,QWORD PTR [rbx]
    0x21e7b0a: mov    esi,0xd
    0x21e7b0f: mov    rdi,rbx
    0x21e7b12: call   QWORD PTR [rax+0xd0]
    0x21e7b18: cmp    eax,0x5
    0x21e7b1b: jne    21e7b24
    0x21e7b1d: xor    esi,esi
    0x21e7b1f: mov    rdi,r14
    0x21e7b22: jmp    21e7b3b
    0x21e7b24: mov    rax,QWORD PTR [rbx]
    0x21e7b27: mov    esi,0xd
    0x21e7b2c: mov    rdi,rbx
    0x21e7b2f: call   QWORD PTR [rax+0xe8]
    0x21e7b35: mov    rdi,r14
    0x21e7b38: mov    rsi,rax
    0x21e7b3b: call   1eb8720 <GameCore::Definition::Adjacency_YieldChange::SetObsoleteCivic(char const*)@plt>
    0x21e7b40: mov    rax,QWORD PTR [rbx]
    0x21e7b43: mov    esi,0xe
    0x21e7b48: mov    rdi,rbx
    0x21e7b4b: call   QWORD PTR [rax+0xd0]
    0x21e7b51: cmp    eax,0x5
    0x21e7b54: jne    21e7b5d
    0x21e7b56: xor    esi,esi
    0x21e7b58: mov    rdi,r14
    0x21e7b5b: jmp    21e7b74
    0x21e7b5d: mov    rax,QWORD PTR [rbx]
    0x21e7b60: mov    esi,0xe
    0x21e7b65: mov    rdi,rbx
    0x21e7b68: call   QWORD PTR [rax+0xe8]
    0x21e7b6e: mov    rdi,r14
    0x21e7b71: mov    rsi,rax
    0x21e7b74: call   1e73c30 <GameCore::Definition::Adjacency_YieldChange::SetObsoleteTech(char const*)@plt>
    0x21e7b79: mov    rax,QWORD PTR [rbx]
    0x21e7b7c: mov    esi,0xf
    0x21e7b81: mov    rdi,rbx
    0x21e7b84: call   QWORD PTR [rax+0xf0]
    0x21e7b8a: movzx  esi,al
    0x21e7b8d: mov    rdi,r14
    0x21e7b90: call   1e5a630 <GameCore::Definition::Adjacency_YieldChange::SetIsOtherDistrictAdjacent(bool)@plt>
    0x21e7b95: mov    rax,QWORD PTR [rbx]
    0x21e7b98: mov    esi,0x10
    0x21e7b9d: mov    rdi,rbx
    0x21e7ba0: call   QWORD PTR [rax+0xd0]
    0x21e7ba6: cmp    eax,0x5
    0x21e7ba9: jne    21e7bb2
    0x21e7bab: xor    esi,esi
    0x21e7bad: mov    rdi,r14
    0x21e7bb0: jmp    21e7bc9
    0x21e7bb2: mov    rax,QWORD PTR [rbx]
    0x21e7bb5: mov    esi,0x10
    0x21e7bba: mov    rdi,rbx
    0x21e7bbd: call   QWORD PTR [rax+0xe8]
    0x21e7bc3: mov    rdi,r14
    0x21e7bc6: mov    rsi,rax
    0x21e7bc9: call   1ee5aa0 <GameCore::Definition::Adjacency_YieldChange::SetPrereqCivic(char const*)@plt>
    0x21e7bce: mov    rax,QWORD PTR [rbx]
    0x21e7bd1: mov    esi,0x11
    0x21e7bd6: mov    rdi,rbx
    0x21e7bd9: call   QWORD PTR [rax+0xd0]
    0x21e7bdf: cmp    eax,0x5
    0x21e7be2: jne    21e7beb
    0x21e7be4: xor    esi,esi
    0x21e7be6: mov    rdi,r14
    0x21e7be9: jmp    21e7c02
    0x21e7beb: mov    rax,QWORD PTR [rbx]
    0x21e7bee: mov    esi,0x11
    0x21e7bf3: mov    rdi,rbx
    0x21e7bf6: call   QWORD PTR [rax+0xe8]
    0x21e7bfc: mov    rdi,r14
    0x21e7bff: mov    rsi,rax
    0x21e7c02: call   1f2e8f0 <GameCore::Definition::Adjacency_YieldChange::SetPrereqTech(char const*)@plt>
    0x21e7c07: mov    rax,QWORD PTR [rbx]
    0x21e7c0a: mov    esi,0x12
    0x21e7c0f: mov    rdi,rbx
    0x21e7c12: call   QWORD PTR [rax+0xf0]
    0x21e7c18: movzx  esi,al
    0x21e7c1b: mov    rdi,r14
    0x21e7c1e: call   1ed3c30 <GameCore::Definition::Adjacency_YieldChange::SetIsSelf(bool)@plt>
    0x21e7c23: mov    rax,QWORD PTR [rbx]
    0x21e7c26: mov    esi,0x13
    0x21e7c2b: mov    rdi,rbx
    0x21e7c2e: call   QWORD PTR [rax+0xf8]
    0x21e7c34: mov    rdi,r14
    0x21e7c37: mov    esi,eax
    0x21e7c39: call   1e7c140 <GameCore::Definition::Adjacency_YieldChange::SetTilesRequired(int)@plt>
    0x21e7c3e: mov    rax,QWORD PTR [rbx]
    0x21e7c41: mov    esi,0x14
    0x21e7c46: mov    rdi,rbx
    0x21e7c49: call   QWORD PTR [rax+0xf8]
    0x21e7c4f: mov    rdi,r14
    0x21e7c52: mov    esi,eax
    0x21e7c54: call   1ee9820 <GameCore::Definition::Adjacency_YieldChange::SetYieldChange(int)@plt>
    0x21e7c59: mov    rax,QWORD PTR [rbx]
    0x21e7c5c: mov    esi,0x15
    0x21e7c61: mov    rdi,rbx
    0x21e7c64: call   QWORD PTR [rax+0xe8]
    0x21e7c6a: mov    rdi,r14
    0x21e7c6d: mov    rsi,rax
    0x21e7c70: call   1f00590 <GameCore::Definition::Adjacency_YieldChange::SetYieldType(char const*)@plt>
    0x21e7c75: mov    rax,r14
    0x21e7c78: add    rsp,0x8
    0x21e7c7c: pop    rbx
    0x21e7c7d: pop    r14
    0x21e7c7f: ret
    0x21e7c80: mov    rbx,rax
    0x21e7c83: mov    rdi,r14
    0x21e7c86: call   1e79f60 <operator delete(void*)@plt>
    0x21e7c8b: mov    rdi,rbx
    0x21e7c8e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21e7900";
}
// XP2 pending 0x21e7ca0
const char * GameCore::Definition::Adjacency_YieldChangeCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21e7ca0: lea    rax,[rip+0xc4dfd5]        # 2e35c7c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5c>
    0x21e7ca7: ret
    */
    throw "TODO: reconstruct 0x21e7ca0";
}
// XP2 pending 0x21e7cb0
const char * GameCore::Definition::Adjacency_YieldChangeCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21e7cb0: lea    rax,[rip+0xc4dff1]        # 2e35ca8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x88>
    0x21e7cb7: ret
    */
    throw "TODO: reconstruct 0x21e7cb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Adjacency_YieldChangeDistrictReferencePropertyBuilder
// XP2 pending 0x2281f10
const char * GameCore::Definition::Adjacency_YieldChangeDistrictReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2281f10: lea    rax,[rip+0xbc1cd0]        # 2e43be7 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xdfc7>
    0x2281f17: ret
    */
    throw "TODO: reconstruct 0x2281f10";
}
// XP2 pending 0x2281f50
void GameCore::Definition::Adjacency_YieldChangeDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::District * districtReference) {
    /* XP2 assembly
    0x2281f50: jmp    1e8ace0 <GameCore::Definition::Adjacency_YieldChange::SetDistrictReference(GameCore::Definition::District const*)@plt>
    */
    throw "TODO: reconstruct 0x2281f50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Adjacency_YieldChangeFeatureReferencePropertyBuilder
// XP2 pending 0x2281f70
const char * GameCore::Definition::Adjacency_YieldChangeFeatureReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2281f70: lea    rax,[rip+0xbc1d17]        # 2e43c8e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xe06e>
    0x2281f77: ret
    */
    throw "TODO: reconstruct 0x2281f70";
}
// XP2 pending 0x2281fd0
void GameCore::Definition::Adjacency_YieldChangeFeatureReferencePropertyBuilder::AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::Feature * featureReference) {
    /* XP2 assembly
    0x2281fd0: jmp    1f36b80 <GameCore::Definition::Adjacency_YieldChange::SetFeatureReference(GameCore::Definition::Feature const*)@plt>
    */
    throw "TODO: reconstruct 0x2281fd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Adjacency_YieldChangeImprovementReferencePropertyBuilder
// XP2 pending 0x2282000
const char * GameCore::Definition::Adjacency_YieldChangeImprovementReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2282000: lea    rax,[rip+0xbc1d2b]        # 2e43d32 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xe112>
    0x2282007: ret
    */
    throw "TODO: reconstruct 0x2282000";
}
// XP2 pending 0x2282060
void GameCore::Definition::Adjacency_YieldChangeImprovementReferencePropertyBuilder::AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::Improvement * improvementReference) {
    /* XP2 assembly
    0x2282060: jmp    1f80e80 <GameCore::Definition::Adjacency_YieldChange::SetImprovementReference(GameCore::Definition::Improvement const*)@plt>
    */
    throw "TODO: reconstruct 0x2282060";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Adjacency_YieldChangeObsoleteCivicReferencePropertyBuilder
// XP2 pending 0x2282090
const char * GameCore::Definition::Adjacency_YieldChangeObsoleteCivicReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2282090: lea    rax,[rip+0xbc1d4b]        # 2e43de2 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xe1c2>
    0x2282097: ret
    */
    throw "TODO: reconstruct 0x2282090";
}
// XP2 pending 0x22820a0
void GameCore::Definition::Adjacency_YieldChangeObsoleteCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::Civic * obsoleteCivicReference) {
    /* XP2 assembly
    0x22820a0: jmp    1e40e20 <GameCore::Definition::Adjacency_YieldChange::SetObsoleteCivicReference(GameCore::Definition::Civic const*)@plt>
    */
    throw "TODO: reconstruct 0x22820a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Adjacency_YieldChangeObsoleteTechReferencePropertyBuilder
// XP2 pending 0x22820c0
const char * GameCore::Definition::Adjacency_YieldChangeObsoleteTechReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22820c0: lea    rax,[rip+0xbc1db9]        # 2e43e80 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xe260>
    0x22820c7: ret
    */
    throw "TODO: reconstruct 0x22820c0";
}
// XP2 pending 0x22820d0
void GameCore::Definition::Adjacency_YieldChangeObsoleteTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::Technology * obsoleteTechReference) {
    /* XP2 assembly
    0x22820d0: jmp    1f51390 <GameCore::Definition::Adjacency_YieldChange::SetObsoleteTechReference(GameCore::Definition::Technology const*)@plt>
    */
    throw "TODO: reconstruct 0x22820d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Adjacency_YieldChangePrereqCivicReferencePropertyBuilder
// XP2 pending 0x22820f0
const char * GameCore::Definition::Adjacency_YieldChangePrereqCivicReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22820f0: lea    rax,[rip+0xbc1e31]        # 2e43f28 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xe308>
    0x22820f7: ret
    */
    throw "TODO: reconstruct 0x22820f0";
}
// XP2 pending 0x2282100
void GameCore::Definition::Adjacency_YieldChangePrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::Civic * prereqCivicReference) {
    /* XP2 assembly
    0x2282100: jmp    1e16800 <GameCore::Definition::Adjacency_YieldChange::SetPrereqCivicReference(GameCore::Definition::Civic const*)@plt>
    */
    throw "TODO: reconstruct 0x2282100";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Adjacency_YieldChangePrereqTechReferencePropertyBuilder
// XP2 pending 0x2282120
const char * GameCore::Definition::Adjacency_YieldChangePrereqTechReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2282120: lea    rax,[rip+0xbc1e9d]        # 2e43fc4 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xe3a4>
    0x2282127: ret
    */
    throw "TODO: reconstruct 0x2282120";
}
// XP2 pending 0x2282130
void GameCore::Definition::Adjacency_YieldChangePrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x2282130: jmp    1ebf780 <GameCore::Definition::Adjacency_YieldChange::SetPrereqTechReference(GameCore::Definition::Technology const*)@plt>
    */
    throw "TODO: reconstruct 0x2282130";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Adjacency_YieldChangeTerrainReferencePropertyBuilder
// XP2 pending 0x2282150
const char * GameCore::Definition::Adjacency_YieldChangeTerrainReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2282150: lea    rax,[rip+0xbc1f13]        # 2e4406a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xe44a>
    0x2282157: ret
    */
    throw "TODO: reconstruct 0x2282150";
}
// XP2 pending 0x22821b0
void GameCore::Definition::Adjacency_YieldChangeTerrainReferencePropertyBuilder::AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::Terrain * terrainReference) {
    /* XP2 assembly
    0x22821b0: jmp    1e84260 <GameCore::Definition::Adjacency_YieldChange::SetTerrainReference(GameCore::Definition::Terrain const*)@plt>
    */
    throw "TODO: reconstruct 0x22821b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Adjacency_YieldChangeYieldTypeReferencePropertyBuilder
// XP2 pending 0x22821e0
const char * GameCore::Definition::Adjacency_YieldChangeYieldTypeReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22821e0: lea    rax,[rip+0xbc1f27]        # 2e4410e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xe4ee>
    0x22821e7: ret
    */
    throw "TODO: reconstruct 0x22821e0";
}
// XP2 pending 0x22821f0
void GameCore::Definition::Adjacency_YieldChangeYieldTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::Yield * yieldTypeReference) {
    /* XP2 assembly
    0x22821f0: jmp    1f60840 <GameCore::Definition::Adjacency_YieldChange::SetYieldTypeReference(GameCore::Definition::Yield const*)@plt>
    */
    throw "TODO: reconstruct 0x22821f0";
}
#endif // XP2 scaffold
