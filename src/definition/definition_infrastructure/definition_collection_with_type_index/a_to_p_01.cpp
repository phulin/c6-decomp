
#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>
// XP2 pending 0x22463f0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22463f0: xorps  xmm0,xmm0
    0x22463f3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x22463f7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x22463fb: movups XMMWORD PTR [rdi],xmm0
    0x22463fe: ret
    */
    throw "TODO: reconstruct 0x22463f0";
}
// XP2 pending 0x224a030
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x224a030: push   rbx
    0x224a031: mov    rbx,rdi
    0x224a034: call   1e4e580 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::clear()@plt>
    0x224a039: lea    rdi,[rbx+0x18]
    0x224a03d: call   1f83c60 <std::__1::__vector_base<GameCore::Definition::Agenda*, std::__1::allocator<GameCore::Definition::Agenda*> >::~__vector_base()@plt>
    0x224a042: mov    rdi,rbx
    0x224a045: pop    rbx
    0x224a046: jmp    1f83c60 <std::__1::__vector_base<GameCore::Definition::Agenda*, std::__1::allocator<GameCore::Definition::Agenda*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x224a030";
}
// XP2 pending 0x229db20
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::clear() {
    /* XP2 assembly
    0x229db20: push   r15
    0x229db22: push   r14
    0x229db24: push   rbx
    0x229db25: mov    r14,rdi
    0x229db28: mov    rbx,QWORD PTR [r14]
    0x229db2b: mov    r15,QWORD PTR [r14+0x8]
    0x229db2f: cmp    rbx,r15
    0x229db32: je     229db57
    0x229db34: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229db40: mov    rdi,QWORD PTR [rbx]
    0x229db43: test   rdi,rdi
    0x229db46: je     229db4e
    0x229db48: mov    rax,QWORD PTR [rdi]
    0x229db4b: call   QWORD PTR [rax+0x8]
    0x229db4e: add    rbx,0x8
    0x229db52: cmp    r15,rbx
    0x229db55: jne    229db40
    0x229db57: mov    rax,QWORD PTR [r14]
    0x229db5a: mov    rcx,QWORD PTR [r14+0x18]
    0x229db5e: mov    QWORD PTR [r14+0x8],rax
    0x229db62: mov    QWORD PTR [r14+0x20],rcx
    0x229db66: pop    rbx
    0x229db67: pop    r14
    0x229db69: pop    r15
    0x229db6b: ret
    */
    throw "TODO: reconstruct 0x229db20";
}
// XP2 pending 0x22a6e00
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22a6e00: push   r14
    0x22a6e02: push   rbx
    0x22a6e03: push   rax
    0x22a6e04: mov    rbx,rdi
    0x22a6e07: mov    r14d,esi
    0x22a6e0a: mov    rsi,r14
    0x22a6e0d: call   1f59d40 <std::__1::vector<GameCore::Definition::Agenda*, std::__1::allocator<GameCore::Definition::Agenda*> >::reserve(unsigned long)@plt>
    0x22a6e12: add    rbx,0x18
    0x22a6e16: mov    rdi,rbx
    0x22a6e19: mov    rsi,r14
    0x22a6e1c: add    rsp,0x8
    0x22a6e20: pop    rbx
    0x22a6e21: pop    r14
    0x22a6e23: jmp    1f59d40 <std::__1::vector<GameCore::Definition::Agenda*, std::__1::allocator<GameCore::Definition::Agenda*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22a6e00";
}
// XP2 pending 0x22a6e40
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::push_back(GameCore::Definition::Agenda * value) {
    /* XP2 assembly
    0x22a6e40: push   r14
    0x22a6e42: push   rbx
    0x22a6e43: push   rax
    0x22a6e44: mov    rbx,rdi
    0x22a6e47: mov    QWORD PTR [rsp],rsi
    0x22a6e4b: test   rsi,rsi
    0x22a6e4e: je     22a6e98
    0x22a6e50: mov    rax,QWORD PTR [rbx+0x8]
    0x22a6e54: cmp    rax,QWORD PTR [rbx+0x10]
    0x22a6e58: jae    22a6e68
    0x22a6e5a: mov    rcx,QWORD PTR [rsp]
    0x22a6e5e: mov    QWORD PTR [rax],rcx
    0x22a6e61: add    QWORD PTR [rbx+0x8],0x8
    0x22a6e66: jmp    22a6e73
    0x22a6e68: mov    rsi,rsp
    0x22a6e6b: mov    rdi,rbx
    0x22a6e6e: call   1fa6920 <void std::__1::vector<GameCore::Definition::Agenda*, std::__1::allocator<GameCore::Definition::Agenda*> >::__emplace_back_slow_path<GameCore::Definition::Agenda*&>(GameCore::Definition::Agenda*&)@plt>
    0x22a6e73: mov    rdi,QWORD PTR [rbx+0x18]
    0x22a6e77: mov    rsi,QWORD PTR [rbx+0x20]
    0x22a6e7b: lea    rbx,[rbx+0x18]
    0x22a6e7f: mov    r14,rsp
    0x22a6e82: mov    rdx,r14
    0x22a6e85: call   1f21220 <std::__1::__wrap_iter<GameCore::Definition::Agenda**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Agenda**>, GameCore::Definition::Agenda*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::push_back(GameCore::Definition::Agenda*)::{lambda(GameCore::Definition::Agenda const*, GameCore::Definition::Agenda const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Agenda**>, std::__1::__wrap_iter<GameCore::Definition::Agenda**>, GameCore::Definition::Agenda* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::push_back(GameCore::Definition::Agenda*)::{lambda(GameCore::Definition::Agenda const*, GameCore::Definition::Agenda const*)#1})@plt>
    0x22a6e8a: mov    rdi,rbx
    0x22a6e8d: mov    rsi,rax
    0x22a6e90: mov    rdx,r14
    0x22a6e93: call   1e7f490 <std::__1::__wrap_iter<GameCore::Definition::Agenda**> std::__1::vector<GameCore::Definition::Agenda*, std::__1::allocator<GameCore::Definition::Agenda*> >::emplace<GameCore::Definition::Agenda*&>(std::__1::__wrap_iter<GameCore::Definition::Agenda* const*>, GameCore::Definition::Agenda*&)@plt>
    0x22a6e98: add    rsp,0x8
    0x22a6e9c: pop    rbx
    0x22a6e9d: pop    r14
    0x22a6e9f: ret
    */
    throw "TODO: reconstruct 0x22a6e40";
}
// XP2 pending 0x2282280
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::begin() {
    /* XP2 assembly
    0x2282280: mov    rax,QWORD PTR [rdi]
    0x2282283: ret
    */
    throw "TODO: reconstruct 0x2282280";
}
// XP2 pending 0x2282290
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::end() {
    /* XP2 assembly
    0x2282290: mov    rax,QWORD PTR [rdi+0x8]
    0x2282294: ret
    */
    throw "TODO: reconstruct 0x2282290";
}
// XP2 pending 0x210b3b0
const GameCore::Definition::Agenda * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x210b3b0: push   rbp
    0x210b3b1: push   r15
    0x210b3b3: push   r14
    0x210b3b5: push   rbx
    0x210b3b6: push   rax
    0x210b3b7: mov    r15d,esi
    0x210b3ba: mov    rbx,QWORD PTR [rdi]
    0x210b3bd: mov    rbp,QWORD PTR [rdi+0x8]
    0x210b3c1: xor    r14d,r14d
    0x210b3c4: cmp    rbx,rbp
    0x210b3c7: je     210b3eb
    0x210b3c9: nop    DWORD PTR [rax+0x0]
    0x210b3d0: mov    rdi,QWORD PTR [rbx]
    0x210b3d3: call   1e5c1c0 <GameCore::Definition::Agenda::GetDatabaseRowId() const@plt>
    0x210b3d8: cmp    eax,r15d
    0x210b3db: je     210b3e8
    0x210b3dd: add    rbx,0x8
    0x210b3e1: cmp    rbp,rbx
    0x210b3e4: jne    210b3d0
    0x210b3e6: jmp    210b3eb
    0x210b3e8: mov    r14,QWORD PTR [rbx]
    0x210b3eb: mov    rax,r14
    0x210b3ee: add    rsp,0x8
    0x210b3f2: pop    rbx
    0x210b3f3: pop    r14
    0x210b3f5: pop    r15
    0x210b3f7: pop    rbp
    0x210b3f8: ret
    */
    throw "TODO: reconstruct 0x210b3b0";
}
// XP2 pending 0x21de220
const GameCore::Definition::Agenda * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::Find(const char * t) const {
    /* XP2 assembly
    0x21de220: push   rbx
    0x21de221: mov    rbx,rdi
    0x21de224: mov    rdi,rsi
    0x21de227: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21de22c: mov    rdi,rbx
    0x21de22f: mov    esi,eax
    0x21de231: pop    rbx
    0x21de232: jmp    1f39790 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::Find(unsigned int) const@plt>
    */
    throw "TODO: reconstruct 0x21de220";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag>
// XP2 pending 0x2246410
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246410: xorps  xmm0,xmm0
    0x2246413: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246417: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224641b: movups XMMWORD PTR [rdi],xmm0
    0x224641e: ret
    */
    throw "TODO: reconstruct 0x2246410";
}
// XP2 pending 0x2249ff0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2249ff0: push   rbx
    0x2249ff1: mov    rbx,rdi
    0x2249ff4: call   1eee4c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag>::clear()@plt>
    0x2249ff9: lea    rdi,[rbx+0x18]
    0x2249ffd: call   1f88a00 <std::__1::__vector_base<GameCore::Definition::AgendaTag*, std::__1::allocator<GameCore::Definition::AgendaTag*> >::~__vector_base()@plt>
    0x224a002: mov    rdi,rbx
    0x224a005: pop    rbx
    0x224a006: jmp    1f88a00 <std::__1::__vector_base<GameCore::Definition::AgendaTag*, std::__1::allocator<GameCore::Definition::AgendaTag*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2249ff0";
}
// XP2 pending 0x229dc00
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag>::clear() {
    /* XP2 assembly
    0x229dc00: push   r15
    0x229dc02: push   r14
    0x229dc04: push   rbx
    0x229dc05: mov    r14,rdi
    0x229dc08: mov    rbx,QWORD PTR [r14]
    0x229dc0b: mov    r15,QWORD PTR [r14+0x8]
    0x229dc0f: cmp    rbx,r15
    0x229dc12: je     229dc37
    0x229dc14: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229dc20: mov    rdi,QWORD PTR [rbx]
    0x229dc23: test   rdi,rdi
    0x229dc26: je     229dc2e
    0x229dc28: mov    rax,QWORD PTR [rdi]
    0x229dc2b: call   QWORD PTR [rax+0x8]
    0x229dc2e: add    rbx,0x8
    0x229dc32: cmp    r15,rbx
    0x229dc35: jne    229dc20
    0x229dc37: mov    rax,QWORD PTR [r14]
    0x229dc3a: mov    rcx,QWORD PTR [r14+0x18]
    0x229dc3e: mov    QWORD PTR [r14+0x8],rax
    0x229dc42: mov    QWORD PTR [r14+0x20],rcx
    0x229dc46: pop    rbx
    0x229dc47: pop    r14
    0x229dc49: pop    r15
    0x229dc4b: ret
    */
    throw "TODO: reconstruct 0x229dc00";
}
// XP2 pending 0x22a7910
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22a7910: push   r14
    0x22a7912: push   rbx
    0x22a7913: push   rax
    0x22a7914: mov    rbx,rdi
    0x22a7917: mov    r14d,esi
    0x22a791a: mov    rsi,r14
    0x22a791d: call   1e5e260 <std::__1::vector<GameCore::Definition::AgendaTag*, std::__1::allocator<GameCore::Definition::AgendaTag*> >::reserve(unsigned long)@plt>
    0x22a7922: add    rbx,0x18
    0x22a7926: mov    rdi,rbx
    0x22a7929: mov    rsi,r14
    0x22a792c: add    rsp,0x8
    0x22a7930: pop    rbx
    0x22a7931: pop    r14
    0x22a7933: jmp    1e5e260 <std::__1::vector<GameCore::Definition::AgendaTag*, std::__1::allocator<GameCore::Definition::AgendaTag*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22a7910";
}
// XP2 pending 0x22a7960
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag>::push_back(GameCore::Definition::AgendaTag * value) {
    /* XP2 assembly
    0x22a7960: push   r14
    0x22a7962: push   rbx
    0x22a7963: push   rax
    0x22a7964: mov    rbx,rdi
    0x22a7967: mov    QWORD PTR [rsp],rsi
    0x22a796b: test   rsi,rsi
    0x22a796e: je     22a79b8
    0x22a7970: mov    rax,QWORD PTR [rbx+0x8]
    0x22a7974: cmp    rax,QWORD PTR [rbx+0x10]
    0x22a7978: jae    22a7988
    0x22a797a: mov    rcx,QWORD PTR [rsp]
    0x22a797e: mov    QWORD PTR [rax],rcx
    0x22a7981: add    QWORD PTR [rbx+0x8],0x8
    0x22a7986: jmp    22a7993
    0x22a7988: mov    rsi,rsp
    0x22a798b: mov    rdi,rbx
    0x22a798e: call   1eae0b0 <void std::__1::vector<GameCore::Definition::AgendaTag*, std::__1::allocator<GameCore::Definition::AgendaTag*> >::__emplace_back_slow_path<GameCore::Definition::AgendaTag*&>(GameCore::Definition::AgendaTag*&)@plt>
    0x22a7993: mov    rdi,QWORD PTR [rbx+0x18]
    0x22a7997: mov    rsi,QWORD PTR [rbx+0x20]
    0x22a799b: lea    rbx,[rbx+0x18]
    0x22a799f: mov    r14,rsp
    0x22a79a2: mov    rdx,r14
    0x22a79a5: call   1f54690 <std::__1::__wrap_iter<GameCore::Definition::AgendaTag**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::AgendaTag**>, GameCore::Definition::AgendaTag*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag>::push_back(GameCore::Definition::AgendaTag*)::{lambda(GameCore::Definition::AgendaTag const*, GameCore::Definition::AgendaTag const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::AgendaTag**>, std::__1::__wrap_iter<GameCore::Definition::AgendaTag**>, GameCore::Definition::AgendaTag* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag>::push_back(GameCore::Definition::AgendaTag*)::{lambda(GameCore::Definition::AgendaTag const*, GameCore::Definition::AgendaTag const*)#1})@plt>
    0x22a79aa: mov    rdi,rbx
    0x22a79ad: mov    rsi,rax
    0x22a79b0: mov    rdx,r14
    0x22a79b3: call   1e75bd0 <std::__1::__wrap_iter<GameCore::Definition::AgendaTag**> std::__1::vector<GameCore::Definition::AgendaTag*, std::__1::allocator<GameCore::Definition::AgendaTag*> >::emplace<GameCore::Definition::AgendaTag*&>(std::__1::__wrap_iter<GameCore::Definition::AgendaTag* const*>, GameCore::Definition::AgendaTag*&)@plt>
    0x22a79b8: add    rsp,0x8
    0x22a79bc: pop    rbx
    0x22a79bd: pop    r14
    0x22a79bf: ret
    */
    throw "TODO: reconstruct 0x22a7960";
}
// XP2 pending 0x2282de0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag>::begin() {
    /* XP2 assembly
    0x2282de0: mov    rax,QWORD PTR [rdi]
    0x2282de3: ret
    */
    throw "TODO: reconstruct 0x2282de0";
}
// XP2 pending 0x2282df0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag>::end() {
    /* XP2 assembly
    0x2282df0: mov    rax,QWORD PTR [rdi+0x8]
    0x2282df4: ret
    */
    throw "TODO: reconstruct 0x2282df0";
}
// XP2 pending 0x229c250
const GameCore::Definition::AgendaTag * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x229c250: push   rbp
    0x229c251: push   r15
    0x229c253: push   r14
    0x229c255: push   rbx
    0x229c256: push   rax
    0x229c257: mov    r15d,esi
    0x229c25a: mov    rbx,QWORD PTR [rdi]
    0x229c25d: mov    rbp,QWORD PTR [rdi+0x8]
    0x229c261: xor    r14d,r14d
    0x229c264: cmp    rbx,rbp
    0x229c267: je     229c28b
    0x229c269: nop    DWORD PTR [rax+0x0]
    0x229c270: mov    rdi,QWORD PTR [rbx]
    0x229c273: call   1eb58e0 <GameCore::Definition::AgendaTag::GetDatabaseRowId() const@plt>
    0x229c278: cmp    eax,r15d
    0x229c27b: je     229c288
    0x229c27d: add    rbx,0x8
    0x229c281: cmp    rbp,rbx
    0x229c284: jne    229c270
    0x229c286: jmp    229c28b
    0x229c288: mov    r14,QWORD PTR [rbx]
    0x229c28b: mov    rax,r14
    0x229c28e: add    rsp,0x8
    0x229c292: pop    rbx
    0x229c293: pop    r14
    0x229c295: pop    r15
    0x229c297: pop    rbp
    0x229c298: ret
    */
    throw "TODO: reconstruct 0x229c250";
}
// XP2 pending 0x22a7950
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag>::size() const {
    /* XP2 assembly
    0x22a7950: mov    rax,QWORD PTR [rdi+0x8]
    0x22a7954: sub    rax,QWORD PTR [rdi]
    0x22a7957: shr    rax,0x3
    0x22a795b: ret
    */
    throw "TODO: reconstruct 0x22a7950";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent>
// XP2 pending 0x2246440
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246440: xorps  xmm0,xmm0
    0x2246443: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246447: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224644b: movups XMMWORD PTR [rdi],xmm0
    0x224644e: ret
    */
    throw "TODO: reconstruct 0x2246440";
}
// XP2 pending 0x2249f90
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2249f90: push   rbx
    0x2249f91: mov    rbx,rdi
    0x2249f94: call   1e2c870 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent>::clear()@plt>
    0x2249f99: lea    rdi,[rbx+0x18]
    0x2249f9d: call   1efb130 <std::__1::__vector_base<GameCore::Definition::AiEvent*, std::__1::allocator<GameCore::Definition::AiEvent*> >::~__vector_base()@plt>
    0x2249fa2: mov    rdi,rbx
    0x2249fa5: pop    rbx
    0x2249fa6: jmp    1efb130 <std::__1::__vector_base<GameCore::Definition::AiEvent*, std::__1::allocator<GameCore::Definition::AiEvent*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2249f90";
}
// XP2 pending 0x229dd50
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent>::clear() {
    /* XP2 assembly
    0x229dd50: push   r15
    0x229dd52: push   r14
    0x229dd54: push   rbx
    0x229dd55: mov    r14,rdi
    0x229dd58: mov    rbx,QWORD PTR [r14]
    0x229dd5b: mov    r15,QWORD PTR [r14+0x8]
    0x229dd5f: cmp    rbx,r15
    0x229dd62: je     229dd87
    0x229dd64: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229dd70: mov    rdi,QWORD PTR [rbx]
    0x229dd73: test   rdi,rdi
    0x229dd76: je     229dd7e
    0x229dd78: mov    rax,QWORD PTR [rdi]
    0x229dd7b: call   QWORD PTR [rax+0x8]
    0x229dd7e: add    rbx,0x8
    0x229dd82: cmp    r15,rbx
    0x229dd85: jne    229dd70
    0x229dd87: mov    rax,QWORD PTR [r14]
    0x229dd8a: mov    rcx,QWORD PTR [r14+0x18]
    0x229dd8e: mov    QWORD PTR [r14+0x8],rax
    0x229dd92: mov    QWORD PTR [r14+0x20],rcx
    0x229dd96: pop    rbx
    0x229dd97: pop    r14
    0x229dd99: pop    r15
    0x229dd9b: ret
    */
    throw "TODO: reconstruct 0x229dd50";
}
// XP2 pending 0x22a8730
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22a8730: push   r14
    0x22a8732: push   rbx
    0x22a8733: push   rax
    0x22a8734: mov    rbx,rdi
    0x22a8737: mov    r14d,esi
    0x22a873a: mov    rsi,r14
    0x22a873d: call   1f27170 <std::__1::vector<GameCore::Definition::AiEvent*, std::__1::allocator<GameCore::Definition::AiEvent*> >::reserve(unsigned long)@plt>
    0x22a8742: add    rbx,0x18
    0x22a8746: mov    rdi,rbx
    0x22a8749: mov    rsi,r14
    0x22a874c: add    rsp,0x8
    0x22a8750: pop    rbx
    0x22a8751: pop    r14
    0x22a8753: jmp    1f27170 <std::__1::vector<GameCore::Definition::AiEvent*, std::__1::allocator<GameCore::Definition::AiEvent*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22a8730";
}
// XP2 pending 0x22a8770
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent>::push_back(GameCore::Definition::AiEvent * value) {
    /* XP2 assembly
    0x22a8770: push   r14
    0x22a8772: push   rbx
    0x22a8773: push   rax
    0x22a8774: mov    rbx,rdi
    0x22a8777: mov    QWORD PTR [rsp],rsi
    0x22a877b: test   rsi,rsi
    0x22a877e: je     22a87c8
    0x22a8780: mov    rax,QWORD PTR [rbx+0x8]
    0x22a8784: cmp    rax,QWORD PTR [rbx+0x10]
    0x22a8788: jae    22a8798
    0x22a878a: mov    rcx,QWORD PTR [rsp]
    0x22a878e: mov    QWORD PTR [rax],rcx
    0x22a8791: add    QWORD PTR [rbx+0x8],0x8
    0x22a8796: jmp    22a87a3
    0x22a8798: mov    rsi,rsp
    0x22a879b: mov    rdi,rbx
    0x22a879e: call   1f085b0 <void std::__1::vector<GameCore::Definition::AiEvent*, std::__1::allocator<GameCore::Definition::AiEvent*> >::__emplace_back_slow_path<GameCore::Definition::AiEvent*&>(GameCore::Definition::AiEvent*&)@plt>
    0x22a87a3: mov    rdi,QWORD PTR [rbx+0x18]
    0x22a87a7: mov    rsi,QWORD PTR [rbx+0x20]
    0x22a87ab: lea    rbx,[rbx+0x18]
    0x22a87af: mov    r14,rsp
    0x22a87b2: mov    rdx,r14
    0x22a87b5: call   1fb7a20 <std::__1::__wrap_iter<GameCore::Definition::AiEvent**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::AiEvent**>, GameCore::Definition::AiEvent*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent>::push_back(GameCore::Definition::AiEvent*)::{lambda(GameCore::Definition::AiEvent const*, GameCore::Definition::AiEvent const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::AiEvent**>, std::__1::__wrap_iter<GameCore::Definition::AiEvent**>, GameCore::Definition::AiEvent* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent>::push_back(GameCore::Definition::AiEvent*)::{lambda(GameCore::Definition::AiEvent const*, GameCore::Definition::AiEvent const*)#1})@plt>
    0x22a87ba: mov    rdi,rbx
    0x22a87bd: mov    rsi,rax
    0x22a87c0: mov    rdx,r14
    0x22a87c3: call   1e9ad70 <std::__1::__wrap_iter<GameCore::Definition::AiEvent**> std::__1::vector<GameCore::Definition::AiEvent*, std::__1::allocator<GameCore::Definition::AiEvent*> >::emplace<GameCore::Definition::AiEvent*&>(std::__1::__wrap_iter<GameCore::Definition::AiEvent* const*>, GameCore::Definition::AiEvent*&)@plt>
    0x22a87c8: add    rsp,0x8
    0x22a87cc: pop    rbx
    0x22a87cd: pop    r14
    0x22a87cf: ret
    */
    throw "TODO: reconstruct 0x22a8770";
}
// XP2 pending 0x231aa60
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent>::begin() {
    /* XP2 assembly
    0x231aa60: mov    rax,QWORD PTR [rdi]
    0x231aa63: ret
    */
    throw "TODO: reconstruct 0x231aa60";
}
// XP2 pending 0x231aa70
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent>::end() {
    /* XP2 assembly
    0x231aa70: mov    rax,QWORD PTR [rdi+0x8]
    0x231aa74: ret
    */
    throw "TODO: reconstruct 0x231aa70";
}
// XP2 pending 0x26e6150
const GameCore::Definition::AiEvent * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent>::At(uint32_t index) const {
    /* XP2 assembly
    0x26e6150: mov    eax,esi
    0x26e6152: mov    rcx,QWORD PTR [rdi+0x8]
    0x26e6156: sub    rcx,QWORD PTR [rdi]
    0x26e6159: sar    rcx,0x3
    0x26e615d: cmp    rcx,rax
    0x26e6160: jbe    26e616a
    0x26e6162: mov    rcx,QWORD PTR [rdi]
    0x26e6165: mov    rax,QWORD PTR [rcx+rax*8]
    0x26e6169: ret
    0x26e616a: xor    eax,eax
    0x26e616c: ret
    */
    throw "TODO: reconstruct 0x26e6150";
}
// XP2 pending 0x2323690
const GameCore::Definition::AiEvent * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2323690: push   rbp
    0x2323691: push   r15
    0x2323693: push   r14
    0x2323695: push   rbx
    0x2323696: push   rax
    0x2323697: mov    r15d,esi
    0x232369a: mov    rbx,QWORD PTR [rdi]
    0x232369d: mov    rbp,QWORD PTR [rdi+0x8]
    0x23236a1: xor    r14d,r14d
    0x23236a4: cmp    rbx,rbp
    0x23236a7: je     23236cb
    0x23236a9: nop    DWORD PTR [rax+0x0]
    0x23236b0: mov    rdi,QWORD PTR [rbx]
    0x23236b3: call   1f0a010 <GameCore::Definition::AiEvent::GetDatabaseRowId() const@plt>
    0x23236b8: cmp    eax,r15d
    0x23236bb: je     23236c8
    0x23236bd: add    rbx,0x8
    0x23236c1: cmp    rbp,rbx
    0x23236c4: jne    23236b0
    0x23236c6: jmp    23236cb
    0x23236c8: mov    r14,QWORD PTR [rbx]
    0x23236cb: mov    rax,r14
    0x23236ce: add    rsp,0x8
    0x23236d2: pop    rbx
    0x23236d3: pop    r14
    0x23236d5: pop    r15
    0x23236d7: pop    rbp
    0x23236d8: ret
    */
    throw "TODO: reconstruct 0x2323690";
}
// XP2 pending 0x295c0c0
const GameCore::Definition::AiEvent * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent>::Find(uint32_t uiHashOrIndex) const {
    /* XP2 assembly
    0x295c0c0: push   r15
    0x295c0c2: push   r14
    0x295c0c4: push   rbx
    0x295c0c5: sub    rsp,0x10
    0x295c0c9: mov    r14,rdi
    0x295c0cc: mov    DWORD PTR [rsp+0xc],esi
    0x295c0d0: mov    ebx,esi
    0x295c0d2: mov    rax,QWORD PTR [r14+0x8]
    0x295c0d6: sub    rax,QWORD PTR [r14]
    0x295c0d9: sar    rax,0x3
    0x295c0dd: cmp    rax,rbx
    0x295c0e0: jbe    295c0eb
    0x295c0e2: shl    rbx,0x3
    0x295c0e6: add    rbx,QWORD PTR [r14]
    0x295c0e9: jmp    295c11c
    0x295c0eb: mov    rdi,QWORD PTR [r14+0x18]
    0x295c0ef: mov    rsi,QWORD PTR [r14+0x20]
    0x295c0f3: lea    r15,[rsp+0xc]
    0x295c0f8: mov    rdx,r15
    0x295c0fb: call   1e650b0 <std::__1::__wrap_iter<GameCore::Definition::AiEvent* const*> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::AiEvent* const*>, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent>::Find(unsigned int) const::{lambda(GameCore::Definition::AiEvent const*, unsigned int)#1}>(std::__1::__wrap_iter<GameCore::Definition::AiEvent* const*>, std::__1::__wrap_iter<GameCore::Definition::AiEvent* const*>, unsigned int const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent>::Find(unsigned int) const::{lambda(GameCore::Definition::AiEvent const*, unsigned int)#1})@plt>
    0x295c100: mov    rbx,rax
    0x295c103: mov    rsi,QWORD PTR [r14+0x20]
    0x295c107: lea    rcx,[rsp+0x8]
    0x295c10c: mov    rdi,rbx
    0x295c10f: mov    rdx,r15
    0x295c112: call   1e09570 <std::__1::__wrap_iter<GameCore::Definition::AiEvent* const*> std::__1::__upper_bound<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent>::Find(unsigned int) const::{lambda(unsigned int, GameCore::Definition::AiEvent const*)#1}&, std::__1::__wrap_iter<GameCore::Definition::AiEvent* const*>, unsigned int>(std::__1::__wrap_iter<GameCore::Definition::AiEvent* const*>, std::__1::__wrap_iter<GameCore::Definition::AiEvent* const*>, unsigned int const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent>::Find(unsigned int) const::{lambda(unsigned int, GameCore::Definition::AiEvent const*)#1}&)@plt>
    0x295c117: cmp    rbx,rax
    0x295c11a: je     295c121
    0x295c11c: mov    rax,QWORD PTR [rbx]
    0x295c11f: jmp    295c123
    0x295c121: xor    eax,eax
    0x295c123: add    rsp,0x10
    0x295c127: pop    rbx
    0x295c128: pop    r14
    0x295c12a: pop    r15
    0x295c12c: ret
    */
    throw "TODO: reconstruct 0x295c0c0";
}
// XP2 pending 0x21120e0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent>::size() const {
    /* XP2 assembly
    0x21120e0: mov    rax,QWORD PTR [rdi+0x8]
    0x21120e4: sub    rax,QWORD PTR [rdi]
    0x21120e7: shr    rax,0x3
    0x21120eb: ret
    */
    throw "TODO: reconstruct 0x21120e0";
}
// XP2 pending 0x21120d0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent>::GetCount() const {
    /* XP2 assembly
    0x21120d0: jmp    1f08a30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent>::size() const@plt>
    */
    throw "TODO: reconstruct 0x21120d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType>
// XP2 pending 0x2246460
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246460: xorps  xmm0,xmm0
    0x2246463: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246467: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224646b: movups XMMWORD PTR [rdi],xmm0
    0x224646e: ret
    */
    throw "TODO: reconstruct 0x2246460";
}
// XP2 pending 0x2249f50
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2249f50: push   rbx
    0x2249f51: mov    rbx,rdi
    0x2249f54: call   1f36140 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType>::clear()@plt>
    0x2249f59: lea    rdi,[rbx+0x18]
    0x2249f5d: call   1e8bdd0 <std::__1::__vector_base<GameCore::Definition::AiOperationType*, std::__1::allocator<GameCore::Definition::AiOperationType*> >::~__vector_base()@plt>
    0x2249f62: mov    rdi,rbx
    0x2249f65: pop    rbx
    0x2249f66: jmp    1e8bdd0 <std::__1::__vector_base<GameCore::Definition::AiOperationType*, std::__1::allocator<GameCore::Definition::AiOperationType*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2249f50";
}
// XP2 pending 0x229de30
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType>::clear() {
    /* XP2 assembly
    0x229de30: push   r15
    0x229de32: push   r14
    0x229de34: push   rbx
    0x229de35: mov    r14,rdi
    0x229de38: mov    rbx,QWORD PTR [r14]
    0x229de3b: mov    r15,QWORD PTR [r14+0x8]
    0x229de3f: cmp    rbx,r15
    0x229de42: je     229de67
    0x229de44: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229de50: mov    rdi,QWORD PTR [rbx]
    0x229de53: test   rdi,rdi
    0x229de56: je     229de5e
    0x229de58: mov    rax,QWORD PTR [rdi]
    0x229de5b: call   QWORD PTR [rax+0x8]
    0x229de5e: add    rbx,0x8
    0x229de62: cmp    r15,rbx
    0x229de65: jne    229de50
    0x229de67: mov    rax,QWORD PTR [r14]
    0x229de6a: mov    rcx,QWORD PTR [r14+0x18]
    0x229de6e: mov    QWORD PTR [r14+0x8],rax
    0x229de72: mov    QWORD PTR [r14+0x20],rcx
    0x229de76: pop    rbx
    0x229de77: pop    r14
    0x229de79: pop    r15
    0x229de7b: ret
    */
    throw "TODO: reconstruct 0x229de30";
}
// XP2 pending 0x22a9250
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22a9250: push   r14
    0x22a9252: push   rbx
    0x22a9253: push   rax
    0x22a9254: mov    rbx,rdi
    0x22a9257: mov    r14d,esi
    0x22a925a: mov    rsi,r14
    0x22a925d: call   1f52f30 <std::__1::vector<GameCore::Definition::AiOperationType*, std::__1::allocator<GameCore::Definition::AiOperationType*> >::reserve(unsigned long)@plt>
    0x22a9262: add    rbx,0x18
    0x22a9266: mov    rdi,rbx
    0x22a9269: mov    rsi,r14
    0x22a926c: add    rsp,0x8
    0x22a9270: pop    rbx
    0x22a9271: pop    r14
    0x22a9273: jmp    1f52f30 <std::__1::vector<GameCore::Definition::AiOperationType*, std::__1::allocator<GameCore::Definition::AiOperationType*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22a9250";
}
// XP2 pending 0x22a9290
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType>::push_back(GameCore::Definition::AiOperationType * value) {
    /* XP2 assembly
    0x22a9290: push   r14
    0x22a9292: push   rbx
    0x22a9293: push   rax
    0x22a9294: mov    rbx,rdi
    0x22a9297: mov    QWORD PTR [rsp],rsi
    0x22a929b: test   rsi,rsi
    0x22a929e: je     22a92e8
    0x22a92a0: mov    rax,QWORD PTR [rbx+0x8]
    0x22a92a4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22a92a8: jae    22a92b8
    0x22a92aa: mov    rcx,QWORD PTR [rsp]
    0x22a92ae: mov    QWORD PTR [rax],rcx
    0x22a92b1: add    QWORD PTR [rbx+0x8],0x8
    0x22a92b6: jmp    22a92c3
    0x22a92b8: mov    rsi,rsp
    0x22a92bb: mov    rdi,rbx
    0x22a92be: call   1e37090 <void std::__1::vector<GameCore::Definition::AiOperationType*, std::__1::allocator<GameCore::Definition::AiOperationType*> >::__emplace_back_slow_path<GameCore::Definition::AiOperationType*&>(GameCore::Definition::AiOperationType*&)@plt>
    0x22a92c3: mov    rdi,QWORD PTR [rbx+0x18]
    0x22a92c7: mov    rsi,QWORD PTR [rbx+0x20]
    0x22a92cb: lea    rbx,[rbx+0x18]
    0x22a92cf: mov    r14,rsp
    0x22a92d2: mov    rdx,r14
    0x22a92d5: call   1f0ab60 <std::__1::__wrap_iter<GameCore::Definition::AiOperationType**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::AiOperationType**>, GameCore::Definition::AiOperationType*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType>::push_back(GameCore::Definition::AiOperationType*)::{lambda(GameCore::Definition::AiOperationType const*, GameCore::Definition::AiOperationType const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::AiOperationType**>, std::__1::__wrap_iter<GameCore::Definition::AiOperationType**>, GameCore::Definition::AiOperationType* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType>::push_back(GameCore::Definition::AiOperationType*)::{lambda(GameCore::Definition::AiOperationType const*, GameCore::Definition::AiOperationType const*)#1})@plt>
    0x22a92da: mov    rdi,rbx
    0x22a92dd: mov    rsi,rax
    0x22a92e0: mov    rdx,r14
    0x22a92e3: call   1e0f1f0 <std::__1::__wrap_iter<GameCore::Definition::AiOperationType**> std::__1::vector<GameCore::Definition::AiOperationType*, std::__1::allocator<GameCore::Definition::AiOperationType*> >::emplace<GameCore::Definition::AiOperationType*&>(std::__1::__wrap_iter<GameCore::Definition::AiOperationType* const*>, GameCore::Definition::AiOperationType*&)@plt>
    0x22a92e8: add    rsp,0x8
    0x22a92ec: pop    rbx
    0x22a92ed: pop    r14
    0x22a92ef: ret
    */
    throw "TODO: reconstruct 0x22a9290";
}
// XP2 pending 0x231aad0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType>::begin() {
    /* XP2 assembly
    0x231aad0: mov    rax,QWORD PTR [rdi]
    0x231aad3: ret
    */
    throw "TODO: reconstruct 0x231aad0";
}
// XP2 pending 0x2150510
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType>::begin() const {
    /* XP2 assembly
    0x2150510: mov    rax,QWORD PTR [rdi]
    0x2150513: ret
    */
    throw "TODO: reconstruct 0x2150510";
}
// XP2 pending 0x231aae0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType>::end() {
    /* XP2 assembly
    0x231aae0: mov    rax,QWORD PTR [rdi+0x8]
    0x231aae4: ret
    */
    throw "TODO: reconstruct 0x231aae0";
}
// XP2 pending 0x2150520
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType>::end() const {
    /* XP2 assembly
    0x2150520: mov    rax,QWORD PTR [rdi+0x8]
    0x2150524: ret
    */
    throw "TODO: reconstruct 0x2150520";
}
// XP2 pending 0x2114350
const GameCore::Definition::AiOperationType * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2114350: push   rbp
    0x2114351: push   r15
    0x2114353: push   r14
    0x2114355: push   rbx
    0x2114356: push   rax
    0x2114357: mov    r15d,esi
    0x211435a: mov    rbx,QWORD PTR [rdi]
    0x211435d: mov    rbp,QWORD PTR [rdi+0x8]
    0x2114361: xor    r14d,r14d
    0x2114364: cmp    rbx,rbp
    0x2114367: je     211438b
    0x2114369: nop    DWORD PTR [rax+0x0]
    0x2114370: mov    rdi,QWORD PTR [rbx]
    0x2114373: call   1e18d10 <GameCore::Definition::AiOperationType::GetDatabaseRowId() const@plt>
    0x2114378: cmp    eax,r15d
    0x211437b: je     2114388
    0x211437d: add    rbx,0x8
    0x2114381: cmp    rbp,rbx
    0x2114384: jne    2114370
    0x2114386: jmp    211438b
    0x2114388: mov    r14,QWORD PTR [rbx]
    0x211438b: mov    rax,r14
    0x211438e: add    rsp,0x8
    0x2114392: pop    rbx
    0x2114393: pop    r14
    0x2114395: pop    r15
    0x2114397: pop    rbp
    0x2114398: ret
    */
    throw "TODO: reconstruct 0x2114350";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>
// XP2 pending 0x2246470
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246470: xorps  xmm0,xmm0
    0x2246473: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246477: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224647b: movups XMMWORD PTR [rdi],xmm0
    0x224647e: ret
    */
    throw "TODO: reconstruct 0x2246470";
}
// XP2 pending 0x2249f30
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2249f30: push   rbx
    0x2249f31: mov    rbx,rdi
    0x2249f34: call   1f15c40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>::clear()@plt>
    0x2249f39: lea    rdi,[rbx+0x18]
    0x2249f3d: call   1f438f0 <std::__1::__vector_base<GameCore::Definition::AiScoutUse*, std::__1::allocator<GameCore::Definition::AiScoutUse*> >::~__vector_base()@plt>
    0x2249f42: mov    rdi,rbx
    0x2249f45: pop    rbx
    0x2249f46: jmp    1f438f0 <std::__1::__vector_base<GameCore::Definition::AiScoutUse*, std::__1::allocator<GameCore::Definition::AiScoutUse*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2249f30";
}
// XP2 pending 0x229dea0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>::clear() {
    /* XP2 assembly
    0x229dea0: push   r15
    0x229dea2: push   r14
    0x229dea4: push   rbx
    0x229dea5: mov    r14,rdi
    0x229dea8: mov    rbx,QWORD PTR [r14]
    0x229deab: mov    r15,QWORD PTR [r14+0x8]
    0x229deaf: cmp    rbx,r15
    0x229deb2: je     229ded7
    0x229deb4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229dec0: mov    rdi,QWORD PTR [rbx]
    0x229dec3: test   rdi,rdi
    0x229dec6: je     229dece
    0x229dec8: mov    rax,QWORD PTR [rdi]
    0x229decb: call   QWORD PTR [rax+0x8]
    0x229dece: add    rbx,0x8
    0x229ded2: cmp    r15,rbx
    0x229ded5: jne    229dec0
    0x229ded7: mov    rax,QWORD PTR [r14]
    0x229deda: mov    rcx,QWORD PTR [r14+0x18]
    0x229dede: mov    QWORD PTR [r14+0x8],rax
    0x229dee2: mov    QWORD PTR [r14+0x20],rcx
    0x229dee6: pop    rbx
    0x229dee7: pop    r14
    0x229dee9: pop    r15
    0x229deeb: ret
    */
    throw "TODO: reconstruct 0x229dea0";
}
// XP2 pending 0x22a9a60
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22a9a60: push   r14
    0x22a9a62: push   rbx
    0x22a9a63: push   rax
    0x22a9a64: mov    rbx,rdi
    0x22a9a67: mov    r14d,esi
    0x22a9a6a: mov    rsi,r14
    0x22a9a6d: call   1f9dcf0 <std::__1::vector<GameCore::Definition::AiScoutUse*, std::__1::allocator<GameCore::Definition::AiScoutUse*> >::reserve(unsigned long)@plt>
    0x22a9a72: add    rbx,0x18
    0x22a9a76: mov    rdi,rbx
    0x22a9a79: mov    rsi,r14
    0x22a9a7c: add    rsp,0x8
    0x22a9a80: pop    rbx
    0x22a9a81: pop    r14
    0x22a9a83: jmp    1f9dcf0 <std::__1::vector<GameCore::Definition::AiScoutUse*, std::__1::allocator<GameCore::Definition::AiScoutUse*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22a9a60";
}
// XP2 pending 0x22a9aa0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>::push_back(GameCore::Definition::AiScoutUse * value) {
    /* XP2 assembly
    0x22a9aa0: push   r14
    0x22a9aa2: push   rbx
    0x22a9aa3: push   rax
    0x22a9aa4: mov    rbx,rdi
    0x22a9aa7: mov    QWORD PTR [rsp],rsi
    0x22a9aab: test   rsi,rsi
    0x22a9aae: je     22a9af8
    0x22a9ab0: mov    rax,QWORD PTR [rbx+0x8]
    0x22a9ab4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22a9ab8: jae    22a9ac8
    0x22a9aba: mov    rcx,QWORD PTR [rsp]
    0x22a9abe: mov    QWORD PTR [rax],rcx
    0x22a9ac1: add    QWORD PTR [rbx+0x8],0x8
    0x22a9ac6: jmp    22a9ad3
    0x22a9ac8: mov    rsi,rsp
    0x22a9acb: mov    rdi,rbx
    0x22a9ace: call   1ee22b0 <void std::__1::vector<GameCore::Definition::AiScoutUse*, std::__1::allocator<GameCore::Definition::AiScoutUse*> >::__emplace_back_slow_path<GameCore::Definition::AiScoutUse*&>(GameCore::Definition::AiScoutUse*&)@plt>
    0x22a9ad3: mov    rdi,QWORD PTR [rbx+0x18]
    0x22a9ad7: mov    rsi,QWORD PTR [rbx+0x20]
    0x22a9adb: lea    rbx,[rbx+0x18]
    0x22a9adf: mov    r14,rsp
    0x22a9ae2: mov    rdx,r14
    0x22a9ae5: call   1eeed60 <std::__1::__wrap_iter<GameCore::Definition::AiScoutUse**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::AiScoutUse**>, GameCore::Definition::AiScoutUse*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>::push_back(GameCore::Definition::AiScoutUse*)::{lambda(GameCore::Definition::AiScoutUse const*, GameCore::Definition::AiScoutUse const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::AiScoutUse**>, std::__1::__wrap_iter<GameCore::Definition::AiScoutUse**>, GameCore::Definition::AiScoutUse* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>::push_back(GameCore::Definition::AiScoutUse*)::{lambda(GameCore::Definition::AiScoutUse const*, GameCore::Definition::AiScoutUse const*)#1})@plt>
    0x22a9aea: mov    rdi,rbx
    0x22a9aed: mov    rsi,rax
    0x22a9af0: mov    rdx,r14
    0x22a9af3: call   1ecbc50 <std::__1::__wrap_iter<GameCore::Definition::AiScoutUse**> std::__1::vector<GameCore::Definition::AiScoutUse*, std::__1::allocator<GameCore::Definition::AiScoutUse*> >::emplace<GameCore::Definition::AiScoutUse*&>(std::__1::__wrap_iter<GameCore::Definition::AiScoutUse* const*>, GameCore::Definition::AiScoutUse*&)@plt>
    0x22a9af8: add    rsp,0x8
    0x22a9afc: pop    rbx
    0x22a9afd: pop    r14
    0x22a9aff: ret
    */
    throw "TODO: reconstruct 0x22a9aa0";
}
// XP2 pending 0x231ab30
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>::begin() {
    /* XP2 assembly
    0x231ab30: mov    rax,QWORD PTR [rdi]
    0x231ab33: ret
    */
    throw "TODO: reconstruct 0x231ab30";
}
// XP2 pending 0x231ab40
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>::end() {
    /* XP2 assembly
    0x231ab40: mov    rax,QWORD PTR [rdi+0x8]
    0x231ab44: ret
    */
    throw "TODO: reconstruct 0x231ab40";
}
// XP2 pending 0x2156c70
const GameCore::Definition::AiScoutUse * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>::At(uint32_t index) const {
    /* XP2 assembly
    0x2156c70: mov    eax,esi
    0x2156c72: mov    rcx,QWORD PTR [rdi+0x8]
    0x2156c76: sub    rcx,QWORD PTR [rdi]
    0x2156c79: sar    rcx,0x3
    0x2156c7d: cmp    rcx,rax
    0x2156c80: jbe    2156c8a
    0x2156c82: mov    rcx,QWORD PTR [rdi]
    0x2156c85: mov    rax,QWORD PTR [rcx+rax*8]
    0x2156c89: ret
    0x2156c8a: xor    eax,eax
    0x2156c8c: ret
    */
    throw "TODO: reconstruct 0x2156c70";
}
// XP2 pending 0x210f960
const GameCore::Definition::AiScoutUse * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x210f960: push   rbp
    0x210f961: push   r15
    0x210f963: push   r14
    0x210f965: push   rbx
    0x210f966: push   rax
    0x210f967: mov    r15d,esi
    0x210f96a: mov    rbx,QWORD PTR [rdi]
    0x210f96d: mov    rbp,QWORD PTR [rdi+0x8]
    0x210f971: xor    r14d,r14d
    0x210f974: cmp    rbx,rbp
    0x210f977: je     210f99b
    0x210f979: nop    DWORD PTR [rax+0x0]
    0x210f980: mov    rdi,QWORD PTR [rbx]
    0x210f983: call   1fa7a10 <GameCore::Definition::AiScoutUse::GetDatabaseRowId() const@plt>
    0x210f988: cmp    eax,r15d
    0x210f98b: je     210f998
    0x210f98d: add    rbx,0x8
    0x210f991: cmp    rbp,rbx
    0x210f994: jne    210f980
    0x210f996: jmp    210f99b
    0x210f998: mov    r14,QWORD PTR [rbx]
    0x210f99b: mov    rax,r14
    0x210f99e: add    rsp,0x8
    0x210f9a2: pop    rbx
    0x210f9a3: pop    r14
    0x210f9a5: pop    r15
    0x210f9a7: pop    rbp
    0x210f9a8: ret
    */
    throw "TODO: reconstruct 0x210f960";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>
// XP2 pending 0x2246480
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246480: xorps  xmm0,xmm0
    0x2246483: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246487: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224648b: movups XMMWORD PTR [rdi],xmm0
    0x224648e: ret
    */
    throw "TODO: reconstruct 0x2246480";
}
// XP2 pending 0x2249f10
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2249f10: push   rbx
    0x2249f11: mov    rbx,rdi
    0x2249f14: call   1ef6110 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::clear()@plt>
    0x2249f19: lea    rdi,[rbx+0x18]
    0x2249f1d: call   1e6a120 <std::__1::__vector_base<GameCore::Definition::Alliance*, std::__1::allocator<GameCore::Definition::Alliance*> >::~__vector_base()@plt>
    0x2249f22: mov    rdi,rbx
    0x2249f25: pop    rbx
    0x2249f26: jmp    1e6a120 <std::__1::__vector_base<GameCore::Definition::Alliance*, std::__1::allocator<GameCore::Definition::Alliance*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2249f10";
}
// XP2 pending 0x229df10
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::clear() {
    /* XP2 assembly
    0x229df10: push   r15
    0x229df12: push   r14
    0x229df14: push   rbx
    0x229df15: mov    r14,rdi
    0x229df18: mov    rbx,QWORD PTR [r14]
    0x229df1b: mov    r15,QWORD PTR [r14+0x8]
    0x229df1f: cmp    rbx,r15
    0x229df22: je     229df47
    0x229df24: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229df30: mov    rdi,QWORD PTR [rbx]
    0x229df33: test   rdi,rdi
    0x229df36: je     229df3e
    0x229df38: mov    rax,QWORD PTR [rdi]
    0x229df3b: call   QWORD PTR [rax+0x8]
    0x229df3e: add    rbx,0x8
    0x229df42: cmp    r15,rbx
    0x229df45: jne    229df30
    0x229df47: mov    rax,QWORD PTR [r14]
    0x229df4a: mov    rcx,QWORD PTR [r14+0x18]
    0x229df4e: mov    QWORD PTR [r14+0x8],rax
    0x229df52: mov    QWORD PTR [r14+0x20],rcx
    0x229df56: pop    rbx
    0x229df57: pop    r14
    0x229df59: pop    r15
    0x229df5b: ret
    */
    throw "TODO: reconstruct 0x229df10";
}
// XP2 pending 0x22aa270
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22aa270: push   r14
    0x22aa272: push   rbx
    0x22aa273: push   rax
    0x22aa274: mov    rbx,rdi
    0x22aa277: mov    r14d,esi
    0x22aa27a: mov    rsi,r14
    0x22aa27d: call   1fb55b0 <std::__1::vector<GameCore::Definition::Alliance*, std::__1::allocator<GameCore::Definition::Alliance*> >::reserve(unsigned long)@plt>
    0x22aa282: add    rbx,0x18
    0x22aa286: mov    rdi,rbx
    0x22aa289: mov    rsi,r14
    0x22aa28c: add    rsp,0x8
    0x22aa290: pop    rbx
    0x22aa291: pop    r14
    0x22aa293: jmp    1fb55b0 <std::__1::vector<GameCore::Definition::Alliance*, std::__1::allocator<GameCore::Definition::Alliance*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22aa270";
}
// XP2 pending 0x22aa2b0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::push_back(GameCore::Definition::Alliance * value) {
    /* XP2 assembly
    0x22aa2b0: push   r14
    0x22aa2b2: push   rbx
    0x22aa2b3: push   rax
    0x22aa2b4: mov    rbx,rdi
    0x22aa2b7: mov    QWORD PTR [rsp],rsi
    0x22aa2bb: test   rsi,rsi
    0x22aa2be: je     22aa308
    0x22aa2c0: mov    rax,QWORD PTR [rbx+0x8]
    0x22aa2c4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22aa2c8: jae    22aa2d8
    0x22aa2ca: mov    rcx,QWORD PTR [rsp]
    0x22aa2ce: mov    QWORD PTR [rax],rcx
    0x22aa2d1: add    QWORD PTR [rbx+0x8],0x8
    0x22aa2d6: jmp    22aa2e3
    0x22aa2d8: mov    rsi,rsp
    0x22aa2db: mov    rdi,rbx
    0x22aa2de: call   1ecd800 <void std::__1::vector<GameCore::Definition::Alliance*, std::__1::allocator<GameCore::Definition::Alliance*> >::__emplace_back_slow_path<GameCore::Definition::Alliance*&>(GameCore::Definition::Alliance*&)@plt>
    0x22aa2e3: mov    rdi,QWORD PTR [rbx+0x18]
    0x22aa2e7: mov    rsi,QWORD PTR [rbx+0x20]
    0x22aa2eb: lea    rbx,[rbx+0x18]
    0x22aa2ef: mov    r14,rsp
    0x22aa2f2: mov    rdx,r14
    0x22aa2f5: call   1f1d600 <std::__1::__wrap_iter<GameCore::Definition::Alliance**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Alliance**>, GameCore::Definition::Alliance*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::push_back(GameCore::Definition::Alliance*)::{lambda(GameCore::Definition::Alliance const*, GameCore::Definition::Alliance const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Alliance**>, std::__1::__wrap_iter<GameCore::Definition::Alliance**>, GameCore::Definition::Alliance* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::push_back(GameCore::Definition::Alliance*)::{lambda(GameCore::Definition::Alliance const*, GameCore::Definition::Alliance const*)#1})@plt>
    0x22aa2fa: mov    rdi,rbx
    0x22aa2fd: mov    rsi,rax
    0x22aa300: mov    rdx,r14
    0x22aa303: call   1e622e0 <std::__1::__wrap_iter<GameCore::Definition::Alliance**> std::__1::vector<GameCore::Definition::Alliance*, std::__1::allocator<GameCore::Definition::Alliance*> >::emplace<GameCore::Definition::Alliance*&>(std::__1::__wrap_iter<GameCore::Definition::Alliance* const*>, GameCore::Definition::Alliance*&)@plt>
    0x22aa308: add    rsp,0x8
    0x22aa30c: pop    rbx
    0x22aa30d: pop    r14
    0x22aa30f: ret
    */
    throw "TODO: reconstruct 0x22aa2b0";
}
// XP2 pending 0x2282fb0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::begin() {
    /* XP2 assembly
    0x2282fb0: mov    rax,QWORD PTR [rdi]
    0x2282fb3: ret
    */
    throw "TODO: reconstruct 0x2282fb0";
}
// XP2 pending 0x206de40
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::begin() const {
    /* XP2 assembly
    0x206de40: mov    rax,QWORD PTR [rdi]
    0x206de43: ret
    */
    throw "TODO: reconstruct 0x206de40";
}
// XP2 pending 0x2282fc0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::end() {
    /* XP2 assembly
    0x2282fc0: mov    rax,QWORD PTR [rdi+0x8]
    0x2282fc4: ret
    */
    throw "TODO: reconstruct 0x2282fc0";
}
// XP2 pending 0x206de50
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::end() const {
    /* XP2 assembly
    0x206de50: mov    rax,QWORD PTR [rdi+0x8]
    0x206de54: ret
    */
    throw "TODO: reconstruct 0x206de50";
}
// XP2 pending 0x21128c0
const GameCore::Definition::Alliance * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x21128c0: push   rbp
    0x21128c1: push   r15
    0x21128c3: push   r14
    0x21128c5: push   rbx
    0x21128c6: push   rax
    0x21128c7: mov    r15d,esi
    0x21128ca: mov    rbx,QWORD PTR [rdi]
    0x21128cd: mov    rbp,QWORD PTR [rdi+0x8]
    0x21128d1: xor    r14d,r14d
    0x21128d4: cmp    rbx,rbp
    0x21128d7: je     21128fb
    0x21128d9: nop    DWORD PTR [rax+0x0]
    0x21128e0: mov    rdi,QWORD PTR [rbx]
    0x21128e3: call   1f4ace0 <GameCore::Definition::Alliance::GetDatabaseRowId() const@plt>
    0x21128e8: cmp    eax,r15d
    0x21128eb: je     21128f8
    0x21128ed: add    rbx,0x8
    0x21128f1: cmp    rbp,rbx
    0x21128f4: jne    21128e0
    0x21128f6: jmp    21128fb
    0x21128f8: mov    r14,QWORD PTR [rbx]
    0x21128fb: mov    rax,r14
    0x21128fe: add    rsp,0x8
    0x2112902: pop    rbx
    0x2112903: pop    r14
    0x2112905: pop    r15
    0x2112907: pop    rbp
    0x2112908: ret
    */
    throw "TODO: reconstruct 0x21128c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove>
// XP2 pending 0x22464a0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22464a0: xorps  xmm0,xmm0
    0x22464a3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x22464a7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x22464ab: movups XMMWORD PTR [rdi],xmm0
    0x22464ae: ret
    */
    throw "TODO: reconstruct 0x22464a0";
}
// XP2 pending 0x2249ed0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2249ed0: push   rbx
    0x2249ed1: mov    rbx,rdi
    0x2249ed4: call   1f20850 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove>::clear()@plt>
    0x2249ed9: lea    rdi,[rbx+0x18]
    0x2249edd: call   1e6f740 <std::__1::__vector_base<GameCore::Definition::AllowedMove*, std::__1::allocator<GameCore::Definition::AllowedMove*> >::~__vector_base()@plt>
    0x2249ee2: mov    rdi,rbx
    0x2249ee5: pop    rbx
    0x2249ee6: jmp    1e6f740 <std::__1::__vector_base<GameCore::Definition::AllowedMove*, std::__1::allocator<GameCore::Definition::AllowedMove*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2249ed0";
}
// XP2 pending 0x229dff0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove>::clear() {
    /* XP2 assembly
    0x229dff0: push   r15
    0x229dff2: push   r14
    0x229dff4: push   rbx
    0x229dff5: mov    r14,rdi
    0x229dff8: mov    rbx,QWORD PTR [r14]
    0x229dffb: mov    r15,QWORD PTR [r14+0x8]
    0x229dfff: cmp    rbx,r15
    0x229e002: je     229e027
    0x229e004: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229e010: mov    rdi,QWORD PTR [rbx]
    0x229e013: test   rdi,rdi
    0x229e016: je     229e01e
    0x229e018: mov    rax,QWORD PTR [rdi]
    0x229e01b: call   QWORD PTR [rax+0x8]
    0x229e01e: add    rbx,0x8
    0x229e022: cmp    r15,rbx
    0x229e025: jne    229e010
    0x229e027: mov    rax,QWORD PTR [r14]
    0x229e02a: mov    rcx,QWORD PTR [r14+0x18]
    0x229e02e: mov    QWORD PTR [r14+0x8],rax
    0x229e032: mov    QWORD PTR [r14+0x20],rcx
    0x229e036: pop    rbx
    0x229e037: pop    r14
    0x229e039: pop    r15
    0x229e03b: ret
    */
    throw "TODO: reconstruct 0x229dff0";
}
// XP2 pending 0x22aad80
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22aad80: push   r14
    0x22aad82: push   rbx
    0x22aad83: push   rax
    0x22aad84: mov    rbx,rdi
    0x22aad87: mov    r14d,esi
    0x22aad8a: mov    rsi,r14
    0x22aad8d: call   1e2b050 <std::__1::vector<GameCore::Definition::AllowedMove*, std::__1::allocator<GameCore::Definition::AllowedMove*> >::reserve(unsigned long)@plt>
    0x22aad92: add    rbx,0x18
    0x22aad96: mov    rdi,rbx
    0x22aad99: mov    rsi,r14
    0x22aad9c: add    rsp,0x8
    0x22aada0: pop    rbx
    0x22aada1: pop    r14
    0x22aada3: jmp    1e2b050 <std::__1::vector<GameCore::Definition::AllowedMove*, std::__1::allocator<GameCore::Definition::AllowedMove*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22aad80";
}
// XP2 pending 0x22aadc0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove>::push_back(GameCore::Definition::AllowedMove * value) {
    /* XP2 assembly
    0x22aadc0: push   r14
    0x22aadc2: push   rbx
    0x22aadc3: push   rax
    0x22aadc4: mov    rbx,rdi
    0x22aadc7: mov    QWORD PTR [rsp],rsi
    0x22aadcb: test   rsi,rsi
    0x22aadce: je     22aae18
    0x22aadd0: mov    rax,QWORD PTR [rbx+0x8]
    0x22aadd4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22aadd8: jae    22aade8
    0x22aadda: mov    rcx,QWORD PTR [rsp]
    0x22aadde: mov    QWORD PTR [rax],rcx
    0x22aade1: add    QWORD PTR [rbx+0x8],0x8
    0x22aade6: jmp    22aadf3
    0x22aade8: mov    rsi,rsp
    0x22aadeb: mov    rdi,rbx
    0x22aadee: call   1f2fe70 <void std::__1::vector<GameCore::Definition::AllowedMove*, std::__1::allocator<GameCore::Definition::AllowedMove*> >::__emplace_back_slow_path<GameCore::Definition::AllowedMove*&>(GameCore::Definition::AllowedMove*&)@plt>
    0x22aadf3: mov    rdi,QWORD PTR [rbx+0x18]
    0x22aadf7: mov    rsi,QWORD PTR [rbx+0x20]
    0x22aadfb: lea    rbx,[rbx+0x18]
    0x22aadff: mov    r14,rsp
    0x22aae02: mov    rdx,r14
    0x22aae05: call   1edd100 <std::__1::__wrap_iter<GameCore::Definition::AllowedMove**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::AllowedMove**>, GameCore::Definition::AllowedMove*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove>::push_back(GameCore::Definition::AllowedMove*)::{lambda(GameCore::Definition::AllowedMove const*, GameCore::Definition::AllowedMove const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::AllowedMove**>, std::__1::__wrap_iter<GameCore::Definition::AllowedMove**>, GameCore::Definition::AllowedMove* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove>::push_back(GameCore::Definition::AllowedMove*)::{lambda(GameCore::Definition::AllowedMove const*, GameCore::Definition::AllowedMove const*)#1})@plt>
    0x22aae0a: mov    rdi,rbx
    0x22aae0d: mov    rsi,rax
    0x22aae10: mov    rdx,r14
    0x22aae13: call   1e629b0 <std::__1::__wrap_iter<GameCore::Definition::AllowedMove**> std::__1::vector<GameCore::Definition::AllowedMove*, std::__1::allocator<GameCore::Definition::AllowedMove*> >::emplace<GameCore::Definition::AllowedMove*&>(std::__1::__wrap_iter<GameCore::Definition::AllowedMove* const*>, GameCore::Definition::AllowedMove*&)@plt>
    0x22aae18: add    rsp,0x8
    0x22aae1c: pop    rbx
    0x22aae1d: pop    r14
    0x22aae1f: ret
    */
    throw "TODO: reconstruct 0x22aadc0";
}
// XP2 pending 0x231ac30
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove>::begin() {
    /* XP2 assembly
    0x231ac30: mov    rax,QWORD PTR [rdi]
    0x231ac33: ret
    */
    throw "TODO: reconstruct 0x231ac30";
}
// XP2 pending 0x231ac40
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove>::end() {
    /* XP2 assembly
    0x231ac40: mov    rax,QWORD PTR [rdi+0x8]
    0x231ac44: ret
    */
    throw "TODO: reconstruct 0x231ac40";
}
// XP2 pending 0x215ab50
const GameCore::Definition::AllowedMove * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove>::At(uint32_t index) const {
    /* XP2 assembly
    0x215ab50: mov    eax,esi
    0x215ab52: mov    rcx,QWORD PTR [rdi+0x8]
    0x215ab56: sub    rcx,QWORD PTR [rdi]
    0x215ab59: sar    rcx,0x3
    0x215ab5d: cmp    rcx,rax
    0x215ab60: jbe    215ab6a
    0x215ab62: mov    rcx,QWORD PTR [rdi]
    0x215ab65: mov    rax,QWORD PTR [rcx+rax*8]
    0x215ab69: ret
    0x215ab6a: xor    eax,eax
    0x215ab6c: ret
    */
    throw "TODO: reconstruct 0x215ab50";
}
// XP2 pending 0x2113c90
const GameCore::Definition::AllowedMove * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2113c90: push   rbp
    0x2113c91: push   r15
    0x2113c93: push   r14
    0x2113c95: push   rbx
    0x2113c96: push   rax
    0x2113c97: mov    r15d,esi
    0x2113c9a: mov    rbx,QWORD PTR [rdi]
    0x2113c9d: mov    rbp,QWORD PTR [rdi+0x8]
    0x2113ca1: xor    r14d,r14d
    0x2113ca4: cmp    rbx,rbp
    0x2113ca7: je     2113ccb
    0x2113ca9: nop    DWORD PTR [rax+0x0]
    0x2113cb0: mov    rdi,QWORD PTR [rbx]
    0x2113cb3: call   1f713c0 <GameCore::Definition::AllowedMove::GetDatabaseRowId() const@plt>
    0x2113cb8: cmp    eax,r15d
    0x2113cbb: je     2113cc8
    0x2113cbd: add    rbx,0x8
    0x2113cc1: cmp    rbp,rbx
    0x2113cc4: jne    2113cb0
    0x2113cc6: jmp    2113ccb
    0x2113cc8: mov    r14,QWORD PTR [rbx]
    0x2113ccb: mov    rax,r14
    0x2113cce: add    rsp,0x8
    0x2113cd2: pop    rbx
    0x2113cd3: pop    r14
    0x2113cd5: pop    r15
    0x2113cd7: pop    rbp
    0x2113cd8: ret
    */
    throw "TODO: reconstruct 0x2113c90";
}
// XP2 pending 0x215ab80
const GameCore::Definition::AllowedMove * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove>::Find(uint32_t uiHashOrIndex) const {
    /* XP2 assembly
    0x215ab80: push   r15
    0x215ab82: push   r14
    0x215ab84: push   rbx
    0x215ab85: sub    rsp,0x10
    0x215ab89: mov    r14,rdi
    0x215ab8c: mov    DWORD PTR [rsp+0xc],esi
    0x215ab90: mov    ebx,esi
    0x215ab92: mov    rax,QWORD PTR [r14+0x8]
    0x215ab96: sub    rax,QWORD PTR [r14]
    0x215ab99: sar    rax,0x3
    0x215ab9d: cmp    rax,rbx
    0x215aba0: jbe    215abab
    0x215aba2: shl    rbx,0x3
    0x215aba6: add    rbx,QWORD PTR [r14]
    0x215aba9: jmp    215abdc
    0x215abab: mov    rdi,QWORD PTR [r14+0x18]
    0x215abaf: mov    rsi,QWORD PTR [r14+0x20]
    0x215abb3: lea    r15,[rsp+0xc]
    0x215abb8: mov    rdx,r15
    0x215abbb: call   1fa9370 <std::__1::__wrap_iter<GameCore::Definition::AllowedMove* const*> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::AllowedMove* const*>, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove>::Find(unsigned int) const::{lambda(GameCore::Definition::AllowedMove const*, unsigned int)#1}>(std::__1::__wrap_iter<GameCore::Definition::AllowedMove* const*>, std::__1::__wrap_iter<GameCore::Definition::AllowedMove* const*>, unsigned int const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove>::Find(unsigned int) const::{lambda(GameCore::Definition::AllowedMove const*, unsigned int)#1})@plt>
    0x215abc0: mov    rbx,rax
    0x215abc3: mov    rsi,QWORD PTR [r14+0x20]
    0x215abc7: lea    rcx,[rsp+0x8]
    0x215abcc: mov    rdi,rbx
    0x215abcf: mov    rdx,r15
    0x215abd2: call   1f376b0 <std::__1::__wrap_iter<GameCore::Definition::AllowedMove* const*> std::__1::__upper_bound<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove>::Find(unsigned int) const::{lambda(unsigned int, GameCore::Definition::AllowedMove const*)#1}&, std::__1::__wrap_iter<GameCore::Definition::AllowedMove* const*>, unsigned int>(std::__1::__wrap_iter<GameCore::Definition::AllowedMove* const*>, std::__1::__wrap_iter<GameCore::Definition::AllowedMove* const*>, unsigned int const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove>::Find(unsigned int) const::{lambda(unsigned int, GameCore::Definition::AllowedMove const*)#1}&)@plt>
    0x215abd7: cmp    rbx,rax
    0x215abda: je     215abe1
    0x215abdc: mov    rax,QWORD PTR [rbx]
    0x215abdf: jmp    215abe3
    0x215abe1: xor    eax,eax
    0x215abe3: add    rsp,0x10
    0x215abe7: pop    rbx
    0x215abe8: pop    r14
    0x215abea: pop    r15
    0x215abec: ret
    */
    throw "TODO: reconstruct 0x215ab80";
}
// XP2 pending 0x2113c70
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove>::size() const {
    /* XP2 assembly
    0x2113c70: mov    rax,QWORD PTR [rdi+0x8]
    0x2113c74: sub    rax,QWORD PTR [rdi]
    0x2113c77: shr    rax,0x3
    0x2113c7b: ret
    */
    throw "TODO: reconstruct 0x2113c70";
}
// XP2 pending 0x2113c60
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove>::GetCount() const {
    /* XP2 assembly
    0x2113c60: jmp    1e7d6c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove>::size() const@plt>
    */
    throw "TODO: reconstruct 0x2113c60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce>
// XP2 pending 0x22464c0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22464c0: xorps  xmm0,xmm0
    0x22464c3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x22464c7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x22464cb: movups XMMWORD PTR [rdi],xmm0
    0x22464ce: ret
    */
    throw "TODO: reconstruct 0x22464c0";
}
// XP2 pending 0x2249e90
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2249e90: push   rbx
    0x2249e91: mov    rbx,rdi
    0x2249e94: call   1f0ca30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce>::clear()@plt>
    0x2249e99: lea    rdi,[rbx+0x18]
    0x2249e9d: call   1f82760 <std::__1::__vector_base<GameCore::Definition::BarbarianAttackForce*, std::__1::allocator<GameCore::Definition::BarbarianAttackForce*> >::~__vector_base()@plt>
    0x2249ea2: mov    rdi,rbx
    0x2249ea5: pop    rbx
    0x2249ea6: jmp    1f82760 <std::__1::__vector_base<GameCore::Definition::BarbarianAttackForce*, std::__1::allocator<GameCore::Definition::BarbarianAttackForce*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2249e90";
}
// XP2 pending 0x229e0d0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce>::clear() {
    /* XP2 assembly
    0x229e0d0: push   r15
    0x229e0d2: push   r14
    0x229e0d4: push   rbx
    0x229e0d5: mov    r14,rdi
    0x229e0d8: mov    rbx,QWORD PTR [r14]
    0x229e0db: mov    r15,QWORD PTR [r14+0x8]
    0x229e0df: cmp    rbx,r15
    0x229e0e2: je     229e107
    0x229e0e4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229e0f0: mov    rdi,QWORD PTR [rbx]
    0x229e0f3: test   rdi,rdi
    0x229e0f6: je     229e0fe
    0x229e0f8: mov    rax,QWORD PTR [rdi]
    0x229e0fb: call   QWORD PTR [rax+0x8]
    0x229e0fe: add    rbx,0x8
    0x229e102: cmp    r15,rbx
    0x229e105: jne    229e0f0
    0x229e107: mov    rax,QWORD PTR [r14]
    0x229e10a: mov    rcx,QWORD PTR [r14+0x18]
    0x229e10e: mov    QWORD PTR [r14+0x8],rax
    0x229e112: mov    QWORD PTR [r14+0x20],rcx
    0x229e116: pop    rbx
    0x229e117: pop    r14
    0x229e119: pop    r15
    0x229e11b: ret
    */
    throw "TODO: reconstruct 0x229e0d0";
}
// XP2 pending 0x22ab890
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22ab890: push   r14
    0x22ab892: push   rbx
    0x22ab893: push   rax
    0x22ab894: mov    rbx,rdi
    0x22ab897: mov    r14d,esi
    0x22ab89a: mov    rsi,r14
    0x22ab89d: call   1ebfd80 <std::__1::vector<GameCore::Definition::BarbarianAttackForce*, std::__1::allocator<GameCore::Definition::BarbarianAttackForce*> >::reserve(unsigned long)@plt>
    0x22ab8a2: add    rbx,0x18
    0x22ab8a6: mov    rdi,rbx
    0x22ab8a9: mov    rsi,r14
    0x22ab8ac: add    rsp,0x8
    0x22ab8b0: pop    rbx
    0x22ab8b1: pop    r14
    0x22ab8b3: jmp    1ebfd80 <std::__1::vector<GameCore::Definition::BarbarianAttackForce*, std::__1::allocator<GameCore::Definition::BarbarianAttackForce*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22ab890";
}
// XP2 pending 0x22ab8e0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce>::push_back(GameCore::Definition::BarbarianAttackForce * value) {
    /* XP2 assembly
    0x22ab8e0: push   r14
    0x22ab8e2: push   rbx
    0x22ab8e3: push   rax
    0x22ab8e4: mov    rbx,rdi
    0x22ab8e7: mov    QWORD PTR [rsp],rsi
    0x22ab8eb: test   rsi,rsi
    0x22ab8ee: je     22ab938
    0x22ab8f0: mov    rax,QWORD PTR [rbx+0x8]
    0x22ab8f4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22ab8f8: jae    22ab908
    0x22ab8fa: mov    rcx,QWORD PTR [rsp]
    0x22ab8fe: mov    QWORD PTR [rax],rcx
    0x22ab901: add    QWORD PTR [rbx+0x8],0x8
    0x22ab906: jmp    22ab913
    0x22ab908: mov    rsi,rsp
    0x22ab90b: mov    rdi,rbx
    0x22ab90e: call   1ed3df0 <void std::__1::vector<GameCore::Definition::BarbarianAttackForce*, std::__1::allocator<GameCore::Definition::BarbarianAttackForce*> >::__emplace_back_slow_path<GameCore::Definition::BarbarianAttackForce*&>(GameCore::Definition::BarbarianAttackForce*&)@plt>
    0x22ab913: mov    rdi,QWORD PTR [rbx+0x18]
    0x22ab917: mov    rsi,QWORD PTR [rbx+0x20]
    0x22ab91b: lea    rbx,[rbx+0x18]
    0x22ab91f: mov    r14,rsp
    0x22ab922: mov    rdx,r14
    0x22ab925: call   1ed48e0 <std::__1::__wrap_iter<GameCore::Definition::BarbarianAttackForce**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::BarbarianAttackForce**>, GameCore::Definition::BarbarianAttackForce*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce>::push_back(GameCore::Definition::BarbarianAttackForce*)::{lambda(GameCore::Definition::BarbarianAttackForce const*, GameCore::Definition::BarbarianAttackForce const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::BarbarianAttackForce**>, std::__1::__wrap_iter<GameCore::Definition::BarbarianAttackForce**>, GameCore::Definition::BarbarianAttackForce* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce>::push_back(GameCore::Definition::BarbarianAttackForce*)::{lambda(GameCore::Definition::BarbarianAttackForce const*, GameCore::Definition::BarbarianAttackForce const*)#1})@plt>
    0x22ab92a: mov    rdi,rbx
    0x22ab92d: mov    rsi,rax
    0x22ab930: mov    rdx,r14
    0x22ab933: call   1e0e770 <std::__1::__wrap_iter<GameCore::Definition::BarbarianAttackForce**> std::__1::vector<GameCore::Definition::BarbarianAttackForce*, std::__1::allocator<GameCore::Definition::BarbarianAttackForce*> >::emplace<GameCore::Definition::BarbarianAttackForce*&>(std::__1::__wrap_iter<GameCore::Definition::BarbarianAttackForce* const*>, GameCore::Definition::BarbarianAttackForce*&)@plt>
    0x22ab938: add    rsp,0x8
    0x22ab93c: pop    rbx
    0x22ab93d: pop    r14
    0x22ab93f: ret
    */
    throw "TODO: reconstruct 0x22ab8e0";
}
// XP2 pending 0x22832f0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce>::begin() {
    /* XP2 assembly
    0x22832f0: mov    rax,QWORD PTR [rdi]
    0x22832f3: ret
    */
    throw "TODO: reconstruct 0x22832f0";
}
// XP2 pending 0x2283300
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce>::end() {
    /* XP2 assembly
    0x2283300: mov    rax,QWORD PTR [rdi+0x8]
    0x2283304: ret
    */
    throw "TODO: reconstruct 0x2283300";
}
// XP2 pending 0x22833b0
const GameCore::Definition::BarbarianAttackForce * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x22833b0: push   rbp
    0x22833b1: push   r15
    0x22833b3: push   r14
    0x22833b5: push   rbx
    0x22833b6: push   rax
    0x22833b7: mov    r15d,esi
    0x22833ba: mov    rbx,QWORD PTR [rdi]
    0x22833bd: mov    rbp,QWORD PTR [rdi+0x8]
    0x22833c1: xor    r14d,r14d
    0x22833c4: cmp    rbx,rbp
    0x22833c7: je     22833eb
    0x22833c9: nop    DWORD PTR [rax+0x0]
    0x22833d0: mov    rdi,QWORD PTR [rbx]
    0x22833d3: call   1e912c0 <GameCore::Definition::BarbarianAttackForce::GetDatabaseRowId() const@plt>
    0x22833d8: cmp    eax,r15d
    0x22833db: je     22833e8
    0x22833dd: add    rbx,0x8
    0x22833e1: cmp    rbp,rbx
    0x22833e4: jne    22833d0
    0x22833e6: jmp    22833eb
    0x22833e8: mov    r14,QWORD PTR [rbx]
    0x22833eb: mov    rax,r14
    0x22833ee: add    rsp,0x8
    0x22833f2: pop    rbx
    0x22833f3: pop    r14
    0x22833f5: pop    r15
    0x22833f7: pop    rbp
    0x22833f8: ret
    */
    throw "TODO: reconstruct 0x22833b0";
}
// XP2 pending 0x22ab8d0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce>::size() const {
    /* XP2 assembly
    0x22ab8d0: mov    rax,QWORD PTR [rdi+0x8]
    0x22ab8d4: sub    rax,QWORD PTR [rdi]
    0x22ab8d7: shr    rax,0x3
    0x22ab8db: ret
    */
    throw "TODO: reconstruct 0x22ab8d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>
// XP2 pending 0x22464d0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22464d0: xorps  xmm0,xmm0
    0x22464d3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x22464d7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x22464db: movups XMMWORD PTR [rdi],xmm0
    0x22464de: ret
    */
    throw "TODO: reconstruct 0x22464d0";
}
// XP2 pending 0x2249e70
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2249e70: push   rbx
    0x2249e71: mov    rbx,rdi
    0x2249e74: call   1e0e620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>::clear()@plt>
    0x2249e79: lea    rdi,[rbx+0x18]
    0x2249e7d: call   1edcdb0 <std::__1::__vector_base<GameCore::Definition::BarbarianTribe*, std::__1::allocator<GameCore::Definition::BarbarianTribe*> >::~__vector_base()@plt>
    0x2249e82: mov    rdi,rbx
    0x2249e85: pop    rbx
    0x2249e86: jmp    1edcdb0 <std::__1::__vector_base<GameCore::Definition::BarbarianTribe*, std::__1::allocator<GameCore::Definition::BarbarianTribe*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2249e70";
}
// XP2 pending 0x229e140
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>::clear() {
    /* XP2 assembly
    0x229e140: push   r15
    0x229e142: push   r14
    0x229e144: push   rbx
    0x229e145: mov    r14,rdi
    0x229e148: mov    rbx,QWORD PTR [r14]
    0x229e14b: mov    r15,QWORD PTR [r14+0x8]
    0x229e14f: cmp    rbx,r15
    0x229e152: je     229e177
    0x229e154: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229e160: mov    rdi,QWORD PTR [rbx]
    0x229e163: test   rdi,rdi
    0x229e166: je     229e16e
    0x229e168: mov    rax,QWORD PTR [rdi]
    0x229e16b: call   QWORD PTR [rax+0x8]
    0x229e16e: add    rbx,0x8
    0x229e172: cmp    r15,rbx
    0x229e175: jne    229e160
    0x229e177: mov    rax,QWORD PTR [r14]
    0x229e17a: mov    rcx,QWORD PTR [r14+0x18]
    0x229e17e: mov    QWORD PTR [r14+0x8],rax
    0x229e182: mov    QWORD PTR [r14+0x20],rcx
    0x229e186: pop    rbx
    0x229e187: pop    r14
    0x229e189: pop    r15
    0x229e18b: ret
    */
    throw "TODO: reconstruct 0x229e140";
}
// XP2 pending 0x22ac0c0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22ac0c0: push   r14
    0x22ac0c2: push   rbx
    0x22ac0c3: push   rax
    0x22ac0c4: mov    rbx,rdi
    0x22ac0c7: mov    r14d,esi
    0x22ac0ca: mov    rsi,r14
    0x22ac0cd: call   1ecb970 <std::__1::vector<GameCore::Definition::BarbarianTribe*, std::__1::allocator<GameCore::Definition::BarbarianTribe*> >::reserve(unsigned long)@plt>
    0x22ac0d2: add    rbx,0x18
    0x22ac0d6: mov    rdi,rbx
    0x22ac0d9: mov    rsi,r14
    0x22ac0dc: add    rsp,0x8
    0x22ac0e0: pop    rbx
    0x22ac0e1: pop    r14
    0x22ac0e3: jmp    1ecb970 <std::__1::vector<GameCore::Definition::BarbarianTribe*, std::__1::allocator<GameCore::Definition::BarbarianTribe*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22ac0c0";
}
// XP2 pending 0x22ac110
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>::push_back(GameCore::Definition::BarbarianTribe * value) {
    /* XP2 assembly
    0x22ac110: push   r14
    0x22ac112: push   rbx
    0x22ac113: push   rax
    0x22ac114: mov    rbx,rdi
    0x22ac117: mov    QWORD PTR [rsp],rsi
    0x22ac11b: test   rsi,rsi
    0x22ac11e: je     22ac168
    0x22ac120: mov    rax,QWORD PTR [rbx+0x8]
    0x22ac124: cmp    rax,QWORD PTR [rbx+0x10]
    0x22ac128: jae    22ac138
    0x22ac12a: mov    rcx,QWORD PTR [rsp]
    0x22ac12e: mov    QWORD PTR [rax],rcx
    0x22ac131: add    QWORD PTR [rbx+0x8],0x8
    0x22ac136: jmp    22ac143
    0x22ac138: mov    rsi,rsp
    0x22ac13b: mov    rdi,rbx
    0x22ac13e: call   1e6c970 <void std::__1::vector<GameCore::Definition::BarbarianTribe*, std::__1::allocator<GameCore::Definition::BarbarianTribe*> >::__emplace_back_slow_path<GameCore::Definition::BarbarianTribe*&>(GameCore::Definition::BarbarianTribe*&)@plt>
    0x22ac143: mov    rdi,QWORD PTR [rbx+0x18]
    0x22ac147: mov    rsi,QWORD PTR [rbx+0x20]
    0x22ac14b: lea    rbx,[rbx+0x18]
    0x22ac14f: mov    r14,rsp
    0x22ac152: mov    rdx,r14
    0x22ac155: call   1eae8a0 <std::__1::__wrap_iter<GameCore::Definition::BarbarianTribe**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::BarbarianTribe**>, GameCore::Definition::BarbarianTribe*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>::push_back(GameCore::Definition::BarbarianTribe*)::{lambda(GameCore::Definition::BarbarianTribe const*, GameCore::Definition::BarbarianTribe const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::BarbarianTribe**>, std::__1::__wrap_iter<GameCore::Definition::BarbarianTribe**>, GameCore::Definition::BarbarianTribe* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>::push_back(GameCore::Definition::BarbarianTribe*)::{lambda(GameCore::Definition::BarbarianTribe const*, GameCore::Definition::BarbarianTribe const*)#1})@plt>
    0x22ac15a: mov    rdi,rbx
    0x22ac15d: mov    rsi,rax
    0x22ac160: mov    rdx,r14
    0x22ac163: call   1f05820 <std::__1::__wrap_iter<GameCore::Definition::BarbarianTribe**> std::__1::vector<GameCore::Definition::BarbarianTribe*, std::__1::allocator<GameCore::Definition::BarbarianTribe*> >::emplace<GameCore::Definition::BarbarianTribe*&>(std::__1::__wrap_iter<GameCore::Definition::BarbarianTribe* const*>, GameCore::Definition::BarbarianTribe*&)@plt>
    0x22ac168: add    rsp,0x8
    0x22ac16c: pop    rbx
    0x22ac16d: pop    r14
    0x22ac16f: ret
    */
    throw "TODO: reconstruct 0x22ac110";
}
// XP2 pending 0x2283380
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>::begin() {
    /* XP2 assembly
    0x2283380: mov    rax,QWORD PTR [rdi]
    0x2283383: ret
    */
    throw "TODO: reconstruct 0x2283380";
}
// XP2 pending 0x263cf40
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>::begin() const {
    /* XP2 assembly
    0x263cf40: mov    rax,QWORD PTR [rdi]
    0x263cf43: ret
    */
    throw "TODO: reconstruct 0x263cf40";
}
// XP2 pending 0x2283390
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>::end() {
    /* XP2 assembly
    0x2283390: mov    rax,QWORD PTR [rdi+0x8]
    0x2283394: ret
    */
    throw "TODO: reconstruct 0x2283390";
}
// XP2 pending 0x263cf50
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>::end() const {
    /* XP2 assembly
    0x263cf50: mov    rax,QWORD PTR [rdi+0x8]
    0x263cf54: ret
    */
    throw "TODO: reconstruct 0x263cf50";
}
// XP2 pending 0x2283b80
const GameCore::Definition::BarbarianTribe * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2283b80: push   rbp
    0x2283b81: push   r15
    0x2283b83: push   r14
    0x2283b85: push   rbx
    0x2283b86: push   rax
    0x2283b87: mov    r15d,esi
    0x2283b8a: mov    rbx,QWORD PTR [rdi]
    0x2283b8d: mov    rbp,QWORD PTR [rdi+0x8]
    0x2283b91: xor    r14d,r14d
    0x2283b94: cmp    rbx,rbp
    0x2283b97: je     2283bbb
    0x2283b99: nop    DWORD PTR [rax+0x0]
    0x2283ba0: mov    rdi,QWORD PTR [rbx]
    0x2283ba3: call   1f771c0 <GameCore::Definition::BarbarianTribe::GetDatabaseRowId() const@plt>
    0x2283ba8: cmp    eax,r15d
    0x2283bab: je     2283bb8
    0x2283bad: add    rbx,0x8
    0x2283bb1: cmp    rbp,rbx
    0x2283bb4: jne    2283ba0
    0x2283bb6: jmp    2283bbb
    0x2283bb8: mov    r14,QWORD PTR [rbx]
    0x2283bbb: mov    rax,r14
    0x2283bbe: add    rsp,0x8
    0x2283bc2: pop    rbx
    0x2283bc3: pop    r14
    0x2283bc5: pop    r15
    0x2283bc7: pop    rbp
    0x2283bc8: ret
    */
    throw "TODO: reconstruct 0x2283b80";
}
// XP2 pending 0x22ac100
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>::size() const {
    /* XP2 assembly
    0x22ac100: mov    rax,QWORD PTR [rdi+0x8]
    0x22ac104: sub    rax,QWORD PTR [rdi]
    0x22ac107: shr    rax,0x3
    0x22ac10b: ret
    */
    throw "TODO: reconstruct 0x22ac100";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>
// XP2 pending 0x2246530
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246530: xorps  xmm0,xmm0
    0x2246533: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246537: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224653b: movups XMMWORD PTR [rdi],xmm0
    0x224653e: ret
    */
    throw "TODO: reconstruct 0x2246530";
}
// XP2 pending 0x2249db0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2249db0: push   rbx
    0x2249db1: mov    rbx,rdi
    0x2249db4: call   1e4fd20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>::clear()@plt>
    0x2249db9: lea    rdi,[rbx+0x18]
    0x2249dbd: call   1f1f590 <std::__1::__vector_base<GameCore::Definition::BarbarianTribeName*, std::__1::allocator<GameCore::Definition::BarbarianTribeName*> >::~__vector_base()@plt>
    0x2249dc2: mov    rdi,rbx
    0x2249dc5: pop    rbx
    0x2249dc6: jmp    1f1f590 <std::__1::__vector_base<GameCore::Definition::BarbarianTribeName*, std::__1::allocator<GameCore::Definition::BarbarianTribeName*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2249db0";
}
// XP2 pending 0x229e3e0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>::clear() {
    /* XP2 assembly
    0x229e3e0: push   r15
    0x229e3e2: push   r14
    0x229e3e4: push   rbx
    0x229e3e5: mov    r14,rdi
    0x229e3e8: mov    rbx,QWORD PTR [r14]
    0x229e3eb: mov    r15,QWORD PTR [r14+0x8]
    0x229e3ef: cmp    rbx,r15
    0x229e3f2: je     229e417
    0x229e3f4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229e400: mov    rdi,QWORD PTR [rbx]
    0x229e403: test   rdi,rdi
    0x229e406: je     229e40e
    0x229e408: mov    rax,QWORD PTR [rdi]
    0x229e40b: call   QWORD PTR [rax+0x8]
    0x229e40e: add    rbx,0x8
    0x229e412: cmp    r15,rbx
    0x229e415: jne    229e400
    0x229e417: mov    rax,QWORD PTR [r14]
    0x229e41a: mov    rcx,QWORD PTR [r14+0x18]
    0x229e41e: mov    QWORD PTR [r14+0x8],rax
    0x229e422: mov    QWORD PTR [r14+0x20],rcx
    0x229e426: pop    rbx
    0x229e427: pop    r14
    0x229e429: pop    r15
    0x229e42b: ret
    */
    throw "TODO: reconstruct 0x229e3e0";
}
// XP2 pending 0x22add20
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22add20: push   r14
    0x22add22: push   rbx
    0x22add23: push   rax
    0x22add24: mov    rbx,rdi
    0x22add27: mov    r14d,esi
    0x22add2a: mov    rsi,r14
    0x22add2d: call   1f19900 <std::__1::vector<GameCore::Definition::BarbarianTribeName*, std::__1::allocator<GameCore::Definition::BarbarianTribeName*> >::reserve(unsigned long)@plt>
    0x22add32: add    rbx,0x18
    0x22add36: mov    rdi,rbx
    0x22add39: mov    rsi,r14
    0x22add3c: add    rsp,0x8
    0x22add40: pop    rbx
    0x22add41: pop    r14
    0x22add43: jmp    1f19900 <std::__1::vector<GameCore::Definition::BarbarianTribeName*, std::__1::allocator<GameCore::Definition::BarbarianTribeName*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22add20";
}
// XP2 pending 0x22add70
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>::push_back(GameCore::Definition::BarbarianTribeName * value) {
    /* XP2 assembly
    0x22add70: push   r14
    0x22add72: push   rbx
    0x22add73: push   rax
    0x22add74: mov    rbx,rdi
    0x22add77: mov    QWORD PTR [rsp],rsi
    0x22add7b: test   rsi,rsi
    0x22add7e: je     22addc8
    0x22add80: mov    rax,QWORD PTR [rbx+0x8]
    0x22add84: cmp    rax,QWORD PTR [rbx+0x10]
    0x22add88: jae    22add98
    0x22add8a: mov    rcx,QWORD PTR [rsp]
    0x22add8e: mov    QWORD PTR [rax],rcx
    0x22add91: add    QWORD PTR [rbx+0x8],0x8
    0x22add96: jmp    22adda3
    0x22add98: mov    rsi,rsp
    0x22add9b: mov    rdi,rbx
    0x22add9e: call   1eab710 <void std::__1::vector<GameCore::Definition::BarbarianTribeName*, std::__1::allocator<GameCore::Definition::BarbarianTribeName*> >::__emplace_back_slow_path<GameCore::Definition::BarbarianTribeName*&>(GameCore::Definition::BarbarianTribeName*&)@plt>
    0x22adda3: mov    rdi,QWORD PTR [rbx+0x18]
    0x22adda7: mov    rsi,QWORD PTR [rbx+0x20]
    0x22addab: lea    rbx,[rbx+0x18]
    0x22addaf: mov    r14,rsp
    0x22addb2: mov    rdx,r14
    0x22addb5: call   1fa6f90 <std::__1::__wrap_iter<GameCore::Definition::BarbarianTribeName**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::BarbarianTribeName**>, GameCore::Definition::BarbarianTribeName*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>::push_back(GameCore::Definition::BarbarianTribeName*)::{lambda(GameCore::Definition::BarbarianTribeName const*, GameCore::Definition::BarbarianTribeName const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::BarbarianTribeName**>, std::__1::__wrap_iter<GameCore::Definition::BarbarianTribeName**>, GameCore::Definition::BarbarianTribeName* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>::push_back(GameCore::Definition::BarbarianTribeName*)::{lambda(GameCore::Definition::BarbarianTribeName const*, GameCore::Definition::BarbarianTribeName const*)#1})@plt>
    0x22addba: mov    rdi,rbx
    0x22addbd: mov    rsi,rax
    0x22addc0: mov    rdx,r14
    0x22addc3: call   1ea9b30 <std::__1::__wrap_iter<GameCore::Definition::BarbarianTribeName**> std::__1::vector<GameCore::Definition::BarbarianTribeName*, std::__1::allocator<GameCore::Definition::BarbarianTribeName*> >::emplace<GameCore::Definition::BarbarianTribeName*&>(std::__1::__wrap_iter<GameCore::Definition::BarbarianTribeName* const*>, GameCore::Definition::BarbarianTribeName*&)@plt>
    0x22addc8: add    rsp,0x8
    0x22addcc: pop    rbx
    0x22addcd: pop    r14
    0x22addcf: ret
    */
    throw "TODO: reconstruct 0x22add70";
}
// XP2 pending 0x2283b30
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>::begin() {
    /* XP2 assembly
    0x2283b30: mov    rax,QWORD PTR [rdi]
    0x2283b33: ret
    */
    throw "TODO: reconstruct 0x2283b30";
}
// XP2 pending 0x2283b40
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>::end() {
    /* XP2 assembly
    0x2283b40: mov    rax,QWORD PTR [rdi+0x8]
    0x2283b44: ret
    */
    throw "TODO: reconstruct 0x2283b40";
}
// XP2 pending 0x22837b0
const GameCore::Definition::BarbarianTribeName * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x22837b0: push   rbp
    0x22837b1: push   r15
    0x22837b3: push   r14
    0x22837b5: push   rbx
    0x22837b6: push   rax
    0x22837b7: mov    r15d,esi
    0x22837ba: mov    rbx,QWORD PTR [rdi]
    0x22837bd: mov    rbp,QWORD PTR [rdi+0x8]
    0x22837c1: xor    r14d,r14d
    0x22837c4: cmp    rbx,rbp
    0x22837c7: je     22837eb
    0x22837c9: nop    DWORD PTR [rax+0x0]
    0x22837d0: mov    rdi,QWORD PTR [rbx]
    0x22837d3: call   1f04fd0 <GameCore::Definition::BarbarianTribeName::GetDatabaseRowId() const@plt>
    0x22837d8: cmp    eax,r15d
    0x22837db: je     22837e8
    0x22837dd: add    rbx,0x8
    0x22837e1: cmp    rbp,rbx
    0x22837e4: jne    22837d0
    0x22837e6: jmp    22837eb
    0x22837e8: mov    r14,QWORD PTR [rbx]
    0x22837eb: mov    rax,r14
    0x22837ee: add    rsp,0x8
    0x22837f2: pop    rbx
    0x22837f3: pop    r14
    0x22837f5: pop    r15
    0x22837f7: pop    rbp
    0x22837f8: ret
    */
    throw "TODO: reconstruct 0x22837b0";
}
// XP2 pending 0x2829e70
const GameCore::Definition::BarbarianTribeName * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>::Find(uint32_t uiHashOrIndex) const {
    /* XP2 assembly
    0x2829e70: push   r15
    0x2829e72: push   r14
    0x2829e74: push   rbx
    0x2829e75: sub    rsp,0x10
    0x2829e79: mov    r14,rdi
    0x2829e7c: mov    DWORD PTR [rsp+0xc],esi
    0x2829e80: mov    ebx,esi
    0x2829e82: mov    rax,QWORD PTR [r14+0x8]
    0x2829e86: sub    rax,QWORD PTR [r14]
    0x2829e89: sar    rax,0x3
    0x2829e8d: cmp    rax,rbx
    0x2829e90: jbe    2829e9b
    0x2829e92: shl    rbx,0x3
    0x2829e96: add    rbx,QWORD PTR [r14]
    0x2829e99: jmp    2829ecc
    0x2829e9b: mov    rdi,QWORD PTR [r14+0x18]
    0x2829e9f: mov    rsi,QWORD PTR [r14+0x20]
    0x2829ea3: lea    r15,[rsp+0xc]
    0x2829ea8: mov    rdx,r15
    0x2829eab: call   1ed9220 <std::__1::__wrap_iter<GameCore::Definition::BarbarianTribeName* const*> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::BarbarianTribeName* const*>, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>::Find(unsigned int) const::{lambda(GameCore::Definition::BarbarianTribeName const*, unsigned int)#1}>(std::__1::__wrap_iter<GameCore::Definition::BarbarianTribeName* const*>, std::__1::__wrap_iter<GameCore::Definition::BarbarianTribeName* const*>, unsigned int const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>::Find(unsigned int) const::{lambda(GameCore::Definition::BarbarianTribeName const*, unsigned int)#1})@plt>
    0x2829eb0: mov    rbx,rax
    0x2829eb3: mov    rsi,QWORD PTR [r14+0x20]
    0x2829eb7: lea    rcx,[rsp+0x8]
    0x2829ebc: mov    rdi,rbx
    0x2829ebf: mov    rdx,r15
    0x2829ec2: call   1f57a60 <std::__1::__wrap_iter<GameCore::Definition::BarbarianTribeName* const*> std::__1::__upper_bound<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>::Find(unsigned int) const::{lambda(unsigned int, GameCore::Definition::BarbarianTribeName const*)#1}&, std::__1::__wrap_iter<GameCore::Definition::BarbarianTribeName* const*>, unsigned int>(std::__1::__wrap_iter<GameCore::Definition::BarbarianTribeName* const*>, std::__1::__wrap_iter<GameCore::Definition::BarbarianTribeName* const*>, unsigned int const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>::Find(unsigned int) const::{lambda(unsigned int, GameCore::Definition::BarbarianTribeName const*)#1}&)@plt>
    0x2829ec7: cmp    rbx,rax
    0x2829eca: je     2829ed1
    0x2829ecc: mov    rax,QWORD PTR [rbx]
    0x2829ecf: jmp    2829ed3
    0x2829ed1: xor    eax,eax
    0x2829ed3: add    rsp,0x10
    0x2829ed7: pop    rbx
    0x2829ed8: pop    r14
    0x2829eda: pop    r15
    0x2829edc: ret
    */
    throw "TODO: reconstruct 0x2829e70";
}
// XP2 pending 0x22add60
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>::size() const {
    /* XP2 assembly
    0x22add60: mov    rax,QWORD PTR [rdi+0x8]
    0x22add64: sub    rax,QWORD PTR [rdi]
    0x22add67: shr    rax,0x3
    0x22add6b: ret
    */
    throw "TODO: reconstruct 0x22add60";
}
// XP2 pending 0x2829e60
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>::GetCount() const {
    /* XP2 assembly
    0x2829e60: jmp    1f34620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>::size() const@plt>
    */
    throw "TODO: reconstruct 0x2829e60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet>
// XP2 pending 0x2246500
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246500: xorps  xmm0,xmm0
    0x2246503: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246507: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224650b: movups XMMWORD PTR [rdi],xmm0
    0x224650e: ret
    */
    throw "TODO: reconstruct 0x2246500";
}
// XP2 pending 0x2249e10
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2249e10: push   rbx
    0x2249e11: mov    rbx,rdi
    0x2249e14: call   1e4e5d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet>::clear()@plt>
    0x2249e19: lea    rdi,[rbx+0x18]
    0x2249e1d: call   1f5ec70 <std::__1::__vector_base<GameCore::Definition::BarbarianTribe_MapConditionSet*, std::__1::allocator<GameCore::Definition::BarbarianTribe_MapConditionSet*> >::~__vector_base()@plt>
    0x2249e22: mov    rdi,rbx
    0x2249e25: pop    rbx
    0x2249e26: jmp    1f5ec70 <std::__1::__vector_base<GameCore::Definition::BarbarianTribe_MapConditionSet*, std::__1::allocator<GameCore::Definition::BarbarianTribe_MapConditionSet*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2249e10";
}
// XP2 pending 0x229e290
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet>::clear() {
    /* XP2 assembly
    0x229e290: push   r15
    0x229e292: push   r14
    0x229e294: push   rbx
    0x229e295: mov    r14,rdi
    0x229e298: mov    rbx,QWORD PTR [r14]
    0x229e29b: mov    r15,QWORD PTR [r14+0x8]
    0x229e29f: cmp    rbx,r15
    0x229e2a2: je     229e2c7
    0x229e2a4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229e2b0: mov    rdi,QWORD PTR [rbx]
    0x229e2b3: test   rdi,rdi
    0x229e2b6: je     229e2be
    0x229e2b8: mov    rax,QWORD PTR [rdi]
    0x229e2bb: call   QWORD PTR [rax+0x8]
    0x229e2be: add    rbx,0x8
    0x229e2c2: cmp    r15,rbx
    0x229e2c5: jne    229e2b0
    0x229e2c7: mov    rax,QWORD PTR [r14]
    0x229e2ca: mov    rcx,QWORD PTR [r14+0x18]
    0x229e2ce: mov    QWORD PTR [r14+0x8],rax
    0x229e2d2: mov    QWORD PTR [r14+0x20],rcx
    0x229e2d6: pop    rbx
    0x229e2d7: pop    r14
    0x229e2d9: pop    r15
    0x229e2db: ret
    */
    throw "TODO: reconstruct 0x229e290";
}
// XP2 pending 0x22acef0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22acef0: push   r14
    0x22acef2: push   rbx
    0x22acef3: push   rax
    0x22acef4: mov    rbx,rdi
    0x22acef7: mov    r14d,esi
    0x22acefa: mov    rsi,r14
    0x22acefd: call   1e1c360 <std::__1::vector<GameCore::Definition::BarbarianTribe_MapConditionSet*, std::__1::allocator<GameCore::Definition::BarbarianTribe_MapConditionSet*> >::reserve(unsigned long)@plt>
    0x22acf02: add    rbx,0x18
    0x22acf06: mov    rdi,rbx
    0x22acf09: mov    rsi,r14
    0x22acf0c: add    rsp,0x8
    0x22acf10: pop    rbx
    0x22acf11: pop    r14
    0x22acf13: jmp    1e1c360 <std::__1::vector<GameCore::Definition::BarbarianTribe_MapConditionSet*, std::__1::allocator<GameCore::Definition::BarbarianTribe_MapConditionSet*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22acef0";
}
// XP2 pending 0x22acf40
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet>::push_back(GameCore::Definition::BarbarianTribe_MapConditionSet * value) {
    /* XP2 assembly
    0x22acf40: push   r14
    0x22acf42: push   rbx
    0x22acf43: push   rax
    0x22acf44: mov    rbx,rdi
    0x22acf47: mov    QWORD PTR [rsp],rsi
    0x22acf4b: test   rsi,rsi
    0x22acf4e: je     22acf98
    0x22acf50: mov    rax,QWORD PTR [rbx+0x8]
    0x22acf54: cmp    rax,QWORD PTR [rbx+0x10]
    0x22acf58: jae    22acf68
    0x22acf5a: mov    rcx,QWORD PTR [rsp]
    0x22acf5e: mov    QWORD PTR [rax],rcx
    0x22acf61: add    QWORD PTR [rbx+0x8],0x8
    0x22acf66: jmp    22acf73
    0x22acf68: mov    rsi,rsp
    0x22acf6b: mov    rdi,rbx
    0x22acf6e: call   1f561b0 <void std::__1::vector<GameCore::Definition::BarbarianTribe_MapConditionSet*, std::__1::allocator<GameCore::Definition::BarbarianTribe_MapConditionSet*> >::__emplace_back_slow_path<GameCore::Definition::BarbarianTribe_MapConditionSet*&>(GameCore::Definition::BarbarianTribe_MapConditionSet*&)@plt>
    0x22acf73: mov    rdi,QWORD PTR [rbx+0x18]
    0x22acf77: mov    rsi,QWORD PTR [rbx+0x20]
    0x22acf7b: lea    rbx,[rbx+0x18]
    0x22acf7f: mov    r14,rsp
    0x22acf82: mov    rdx,r14
    0x22acf85: call   1f0bc60 <std::__1::__wrap_iter<GameCore::Definition::BarbarianTribe_MapConditionSet**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::BarbarianTribe_MapConditionSet**>, GameCore::Definition::BarbarianTribe_MapConditionSet*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet>::push_back(GameCore::Definition::BarbarianTribe_MapConditionSet*)::{lambda(GameCore::Definition::BarbarianTribe_MapConditionSet const*, GameCore::Definition::BarbarianTribe_MapConditionSet const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::BarbarianTribe_MapConditionSet**>, std::__1::__wrap_iter<GameCore::Definition::BarbarianTribe_MapConditionSet**>, GameCore::Definition::BarbarianTribe_MapConditionSet* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet>::push_back(GameCore::Definition::BarbarianTribe_MapConditionSet*)::{lambda(GameCore::Definition::BarbarianTribe_MapConditionSet const*, GameCore::Definition::BarbarianTribe_MapConditionSet const*)#1})@plt>
    0x22acf8a: mov    rdi,rbx
    0x22acf8d: mov    rsi,rax
    0x22acf90: mov    rdx,r14
    0x22acf93: call   1ed1140 <std::__1::__wrap_iter<GameCore::Definition::BarbarianTribe_MapConditionSet**> std::__1::vector<GameCore::Definition::BarbarianTribe_MapConditionSet*, std::__1::allocator<GameCore::Definition::BarbarianTribe_MapConditionSet*> >::emplace<GameCore::Definition::BarbarianTribe_MapConditionSet*&>(std::__1::__wrap_iter<GameCore::Definition::BarbarianTribe_MapConditionSet* const*>, GameCore::Definition::BarbarianTribe_MapConditionSet*&)@plt>
    0x22acf98: add    rsp,0x8
    0x22acf9c: pop    rbx
    0x22acf9d: pop    r14
    0x22acf9f: ret
    */
    throw "TODO: reconstruct 0x22acf40";
}
// XP2 pending 0x2283cc0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet>::begin() {
    /* XP2 assembly
    0x2283cc0: mov    rax,QWORD PTR [rdi]
    0x2283cc3: ret
    */
    throw "TODO: reconstruct 0x2283cc0";
}
// XP2 pending 0x263cfb0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet>::begin() const {
    /* XP2 assembly
    0x263cfb0: mov    rax,QWORD PTR [rdi]
    0x263cfb3: ret
    */
    throw "TODO: reconstruct 0x263cfb0";
}
// XP2 pending 0x2283cd0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet>::end() {
    /* XP2 assembly
    0x2283cd0: mov    rax,QWORD PTR [rdi+0x8]
    0x2283cd4: ret
    */
    throw "TODO: reconstruct 0x2283cd0";
}
// XP2 pending 0x263cfc0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet>::end() const {
    /* XP2 assembly
    0x263cfc0: mov    rax,QWORD PTR [rdi+0x8]
    0x263cfc4: ret
    */
    throw "TODO: reconstruct 0x263cfc0";
}
// XP2 pending 0x2283c30
const GameCore::Definition::BarbarianTribe_MapConditionSet * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2283c30: push   rbp
    0x2283c31: push   r15
    0x2283c33: push   r14
    0x2283c35: push   rbx
    0x2283c36: push   rax
    0x2283c37: mov    r15d,esi
    0x2283c3a: mov    rbx,QWORD PTR [rdi]
    0x2283c3d: mov    rbp,QWORD PTR [rdi+0x8]
    0x2283c41: xor    r14d,r14d
    0x2283c44: cmp    rbx,rbp
    0x2283c47: je     2283c6b
    0x2283c49: nop    DWORD PTR [rax+0x0]
    0x2283c50: mov    rdi,QWORD PTR [rbx]
    0x2283c53: call   1f2a890 <GameCore::Definition::BarbarianTribe_MapConditionSet::GetDatabaseRowId() const@plt>
    0x2283c58: cmp    eax,r15d
    0x2283c5b: je     2283c68
    0x2283c5d: add    rbx,0x8
    0x2283c61: cmp    rbp,rbx
    0x2283c64: jne    2283c50
    0x2283c66: jmp    2283c6b
    0x2283c68: mov    r14,QWORD PTR [rbx]
    0x2283c6b: mov    rax,r14
    0x2283c6e: add    rsp,0x8
    0x2283c72: pop    rbx
    0x2283c73: pop    r14
    0x2283c75: pop    r15
    0x2283c77: pop    rbp
    0x2283c78: ret
    */
    throw "TODO: reconstruct 0x2283c30";
}
// XP2 pending 0x22acf30
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet>::size() const {
    /* XP2 assembly
    0x22acf30: mov    rax,QWORD PTR [rdi+0x8]
    0x22acf34: sub    rax,QWORD PTR [rdi]
    0x22acf37: shr    rax,0x3
    0x22acf3b: ret
    */
    throw "TODO: reconstruct 0x22acf30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>
// XP2 pending 0x2246550
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246550: xorps  xmm0,xmm0
    0x2246553: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246557: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224655b: movups XMMWORD PTR [rdi],xmm0
    0x224655e: ret
    */
    throw "TODO: reconstruct 0x2246550";
}
// XP2 pending 0x2249d70
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2249d70: push   rbx
    0x2249d71: mov    rbx,rdi
    0x2249d74: call   1e7e800 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::clear()@plt>
    0x2249d79: lea    rdi,[rbx+0x18]
    0x2249d7d: call   1ebadf0 <std::__1::__vector_base<GameCore::Definition::Belief*, std::__1::allocator<GameCore::Definition::Belief*> >::~__vector_base()@plt>
    0x2249d82: mov    rdi,rbx
    0x2249d85: pop    rbx
    0x2249d86: jmp    1ebadf0 <std::__1::__vector_base<GameCore::Definition::Belief*, std::__1::allocator<GameCore::Definition::Belief*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2249d70";
}
// XP2 pending 0x229e4c0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::clear() {
    /* XP2 assembly
    0x229e4c0: push   r15
    0x229e4c2: push   r14
    0x229e4c4: push   rbx
    0x229e4c5: mov    r14,rdi
    0x229e4c8: mov    rbx,QWORD PTR [r14]
    0x229e4cb: mov    r15,QWORD PTR [r14+0x8]
    0x229e4cf: cmp    rbx,r15
    0x229e4d2: je     229e4f7
    0x229e4d4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229e4e0: mov    rdi,QWORD PTR [rbx]
    0x229e4e3: test   rdi,rdi
    0x229e4e6: je     229e4ee
    0x229e4e8: mov    rax,QWORD PTR [rdi]
    0x229e4eb: call   QWORD PTR [rax+0x8]
    0x229e4ee: add    rbx,0x8
    0x229e4f2: cmp    r15,rbx
    0x229e4f5: jne    229e4e0
    0x229e4f7: mov    rax,QWORD PTR [r14]
    0x229e4fa: mov    rcx,QWORD PTR [r14+0x18]
    0x229e4fe: mov    QWORD PTR [r14+0x8],rax
    0x229e502: mov    QWORD PTR [r14+0x20],rcx
    0x229e506: pop    rbx
    0x229e507: pop    r14
    0x229e509: pop    r15
    0x229e50b: ret
    */
    throw "TODO: reconstruct 0x229e4c0";
}
// XP2 pending 0x22ae850
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22ae850: push   r14
    0x22ae852: push   rbx
    0x22ae853: push   rax
    0x22ae854: mov    rbx,rdi
    0x22ae857: mov    r14d,esi
    0x22ae85a: mov    rsi,r14
    0x22ae85d: call   1e8a190 <std::__1::vector<GameCore::Definition::Belief*, std::__1::allocator<GameCore::Definition::Belief*> >::reserve(unsigned long)@plt>
    0x22ae862: add    rbx,0x18
    0x22ae866: mov    rdi,rbx
    0x22ae869: mov    rsi,r14
    0x22ae86c: add    rsp,0x8
    0x22ae870: pop    rbx
    0x22ae871: pop    r14
    0x22ae873: jmp    1e8a190 <std::__1::vector<GameCore::Definition::Belief*, std::__1::allocator<GameCore::Definition::Belief*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22ae850";
}
// XP2 pending 0x22ae890
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::push_back(GameCore::Definition::Belief * value) {
    /* XP2 assembly
    0x22ae890: push   r14
    0x22ae892: push   rbx
    0x22ae893: push   rax
    0x22ae894: mov    rbx,rdi
    0x22ae897: mov    QWORD PTR [rsp],rsi
    0x22ae89b: test   rsi,rsi
    0x22ae89e: je     22ae8e8
    0x22ae8a0: mov    rax,QWORD PTR [rbx+0x8]
    0x22ae8a4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22ae8a8: jae    22ae8b8
    0x22ae8aa: mov    rcx,QWORD PTR [rsp]
    0x22ae8ae: mov    QWORD PTR [rax],rcx
    0x22ae8b1: add    QWORD PTR [rbx+0x8],0x8
    0x22ae8b6: jmp    22ae8c3
    0x22ae8b8: mov    rsi,rsp
    0x22ae8bb: mov    rdi,rbx
    0x22ae8be: call   1ea7220 <void std::__1::vector<GameCore::Definition::Belief*, std::__1::allocator<GameCore::Definition::Belief*> >::__emplace_back_slow_path<GameCore::Definition::Belief*&>(GameCore::Definition::Belief*&)@plt>
    0x22ae8c3: mov    rdi,QWORD PTR [rbx+0x18]
    0x22ae8c7: mov    rsi,QWORD PTR [rbx+0x20]
    0x22ae8cb: lea    rbx,[rbx+0x18]
    0x22ae8cf: mov    r14,rsp
    0x22ae8d2: mov    rdx,r14
    0x22ae8d5: call   1f90d60 <std::__1::__wrap_iter<GameCore::Definition::Belief**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Belief**>, GameCore::Definition::Belief*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::push_back(GameCore::Definition::Belief*)::{lambda(GameCore::Definition::Belief const*, GameCore::Definition::Belief const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Belief**>, std::__1::__wrap_iter<GameCore::Definition::Belief**>, GameCore::Definition::Belief* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::push_back(GameCore::Definition::Belief*)::{lambda(GameCore::Definition::Belief const*, GameCore::Definition::Belief const*)#1})@plt>
    0x22ae8da: mov    rdi,rbx
    0x22ae8dd: mov    rsi,rax
    0x22ae8e0: mov    rdx,r14
    0x22ae8e3: call   1ece010 <std::__1::__wrap_iter<GameCore::Definition::Belief**> std::__1::vector<GameCore::Definition::Belief*, std::__1::allocator<GameCore::Definition::Belief*> >::emplace<GameCore::Definition::Belief*&>(std::__1::__wrap_iter<GameCore::Definition::Belief* const*>, GameCore::Definition::Belief*&)@plt>
    0x22ae8e8: add    rsp,0x8
    0x22ae8ec: pop    rbx
    0x22ae8ed: pop    r14
    0x22ae8ef: ret
    */
    throw "TODO: reconstruct 0x22ae890";
}
// XP2 pending 0x2284060
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::begin() {
    /* XP2 assembly
    0x2284060: mov    rax,QWORD PTR [rdi]
    0x2284063: ret
    */
    throw "TODO: reconstruct 0x2284060";
}
// XP2 pending 0x217a9c0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::begin() const {
    /* XP2 assembly
    0x217a9c0: mov    rax,QWORD PTR [rdi]
    0x217a9c3: ret
    */
    throw "TODO: reconstruct 0x217a9c0";
}
// XP2 pending 0x2284070
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::end() {
    /* XP2 assembly
    0x2284070: mov    rax,QWORD PTR [rdi+0x8]
    0x2284074: ret
    */
    throw "TODO: reconstruct 0x2284070";
}
// XP2 pending 0x217a9d0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::end() const {
    /* XP2 assembly
    0x217a9d0: mov    rax,QWORD PTR [rdi+0x8]
    0x217a9d4: ret
    */
    throw "TODO: reconstruct 0x217a9d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass>
// XP2 pending 0x2246560
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246560: xorps  xmm0,xmm0
    0x2246563: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246567: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224656b: movups XMMWORD PTR [rdi],xmm0
    0x224656e: ret
    */
    throw "TODO: reconstruct 0x2246560";
}
// XP2 pending 0x2249d50
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2249d50: push   rbx
    0x2249d51: mov    rbx,rdi
    0x2249d54: call   1fabaa0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass>::clear()@plt>
    0x2249d59: lea    rdi,[rbx+0x18]
    0x2249d5d: call   1e9e560 <std::__1::__vector_base<GameCore::Definition::BeliefClass*, std::__1::allocator<GameCore::Definition::BeliefClass*> >::~__vector_base()@plt>
    0x2249d62: mov    rdi,rbx
    0x2249d65: pop    rbx
    0x2249d66: jmp    1e9e560 <std::__1::__vector_base<GameCore::Definition::BeliefClass*, std::__1::allocator<GameCore::Definition::BeliefClass*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2249d50";
}
// XP2 pending 0x229e530
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass>::clear() {
    /* XP2 assembly
    0x229e530: push   r15
    0x229e532: push   r14
    0x229e534: push   rbx
    0x229e535: mov    r14,rdi
    0x229e538: mov    rbx,QWORD PTR [r14]
    0x229e53b: mov    r15,QWORD PTR [r14+0x8]
    0x229e53f: cmp    rbx,r15
    0x229e542: je     229e567
    0x229e544: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229e550: mov    rdi,QWORD PTR [rbx]
    0x229e553: test   rdi,rdi
    0x229e556: je     229e55e
    0x229e558: mov    rax,QWORD PTR [rdi]
    0x229e55b: call   QWORD PTR [rax+0x8]
    0x229e55e: add    rbx,0x8
    0x229e562: cmp    r15,rbx
    0x229e565: jne    229e550
    0x229e567: mov    rax,QWORD PTR [r14]
    0x229e56a: mov    rcx,QWORD PTR [r14+0x18]
    0x229e56e: mov    QWORD PTR [r14+0x8],rax
    0x229e572: mov    QWORD PTR [r14+0x20],rcx
    0x229e576: pop    rbx
    0x229e577: pop    r14
    0x229e579: pop    r15
    0x229e57b: ret
    */
    throw "TODO: reconstruct 0x229e530";
}
// XP2 pending 0x22af060
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22af060: push   r14
    0x22af062: push   rbx
    0x22af063: push   rax
    0x22af064: mov    rbx,rdi
    0x22af067: mov    r14d,esi
    0x22af06a: mov    rsi,r14
    0x22af06d: call   1f95810 <std::__1::vector<GameCore::Definition::BeliefClass*, std::__1::allocator<GameCore::Definition::BeliefClass*> >::reserve(unsigned long)@plt>
    0x22af072: add    rbx,0x18
    0x22af076: mov    rdi,rbx
    0x22af079: mov    rsi,r14
    0x22af07c: add    rsp,0x8
    0x22af080: pop    rbx
    0x22af081: pop    r14
    0x22af083: jmp    1f95810 <std::__1::vector<GameCore::Definition::BeliefClass*, std::__1::allocator<GameCore::Definition::BeliefClass*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22af060";
}
// XP2 pending 0x22af0b0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass>::push_back(GameCore::Definition::BeliefClass * value) {
    /* XP2 assembly
    0x22af0b0: push   r14
    0x22af0b2: push   rbx
    0x22af0b3: push   rax
    0x22af0b4: mov    rbx,rdi
    0x22af0b7: mov    QWORD PTR [rsp],rsi
    0x22af0bb: test   rsi,rsi
    0x22af0be: je     22af108
    0x22af0c0: mov    rax,QWORD PTR [rbx+0x8]
    0x22af0c4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22af0c8: jae    22af0d8
    0x22af0ca: mov    rcx,QWORD PTR [rsp]
    0x22af0ce: mov    QWORD PTR [rax],rcx
    0x22af0d1: add    QWORD PTR [rbx+0x8],0x8
    0x22af0d6: jmp    22af0e3
    0x22af0d8: mov    rsi,rsp
    0x22af0db: mov    rdi,rbx
    0x22af0de: call   1f652e0 <void std::__1::vector<GameCore::Definition::BeliefClass*, std::__1::allocator<GameCore::Definition::BeliefClass*> >::__emplace_back_slow_path<GameCore::Definition::BeliefClass*&>(GameCore::Definition::BeliefClass*&)@plt>
    0x22af0e3: mov    rdi,QWORD PTR [rbx+0x18]
    0x22af0e7: mov    rsi,QWORD PTR [rbx+0x20]
    0x22af0eb: lea    rbx,[rbx+0x18]
    0x22af0ef: mov    r14,rsp
    0x22af0f2: mov    rdx,r14
    0x22af0f5: call   1f5dcd0 <std::__1::__wrap_iter<GameCore::Definition::BeliefClass**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::BeliefClass**>, GameCore::Definition::BeliefClass*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass>::push_back(GameCore::Definition::BeliefClass*)::{lambda(GameCore::Definition::BeliefClass const*, GameCore::Definition::BeliefClass const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::BeliefClass**>, std::__1::__wrap_iter<GameCore::Definition::BeliefClass**>, GameCore::Definition::BeliefClass* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass>::push_back(GameCore::Definition::BeliefClass*)::{lambda(GameCore::Definition::BeliefClass const*, GameCore::Definition::BeliefClass const*)#1})@plt>
    0x22af0fa: mov    rdi,rbx
    0x22af0fd: mov    rsi,rax
    0x22af100: mov    rdx,r14
    0x22af103: call   1e01610 <std::__1::__wrap_iter<GameCore::Definition::BeliefClass**> std::__1::vector<GameCore::Definition::BeliefClass*, std::__1::allocator<GameCore::Definition::BeliefClass*> >::emplace<GameCore::Definition::BeliefClass*&>(std::__1::__wrap_iter<GameCore::Definition::BeliefClass* const*>, GameCore::Definition::BeliefClass*&)@plt>
    0x22af108: add    rsp,0x8
    0x22af10c: pop    rbx
    0x22af10d: pop    r14
    0x22af10f: ret
    */
    throw "TODO: reconstruct 0x22af0b0";
}
// XP2 pending 0x231aeb0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass>::begin() {
    /* XP2 assembly
    0x231aeb0: mov    rax,QWORD PTR [rdi]
    0x231aeb3: ret
    */
    throw "TODO: reconstruct 0x231aeb0";
}
// XP2 pending 0x231aec0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass>::end() {
    /* XP2 assembly
    0x231aec0: mov    rax,QWORD PTR [rdi+0x8]
    0x231aec4: ret
    */
    throw "TODO: reconstruct 0x231aec0";
}
// XP2 pending 0x2a17d50
const GameCore::Definition::BeliefClass * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass>::At(uint32_t index) const {
    /* XP2 assembly
    0x2a17d50: mov    eax,esi
    0x2a17d52: mov    rcx,QWORD PTR [rdi+0x8]
    0x2a17d56: sub    rcx,QWORD PTR [rdi]
    0x2a17d59: sar    rcx,0x3
    0x2a17d5d: cmp    rcx,rax
    0x2a17d60: jbe    2a17d6a
    0x2a17d62: mov    rcx,QWORD PTR [rdi]
    0x2a17d65: mov    rax,QWORD PTR [rcx+rax*8]
    0x2a17d69: ret
    0x2a17d6a: xor    eax,eax
    0x2a17d6c: ret
    */
    throw "TODO: reconstruct 0x2a17d50";
}
// XP2 pending 0x2284090
const GameCore::Definition::BeliefClass * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2284090: push   rbp
    0x2284091: push   r15
    0x2284093: push   r14
    0x2284095: push   rbx
    0x2284096: push   rax
    0x2284097: mov    r15d,esi
    0x228409a: mov    rbx,QWORD PTR [rdi]
    0x228409d: mov    rbp,QWORD PTR [rdi+0x8]
    0x22840a1: xor    r14d,r14d
    0x22840a4: cmp    rbx,rbp
    0x22840a7: je     22840cb
    0x22840a9: nop    DWORD PTR [rax+0x0]
    0x22840b0: mov    rdi,QWORD PTR [rbx]
    0x22840b3: call   1f93070 <GameCore::Definition::BeliefClass::GetDatabaseRowId() const@plt>
    0x22840b8: cmp    eax,r15d
    0x22840bb: je     22840c8
    0x22840bd: add    rbx,0x8
    0x22840c1: cmp    rbp,rbx
    0x22840c4: jne    22840b0
    0x22840c6: jmp    22840cb
    0x22840c8: mov    r14,QWORD PTR [rbx]
    0x22840cb: mov    rax,r14
    0x22840ce: add    rsp,0x8
    0x22840d2: pop    rbx
    0x22840d3: pop    r14
    0x22840d5: pop    r15
    0x22840d7: pop    rbp
    0x22840d8: ret
    */
    throw "TODO: reconstruct 0x2284090";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName>
// XP2 pending 0x22465a0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22465a0: xorps  xmm0,xmm0
    0x22465a3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x22465a7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x22465ab: movups XMMWORD PTR [rdi],xmm0
    0x22465ae: ret
    */
    throw "TODO: reconstruct 0x22465a0";
}
// XP2 pending 0x2249cd0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2249cd0: push   rbx
    0x2249cd1: mov    rbx,rdi
    0x2249cd4: call   1f35750 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName>::clear()@plt>
    0x2249cd9: lea    rdi,[rbx+0x18]
    0x2249cdd: call   1e3cdd0 <std::__1::__vector_base<GameCore::Definition::BoostName*, std::__1::allocator<GameCore::Definition::BoostName*> >::~__vector_base()@plt>
    0x2249ce2: mov    rdi,rbx
    0x2249ce5: pop    rbx
    0x2249ce6: jmp    1e3cdd0 <std::__1::__vector_base<GameCore::Definition::BoostName*, std::__1::allocator<GameCore::Definition::BoostName*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2249cd0";
}
// XP2 pending 0x229e6f0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName>::clear() {
    /* XP2 assembly
    0x229e6f0: push   r15
    0x229e6f2: push   r14
    0x229e6f4: push   rbx
    0x229e6f5: mov    r14,rdi
    0x229e6f8: mov    rbx,QWORD PTR [r14]
    0x229e6fb: mov    r15,QWORD PTR [r14+0x8]
    0x229e6ff: cmp    rbx,r15
    0x229e702: je     229e727
    0x229e704: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229e710: mov    rdi,QWORD PTR [rbx]
    0x229e713: test   rdi,rdi
    0x229e716: je     229e71e
    0x229e718: mov    rax,QWORD PTR [rdi]
    0x229e71b: call   QWORD PTR [rax+0x8]
    0x229e71e: add    rbx,0x8
    0x229e722: cmp    r15,rbx
    0x229e725: jne    229e710
    0x229e727: mov    rax,QWORD PTR [r14]
    0x229e72a: mov    rcx,QWORD PTR [r14+0x18]
    0x229e72e: mov    QWORD PTR [r14+0x8],rax
    0x229e732: mov    QWORD PTR [r14+0x20],rcx
    0x229e736: pop    rbx
    0x229e737: pop    r14
    0x229e739: pop    r15
    0x229e73b: ret
    */
    throw "TODO: reconstruct 0x229e6f0";
}
// XP2 pending 0x22b0190
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22b0190: push   r14
    0x22b0192: push   rbx
    0x22b0193: push   rax
    0x22b0194: mov    rbx,rdi
    0x22b0197: mov    r14d,esi
    0x22b019a: mov    rsi,r14
    0x22b019d: call   1e2d7d0 <std::__1::vector<GameCore::Definition::BoostName*, std::__1::allocator<GameCore::Definition::BoostName*> >::reserve(unsigned long)@plt>
    0x22b01a2: add    rbx,0x18
    0x22b01a6: mov    rdi,rbx
    0x22b01a9: mov    rsi,r14
    0x22b01ac: add    rsp,0x8
    0x22b01b0: pop    rbx
    0x22b01b1: pop    r14
    0x22b01b3: jmp    1e2d7d0 <std::__1::vector<GameCore::Definition::BoostName*, std::__1::allocator<GameCore::Definition::BoostName*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22b0190";
}
// XP2 pending 0x22b01d0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName>::push_back(GameCore::Definition::BoostName * value) {
    /* XP2 assembly
    0x22b01d0: push   r14
    0x22b01d2: push   rbx
    0x22b01d3: push   rax
    0x22b01d4: mov    rbx,rdi
    0x22b01d7: mov    QWORD PTR [rsp],rsi
    0x22b01db: test   rsi,rsi
    0x22b01de: je     22b0228
    0x22b01e0: mov    rax,QWORD PTR [rbx+0x8]
    0x22b01e4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22b01e8: jae    22b01f8
    0x22b01ea: mov    rcx,QWORD PTR [rsp]
    0x22b01ee: mov    QWORD PTR [rax],rcx
    0x22b01f1: add    QWORD PTR [rbx+0x8],0x8
    0x22b01f6: jmp    22b0203
    0x22b01f8: mov    rsi,rsp
    0x22b01fb: mov    rdi,rbx
    0x22b01fe: call   1f840c0 <void std::__1::vector<GameCore::Definition::BoostName*, std::__1::allocator<GameCore::Definition::BoostName*> >::__emplace_back_slow_path<GameCore::Definition::BoostName*&>(GameCore::Definition::BoostName*&)@plt>
    0x22b0203: mov    rdi,QWORD PTR [rbx+0x18]
    0x22b0207: mov    rsi,QWORD PTR [rbx+0x20]
    0x22b020b: lea    rbx,[rbx+0x18]
    0x22b020f: mov    r14,rsp
    0x22b0212: mov    rdx,r14
    0x22b0215: call   1eecd60 <std::__1::__wrap_iter<GameCore::Definition::BoostName**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::BoostName**>, GameCore::Definition::BoostName*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName>::push_back(GameCore::Definition::BoostName*)::{lambda(GameCore::Definition::BoostName const*, GameCore::Definition::BoostName const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::BoostName**>, std::__1::__wrap_iter<GameCore::Definition::BoostName**>, GameCore::Definition::BoostName* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName>::push_back(GameCore::Definition::BoostName*)::{lambda(GameCore::Definition::BoostName const*, GameCore::Definition::BoostName const*)#1})@plt>
    0x22b021a: mov    rdi,rbx
    0x22b021d: mov    rsi,rax
    0x22b0220: mov    rdx,r14
    0x22b0223: call   1f89330 <std::__1::__wrap_iter<GameCore::Definition::BoostName**> std::__1::vector<GameCore::Definition::BoostName*, std::__1::allocator<GameCore::Definition::BoostName*> >::emplace<GameCore::Definition::BoostName*&>(std::__1::__wrap_iter<GameCore::Definition::BoostName* const*>, GameCore::Definition::BoostName*&)@plt>
    0x22b0228: add    rsp,0x8
    0x22b022c: pop    rbx
    0x22b022d: pop    r14
    0x22b022f: ret
    */
    throw "TODO: reconstruct 0x22b01d0";
}
// XP2 pending 0x231af40
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName>::begin() {
    /* XP2 assembly
    0x231af40: mov    rax,QWORD PTR [rdi]
    0x231af43: ret
    */
    throw "TODO: reconstruct 0x231af40";
}
// XP2 pending 0x231af50
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName>::end() {
    /* XP2 assembly
    0x231af50: mov    rax,QWORD PTR [rdi+0x8]
    0x231af54: ret
    */
    throw "TODO: reconstruct 0x231af50";
}
// XP2 pending 0x22842d0
const GameCore::Definition::BoostName * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x22842d0: push   rbp
    0x22842d1: push   r15
    0x22842d3: push   r14
    0x22842d5: push   rbx
    0x22842d6: push   rax
    0x22842d7: mov    r15d,esi
    0x22842da: mov    rbx,QWORD PTR [rdi]
    0x22842dd: mov    rbp,QWORD PTR [rdi+0x8]
    0x22842e1: xor    r14d,r14d
    0x22842e4: cmp    rbx,rbp
    0x22842e7: je     228430b
    0x22842e9: nop    DWORD PTR [rax+0x0]
    0x22842f0: mov    rdi,QWORD PTR [rbx]
    0x22842f3: call   1e76440 <GameCore::Definition::BoostName::GetDatabaseRowId() const@plt>
    0x22842f8: cmp    eax,r15d
    0x22842fb: je     2284308
    0x22842fd: add    rbx,0x8
    0x2284301: cmp    rbp,rbx
    0x2284304: jne    22842f0
    0x2284306: jmp    228430b
    0x2284308: mov    r14,QWORD PTR [rbx]
    0x228430b: mov    rax,r14
    0x228430e: add    rsp,0x8
    0x2284312: pop    rbx
    0x2284313: pop    r14
    0x2284315: pop    r15
    0x2284317: pop    rbp
    0x2284318: ret
    */
    throw "TODO: reconstruct 0x22842d0";
}
// XP2 pending 0x2113640
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName>::size() const {
    /* XP2 assembly
    0x2113640: mov    rax,QWORD PTR [rdi+0x8]
    0x2113644: sub    rax,QWORD PTR [rdi]
    0x2113647: shr    rax,0x3
    0x211364b: ret
    */
    throw "TODO: reconstruct 0x2113640";
}
// XP2 pending 0x2113630
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName>::GetCount() const {
    /* XP2 assembly
    0x2113630: jmp    1ea5d40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName>::size() const@plt>
    */
    throw "TODO: reconstruct 0x2113630";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition>
// XP2 pending 0x2246670
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246670: xorps  xmm0,xmm0
    0x2246673: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246677: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224667b: movups XMMWORD PTR [rdi],xmm0
    0x224667e: ret
    */
    throw "TODO: reconstruct 0x2246670";
}
// XP2 pending 0x2249b30
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2249b30: push   rbx
    0x2249b31: mov    rbx,rdi
    0x2249b34: call   1e1f520 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition>::clear()@plt>
    0x2249b39: lea    rdi,[rbx+0x18]
    0x2249b3d: call   1f4de60 <std::__1::__vector_base<GameCore::Definition::BuildingCondition*, std::__1::allocator<GameCore::Definition::BuildingCondition*> >::~__vector_base()@plt>
    0x2249b42: mov    rdi,rbx
    0x2249b45: pop    rbx
    0x2249b46: jmp    1f4de60 <std::__1::__vector_base<GameCore::Definition::BuildingCondition*, std::__1::allocator<GameCore::Definition::BuildingCondition*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2249b30";
}
// XP2 pending 0x229eca0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition>::clear() {
    /* XP2 assembly
    0x229eca0: push   r15
    0x229eca2: push   r14
    0x229eca4: push   rbx
    0x229eca5: mov    r14,rdi
    0x229eca8: mov    rbx,QWORD PTR [r14]
    0x229ecab: mov    r15,QWORD PTR [r14+0x8]
    0x229ecaf: cmp    rbx,r15
    0x229ecb2: je     229ecd7
    0x229ecb4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229ecc0: mov    rdi,QWORD PTR [rbx]
    0x229ecc3: test   rdi,rdi
    0x229ecc6: je     229ecce
    0x229ecc8: mov    rax,QWORD PTR [rdi]
    0x229eccb: call   QWORD PTR [rax+0x8]
    0x229ecce: add    rbx,0x8
    0x229ecd2: cmp    r15,rbx
    0x229ecd5: jne    229ecc0
    0x229ecd7: mov    rax,QWORD PTR [r14]
    0x229ecda: mov    rcx,QWORD PTR [r14+0x18]
    0x229ecde: mov    QWORD PTR [r14+0x8],rax
    0x229ece2: mov    QWORD PTR [r14+0x20],rcx
    0x229ece6: pop    rbx
    0x229ece7: pop    r14
    0x229ece9: pop    r15
    0x229eceb: ret
    */
    throw "TODO: reconstruct 0x229eca0";
}
// XP2 pending 0x22b3d10
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22b3d10: push   r14
    0x22b3d12: push   rbx
    0x22b3d13: push   rax
    0x22b3d14: mov    rbx,rdi
    0x22b3d17: mov    r14d,esi
    0x22b3d1a: mov    rsi,r14
    0x22b3d1d: call   1f82530 <std::__1::vector<GameCore::Definition::BuildingCondition*, std::__1::allocator<GameCore::Definition::BuildingCondition*> >::reserve(unsigned long)@plt>
    0x22b3d22: add    rbx,0x18
    0x22b3d26: mov    rdi,rbx
    0x22b3d29: mov    rsi,r14
    0x22b3d2c: add    rsp,0x8
    0x22b3d30: pop    rbx
    0x22b3d31: pop    r14
    0x22b3d33: jmp    1f82530 <std::__1::vector<GameCore::Definition::BuildingCondition*, std::__1::allocator<GameCore::Definition::BuildingCondition*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22b3d10";
}
// XP2 pending 0x22b3d60
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition>::push_back(GameCore::Definition::BuildingCondition * value) {
    /* XP2 assembly
    0x22b3d60: push   r14
    0x22b3d62: push   rbx
    0x22b3d63: push   rax
    0x22b3d64: mov    rbx,rdi
    0x22b3d67: mov    QWORD PTR [rsp],rsi
    0x22b3d6b: test   rsi,rsi
    0x22b3d6e: je     22b3db8
    0x22b3d70: mov    rax,QWORD PTR [rbx+0x8]
    0x22b3d74: cmp    rax,QWORD PTR [rbx+0x10]
    0x22b3d78: jae    22b3d88
    0x22b3d7a: mov    rcx,QWORD PTR [rsp]
    0x22b3d7e: mov    QWORD PTR [rax],rcx
    0x22b3d81: add    QWORD PTR [rbx+0x8],0x8
    0x22b3d86: jmp    22b3d93
    0x22b3d88: mov    rsi,rsp
    0x22b3d8b: mov    rdi,rbx
    0x22b3d8e: call   1f4b560 <void std::__1::vector<GameCore::Definition::BuildingCondition*, std::__1::allocator<GameCore::Definition::BuildingCondition*> >::__emplace_back_slow_path<GameCore::Definition::BuildingCondition*&>(GameCore::Definition::BuildingCondition*&)@plt>
    0x22b3d93: mov    rdi,QWORD PTR [rbx+0x18]
    0x22b3d97: mov    rsi,QWORD PTR [rbx+0x20]
    0x22b3d9b: lea    rbx,[rbx+0x18]
    0x22b3d9f: mov    r14,rsp
    0x22b3da2: mov    rdx,r14
    0x22b3da5: call   1f97100 <std::__1::__wrap_iter<GameCore::Definition::BuildingCondition**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::BuildingCondition**>, GameCore::Definition::BuildingCondition*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition>::push_back(GameCore::Definition::BuildingCondition*)::{lambda(GameCore::Definition::BuildingCondition const*, GameCore::Definition::BuildingCondition const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::BuildingCondition**>, std::__1::__wrap_iter<GameCore::Definition::BuildingCondition**>, GameCore::Definition::BuildingCondition* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition>::push_back(GameCore::Definition::BuildingCondition*)::{lambda(GameCore::Definition::BuildingCondition const*, GameCore::Definition::BuildingCondition const*)#1})@plt>
    0x22b3daa: mov    rdi,rbx
    0x22b3dad: mov    rsi,rax
    0x22b3db0: mov    rdx,r14
    0x22b3db3: call   1e0cd00 <std::__1::__wrap_iter<GameCore::Definition::BuildingCondition**> std::__1::vector<GameCore::Definition::BuildingCondition*, std::__1::allocator<GameCore::Definition::BuildingCondition*> >::emplace<GameCore::Definition::BuildingCondition*&>(std::__1::__wrap_iter<GameCore::Definition::BuildingCondition* const*>, GameCore::Definition::BuildingCondition*&)@plt>
    0x22b3db8: add    rsp,0x8
    0x22b3dbc: pop    rbx
    0x22b3dbd: pop    r14
    0x22b3dbf: ret
    */
    throw "TODO: reconstruct 0x22b3d60";
}
// XP2 pending 0x2287420
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition>::begin() {
    /* XP2 assembly
    0x2287420: mov    rax,QWORD PTR [rdi]
    0x2287423: ret
    */
    throw "TODO: reconstruct 0x2287420";
}
// XP2 pending 0x2a5d220
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition>::begin() const {
    /* XP2 assembly
    0x2a5d220: mov    rax,QWORD PTR [rdi]
    0x2a5d223: ret
    */
    throw "TODO: reconstruct 0x2a5d220";
}
// XP2 pending 0x2287430
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition>::end() {
    /* XP2 assembly
    0x2287430: mov    rax,QWORD PTR [rdi+0x8]
    0x2287434: ret
    */
    throw "TODO: reconstruct 0x2287430";
}
// XP2 pending 0x2a5d230
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition>::end() const {
    /* XP2 assembly
    0x2a5d230: mov    rax,QWORD PTR [rdi+0x8]
    0x2a5d234: ret
    */
    throw "TODO: reconstruct 0x2a5d230";
}
// XP2 pending 0x22b3d50
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition>::size() const {
    /* XP2 assembly
    0x22b3d50: mov    rax,QWORD PTR [rdi+0x8]
    0x22b3d54: sub    rax,QWORD PTR [rdi]
    0x22b3d57: shr    rax,0x3
    0x22b3d5b: ret
    */
    throw "TODO: reconstruct 0x22b3d50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_TourismBomb_XP2>
// XP2 pending 0x2246610
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_TourismBomb_XP2>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246610: xorps  xmm0,xmm0
    0x2246613: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246617: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224661b: movups XMMWORD PTR [rdi],xmm0
    0x224661e: ret
    */
    throw "TODO: reconstruct 0x2246610";
}
// XP2 pending 0x2249bf0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_TourismBomb_XP2>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2249bf0: push   rbx
    0x2249bf1: mov    rbx,rdi
    0x2249bf4: call   1e20040 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_TourismBomb_XP2>::clear()@plt>
    0x2249bf9: lea    rdi,[rbx+0x18]
    0x2249bfd: call   1fb7350 <std::__1::__vector_base<GameCore::Definition::Building_TourismBomb_XP2*, std::__1::allocator<GameCore::Definition::Building_TourismBomb_XP2*> >::~__vector_base()@plt>
    0x2249c02: mov    rdi,rbx
    0x2249c05: pop    rbx
    0x2249c06: jmp    1fb7350 <std::__1::__vector_base<GameCore::Definition::Building_TourismBomb_XP2*, std::__1::allocator<GameCore::Definition::Building_TourismBomb_XP2*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2249bf0";
}
// XP2 pending 0x229ea00
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_TourismBomb_XP2>::clear() {
    /* XP2 assembly
    0x229ea00: push   r15
    0x229ea02: push   r14
    0x229ea04: push   rbx
    0x229ea05: mov    r14,rdi
    0x229ea08: mov    rbx,QWORD PTR [r14]
    0x229ea0b: mov    r15,QWORD PTR [r14+0x8]
    0x229ea0f: cmp    rbx,r15
    0x229ea12: je     229ea37
    0x229ea14: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229ea20: mov    rdi,QWORD PTR [rbx]
    0x229ea23: test   rdi,rdi
    0x229ea26: je     229ea2e
    0x229ea28: mov    rax,QWORD PTR [rdi]
    0x229ea2b: call   QWORD PTR [rax+0x8]
    0x229ea2e: add    rbx,0x8
    0x229ea32: cmp    r15,rbx
    0x229ea35: jne    229ea20
    0x229ea37: mov    rax,QWORD PTR [r14]
    0x229ea3a: mov    rcx,QWORD PTR [r14+0x18]
    0x229ea3e: mov    QWORD PTR [r14+0x8],rax
    0x229ea42: mov    QWORD PTR [r14+0x20],rcx
    0x229ea46: pop    rbx
    0x229ea47: pop    r14
    0x229ea49: pop    r15
    0x229ea4b: ret
    */
    throw "TODO: reconstruct 0x229ea00";
}
// XP2 pending 0x22b20c0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_TourismBomb_XP2>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22b20c0: push   r14
    0x22b20c2: push   rbx
    0x22b20c3: push   rax
    0x22b20c4: mov    rbx,rdi
    0x22b20c7: mov    r14d,esi
    0x22b20ca: mov    rsi,r14
    0x22b20cd: call   1f65210 <std::__1::vector<GameCore::Definition::Building_TourismBomb_XP2*, std::__1::allocator<GameCore::Definition::Building_TourismBomb_XP2*> >::reserve(unsigned long)@plt>
    0x22b20d2: add    rbx,0x18
    0x22b20d6: mov    rdi,rbx
    0x22b20d9: mov    rsi,r14
    0x22b20dc: add    rsp,0x8
    0x22b20e0: pop    rbx
    0x22b20e1: pop    r14
    0x22b20e3: jmp    1f65210 <std::__1::vector<GameCore::Definition::Building_TourismBomb_XP2*, std::__1::allocator<GameCore::Definition::Building_TourismBomb_XP2*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22b20c0";
}
// XP2 pending 0x22b2110
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_TourismBomb_XP2>::push_back(GameCore::Definition::Building_TourismBomb_XP2 * value) {
    /* XP2 assembly
    0x22b2110: push   r14
    0x22b2112: push   rbx
    0x22b2113: push   rax
    0x22b2114: mov    rbx,rdi
    0x22b2117: mov    QWORD PTR [rsp],rsi
    0x22b211b: test   rsi,rsi
    0x22b211e: je     22b2168
    0x22b2120: mov    rax,QWORD PTR [rbx+0x8]
    0x22b2124: cmp    rax,QWORD PTR [rbx+0x10]
    0x22b2128: jae    22b2138
    0x22b212a: mov    rcx,QWORD PTR [rsp]
    0x22b212e: mov    QWORD PTR [rax],rcx
    0x22b2131: add    QWORD PTR [rbx+0x8],0x8
    0x22b2136: jmp    22b2143
    0x22b2138: mov    rsi,rsp
    0x22b213b: mov    rdi,rbx
    0x22b213e: call   1e9cde0 <void std::__1::vector<GameCore::Definition::Building_TourismBomb_XP2*, std::__1::allocator<GameCore::Definition::Building_TourismBomb_XP2*> >::__emplace_back_slow_path<GameCore::Definition::Building_TourismBomb_XP2*&>(GameCore::Definition::Building_TourismBomb_XP2*&)@plt>
    0x22b2143: mov    rdi,QWORD PTR [rbx+0x18]
    0x22b2147: mov    rsi,QWORD PTR [rbx+0x20]
    0x22b214b: lea    rbx,[rbx+0x18]
    0x22b214f: mov    r14,rsp
    0x22b2152: mov    rdx,r14
    0x22b2155: call   1e2d010 <std::__1::__wrap_iter<GameCore::Definition::Building_TourismBomb_XP2**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Building_TourismBomb_XP2**>, GameCore::Definition::Building_TourismBomb_XP2*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_TourismBomb_XP2>::push_back(GameCore::Definition::Building_TourismBomb_XP2*)::{lambda(GameCore::Definition::Building_TourismBomb_XP2 const*, GameCore::Definition::Building_TourismBomb_XP2 const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Building_TourismBomb_XP2**>, std::__1::__wrap_iter<GameCore::Definition::Building_TourismBomb_XP2**>, GameCore::Definition::Building_TourismBomb_XP2* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_TourismBomb_XP2>::push_back(GameCore::Definition::Building_TourismBomb_XP2*)::{lambda(GameCore::Definition::Building_TourismBomb_XP2 const*, GameCore::Definition::Building_TourismBomb_XP2 const*)#1})@plt>
    0x22b215a: mov    rdi,rbx
    0x22b215d: mov    rsi,rax
    0x22b2160: mov    rdx,r14
    0x22b2163: call   1e934e0 <std::__1::__wrap_iter<GameCore::Definition::Building_TourismBomb_XP2**> std::__1::vector<GameCore::Definition::Building_TourismBomb_XP2*, std::__1::allocator<GameCore::Definition::Building_TourismBomb_XP2*> >::emplace<GameCore::Definition::Building_TourismBomb_XP2*&>(std::__1::__wrap_iter<GameCore::Definition::Building_TourismBomb_XP2* const*>, GameCore::Definition::Building_TourismBomb_XP2*&)@plt>
    0x22b2168: add    rsp,0x8
    0x22b216c: pop    rbx
    0x22b216d: pop    r14
    0x22b216f: ret
    */
    throw "TODO: reconstruct 0x22b2110";
}
// XP2 pending 0x2287af0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_TourismBomb_XP2>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_TourismBomb_XP2>::begin() {
    /* XP2 assembly
    0x2287af0: mov    rax,QWORD PTR [rdi]
    0x2287af3: ret
    */
    throw "TODO: reconstruct 0x2287af0";
}
// XP2 pending 0x2287b00
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_TourismBomb_XP2>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_TourismBomb_XP2>::end() {
    /* XP2 assembly
    0x2287b00: mov    rax,QWORD PTR [rdi+0x8]
    0x2287b04: ret
    */
    throw "TODO: reconstruct 0x2287b00";
}
// XP2 pending 0x22b2100
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_TourismBomb_XP2>::size() const {
    /* XP2 assembly
    0x22b2100: mov    rax,QWORD PTR [rdi+0x8]
    0x22b2104: sub    rax,QWORD PTR [rdi]
    0x22b2107: shr    rax,0x3
    0x22b210b: ret
    */
    throw "TODO: reconstruct 0x22b2100";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>
// XP2 pending 0x2246620
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246620: xorps  xmm0,xmm0
    0x2246623: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246627: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224662b: movups XMMWORD PTR [rdi],xmm0
    0x224662e: ret
    */
    throw "TODO: reconstruct 0x2246620";
}
// XP2 pending 0x2249bd0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2249bd0: push   rbx
    0x2249bd1: mov    rbx,rdi
    0x2249bd4: call   1f86f60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>::clear()@plt>
    0x2249bd9: lea    rdi,[rbx+0x18]
    0x2249bdd: call   1faba00 <std::__1::__vector_base<GameCore::Definition::Building_XP2*, std::__1::allocator<GameCore::Definition::Building_XP2*> >::~__vector_base()@plt>
    0x2249be2: mov    rdi,rbx
    0x2249be5: pop    rbx
    0x2249be6: jmp    1faba00 <std::__1::__vector_base<GameCore::Definition::Building_XP2*, std::__1::allocator<GameCore::Definition::Building_XP2*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2249bd0";
}
// XP2 pending 0x229ea70
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>::clear() {
    /* XP2 assembly
    0x229ea70: push   r15
    0x229ea72: push   r14
    0x229ea74: push   rbx
    0x229ea75: mov    r14,rdi
    0x229ea78: mov    rbx,QWORD PTR [r14]
    0x229ea7b: mov    r15,QWORD PTR [r14+0x8]
    0x229ea7f: cmp    rbx,r15
    0x229ea82: je     229eaa7
    0x229ea84: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229ea90: mov    rdi,QWORD PTR [rbx]
    0x229ea93: test   rdi,rdi
    0x229ea96: je     229ea9e
    0x229ea98: mov    rax,QWORD PTR [rdi]
    0x229ea9b: call   QWORD PTR [rax+0x8]
    0x229ea9e: add    rbx,0x8
    0x229eaa2: cmp    r15,rbx
    0x229eaa5: jne    229ea90
    0x229eaa7: mov    rax,QWORD PTR [r14]
    0x229eaaa: mov    rcx,QWORD PTR [r14+0x18]
    0x229eaae: mov    QWORD PTR [r14+0x8],rax
    0x229eab2: mov    QWORD PTR [r14+0x20],rcx
    0x229eab6: pop    rbx
    0x229eab7: pop    r14
    0x229eab9: pop    r15
    0x229eabb: ret
    */
    throw "TODO: reconstruct 0x229ea70";
}
// XP2 pending 0x22b28f0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22b28f0: push   r14
    0x22b28f2: push   rbx
    0x22b28f3: push   rax
    0x22b28f4: mov    rbx,rdi
    0x22b28f7: mov    r14d,esi
    0x22b28fa: mov    rsi,r14
    0x22b28fd: call   1fa1ef0 <std::__1::vector<GameCore::Definition::Building_XP2*, std::__1::allocator<GameCore::Definition::Building_XP2*> >::reserve(unsigned long)@plt>
    0x22b2902: add    rbx,0x18
    0x22b2906: mov    rdi,rbx
    0x22b2909: mov    rsi,r14
    0x22b290c: add    rsp,0x8
    0x22b2910: pop    rbx
    0x22b2911: pop    r14
    0x22b2913: jmp    1fa1ef0 <std::__1::vector<GameCore::Definition::Building_XP2*, std::__1::allocator<GameCore::Definition::Building_XP2*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22b28f0";
}
// XP2 pending 0x22b2940
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>::push_back(GameCore::Definition::Building_XP2 * value) {
    /* XP2 assembly
    0x22b2940: push   r14
    0x22b2942: push   rbx
    0x22b2943: push   rax
    0x22b2944: mov    rbx,rdi
    0x22b2947: mov    QWORD PTR [rsp],rsi
    0x22b294b: test   rsi,rsi
    0x22b294e: je     22b2998
    0x22b2950: mov    rax,QWORD PTR [rbx+0x8]
    0x22b2954: cmp    rax,QWORD PTR [rbx+0x10]
    0x22b2958: jae    22b2968
    0x22b295a: mov    rcx,QWORD PTR [rsp]
    0x22b295e: mov    QWORD PTR [rax],rcx
    0x22b2961: add    QWORD PTR [rbx+0x8],0x8
    0x22b2966: jmp    22b2973
    0x22b2968: mov    rsi,rsp
    0x22b296b: mov    rdi,rbx
    0x22b296e: call   1ebdd70 <void std::__1::vector<GameCore::Definition::Building_XP2*, std::__1::allocator<GameCore::Definition::Building_XP2*> >::__emplace_back_slow_path<GameCore::Definition::Building_XP2*&>(GameCore::Definition::Building_XP2*&)@plt>
    0x22b2973: mov    rdi,QWORD PTR [rbx+0x18]
    0x22b2977: mov    rsi,QWORD PTR [rbx+0x20]
    0x22b297b: lea    rbx,[rbx+0x18]
    0x22b297f: mov    r14,rsp
    0x22b2982: mov    rdx,r14
    0x22b2985: call   1e589c0 <std::__1::__wrap_iter<GameCore::Definition::Building_XP2**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Building_XP2**>, GameCore::Definition::Building_XP2*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>::push_back(GameCore::Definition::Building_XP2*)::{lambda(GameCore::Definition::Building_XP2 const*, GameCore::Definition::Building_XP2 const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Building_XP2**>, std::__1::__wrap_iter<GameCore::Definition::Building_XP2**>, GameCore::Definition::Building_XP2* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>::push_back(GameCore::Definition::Building_XP2*)::{lambda(GameCore::Definition::Building_XP2 const*, GameCore::Definition::Building_XP2 const*)#1})@plt>
    0x22b298a: mov    rdi,rbx
    0x22b298d: mov    rsi,rax
    0x22b2990: mov    rdx,r14
    0x22b2993: call   1e60ff0 <std::__1::__wrap_iter<GameCore::Definition::Building_XP2**> std::__1::vector<GameCore::Definition::Building_XP2*, std::__1::allocator<GameCore::Definition::Building_XP2*> >::emplace<GameCore::Definition::Building_XP2*&>(std::__1::__wrap_iter<GameCore::Definition::Building_XP2* const*>, GameCore::Definition::Building_XP2*&)@plt>
    0x22b2998: add    rsp,0x8
    0x22b299c: pop    rbx
    0x22b299d: pop    r14
    0x22b299f: ret
    */
    throw "TODO: reconstruct 0x22b2940";
}
// XP2 pending 0x2287b50
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>::begin() {
    /* XP2 assembly
    0x2287b50: mov    rax,QWORD PTR [rdi]
    0x2287b53: ret
    */
    throw "TODO: reconstruct 0x2287b50";
}
// XP2 pending 0x20a1290
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>::begin() const {
    /* XP2 assembly
    0x20a1290: mov    rax,QWORD PTR [rdi]
    0x20a1293: ret
    */
    throw "TODO: reconstruct 0x20a1290";
}
// XP2 pending 0x2287b60
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>::end() {
    /* XP2 assembly
    0x2287b60: mov    rax,QWORD PTR [rdi+0x8]
    0x2287b64: ret
    */
    throw "TODO: reconstruct 0x2287b60";
}
// XP2 pending 0x20a12a0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>::end() const {
    /* XP2 assembly
    0x20a12a0: mov    rax,QWORD PTR [rdi+0x8]
    0x20a12a4: ret
    */
    throw "TODO: reconstruct 0x20a12a0";
}
// XP2 pending 0x22b2930
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>::size() const {
    /* XP2 assembly
    0x22b2930: mov    rax,QWORD PTR [rdi+0x8]
    0x22b2934: sub    rax,QWORD PTR [rdi]
    0x22b2937: shr    rax,0x3
    0x22b293b: ret
    */
    throw "TODO: reconstruct 0x22b2930";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Calendar>
// XP2 pending 0x22466a0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Calendar>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22466a0: xorps  xmm0,xmm0
    0x22466a3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x22466a7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x22466ab: movups XMMWORD PTR [rdi],xmm0
    0x22466ae: ret
    */
    throw "TODO: reconstruct 0x22466a0";
}
// XP2 pending 0x2249ad0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Calendar>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2249ad0: push   rbx
    0x2249ad1: mov    rbx,rdi
    0x2249ad4: call   1ea57c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Calendar>::clear()@plt>
    0x2249ad9: lea    rdi,[rbx+0x18]
    0x2249add: call   1e6a970 <std::__1::__vector_base<GameCore::Definition::Calendar*, std::__1::allocator<GameCore::Definition::Calendar*> >::~__vector_base()@plt>
    0x2249ae2: mov    rdi,rbx
    0x2249ae5: pop    rbx
    0x2249ae6: jmp    1e6a970 <std::__1::__vector_base<GameCore::Definition::Calendar*, std::__1::allocator<GameCore::Definition::Calendar*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2249ad0";
}
// XP2 pending 0x229edf0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Calendar>::clear() {
    /* XP2 assembly
    0x229edf0: push   r15
    0x229edf2: push   r14
    0x229edf4: push   rbx
    0x229edf5: mov    r14,rdi
    0x229edf8: mov    rbx,QWORD PTR [r14]
    0x229edfb: mov    r15,QWORD PTR [r14+0x8]
    0x229edff: cmp    rbx,r15
    0x229ee02: je     229ee27
    0x229ee04: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229ee10: mov    rdi,QWORD PTR [rbx]
    0x229ee13: test   rdi,rdi
    0x229ee16: je     229ee1e
    0x229ee18: mov    rax,QWORD PTR [rdi]
    0x229ee1b: call   QWORD PTR [rax+0x8]
    0x229ee1e: add    rbx,0x8
    0x229ee22: cmp    r15,rbx
    0x229ee25: jne    229ee10
    0x229ee27: mov    rax,QWORD PTR [r14]
    0x229ee2a: mov    rcx,QWORD PTR [r14+0x18]
    0x229ee2e: mov    QWORD PTR [r14+0x8],rax
    0x229ee32: mov    QWORD PTR [r14+0x20],rcx
    0x229ee36: pop    rbx
    0x229ee37: pop    r14
    0x229ee39: pop    r15
    0x229ee3b: ret
    */
    throw "TODO: reconstruct 0x229edf0";
}
// XP2 pending 0x22b4b40
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Calendar>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22b4b40: push   r14
    0x22b4b42: push   rbx
    0x22b4b43: push   rax
    0x22b4b44: mov    rbx,rdi
    0x22b4b47: mov    r14d,esi
    0x22b4b4a: mov    rsi,r14
    0x22b4b4d: call   1e12b10 <std::__1::vector<GameCore::Definition::Calendar*, std::__1::allocator<GameCore::Definition::Calendar*> >::reserve(unsigned long)@plt>
    0x22b4b52: add    rbx,0x18
    0x22b4b56: mov    rdi,rbx
    0x22b4b59: mov    rsi,r14
    0x22b4b5c: add    rsp,0x8
    0x22b4b60: pop    rbx
    0x22b4b61: pop    r14
    0x22b4b63: jmp    1e12b10 <std::__1::vector<GameCore::Definition::Calendar*, std::__1::allocator<GameCore::Definition::Calendar*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22b4b40";
}
// XP2 pending 0x22b4b90
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Calendar>::push_back(GameCore::Definition::Calendar * value) {
    /* XP2 assembly
    0x22b4b90: push   r14
    0x22b4b92: push   rbx
    0x22b4b93: push   rax
    0x22b4b94: mov    rbx,rdi
    0x22b4b97: mov    QWORD PTR [rsp],rsi
    0x22b4b9b: test   rsi,rsi
    0x22b4b9e: je     22b4be8
    0x22b4ba0: mov    rax,QWORD PTR [rbx+0x8]
    0x22b4ba4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22b4ba8: jae    22b4bb8
    0x22b4baa: mov    rcx,QWORD PTR [rsp]
    0x22b4bae: mov    QWORD PTR [rax],rcx
    0x22b4bb1: add    QWORD PTR [rbx+0x8],0x8
    0x22b4bb6: jmp    22b4bc3
    0x22b4bb8: mov    rsi,rsp
    0x22b4bbb: mov    rdi,rbx
    0x22b4bbe: call   1f8ed20 <void std::__1::vector<GameCore::Definition::Calendar*, std::__1::allocator<GameCore::Definition::Calendar*> >::__emplace_back_slow_path<GameCore::Definition::Calendar*&>(GameCore::Definition::Calendar*&)@plt>
    0x22b4bc3: mov    rdi,QWORD PTR [rbx+0x18]
    0x22b4bc7: mov    rsi,QWORD PTR [rbx+0x20]
    0x22b4bcb: lea    rbx,[rbx+0x18]
    0x22b4bcf: mov    r14,rsp
    0x22b4bd2: mov    rdx,r14
    0x22b4bd5: call   1f9a2f0 <std::__1::__wrap_iter<GameCore::Definition::Calendar**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Calendar**>, GameCore::Definition::Calendar*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Calendar>::push_back(GameCore::Definition::Calendar*)::{lambda(GameCore::Definition::Calendar const*, GameCore::Definition::Calendar const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Calendar**>, std::__1::__wrap_iter<GameCore::Definition::Calendar**>, GameCore::Definition::Calendar* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Calendar>::push_back(GameCore::Definition::Calendar*)::{lambda(GameCore::Definition::Calendar const*, GameCore::Definition::Calendar const*)#1})@plt>
    0x22b4bda: mov    rdi,rbx
    0x22b4bdd: mov    rsi,rax
    0x22b4be0: mov    rdx,r14
    0x22b4be3: call   1e086f0 <std::__1::__wrap_iter<GameCore::Definition::Calendar**> std::__1::vector<GameCore::Definition::Calendar*, std::__1::allocator<GameCore::Definition::Calendar*> >::emplace<GameCore::Definition::Calendar*&>(std::__1::__wrap_iter<GameCore::Definition::Calendar* const*>, GameCore::Definition::Calendar*&)@plt>
    0x22b4be8: add    rsp,0x8
    0x22b4bec: pop    rbx
    0x22b4bed: pop    r14
    0x22b4bef: ret
    */
    throw "TODO: reconstruct 0x22b4b90";
}
// XP2 pending 0x231b180
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Calendar>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Calendar>::begin() {
    /* XP2 assembly
    0x231b180: mov    rax,QWORD PTR [rdi]
    0x231b183: ret
    */
    throw "TODO: reconstruct 0x231b180";
}
// XP2 pending 0x231b190
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Calendar>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Calendar>::end() {
    /* XP2 assembly
    0x231b190: mov    rax,QWORD PTR [rdi+0x8]
    0x231b194: ret
    */
    throw "TODO: reconstruct 0x231b190";
}
// XP2 pending 0x22b4b80
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Calendar>::size() const {
    /* XP2 assembly
    0x22b4b80: mov    rax,QWORD PTR [rdi+0x8]
    0x22b4b84: sub    rax,QWORD PTR [rdi]
    0x22b4b87: shr    rax,0x3
    0x22b4b8b: ret
    */
    throw "TODO: reconstruct 0x22b4b80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent>
// XP2 pending 0x22466b0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22466b0: xorps  xmm0,xmm0
    0x22466b3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x22466b7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x22466bb: movups XMMWORD PTR [rdi],xmm0
    0x22466be: ret
    */
    throw "TODO: reconstruct 0x22466b0";
}
// XP2 pending 0x2249ab0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2249ab0: push   rbx
    0x2249ab1: mov    rbx,rdi
    0x2249ab4: call   1f458c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent>::clear()@plt>
    0x2249ab9: lea    rdi,[rbx+0x18]
    0x2249abd: call   1edb1b0 <std::__1::__vector_base<GameCore::Definition::CityEvent*, std::__1::allocator<GameCore::Definition::CityEvent*> >::~__vector_base()@plt>
    0x2249ac2: mov    rdi,rbx
    0x2249ac5: pop    rbx
    0x2249ac6: jmp    1edb1b0 <std::__1::__vector_base<GameCore::Definition::CityEvent*, std::__1::allocator<GameCore::Definition::CityEvent*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2249ab0";
}
// XP2 pending 0x229ee60
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent>::clear() {
    /* XP2 assembly
    0x229ee60: push   r15
    0x229ee62: push   r14
    0x229ee64: push   rbx
    0x229ee65: mov    r14,rdi
    0x229ee68: mov    rbx,QWORD PTR [r14]
    0x229ee6b: mov    r15,QWORD PTR [r14+0x8]
    0x229ee6f: cmp    rbx,r15
    0x229ee72: je     229ee97
    0x229ee74: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229ee80: mov    rdi,QWORD PTR [rbx]
    0x229ee83: test   rdi,rdi
    0x229ee86: je     229ee8e
    0x229ee88: mov    rax,QWORD PTR [rdi]
    0x229ee8b: call   QWORD PTR [rax+0x8]
    0x229ee8e: add    rbx,0x8
    0x229ee92: cmp    r15,rbx
    0x229ee95: jne    229ee80
    0x229ee97: mov    rax,QWORD PTR [r14]
    0x229ee9a: mov    rcx,QWORD PTR [r14+0x18]
    0x229ee9e: mov    QWORD PTR [r14+0x8],rax
    0x229eea2: mov    QWORD PTR [r14+0x20],rcx
    0x229eea6: pop    rbx
    0x229eea7: pop    r14
    0x229eea9: pop    r15
    0x229eeab: ret
    */
    throw "TODO: reconstruct 0x229ee60";
}
// XP2 pending 0x22b5370
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22b5370: push   r14
    0x22b5372: push   rbx
    0x22b5373: push   rax
    0x22b5374: mov    rbx,rdi
    0x22b5377: mov    r14d,esi
    0x22b537a: mov    rsi,r14
    0x22b537d: call   1f43550 <std::__1::vector<GameCore::Definition::CityEvent*, std::__1::allocator<GameCore::Definition::CityEvent*> >::reserve(unsigned long)@plt>
    0x22b5382: add    rbx,0x18
    0x22b5386: mov    rdi,rbx
    0x22b5389: mov    rsi,r14
    0x22b538c: add    rsp,0x8
    0x22b5390: pop    rbx
    0x22b5391: pop    r14
    0x22b5393: jmp    1f43550 <std::__1::vector<GameCore::Definition::CityEvent*, std::__1::allocator<GameCore::Definition::CityEvent*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22b5370";
}
// XP2 pending 0x22b53b0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent>::push_back(GameCore::Definition::CityEvent * value) {
    /* XP2 assembly
    0x22b53b0: push   r14
    0x22b53b2: push   rbx
    0x22b53b3: push   rax
    0x22b53b4: mov    rbx,rdi
    0x22b53b7: mov    QWORD PTR [rsp],rsi
    0x22b53bb: test   rsi,rsi
    0x22b53be: je     22b5408
    0x22b53c0: mov    rax,QWORD PTR [rbx+0x8]
    0x22b53c4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22b53c8: jae    22b53d8
    0x22b53ca: mov    rcx,QWORD PTR [rsp]
    0x22b53ce: mov    QWORD PTR [rax],rcx
    0x22b53d1: add    QWORD PTR [rbx+0x8],0x8
    0x22b53d6: jmp    22b53e3
    0x22b53d8: mov    rsi,rsp
    0x22b53db: mov    rdi,rbx
    0x22b53de: call   1e3f890 <void std::__1::vector<GameCore::Definition::CityEvent*, std::__1::allocator<GameCore::Definition::CityEvent*> >::__emplace_back_slow_path<GameCore::Definition::CityEvent*&>(GameCore::Definition::CityEvent*&)@plt>
    0x22b53e3: mov    rdi,QWORD PTR [rbx+0x18]
    0x22b53e7: mov    rsi,QWORD PTR [rbx+0x20]
    0x22b53eb: lea    rbx,[rbx+0x18]
    0x22b53ef: mov    r14,rsp
    0x22b53f2: mov    rdx,r14
    0x22b53f5: call   1ed5200 <std::__1::__wrap_iter<GameCore::Definition::CityEvent**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::CityEvent**>, GameCore::Definition::CityEvent*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent>::push_back(GameCore::Definition::CityEvent*)::{lambda(GameCore::Definition::CityEvent const*, GameCore::Definition::CityEvent const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::CityEvent**>, std::__1::__wrap_iter<GameCore::Definition::CityEvent**>, GameCore::Definition::CityEvent* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent>::push_back(GameCore::Definition::CityEvent*)::{lambda(GameCore::Definition::CityEvent const*, GameCore::Definition::CityEvent const*)#1})@plt>
    0x22b53fa: mov    rdi,rbx
    0x22b53fd: mov    rsi,rax
    0x22b5400: mov    rdx,r14
    0x22b5403: call   1f7f5c0 <std::__1::__wrap_iter<GameCore::Definition::CityEvent**> std::__1::vector<GameCore::Definition::CityEvent*, std::__1::allocator<GameCore::Definition::CityEvent*> >::emplace<GameCore::Definition::CityEvent*&>(std::__1::__wrap_iter<GameCore::Definition::CityEvent* const*>, GameCore::Definition::CityEvent*&)@plt>
    0x22b5408: add    rsp,0x8
    0x22b540c: pop    rbx
    0x22b540d: pop    r14
    0x22b540f: ret
    */
    throw "TODO: reconstruct 0x22b53b0";
}
// XP2 pending 0x231b1e0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent>::begin() {
    /* XP2 assembly
    0x231b1e0: mov    rax,QWORD PTR [rdi]
    0x231b1e3: ret
    */
    throw "TODO: reconstruct 0x231b1e0";
}
// XP2 pending 0x231b1f0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent>::end() {
    /* XP2 assembly
    0x231b1f0: mov    rax,QWORD PTR [rdi+0x8]
    0x231b1f4: ret
    */
    throw "TODO: reconstruct 0x231b1f0";
}
// XP2 pending 0x210e100
const GameCore::Definition::CityEvent * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x210e100: push   rbp
    0x210e101: push   r15
    0x210e103: push   r14
    0x210e105: push   rbx
    0x210e106: push   rax
    0x210e107: mov    r15d,esi
    0x210e10a: mov    rbx,QWORD PTR [rdi]
    0x210e10d: mov    rbp,QWORD PTR [rdi+0x8]
    0x210e111: xor    r14d,r14d
    0x210e114: cmp    rbx,rbp
    0x210e117: je     210e13b
    0x210e119: nop    DWORD PTR [rax+0x0]
    0x210e120: mov    rdi,QWORD PTR [rbx]
    0x210e123: call   1e79d30 <GameCore::Definition::CityEvent::GetDatabaseRowId() const@plt>
    0x210e128: cmp    eax,r15d
    0x210e12b: je     210e138
    0x210e12d: add    rbx,0x8
    0x210e131: cmp    rbp,rbx
    0x210e134: jne    210e120
    0x210e136: jmp    210e13b
    0x210e138: mov    r14,QWORD PTR [rbx]
    0x210e13b: mov    rax,r14
    0x210e13e: add    rsp,0x8
    0x210e142: pop    rbx
    0x210e143: pop    r14
    0x210e145: pop    r15
    0x210e147: pop    rbp
    0x210e148: ret
    */
    throw "TODO: reconstruct 0x210e100";
}
// XP2 pending 0x210dfe0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent>::size() const {
    /* XP2 assembly
    0x210dfe0: mov    rax,QWORD PTR [rdi+0x8]
    0x210dfe4: sub    rax,QWORD PTR [rdi]
    0x210dfe7: shr    rax,0x3
    0x210dfeb: ret
    */
    throw "TODO: reconstruct 0x210dfe0";
}
// XP2 pending 0x210dfd0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent>::GetCount() const {
    /* XP2 assembly
    0x210dfd0: jmp    1e921d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent>::size() const@plt>
    */
    throw "TODO: reconstruct 0x210dfd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic_XP2>
// XP2 pending 0x22466e0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic_XP2>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22466e0: xorps  xmm0,xmm0
    0x22466e3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x22466e7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x22466eb: movups XMMWORD PTR [rdi],xmm0
    0x22466ee: ret
    */
    throw "TODO: reconstruct 0x22466e0";
}
// XP2 pending 0x2249a50
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic_XP2>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2249a50: push   rbx
    0x2249a51: mov    rbx,rdi
    0x2249a54: call   1ef35c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic_XP2>::clear()@plt>
    0x2249a59: lea    rdi,[rbx+0x18]
    0x2249a5d: call   1e83d40 <std::__1::__vector_base<GameCore::Definition::Civic_XP2*, std::__1::allocator<GameCore::Definition::Civic_XP2*> >::~__vector_base()@plt>
    0x2249a62: mov    rdi,rbx
    0x2249a65: pop    rbx
    0x2249a66: jmp    1e83d40 <std::__1::__vector_base<GameCore::Definition::Civic_XP2*, std::__1::allocator<GameCore::Definition::Civic_XP2*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2249a50";
}
// XP2 pending 0x229efb0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic_XP2>::clear() {
    /* XP2 assembly
    0x229efb0: push   r15
    0x229efb2: push   r14
    0x229efb4: push   rbx
    0x229efb5: mov    r14,rdi
    0x229efb8: mov    rbx,QWORD PTR [r14]
    0x229efbb: mov    r15,QWORD PTR [r14+0x8]
    0x229efbf: cmp    rbx,r15
    0x229efc2: je     229efe7
    0x229efc4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229efd0: mov    rdi,QWORD PTR [rbx]
    0x229efd3: test   rdi,rdi
    0x229efd6: je     229efde
    0x229efd8: mov    rax,QWORD PTR [rdi]
    0x229efdb: call   QWORD PTR [rax+0x8]
    0x229efde: add    rbx,0x8
    0x229efe2: cmp    r15,rbx
    0x229efe5: jne    229efd0
    0x229efe7: mov    rax,QWORD PTR [r14]
    0x229efea: mov    rcx,QWORD PTR [r14+0x18]
    0x229efee: mov    QWORD PTR [r14+0x8],rax
    0x229eff2: mov    QWORD PTR [r14+0x20],rcx
    0x229eff6: pop    rbx
    0x229eff7: pop    r14
    0x229eff9: pop    r15
    0x229effb: ret
    */
    throw "TODO: reconstruct 0x229efb0";
}
// XP2 pending 0x22b66a0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic_XP2>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22b66a0: push   r14
    0x22b66a2: push   rbx
    0x22b66a3: push   rax
    0x22b66a4: mov    rbx,rdi
    0x22b66a7: mov    r14d,esi
    0x22b66aa: mov    rsi,r14
    0x22b66ad: call   1f7d480 <std::__1::vector<GameCore::Definition::Civic_XP2*, std::__1::allocator<GameCore::Definition::Civic_XP2*> >::reserve(unsigned long)@plt>
    0x22b66b2: add    rbx,0x18
    0x22b66b6: mov    rdi,rbx
    0x22b66b9: mov    rsi,r14
    0x22b66bc: add    rsp,0x8
    0x22b66c0: pop    rbx
    0x22b66c1: pop    r14
    0x22b66c3: jmp    1f7d480 <std::__1::vector<GameCore::Definition::Civic_XP2*, std::__1::allocator<GameCore::Definition::Civic_XP2*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22b66a0";
}
// XP2 pending 0x22b66f0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic_XP2>::push_back(GameCore::Definition::Civic_XP2 * value) {
    /* XP2 assembly
    0x22b66f0: push   r14
    0x22b66f2: push   rbx
    0x22b66f3: push   rax
    0x22b66f4: mov    rbx,rdi
    0x22b66f7: mov    QWORD PTR [rsp],rsi
    0x22b66fb: test   rsi,rsi
    0x22b66fe: je     22b6748
    0x22b6700: mov    rax,QWORD PTR [rbx+0x8]
    0x22b6704: cmp    rax,QWORD PTR [rbx+0x10]
    0x22b6708: jae    22b6718
    0x22b670a: mov    rcx,QWORD PTR [rsp]
    0x22b670e: mov    QWORD PTR [rax],rcx
    0x22b6711: add    QWORD PTR [rbx+0x8],0x8
    0x22b6716: jmp    22b6723
    0x22b6718: mov    rsi,rsp
    0x22b671b: mov    rdi,rbx
    0x22b671e: call   1e49cc0 <void std::__1::vector<GameCore::Definition::Civic_XP2*, std::__1::allocator<GameCore::Definition::Civic_XP2*> >::__emplace_back_slow_path<GameCore::Definition::Civic_XP2*&>(GameCore::Definition::Civic_XP2*&)@plt>
    0x22b6723: mov    rdi,QWORD PTR [rbx+0x18]
    0x22b6727: mov    rsi,QWORD PTR [rbx+0x20]
    0x22b672b: lea    rbx,[rbx+0x18]
    0x22b672f: mov    r14,rsp
    0x22b6732: mov    rdx,r14
    0x22b6735: call   1e13ea0 <std::__1::__wrap_iter<GameCore::Definition::Civic_XP2**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Civic_XP2**>, GameCore::Definition::Civic_XP2*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic_XP2>::push_back(GameCore::Definition::Civic_XP2*)::{lambda(GameCore::Definition::Civic_XP2 const*, GameCore::Definition::Civic_XP2 const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Civic_XP2**>, std::__1::__wrap_iter<GameCore::Definition::Civic_XP2**>, GameCore::Definition::Civic_XP2* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic_XP2>::push_back(GameCore::Definition::Civic_XP2*)::{lambda(GameCore::Definition::Civic_XP2 const*, GameCore::Definition::Civic_XP2 const*)#1})@plt>
    0x22b673a: mov    rdi,rbx
    0x22b673d: mov    rsi,rax
    0x22b6740: mov    rdx,r14
    0x22b6743: call   1e113a0 <std::__1::__wrap_iter<GameCore::Definition::Civic_XP2**> std::__1::vector<GameCore::Definition::Civic_XP2*, std::__1::allocator<GameCore::Definition::Civic_XP2*> >::emplace<GameCore::Definition::Civic_XP2*&>(std::__1::__wrap_iter<GameCore::Definition::Civic_XP2* const*>, GameCore::Definition::Civic_XP2*&)@plt>
    0x22b6748: add    rsp,0x8
    0x22b674c: pop    rbx
    0x22b674d: pop    r14
    0x22b674f: ret
    */
    throw "TODO: reconstruct 0x22b66f0";
}
// XP2 pending 0x231b2b0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic_XP2>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic_XP2>::begin() {
    /* XP2 assembly
    0x231b2b0: mov    rax,QWORD PTR [rdi]
    0x231b2b3: ret
    */
    throw "TODO: reconstruct 0x231b2b0";
}
// XP2 pending 0x231b2c0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic_XP2>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic_XP2>::end() {
    /* XP2 assembly
    0x231b2c0: mov    rax,QWORD PTR [rdi+0x8]
    0x231b2c4: ret
    */
    throw "TODO: reconstruct 0x231b2c0";
}
// XP2 pending 0x22b66e0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic_XP2>::size() const {
    /* XP2 assembly
    0x22b66e0: mov    rax,QWORD PTR [rdi+0x8]
    0x22b66e4: sub    rax,QWORD PTR [rdi]
    0x22b66e7: shr    rax,0x3
    0x22b66eb: ret
    */
    throw "TODO: reconstruct 0x22b66e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>
// XP2 pending 0x2246710
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246710: xorps  xmm0,xmm0
    0x2246713: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246717: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224671b: movups XMMWORD PTR [rdi],xmm0
    0x224671e: ret
    */
    throw "TODO: reconstruct 0x2246710";
}
// XP2 pending 0x22499f0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22499f0: push   rbx
    0x22499f1: mov    rbx,rdi
    0x22499f4: call   1ec0660 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::clear()@plt>
    0x22499f9: lea    rdi,[rbx+0x18]
    0x22499fd: call   1ed49b0 <std::__1::__vector_base<GameCore::Definition::Civilization*, std::__1::allocator<GameCore::Definition::Civilization*> >::~__vector_base()@plt>
    0x2249a02: mov    rdi,rbx
    0x2249a05: pop    rbx
    0x2249a06: jmp    1ed49b0 <std::__1::__vector_base<GameCore::Definition::Civilization*, std::__1::allocator<GameCore::Definition::Civilization*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x22499f0";
}
// XP2 pending 0x229f100
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::clear() {
    /* XP2 assembly
    0x229f100: push   r15
    0x229f102: push   r14
    0x229f104: push   rbx
    0x229f105: mov    r14,rdi
    0x229f108: mov    rbx,QWORD PTR [r14]
    0x229f10b: mov    r15,QWORD PTR [r14+0x8]
    0x229f10f: cmp    rbx,r15
    0x229f112: je     229f137
    0x229f114: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229f120: mov    rdi,QWORD PTR [rbx]
    0x229f123: test   rdi,rdi
    0x229f126: je     229f12e
    0x229f128: mov    rax,QWORD PTR [rdi]
    0x229f12b: call   QWORD PTR [rax+0x8]
    0x229f12e: add    rbx,0x8
    0x229f132: cmp    r15,rbx
    0x229f135: jne    229f120
    0x229f137: mov    rax,QWORD PTR [r14]
    0x229f13a: mov    rcx,QWORD PTR [r14+0x18]
    0x229f13e: mov    QWORD PTR [r14+0x8],rax
    0x229f142: mov    QWORD PTR [r14+0x20],rcx
    0x229f146: pop    rbx
    0x229f147: pop    r14
    0x229f149: pop    r15
    0x229f14b: ret
    */
    throw "TODO: reconstruct 0x229f100";
}
// XP2 pending 0x22b74d0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22b74d0: push   r14
    0x22b74d2: push   rbx
    0x22b74d3: push   rax
    0x22b74d4: mov    rbx,rdi
    0x22b74d7: mov    r14d,esi
    0x22b74da: mov    rsi,r14
    0x22b74dd: call   1f049b0 <std::__1::vector<GameCore::Definition::Civilization*, std::__1::allocator<GameCore::Definition::Civilization*> >::reserve(unsigned long)@plt>
    0x22b74e2: add    rbx,0x18
    0x22b74e6: mov    rdi,rbx
    0x22b74e9: mov    rsi,r14
    0x22b74ec: add    rsp,0x8
    0x22b74f0: pop    rbx
    0x22b74f1: pop    r14
    0x22b74f3: jmp    1f049b0 <std::__1::vector<GameCore::Definition::Civilization*, std::__1::allocator<GameCore::Definition::Civilization*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22b74d0";
}
// XP2 pending 0x22b7520
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::push_back(GameCore::Definition::Civilization * value) {
    /* XP2 assembly
    0x22b7520: push   r14
    0x22b7522: push   rbx
    0x22b7523: push   rax
    0x22b7524: mov    rbx,rdi
    0x22b7527: mov    QWORD PTR [rsp],rsi
    0x22b752b: test   rsi,rsi
    0x22b752e: je     22b7578
    0x22b7530: mov    rax,QWORD PTR [rbx+0x8]
    0x22b7534: cmp    rax,QWORD PTR [rbx+0x10]
    0x22b7538: jae    22b7548
    0x22b753a: mov    rcx,QWORD PTR [rsp]
    0x22b753e: mov    QWORD PTR [rax],rcx
    0x22b7541: add    QWORD PTR [rbx+0x8],0x8
    0x22b7546: jmp    22b7553
    0x22b7548: mov    rsi,rsp
    0x22b754b: mov    rdi,rbx
    0x22b754e: call   1f91640 <void std::__1::vector<GameCore::Definition::Civilization*, std::__1::allocator<GameCore::Definition::Civilization*> >::__emplace_back_slow_path<GameCore::Definition::Civilization*&>(GameCore::Definition::Civilization*&)@plt>
    0x22b7553: mov    rdi,QWORD PTR [rbx+0x18]
    0x22b7557: mov    rsi,QWORD PTR [rbx+0x20]
    0x22b755b: lea    rbx,[rbx+0x18]
    0x22b755f: mov    r14,rsp
    0x22b7562: mov    rdx,r14
    0x22b7565: call   1e6e650 <std::__1::__wrap_iter<GameCore::Definition::Civilization**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Civilization**>, GameCore::Definition::Civilization*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::push_back(GameCore::Definition::Civilization*)::{lambda(GameCore::Definition::Civilization const*, GameCore::Definition::Civilization const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Civilization**>, std::__1::__wrap_iter<GameCore::Definition::Civilization**>, GameCore::Definition::Civilization* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::push_back(GameCore::Definition::Civilization*)::{lambda(GameCore::Definition::Civilization const*, GameCore::Definition::Civilization const*)#1})@plt>
    0x22b756a: mov    rdi,rbx
    0x22b756d: mov    rsi,rax
    0x22b7570: mov    rdx,r14
    0x22b7573: call   1f0ff30 <std::__1::__wrap_iter<GameCore::Definition::Civilization**> std::__1::vector<GameCore::Definition::Civilization*, std::__1::allocator<GameCore::Definition::Civilization*> >::emplace<GameCore::Definition::Civilization*&>(std::__1::__wrap_iter<GameCore::Definition::Civilization* const*>, GameCore::Definition::Civilization*&)@plt>
    0x22b7578: add    rsp,0x8
    0x22b757c: pop    rbx
    0x22b757d: pop    r14
    0x22b757f: ret
    */
    throw "TODO: reconstruct 0x22b7520";
}
// XP2 pending 0x22896e0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::begin() {
    /* XP2 assembly
    0x22896e0: mov    rax,QWORD PTR [rdi]
    0x22896e3: ret
    */
    throw "TODO: reconstruct 0x22896e0";
}
// XP2 pending 0x25382f0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::begin() const {
    /* XP2 assembly
    0x25382f0: mov    rax,QWORD PTR [rdi]
    0x25382f3: ret
    */
    throw "TODO: reconstruct 0x25382f0";
}
// XP2 pending 0x22896f0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::end() {
    /* XP2 assembly
    0x22896f0: mov    rax,QWORD PTR [rdi+0x8]
    0x22896f4: ret
    */
    throw "TODO: reconstruct 0x22896f0";
}
// XP2 pending 0x2538300
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::end() const {
    /* XP2 assembly
    0x2538300: mov    rax,QWORD PTR [rdi+0x8]
    0x2538304: ret
    */
    throw "TODO: reconstruct 0x2538300";
}
// XP2 pending 0x2299070
const GameCore::Definition::Civilization * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2299070: push   rbp
    0x2299071: push   r15
    0x2299073: push   r14
    0x2299075: push   rbx
    0x2299076: push   rax
    0x2299077: mov    r15d,esi
    0x229907a: mov    rbx,QWORD PTR [rdi]
    0x229907d: mov    rbp,QWORD PTR [rdi+0x8]
    0x2299081: xor    r14d,r14d
    0x2299084: cmp    rbx,rbp
    0x2299087: je     22990ab
    0x2299089: nop    DWORD PTR [rax+0x0]
    0x2299090: mov    rdi,QWORD PTR [rbx]
    0x2299093: call   1e919b0 <GameCore::Definition::Civilization::GetDatabaseRowId() const@plt>
    0x2299098: cmp    eax,r15d
    0x229909b: je     22990a8
    0x229909d: add    rbx,0x8
    0x22990a1: cmp    rbp,rbx
    0x22990a4: jne    2299090
    0x22990a6: jmp    22990ab
    0x22990a8: mov    r14,QWORD PTR [rbx]
    0x22990ab: mov    rax,r14
    0x22990ae: add    rsp,0x8
    0x22990b2: pop    rbx
    0x22990b3: pop    r14
    0x22990b5: pop    r15
    0x22990b7: pop    rbp
    0x22990b8: ret
    */
    throw "TODO: reconstruct 0x2299070";
}
// XP2 pending 0x29076e0
int32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::FindIndex(uint32_t uiHashOrIndex) const {
    /* XP2 assembly
    0x29076e0: push   rax
    0x29076e1: call   1fa2d70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::Find(unsigned int) const@plt>
    0x29076e6: test   rax,rax
    0x29076e9: je     29076f4
    0x29076eb: mov    rdi,rax
    0x29076ee: pop    rax
    0x29076ef: jmp    1f39a30 <GameCore::Definition::Civilization::GetCollectionIndex() const@plt>
    0x29076f4: mov    eax,0xffffffff
    0x29076f9: pop    rcx
    0x29076fa: ret
    */
    throw "TODO: reconstruct 0x29076e0";
}
// XP2 pending 0x29076c0
int32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::FindIndex(const char * t) const {
    /* XP2 assembly
    0x29076c0: push   rbx
    0x29076c1: mov    rbx,rdi
    0x29076c4: mov    rdi,rsi
    0x29076c7: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x29076cc: mov    rdi,rbx
    0x29076cf: mov    esi,eax
    0x29076d1: pop    rbx
    0x29076d2: jmp    1e2f110 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::FindIndex(unsigned int) const@plt>
    */
    throw "TODO: reconstruct 0x29076c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>
// XP2 pending 0x2246740
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246740: xorps  xmm0,xmm0
    0x2246743: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246747: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224674b: movups XMMWORD PTR [rdi],xmm0
    0x224674e: ret
    */
    throw "TODO: reconstruct 0x2246740";
}
// XP2 pending 0x2249990
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2249990: push   rbx
    0x2249991: mov    rbx,rdi
    0x2249994: call   1f88bc0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>::clear()@plt>
    0x2249999: lea    rdi,[rbx+0x18]
    0x224999d: call   1f89dc0 <std::__1::__vector_base<GameCore::Definition::CivilizationLevel*, std::__1::allocator<GameCore::Definition::CivilizationLevel*> >::~__vector_base()@plt>
    0x22499a2: mov    rdi,rbx
    0x22499a5: pop    rbx
    0x22499a6: jmp    1f89dc0 <std::__1::__vector_base<GameCore::Definition::CivilizationLevel*, std::__1::allocator<GameCore::Definition::CivilizationLevel*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2249990";
}
// XP2 pending 0x229f250
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>::clear() {
    /* XP2 assembly
    0x229f250: push   r15
    0x229f252: push   r14
    0x229f254: push   rbx
    0x229f255: mov    r14,rdi
    0x229f258: mov    rbx,QWORD PTR [r14]
    0x229f25b: mov    r15,QWORD PTR [r14+0x8]
    0x229f25f: cmp    rbx,r15
    0x229f262: je     229f287
    0x229f264: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229f270: mov    rdi,QWORD PTR [rbx]
    0x229f273: test   rdi,rdi
    0x229f276: je     229f27e
    0x229f278: mov    rax,QWORD PTR [rdi]
    0x229f27b: call   QWORD PTR [rax+0x8]
    0x229f27e: add    rbx,0x8
    0x229f282: cmp    r15,rbx
    0x229f285: jne    229f270
    0x229f287: mov    rax,QWORD PTR [r14]
    0x229f28a: mov    rcx,QWORD PTR [r14+0x18]
    0x229f28e: mov    QWORD PTR [r14+0x8],rax
    0x229f292: mov    QWORD PTR [r14+0x20],rcx
    0x229f296: pop    rbx
    0x229f297: pop    r14
    0x229f299: pop    r15
    0x229f29b: ret
    */
    throw "TODO: reconstruct 0x229f250";
}
// XP2 pending 0x22b82f0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22b82f0: push   r14
    0x22b82f2: push   rbx
    0x22b82f3: push   rax
    0x22b82f4: mov    rbx,rdi
    0x22b82f7: mov    r14d,esi
    0x22b82fa: mov    rsi,r14
    0x22b82fd: call   1e94ec0 <std::__1::vector<GameCore::Definition::CivilizationLevel*, std::__1::allocator<GameCore::Definition::CivilizationLevel*> >::reserve(unsigned long)@plt>
    0x22b8302: add    rbx,0x18
    0x22b8306: mov    rdi,rbx
    0x22b8309: mov    rsi,r14
    0x22b830c: add    rsp,0x8
    0x22b8310: pop    rbx
    0x22b8311: pop    r14
    0x22b8313: jmp    1e94ec0 <std::__1::vector<GameCore::Definition::CivilizationLevel*, std::__1::allocator<GameCore::Definition::CivilizationLevel*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22b82f0";
}
// XP2 pending 0x22b8340
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>::push_back(GameCore::Definition::CivilizationLevel * value) {
    /* XP2 assembly
    0x22b8340: push   r14
    0x22b8342: push   rbx
    0x22b8343: push   rax
    0x22b8344: mov    rbx,rdi
    0x22b8347: mov    QWORD PTR [rsp],rsi
    0x22b834b: test   rsi,rsi
    0x22b834e: je     22b8398
    0x22b8350: mov    rax,QWORD PTR [rbx+0x8]
    0x22b8354: cmp    rax,QWORD PTR [rbx+0x10]
    0x22b8358: jae    22b8368
    0x22b835a: mov    rcx,QWORD PTR [rsp]
    0x22b835e: mov    QWORD PTR [rax],rcx
    0x22b8361: add    QWORD PTR [rbx+0x8],0x8
    0x22b8366: jmp    22b8373
    0x22b8368: mov    rsi,rsp
    0x22b836b: mov    rdi,rbx
    0x22b836e: call   1e70010 <void std::__1::vector<GameCore::Definition::CivilizationLevel*, std::__1::allocator<GameCore::Definition::CivilizationLevel*> >::__emplace_back_slow_path<GameCore::Definition::CivilizationLevel*&>(GameCore::Definition::CivilizationLevel*&)@plt>
    0x22b8373: mov    rdi,QWORD PTR [rbx+0x18]
    0x22b8377: mov    rsi,QWORD PTR [rbx+0x20]
    0x22b837b: lea    rbx,[rbx+0x18]
    0x22b837f: mov    r14,rsp
    0x22b8382: mov    rdx,r14
    0x22b8385: call   1eaf3a0 <std::__1::__wrap_iter<GameCore::Definition::CivilizationLevel**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::CivilizationLevel**>, GameCore::Definition::CivilizationLevel*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>::push_back(GameCore::Definition::CivilizationLevel*)::{lambda(GameCore::Definition::CivilizationLevel const*, GameCore::Definition::CivilizationLevel const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::CivilizationLevel**>, std::__1::__wrap_iter<GameCore::Definition::CivilizationLevel**>, GameCore::Definition::CivilizationLevel* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>::push_back(GameCore::Definition::CivilizationLevel*)::{lambda(GameCore::Definition::CivilizationLevel const*, GameCore::Definition::CivilizationLevel const*)#1})@plt>
    0x22b838a: mov    rdi,rbx
    0x22b838d: mov    rsi,rax
    0x22b8390: mov    rdx,r14
    0x22b8393: call   1eda320 <std::__1::__wrap_iter<GameCore::Definition::CivilizationLevel**> std::__1::vector<GameCore::Definition::CivilizationLevel*, std::__1::allocator<GameCore::Definition::CivilizationLevel*> >::emplace<GameCore::Definition::CivilizationLevel*&>(std::__1::__wrap_iter<GameCore::Definition::CivilizationLevel* const*>, GameCore::Definition::CivilizationLevel*&)@plt>
    0x22b8398: add    rsp,0x8
    0x22b839c: pop    rbx
    0x22b839d: pop    r14
    0x22b839f: ret
    */
    throw "TODO: reconstruct 0x22b8340";
}
// XP2 pending 0x228afc0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>::begin() {
    /* XP2 assembly
    0x228afc0: mov    rax,QWORD PTR [rdi]
    0x228afc3: ret
    */
    throw "TODO: reconstruct 0x228afc0";
}
// XP2 pending 0x228afd0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>::end() {
    /* XP2 assembly
    0x228afd0: mov    rax,QWORD PTR [rdi+0x8]
    0x228afd4: ret
    */
    throw "TODO: reconstruct 0x228afd0";
}
// XP2 pending 0x295ba30
const GameCore::Definition::CivilizationLevel * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>::At(uint32_t index) const {
    /* XP2 assembly
    0x295ba30: mov    eax,esi
    0x295ba32: mov    rcx,QWORD PTR [rdi+0x8]
    0x295ba36: sub    rcx,QWORD PTR [rdi]
    0x295ba39: sar    rcx,0x3
    0x295ba3d: cmp    rcx,rax
    0x295ba40: jbe    295ba4a
    0x295ba42: mov    rcx,QWORD PTR [rdi]
    0x295ba45: mov    rax,QWORD PTR [rcx+rax*8]
    0x295ba49: ret
    0x295ba4a: xor    eax,eax
    0x295ba4c: ret
    */
    throw "TODO: reconstruct 0x295ba30";
}
// XP2 pending 0x228c150
const GameCore::Definition::CivilizationLevel * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x228c150: push   rbp
    0x228c151: push   r15
    0x228c153: push   r14
    0x228c155: push   rbx
    0x228c156: push   rax
    0x228c157: mov    r15d,esi
    0x228c15a: mov    rbx,QWORD PTR [rdi]
    0x228c15d: mov    rbp,QWORD PTR [rdi+0x8]
    0x228c161: xor    r14d,r14d
    0x228c164: cmp    rbx,rbp
    0x228c167: je     228c18b
    0x228c169: nop    DWORD PTR [rax+0x0]
    0x228c170: mov    rdi,QWORD PTR [rbx]
    0x228c173: call   1f79790 <GameCore::Definition::CivilizationLevel::GetDatabaseRowId() const@plt>
    0x228c178: cmp    eax,r15d
    0x228c17b: je     228c188
    0x228c17d: add    rbx,0x8
    0x228c181: cmp    rbp,rbx
    0x228c184: jne    228c170
    0x228c186: jmp    228c18b
    0x228c188: mov    r14,QWORD PTR [rbx]
    0x228c18b: mov    rax,r14
    0x228c18e: add    rsp,0x8
    0x228c192: pop    rbx
    0x228c193: pop    r14
    0x228c195: pop    r15
    0x228c197: pop    rbp
    0x228c198: ret
    */
    throw "TODO: reconstruct 0x228c150";
}
// XP2 pending 0x22b8330
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>::size() const {
    /* XP2 assembly
    0x22b8330: mov    rax,QWORD PTR [rdi+0x8]
    0x22b8334: sub    rax,QWORD PTR [rdi]
    0x22b8337: shr    rax,0x3
    0x22b833b: ret
    */
    throw "TODO: reconstruct 0x22b8330";
}
// XP2 pending 0x295ba20
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>::GetCount() const {
    /* XP2 assembly
    0x295ba20: jmp    1f185b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>::size() const@plt>
    */
    throw "TODO: reconstruct 0x295ba20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland>
// XP2 pending 0x2246760
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246760: xorps  xmm0,xmm0
    0x2246763: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246767: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224676b: movups XMMWORD PTR [rdi],xmm0
    0x224676e: ret
    */
    throw "TODO: reconstruct 0x2246760";
}
// XP2 pending 0x2249950
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2249950: push   rbx
    0x2249951: mov    rbx,rdi
    0x2249954: call   1e96d60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland>::clear()@plt>
    0x2249959: lea    rdi,[rbx+0x18]
    0x224995d: call   1e79710 <std::__1::__vector_base<GameCore::Definition::CoastalLowland*, std::__1::allocator<GameCore::Definition::CoastalLowland*> >::~__vector_base()@plt>
    0x2249962: mov    rdi,rbx
    0x2249965: pop    rbx
    0x2249966: jmp    1e79710 <std::__1::__vector_base<GameCore::Definition::CoastalLowland*, std::__1::allocator<GameCore::Definition::CoastalLowland*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2249950";
}
// XP2 pending 0x229f330
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland>::clear() {
    /* XP2 assembly
    0x229f330: push   r15
    0x229f332: push   r14
    0x229f334: push   rbx
    0x229f335: mov    r14,rdi
    0x229f338: mov    rbx,QWORD PTR [r14]
    0x229f33b: mov    r15,QWORD PTR [r14+0x8]
    0x229f33f: cmp    rbx,r15
    0x229f342: je     229f367
    0x229f344: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229f350: mov    rdi,QWORD PTR [rbx]
    0x229f353: test   rdi,rdi
    0x229f356: je     229f35e
    0x229f358: mov    rax,QWORD PTR [rdi]
    0x229f35b: call   QWORD PTR [rax+0x8]
    0x229f35e: add    rbx,0x8
    0x229f362: cmp    r15,rbx
    0x229f365: jne    229f350
    0x229f367: mov    rax,QWORD PTR [r14]
    0x229f36a: mov    rcx,QWORD PTR [r14+0x18]
    0x229f36e: mov    QWORD PTR [r14+0x8],rax
    0x229f372: mov    QWORD PTR [r14+0x20],rcx
    0x229f376: pop    rbx
    0x229f377: pop    r14
    0x229f379: pop    r15
    0x229f37b: ret
    */
    throw "TODO: reconstruct 0x229f330";
}
// XP2 pending 0x22b8e10
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22b8e10: push   r14
    0x22b8e12: push   rbx
    0x22b8e13: push   rax
    0x22b8e14: mov    rbx,rdi
    0x22b8e17: mov    r14d,esi
    0x22b8e1a: mov    rsi,r14
    0x22b8e1d: call   1e85340 <std::__1::vector<GameCore::Definition::CoastalLowland*, std::__1::allocator<GameCore::Definition::CoastalLowland*> >::reserve(unsigned long)@plt>
    0x22b8e22: add    rbx,0x18
    0x22b8e26: mov    rdi,rbx
    0x22b8e29: mov    rsi,r14
    0x22b8e2c: add    rsp,0x8
    0x22b8e30: pop    rbx
    0x22b8e31: pop    r14
    0x22b8e33: jmp    1e85340 <std::__1::vector<GameCore::Definition::CoastalLowland*, std::__1::allocator<GameCore::Definition::CoastalLowland*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22b8e10";
}
// XP2 pending 0x22b8e60
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland>::push_back(GameCore::Definition::CoastalLowland * value) {
    /* XP2 assembly
    0x22b8e60: push   r14
    0x22b8e62: push   rbx
    0x22b8e63: push   rax
    0x22b8e64: mov    rbx,rdi
    0x22b8e67: mov    QWORD PTR [rsp],rsi
    0x22b8e6b: test   rsi,rsi
    0x22b8e6e: je     22b8eb8
    0x22b8e70: mov    rax,QWORD PTR [rbx+0x8]
    0x22b8e74: cmp    rax,QWORD PTR [rbx+0x10]
    0x22b8e78: jae    22b8e88
    0x22b8e7a: mov    rcx,QWORD PTR [rsp]
    0x22b8e7e: mov    QWORD PTR [rax],rcx
    0x22b8e81: add    QWORD PTR [rbx+0x8],0x8
    0x22b8e86: jmp    22b8e93
    0x22b8e88: mov    rsi,rsp
    0x22b8e8b: mov    rdi,rbx
    0x22b8e8e: call   1e8e7b0 <void std::__1::vector<GameCore::Definition::CoastalLowland*, std::__1::allocator<GameCore::Definition::CoastalLowland*> >::__emplace_back_slow_path<GameCore::Definition::CoastalLowland*&>(GameCore::Definition::CoastalLowland*&)@plt>
    0x22b8e93: mov    rdi,QWORD PTR [rbx+0x18]
    0x22b8e97: mov    rsi,QWORD PTR [rbx+0x20]
    0x22b8e9b: lea    rbx,[rbx+0x18]
    0x22b8e9f: mov    r14,rsp
    0x22b8ea2: mov    rdx,r14
    0x22b8ea5: call   1f7ef80 <std::__1::__wrap_iter<GameCore::Definition::CoastalLowland**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::CoastalLowland**>, GameCore::Definition::CoastalLowland*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland>::push_back(GameCore::Definition::CoastalLowland*)::{lambda(GameCore::Definition::CoastalLowland const*, GameCore::Definition::CoastalLowland const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::CoastalLowland**>, std::__1::__wrap_iter<GameCore::Definition::CoastalLowland**>, GameCore::Definition::CoastalLowland* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland>::push_back(GameCore::Definition::CoastalLowland*)::{lambda(GameCore::Definition::CoastalLowland const*, GameCore::Definition::CoastalLowland const*)#1})@plt>
    0x22b8eaa: mov    rdi,rbx
    0x22b8ead: mov    rsi,rax
    0x22b8eb0: mov    rdx,r14
    0x22b8eb3: call   1f6d790 <std::__1::__wrap_iter<GameCore::Definition::CoastalLowland**> std::__1::vector<GameCore::Definition::CoastalLowland*, std::__1::allocator<GameCore::Definition::CoastalLowland*> >::emplace<GameCore::Definition::CoastalLowland*&>(std::__1::__wrap_iter<GameCore::Definition::CoastalLowland* const*>, GameCore::Definition::CoastalLowland*&)@plt>
    0x22b8eb8: add    rsp,0x8
    0x22b8ebc: pop    rbx
    0x22b8ebd: pop    r14
    0x22b8ebf: ret
    */
    throw "TODO: reconstruct 0x22b8e60";
}
// XP2 pending 0x231b440
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland>::begin() {
    /* XP2 assembly
    0x231b440: mov    rax,QWORD PTR [rdi]
    0x231b443: ret
    */
    throw "TODO: reconstruct 0x231b440";
}
// XP2 pending 0x2974450
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland>::begin() const {
    /* XP2 assembly
    0x2974450: mov    rax,QWORD PTR [rdi]
    0x2974453: ret
    */
    throw "TODO: reconstruct 0x2974450";
}
// XP2 pending 0x231b450
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland>::end() {
    /* XP2 assembly
    0x231b450: mov    rax,QWORD PTR [rdi+0x8]
    0x231b454: ret
    */
    throw "TODO: reconstruct 0x231b450";
}
// XP2 pending 0x2974460
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland>::end() const {
    /* XP2 assembly
    0x2974460: mov    rax,QWORD PTR [rdi+0x8]
    0x2974464: ret
    */
    throw "TODO: reconstruct 0x2974460";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>
// XP2 pending 0x22467b0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22467b0: xorps  xmm0,xmm0
    0x22467b3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x22467b7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x22467bb: movups XMMWORD PTR [rdi],xmm0
    0x22467be: ret
    */
    throw "TODO: reconstruct 0x22467b0";
}
// XP2 pending 0x22498b0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22498b0: push   rbx
    0x22498b1: mov    rbx,rdi
    0x22498b4: call   1f62090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>::clear()@plt>
    0x22498b9: lea    rdi,[rbx+0x18]
    0x22498bd: call   1f39170 <std::__1::__vector_base<GameCore::Definition::Continent*, std::__1::allocator<GameCore::Definition::Continent*> >::~__vector_base()@plt>
    0x22498c2: mov    rdi,rbx
    0x22498c5: pop    rbx
    0x22498c6: jmp    1f39170 <std::__1::__vector_base<GameCore::Definition::Continent*, std::__1::allocator<GameCore::Definition::Continent*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x22498b0";
}
// XP2 pending 0x229f560
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>::clear() {
    /* XP2 assembly
    0x229f560: push   r15
    0x229f562: push   r14
    0x229f564: push   rbx
    0x229f565: mov    r14,rdi
    0x229f568: mov    rbx,QWORD PTR [r14]
    0x229f56b: mov    r15,QWORD PTR [r14+0x8]
    0x229f56f: cmp    rbx,r15
    0x229f572: je     229f597
    0x229f574: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229f580: mov    rdi,QWORD PTR [rbx]
    0x229f583: test   rdi,rdi
    0x229f586: je     229f58e
    0x229f588: mov    rax,QWORD PTR [rdi]
    0x229f58b: call   QWORD PTR [rax+0x8]
    0x229f58e: add    rbx,0x8
    0x229f592: cmp    r15,rbx
    0x229f595: jne    229f580
    0x229f597: mov    rax,QWORD PTR [r14]
    0x229f59a: mov    rcx,QWORD PTR [r14+0x18]
    0x229f59e: mov    QWORD PTR [r14+0x8],rax
    0x229f5a2: mov    QWORD PTR [r14+0x20],rcx
    0x229f5a6: pop    rbx
    0x229f5a7: pop    r14
    0x229f5a9: pop    r15
    0x229f5ab: ret
    */
    throw "TODO: reconstruct 0x229f560";
}
// XP2 pending 0x22ba760
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22ba760: push   r14
    0x22ba762: push   rbx
    0x22ba763: push   rax
    0x22ba764: mov    rbx,rdi
    0x22ba767: mov    r14d,esi
    0x22ba76a: mov    rsi,r14
    0x22ba76d: call   1f7bb80 <std::__1::vector<GameCore::Definition::Continent*, std::__1::allocator<GameCore::Definition::Continent*> >::reserve(unsigned long)@plt>
    0x22ba772: add    rbx,0x18
    0x22ba776: mov    rdi,rbx
    0x22ba779: mov    rsi,r14
    0x22ba77c: add    rsp,0x8
    0x22ba780: pop    rbx
    0x22ba781: pop    r14
    0x22ba783: jmp    1f7bb80 <std::__1::vector<GameCore::Definition::Continent*, std::__1::allocator<GameCore::Definition::Continent*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22ba760";
}
// XP2 pending 0x22ba7b0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>::push_back(GameCore::Definition::Continent * value) {
    /* XP2 assembly
    0x22ba7b0: push   r14
    0x22ba7b2: push   rbx
    0x22ba7b3: push   rax
    0x22ba7b4: mov    rbx,rdi
    0x22ba7b7: mov    QWORD PTR [rsp],rsi
    0x22ba7bb: test   rsi,rsi
    0x22ba7be: je     22ba808
    0x22ba7c0: mov    rax,QWORD PTR [rbx+0x8]
    0x22ba7c4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22ba7c8: jae    22ba7d8
    0x22ba7ca: mov    rcx,QWORD PTR [rsp]
    0x22ba7ce: mov    QWORD PTR [rax],rcx
    0x22ba7d1: add    QWORD PTR [rbx+0x8],0x8
    0x22ba7d6: jmp    22ba7e3
    0x22ba7d8: mov    rsi,rsp
    0x22ba7db: mov    rdi,rbx
    0x22ba7de: call   1edfe10 <void std::__1::vector<GameCore::Definition::Continent*, std::__1::allocator<GameCore::Definition::Continent*> >::__emplace_back_slow_path<GameCore::Definition::Continent*&>(GameCore::Definition::Continent*&)@plt>
    0x22ba7e3: mov    rdi,QWORD PTR [rbx+0x18]
    0x22ba7e7: mov    rsi,QWORD PTR [rbx+0x20]
    0x22ba7eb: lea    rbx,[rbx+0x18]
    0x22ba7ef: mov    r14,rsp
    0x22ba7f2: mov    rdx,r14
    0x22ba7f5: call   1eecc70 <std::__1::__wrap_iter<GameCore::Definition::Continent**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Continent**>, GameCore::Definition::Continent*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>::push_back(GameCore::Definition::Continent*)::{lambda(GameCore::Definition::Continent const*, GameCore::Definition::Continent const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Continent**>, std::__1::__wrap_iter<GameCore::Definition::Continent**>, GameCore::Definition::Continent* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>::push_back(GameCore::Definition::Continent*)::{lambda(GameCore::Definition::Continent const*, GameCore::Definition::Continent const*)#1})@plt>
    0x22ba7fa: mov    rdi,rbx
    0x22ba7fd: mov    rsi,rax
    0x22ba800: mov    rdx,r14
    0x22ba803: call   1f64520 <std::__1::__wrap_iter<GameCore::Definition::Continent**> std::__1::vector<GameCore::Definition::Continent*, std::__1::allocator<GameCore::Definition::Continent*> >::emplace<GameCore::Definition::Continent*&>(std::__1::__wrap_iter<GameCore::Definition::Continent* const*>, GameCore::Definition::Continent*&)@plt>
    0x22ba808: add    rsp,0x8
    0x22ba80c: pop    rbx
    0x22ba80d: pop    r14
    0x22ba80f: ret
    */
    throw "TODO: reconstruct 0x22ba7b0";
}
// XP2 pending 0x231b550
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>::begin() {
    /* XP2 assembly
    0x231b550: mov    rax,QWORD PTR [rdi]
    0x231b553: ret
    */
    throw "TODO: reconstruct 0x231b550";
}
// XP2 pending 0x2d19aa0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>::begin() const {
    /* XP2 assembly
    0x2d19aa0: mov    rax,QWORD PTR [rdi]
    0x2d19aa3: ret
    */
    throw "TODO: reconstruct 0x2d19aa0";
}
// XP2 pending 0x231b560
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>::end() {
    /* XP2 assembly
    0x231b560: mov    rax,QWORD PTR [rdi+0x8]
    0x231b564: ret
    */
    throw "TODO: reconstruct 0x231b560";
}
// XP2 pending 0x2d19ab0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>::end() const {
    /* XP2 assembly
    0x2d19ab0: mov    rax,QWORD PTR [rdi+0x8]
    0x2d19ab4: ret
    */
    throw "TODO: reconstruct 0x2d19ab0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>
// XP2 pending 0x22467d0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22467d0: xorps  xmm0,xmm0
    0x22467d3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x22467d7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x22467db: movups XMMWORD PTR [rdi],xmm0
    0x22467de: ret
    */
    throw "TODO: reconstruct 0x22467d0";
}
// XP2 pending 0x2249870
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2249870: push   rbx
    0x2249871: mov    rbx,rdi
    0x2249874: call   1e68360 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>::clear()@plt>
    0x2249879: lea    rdi,[rbx+0x18]
    0x224987d: call   1fb5400 <std::__1::__vector_base<GameCore::Definition::DealItem*, std::__1::allocator<GameCore::Definition::DealItem*> >::~__vector_base()@plt>
    0x2249882: mov    rdi,rbx
    0x2249885: pop    rbx
    0x2249886: jmp    1fb5400 <std::__1::__vector_base<GameCore::Definition::DealItem*, std::__1::allocator<GameCore::Definition::DealItem*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2249870";
}
// XP2 pending 0x229f640
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>::clear() {
    /* XP2 assembly
    0x229f640: push   r15
    0x229f642: push   r14
    0x229f644: push   rbx
    0x229f645: mov    r14,rdi
    0x229f648: mov    rbx,QWORD PTR [r14]
    0x229f64b: mov    r15,QWORD PTR [r14+0x8]
    0x229f64f: cmp    rbx,r15
    0x229f652: je     229f677
    0x229f654: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229f660: mov    rdi,QWORD PTR [rbx]
    0x229f663: test   rdi,rdi
    0x229f666: je     229f66e
    0x229f668: mov    rax,QWORD PTR [rdi]
    0x229f66b: call   QWORD PTR [rax+0x8]
    0x229f66e: add    rbx,0x8
    0x229f672: cmp    r15,rbx
    0x229f675: jne    229f660
    0x229f677: mov    rax,QWORD PTR [r14]
    0x229f67a: mov    rcx,QWORD PTR [r14+0x18]
    0x229f67e: mov    QWORD PTR [r14+0x8],rax
    0x229f682: mov    QWORD PTR [r14+0x20],rcx
    0x229f686: pop    rbx
    0x229f687: pop    r14
    0x229f689: pop    r15
    0x229f68b: ret
    */
    throw "TODO: reconstruct 0x229f640";
}
// XP2 pending 0x22bb290
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22bb290: push   r14
    0x22bb292: push   rbx
    0x22bb293: push   rax
    0x22bb294: mov    rbx,rdi
    0x22bb297: mov    r14d,esi
    0x22bb29a: mov    rsi,r14
    0x22bb29d: call   1e3b440 <std::__1::vector<GameCore::Definition::DealItem*, std::__1::allocator<GameCore::Definition::DealItem*> >::reserve(unsigned long)@plt>
    0x22bb2a2: add    rbx,0x18
    0x22bb2a6: mov    rdi,rbx
    0x22bb2a9: mov    rsi,r14
    0x22bb2ac: add    rsp,0x8
    0x22bb2b0: pop    rbx
    0x22bb2b1: pop    r14
    0x22bb2b3: jmp    1e3b440 <std::__1::vector<GameCore::Definition::DealItem*, std::__1::allocator<GameCore::Definition::DealItem*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22bb290";
}
// XP2 pending 0x22bb2e0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>::push_back(GameCore::Definition::DealItem * value) {
    /* XP2 assembly
    0x22bb2e0: push   r14
    0x22bb2e2: push   rbx
    0x22bb2e3: push   rax
    0x22bb2e4: mov    rbx,rdi
    0x22bb2e7: mov    QWORD PTR [rsp],rsi
    0x22bb2eb: test   rsi,rsi
    0x22bb2ee: je     22bb338
    0x22bb2f0: mov    rax,QWORD PTR [rbx+0x8]
    0x22bb2f4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22bb2f8: jae    22bb308
    0x22bb2fa: mov    rcx,QWORD PTR [rsp]
    0x22bb2fe: mov    QWORD PTR [rax],rcx
    0x22bb301: add    QWORD PTR [rbx+0x8],0x8
    0x22bb306: jmp    22bb313
    0x22bb308: mov    rsi,rsp
    0x22bb30b: mov    rdi,rbx
    0x22bb30e: call   1ea8700 <void std::__1::vector<GameCore::Definition::DealItem*, std::__1::allocator<GameCore::Definition::DealItem*> >::__emplace_back_slow_path<GameCore::Definition::DealItem*&>(GameCore::Definition::DealItem*&)@plt>
    0x22bb313: mov    rdi,QWORD PTR [rbx+0x18]
    0x22bb317: mov    rsi,QWORD PTR [rbx+0x20]
    0x22bb31b: lea    rbx,[rbx+0x18]
    0x22bb31f: mov    r14,rsp
    0x22bb322: mov    rdx,r14
    0x22bb325: call   1fb6030 <std::__1::__wrap_iter<GameCore::Definition::DealItem**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::DealItem**>, GameCore::Definition::DealItem*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>::push_back(GameCore::Definition::DealItem*)::{lambda(GameCore::Definition::DealItem const*, GameCore::Definition::DealItem const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::DealItem**>, std::__1::__wrap_iter<GameCore::Definition::DealItem**>, GameCore::Definition::DealItem* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>::push_back(GameCore::Definition::DealItem*)::{lambda(GameCore::Definition::DealItem const*, GameCore::Definition::DealItem const*)#1})@plt>
    0x22bb32a: mov    rdi,rbx
    0x22bb32d: mov    rsi,rax
    0x22bb330: mov    rdx,r14
    0x22bb333: call   1f517c0 <std::__1::__wrap_iter<GameCore::Definition::DealItem**> std::__1::vector<GameCore::Definition::DealItem*, std::__1::allocator<GameCore::Definition::DealItem*> >::emplace<GameCore::Definition::DealItem*&>(std::__1::__wrap_iter<GameCore::Definition::DealItem* const*>, GameCore::Definition::DealItem*&)@plt>
    0x22bb338: add    rsp,0x8
    0x22bb33c: pop    rbx
    0x22bb33d: pop    r14
    0x22bb33f: ret
    */
    throw "TODO: reconstruct 0x22bb2e0";
}
// XP2 pending 0x231b5e0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>::begin() {
    /* XP2 assembly
    0x231b5e0: mov    rax,QWORD PTR [rdi]
    0x231b5e3: ret
    */
    throw "TODO: reconstruct 0x231b5e0";
}
// XP2 pending 0x231b5f0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>::end() {
    /* XP2 assembly
    0x231b5f0: mov    rax,QWORD PTR [rdi+0x8]
    0x231b5f4: ret
    */
    throw "TODO: reconstruct 0x231b5f0";
}
// XP2 pending 0x2c85310
const GameCore::Definition::DealItem * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>::At(uint32_t index) const {
    /* XP2 assembly
    0x2c85310: mov    eax,esi
    0x2c85312: mov    rcx,QWORD PTR [rdi+0x8]
    0x2c85316: sub    rcx,QWORD PTR [rdi]
    0x2c85319: sar    rcx,0x3
    0x2c8531d: cmp    rcx,rax
    0x2c85320: jbe    2c8532a
    0x2c85322: mov    rcx,QWORD PTR [rdi]
    0x2c85325: mov    rax,QWORD PTR [rcx+rax*8]
    0x2c85329: ret
    0x2c8532a: xor    eax,eax
    0x2c8532c: ret
    */
    throw "TODO: reconstruct 0x2c85310";
}
// XP2 pending 0x22bb2d0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>::size() const {
    /* XP2 assembly
    0x22bb2d0: mov    rax,QWORD PTR [rdi+0x8]
    0x22bb2d4: sub    rax,QWORD PTR [rdi]
    0x22bb2d7: shr    rax,0x3
    0x22bb2db: ret
    */
    throw "TODO: reconstruct 0x22bb2d0";
}
// XP2 pending 0x2c836c0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>::GetCount() const {
    /* XP2 assembly
    0x2c836c0: jmp    1ed8010 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>::size() const@plt>
    */
    throw "TODO: reconstruct 0x2c836c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>
// XP2 pending 0x22467f0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22467f0: xorps  xmm0,xmm0
    0x22467f3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x22467f7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x22467fb: movups XMMWORD PTR [rdi],xmm0
    0x22467fe: ret
    */
    throw "TODO: reconstruct 0x22467f0";
}
// XP2 pending 0x2249830
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2249830: push   rbx
    0x2249831: mov    rbx,rdi
    0x2249834: call   1e450e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>::clear()@plt>
    0x2249839: lea    rdi,[rbx+0x18]
    0x224983d: call   1f62a50 <std::__1::__vector_base<GameCore::Definition::DeforestationEffect*, std::__1::allocator<GameCore::Definition::DeforestationEffect*> >::~__vector_base()@plt>
    0x2249842: mov    rdi,rbx
    0x2249845: pop    rbx
    0x2249846: jmp    1f62a50 <std::__1::__vector_base<GameCore::Definition::DeforestationEffect*, std::__1::allocator<GameCore::Definition::DeforestationEffect*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2249830";
}
// XP2 pending 0x229f720
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>::clear() {
    /* XP2 assembly
    0x229f720: push   r15
    0x229f722: push   r14
    0x229f724: push   rbx
    0x229f725: mov    r14,rdi
    0x229f728: mov    rbx,QWORD PTR [r14]
    0x229f72b: mov    r15,QWORD PTR [r14+0x8]
    0x229f72f: cmp    rbx,r15
    0x229f732: je     229f757
    0x229f734: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229f740: mov    rdi,QWORD PTR [rbx]
    0x229f743: test   rdi,rdi
    0x229f746: je     229f74e
    0x229f748: mov    rax,QWORD PTR [rdi]
    0x229f74b: call   QWORD PTR [rax+0x8]
    0x229f74e: add    rbx,0x8
    0x229f752: cmp    r15,rbx
    0x229f755: jne    229f740
    0x229f757: mov    rax,QWORD PTR [r14]
    0x229f75a: mov    rcx,QWORD PTR [r14+0x18]
    0x229f75e: mov    QWORD PTR [r14+0x8],rax
    0x229f762: mov    QWORD PTR [r14+0x20],rcx
    0x229f766: pop    rbx
    0x229f767: pop    r14
    0x229f769: pop    r15
    0x229f76b: ret
    */
    throw "TODO: reconstruct 0x229f720";
}
// XP2 pending 0x22bc2f0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22bc2f0: push   r14
    0x22bc2f2: push   rbx
    0x22bc2f3: push   rax
    0x22bc2f4: mov    rbx,rdi
    0x22bc2f7: mov    r14d,esi
    0x22bc2fa: mov    rsi,r14
    0x22bc2fd: call   1f5b710 <std::__1::vector<GameCore::Definition::DeforestationEffect*, std::__1::allocator<GameCore::Definition::DeforestationEffect*> >::reserve(unsigned long)@plt>
    0x22bc302: add    rbx,0x18
    0x22bc306: mov    rdi,rbx
    0x22bc309: mov    rsi,r14
    0x22bc30c: add    rsp,0x8
    0x22bc310: pop    rbx
    0x22bc311: pop    r14
    0x22bc313: jmp    1f5b710 <std::__1::vector<GameCore::Definition::DeforestationEffect*, std::__1::allocator<GameCore::Definition::DeforestationEffect*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22bc2f0";
}
// XP2 pending 0x22bc340
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>::push_back(GameCore::Definition::DeforestationEffect * value) {
    /* XP2 assembly
    0x22bc340: push   r14
    0x22bc342: push   rbx
    0x22bc343: push   rax
    0x22bc344: mov    rbx,rdi
    0x22bc347: mov    QWORD PTR [rsp],rsi
    0x22bc34b: test   rsi,rsi
    0x22bc34e: je     22bc398
    0x22bc350: mov    rax,QWORD PTR [rbx+0x8]
    0x22bc354: cmp    rax,QWORD PTR [rbx+0x10]
    0x22bc358: jae    22bc368
    0x22bc35a: mov    rcx,QWORD PTR [rsp]
    0x22bc35e: mov    QWORD PTR [rax],rcx
    0x22bc361: add    QWORD PTR [rbx+0x8],0x8
    0x22bc366: jmp    22bc373
    0x22bc368: mov    rsi,rsp
    0x22bc36b: mov    rdi,rbx
    0x22bc36e: call   1f0f420 <void std::__1::vector<GameCore::Definition::DeforestationEffect*, std::__1::allocator<GameCore::Definition::DeforestationEffect*> >::__emplace_back_slow_path<GameCore::Definition::DeforestationEffect*&>(GameCore::Definition::DeforestationEffect*&)@plt>
    0x22bc373: mov    rdi,QWORD PTR [rbx+0x18]
    0x22bc377: mov    rsi,QWORD PTR [rbx+0x20]
    0x22bc37b: lea    rbx,[rbx+0x18]
    0x22bc37f: mov    r14,rsp
    0x22bc382: mov    rdx,r14
    0x22bc385: call   1f2aad0 <std::__1::__wrap_iter<GameCore::Definition::DeforestationEffect**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::DeforestationEffect**>, GameCore::Definition::DeforestationEffect*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>::push_back(GameCore::Definition::DeforestationEffect*)::{lambda(GameCore::Definition::DeforestationEffect const*, GameCore::Definition::DeforestationEffect const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::DeforestationEffect**>, std::__1::__wrap_iter<GameCore::Definition::DeforestationEffect**>, GameCore::Definition::DeforestationEffect* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>::push_back(GameCore::Definition::DeforestationEffect*)::{lambda(GameCore::Definition::DeforestationEffect const*, GameCore::Definition::DeforestationEffect const*)#1})@plt>
    0x22bc38a: mov    rdi,rbx
    0x22bc38d: mov    rsi,rax
    0x22bc390: mov    rdx,r14
    0x22bc393: call   1f66f80 <std::__1::__wrap_iter<GameCore::Definition::DeforestationEffect**> std::__1::vector<GameCore::Definition::DeforestationEffect*, std::__1::allocator<GameCore::Definition::DeforestationEffect*> >::emplace<GameCore::Definition::DeforestationEffect*&>(std::__1::__wrap_iter<GameCore::Definition::DeforestationEffect* const*>, GameCore::Definition::DeforestationEffect*&)@plt>
    0x22bc398: add    rsp,0x8
    0x22bc39c: pop    rbx
    0x22bc39d: pop    r14
    0x22bc39f: ret
    */
    throw "TODO: reconstruct 0x22bc340";
}
// XP2 pending 0x231b6a0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>::begin() {
    /* XP2 assembly
    0x231b6a0: mov    rax,QWORD PTR [rdi]
    0x231b6a3: ret
    */
    throw "TODO: reconstruct 0x231b6a0";
}
// XP2 pending 0x29743b0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>::begin() const {
    /* XP2 assembly
    0x29743b0: mov    rax,QWORD PTR [rdi]
    0x29743b3: ret
    */
    throw "TODO: reconstruct 0x29743b0";
}
// XP2 pending 0x231b6b0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>::end() {
    /* XP2 assembly
    0x231b6b0: mov    rax,QWORD PTR [rdi+0x8]
    0x231b6b4: ret
    */
    throw "TODO: reconstruct 0x231b6b0";
}
// XP2 pending 0x29743c0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>::end() const {
    /* XP2 assembly
    0x29743c0: mov    rax,QWORD PTR [rdi+0x8]
    0x29743c4: ret
    */
    throw "TODO: reconstruct 0x29743c0";
}
// XP2 pending 0x295e5b0
const GameCore::Definition::DeforestationEffect * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>::At(uint32_t index) const {
    /* XP2 assembly
    0x295e5b0: mov    eax,esi
    0x295e5b2: mov    rcx,QWORD PTR [rdi+0x8]
    0x295e5b6: sub    rcx,QWORD PTR [rdi]
    0x295e5b9: sar    rcx,0x3
    0x295e5bd: cmp    rcx,rax
    0x295e5c0: jbe    295e5ca
    0x295e5c2: mov    rcx,QWORD PTR [rdi]
    0x295e5c5: mov    rax,QWORD PTR [rcx+rax*8]
    0x295e5c9: ret
    0x295e5ca: xor    eax,eax
    0x295e5cc: ret
    */
    throw "TODO: reconstruct 0x295e5b0";
}
// XP2 pending 0x295e5d0
const GameCore::Definition::DeforestationEffect * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>::Find(uint32_t uiHashOrIndex) const {
    /* XP2 assembly
    0x295e5d0: push   r15
    0x295e5d2: push   r14
    0x295e5d4: push   rbx
    0x295e5d5: sub    rsp,0x10
    0x295e5d9: mov    r14,rdi
    0x295e5dc: mov    DWORD PTR [rsp+0xc],esi
    0x295e5e0: mov    ebx,esi
    0x295e5e2: mov    rax,QWORD PTR [r14+0x8]
    0x295e5e6: sub    rax,QWORD PTR [r14]
    0x295e5e9: sar    rax,0x3
    0x295e5ed: cmp    rax,rbx
    0x295e5f0: jbe    295e5fb
    0x295e5f2: shl    rbx,0x3
    0x295e5f6: add    rbx,QWORD PTR [r14]
    0x295e5f9: jmp    295e62c
    0x295e5fb: mov    rdi,QWORD PTR [r14+0x18]
    0x295e5ff: mov    rsi,QWORD PTR [r14+0x20]
    0x295e603: lea    r15,[rsp+0xc]
    0x295e608: mov    rdx,r15
    0x295e60b: call   1e25f30 <std::__1::__wrap_iter<GameCore::Definition::DeforestationEffect* const*> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::DeforestationEffect* const*>, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>::Find(unsigned int) const::{lambda(GameCore::Definition::DeforestationEffect const*, unsigned int)#1}>(std::__1::__wrap_iter<GameCore::Definition::DeforestationEffect* const*>, std::__1::__wrap_iter<GameCore::Definition::DeforestationEffect* const*>, unsigned int const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>::Find(unsigned int) const::{lambda(GameCore::Definition::DeforestationEffect const*, unsigned int)#1})@plt>
    0x295e610: mov    rbx,rax
    0x295e613: mov    rsi,QWORD PTR [r14+0x20]
    0x295e617: lea    rcx,[rsp+0x8]
    0x295e61c: mov    rdi,rbx
    0x295e61f: mov    rdx,r15
    0x295e622: call   1e03620 <std::__1::__wrap_iter<GameCore::Definition::DeforestationEffect* const*> std::__1::__upper_bound<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>::Find(unsigned int) const::{lambda(unsigned int, GameCore::Definition::DeforestationEffect const*)#1}&, std::__1::__wrap_iter<GameCore::Definition::DeforestationEffect* const*>, unsigned int>(std::__1::__wrap_iter<GameCore::Definition::DeforestationEffect* const*>, std::__1::__wrap_iter<GameCore::Definition::DeforestationEffect* const*>, unsigned int const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>::Find(unsigned int) const::{lambda(unsigned int, GameCore::Definition::DeforestationEffect const*)#1}&)@plt>
    0x295e627: cmp    rbx,rax
    0x295e62a: je     295e631
    0x295e62c: mov    rax,QWORD PTR [rbx]
    0x295e62f: jmp    295e633
    0x295e631: xor    eax,eax
    0x295e633: add    rsp,0x10
    0x295e637: pop    rbx
    0x295e638: pop    r14
    0x295e63a: pop    r15
    0x295e63c: ret
    */
    throw "TODO: reconstruct 0x295e5d0";
}
// XP2 pending 0x22bc330
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>::size() const {
    /* XP2 assembly
    0x22bc330: mov    rax,QWORD PTR [rdi+0x8]
    0x22bc334: sub    rax,QWORD PTR [rdi]
    0x22bc337: shr    rax,0x3
    0x22bc33b: ret
    */
    throw "TODO: reconstruct 0x22bc330";
}
// XP2 pending 0x295e5a0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>::GetCount() const {
    /* XP2 assembly
    0x295e5a0: jmp    1f51ca0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>::size() const@plt>
    */
    throw "TODO: reconstruct 0x295e5a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>
// XP2 pending 0x2246800
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246800: xorps  xmm0,xmm0
    0x2246803: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246807: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224680b: movups XMMWORD PTR [rdi],xmm0
    0x224680e: ret
    */
    throw "TODO: reconstruct 0x2246800";
}
// XP2 pending 0x2249810
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2249810: push   rbx
    0x2249811: mov    rbx,rdi
    0x2249814: call   1ea37e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>::clear()@plt>
    0x2249819: lea    rdi,[rbx+0x18]
    0x224981d: call   1fb68b0 <std::__1::__vector_base<GameCore::Definition::DeforestationLevel*, std::__1::allocator<GameCore::Definition::DeforestationLevel*> >::~__vector_base()@plt>
    0x2249822: mov    rdi,rbx
    0x2249825: pop    rbx
    0x2249826: jmp    1fb68b0 <std::__1::__vector_base<GameCore::Definition::DeforestationLevel*, std::__1::allocator<GameCore::Definition::DeforestationLevel*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2249810";
}
// XP2 pending 0x229f790
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>::clear() {
    /* XP2 assembly
    0x229f790: push   r15
    0x229f792: push   r14
    0x229f794: push   rbx
    0x229f795: mov    r14,rdi
    0x229f798: mov    rbx,QWORD PTR [r14]
    0x229f79b: mov    r15,QWORD PTR [r14+0x8]
    0x229f79f: cmp    rbx,r15
    0x229f7a2: je     229f7c7
    0x229f7a4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229f7b0: mov    rdi,QWORD PTR [rbx]
    0x229f7b3: test   rdi,rdi
    0x229f7b6: je     229f7be
    0x229f7b8: mov    rax,QWORD PTR [rdi]
    0x229f7bb: call   QWORD PTR [rax+0x8]
    0x229f7be: add    rbx,0x8
    0x229f7c2: cmp    r15,rbx
    0x229f7c5: jne    229f7b0
    0x229f7c7: mov    rax,QWORD PTR [r14]
    0x229f7ca: mov    rcx,QWORD PTR [r14+0x18]
    0x229f7ce: mov    QWORD PTR [r14+0x8],rax
    0x229f7d2: mov    QWORD PTR [r14+0x20],rcx
    0x229f7d6: pop    rbx
    0x229f7d7: pop    r14
    0x229f7d9: pop    r15
    0x229f7db: ret
    */
    throw "TODO: reconstruct 0x229f790";
}
// XP2 pending 0x22bcb20
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22bcb20: push   r14
    0x22bcb22: push   rbx
    0x22bcb23: push   rax
    0x22bcb24: mov    rbx,rdi
    0x22bcb27: mov    r14d,esi
    0x22bcb2a: mov    rsi,r14
    0x22bcb2d: call   1efdce0 <std::__1::vector<GameCore::Definition::DeforestationLevel*, std::__1::allocator<GameCore::Definition::DeforestationLevel*> >::reserve(unsigned long)@plt>
    0x22bcb32: add    rbx,0x18
    0x22bcb36: mov    rdi,rbx
    0x22bcb39: mov    rsi,r14
    0x22bcb3c: add    rsp,0x8
    0x22bcb40: pop    rbx
    0x22bcb41: pop    r14
    0x22bcb43: jmp    1efdce0 <std::__1::vector<GameCore::Definition::DeforestationLevel*, std::__1::allocator<GameCore::Definition::DeforestationLevel*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22bcb20";
}
// XP2 pending 0x22bcb70
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>::push_back(GameCore::Definition::DeforestationLevel * value) {
    /* XP2 assembly
    0x22bcb70: push   r14
    0x22bcb72: push   rbx
    0x22bcb73: push   rax
    0x22bcb74: mov    rbx,rdi
    0x22bcb77: mov    QWORD PTR [rsp],rsi
    0x22bcb7b: test   rsi,rsi
    0x22bcb7e: je     22bcbc8
    0x22bcb80: mov    rax,QWORD PTR [rbx+0x8]
    0x22bcb84: cmp    rax,QWORD PTR [rbx+0x10]
    0x22bcb88: jae    22bcb98
    0x22bcb8a: mov    rcx,QWORD PTR [rsp]
    0x22bcb8e: mov    QWORD PTR [rax],rcx
    0x22bcb91: add    QWORD PTR [rbx+0x8],0x8
    0x22bcb96: jmp    22bcba3
    0x22bcb98: mov    rsi,rsp
    0x22bcb9b: mov    rdi,rbx
    0x22bcb9e: call   1eeca90 <void std::__1::vector<GameCore::Definition::DeforestationLevel*, std::__1::allocator<GameCore::Definition::DeforestationLevel*> >::__emplace_back_slow_path<GameCore::Definition::DeforestationLevel*&>(GameCore::Definition::DeforestationLevel*&)@plt>
    0x22bcba3: mov    rdi,QWORD PTR [rbx+0x18]
    0x22bcba7: mov    rsi,QWORD PTR [rbx+0x20]
    0x22bcbab: lea    rbx,[rbx+0x18]
    0x22bcbaf: mov    r14,rsp
    0x22bcbb2: mov    rdx,r14
    0x22bcbb5: call   1fa4990 <std::__1::__wrap_iter<GameCore::Definition::DeforestationLevel**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::DeforestationLevel**>, GameCore::Definition::DeforestationLevel*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>::push_back(GameCore::Definition::DeforestationLevel*)::{lambda(GameCore::Definition::DeforestationLevel const*, GameCore::Definition::DeforestationLevel const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::DeforestationLevel**>, std::__1::__wrap_iter<GameCore::Definition::DeforestationLevel**>, GameCore::Definition::DeforestationLevel* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>::push_back(GameCore::Definition::DeforestationLevel*)::{lambda(GameCore::Definition::DeforestationLevel const*, GameCore::Definition::DeforestationLevel const*)#1})@plt>
    0x22bcbba: mov    rdi,rbx
    0x22bcbbd: mov    rsi,rax
    0x22bcbc0: mov    rdx,r14
    0x22bcbc3: call   1f1f320 <std::__1::__wrap_iter<GameCore::Definition::DeforestationLevel**> std::__1::vector<GameCore::Definition::DeforestationLevel*, std::__1::allocator<GameCore::Definition::DeforestationLevel*> >::emplace<GameCore::Definition::DeforestationLevel*&>(std::__1::__wrap_iter<GameCore::Definition::DeforestationLevel* const*>, GameCore::Definition::DeforestationLevel*&)@plt>
    0x22bcbc8: add    rsp,0x8
    0x22bcbcc: pop    rbx
    0x22bcbcd: pop    r14
    0x22bcbcf: ret
    */
    throw "TODO: reconstruct 0x22bcb70";
}
// XP2 pending 0x231b700
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>::begin() {
    /* XP2 assembly
    0x231b700: mov    rax,QWORD PTR [rdi]
    0x231b703: ret
    */
    throw "TODO: reconstruct 0x231b700";
}
// XP2 pending 0x29744e0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>::begin() const {
    /* XP2 assembly
    0x29744e0: mov    rax,QWORD PTR [rdi]
    0x29744e3: ret
    */
    throw "TODO: reconstruct 0x29744e0";
}
// XP2 pending 0x231b710
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>::end() {
    /* XP2 assembly
    0x231b710: mov    rax,QWORD PTR [rdi+0x8]
    0x231b714: ret
    */
    throw "TODO: reconstruct 0x231b710";
}
// XP2 pending 0x29744f0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>::end() const {
    /* XP2 assembly
    0x29744f0: mov    rax,QWORD PTR [rdi+0x8]
    0x29744f4: ret
    */
    throw "TODO: reconstruct 0x29744f0";
}
// XP2 pending 0x295e390
const GameCore::Definition::DeforestationLevel * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>::At(uint32_t index) const {
    /* XP2 assembly
    0x295e390: mov    eax,esi
    0x295e392: mov    rcx,QWORD PTR [rdi+0x8]
    0x295e396: sub    rcx,QWORD PTR [rdi]
    0x295e399: sar    rcx,0x3
    0x295e39d: cmp    rcx,rax
    0x295e3a0: jbe    295e3aa
    0x295e3a2: mov    rcx,QWORD PTR [rdi]
    0x295e3a5: mov    rax,QWORD PTR [rcx+rax*8]
    0x295e3a9: ret
    0x295e3aa: xor    eax,eax
    0x295e3ac: ret
    */
    throw "TODO: reconstruct 0x295e390";
}
// XP2 pending 0x295e3b0
const GameCore::Definition::DeforestationLevel * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>::Find(uint32_t uiHashOrIndex) const {
    /* XP2 assembly
    0x295e3b0: push   r15
    0x295e3b2: push   r14
    0x295e3b4: push   rbx
    0x295e3b5: sub    rsp,0x10
    0x295e3b9: mov    r14,rdi
    0x295e3bc: mov    DWORD PTR [rsp+0xc],esi
    0x295e3c0: mov    ebx,esi
    0x295e3c2: mov    rax,QWORD PTR [r14+0x8]
    0x295e3c6: sub    rax,QWORD PTR [r14]
    0x295e3c9: sar    rax,0x3
    0x295e3cd: cmp    rax,rbx
    0x295e3d0: jbe    295e3db
    0x295e3d2: shl    rbx,0x3
    0x295e3d6: add    rbx,QWORD PTR [r14]
    0x295e3d9: jmp    295e40c
    0x295e3db: mov    rdi,QWORD PTR [r14+0x18]
    0x295e3df: mov    rsi,QWORD PTR [r14+0x20]
    0x295e3e3: lea    r15,[rsp+0xc]
    0x295e3e8: mov    rdx,r15
    0x295e3eb: call   1faa7d0 <std::__1::__wrap_iter<GameCore::Definition::DeforestationLevel* const*> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::DeforestationLevel* const*>, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>::Find(unsigned int) const::{lambda(GameCore::Definition::DeforestationLevel const*, unsigned int)#1}>(std::__1::__wrap_iter<GameCore::Definition::DeforestationLevel* const*>, std::__1::__wrap_iter<GameCore::Definition::DeforestationLevel* const*>, unsigned int const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>::Find(unsigned int) const::{lambda(GameCore::Definition::DeforestationLevel const*, unsigned int)#1})@plt>
    0x295e3f0: mov    rbx,rax
    0x295e3f3: mov    rsi,QWORD PTR [r14+0x20]
    0x295e3f7: lea    rcx,[rsp+0x8]
    0x295e3fc: mov    rdi,rbx
    0x295e3ff: mov    rdx,r15
    0x295e402: call   1f10690 <std::__1::__wrap_iter<GameCore::Definition::DeforestationLevel* const*> std::__1::__upper_bound<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>::Find(unsigned int) const::{lambda(unsigned int, GameCore::Definition::DeforestationLevel const*)#1}&, std::__1::__wrap_iter<GameCore::Definition::DeforestationLevel* const*>, unsigned int>(std::__1::__wrap_iter<GameCore::Definition::DeforestationLevel* const*>, std::__1::__wrap_iter<GameCore::Definition::DeforestationLevel* const*>, unsigned int const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>::Find(unsigned int) const::{lambda(unsigned int, GameCore::Definition::DeforestationLevel const*)#1}&)@plt>
    0x295e407: cmp    rbx,rax
    0x295e40a: je     295e411
    0x295e40c: mov    rax,QWORD PTR [rbx]
    0x295e40f: jmp    295e413
    0x295e411: xor    eax,eax
    0x295e413: add    rsp,0x10
    0x295e417: pop    rbx
    0x295e418: pop    r14
    0x295e41a: pop    r15
    0x295e41c: ret
    */
    throw "TODO: reconstruct 0x295e3b0";
}
// XP2 pending 0x22bcb60
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>::size() const {
    /* XP2 assembly
    0x22bcb60: mov    rax,QWORD PTR [rdi+0x8]
    0x22bcb64: sub    rax,QWORD PTR [rdi]
    0x22bcb67: shr    rax,0x3
    0x22bcb6b: ret
    */
    throw "TODO: reconstruct 0x22bcb60";
}
// XP2 pending 0x295e380
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>::GetCount() const {
    /* XP2 assembly
    0x295e380: jmp    1e5e6d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>::size() const@plt>
    */
    throw "TODO: reconstruct 0x295e380";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>
// XP2 pending 0x2246810
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246810: xorps  xmm0,xmm0
    0x2246813: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246817: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224681b: movups XMMWORD PTR [rdi],xmm0
    0x224681e: ret
    */
    throw "TODO: reconstruct 0x2246810";
}
// XP2 pending 0x22497f0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22497f0: push   rbx
    0x22497f1: mov    rbx,rdi
    0x22497f4: call   1e6f870 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::clear()@plt>
    0x22497f9: lea    rdi,[rbx+0x18]
    0x22497fd: call   1ecf100 <std::__1::__vector_base<GameCore::Definition::Difficulty*, std::__1::allocator<GameCore::Definition::Difficulty*> >::~__vector_base()@plt>
    0x2249802: mov    rdi,rbx
    0x2249805: pop    rbx
    0x2249806: jmp    1ecf100 <std::__1::__vector_base<GameCore::Definition::Difficulty*, std::__1::allocator<GameCore::Definition::Difficulty*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x22497f0";
}
// XP2 pending 0x229f800
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::clear() {
    /* XP2 assembly
    0x229f800: push   r15
    0x229f802: push   r14
    0x229f804: push   rbx
    0x229f805: mov    r14,rdi
    0x229f808: mov    rbx,QWORD PTR [r14]
    0x229f80b: mov    r15,QWORD PTR [r14+0x8]
    0x229f80f: cmp    rbx,r15
    0x229f812: je     229f837
    0x229f814: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229f820: mov    rdi,QWORD PTR [rbx]
    0x229f823: test   rdi,rdi
    0x229f826: je     229f82e
    0x229f828: mov    rax,QWORD PTR [rdi]
    0x229f82b: call   QWORD PTR [rax+0x8]
    0x229f82e: add    rbx,0x8
    0x229f832: cmp    r15,rbx
    0x229f835: jne    229f820
    0x229f837: mov    rax,QWORD PTR [r14]
    0x229f83a: mov    rcx,QWORD PTR [r14+0x18]
    0x229f83e: mov    QWORD PTR [r14+0x8],rax
    0x229f842: mov    QWORD PTR [r14+0x20],rcx
    0x229f846: pop    rbx
    0x229f847: pop    r14
    0x229f849: pop    r15
    0x229f84b: ret
    */
    throw "TODO: reconstruct 0x229f800";
}
// XP2 pending 0x22bd350
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22bd350: push   r14
    0x22bd352: push   rbx
    0x22bd353: push   rax
    0x22bd354: mov    rbx,rdi
    0x22bd357: mov    r14d,esi
    0x22bd35a: mov    rsi,r14
    0x22bd35d: call   1f92630 <std::__1::vector<GameCore::Definition::Difficulty*, std::__1::allocator<GameCore::Definition::Difficulty*> >::reserve(unsigned long)@plt>
    0x22bd362: add    rbx,0x18
    0x22bd366: mov    rdi,rbx
    0x22bd369: mov    rsi,r14
    0x22bd36c: add    rsp,0x8
    0x22bd370: pop    rbx
    0x22bd371: pop    r14
    0x22bd373: jmp    1f92630 <std::__1::vector<GameCore::Definition::Difficulty*, std::__1::allocator<GameCore::Definition::Difficulty*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22bd350";
}
// XP2 pending 0x22bd390
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::push_back(GameCore::Definition::Difficulty * value) {
    /* XP2 assembly
    0x22bd390: push   r14
    0x22bd392: push   rbx
    0x22bd393: push   rax
    0x22bd394: mov    rbx,rdi
    0x22bd397: mov    QWORD PTR [rsp],rsi
    0x22bd39b: test   rsi,rsi
    0x22bd39e: je     22bd3e8
    0x22bd3a0: mov    rax,QWORD PTR [rbx+0x8]
    0x22bd3a4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22bd3a8: jae    22bd3b8
    0x22bd3aa: mov    rcx,QWORD PTR [rsp]
    0x22bd3ae: mov    QWORD PTR [rax],rcx
    0x22bd3b1: add    QWORD PTR [rbx+0x8],0x8
    0x22bd3b6: jmp    22bd3c3
    0x22bd3b8: mov    rsi,rsp
    0x22bd3bb: mov    rdi,rbx
    0x22bd3be: call   1ec1c10 <void std::__1::vector<GameCore::Definition::Difficulty*, std::__1::allocator<GameCore::Definition::Difficulty*> >::__emplace_back_slow_path<GameCore::Definition::Difficulty*&>(GameCore::Definition::Difficulty*&)@plt>
    0x22bd3c3: mov    rdi,QWORD PTR [rbx+0x18]
    0x22bd3c7: mov    rsi,QWORD PTR [rbx+0x20]
    0x22bd3cb: lea    rbx,[rbx+0x18]
    0x22bd3cf: mov    r14,rsp
    0x22bd3d2: mov    rdx,r14
    0x22bd3d5: call   1fab460 <std::__1::__wrap_iter<GameCore::Definition::Difficulty**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Difficulty**>, GameCore::Definition::Difficulty*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::push_back(GameCore::Definition::Difficulty*)::{lambda(GameCore::Definition::Difficulty const*, GameCore::Definition::Difficulty const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Difficulty**>, std::__1::__wrap_iter<GameCore::Definition::Difficulty**>, GameCore::Definition::Difficulty* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::push_back(GameCore::Definition::Difficulty*)::{lambda(GameCore::Definition::Difficulty const*, GameCore::Definition::Difficulty const*)#1})@plt>
    0x22bd3da: mov    rdi,rbx
    0x22bd3dd: mov    rsi,rax
    0x22bd3e0: mov    rdx,r14
    0x22bd3e3: call   1e188c0 <std::__1::__wrap_iter<GameCore::Definition::Difficulty**> std::__1::vector<GameCore::Definition::Difficulty*, std::__1::allocator<GameCore::Definition::Difficulty*> >::emplace<GameCore::Definition::Difficulty*&>(std::__1::__wrap_iter<GameCore::Definition::Difficulty* const*>, GameCore::Definition::Difficulty*&)@plt>
    0x22bd3e8: add    rsp,0x8
    0x22bd3ec: pop    rbx
    0x22bd3ed: pop    r14
    0x22bd3ef: ret
    */
    throw "TODO: reconstruct 0x22bd390";
}
// XP2 pending 0x231b760
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::begin() {
    /* XP2 assembly
    0x231b760: mov    rax,QWORD PTR [rdi]
    0x231b763: ret
    */
    throw "TODO: reconstruct 0x231b760";
}
// XP2 pending 0x251e520
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::begin() const {
    /* XP2 assembly
    0x251e520: mov    rax,QWORD PTR [rdi]
    0x251e523: ret
    */
    throw "TODO: reconstruct 0x251e520";
}
// XP2 pending 0x231b770
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::end() {
    /* XP2 assembly
    0x231b770: mov    rax,QWORD PTR [rdi+0x8]
    0x231b774: ret
    */
    throw "TODO: reconstruct 0x231b770";
}
// XP2 pending 0x251e530
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::end() const {
    /* XP2 assembly
    0x251e530: mov    rax,QWORD PTR [rdi+0x8]
    0x251e534: ret
    */
    throw "TODO: reconstruct 0x251e530";
}
// XP2 pending 0x2282ef0
const GameCore::Definition::Difficulty * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2282ef0: push   rbp
    0x2282ef1: push   r15
    0x2282ef3: push   r14
    0x2282ef5: push   rbx
    0x2282ef6: push   rax
    0x2282ef7: mov    r15d,esi
    0x2282efa: mov    rbx,QWORD PTR [rdi]
    0x2282efd: mov    rbp,QWORD PTR [rdi+0x8]
    0x2282f01: xor    r14d,r14d
    0x2282f04: cmp    rbx,rbp
    0x2282f07: je     2282f2b
    0x2282f09: nop    DWORD PTR [rax+0x0]
    0x2282f10: mov    rdi,QWORD PTR [rbx]
    0x2282f13: call   1ec3a10 <GameCore::Definition::Difficulty::GetDatabaseRowId() const@plt>
    0x2282f18: cmp    eax,r15d
    0x2282f1b: je     2282f28
    0x2282f1d: add    rbx,0x8
    0x2282f21: cmp    rbp,rbx
    0x2282f24: jne    2282f10
    0x2282f26: jmp    2282f2b
    0x2282f28: mov    r14,QWORD PTR [rbx]
    0x2282f2b: mov    rax,r14
    0x2282f2e: add    rsp,0x8
    0x2282f32: pop    rbx
    0x2282f33: pop    r14
    0x2282f35: pop    r15
    0x2282f37: pop    rbp
    0x2282f38: ret
    */
    throw "TODO: reconstruct 0x2282ef0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>
// XP2 pending 0x2246820
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246820: xorps  xmm0,xmm0
    0x2246823: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246827: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224682b: movups XMMWORD PTR [rdi],xmm0
    0x224682e: ret
    */
    throw "TODO: reconstruct 0x2246820";
}
// XP2 pending 0x22497d0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22497d0: push   rbx
    0x22497d1: mov    rbx,rdi
    0x22497d4: call   1e80c50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::clear()@plt>
    0x22497d9: lea    rdi,[rbx+0x18]
    0x22497dd: call   1ed9b70 <std::__1::__vector_base<GameCore::Definition::DiplomaticAction*, std::__1::allocator<GameCore::Definition::DiplomaticAction*> >::~__vector_base()@plt>
    0x22497e2: mov    rdi,rbx
    0x22497e5: pop    rbx
    0x22497e6: jmp    1ed9b70 <std::__1::__vector_base<GameCore::Definition::DiplomaticAction*, std::__1::allocator<GameCore::Definition::DiplomaticAction*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x22497d0";
}
// XP2 pending 0x229f870
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::clear() {
    /* XP2 assembly
    0x229f870: push   r15
    0x229f872: push   r14
    0x229f874: push   rbx
    0x229f875: mov    r14,rdi
    0x229f878: mov    rbx,QWORD PTR [r14]
    0x229f87b: mov    r15,QWORD PTR [r14+0x8]
    0x229f87f: cmp    rbx,r15
    0x229f882: je     229f8a7
    0x229f884: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229f890: mov    rdi,QWORD PTR [rbx]
    0x229f893: test   rdi,rdi
    0x229f896: je     229f89e
    0x229f898: mov    rax,QWORD PTR [rdi]
    0x229f89b: call   QWORD PTR [rax+0x8]
    0x229f89e: add    rbx,0x8
    0x229f8a2: cmp    r15,rbx
    0x229f8a5: jne    229f890
    0x229f8a7: mov    rax,QWORD PTR [r14]
    0x229f8aa: mov    rcx,QWORD PTR [r14+0x18]
    0x229f8ae: mov    QWORD PTR [r14+0x8],rax
    0x229f8b2: mov    QWORD PTR [r14+0x20],rcx
    0x229f8b6: pop    rbx
    0x229f8b7: pop    r14
    0x229f8b9: pop    r15
    0x229f8bb: ret
    */
    throw "TODO: reconstruct 0x229f870";
}
// XP2 pending 0x22bdb60
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22bdb60: push   r14
    0x22bdb62: push   rbx
    0x22bdb63: push   rax
    0x22bdb64: mov    rbx,rdi
    0x22bdb67: mov    r14d,esi
    0x22bdb6a: mov    rsi,r14
    0x22bdb6d: call   1e10d50 <std::__1::vector<GameCore::Definition::DiplomaticAction*, std::__1::allocator<GameCore::Definition::DiplomaticAction*> >::reserve(unsigned long)@plt>
    0x22bdb72: add    rbx,0x18
    0x22bdb76: mov    rdi,rbx
    0x22bdb79: mov    rsi,r14
    0x22bdb7c: add    rsp,0x8
    0x22bdb80: pop    rbx
    0x22bdb81: pop    r14
    0x22bdb83: jmp    1e10d50 <std::__1::vector<GameCore::Definition::DiplomaticAction*, std::__1::allocator<GameCore::Definition::DiplomaticAction*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22bdb60";
}
// XP2 pending 0x22bdba0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::push_back(GameCore::Definition::DiplomaticAction * value) {
    /* XP2 assembly
    0x22bdba0: push   r14
    0x22bdba2: push   rbx
    0x22bdba3: push   rax
    0x22bdba4: mov    rbx,rdi
    0x22bdba7: mov    QWORD PTR [rsp],rsi
    0x22bdbab: test   rsi,rsi
    0x22bdbae: je     22bdbf8
    0x22bdbb0: mov    rax,QWORD PTR [rbx+0x8]
    0x22bdbb4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22bdbb8: jae    22bdbc8
    0x22bdbba: mov    rcx,QWORD PTR [rsp]
    0x22bdbbe: mov    QWORD PTR [rax],rcx
    0x22bdbc1: add    QWORD PTR [rbx+0x8],0x8
    0x22bdbc6: jmp    22bdbd3
    0x22bdbc8: mov    rsi,rsp
    0x22bdbcb: mov    rdi,rbx
    0x22bdbce: call   1e10970 <void std::__1::vector<GameCore::Definition::DiplomaticAction*, std::__1::allocator<GameCore::Definition::DiplomaticAction*> >::__emplace_back_slow_path<GameCore::Definition::DiplomaticAction*&>(GameCore::Definition::DiplomaticAction*&)@plt>
    0x22bdbd3: mov    rdi,QWORD PTR [rbx+0x18]
    0x22bdbd7: mov    rsi,QWORD PTR [rbx+0x20]
    0x22bdbdb: lea    rbx,[rbx+0x18]
    0x22bdbdf: mov    r14,rsp
    0x22bdbe2: mov    rdx,r14
    0x22bdbe5: call   1f4cb50 <std::__1::__wrap_iter<GameCore::Definition::DiplomaticAction**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::DiplomaticAction**>, GameCore::Definition::DiplomaticAction*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::push_back(GameCore::Definition::DiplomaticAction*)::{lambda(GameCore::Definition::DiplomaticAction const*, GameCore::Definition::DiplomaticAction const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::DiplomaticAction**>, std::__1::__wrap_iter<GameCore::Definition::DiplomaticAction**>, GameCore::Definition::DiplomaticAction* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::push_back(GameCore::Definition::DiplomaticAction*)::{lambda(GameCore::Definition::DiplomaticAction const*, GameCore::Definition::DiplomaticAction const*)#1})@plt>
    0x22bdbea: mov    rdi,rbx
    0x22bdbed: mov    rsi,rax
    0x22bdbf0: mov    rdx,r14
    0x22bdbf3: call   1f0cc80 <std::__1::__wrap_iter<GameCore::Definition::DiplomaticAction**> std::__1::vector<GameCore::Definition::DiplomaticAction*, std::__1::allocator<GameCore::Definition::DiplomaticAction*> >::emplace<GameCore::Definition::DiplomaticAction*&>(std::__1::__wrap_iter<GameCore::Definition::DiplomaticAction* const*>, GameCore::Definition::DiplomaticAction*&)@plt>
    0x22bdbf8: add    rsp,0x8
    0x22bdbfc: pop    rbx
    0x22bdbfd: pop    r14
    0x22bdbff: ret
    */
    throw "TODO: reconstruct 0x22bdba0";
}
// XP2 pending 0x228bbe0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::begin() {
    /* XP2 assembly
    0x228bbe0: mov    rax,QWORD PTR [rdi]
    0x228bbe3: ret
    */
    throw "TODO: reconstruct 0x228bbe0";
}
// XP2 pending 0x206f010
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::begin() const {
    /* XP2 assembly
    0x206f010: mov    rax,QWORD PTR [rdi]
    0x206f013: ret
    */
    throw "TODO: reconstruct 0x206f010";
}
// XP2 pending 0x228bbf0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::end() {
    /* XP2 assembly
    0x228bbf0: mov    rax,QWORD PTR [rdi+0x8]
    0x228bbf4: ret
    */
    throw "TODO: reconstruct 0x228bbf0";
}
// XP2 pending 0x206f020
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::end() const {
    /* XP2 assembly
    0x206f020: mov    rax,QWORD PTR [rdi+0x8]
    0x206f024: ret
    */
    throw "TODO: reconstruct 0x206f020";
}
// XP2 pending 0x2112e70
const GameCore::Definition::DiplomaticAction * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2112e70: push   rbp
    0x2112e71: push   r15
    0x2112e73: push   r14
    0x2112e75: push   rbx
    0x2112e76: push   rax
    0x2112e77: mov    r15d,esi
    0x2112e7a: mov    rbx,QWORD PTR [rdi]
    0x2112e7d: mov    rbp,QWORD PTR [rdi+0x8]
    0x2112e81: xor    r14d,r14d
    0x2112e84: cmp    rbx,rbp
    0x2112e87: je     2112eab
    0x2112e89: nop    DWORD PTR [rax+0x0]
    0x2112e90: mov    rdi,QWORD PTR [rbx]
    0x2112e93: call   1e0eb40 <GameCore::Definition::DiplomaticAction::GetDatabaseRowId() const@plt>
    0x2112e98: cmp    eax,r15d
    0x2112e9b: je     2112ea8
    0x2112e9d: add    rbx,0x8
    0x2112ea1: cmp    rbp,rbx
    0x2112ea4: jne    2112e90
    0x2112ea6: jmp    2112eab
    0x2112ea8: mov    r14,QWORD PTR [rbx]
    0x2112eab: mov    rax,r14
    0x2112eae: add    rsp,0x8
    0x2112eb2: pop    rbx
    0x2112eb3: pop    r14
    0x2112eb5: pop    r15
    0x2112eb7: pop    rbp
    0x2112eb8: ret
    */
    throw "TODO: reconstruct 0x2112e70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1>
// XP2 pending 0x2246830
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246830: xorps  xmm0,xmm0
    0x2246833: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246837: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224683b: movups XMMWORD PTR [rdi],xmm0
    0x224683e: ret
    */
    throw "TODO: reconstruct 0x2246830";
}
// XP2 pending 0x22497b0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22497b0: push   rbx
    0x22497b1: mov    rbx,rdi
    0x22497b4: call   1f94050 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1>::clear()@plt>
    0x22497b9: lea    rdi,[rbx+0x18]
    0x22497bd: call   1ece530 <std::__1::__vector_base<GameCore::Definition::DiplomaticAction_XP1*, std::__1::allocator<GameCore::Definition::DiplomaticAction_XP1*> >::~__vector_base()@plt>
    0x22497c2: mov    rdi,rbx
    0x22497c5: pop    rbx
    0x22497c6: jmp    1ece530 <std::__1::__vector_base<GameCore::Definition::DiplomaticAction_XP1*, std::__1::allocator<GameCore::Definition::DiplomaticAction_XP1*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x22497b0";
}
// XP2 pending 0x229f8e0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1>::clear() {
    /* XP2 assembly
    0x229f8e0: push   r15
    0x229f8e2: push   r14
    0x229f8e4: push   rbx
    0x229f8e5: mov    r14,rdi
    0x229f8e8: mov    rbx,QWORD PTR [r14]
    0x229f8eb: mov    r15,QWORD PTR [r14+0x8]
    0x229f8ef: cmp    rbx,r15
    0x229f8f2: je     229f917
    0x229f8f4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229f900: mov    rdi,QWORD PTR [rbx]
    0x229f903: test   rdi,rdi
    0x229f906: je     229f90e
    0x229f908: mov    rax,QWORD PTR [rdi]
    0x229f90b: call   QWORD PTR [rax+0x8]
    0x229f90e: add    rbx,0x8
    0x229f912: cmp    r15,rbx
    0x229f915: jne    229f900
    0x229f917: mov    rax,QWORD PTR [r14]
    0x229f91a: mov    rcx,QWORD PTR [r14+0x18]
    0x229f91e: mov    QWORD PTR [r14+0x8],rax
    0x229f922: mov    QWORD PTR [r14+0x20],rcx
    0x229f926: pop    rbx
    0x229f927: pop    r14
    0x229f929: pop    r15
    0x229f92b: ret
    */
    throw "TODO: reconstruct 0x229f8e0";
}
// XP2 pending 0x22be370
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22be370: push   r14
    0x22be372: push   rbx
    0x22be373: push   rax
    0x22be374: mov    rbx,rdi
    0x22be377: mov    r14d,esi
    0x22be37a: mov    rsi,r14
    0x22be37d: call   1f9da00 <std::__1::vector<GameCore::Definition::DiplomaticAction_XP1*, std::__1::allocator<GameCore::Definition::DiplomaticAction_XP1*> >::reserve(unsigned long)@plt>
    0x22be382: add    rbx,0x18
    0x22be386: mov    rdi,rbx
    0x22be389: mov    rsi,r14
    0x22be38c: add    rsp,0x8
    0x22be390: pop    rbx
    0x22be391: pop    r14
    0x22be393: jmp    1f9da00 <std::__1::vector<GameCore::Definition::DiplomaticAction_XP1*, std::__1::allocator<GameCore::Definition::DiplomaticAction_XP1*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22be370";
}
// XP2 pending 0x22be3c0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1>::push_back(GameCore::Definition::DiplomaticAction_XP1 * value) {
    /* XP2 assembly
    0x22be3c0: push   r14
    0x22be3c2: push   rbx
    0x22be3c3: push   rax
    0x22be3c4: mov    rbx,rdi
    0x22be3c7: mov    QWORD PTR [rsp],rsi
    0x22be3cb: test   rsi,rsi
    0x22be3ce: je     22be418
    0x22be3d0: mov    rax,QWORD PTR [rbx+0x8]
    0x22be3d4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22be3d8: jae    22be3e8
    0x22be3da: mov    rcx,QWORD PTR [rsp]
    0x22be3de: mov    QWORD PTR [rax],rcx
    0x22be3e1: add    QWORD PTR [rbx+0x8],0x8
    0x22be3e6: jmp    22be3f3
    0x22be3e8: mov    rsi,rsp
    0x22be3eb: mov    rdi,rbx
    0x22be3ee: call   1f11190 <void std::__1::vector<GameCore::Definition::DiplomaticAction_XP1*, std::__1::allocator<GameCore::Definition::DiplomaticAction_XP1*> >::__emplace_back_slow_path<GameCore::Definition::DiplomaticAction_XP1*&>(GameCore::Definition::DiplomaticAction_XP1*&)@plt>
    0x22be3f3: mov    rdi,QWORD PTR [rbx+0x18]
    0x22be3f7: mov    rsi,QWORD PTR [rbx+0x20]
    0x22be3fb: lea    rbx,[rbx+0x18]
    0x22be3ff: mov    r14,rsp
    0x22be402: mov    rdx,r14
    0x22be405: call   1e99870 <std::__1::__wrap_iter<GameCore::Definition::DiplomaticAction_XP1**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::DiplomaticAction_XP1**>, GameCore::Definition::DiplomaticAction_XP1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1>::push_back(GameCore::Definition::DiplomaticAction_XP1*)::{lambda(GameCore::Definition::DiplomaticAction_XP1 const*, GameCore::Definition::DiplomaticAction_XP1 const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::DiplomaticAction_XP1**>, std::__1::__wrap_iter<GameCore::Definition::DiplomaticAction_XP1**>, GameCore::Definition::DiplomaticAction_XP1* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1>::push_back(GameCore::Definition::DiplomaticAction_XP1*)::{lambda(GameCore::Definition::DiplomaticAction_XP1 const*, GameCore::Definition::DiplomaticAction_XP1 const*)#1})@plt>
    0x22be40a: mov    rdi,rbx
    0x22be40d: mov    rsi,rax
    0x22be410: mov    rdx,r14
    0x22be413: call   1f27a20 <std::__1::__wrap_iter<GameCore::Definition::DiplomaticAction_XP1**> std::__1::vector<GameCore::Definition::DiplomaticAction_XP1*, std::__1::allocator<GameCore::Definition::DiplomaticAction_XP1*> >::emplace<GameCore::Definition::DiplomaticAction_XP1*&>(std::__1::__wrap_iter<GameCore::Definition::DiplomaticAction_XP1* const*>, GameCore::Definition::DiplomaticAction_XP1*&)@plt>
    0x22be418: add    rsp,0x8
    0x22be41c: pop    rbx
    0x22be41d: pop    r14
    0x22be41f: ret
    */
    throw "TODO: reconstruct 0x22be3c0";
}
// XP2 pending 0x228c070
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1>::begin() {
    /* XP2 assembly
    0x228c070: mov    rax,QWORD PTR [rdi]
    0x228c073: ret
    */
    throw "TODO: reconstruct 0x228c070";
}
// XP2 pending 0x228c080
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1>::end() {
    /* XP2 assembly
    0x228c080: mov    rax,QWORD PTR [rdi+0x8]
    0x228c084: ret
    */
    throw "TODO: reconstruct 0x228c080";
}
// XP2 pending 0x22be3b0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1>::size() const {
    /* XP2 assembly
    0x22be3b0: mov    rax,QWORD PTR [rdi+0x8]
    0x22be3b4: sub    rax,QWORD PTR [rdi]
    0x22be3b7: shr    rax,0x3
    0x22be3bb: ret
    */
    throw "TODO: reconstruct 0x22be3b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2>
// XP2 pending 0x2246840
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246840: xorps  xmm0,xmm0
    0x2246843: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246847: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224684b: movups XMMWORD PTR [rdi],xmm0
    0x224684e: ret
    */
    throw "TODO: reconstruct 0x2246840";
}
// XP2 pending 0x2249790
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2249790: push   rbx
    0x2249791: mov    rbx,rdi
    0x2249794: call   1eec080 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2>::clear()@plt>
    0x2249799: lea    rdi,[rbx+0x18]
    0x224979d: call   1e92960 <std::__1::__vector_base<GameCore::Definition::DiplomaticAction_XP2*, std::__1::allocator<GameCore::Definition::DiplomaticAction_XP2*> >::~__vector_base()@plt>
    0x22497a2: mov    rdi,rbx
    0x22497a5: pop    rbx
    0x22497a6: jmp    1e92960 <std::__1::__vector_base<GameCore::Definition::DiplomaticAction_XP2*, std::__1::allocator<GameCore::Definition::DiplomaticAction_XP2*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2249790";
}
// XP2 pending 0x229f950
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2>::clear() {
    /* XP2 assembly
    0x229f950: push   r15
    0x229f952: push   r14
    0x229f954: push   rbx
    0x229f955: mov    r14,rdi
    0x229f958: mov    rbx,QWORD PTR [r14]
    0x229f95b: mov    r15,QWORD PTR [r14+0x8]
    0x229f95f: cmp    rbx,r15
    0x229f962: je     229f987
    0x229f964: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229f970: mov    rdi,QWORD PTR [rbx]
    0x229f973: test   rdi,rdi
    0x229f976: je     229f97e
    0x229f978: mov    rax,QWORD PTR [rdi]
    0x229f97b: call   QWORD PTR [rax+0x8]
    0x229f97e: add    rbx,0x8
    0x229f982: cmp    r15,rbx
    0x229f985: jne    229f970
    0x229f987: mov    rax,QWORD PTR [r14]
    0x229f98a: mov    rcx,QWORD PTR [r14+0x18]
    0x229f98e: mov    QWORD PTR [r14+0x8],rax
    0x229f992: mov    QWORD PTR [r14+0x20],rcx
    0x229f996: pop    rbx
    0x229f997: pop    r14
    0x229f999: pop    r15
    0x229f99b: ret
    */
    throw "TODO: reconstruct 0x229f950";
}
// XP2 pending 0x22beb90
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22beb90: push   r14
    0x22beb92: push   rbx
    0x22beb93: push   rax
    0x22beb94: mov    rbx,rdi
    0x22beb97: mov    r14d,esi
    0x22beb9a: mov    rsi,r14
    0x22beb9d: call   1edda20 <std::__1::vector<GameCore::Definition::DiplomaticAction_XP2*, std::__1::allocator<GameCore::Definition::DiplomaticAction_XP2*> >::reserve(unsigned long)@plt>
    0x22beba2: add    rbx,0x18
    0x22beba6: mov    rdi,rbx
    0x22beba9: mov    rsi,r14
    0x22bebac: add    rsp,0x8
    0x22bebb0: pop    rbx
    0x22bebb1: pop    r14
    0x22bebb3: jmp    1edda20 <std::__1::vector<GameCore::Definition::DiplomaticAction_XP2*, std::__1::allocator<GameCore::Definition::DiplomaticAction_XP2*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22beb90";
}
// XP2 pending 0x22bebe0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2>::push_back(GameCore::Definition::DiplomaticAction_XP2 * value) {
    /* XP2 assembly
    0x22bebe0: push   r14
    0x22bebe2: push   rbx
    0x22bebe3: push   rax
    0x22bebe4: mov    rbx,rdi
    0x22bebe7: mov    QWORD PTR [rsp],rsi
    0x22bebeb: test   rsi,rsi
    0x22bebee: je     22bec38
    0x22bebf0: mov    rax,QWORD PTR [rbx+0x8]
    0x22bebf4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22bebf8: jae    22bec08
    0x22bebfa: mov    rcx,QWORD PTR [rsp]
    0x22bebfe: mov    QWORD PTR [rax],rcx
    0x22bec01: add    QWORD PTR [rbx+0x8],0x8
    0x22bec06: jmp    22bec13
    0x22bec08: mov    rsi,rsp
    0x22bec0b: mov    rdi,rbx
    0x22bec0e: call   1fb3890 <void std::__1::vector<GameCore::Definition::DiplomaticAction_XP2*, std::__1::allocator<GameCore::Definition::DiplomaticAction_XP2*> >::__emplace_back_slow_path<GameCore::Definition::DiplomaticAction_XP2*&>(GameCore::Definition::DiplomaticAction_XP2*&)@plt>
    0x22bec13: mov    rdi,QWORD PTR [rbx+0x18]
    0x22bec17: mov    rsi,QWORD PTR [rbx+0x20]
    0x22bec1b: lea    rbx,[rbx+0x18]
    0x22bec1f: mov    r14,rsp
    0x22bec22: mov    rdx,r14
    0x22bec25: call   1f60fa0 <std::__1::__wrap_iter<GameCore::Definition::DiplomaticAction_XP2**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::DiplomaticAction_XP2**>, GameCore::Definition::DiplomaticAction_XP2*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2>::push_back(GameCore::Definition::DiplomaticAction_XP2*)::{lambda(GameCore::Definition::DiplomaticAction_XP2 const*, GameCore::Definition::DiplomaticAction_XP2 const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::DiplomaticAction_XP2**>, std::__1::__wrap_iter<GameCore::Definition::DiplomaticAction_XP2**>, GameCore::Definition::DiplomaticAction_XP2* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2>::push_back(GameCore::Definition::DiplomaticAction_XP2*)::{lambda(GameCore::Definition::DiplomaticAction_XP2 const*, GameCore::Definition::DiplomaticAction_XP2 const*)#1})@plt>
    0x22bec2a: mov    rdi,rbx
    0x22bec2d: mov    rsi,rax
    0x22bec30: mov    rdx,r14
    0x22bec33: call   1e9e220 <std::__1::__wrap_iter<GameCore::Definition::DiplomaticAction_XP2**> std::__1::vector<GameCore::Definition::DiplomaticAction_XP2*, std::__1::allocator<GameCore::Definition::DiplomaticAction_XP2*> >::emplace<GameCore::Definition::DiplomaticAction_XP2*&>(std::__1::__wrap_iter<GameCore::Definition::DiplomaticAction_XP2* const*>, GameCore::Definition::DiplomaticAction_XP2*&)@plt>
    0x22bec38: add    rsp,0x8
    0x22bec3c: pop    rbx
    0x22bec3d: pop    r14
    0x22bec3f: ret
    */
    throw "TODO: reconstruct 0x22bebe0";
}
// XP2 pending 0x231b840
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2>::begin() {
    /* XP2 assembly
    0x231b840: mov    rax,QWORD PTR [rdi]
    0x231b843: ret
    */
    throw "TODO: reconstruct 0x231b840";
}
// XP2 pending 0x291cad0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2>::begin() const {
    /* XP2 assembly
    0x291cad0: mov    rax,QWORD PTR [rdi]
    0x291cad3: ret
    */
    throw "TODO: reconstruct 0x291cad0";
}
// XP2 pending 0x231b850
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2>::end() {
    /* XP2 assembly
    0x231b850: mov    rax,QWORD PTR [rdi+0x8]
    0x231b854: ret
    */
    throw "TODO: reconstruct 0x231b850";
}
// XP2 pending 0x291cae0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2>::end() const {
    /* XP2 assembly
    0x291cae0: mov    rax,QWORD PTR [rdi+0x8]
    0x291cae4: ret
    */
    throw "TODO: reconstruct 0x291cae0";
}
// XP2 pending 0x22bebd0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2>::size() const {
    /* XP2 assembly
    0x22bebd0: mov    rax,QWORD PTR [rdi+0x8]
    0x22bebd4: sub    rax,QWORD PTR [rdi]
    0x22bebd7: shr    rax,0x3
    0x22bebdb: ret
    */
    throw "TODO: reconstruct 0x22bebd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>
// XP2 pending 0x2246860
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246860: xorps  xmm0,xmm0
    0x2246863: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246867: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224686b: movups XMMWORD PTR [rdi],xmm0
    0x224686e: ret
    */
    throw "TODO: reconstruct 0x2246860";
}
// XP2 pending 0x2249750
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2249750: push   rbx
    0x2249751: mov    rbx,rdi
    0x2249754: call   1e3c170 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>::clear()@plt>
    0x2249759: lea    rdi,[rbx+0x18]
    0x224975d: call   1e7d4c0 <std::__1::__vector_base<GameCore::Definition::DiplomaticState*, std::__1::allocator<GameCore::Definition::DiplomaticState*> >::~__vector_base()@plt>
    0x2249762: mov    rdi,rbx
    0x2249765: pop    rbx
    0x2249766: jmp    1e7d4c0 <std::__1::__vector_base<GameCore::Definition::DiplomaticState*, std::__1::allocator<GameCore::Definition::DiplomaticState*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2249750";
}
// XP2 pending 0x229fa30
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>::clear() {
    /* XP2 assembly
    0x229fa30: push   r15
    0x229fa32: push   r14
    0x229fa34: push   rbx
    0x229fa35: mov    r14,rdi
    0x229fa38: mov    rbx,QWORD PTR [r14]
    0x229fa3b: mov    r15,QWORD PTR [r14+0x8]
    0x229fa3f: cmp    rbx,r15
    0x229fa42: je     229fa67
    0x229fa44: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229fa50: mov    rdi,QWORD PTR [rbx]
    0x229fa53: test   rdi,rdi
    0x229fa56: je     229fa5e
    0x229fa58: mov    rax,QWORD PTR [rdi]
    0x229fa5b: call   QWORD PTR [rax+0x8]
    0x229fa5e: add    rbx,0x8
    0x229fa62: cmp    r15,rbx
    0x229fa65: jne    229fa50
    0x229fa67: mov    rax,QWORD PTR [r14]
    0x229fa6a: mov    rcx,QWORD PTR [r14+0x18]
    0x229fa6e: mov    QWORD PTR [r14+0x8],rax
    0x229fa72: mov    QWORD PTR [r14+0x20],rcx
    0x229fa76: pop    rbx
    0x229fa77: pop    r14
    0x229fa79: pop    r15
    0x229fa7b: ret
    */
    throw "TODO: reconstruct 0x229fa30";
}
// XP2 pending 0x22bf6c0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22bf6c0: push   r14
    0x22bf6c2: push   rbx
    0x22bf6c3: push   rax
    0x22bf6c4: mov    rbx,rdi
    0x22bf6c7: mov    r14d,esi
    0x22bf6ca: mov    rsi,r14
    0x22bf6cd: call   1e50120 <std::__1::vector<GameCore::Definition::DiplomaticState*, std::__1::allocator<GameCore::Definition::DiplomaticState*> >::reserve(unsigned long)@plt>
    0x22bf6d2: add    rbx,0x18
    0x22bf6d6: mov    rdi,rbx
    0x22bf6d9: mov    rsi,r14
    0x22bf6dc: add    rsp,0x8
    0x22bf6e0: pop    rbx
    0x22bf6e1: pop    r14
    0x22bf6e3: jmp    1e50120 <std::__1::vector<GameCore::Definition::DiplomaticState*, std::__1::allocator<GameCore::Definition::DiplomaticState*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22bf6c0";
}
// XP2 pending 0x22bf700
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>::push_back(GameCore::Definition::DiplomaticState * value) {
    /* XP2 assembly
    0x22bf700: push   r14
    0x22bf702: push   rbx
    0x22bf703: push   rax
    0x22bf704: mov    rbx,rdi
    0x22bf707: mov    QWORD PTR [rsp],rsi
    0x22bf70b: test   rsi,rsi
    0x22bf70e: je     22bf758
    0x22bf710: mov    rax,QWORD PTR [rbx+0x8]
    0x22bf714: cmp    rax,QWORD PTR [rbx+0x10]
    0x22bf718: jae    22bf728
    0x22bf71a: mov    rcx,QWORD PTR [rsp]
    0x22bf71e: mov    QWORD PTR [rax],rcx
    0x22bf721: add    QWORD PTR [rbx+0x8],0x8
    0x22bf726: jmp    22bf733
    0x22bf728: mov    rsi,rsp
    0x22bf72b: mov    rdi,rbx
    0x22bf72e: call   1f88f80 <void std::__1::vector<GameCore::Definition::DiplomaticState*, std::__1::allocator<GameCore::Definition::DiplomaticState*> >::__emplace_back_slow_path<GameCore::Definition::DiplomaticState*&>(GameCore::Definition::DiplomaticState*&)@plt>
    0x22bf733: mov    rdi,QWORD PTR [rbx+0x18]
    0x22bf737: mov    rsi,QWORD PTR [rbx+0x20]
    0x22bf73b: lea    rbx,[rbx+0x18]
    0x22bf73f: mov    r14,rsp
    0x22bf742: mov    rdx,r14
    0x22bf745: call   1ec3be0 <std::__1::__wrap_iter<GameCore::Definition::DiplomaticState**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::DiplomaticState**>, GameCore::Definition::DiplomaticState*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>::push_back(GameCore::Definition::DiplomaticState*)::{lambda(GameCore::Definition::DiplomaticState const*, GameCore::Definition::DiplomaticState const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::DiplomaticState**>, std::__1::__wrap_iter<GameCore::Definition::DiplomaticState**>, GameCore::Definition::DiplomaticState* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>::push_back(GameCore::Definition::DiplomaticState*)::{lambda(GameCore::Definition::DiplomaticState const*, GameCore::Definition::DiplomaticState const*)#1})@plt>
    0x22bf74a: mov    rdi,rbx
    0x22bf74d: mov    rsi,rax
    0x22bf750: mov    rdx,r14
    0x22bf753: call   1e1a390 <std::__1::__wrap_iter<GameCore::Definition::DiplomaticState**> std::__1::vector<GameCore::Definition::DiplomaticState*, std::__1::allocator<GameCore::Definition::DiplomaticState*> >::emplace<GameCore::Definition::DiplomaticState*&>(std::__1::__wrap_iter<GameCore::Definition::DiplomaticState* const*>, GameCore::Definition::DiplomaticState*&)@plt>
    0x22bf758: add    rsp,0x8
    0x22bf75c: pop    rbx
    0x22bf75d: pop    r14
    0x22bf75f: ret
    */
    throw "TODO: reconstruct 0x22bf700";
}
// XP2 pending 0x228c200
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>::begin() {
    /* XP2 assembly
    0x228c200: mov    rax,QWORD PTR [rdi]
    0x228c203: ret
    */
    throw "TODO: reconstruct 0x228c200";
}
// XP2 pending 0x228c210
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>::end() {
    /* XP2 assembly
    0x228c210: mov    rax,QWORD PTR [rdi+0x8]
    0x228c214: ret
    */
    throw "TODO: reconstruct 0x228c210";
}
// XP2 pending 0x228bcf0
const GameCore::Definition::DiplomaticState * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x228bcf0: push   rbp
    0x228bcf1: push   r15
    0x228bcf3: push   r14
    0x228bcf5: push   rbx
    0x228bcf6: push   rax
    0x228bcf7: mov    r15d,esi
    0x228bcfa: mov    rbx,QWORD PTR [rdi]
    0x228bcfd: mov    rbp,QWORD PTR [rdi+0x8]
    0x228bd01: xor    r14d,r14d
    0x228bd04: cmp    rbx,rbp
    0x228bd07: je     228bd2b
    0x228bd09: nop    DWORD PTR [rax+0x0]
    0x228bd10: mov    rdi,QWORD PTR [rbx]
    0x228bd13: call   1e447b0 <GameCore::Definition::DiplomaticState::GetDatabaseRowId() const@plt>
    0x228bd18: cmp    eax,r15d
    0x228bd1b: je     228bd28
    0x228bd1d: add    rbx,0x8
    0x228bd21: cmp    rbp,rbx
    0x228bd24: jne    228bd10
    0x228bd26: jmp    228bd2b
    0x228bd28: mov    r14,QWORD PTR [rbx]
    0x228bd2b: mov    rax,r14
    0x228bd2e: add    rsp,0x8
    0x228bd32: pop    rbx
    0x228bd33: pop    r14
    0x228bd35: pop    r15
    0x228bd37: pop    rbp
    0x228bd38: ret
    */
    throw "TODO: reconstruct 0x228bcf0";
}
// XP2 pending 0x2097f60
const GameCore::Definition::DiplomaticState * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>::Find(uint32_t uiHashOrIndex) const {
    /* XP2 assembly
    0x2097f60: push   r15
    0x2097f62: push   r14
    0x2097f64: push   rbx
    0x2097f65: sub    rsp,0x10
    0x2097f69: mov    r14,rdi
    0x2097f6c: mov    DWORD PTR [rsp+0xc],esi
    0x2097f70: mov    ebx,esi
    0x2097f72: mov    rax,QWORD PTR [r14+0x8]
    0x2097f76: sub    rax,QWORD PTR [r14]
    0x2097f79: sar    rax,0x3
    0x2097f7d: cmp    rax,rbx
    0x2097f80: jbe    2097f8b
    0x2097f82: shl    rbx,0x3
    0x2097f86: add    rbx,QWORD PTR [r14]
    0x2097f89: jmp    2097fbc
    0x2097f8b: mov    rdi,QWORD PTR [r14+0x18]
    0x2097f8f: mov    rsi,QWORD PTR [r14+0x20]
    0x2097f93: lea    r15,[rsp+0xc]
    0x2097f98: mov    rdx,r15
    0x2097f9b: call   1f496b0 <std::__1::__wrap_iter<GameCore::Definition::DiplomaticState* const*> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::DiplomaticState* const*>, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>::Find(unsigned int) const::{lambda(GameCore::Definition::DiplomaticState const*, unsigned int)#1}>(std::__1::__wrap_iter<GameCore::Definition::DiplomaticState* const*>, std::__1::__wrap_iter<GameCore::Definition::DiplomaticState* const*>, unsigned int const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>::Find(unsigned int) const::{lambda(GameCore::Definition::DiplomaticState const*, unsigned int)#1})@plt>
    0x2097fa0: mov    rbx,rax
    0x2097fa3: mov    rsi,QWORD PTR [r14+0x20]
    0x2097fa7: lea    rcx,[rsp+0x8]
    0x2097fac: mov    rdi,rbx
    0x2097faf: mov    rdx,r15
    0x2097fb2: call   1f1fe40 <std::__1::__wrap_iter<GameCore::Definition::DiplomaticState* const*> std::__1::__upper_bound<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>::Find(unsigned int) const::{lambda(unsigned int, GameCore::Definition::DiplomaticState const*)#1}&, std::__1::__wrap_iter<GameCore::Definition::DiplomaticState* const*>, unsigned int>(std::__1::__wrap_iter<GameCore::Definition::DiplomaticState* const*>, std::__1::__wrap_iter<GameCore::Definition::DiplomaticState* const*>, unsigned int const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>::Find(unsigned int) const::{lambda(unsigned int, GameCore::Definition::DiplomaticState const*)#1}&)@plt>
    0x2097fb7: cmp    rbx,rax
    0x2097fba: je     2097fc1
    0x2097fbc: mov    rax,QWORD PTR [rbx]
    0x2097fbf: jmp    2097fc3
    0x2097fc1: xor    eax,eax
    0x2097fc3: add    rsp,0x10
    0x2097fc7: pop    rbx
    0x2097fc8: pop    r14
    0x2097fca: pop    r15
    0x2097fcc: ret
    */
    throw "TODO: reconstruct 0x2097f60";
}
// XP2 pending 0x2097fd0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>::size() const {
    /* XP2 assembly
    0x2097fd0: mov    rax,QWORD PTR [rdi+0x8]
    0x2097fd4: sub    rax,QWORD PTR [rdi]
    0x2097fd7: shr    rax,0x3
    0x2097fdb: ret
    */
    throw "TODO: reconstruct 0x2097fd0";
}
// XP2 pending 0x2097f40
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>::GetCount() const {
    /* XP2 assembly
    0x2097f40: jmp    1e0f440 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>::size() const@plt>
    */
    throw "TODO: reconstruct 0x2097f40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger>
// XP2 pending 0x2246890
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246890: xorps  xmm0,xmm0
    0x2246893: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246897: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224689b: movups XMMWORD PTR [rdi],xmm0
    0x224689e: ret
    */
    throw "TODO: reconstruct 0x2246890";
}
// XP2 pending 0x22496f0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22496f0: push   rbx
    0x22496f1: mov    rbx,rdi
    0x22496f4: call   1e5fca0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger>::clear()@plt>
    0x22496f9: lea    rdi,[rbx+0x18]
    0x22496fd: call   1ef55b0 <std::__1::__vector_base<GameCore::Definition::DiplomaticTrigger*, std::__1::allocator<GameCore::Definition::DiplomaticTrigger*> >::~__vector_base()@plt>
    0x2249702: mov    rdi,rbx
    0x2249705: pop    rbx
    0x2249706: jmp    1ef55b0 <std::__1::__vector_base<GameCore::Definition::DiplomaticTrigger*, std::__1::allocator<GameCore::Definition::DiplomaticTrigger*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x22496f0";
}
// XP2 pending 0x229fb80
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger>::clear() {
    /* XP2 assembly
    0x229fb80: push   r15
    0x229fb82: push   r14
    0x229fb84: push   rbx
    0x229fb85: mov    r14,rdi
    0x229fb88: mov    rbx,QWORD PTR [r14]
    0x229fb8b: mov    r15,QWORD PTR [r14+0x8]
    0x229fb8f: cmp    rbx,r15
    0x229fb92: je     229fbb7
    0x229fb94: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229fba0: mov    rdi,QWORD PTR [rbx]
    0x229fba3: test   rdi,rdi
    0x229fba6: je     229fbae
    0x229fba8: mov    rax,QWORD PTR [rdi]
    0x229fbab: call   QWORD PTR [rax+0x8]
    0x229fbae: add    rbx,0x8
    0x229fbb2: cmp    r15,rbx
    0x229fbb5: jne    229fba0
    0x229fbb7: mov    rax,QWORD PTR [r14]
    0x229fbba: mov    rcx,QWORD PTR [r14+0x18]
    0x229fbbe: mov    QWORD PTR [r14+0x8],rax
    0x229fbc2: mov    QWORD PTR [r14+0x20],rcx
    0x229fbc6: pop    rbx
    0x229fbc7: pop    r14
    0x229fbc9: pop    r15
    0x229fbcb: ret
    */
    throw "TODO: reconstruct 0x229fb80";
}
// XP2 pending 0x22c04c0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22c04c0: push   r14
    0x22c04c2: push   rbx
    0x22c04c3: push   rax
    0x22c04c4: mov    rbx,rdi
    0x22c04c7: mov    r14d,esi
    0x22c04ca: mov    rsi,r14
    0x22c04cd: call   1f08480 <std::__1::vector<GameCore::Definition::DiplomaticTrigger*, std::__1::allocator<GameCore::Definition::DiplomaticTrigger*> >::reserve(unsigned long)@plt>
    0x22c04d2: add    rbx,0x18
    0x22c04d6: mov    rdi,rbx
    0x22c04d9: mov    rsi,r14
    0x22c04dc: add    rsp,0x8
    0x22c04e0: pop    rbx
    0x22c04e1: pop    r14
    0x22c04e3: jmp    1f08480 <std::__1::vector<GameCore::Definition::DiplomaticTrigger*, std::__1::allocator<GameCore::Definition::DiplomaticTrigger*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22c04c0";
}
// XP2 pending 0x22c0500
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger>::push_back(GameCore::Definition::DiplomaticTrigger * value) {
    /* XP2 assembly
    0x22c0500: push   r14
    0x22c0502: push   rbx
    0x22c0503: push   rax
    0x22c0504: mov    rbx,rdi
    0x22c0507: mov    QWORD PTR [rsp],rsi
    0x22c050b: test   rsi,rsi
    0x22c050e: je     22c0558
    0x22c0510: mov    rax,QWORD PTR [rbx+0x8]
    0x22c0514: cmp    rax,QWORD PTR [rbx+0x10]
    0x22c0518: jae    22c0528
    0x22c051a: mov    rcx,QWORD PTR [rsp]
    0x22c051e: mov    QWORD PTR [rax],rcx
    0x22c0521: add    QWORD PTR [rbx+0x8],0x8
    0x22c0526: jmp    22c0533
    0x22c0528: mov    rsi,rsp
    0x22c052b: mov    rdi,rbx
    0x22c052e: call   1ea8650 <void std::__1::vector<GameCore::Definition::DiplomaticTrigger*, std::__1::allocator<GameCore::Definition::DiplomaticTrigger*> >::__emplace_back_slow_path<GameCore::Definition::DiplomaticTrigger*&>(GameCore::Definition::DiplomaticTrigger*&)@plt>
    0x22c0533: mov    rdi,QWORD PTR [rbx+0x18]
    0x22c0537: mov    rsi,QWORD PTR [rbx+0x20]
    0x22c053b: lea    rbx,[rbx+0x18]
    0x22c053f: mov    r14,rsp
    0x22c0542: mov    rdx,r14
    0x22c0545: call   1faf650 <std::__1::__wrap_iter<GameCore::Definition::DiplomaticTrigger**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::DiplomaticTrigger**>, GameCore::Definition::DiplomaticTrigger*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger>::push_back(GameCore::Definition::DiplomaticTrigger*)::{lambda(GameCore::Definition::DiplomaticTrigger const*, GameCore::Definition::DiplomaticTrigger const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::DiplomaticTrigger**>, std::__1::__wrap_iter<GameCore::Definition::DiplomaticTrigger**>, GameCore::Definition::DiplomaticTrigger* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger>::push_back(GameCore::Definition::DiplomaticTrigger*)::{lambda(GameCore::Definition::DiplomaticTrigger const*, GameCore::Definition::DiplomaticTrigger const*)#1})@plt>
    0x22c054a: mov    rdi,rbx
    0x22c054d: mov    rsi,rax
    0x22c0550: mov    rdx,r14
    0x22c0553: call   1e61eb0 <std::__1::__wrap_iter<GameCore::Definition::DiplomaticTrigger**> std::__1::vector<GameCore::Definition::DiplomaticTrigger*, std::__1::allocator<GameCore::Definition::DiplomaticTrigger*> >::emplace<GameCore::Definition::DiplomaticTrigger*&>(std::__1::__wrap_iter<GameCore::Definition::DiplomaticTrigger* const*>, GameCore::Definition::DiplomaticTrigger*&)@plt>
    0x22c0558: add    rsp,0x8
    0x22c055c: pop    rbx
    0x22c055d: pop    r14
    0x22c055f: ret
    */
    throw "TODO: reconstruct 0x22c0500";
}
// XP2 pending 0x228ca50
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger>::begin() {
    /* XP2 assembly
    0x228ca50: mov    rax,QWORD PTR [rdi]
    0x228ca53: ret
    */
    throw "TODO: reconstruct 0x228ca50";
}
// XP2 pending 0x228ca60
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger>::end() {
    /* XP2 assembly
    0x228ca60: mov    rax,QWORD PTR [rdi+0x8]
    0x228ca64: ret
    */
    throw "TODO: reconstruct 0x228ca60";
}
// XP2 pending 0x228cb70
const GameCore::Definition::DiplomaticTrigger * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x228cb70: push   rbp
    0x228cb71: push   r15
    0x228cb73: push   r14
    0x228cb75: push   rbx
    0x228cb76: push   rax
    0x228cb77: mov    r15d,esi
    0x228cb7a: mov    rbx,QWORD PTR [rdi]
    0x228cb7d: mov    rbp,QWORD PTR [rdi+0x8]
    0x228cb81: xor    r14d,r14d
    0x228cb84: cmp    rbx,rbp
    0x228cb87: je     228cbab
    0x228cb89: nop    DWORD PTR [rax+0x0]
    0x228cb90: mov    rdi,QWORD PTR [rbx]
    0x228cb93: call   1f399e0 <GameCore::Definition::DiplomaticTrigger::GetDatabaseRowId() const@plt>
    0x228cb98: cmp    eax,r15d
    0x228cb9b: je     228cba8
    0x228cb9d: add    rbx,0x8
    0x228cba1: cmp    rbp,rbx
    0x228cba4: jne    228cb90
    0x228cba6: jmp    228cbab
    0x228cba8: mov    r14,QWORD PTR [rbx]
    0x228cbab: mov    rax,r14
    0x228cbae: add    rsp,0x8
    0x228cbb2: pop    rbx
    0x228cbb3: pop    r14
    0x228cbb5: pop    r15
    0x228cbb7: pop    rbp
    0x228cbb8: ret
    */
    throw "TODO: reconstruct 0x228cb70";
}
// XP2 pending 0x209a6f0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger>::size() const {
    /* XP2 assembly
    0x209a6f0: mov    rax,QWORD PTR [rdi+0x8]
    0x209a6f4: sub    rax,QWORD PTR [rdi]
    0x209a6f7: shr    rax,0x3
    0x209a6fb: ret
    */
    throw "TODO: reconstruct 0x209a6f0";
}
// XP2 pending 0x2097120
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger>::GetCount() const {
    /* XP2 assembly
    0x2097120: jmp    1f8bb00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger>::size() const@plt>
    */
    throw "TODO: reconstruct 0x2097120";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>
// XP2 pending 0x22468c0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22468c0: xorps  xmm0,xmm0
    0x22468c3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x22468c7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x22468cb: movups XMMWORD PTR [rdi],xmm0
    0x22468ce: ret
    */
    throw "TODO: reconstruct 0x22468c0";
}
// XP2 pending 0x2249690
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2249690: push   rbx
    0x2249691: mov    rbx,rdi
    0x2249694: call   1f38dc0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>::clear()@plt>
    0x2249699: lea    rdi,[rbx+0x18]
    0x224969d: call   1ecd2a0 <std::__1::__vector_base<GameCore::Definition::DiplomaticVisibilitySource*, std::__1::allocator<GameCore::Definition::DiplomaticVisibilitySource*> >::~__vector_base()@plt>
    0x22496a2: mov    rdi,rbx
    0x22496a5: pop    rbx
    0x22496a6: jmp    1ecd2a0 <std::__1::__vector_base<GameCore::Definition::DiplomaticVisibilitySource*, std::__1::allocator<GameCore::Definition::DiplomaticVisibilitySource*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2249690";
}
// XP2 pending 0x229fcd0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>::clear() {
    /* XP2 assembly
    0x229fcd0: push   r15
    0x229fcd2: push   r14
    0x229fcd4: push   rbx
    0x229fcd5: mov    r14,rdi
    0x229fcd8: mov    rbx,QWORD PTR [r14]
    0x229fcdb: mov    r15,QWORD PTR [r14+0x8]
    0x229fcdf: cmp    rbx,r15
    0x229fce2: je     229fd07
    0x229fce4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229fcf0: mov    rdi,QWORD PTR [rbx]
    0x229fcf3: test   rdi,rdi
    0x229fcf6: je     229fcfe
    0x229fcf8: mov    rax,QWORD PTR [rdi]
    0x229fcfb: call   QWORD PTR [rax+0x8]
    0x229fcfe: add    rbx,0x8
    0x229fd02: cmp    r15,rbx
    0x229fd05: jne    229fcf0
    0x229fd07: mov    rax,QWORD PTR [r14]
    0x229fd0a: mov    rcx,QWORD PTR [r14+0x18]
    0x229fd0e: mov    QWORD PTR [r14+0x8],rax
    0x229fd12: mov    QWORD PTR [r14+0x20],rcx
    0x229fd16: pop    rbx
    0x229fd17: pop    r14
    0x229fd19: pop    r15
    0x229fd1b: ret
    */
    throw "TODO: reconstruct 0x229fcd0";
}
// XP2 pending 0x22c12e0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22c12e0: push   r14
    0x22c12e2: push   rbx
    0x22c12e3: push   rax
    0x22c12e4: mov    rbx,rdi
    0x22c12e7: mov    r14d,esi
    0x22c12ea: mov    rsi,r14
    0x22c12ed: call   1f9e020 <std::__1::vector<GameCore::Definition::DiplomaticVisibilitySource*, std::__1::allocator<GameCore::Definition::DiplomaticVisibilitySource*> >::reserve(unsigned long)@plt>
    0x22c12f2: add    rbx,0x18
    0x22c12f6: mov    rdi,rbx
    0x22c12f9: mov    rsi,r14
    0x22c12fc: add    rsp,0x8
    0x22c1300: pop    rbx
    0x22c1301: pop    r14
    0x22c1303: jmp    1f9e020 <std::__1::vector<GameCore::Definition::DiplomaticVisibilitySource*, std::__1::allocator<GameCore::Definition::DiplomaticVisibilitySource*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22c12e0";
}
// XP2 pending 0x22c1330
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>::push_back(GameCore::Definition::DiplomaticVisibilitySource * value) {
    /* XP2 assembly
    0x22c1330: push   r14
    0x22c1332: push   rbx
    0x22c1333: push   rax
    0x22c1334: mov    rbx,rdi
    0x22c1337: mov    QWORD PTR [rsp],rsi
    0x22c133b: test   rsi,rsi
    0x22c133e: je     22c1388
    0x22c1340: mov    rax,QWORD PTR [rbx+0x8]
    0x22c1344: cmp    rax,QWORD PTR [rbx+0x10]
    0x22c1348: jae    22c1358
    0x22c134a: mov    rcx,QWORD PTR [rsp]
    0x22c134e: mov    QWORD PTR [rax],rcx
    0x22c1351: add    QWORD PTR [rbx+0x8],0x8
    0x22c1356: jmp    22c1363
    0x22c1358: mov    rsi,rsp
    0x22c135b: mov    rdi,rbx
    0x22c135e: call   1e1cf10 <void std::__1::vector<GameCore::Definition::DiplomaticVisibilitySource*, std::__1::allocator<GameCore::Definition::DiplomaticVisibilitySource*> >::__emplace_back_slow_path<GameCore::Definition::DiplomaticVisibilitySource*&>(GameCore::Definition::DiplomaticVisibilitySource*&)@plt>
    0x22c1363: mov    rdi,QWORD PTR [rbx+0x18]
    0x22c1367: mov    rsi,QWORD PTR [rbx+0x20]
    0x22c136b: lea    rbx,[rbx+0x18]
    0x22c136f: mov    r14,rsp
    0x22c1372: mov    rdx,r14
    0x22c1375: call   1f6f9d0 <std::__1::__wrap_iter<GameCore::Definition::DiplomaticVisibilitySource**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::DiplomaticVisibilitySource**>, GameCore::Definition::DiplomaticVisibilitySource*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>::push_back(GameCore::Definition::DiplomaticVisibilitySource*)::{lambda(GameCore::Definition::DiplomaticVisibilitySource const*, GameCore::Definition::DiplomaticVisibilitySource const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::DiplomaticVisibilitySource**>, std::__1::__wrap_iter<GameCore::Definition::DiplomaticVisibilitySource**>, GameCore::Definition::DiplomaticVisibilitySource* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>::push_back(GameCore::Definition::DiplomaticVisibilitySource*)::{lambda(GameCore::Definition::DiplomaticVisibilitySource const*, GameCore::Definition::DiplomaticVisibilitySource const*)#1})@plt>
    0x22c137a: mov    rdi,rbx
    0x22c137d: mov    rsi,rax
    0x22c1380: mov    rdx,r14
    0x22c1383: call   1f39770 <std::__1::__wrap_iter<GameCore::Definition::DiplomaticVisibilitySource**> std::__1::vector<GameCore::Definition::DiplomaticVisibilitySource*, std::__1::allocator<GameCore::Definition::DiplomaticVisibilitySource*> >::emplace<GameCore::Definition::DiplomaticVisibilitySource*&>(std::__1::__wrap_iter<GameCore::Definition::DiplomaticVisibilitySource* const*>, GameCore::Definition::DiplomaticVisibilitySource*&)@plt>
    0x22c1388: add    rsp,0x8
    0x22c138c: pop    rbx
    0x22c138d: pop    r14
    0x22c138f: ret
    */
    throw "TODO: reconstruct 0x22c1330";
}
// XP2 pending 0x228cc50
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>::begin() {
    /* XP2 assembly
    0x228cc50: mov    rax,QWORD PTR [rdi]
    0x228cc53: ret
    */
    throw "TODO: reconstruct 0x228cc50";
}
// XP2 pending 0x21b6ef0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>::begin() const {
    /* XP2 assembly
    0x21b6ef0: mov    rax,QWORD PTR [rdi]
    0x21b6ef3: ret
    */
    throw "TODO: reconstruct 0x21b6ef0";
}
// XP2 pending 0x228cc60
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>::end() {
    /* XP2 assembly
    0x228cc60: mov    rax,QWORD PTR [rdi+0x8]
    0x228cc64: ret
    */
    throw "TODO: reconstruct 0x228cc60";
}
// XP2 pending 0x21b6f00
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>::end() const {
    /* XP2 assembly
    0x21b6f00: mov    rax,QWORD PTR [rdi+0x8]
    0x21b6f04: ret
    */
    throw "TODO: reconstruct 0x21b6f00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1>
// XP2 pending 0x22468d0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22468d0: xorps  xmm0,xmm0
    0x22468d3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x22468d7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x22468db: movups XMMWORD PTR [rdi],xmm0
    0x22468de: ret
    */
    throw "TODO: reconstruct 0x22468d0";
}
// XP2 pending 0x2249670
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2249670: push   rbx
    0x2249671: mov    rbx,rdi
    0x2249674: call   1fa6430 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1>::clear()@plt>
    0x2249679: lea    rdi,[rbx+0x18]
    0x224967d: call   1fa85b0 <std::__1::__vector_base<GameCore::Definition::DiplomaticVisibilitySource_XP1*, std::__1::allocator<GameCore::Definition::DiplomaticVisibilitySource_XP1*> >::~__vector_base()@plt>
    0x2249682: mov    rdi,rbx
    0x2249685: pop    rbx
    0x2249686: jmp    1fa85b0 <std::__1::__vector_base<GameCore::Definition::DiplomaticVisibilitySource_XP1*, std::__1::allocator<GameCore::Definition::DiplomaticVisibilitySource_XP1*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2249670";
}
// XP2 pending 0x229fd40
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1>::clear() {
    /* XP2 assembly
    0x229fd40: push   r15
    0x229fd42: push   r14
    0x229fd44: push   rbx
    0x229fd45: mov    r14,rdi
    0x229fd48: mov    rbx,QWORD PTR [r14]
    0x229fd4b: mov    r15,QWORD PTR [r14+0x8]
    0x229fd4f: cmp    rbx,r15
    0x229fd52: je     229fd77
    0x229fd54: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229fd60: mov    rdi,QWORD PTR [rbx]
    0x229fd63: test   rdi,rdi
    0x229fd66: je     229fd6e
    0x229fd68: mov    rax,QWORD PTR [rdi]
    0x229fd6b: call   QWORD PTR [rax+0x8]
    0x229fd6e: add    rbx,0x8
    0x229fd72: cmp    r15,rbx
    0x229fd75: jne    229fd60
    0x229fd77: mov    rax,QWORD PTR [r14]
    0x229fd7a: mov    rcx,QWORD PTR [r14+0x18]
    0x229fd7e: mov    QWORD PTR [r14+0x8],rax
    0x229fd82: mov    QWORD PTR [r14+0x20],rcx
    0x229fd86: pop    rbx
    0x229fd87: pop    r14
    0x229fd89: pop    r15
    0x229fd8b: ret
    */
    throw "TODO: reconstruct 0x229fd40";
}
// XP2 pending 0x22c1b00
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22c1b00: push   r14
    0x22c1b02: push   rbx
    0x22c1b03: push   rax
    0x22c1b04: mov    rbx,rdi
    0x22c1b07: mov    r14d,esi
    0x22c1b0a: mov    rsi,r14
    0x22c1b0d: call   1f22f60 <std::__1::vector<GameCore::Definition::DiplomaticVisibilitySource_XP1*, std::__1::allocator<GameCore::Definition::DiplomaticVisibilitySource_XP1*> >::reserve(unsigned long)@plt>
    0x22c1b12: add    rbx,0x18
    0x22c1b16: mov    rdi,rbx
    0x22c1b19: mov    rsi,r14
    0x22c1b1c: add    rsp,0x8
    0x22c1b20: pop    rbx
    0x22c1b21: pop    r14
    0x22c1b23: jmp    1f22f60 <std::__1::vector<GameCore::Definition::DiplomaticVisibilitySource_XP1*, std::__1::allocator<GameCore::Definition::DiplomaticVisibilitySource_XP1*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22c1b00";
}
// XP2 pending 0x22c1b50
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1>::push_back(GameCore::Definition::DiplomaticVisibilitySource_XP1 * value) {
    /* XP2 assembly
    0x22c1b50: push   r14
    0x22c1b52: push   rbx
    0x22c1b53: push   rax
    0x22c1b54: mov    rbx,rdi
    0x22c1b57: mov    QWORD PTR [rsp],rsi
    0x22c1b5b: test   rsi,rsi
    0x22c1b5e: je     22c1ba8
    0x22c1b60: mov    rax,QWORD PTR [rbx+0x8]
    0x22c1b64: cmp    rax,QWORD PTR [rbx+0x10]
    0x22c1b68: jae    22c1b78
    0x22c1b6a: mov    rcx,QWORD PTR [rsp]
    0x22c1b6e: mov    QWORD PTR [rax],rcx
    0x22c1b71: add    QWORD PTR [rbx+0x8],0x8
    0x22c1b76: jmp    22c1b83
    0x22c1b78: mov    rsi,rsp
    0x22c1b7b: mov    rdi,rbx
    0x22c1b7e: call   1ee5a10 <void std::__1::vector<GameCore::Definition::DiplomaticVisibilitySource_XP1*, std::__1::allocator<GameCore::Definition::DiplomaticVisibilitySource_XP1*> >::__emplace_back_slow_path<GameCore::Definition::DiplomaticVisibilitySource_XP1*&>(GameCore::Definition::DiplomaticVisibilitySource_XP1*&)@plt>
    0x22c1b83: mov    rdi,QWORD PTR [rbx+0x18]
    0x22c1b87: mov    rsi,QWORD PTR [rbx+0x20]
    0x22c1b8b: lea    rbx,[rbx+0x18]
    0x22c1b8f: mov    r14,rsp
    0x22c1b92: mov    rdx,r14
    0x22c1b95: call   1f77400 <std::__1::__wrap_iter<GameCore::Definition::DiplomaticVisibilitySource_XP1**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::DiplomaticVisibilitySource_XP1**>, GameCore::Definition::DiplomaticVisibilitySource_XP1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1>::push_back(GameCore::Definition::DiplomaticVisibilitySource_XP1*)::{lambda(GameCore::Definition::DiplomaticVisibilitySource_XP1 const*, GameCore::Definition::DiplomaticVisibilitySource_XP1 const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::DiplomaticVisibilitySource_XP1**>, std::__1::__wrap_iter<GameCore::Definition::DiplomaticVisibilitySource_XP1**>, GameCore::Definition::DiplomaticVisibilitySource_XP1* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1>::push_back(GameCore::Definition::DiplomaticVisibilitySource_XP1*)::{lambda(GameCore::Definition::DiplomaticVisibilitySource_XP1 const*, GameCore::Definition::DiplomaticVisibilitySource_XP1 const*)#1})@plt>
    0x22c1b9a: mov    rdi,rbx
    0x22c1b9d: mov    rsi,rax
    0x22c1ba0: mov    rdx,r14
    0x22c1ba3: call   1f270c0 <std::__1::__wrap_iter<GameCore::Definition::DiplomaticVisibilitySource_XP1**> std::__1::vector<GameCore::Definition::DiplomaticVisibilitySource_XP1*, std::__1::allocator<GameCore::Definition::DiplomaticVisibilitySource_XP1*> >::emplace<GameCore::Definition::DiplomaticVisibilitySource_XP1*&>(std::__1::__wrap_iter<GameCore::Definition::DiplomaticVisibilitySource_XP1* const*>, GameCore::Definition::DiplomaticVisibilitySource_XP1*&)@plt>
    0x22c1ba8: add    rsp,0x8
    0x22c1bac: pop    rbx
    0x22c1bad: pop    r14
    0x22c1baf: ret
    */
    throw "TODO: reconstruct 0x22c1b50";
}
// XP2 pending 0x228cd70
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1>::begin() {
    /* XP2 assembly
    0x228cd70: mov    rax,QWORD PTR [rdi]
    0x228cd73: ret
    */
    throw "TODO: reconstruct 0x228cd70";
}
// XP2 pending 0x228cd80
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1>::end() {
    /* XP2 assembly
    0x228cd80: mov    rax,QWORD PTR [rdi+0x8]
    0x228cd84: ret
    */
    throw "TODO: reconstruct 0x228cd80";
}
// XP2 pending 0x22c1b40
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1>::size() const {
    /* XP2 assembly
    0x22c1b40: mov    rax,QWORD PTR [rdi+0x8]
    0x22c1b44: sub    rax,QWORD PTR [rdi]
    0x22c1b47: shr    rax,0x3
    0x22c1b4b: ret
    */
    throw "TODO: reconstruct 0x22c1b40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>
// XP2 pending 0x22468e0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22468e0: xorps  xmm0,xmm0
    0x22468e3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x22468e7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x22468eb: movups XMMWORD PTR [rdi],xmm0
    0x22468ee: ret
    */
    throw "TODO: reconstruct 0x22468e0";
}
// XP2 pending 0x2249650
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2249650: push   rbx
    0x2249651: mov    rbx,rdi
    0x2249654: call   1f3c590 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::clear()@plt>
    0x2249659: lea    rdi,[rbx+0x18]
    0x224965d: call   1e2da60 <std::__1::__vector_base<GameCore::Definition::Discussion*, std::__1::allocator<GameCore::Definition::Discussion*> >::~__vector_base()@plt>
    0x2249662: mov    rdi,rbx
    0x2249665: pop    rbx
    0x2249666: jmp    1e2da60 <std::__1::__vector_base<GameCore::Definition::Discussion*, std::__1::allocator<GameCore::Definition::Discussion*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2249650";
}
// XP2 pending 0x229fdb0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::clear() {
    /* XP2 assembly
    0x229fdb0: push   r15
    0x229fdb2: push   r14
    0x229fdb4: push   rbx
    0x229fdb5: mov    r14,rdi
    0x229fdb8: mov    rbx,QWORD PTR [r14]
    0x229fdbb: mov    r15,QWORD PTR [r14+0x8]
    0x229fdbf: cmp    rbx,r15
    0x229fdc2: je     229fde7
    0x229fdc4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229fdd0: mov    rdi,QWORD PTR [rbx]
    0x229fdd3: test   rdi,rdi
    0x229fdd6: je     229fdde
    0x229fdd8: mov    rax,QWORD PTR [rdi]
    0x229fddb: call   QWORD PTR [rax+0x8]
    0x229fdde: add    rbx,0x8
    0x229fde2: cmp    r15,rbx
    0x229fde5: jne    229fdd0
    0x229fde7: mov    rax,QWORD PTR [r14]
    0x229fdea: mov    rcx,QWORD PTR [r14+0x18]
    0x229fdee: mov    QWORD PTR [r14+0x8],rax
    0x229fdf2: mov    QWORD PTR [r14+0x20],rcx
    0x229fdf6: pop    rbx
    0x229fdf7: pop    r14
    0x229fdf9: pop    r15
    0x229fdfb: ret
    */
    throw "TODO: reconstruct 0x229fdb0";
}
// XP2 pending 0x22c2320
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22c2320: push   r14
    0x22c2322: push   rbx
    0x22c2323: push   rax
    0x22c2324: mov    rbx,rdi
    0x22c2327: mov    r14d,esi
    0x22c232a: mov    rsi,r14
    0x22c232d: call   1ef63a0 <std::__1::vector<GameCore::Definition::Discussion*, std::__1::allocator<GameCore::Definition::Discussion*> >::reserve(unsigned long)@plt>
    0x22c2332: add    rbx,0x18
    0x22c2336: mov    rdi,rbx
    0x22c2339: mov    rsi,r14
    0x22c233c: add    rsp,0x8
    0x22c2340: pop    rbx
    0x22c2341: pop    r14
    0x22c2343: jmp    1ef63a0 <std::__1::vector<GameCore::Definition::Discussion*, std::__1::allocator<GameCore::Definition::Discussion*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22c2320";
}
// XP2 pending 0x22c2360
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::push_back(GameCore::Definition::Discussion * value) {
    /* XP2 assembly
    0x22c2360: push   r14
    0x22c2362: push   rbx
    0x22c2363: push   rax
    0x22c2364: mov    rbx,rdi
    0x22c2367: mov    QWORD PTR [rsp],rsi
    0x22c236b: test   rsi,rsi
    0x22c236e: je     22c23b8
    0x22c2370: mov    rax,QWORD PTR [rbx+0x8]
    0x22c2374: cmp    rax,QWORD PTR [rbx+0x10]
    0x22c2378: jae    22c2388
    0x22c237a: mov    rcx,QWORD PTR [rsp]
    0x22c237e: mov    QWORD PTR [rax],rcx
    0x22c2381: add    QWORD PTR [rbx+0x8],0x8
    0x22c2386: jmp    22c2393
    0x22c2388: mov    rsi,rsp
    0x22c238b: mov    rdi,rbx
    0x22c238e: call   1ec38c0 <void std::__1::vector<GameCore::Definition::Discussion*, std::__1::allocator<GameCore::Definition::Discussion*> >::__emplace_back_slow_path<GameCore::Definition::Discussion*&>(GameCore::Definition::Discussion*&)@plt>
    0x22c2393: mov    rdi,QWORD PTR [rbx+0x18]
    0x22c2397: mov    rsi,QWORD PTR [rbx+0x20]
    0x22c239b: lea    rbx,[rbx+0x18]
    0x22c239f: mov    r14,rsp
    0x22c23a2: mov    rdx,r14
    0x22c23a5: call   1fa6890 <std::__1::__wrap_iter<GameCore::Definition::Discussion**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Discussion**>, GameCore::Definition::Discussion*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::push_back(GameCore::Definition::Discussion*)::{lambda(GameCore::Definition::Discussion const*, GameCore::Definition::Discussion const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Discussion**>, std::__1::__wrap_iter<GameCore::Definition::Discussion**>, GameCore::Definition::Discussion* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::push_back(GameCore::Definition::Discussion*)::{lambda(GameCore::Definition::Discussion const*, GameCore::Definition::Discussion const*)#1})@plt>
    0x22c23aa: mov    rdi,rbx
    0x22c23ad: mov    rsi,rax
    0x22c23b0: mov    rdx,r14
    0x22c23b3: call   1e82f80 <std::__1::__wrap_iter<GameCore::Definition::Discussion**> std::__1::vector<GameCore::Definition::Discussion*, std::__1::allocator<GameCore::Definition::Discussion*> >::emplace<GameCore::Definition::Discussion*&>(std::__1::__wrap_iter<GameCore::Definition::Discussion* const*>, GameCore::Definition::Discussion*&)@plt>
    0x22c23b8: add    rsp,0x8
    0x22c23bc: pop    rbx
    0x22c23bd: pop    r14
    0x22c23bf: ret
    */
    throw "TODO: reconstruct 0x22c2360";
}
// XP2 pending 0x228cdd0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::begin() {
    /* XP2 assembly
    0x228cdd0: mov    rax,QWORD PTR [rdi]
    0x228cdd3: ret
    */
    throw "TODO: reconstruct 0x228cdd0";
}
// XP2 pending 0x2c4f980
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::begin() const {
    /* XP2 assembly
    0x2c4f980: mov    rax,QWORD PTR [rdi]
    0x2c4f983: ret
    */
    throw "TODO: reconstruct 0x2c4f980";
}
// XP2 pending 0x228cde0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::end() {
    /* XP2 assembly
    0x228cde0: mov    rax,QWORD PTR [rdi+0x8]
    0x228cde4: ret
    */
    throw "TODO: reconstruct 0x228cde0";
}
// XP2 pending 0x2c4f990
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::end() const {
    /* XP2 assembly
    0x2c4f990: mov    rax,QWORD PTR [rdi+0x8]
    0x2c4f994: ret
    */
    throw "TODO: reconstruct 0x2c4f990";
}
// XP2 pending 0x210e460
const GameCore::Definition::Discussion * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x210e460: push   rbp
    0x210e461: push   r15
    0x210e463: push   r14
    0x210e465: push   rbx
    0x210e466: push   rax
    0x210e467: mov    r15d,esi
    0x210e46a: mov    rbx,QWORD PTR [rdi]
    0x210e46d: mov    rbp,QWORD PTR [rdi+0x8]
    0x210e471: xor    r14d,r14d
    0x210e474: cmp    rbx,rbp
    0x210e477: je     210e49b
    0x210e479: nop    DWORD PTR [rax+0x0]
    0x210e480: mov    rdi,QWORD PTR [rbx]
    0x210e483: call   1e3b7c0 <GameCore::Definition::Discussion::GetDatabaseRowId() const@plt>
    0x210e488: cmp    eax,r15d
    0x210e48b: je     210e498
    0x210e48d: add    rbx,0x8
    0x210e491: cmp    rbp,rbx
    0x210e494: jne    210e480
    0x210e496: jmp    210e49b
    0x210e498: mov    r14,QWORD PTR [rbx]
    0x210e49b: mov    rax,r14
    0x210e49e: add    rsp,0x8
    0x210e4a2: pop    rbx
    0x210e4a3: pop    r14
    0x210e4a5: pop    r15
    0x210e4a7: pop    rbp
    0x210e4a8: ret
    */
    throw "TODO: reconstruct 0x210e460";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>
// XP2 pending 0x2246970
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246970: xorps  xmm0,xmm0
    0x2246973: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246977: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224697b: movups XMMWORD PTR [rdi],xmm0
    0x224697e: ret
    */
    throw "TODO: reconstruct 0x2246970";
}
// XP2 pending 0x2249530
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2249530: push   rbx
    0x2249531: mov    rbx,rdi
    0x2249534: call   1ec38e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>::clear()@plt>
    0x2249539: lea    rdi,[rbx+0x18]
    0x224953d: call   1f91710 <std::__1::__vector_base<GameCore::Definition::DistrictReplace*, std::__1::allocator<GameCore::Definition::DistrictReplace*> >::~__vector_base()@plt>
    0x2249542: mov    rdi,rbx
    0x2249545: pop    rbx
    0x2249546: jmp    1f91710 <std::__1::__vector_base<GameCore::Definition::DistrictReplace*, std::__1::allocator<GameCore::Definition::DistrictReplace*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2249530";
}
// XP2 pending 0x22a01a0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>::clear() {
    /* XP2 assembly
    0x22a01a0: push   r15
    0x22a01a2: push   r14
    0x22a01a4: push   rbx
    0x22a01a5: mov    r14,rdi
    0x22a01a8: mov    rbx,QWORD PTR [r14]
    0x22a01ab: mov    r15,QWORD PTR [r14+0x8]
    0x22a01af: cmp    rbx,r15
    0x22a01b2: je     22a01d7
    0x22a01b4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a01c0: mov    rdi,QWORD PTR [rbx]
    0x22a01c3: test   rdi,rdi
    0x22a01c6: je     22a01ce
    0x22a01c8: mov    rax,QWORD PTR [rdi]
    0x22a01cb: call   QWORD PTR [rax+0x8]
    0x22a01ce: add    rbx,0x8
    0x22a01d2: cmp    r15,rbx
    0x22a01d5: jne    22a01c0
    0x22a01d7: mov    rax,QWORD PTR [r14]
    0x22a01da: mov    rcx,QWORD PTR [r14+0x18]
    0x22a01de: mov    QWORD PTR [r14+0x8],rax
    0x22a01e2: mov    QWORD PTR [r14+0x20],rcx
    0x22a01e6: pop    rbx
    0x22a01e7: pop    r14
    0x22a01e9: pop    r15
    0x22a01eb: ret
    */
    throw "TODO: reconstruct 0x22a01a0";
}
// XP2 pending 0x22c4d60
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22c4d60: push   r14
    0x22c4d62: push   rbx
    0x22c4d63: push   rax
    0x22c4d64: mov    rbx,rdi
    0x22c4d67: mov    r14d,esi
    0x22c4d6a: mov    rsi,r14
    0x22c4d6d: call   1efa9a0 <std::__1::vector<GameCore::Definition::DistrictReplace*, std::__1::allocator<GameCore::Definition::DistrictReplace*> >::reserve(unsigned long)@plt>
    0x22c4d72: add    rbx,0x18
    0x22c4d76: mov    rdi,rbx
    0x22c4d79: mov    rsi,r14
    0x22c4d7c: add    rsp,0x8
    0x22c4d80: pop    rbx
    0x22c4d81: pop    r14
    0x22c4d83: jmp    1efa9a0 <std::__1::vector<GameCore::Definition::DistrictReplace*, std::__1::allocator<GameCore::Definition::DistrictReplace*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22c4d60";
}
// XP2 pending 0x22c4db0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>::push_back(GameCore::Definition::DistrictReplace * value) {
    /* XP2 assembly
    0x22c4db0: push   r14
    0x22c4db2: push   rbx
    0x22c4db3: push   rax
    0x22c4db4: mov    rbx,rdi
    0x22c4db7: mov    QWORD PTR [rsp],rsi
    0x22c4dbb: test   rsi,rsi
    0x22c4dbe: je     22c4e08
    0x22c4dc0: mov    rax,QWORD PTR [rbx+0x8]
    0x22c4dc4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22c4dc8: jae    22c4dd8
    0x22c4dca: mov    rcx,QWORD PTR [rsp]
    0x22c4dce: mov    QWORD PTR [rax],rcx
    0x22c4dd1: add    QWORD PTR [rbx+0x8],0x8
    0x22c4dd6: jmp    22c4de3
    0x22c4dd8: mov    rsi,rsp
    0x22c4ddb: mov    rdi,rbx
    0x22c4dde: call   1eb52e0 <void std::__1::vector<GameCore::Definition::DistrictReplace*, std::__1::allocator<GameCore::Definition::DistrictReplace*> >::__emplace_back_slow_path<GameCore::Definition::DistrictReplace*&>(GameCore::Definition::DistrictReplace*&)@plt>
    0x22c4de3: mov    rdi,QWORD PTR [rbx+0x18]
    0x22c4de7: mov    rsi,QWORD PTR [rbx+0x20]
    0x22c4deb: lea    rbx,[rbx+0x18]
    0x22c4def: mov    r14,rsp
    0x22c4df2: mov    rdx,r14
    0x22c4df5: call   1eeaa60 <std::__1::__wrap_iter<GameCore::Definition::DistrictReplace**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::DistrictReplace**>, GameCore::Definition::DistrictReplace*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>::push_back(GameCore::Definition::DistrictReplace*)::{lambda(GameCore::Definition::DistrictReplace const*, GameCore::Definition::DistrictReplace const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::DistrictReplace**>, std::__1::__wrap_iter<GameCore::Definition::DistrictReplace**>, GameCore::Definition::DistrictReplace* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>::push_back(GameCore::Definition::DistrictReplace*)::{lambda(GameCore::Definition::DistrictReplace const*, GameCore::Definition::DistrictReplace const*)#1})@plt>
    0x22c4dfa: mov    rdi,rbx
    0x22c4dfd: mov    rsi,rax
    0x22c4e00: mov    rdx,r14
    0x22c4e03: call   1ecbc30 <std::__1::__wrap_iter<GameCore::Definition::DistrictReplace**> std::__1::vector<GameCore::Definition::DistrictReplace*, std::__1::allocator<GameCore::Definition::DistrictReplace*> >::emplace<GameCore::Definition::DistrictReplace*&>(std::__1::__wrap_iter<GameCore::Definition::DistrictReplace* const*>, GameCore::Definition::DistrictReplace*&)@plt>
    0x22c4e08: add    rsp,0x8
    0x22c4e0c: pop    rbx
    0x22c4e0d: pop    r14
    0x22c4e0f: ret
    */
    throw "TODO: reconstruct 0x22c4db0";
}
// XP2 pending 0x228f9a0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>::begin() {
    /* XP2 assembly
    0x228f9a0: mov    rax,QWORD PTR [rdi]
    0x228f9a3: ret
    */
    throw "TODO: reconstruct 0x228f9a0";
}
// XP2 pending 0x2939420
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>::begin() const {
    /* XP2 assembly
    0x2939420: mov    rax,QWORD PTR [rdi]
    0x2939423: ret
    */
    throw "TODO: reconstruct 0x2939420";
}
// XP2 pending 0x228f9b0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>::end() {
    /* XP2 assembly
    0x228f9b0: mov    rax,QWORD PTR [rdi+0x8]
    0x228f9b4: ret
    */
    throw "TODO: reconstruct 0x228f9b0";
}
// XP2 pending 0x2939430
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>::end() const {
    /* XP2 assembly
    0x2939430: mov    rax,QWORD PTR [rdi+0x8]
    0x2939434: ret
    */
    throw "TODO: reconstruct 0x2939430";
}
// XP2 pending 0x228f1b0
const GameCore::Definition::DistrictReplace * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x228f1b0: push   rbp
    0x228f1b1: push   r15
    0x228f1b3: push   r14
    0x228f1b5: push   rbx
    0x228f1b6: push   rax
    0x228f1b7: mov    r15d,esi
    0x228f1ba: mov    rbx,QWORD PTR [rdi]
    0x228f1bd: mov    rbp,QWORD PTR [rdi+0x8]
    0x228f1c1: xor    r14d,r14d
    0x228f1c4: cmp    rbx,rbp
    0x228f1c7: je     228f1eb
    0x228f1c9: nop    DWORD PTR [rax+0x0]
    0x228f1d0: mov    rdi,QWORD PTR [rbx]
    0x228f1d3: call   1e6aee0 <GameCore::Definition::DistrictReplace::GetDatabaseRowId() const@plt>
    0x228f1d8: cmp    eax,r15d
    0x228f1db: je     228f1e8
    0x228f1dd: add    rbx,0x8
    0x228f1e1: cmp    rbp,rbx
    0x228f1e4: jne    228f1d0
    0x228f1e6: jmp    228f1eb
    0x228f1e8: mov    r14,QWORD PTR [rbx]
    0x228f1eb: mov    rax,r14
    0x228f1ee: add    rsp,0x8
    0x228f1f2: pop    rbx
    0x228f1f3: pop    r14
    0x228f1f5: pop    r15
    0x228f1f7: pop    rbp
    0x228f1f8: ret
    */
    throw "TODO: reconstruct 0x228f1b0";
}
// XP2 pending 0x22c4da0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>::size() const {
    /* XP2 assembly
    0x22c4da0: mov    rax,QWORD PTR [rdi+0x8]
    0x22c4da4: sub    rax,QWORD PTR [rdi]
    0x22c4da7: shr    rax,0x3
    0x22c4dab: ret
    */
    throw "TODO: reconstruct 0x22c4da0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2>
// XP2 pending 0x2246960
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246960: xorps  xmm0,xmm0
    0x2246963: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246967: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224696b: movups XMMWORD PTR [rdi],xmm0
    0x224696e: ret
    */
    throw "TODO: reconstruct 0x2246960";
}
// XP2 pending 0x2249550
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2249550: push   rbx
    0x2249551: mov    rbx,rdi
    0x2249554: call   1e65fa0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2>::clear()@plt>
    0x2249559: lea    rdi,[rbx+0x18]
    0x224955d: call   1e14580 <std::__1::__vector_base<GameCore::Definition::District_XP2*, std::__1::allocator<GameCore::Definition::District_XP2*> >::~__vector_base()@plt>
    0x2249562: mov    rdi,rbx
    0x2249565: pop    rbx
    0x2249566: jmp    1e14580 <std::__1::__vector_base<GameCore::Definition::District_XP2*, std::__1::allocator<GameCore::Definition::District_XP2*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2249550";
}
// XP2 pending 0x22a0130
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2>::clear() {
    /* XP2 assembly
    0x22a0130: push   r15
    0x22a0132: push   r14
    0x22a0134: push   rbx
    0x22a0135: mov    r14,rdi
    0x22a0138: mov    rbx,QWORD PTR [r14]
    0x22a013b: mov    r15,QWORD PTR [r14+0x8]
    0x22a013f: cmp    rbx,r15
    0x22a0142: je     22a0167
    0x22a0144: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a0150: mov    rdi,QWORD PTR [rbx]
    0x22a0153: test   rdi,rdi
    0x22a0156: je     22a015e
    0x22a0158: mov    rax,QWORD PTR [rdi]
    0x22a015b: call   QWORD PTR [rax+0x8]
    0x22a015e: add    rbx,0x8
    0x22a0162: cmp    r15,rbx
    0x22a0165: jne    22a0150
    0x22a0167: mov    rax,QWORD PTR [r14]
    0x22a016a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a016e: mov    QWORD PTR [r14+0x8],rax
    0x22a0172: mov    QWORD PTR [r14+0x20],rcx
    0x22a0176: pop    rbx
    0x22a0177: pop    r14
    0x22a0179: pop    r15
    0x22a017b: ret
    */
    throw "TODO: reconstruct 0x22a0130";
}
// XP2 pending 0x22c4540
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22c4540: push   r14
    0x22c4542: push   rbx
    0x22c4543: push   rax
    0x22c4544: mov    rbx,rdi
    0x22c4547: mov    r14d,esi
    0x22c454a: mov    rsi,r14
    0x22c454d: call   1fa7d00 <std::__1::vector<GameCore::Definition::District_XP2*, std::__1::allocator<GameCore::Definition::District_XP2*> >::reserve(unsigned long)@plt>
    0x22c4552: add    rbx,0x18
    0x22c4556: mov    rdi,rbx
    0x22c4559: mov    rsi,r14
    0x22c455c: add    rsp,0x8
    0x22c4560: pop    rbx
    0x22c4561: pop    r14
    0x22c4563: jmp    1fa7d00 <std::__1::vector<GameCore::Definition::District_XP2*, std::__1::allocator<GameCore::Definition::District_XP2*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22c4540";
}
// XP2 pending 0x22c4590
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2>::push_back(GameCore::Definition::District_XP2 * value) {
    /* XP2 assembly
    0x22c4590: push   r14
    0x22c4592: push   rbx
    0x22c4593: push   rax
    0x22c4594: mov    rbx,rdi
    0x22c4597: mov    QWORD PTR [rsp],rsi
    0x22c459b: test   rsi,rsi
    0x22c459e: je     22c45e8
    0x22c45a0: mov    rax,QWORD PTR [rbx+0x8]
    0x22c45a4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22c45a8: jae    22c45b8
    0x22c45aa: mov    rcx,QWORD PTR [rsp]
    0x22c45ae: mov    QWORD PTR [rax],rcx
    0x22c45b1: add    QWORD PTR [rbx+0x8],0x8
    0x22c45b6: jmp    22c45c3
    0x22c45b8: mov    rsi,rsp
    0x22c45bb: mov    rdi,rbx
    0x22c45be: call   1e22920 <void std::__1::vector<GameCore::Definition::District_XP2*, std::__1::allocator<GameCore::Definition::District_XP2*> >::__emplace_back_slow_path<GameCore::Definition::District_XP2*&>(GameCore::Definition::District_XP2*&)@plt>
    0x22c45c3: mov    rdi,QWORD PTR [rbx+0x18]
    0x22c45c7: mov    rsi,QWORD PTR [rbx+0x20]
    0x22c45cb: lea    rbx,[rbx+0x18]
    0x22c45cf: mov    r14,rsp
    0x22c45d2: mov    rdx,r14
    0x22c45d5: call   1e09770 <std::__1::__wrap_iter<GameCore::Definition::District_XP2**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::District_XP2**>, GameCore::Definition::District_XP2*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2>::push_back(GameCore::Definition::District_XP2*)::{lambda(GameCore::Definition::District_XP2 const*, GameCore::Definition::District_XP2 const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::District_XP2**>, std::__1::__wrap_iter<GameCore::Definition::District_XP2**>, GameCore::Definition::District_XP2* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2>::push_back(GameCore::Definition::District_XP2*)::{lambda(GameCore::Definition::District_XP2 const*, GameCore::Definition::District_XP2 const*)#1})@plt>
    0x22c45da: mov    rdi,rbx
    0x22c45dd: mov    rsi,rax
    0x22c45e0: mov    rdx,r14
    0x22c45e3: call   1e6a370 <std::__1::__wrap_iter<GameCore::Definition::District_XP2**> std::__1::vector<GameCore::Definition::District_XP2*, std::__1::allocator<GameCore::Definition::District_XP2*> >::emplace<GameCore::Definition::District_XP2*&>(std::__1::__wrap_iter<GameCore::Definition::District_XP2* const*>, GameCore::Definition::District_XP2*&)@plt>
    0x22c45e8: add    rsp,0x8
    0x22c45ec: pop    rbx
    0x22c45ed: pop    r14
    0x22c45ef: ret
    */
    throw "TODO: reconstruct 0x22c4590";
}
// XP2 pending 0x231bae0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2>::begin() {
    /* XP2 assembly
    0x231bae0: mov    rax,QWORD PTR [rdi]
    0x231bae3: ret
    */
    throw "TODO: reconstruct 0x231bae0";
}
// XP2 pending 0x288c5e0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2>::begin() const {
    /* XP2 assembly
    0x288c5e0: mov    rax,QWORD PTR [rdi]
    0x288c5e3: ret
    */
    throw "TODO: reconstruct 0x288c5e0";
}
// XP2 pending 0x231baf0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2>::end() {
    /* XP2 assembly
    0x231baf0: mov    rax,QWORD PTR [rdi+0x8]
    0x231baf4: ret
    */
    throw "TODO: reconstruct 0x231baf0";
}
// XP2 pending 0x288c5f0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2>::end() const {
    /* XP2 assembly
    0x288c5f0: mov    rax,QWORD PTR [rdi+0x8]
    0x288c5f4: ret
    */
    throw "TODO: reconstruct 0x288c5f0";
}
// XP2 pending 0x22c4580
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2>::size() const {
    /* XP2 assembly
    0x22c4580: mov    rax,QWORD PTR [rdi+0x8]
    0x22c4584: sub    rax,QWORD PTR [rdi]
    0x22c4587: shr    rax,0x3
    0x22c458b: ret
    */
    throw "TODO: reconstruct 0x22c4580";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>
// XP2 pending 0x2246990
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246990: xorps  xmm0,xmm0
    0x2246993: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246997: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224699b: movups XMMWORD PTR [rdi],xmm0
    0x224699e: ret
    */
    throw "TODO: reconstruct 0x2246990";
}
// XP2 pending 0x22494f0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22494f0: push   rbx
    0x22494f1: mov    rbx,rdi
    0x22494f4: call   1e86c20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>::clear()@plt>
    0x22494f9: lea    rdi,[rbx+0x18]
    0x22494fd: call   1ed5060 <std::__1::__vector_base<GameCore::Definition::EmergencyAlliance_XP2*, std::__1::allocator<GameCore::Definition::EmergencyAlliance_XP2*> >::~__vector_base()@plt>
    0x2249502: mov    rdi,rbx
    0x2249505: pop    rbx
    0x2249506: jmp    1ed5060 <std::__1::__vector_base<GameCore::Definition::EmergencyAlliance_XP2*, std::__1::allocator<GameCore::Definition::EmergencyAlliance_XP2*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x22494f0";
}
// XP2 pending 0x22a0280
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>::clear() {
    /* XP2 assembly
    0x22a0280: push   r15
    0x22a0282: push   r14
    0x22a0284: push   rbx
    0x22a0285: mov    r14,rdi
    0x22a0288: mov    rbx,QWORD PTR [r14]
    0x22a028b: mov    r15,QWORD PTR [r14+0x8]
    0x22a028f: cmp    rbx,r15
    0x22a0292: je     22a02b7
    0x22a0294: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a02a0: mov    rdi,QWORD PTR [rbx]
    0x22a02a3: test   rdi,rdi
    0x22a02a6: je     22a02ae
    0x22a02a8: mov    rax,QWORD PTR [rdi]
    0x22a02ab: call   QWORD PTR [rax+0x8]
    0x22a02ae: add    rbx,0x8
    0x22a02b2: cmp    r15,rbx
    0x22a02b5: jne    22a02a0
    0x22a02b7: mov    rax,QWORD PTR [r14]
    0x22a02ba: mov    rcx,QWORD PTR [r14+0x18]
    0x22a02be: mov    QWORD PTR [r14+0x8],rax
    0x22a02c2: mov    QWORD PTR [r14+0x20],rcx
    0x22a02c6: pop    rbx
    0x22a02c7: pop    r14
    0x22a02c9: pop    r15
    0x22a02cb: ret
    */
    throw "TODO: reconstruct 0x22a0280";
}
// XP2 pending 0x22c5db0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22c5db0: push   r14
    0x22c5db2: push   rbx
    0x22c5db3: push   rax
    0x22c5db4: mov    rbx,rdi
    0x22c5db7: mov    r14d,esi
    0x22c5dba: mov    rsi,r14
    0x22c5dbd: call   1e32f60 <std::__1::vector<GameCore::Definition::EmergencyAlliance_XP2*, std::__1::allocator<GameCore::Definition::EmergencyAlliance_XP2*> >::reserve(unsigned long)@plt>
    0x22c5dc2: add    rbx,0x18
    0x22c5dc6: mov    rdi,rbx
    0x22c5dc9: mov    rsi,r14
    0x22c5dcc: add    rsp,0x8
    0x22c5dd0: pop    rbx
    0x22c5dd1: pop    r14
    0x22c5dd3: jmp    1e32f60 <std::__1::vector<GameCore::Definition::EmergencyAlliance_XP2*, std::__1::allocator<GameCore::Definition::EmergencyAlliance_XP2*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22c5db0";
}
// XP2 pending 0x22c5e00
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>::push_back(GameCore::Definition::EmergencyAlliance_XP2 * value) {
    /* XP2 assembly
    0x22c5e00: push   r14
    0x22c5e02: push   rbx
    0x22c5e03: push   rax
    0x22c5e04: mov    rbx,rdi
    0x22c5e07: mov    QWORD PTR [rsp],rsi
    0x22c5e0b: test   rsi,rsi
    0x22c5e0e: je     22c5e58
    0x22c5e10: mov    rax,QWORD PTR [rbx+0x8]
    0x22c5e14: cmp    rax,QWORD PTR [rbx+0x10]
    0x22c5e18: jae    22c5e28
    0x22c5e1a: mov    rcx,QWORD PTR [rsp]
    0x22c5e1e: mov    QWORD PTR [rax],rcx
    0x22c5e21: add    QWORD PTR [rbx+0x8],0x8
    0x22c5e26: jmp    22c5e33
    0x22c5e28: mov    rsi,rsp
    0x22c5e2b: mov    rdi,rbx
    0x22c5e2e: call   1f2fa40 <void std::__1::vector<GameCore::Definition::EmergencyAlliance_XP2*, std::__1::allocator<GameCore::Definition::EmergencyAlliance_XP2*> >::__emplace_back_slow_path<GameCore::Definition::EmergencyAlliance_XP2*&>(GameCore::Definition::EmergencyAlliance_XP2*&)@plt>
    0x22c5e33: mov    rdi,QWORD PTR [rbx+0x18]
    0x22c5e37: mov    rsi,QWORD PTR [rbx+0x20]
    0x22c5e3b: lea    rbx,[rbx+0x18]
    0x22c5e3f: mov    r14,rsp
    0x22c5e42: mov    rdx,r14
    0x22c5e45: call   1e26e20 <std::__1::__wrap_iter<GameCore::Definition::EmergencyAlliance_XP2**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::EmergencyAlliance_XP2**>, GameCore::Definition::EmergencyAlliance_XP2*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>::push_back(GameCore::Definition::EmergencyAlliance_XP2*)::{lambda(GameCore::Definition::EmergencyAlliance_XP2 const*, GameCore::Definition::EmergencyAlliance_XP2 const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::EmergencyAlliance_XP2**>, std::__1::__wrap_iter<GameCore::Definition::EmergencyAlliance_XP2**>, GameCore::Definition::EmergencyAlliance_XP2* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>::push_back(GameCore::Definition::EmergencyAlliance_XP2*)::{lambda(GameCore::Definition::EmergencyAlliance_XP2 const*, GameCore::Definition::EmergencyAlliance_XP2 const*)#1})@plt>
    0x22c5e4a: mov    rdi,rbx
    0x22c5e4d: mov    rsi,rax
    0x22c5e50: mov    rdx,r14
    0x22c5e53: call   1ef5790 <std::__1::__wrap_iter<GameCore::Definition::EmergencyAlliance_XP2**> std::__1::vector<GameCore::Definition::EmergencyAlliance_XP2*, std::__1::allocator<GameCore::Definition::EmergencyAlliance_XP2*> >::emplace<GameCore::Definition::EmergencyAlliance_XP2*&>(std::__1::__wrap_iter<GameCore::Definition::EmergencyAlliance_XP2* const*>, GameCore::Definition::EmergencyAlliance_XP2*&)@plt>
    0x22c5e58: add    rsp,0x8
    0x22c5e5c: pop    rbx
    0x22c5e5d: pop    r14
    0x22c5e5f: ret
    */
    throw "TODO: reconstruct 0x22c5e00";
}
// XP2 pending 0x2290500
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>::begin() {
    /* XP2 assembly
    0x2290500: mov    rax,QWORD PTR [rdi]
    0x2290503: ret
    */
    throw "TODO: reconstruct 0x2290500";
}
// XP2 pending 0x2290510
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>::end() {
    /* XP2 assembly
    0x2290510: mov    rax,QWORD PTR [rdi+0x8]
    0x2290514: ret
    */
    throw "TODO: reconstruct 0x2290510";
}
// XP2 pending 0x22c5df0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>::size() const {
    /* XP2 assembly
    0x22c5df0: mov    rax,QWORD PTR [rdi+0x8]
    0x22c5df4: sub    rax,QWORD PTR [rdi]
    0x22c5df7: shr    rax,0x3
    0x22c5dfb: ret
    */
    throw "TODO: reconstruct 0x22c5df0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText>
// XP2 pending 0x22469b0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22469b0: xorps  xmm0,xmm0
    0x22469b3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x22469b7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x22469bb: movups XMMWORD PTR [rdi],xmm0
    0x22469be: ret
    */
    throw "TODO: reconstruct 0x22469b0";
}
// XP2 pending 0x22494b0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22494b0: push   rbx
    0x22494b1: mov    rbx,rdi
    0x22494b4: call   1e3bbf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText>::clear()@plt>
    0x22494b9: lea    rdi,[rbx+0x18]
    0x22494bd: call   1e3ec70 <std::__1::__vector_base<GameCore::Definition::EmergencyGoalText*, std::__1::allocator<GameCore::Definition::EmergencyGoalText*> >::~__vector_base()@plt>
    0x22494c2: mov    rdi,rbx
    0x22494c5: pop    rbx
    0x22494c6: jmp    1e3ec70 <std::__1::__vector_base<GameCore::Definition::EmergencyGoalText*, std::__1::allocator<GameCore::Definition::EmergencyGoalText*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x22494b0";
}
// XP2 pending 0x22a0360
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText>::clear() {
    /* XP2 assembly
    0x22a0360: push   r15
    0x22a0362: push   r14
    0x22a0364: push   rbx
    0x22a0365: mov    r14,rdi
    0x22a0368: mov    rbx,QWORD PTR [r14]
    0x22a036b: mov    r15,QWORD PTR [r14+0x8]
    0x22a036f: cmp    rbx,r15
    0x22a0372: je     22a0397
    0x22a0374: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a0380: mov    rdi,QWORD PTR [rbx]
    0x22a0383: test   rdi,rdi
    0x22a0386: je     22a038e
    0x22a0388: mov    rax,QWORD PTR [rdi]
    0x22a038b: call   QWORD PTR [rax+0x8]
    0x22a038e: add    rbx,0x8
    0x22a0392: cmp    r15,rbx
    0x22a0395: jne    22a0380
    0x22a0397: mov    rax,QWORD PTR [r14]
    0x22a039a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a039e: mov    QWORD PTR [r14+0x8],rax
    0x22a03a2: mov    QWORD PTR [r14+0x20],rcx
    0x22a03a6: pop    rbx
    0x22a03a7: pop    r14
    0x22a03a9: pop    r15
    0x22a03ab: ret
    */
    throw "TODO: reconstruct 0x22a0360";
}
// XP2 pending 0x22c68d0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22c68d0: push   r14
    0x22c68d2: push   rbx
    0x22c68d3: push   rax
    0x22c68d4: mov    rbx,rdi
    0x22c68d7: mov    r14d,esi
    0x22c68da: mov    rsi,r14
    0x22c68dd: call   1e0d530 <std::__1::vector<GameCore::Definition::EmergencyGoalText*, std::__1::allocator<GameCore::Definition::EmergencyGoalText*> >::reserve(unsigned long)@plt>
    0x22c68e2: add    rbx,0x18
    0x22c68e6: mov    rdi,rbx
    0x22c68e9: mov    rsi,r14
    0x22c68ec: add    rsp,0x8
    0x22c68f0: pop    rbx
    0x22c68f1: pop    r14
    0x22c68f3: jmp    1e0d530 <std::__1::vector<GameCore::Definition::EmergencyGoalText*, std::__1::allocator<GameCore::Definition::EmergencyGoalText*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22c68d0";
}
// XP2 pending 0x22c6920
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText>::push_back(GameCore::Definition::EmergencyGoalText * value) {
    /* XP2 assembly
    0x22c6920: push   r14
    0x22c6922: push   rbx
    0x22c6923: push   rax
    0x22c6924: mov    rbx,rdi
    0x22c6927: mov    QWORD PTR [rsp],rsi
    0x22c692b: test   rsi,rsi
    0x22c692e: je     22c6978
    0x22c6930: mov    rax,QWORD PTR [rbx+0x8]
    0x22c6934: cmp    rax,QWORD PTR [rbx+0x10]
    0x22c6938: jae    22c6948
    0x22c693a: mov    rcx,QWORD PTR [rsp]
    0x22c693e: mov    QWORD PTR [rax],rcx
    0x22c6941: add    QWORD PTR [rbx+0x8],0x8
    0x22c6946: jmp    22c6953
    0x22c6948: mov    rsi,rsp
    0x22c694b: mov    rdi,rbx
    0x22c694e: call   1f65690 <void std::__1::vector<GameCore::Definition::EmergencyGoalText*, std::__1::allocator<GameCore::Definition::EmergencyGoalText*> >::__emplace_back_slow_path<GameCore::Definition::EmergencyGoalText*&>(GameCore::Definition::EmergencyGoalText*&)@plt>
    0x22c6953: mov    rdi,QWORD PTR [rbx+0x18]
    0x22c6957: mov    rsi,QWORD PTR [rbx+0x20]
    0x22c695b: lea    rbx,[rbx+0x18]
    0x22c695f: mov    r14,rsp
    0x22c6962: mov    rdx,r14
    0x22c6965: call   1e23890 <std::__1::__wrap_iter<GameCore::Definition::EmergencyGoalText**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::EmergencyGoalText**>, GameCore::Definition::EmergencyGoalText*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText>::push_back(GameCore::Definition::EmergencyGoalText*)::{lambda(GameCore::Definition::EmergencyGoalText const*, GameCore::Definition::EmergencyGoalText const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::EmergencyGoalText**>, std::__1::__wrap_iter<GameCore::Definition::EmergencyGoalText**>, GameCore::Definition::EmergencyGoalText* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText>::push_back(GameCore::Definition::EmergencyGoalText*)::{lambda(GameCore::Definition::EmergencyGoalText const*, GameCore::Definition::EmergencyGoalText const*)#1})@plt>
    0x22c696a: mov    rdi,rbx
    0x22c696d: mov    rsi,rax
    0x22c6970: mov    rdx,r14
    0x22c6973: call   1e5eca0 <std::__1::__wrap_iter<GameCore::Definition::EmergencyGoalText**> std::__1::vector<GameCore::Definition::EmergencyGoalText*, std::__1::allocator<GameCore::Definition::EmergencyGoalText*> >::emplace<GameCore::Definition::EmergencyGoalText*&>(std::__1::__wrap_iter<GameCore::Definition::EmergencyGoalText* const*>, GameCore::Definition::EmergencyGoalText*&)@plt>
    0x22c6978: add    rsp,0x8
    0x22c697c: pop    rbx
    0x22c697d: pop    r14
    0x22c697f: ret
    */
    throw "TODO: reconstruct 0x22c6920";
}
// XP2 pending 0x231bc30
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText>::begin() {
    /* XP2 assembly
    0x231bc30: mov    rax,QWORD PTR [rdi]
    0x231bc33: ret
    */
    throw "TODO: reconstruct 0x231bc30";
}
// XP2 pending 0x231bc40
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText>::end() {
    /* XP2 assembly
    0x231bc40: mov    rax,QWORD PTR [rdi+0x8]
    0x231bc44: ret
    */
    throw "TODO: reconstruct 0x231bc40";
}
// XP2 pending 0x22900f0
const GameCore::Definition::EmergencyGoalText * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x22900f0: push   rbp
    0x22900f1: push   r15
    0x22900f3: push   r14
    0x22900f5: push   rbx
    0x22900f6: push   rax
    0x22900f7: mov    r15d,esi
    0x22900fa: mov    rbx,QWORD PTR [rdi]
    0x22900fd: mov    rbp,QWORD PTR [rdi+0x8]
    0x2290101: xor    r14d,r14d
    0x2290104: cmp    rbx,rbp
    0x2290107: je     229012b
    0x2290109: nop    DWORD PTR [rax+0x0]
    0x2290110: mov    rdi,QWORD PTR [rbx]
    0x2290113: call   1f91e50 <GameCore::Definition::EmergencyGoalText::GetDatabaseRowId() const@plt>
    0x2290118: cmp    eax,r15d
    0x229011b: je     2290128
    0x229011d: add    rbx,0x8
    0x2290121: cmp    rbp,rbx
    0x2290124: jne    2290110
    0x2290126: jmp    229012b
    0x2290128: mov    r14,QWORD PTR [rbx]
    0x229012b: mov    rax,r14
    0x229012e: add    rsp,0x8
    0x2290132: pop    rbx
    0x2290133: pop    r14
    0x2290135: pop    r15
    0x2290137: pop    rbp
    0x2290138: ret
    */
    throw "TODO: reconstruct 0x22900f0";
}
// XP2 pending 0x22c6910
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText>::size() const {
    /* XP2 assembly
    0x22c6910: mov    rax,QWORD PTR [rdi+0x8]
    0x22c6914: sub    rax,QWORD PTR [rdi]
    0x22c6917: shr    rax,0x3
    0x22c691b: ret
    */
    throw "TODO: reconstruct 0x22c6910";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource>
// XP2 pending 0x22469d0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22469d0: xorps  xmm0,xmm0
    0x22469d3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x22469d7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x22469db: movups XMMWORD PTR [rdi],xmm0
    0x22469de: ret
    */
    throw "TODO: reconstruct 0x22469d0";
}
// XP2 pending 0x2249470
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2249470: push   rbx
    0x2249471: mov    rbx,rdi
    0x2249474: call   1f2df90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource>::clear()@plt>
    0x2249479: lea    rdi,[rbx+0x18]
    0x224947d: call   1ec5cb0 <std::__1::__vector_base<GameCore::Definition::EmergencyScoreSource*, std::__1::allocator<GameCore::Definition::EmergencyScoreSource*> >::~__vector_base()@plt>
    0x2249482: mov    rdi,rbx
    0x2249485: pop    rbx
    0x2249486: jmp    1ec5cb0 <std::__1::__vector_base<GameCore::Definition::EmergencyScoreSource*, std::__1::allocator<GameCore::Definition::EmergencyScoreSource*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2249470";
}
// XP2 pending 0x22a0440
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource>::clear() {
    /* XP2 assembly
    0x22a0440: push   r15
    0x22a0442: push   r14
    0x22a0444: push   rbx
    0x22a0445: mov    r14,rdi
    0x22a0448: mov    rbx,QWORD PTR [r14]
    0x22a044b: mov    r15,QWORD PTR [r14+0x8]
    0x22a044f: cmp    rbx,r15
    0x22a0452: je     22a0477
    0x22a0454: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a0460: mov    rdi,QWORD PTR [rbx]
    0x22a0463: test   rdi,rdi
    0x22a0466: je     22a046e
    0x22a0468: mov    rax,QWORD PTR [rdi]
    0x22a046b: call   QWORD PTR [rax+0x8]
    0x22a046e: add    rbx,0x8
    0x22a0472: cmp    r15,rbx
    0x22a0475: jne    22a0460
    0x22a0477: mov    rax,QWORD PTR [r14]
    0x22a047a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a047e: mov    QWORD PTR [r14+0x8],rax
    0x22a0482: mov    QWORD PTR [r14+0x20],rcx
    0x22a0486: pop    rbx
    0x22a0487: pop    r14
    0x22a0489: pop    r15
    0x22a048b: ret
    */
    throw "TODO: reconstruct 0x22a0440";
}
// XP2 pending 0x22c7400
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22c7400: push   r14
    0x22c7402: push   rbx
    0x22c7403: push   rax
    0x22c7404: mov    rbx,rdi
    0x22c7407: mov    r14d,esi
    0x22c740a: mov    rsi,r14
    0x22c740d: call   1ebf5a0 <std::__1::vector<GameCore::Definition::EmergencyScoreSource*, std::__1::allocator<GameCore::Definition::EmergencyScoreSource*> >::reserve(unsigned long)@plt>
    0x22c7412: add    rbx,0x18
    0x22c7416: mov    rdi,rbx
    0x22c7419: mov    rsi,r14
    0x22c741c: add    rsp,0x8
    0x22c7420: pop    rbx
    0x22c7421: pop    r14
    0x22c7423: jmp    1ebf5a0 <std::__1::vector<GameCore::Definition::EmergencyScoreSource*, std::__1::allocator<GameCore::Definition::EmergencyScoreSource*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22c7400";
}
// XP2 pending 0x22c7450
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource>::push_back(GameCore::Definition::EmergencyScoreSource * value) {
    /* XP2 assembly
    0x22c7450: push   r14
    0x22c7452: push   rbx
    0x22c7453: push   rax
    0x22c7454: mov    rbx,rdi
    0x22c7457: mov    QWORD PTR [rsp],rsi
    0x22c745b: test   rsi,rsi
    0x22c745e: je     22c74a8
    0x22c7460: mov    rax,QWORD PTR [rbx+0x8]
    0x22c7464: cmp    rax,QWORD PTR [rbx+0x10]
    0x22c7468: jae    22c7478
    0x22c746a: mov    rcx,QWORD PTR [rsp]
    0x22c746e: mov    QWORD PTR [rax],rcx
    0x22c7471: add    QWORD PTR [rbx+0x8],0x8
    0x22c7476: jmp    22c7483
    0x22c7478: mov    rsi,rsp
    0x22c747b: mov    rdi,rbx
    0x22c747e: call   1f1c030 <void std::__1::vector<GameCore::Definition::EmergencyScoreSource*, std::__1::allocator<GameCore::Definition::EmergencyScoreSource*> >::__emplace_back_slow_path<GameCore::Definition::EmergencyScoreSource*&>(GameCore::Definition::EmergencyScoreSource*&)@plt>
    0x22c7483: mov    rdi,QWORD PTR [rbx+0x18]
    0x22c7487: mov    rsi,QWORD PTR [rbx+0x20]
    0x22c748b: lea    rbx,[rbx+0x18]
    0x22c748f: mov    r14,rsp
    0x22c7492: mov    rdx,r14
    0x22c7495: call   1ef6c80 <std::__1::__wrap_iter<GameCore::Definition::EmergencyScoreSource**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::EmergencyScoreSource**>, GameCore::Definition::EmergencyScoreSource*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource>::push_back(GameCore::Definition::EmergencyScoreSource*)::{lambda(GameCore::Definition::EmergencyScoreSource const*, GameCore::Definition::EmergencyScoreSource const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::EmergencyScoreSource**>, std::__1::__wrap_iter<GameCore::Definition::EmergencyScoreSource**>, GameCore::Definition::EmergencyScoreSource* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource>::push_back(GameCore::Definition::EmergencyScoreSource*)::{lambda(GameCore::Definition::EmergencyScoreSource const*, GameCore::Definition::EmergencyScoreSource const*)#1})@plt>
    0x22c749a: mov    rdi,rbx
    0x22c749d: mov    rsi,rax
    0x22c74a0: mov    rdx,r14
    0x22c74a3: call   1ecacd0 <std::__1::__wrap_iter<GameCore::Definition::EmergencyScoreSource**> std::__1::vector<GameCore::Definition::EmergencyScoreSource*, std::__1::allocator<GameCore::Definition::EmergencyScoreSource*> >::emplace<GameCore::Definition::EmergencyScoreSource*&>(std::__1::__wrap_iter<GameCore::Definition::EmergencyScoreSource* const*>, GameCore::Definition::EmergencyScoreSource*&)@plt>
    0x22c74a8: add    rsp,0x8
    0x22c74ac: pop    rbx
    0x22c74ad: pop    r14
    0x22c74af: ret
    */
    throw "TODO: reconstruct 0x22c7450";
}
// XP2 pending 0x231bcc0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource>::begin() {
    /* XP2 assembly
    0x231bcc0: mov    rax,QWORD PTR [rdi]
    0x231bcc3: ret
    */
    throw "TODO: reconstruct 0x231bcc0";
}
// XP2 pending 0x29388a0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource>::begin() const {
    /* XP2 assembly
    0x29388a0: mov    rax,QWORD PTR [rdi]
    0x29388a3: ret
    */
    throw "TODO: reconstruct 0x29388a0";
}
// XP2 pending 0x231bcd0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource>::end() {
    /* XP2 assembly
    0x231bcd0: mov    rax,QWORD PTR [rdi+0x8]
    0x231bcd4: ret
    */
    throw "TODO: reconstruct 0x231bcd0";
}
// XP2 pending 0x29388b0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource>::end() const {
    /* XP2 assembly
    0x29388b0: mov    rax,QWORD PTR [rdi+0x8]
    0x29388b4: ret
    */
    throw "TODO: reconstruct 0x29388b0";
}
// XP2 pending 0x2290880
const GameCore::Definition::EmergencyScoreSource * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2290880: push   rbp
    0x2290881: push   r15
    0x2290883: push   r14
    0x2290885: push   rbx
    0x2290886: push   rax
    0x2290887: mov    r15d,esi
    0x229088a: mov    rbx,QWORD PTR [rdi]
    0x229088d: mov    rbp,QWORD PTR [rdi+0x8]
    0x2290891: xor    r14d,r14d
    0x2290894: cmp    rbx,rbp
    0x2290897: je     22908bb
    0x2290899: nop    DWORD PTR [rax+0x0]
    0x22908a0: mov    rdi,QWORD PTR [rbx]
    0x22908a3: call   1fac780 <GameCore::Definition::EmergencyScoreSource::GetDatabaseRowId() const@plt>
    0x22908a8: cmp    eax,r15d
    0x22908ab: je     22908b8
    0x22908ad: add    rbx,0x8
    0x22908b1: cmp    rbp,rbx
    0x22908b4: jne    22908a0
    0x22908b6: jmp    22908bb
    0x22908b8: mov    r14,QWORD PTR [rbx]
    0x22908bb: mov    rax,r14
    0x22908be: add    rsp,0x8
    0x22908c2: pop    rbx
    0x22908c3: pop    r14
    0x22908c5: pop    r15
    0x22908c7: pop    rbp
    0x22908c8: ret
    */
    throw "TODO: reconstruct 0x2290880";
}
// XP2 pending 0x22c7440
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource>::size() const {
    /* XP2 assembly
    0x22c7440: mov    rax,QWORD PTR [rdi+0x8]
    0x22c7444: sub    rax,QWORD PTR [rdi]
    0x22c7447: shr    rax,0x3
    0x22c744b: ret
    */
    throw "TODO: reconstruct 0x22c7440";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText>
// XP2 pending 0x22469e0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22469e0: xorps  xmm0,xmm0
    0x22469e3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x22469e7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x22469eb: movups XMMWORD PTR [rdi],xmm0
    0x22469ee: ret
    */
    throw "TODO: reconstruct 0x22469e0";
}
// XP2 pending 0x2249450
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2249450: push   rbx
    0x2249451: mov    rbx,rdi
    0x2249454: call   1ec44c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText>::clear()@plt>
    0x2249459: lea    rdi,[rbx+0x18]
    0x224945d: call   1e78800 <std::__1::__vector_base<GameCore::Definition::EmergencyText*, std::__1::allocator<GameCore::Definition::EmergencyText*> >::~__vector_base()@plt>
    0x2249462: mov    rdi,rbx
    0x2249465: pop    rbx
    0x2249466: jmp    1e78800 <std::__1::__vector_base<GameCore::Definition::EmergencyText*, std::__1::allocator<GameCore::Definition::EmergencyText*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2249450";
}
// XP2 pending 0x22a04b0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText>::clear() {
    /* XP2 assembly
    0x22a04b0: push   r15
    0x22a04b2: push   r14
    0x22a04b4: push   rbx
    0x22a04b5: mov    r14,rdi
    0x22a04b8: mov    rbx,QWORD PTR [r14]
    0x22a04bb: mov    r15,QWORD PTR [r14+0x8]
    0x22a04bf: cmp    rbx,r15
    0x22a04c2: je     22a04e7
    0x22a04c4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a04d0: mov    rdi,QWORD PTR [rbx]
    0x22a04d3: test   rdi,rdi
    0x22a04d6: je     22a04de
    0x22a04d8: mov    rax,QWORD PTR [rdi]
    0x22a04db: call   QWORD PTR [rax+0x8]
    0x22a04de: add    rbx,0x8
    0x22a04e2: cmp    r15,rbx
    0x22a04e5: jne    22a04d0
    0x22a04e7: mov    rax,QWORD PTR [r14]
    0x22a04ea: mov    rcx,QWORD PTR [r14+0x18]
    0x22a04ee: mov    QWORD PTR [r14+0x8],rax
    0x22a04f2: mov    QWORD PTR [r14+0x20],rcx
    0x22a04f6: pop    rbx
    0x22a04f7: pop    r14
    0x22a04f9: pop    r15
    0x22a04fb: ret
    */
    throw "TODO: reconstruct 0x22a04b0";
}
// XP2 pending 0x22c7c30
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22c7c30: push   r14
    0x22c7c32: push   rbx
    0x22c7c33: push   rax
    0x22c7c34: mov    rbx,rdi
    0x22c7c37: mov    r14d,esi
    0x22c7c3a: mov    rsi,r14
    0x22c7c3d: call   1f03510 <std::__1::vector<GameCore::Definition::EmergencyText*, std::__1::allocator<GameCore::Definition::EmergencyText*> >::reserve(unsigned long)@plt>
    0x22c7c42: add    rbx,0x18
    0x22c7c46: mov    rdi,rbx
    0x22c7c49: mov    rsi,r14
    0x22c7c4c: add    rsp,0x8
    0x22c7c50: pop    rbx
    0x22c7c51: pop    r14
    0x22c7c53: jmp    1f03510 <std::__1::vector<GameCore::Definition::EmergencyText*, std::__1::allocator<GameCore::Definition::EmergencyText*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22c7c30";
}
// XP2 pending 0x22c7c80
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText>::push_back(GameCore::Definition::EmergencyText * value) {
    /* XP2 assembly
    0x22c7c80: push   r14
    0x22c7c82: push   rbx
    0x22c7c83: push   rax
    0x22c7c84: mov    rbx,rdi
    0x22c7c87: mov    QWORD PTR [rsp],rsi
    0x22c7c8b: test   rsi,rsi
    0x22c7c8e: je     22c7cd8
    0x22c7c90: mov    rax,QWORD PTR [rbx+0x8]
    0x22c7c94: cmp    rax,QWORD PTR [rbx+0x10]
    0x22c7c98: jae    22c7ca8
    0x22c7c9a: mov    rcx,QWORD PTR [rsp]
    0x22c7c9e: mov    QWORD PTR [rax],rcx
    0x22c7ca1: add    QWORD PTR [rbx+0x8],0x8
    0x22c7ca6: jmp    22c7cb3
    0x22c7ca8: mov    rsi,rsp
    0x22c7cab: mov    rdi,rbx
    0x22c7cae: call   1eb9f30 <void std::__1::vector<GameCore::Definition::EmergencyText*, std::__1::allocator<GameCore::Definition::EmergencyText*> >::__emplace_back_slow_path<GameCore::Definition::EmergencyText*&>(GameCore::Definition::EmergencyText*&)@plt>
    0x22c7cb3: mov    rdi,QWORD PTR [rbx+0x18]
    0x22c7cb7: mov    rsi,QWORD PTR [rbx+0x20]
    0x22c7cbb: lea    rbx,[rbx+0x18]
    0x22c7cbf: mov    r14,rsp
    0x22c7cc2: mov    rdx,r14
    0x22c7cc5: call   1e17070 <std::__1::__wrap_iter<GameCore::Definition::EmergencyText**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::EmergencyText**>, GameCore::Definition::EmergencyText*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText>::push_back(GameCore::Definition::EmergencyText*)::{lambda(GameCore::Definition::EmergencyText const*, GameCore::Definition::EmergencyText const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::EmergencyText**>, std::__1::__wrap_iter<GameCore::Definition::EmergencyText**>, GameCore::Definition::EmergencyText* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText>::push_back(GameCore::Definition::EmergencyText*)::{lambda(GameCore::Definition::EmergencyText const*, GameCore::Definition::EmergencyText const*)#1})@plt>
    0x22c7cca: mov    rdi,rbx
    0x22c7ccd: mov    rsi,rax
    0x22c7cd0: mov    rdx,r14
    0x22c7cd3: call   1eb4d50 <std::__1::__wrap_iter<GameCore::Definition::EmergencyText**> std::__1::vector<GameCore::Definition::EmergencyText*, std::__1::allocator<GameCore::Definition::EmergencyText*> >::emplace<GameCore::Definition::EmergencyText*&>(std::__1::__wrap_iter<GameCore::Definition::EmergencyText* const*>, GameCore::Definition::EmergencyText*&)@plt>
    0x22c7cd8: add    rsp,0x8
    0x22c7cdc: pop    rbx
    0x22c7cdd: pop    r14
    0x22c7cdf: ret
    */
    throw "TODO: reconstruct 0x22c7c80";
}
// XP2 pending 0x231bd40
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText>::begin() {
    /* XP2 assembly
    0x231bd40: mov    rax,QWORD PTR [rdi]
    0x231bd43: ret
    */
    throw "TODO: reconstruct 0x231bd40";
}
// XP2 pending 0x231bd50
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText>::end() {
    /* XP2 assembly
    0x231bd50: mov    rax,QWORD PTR [rdi+0x8]
    0x231bd54: ret
    */
    throw "TODO: reconstruct 0x231bd50";
}
// XP2 pending 0x2290060
const GameCore::Definition::EmergencyText * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2290060: push   rbp
    0x2290061: push   r15
    0x2290063: push   r14
    0x2290065: push   rbx
    0x2290066: push   rax
    0x2290067: mov    r15d,esi
    0x229006a: mov    rbx,QWORD PTR [rdi]
    0x229006d: mov    rbp,QWORD PTR [rdi+0x8]
    0x2290071: xor    r14d,r14d
    0x2290074: cmp    rbx,rbp
    0x2290077: je     229009b
    0x2290079: nop    DWORD PTR [rax+0x0]
    0x2290080: mov    rdi,QWORD PTR [rbx]
    0x2290083: call   1edff60 <GameCore::Definition::EmergencyText::GetDatabaseRowId() const@plt>
    0x2290088: cmp    eax,r15d
    0x229008b: je     2290098
    0x229008d: add    rbx,0x8
    0x2290091: cmp    rbp,rbx
    0x2290094: jne    2290080
    0x2290096: jmp    229009b
    0x2290098: mov    r14,QWORD PTR [rbx]
    0x229009b: mov    rax,r14
    0x229009e: add    rsp,0x8
    0x22900a2: pop    rbx
    0x22900a3: pop    r14
    0x22900a5: pop    r15
    0x22900a7: pop    rbp
    0x22900a8: ret
    */
    throw "TODO: reconstruct 0x2290060";
}
// XP2 pending 0x22c7c70
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText>::size() const {
    /* XP2 assembly
    0x22c7c70: mov    rax,QWORD PTR [rdi+0x8]
    0x22c7c74: sub    rax,QWORD PTR [rdi]
    0x22c7c77: shr    rax,0x3
    0x22c7c7b: ret
    */
    throw "TODO: reconstruct 0x22c7c70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>
// XP2 pending 0x22469f0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22469f0: xorps  xmm0,xmm0
    0x22469f3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x22469f7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x22469fb: movups XMMWORD PTR [rdi],xmm0
    0x22469fe: ret
    */
    throw "TODO: reconstruct 0x22469f0";
}
// XP2 pending 0x2249430
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2249430: push   rbx
    0x2249431: mov    rbx,rdi
    0x2249434: call   1e50fe0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::clear()@plt>
    0x2249439: lea    rdi,[rbx+0x18]
    0x224943d: call   1f0d3f0 <std::__1::__vector_base<GameCore::Definition::Era*, std::__1::allocator<GameCore::Definition::Era*> >::~__vector_base()@plt>
    0x2249442: mov    rdi,rbx
    0x2249445: pop    rbx
    0x2249446: jmp    1f0d3f0 <std::__1::__vector_base<GameCore::Definition::Era*, std::__1::allocator<GameCore::Definition::Era*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2249430";
}
// XP2 pending 0x22a0520
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::clear() {
    /* XP2 assembly
    0x22a0520: push   r15
    0x22a0522: push   r14
    0x22a0524: push   rbx
    0x22a0525: mov    r14,rdi
    0x22a0528: mov    rbx,QWORD PTR [r14]
    0x22a052b: mov    r15,QWORD PTR [r14+0x8]
    0x22a052f: cmp    rbx,r15
    0x22a0532: je     22a0557
    0x22a0534: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a0540: mov    rdi,QWORD PTR [rbx]
    0x22a0543: test   rdi,rdi
    0x22a0546: je     22a054e
    0x22a0548: mov    rax,QWORD PTR [rdi]
    0x22a054b: call   QWORD PTR [rax+0x8]
    0x22a054e: add    rbx,0x8
    0x22a0552: cmp    r15,rbx
    0x22a0555: jne    22a0540
    0x22a0557: mov    rax,QWORD PTR [r14]
    0x22a055a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a055e: mov    QWORD PTR [r14+0x8],rax
    0x22a0562: mov    QWORD PTR [r14+0x20],rcx
    0x22a0566: pop    rbx
    0x22a0567: pop    r14
    0x22a0569: pop    r15
    0x22a056b: ret
    */
    throw "TODO: reconstruct 0x22a0520";
}
// XP2 pending 0x22c8460
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22c8460: push   r14
    0x22c8462: push   rbx
    0x22c8463: push   rax
    0x22c8464: mov    rbx,rdi
    0x22c8467: mov    r14d,esi
    0x22c846a: mov    rsi,r14
    0x22c846d: call   1f63df0 <std::__1::vector<GameCore::Definition::Era*, std::__1::allocator<GameCore::Definition::Era*> >::reserve(unsigned long)@plt>
    0x22c8472: add    rbx,0x18
    0x22c8476: mov    rdi,rbx
    0x22c8479: mov    rsi,r14
    0x22c847c: add    rsp,0x8
    0x22c8480: pop    rbx
    0x22c8481: pop    r14
    0x22c8483: jmp    1f63df0 <std::__1::vector<GameCore::Definition::Era*, std::__1::allocator<GameCore::Definition::Era*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22c8460";
}
// XP2 pending 0x22c84a0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::push_back(GameCore::Definition::Era * value) {
    /* XP2 assembly
    0x22c84a0: push   r14
    0x22c84a2: push   rbx
    0x22c84a3: push   rax
    0x22c84a4: mov    rbx,rdi
    0x22c84a7: mov    QWORD PTR [rsp],rsi
    0x22c84ab: test   rsi,rsi
    0x22c84ae: je     22c84f8
    0x22c84b0: mov    rax,QWORD PTR [rbx+0x8]
    0x22c84b4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22c84b8: jae    22c84c8
    0x22c84ba: mov    rcx,QWORD PTR [rsp]
    0x22c84be: mov    QWORD PTR [rax],rcx
    0x22c84c1: add    QWORD PTR [rbx+0x8],0x8
    0x22c84c6: jmp    22c84d3
    0x22c84c8: mov    rsi,rsp
    0x22c84cb: mov    rdi,rbx
    0x22c84ce: call   1f6b1b0 <void std::__1::vector<GameCore::Definition::Era*, std::__1::allocator<GameCore::Definition::Era*> >::__emplace_back_slow_path<GameCore::Definition::Era*&>(GameCore::Definition::Era*&)@plt>
    0x22c84d3: mov    rdi,QWORD PTR [rbx+0x18]
    0x22c84d7: mov    rsi,QWORD PTR [rbx+0x20]
    0x22c84db: lea    rbx,[rbx+0x18]
    0x22c84df: mov    r14,rsp
    0x22c84e2: mov    rdx,r14
    0x22c84e5: call   1eb6c80 <std::__1::__wrap_iter<GameCore::Definition::Era**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Era**>, GameCore::Definition::Era*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::push_back(GameCore::Definition::Era*)::{lambda(GameCore::Definition::Era const*, GameCore::Definition::Era const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Era**>, std::__1::__wrap_iter<GameCore::Definition::Era**>, GameCore::Definition::Era* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::push_back(GameCore::Definition::Era*)::{lambda(GameCore::Definition::Era const*, GameCore::Definition::Era const*)#1})@plt>
    0x22c84ea: mov    rdi,rbx
    0x22c84ed: mov    rsi,rax
    0x22c84f0: mov    rdx,r14
    0x22c84f3: call   1eb0500 <std::__1::__wrap_iter<GameCore::Definition::Era**> std::__1::vector<GameCore::Definition::Era*, std::__1::allocator<GameCore::Definition::Era*> >::emplace<GameCore::Definition::Era*&>(std::__1::__wrap_iter<GameCore::Definition::Era* const*>, GameCore::Definition::Era*&)@plt>
    0x22c84f8: add    rsp,0x8
    0x22c84fc: pop    rbx
    0x22c84fd: pop    r14
    0x22c84ff: ret
    */
    throw "TODO: reconstruct 0x22c84a0";
}
// XP2 pending 0x2290c50
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::begin() {
    /* XP2 assembly
    0x2290c50: mov    rax,QWORD PTR [rdi]
    0x2290c53: ret
    */
    throw "TODO: reconstruct 0x2290c50";
}
// XP2 pending 0x20dfcb0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::begin() const {
    /* XP2 assembly
    0x20dfcb0: mov    rax,QWORD PTR [rdi]
    0x20dfcb3: ret
    */
    throw "TODO: reconstruct 0x20dfcb0";
}
// XP2 pending 0x2290c60
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::end() {
    /* XP2 assembly
    0x2290c60: mov    rax,QWORD PTR [rdi+0x8]
    0x2290c64: ret
    */
    throw "TODO: reconstruct 0x2290c60";
}
// XP2 pending 0x20dfcc0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::end() const {
    /* XP2 assembly
    0x20dfcc0: mov    rax,QWORD PTR [rdi+0x8]
    0x20dfcc4: ret
    */
    throw "TODO: reconstruct 0x20dfcc0";
}
// XP2 pending 0x2284180
const GameCore::Definition::Era * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2284180: push   rbp
    0x2284181: push   r15
    0x2284183: push   r14
    0x2284185: push   rbx
    0x2284186: push   rax
    0x2284187: mov    r15d,esi
    0x228418a: mov    rbx,QWORD PTR [rdi]
    0x228418d: mov    rbp,QWORD PTR [rdi+0x8]
    0x2284191: xor    r14d,r14d
    0x2284194: cmp    rbx,rbp
    0x2284197: je     22841bb
    0x2284199: nop    DWORD PTR [rax+0x0]
    0x22841a0: mov    rdi,QWORD PTR [rbx]
    0x22841a3: call   1f01b50 <GameCore::Definition::Era::GetDatabaseRowId() const@plt>
    0x22841a8: cmp    eax,r15d
    0x22841ab: je     22841b8
    0x22841ad: add    rbx,0x8
    0x22841b1: cmp    rbp,rbx
    0x22841b4: jne    22841a0
    0x22841b6: jmp    22841bb
    0x22841b8: mov    r14,QWORD PTR [rbx]
    0x22841bb: mov    rax,r14
    0x22841be: add    rsp,0x8
    0x22841c2: pop    rbx
    0x22841c3: pop    r14
    0x22841c5: pop    r15
    0x22841c7: pop    rbp
    0x22841c8: ret
    */
    throw "TODO: reconstruct 0x2284180";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP1>
// XP2 pending 0x2246a00
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP1>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246a00: xorps  xmm0,xmm0
    0x2246a03: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246a07: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2246a0b: movups XMMWORD PTR [rdi],xmm0
    0x2246a0e: ret
    */
    throw "TODO: reconstruct 0x2246a00";
}
// XP2 pending 0x2249410
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP1>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2249410: push   rbx
    0x2249411: mov    rbx,rdi
    0x2249414: call   1f44470 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP1>::clear()@plt>
    0x2249419: lea    rdi,[rbx+0x18]
    0x224941d: call   1e46700 <std::__1::__vector_base<GameCore::Definition::Era_XP1*, std::__1::allocator<GameCore::Definition::Era_XP1*> >::~__vector_base()@plt>
    0x2249422: mov    rdi,rbx
    0x2249425: pop    rbx
    0x2249426: jmp    1e46700 <std::__1::__vector_base<GameCore::Definition::Era_XP1*, std::__1::allocator<GameCore::Definition::Era_XP1*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2249410";
}
// XP2 pending 0x22a0590
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP1>::clear() {
    /* XP2 assembly
    0x22a0590: push   r15
    0x22a0592: push   r14
    0x22a0594: push   rbx
    0x22a0595: mov    r14,rdi
    0x22a0598: mov    rbx,QWORD PTR [r14]
    0x22a059b: mov    r15,QWORD PTR [r14+0x8]
    0x22a059f: cmp    rbx,r15
    0x22a05a2: je     22a05c7
    0x22a05a4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a05b0: mov    rdi,QWORD PTR [rbx]
    0x22a05b3: test   rdi,rdi
    0x22a05b6: je     22a05be
    0x22a05b8: mov    rax,QWORD PTR [rdi]
    0x22a05bb: call   QWORD PTR [rax+0x8]
    0x22a05be: add    rbx,0x8
    0x22a05c2: cmp    r15,rbx
    0x22a05c5: jne    22a05b0
    0x22a05c7: mov    rax,QWORD PTR [r14]
    0x22a05ca: mov    rcx,QWORD PTR [r14+0x18]
    0x22a05ce: mov    QWORD PTR [r14+0x8],rax
    0x22a05d2: mov    QWORD PTR [r14+0x20],rcx
    0x22a05d6: pop    rbx
    0x22a05d7: pop    r14
    0x22a05d9: pop    r15
    0x22a05db: ret
    */
    throw "TODO: reconstruct 0x22a0590";
}
// XP2 pending 0x22c8c70
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP1>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22c8c70: push   r14
    0x22c8c72: push   rbx
    0x22c8c73: push   rax
    0x22c8c74: mov    rbx,rdi
    0x22c8c77: mov    r14d,esi
    0x22c8c7a: mov    rsi,r14
    0x22c8c7d: call   1f843a0 <std::__1::vector<GameCore::Definition::Era_XP1*, std::__1::allocator<GameCore::Definition::Era_XP1*> >::reserve(unsigned long)@plt>
    0x22c8c82: add    rbx,0x18
    0x22c8c86: mov    rdi,rbx
    0x22c8c89: mov    rsi,r14
    0x22c8c8c: add    rsp,0x8
    0x22c8c90: pop    rbx
    0x22c8c91: pop    r14
    0x22c8c93: jmp    1f843a0 <std::__1::vector<GameCore::Definition::Era_XP1*, std::__1::allocator<GameCore::Definition::Era_XP1*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22c8c70";
}
// XP2 pending 0x22c8cc0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP1>::push_back(GameCore::Definition::Era_XP1 * value) {
    /* XP2 assembly
    0x22c8cc0: push   r14
    0x22c8cc2: push   rbx
    0x22c8cc3: push   rax
    0x22c8cc4: mov    rbx,rdi
    0x22c8cc7: mov    QWORD PTR [rsp],rsi
    0x22c8ccb: test   rsi,rsi
    0x22c8cce: je     22c8d18
    0x22c8cd0: mov    rax,QWORD PTR [rbx+0x8]
    0x22c8cd4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22c8cd8: jae    22c8ce8
    0x22c8cda: mov    rcx,QWORD PTR [rsp]
    0x22c8cde: mov    QWORD PTR [rax],rcx
    0x22c8ce1: add    QWORD PTR [rbx+0x8],0x8
    0x22c8ce6: jmp    22c8cf3
    0x22c8ce8: mov    rsi,rsp
    0x22c8ceb: mov    rdi,rbx
    0x22c8cee: call   1ebbaa0 <void std::__1::vector<GameCore::Definition::Era_XP1*, std::__1::allocator<GameCore::Definition::Era_XP1*> >::__emplace_back_slow_path<GameCore::Definition::Era_XP1*&>(GameCore::Definition::Era_XP1*&)@plt>
    0x22c8cf3: mov    rdi,QWORD PTR [rbx+0x18]
    0x22c8cf7: mov    rsi,QWORD PTR [rbx+0x20]
    0x22c8cfb: lea    rbx,[rbx+0x18]
    0x22c8cff: mov    r14,rsp
    0x22c8d02: mov    rdx,r14
    0x22c8d05: call   1e0bc60 <std::__1::__wrap_iter<GameCore::Definition::Era_XP1**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Era_XP1**>, GameCore::Definition::Era_XP1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP1>::push_back(GameCore::Definition::Era_XP1*)::{lambda(GameCore::Definition::Era_XP1 const*, GameCore::Definition::Era_XP1 const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Era_XP1**>, std::__1::__wrap_iter<GameCore::Definition::Era_XP1**>, GameCore::Definition::Era_XP1* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP1>::push_back(GameCore::Definition::Era_XP1*)::{lambda(GameCore::Definition::Era_XP1 const*, GameCore::Definition::Era_XP1 const*)#1})@plt>
    0x22c8d0a: mov    rdi,rbx
    0x22c8d0d: mov    rsi,rax
    0x22c8d10: mov    rdx,r14
    0x22c8d13: call   1f68be0 <std::__1::__wrap_iter<GameCore::Definition::Era_XP1**> std::__1::vector<GameCore::Definition::Era_XP1*, std::__1::allocator<GameCore::Definition::Era_XP1*> >::emplace<GameCore::Definition::Era_XP1*&>(std::__1::__wrap_iter<GameCore::Definition::Era_XP1* const*>, GameCore::Definition::Era_XP1*&)@plt>
    0x22c8d18: add    rsp,0x8
    0x22c8d1c: pop    rbx
    0x22c8d1d: pop    r14
    0x22c8d1f: ret
    */
    throw "TODO: reconstruct 0x22c8cc0";
}
// XP2 pending 0x231bdd0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP1>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP1>::begin() {
    /* XP2 assembly
    0x231bdd0: mov    rax,QWORD PTR [rdi]
    0x231bdd3: ret
    */
    throw "TODO: reconstruct 0x231bdd0";
}
// XP2 pending 0x231bde0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP1>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP1>::end() {
    /* XP2 assembly
    0x231bde0: mov    rax,QWORD PTR [rdi+0x8]
    0x231bde4: ret
    */
    throw "TODO: reconstruct 0x231bde0";
}
// XP2 pending 0x22c8cb0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP1>::size() const {
    /* XP2 assembly
    0x22c8cb0: mov    rax,QWORD PTR [rdi+0x8]
    0x22c8cb4: sub    rax,QWORD PTR [rdi]
    0x22c8cb7: shr    rax,0x3
    0x22c8cbb: ret
    */
    throw "TODO: reconstruct 0x22c8cb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP2>
// XP2 pending 0x2246a10
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP2>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246a10: xorps  xmm0,xmm0
    0x2246a13: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246a17: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2246a1b: movups XMMWORD PTR [rdi],xmm0
    0x2246a1e: ret
    */
    throw "TODO: reconstruct 0x2246a10";
}
// XP2 pending 0x22493f0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP2>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22493f0: push   rbx
    0x22493f1: mov    rbx,rdi
    0x22493f4: call   1f359f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP2>::clear()@plt>
    0x22493f9: lea    rdi,[rbx+0x18]
    0x22493fd: call   1e1f650 <std::__1::__vector_base<GameCore::Definition::Era_XP2*, std::__1::allocator<GameCore::Definition::Era_XP2*> >::~__vector_base()@plt>
    0x2249402: mov    rdi,rbx
    0x2249405: pop    rbx
    0x2249406: jmp    1e1f650 <std::__1::__vector_base<GameCore::Definition::Era_XP2*, std::__1::allocator<GameCore::Definition::Era_XP2*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x22493f0";
}
// XP2 pending 0x22a0600
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP2>::clear() {
    /* XP2 assembly
    0x22a0600: push   r15
    0x22a0602: push   r14
    0x22a0604: push   rbx
    0x22a0605: mov    r14,rdi
    0x22a0608: mov    rbx,QWORD PTR [r14]
    0x22a060b: mov    r15,QWORD PTR [r14+0x8]
    0x22a060f: cmp    rbx,r15
    0x22a0612: je     22a0637
    0x22a0614: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a0620: mov    rdi,QWORD PTR [rbx]
    0x22a0623: test   rdi,rdi
    0x22a0626: je     22a062e
    0x22a0628: mov    rax,QWORD PTR [rdi]
    0x22a062b: call   QWORD PTR [rax+0x8]
    0x22a062e: add    rbx,0x8
    0x22a0632: cmp    r15,rbx
    0x22a0635: jne    22a0620
    0x22a0637: mov    rax,QWORD PTR [r14]
    0x22a063a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a063e: mov    QWORD PTR [r14+0x8],rax
    0x22a0642: mov    QWORD PTR [r14+0x20],rcx
    0x22a0646: pop    rbx
    0x22a0647: pop    r14
    0x22a0649: pop    r15
    0x22a064b: ret
    */
    throw "TODO: reconstruct 0x22a0600";
}
// XP2 pending 0x22c94a0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP2>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22c94a0: push   r14
    0x22c94a2: push   rbx
    0x22c94a3: push   rax
    0x22c94a4: mov    rbx,rdi
    0x22c94a7: mov    r14d,esi
    0x22c94aa: mov    rsi,r14
    0x22c94ad: call   1eca360 <std::__1::vector<GameCore::Definition::Era_XP2*, std::__1::allocator<GameCore::Definition::Era_XP2*> >::reserve(unsigned long)@plt>
    0x22c94b2: add    rbx,0x18
    0x22c94b6: mov    rdi,rbx
    0x22c94b9: mov    rsi,r14
    0x22c94bc: add    rsp,0x8
    0x22c94c0: pop    rbx
    0x22c94c1: pop    r14
    0x22c94c3: jmp    1eca360 <std::__1::vector<GameCore::Definition::Era_XP2*, std::__1::allocator<GameCore::Definition::Era_XP2*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22c94a0";
}
// XP2 pending 0x22c94f0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP2>::push_back(GameCore::Definition::Era_XP2 * value) {
    /* XP2 assembly
    0x22c94f0: push   r14
    0x22c94f2: push   rbx
    0x22c94f3: push   rax
    0x22c94f4: mov    rbx,rdi
    0x22c94f7: mov    QWORD PTR [rsp],rsi
    0x22c94fb: test   rsi,rsi
    0x22c94fe: je     22c9548
    0x22c9500: mov    rax,QWORD PTR [rbx+0x8]
    0x22c9504: cmp    rax,QWORD PTR [rbx+0x10]
    0x22c9508: jae    22c9518
    0x22c950a: mov    rcx,QWORD PTR [rsp]
    0x22c950e: mov    QWORD PTR [rax],rcx
    0x22c9511: add    QWORD PTR [rbx+0x8],0x8
    0x22c9516: jmp    22c9523
    0x22c9518: mov    rsi,rsp
    0x22c951b: mov    rdi,rbx
    0x22c951e: call   1e8ec60 <void std::__1::vector<GameCore::Definition::Era_XP2*, std::__1::allocator<GameCore::Definition::Era_XP2*> >::__emplace_back_slow_path<GameCore::Definition::Era_XP2*&>(GameCore::Definition::Era_XP2*&)@plt>
    0x22c9523: mov    rdi,QWORD PTR [rbx+0x18]
    0x22c9527: mov    rsi,QWORD PTR [rbx+0x20]
    0x22c952b: lea    rbx,[rbx+0x18]
    0x22c952f: mov    r14,rsp
    0x22c9532: mov    rdx,r14
    0x22c9535: call   1f981a0 <std::__1::__wrap_iter<GameCore::Definition::Era_XP2**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Era_XP2**>, GameCore::Definition::Era_XP2*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP2>::push_back(GameCore::Definition::Era_XP2*)::{lambda(GameCore::Definition::Era_XP2 const*, GameCore::Definition::Era_XP2 const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Era_XP2**>, std::__1::__wrap_iter<GameCore::Definition::Era_XP2**>, GameCore::Definition::Era_XP2* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP2>::push_back(GameCore::Definition::Era_XP2*)::{lambda(GameCore::Definition::Era_XP2 const*, GameCore::Definition::Era_XP2 const*)#1})@plt>
    0x22c953a: mov    rdi,rbx
    0x22c953d: mov    rsi,rax
    0x22c9540: mov    rdx,r14
    0x22c9543: call   1f81d90 <std::__1::__wrap_iter<GameCore::Definition::Era_XP2**> std::__1::vector<GameCore::Definition::Era_XP2*, std::__1::allocator<GameCore::Definition::Era_XP2*> >::emplace<GameCore::Definition::Era_XP2*&>(std::__1::__wrap_iter<GameCore::Definition::Era_XP2* const*>, GameCore::Definition::Era_XP2*&)@plt>
    0x22c9548: add    rsp,0x8
    0x22c954c: pop    rbx
    0x22c954d: pop    r14
    0x22c954f: ret
    */
    throw "TODO: reconstruct 0x22c94f0";
}
// XP2 pending 0x231be30
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP2>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP2>::begin() {
    /* XP2 assembly
    0x231be30: mov    rax,QWORD PTR [rdi]
    0x231be33: ret
    */
    throw "TODO: reconstruct 0x231be30";
}
// XP2 pending 0x231be40
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP2>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP2>::end() {
    /* XP2 assembly
    0x231be40: mov    rax,QWORD PTR [rdi+0x8]
    0x231be44: ret
    */
    throw "TODO: reconstruct 0x231be40";
}
// XP2 pending 0x22c94e0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP2>::size() const {
    /* XP2 assembly
    0x22c94e0: mov    rax,QWORD PTR [rdi+0x8]
    0x22c94e4: sub    rax,QWORD PTR [rdi]
    0x22c94e7: shr    rax,0x3
    0x22c94eb: ret
    */
    throw "TODO: reconstruct 0x22c94e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>
// XP2 pending 0x2246a70
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246a70: xorps  xmm0,xmm0
    0x2246a73: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246a77: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2246a7b: movups XMMWORD PTR [rdi],xmm0
    0x2246a7e: ret
    */
    throw "TODO: reconstruct 0x2246a70";
}
// XP2 pending 0x2249330
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2249330: push   rbx
    0x2249331: mov    rbx,rdi
    0x2249334: call   1e377c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::clear()@plt>
    0x2249339: lea    rdi,[rbx+0x18]
    0x224933d: call   1f80b50 <std::__1::__vector_base<GameCore::Definition::Feature*, std::__1::allocator<GameCore::Definition::Feature*> >::~__vector_base()@plt>
    0x2249342: mov    rdi,rbx
    0x2249345: pop    rbx
    0x2249346: jmp    1f80b50 <std::__1::__vector_base<GameCore::Definition::Feature*, std::__1::allocator<GameCore::Definition::Feature*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2249330";
}
// XP2 pending 0x22a08a0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::clear() {
    /* XP2 assembly
    0x22a08a0: push   r15
    0x22a08a2: push   r14
    0x22a08a4: push   rbx
    0x22a08a5: mov    r14,rdi
    0x22a08a8: mov    rbx,QWORD PTR [r14]
    0x22a08ab: mov    r15,QWORD PTR [r14+0x8]
    0x22a08af: cmp    rbx,r15
    0x22a08b2: je     22a08d7
    0x22a08b4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a08c0: mov    rdi,QWORD PTR [rbx]
    0x22a08c3: test   rdi,rdi
    0x22a08c6: je     22a08ce
    0x22a08c8: mov    rax,QWORD PTR [rdi]
    0x22a08cb: call   QWORD PTR [rax+0x8]
    0x22a08ce: add    rbx,0x8
    0x22a08d2: cmp    r15,rbx
    0x22a08d5: jne    22a08c0
    0x22a08d7: mov    rax,QWORD PTR [r14]
    0x22a08da: mov    rcx,QWORD PTR [r14+0x18]
    0x22a08de: mov    QWORD PTR [r14+0x8],rax
    0x22a08e2: mov    QWORD PTR [r14+0x20],rcx
    0x22a08e6: pop    rbx
    0x22a08e7: pop    r14
    0x22a08e9: pop    r15
    0x22a08eb: ret
    */
    throw "TODO: reconstruct 0x22a08a0";
}
// XP2 pending 0x22cabd0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22cabd0: push   r14
    0x22cabd2: push   rbx
    0x22cabd3: push   rax
    0x22cabd4: mov    rbx,rdi
    0x22cabd7: mov    r14d,esi
    0x22cabda: mov    rsi,r14
    0x22cabdd: call   1f2a610 <std::__1::vector<GameCore::Definition::Feature*, std::__1::allocator<GameCore::Definition::Feature*> >::reserve(unsigned long)@plt>
    0x22cabe2: add    rbx,0x18
    0x22cabe6: mov    rdi,rbx
    0x22cabe9: mov    rsi,r14
    0x22cabec: add    rsp,0x8
    0x22cabf0: pop    rbx
    0x22cabf1: pop    r14
    0x22cabf3: jmp    1f2a610 <std::__1::vector<GameCore::Definition::Feature*, std::__1::allocator<GameCore::Definition::Feature*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22cabd0";
}
// XP2 pending 0x22cac10
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::push_back(GameCore::Definition::Feature * value) {
    /* XP2 assembly
    0x22cac10: push   r14
    0x22cac12: push   rbx
    0x22cac13: push   rax
    0x22cac14: mov    rbx,rdi
    0x22cac17: mov    QWORD PTR [rsp],rsi
    0x22cac1b: test   rsi,rsi
    0x22cac1e: je     22cac68
    0x22cac20: mov    rax,QWORD PTR [rbx+0x8]
    0x22cac24: cmp    rax,QWORD PTR [rbx+0x10]
    0x22cac28: jae    22cac38
    0x22cac2a: mov    rcx,QWORD PTR [rsp]
    0x22cac2e: mov    QWORD PTR [rax],rcx
    0x22cac31: add    QWORD PTR [rbx+0x8],0x8
    0x22cac36: jmp    22cac43
    0x22cac38: mov    rsi,rsp
    0x22cac3b: mov    rdi,rbx
    0x22cac3e: call   1e63070 <void std::__1::vector<GameCore::Definition::Feature*, std::__1::allocator<GameCore::Definition::Feature*> >::__emplace_back_slow_path<GameCore::Definition::Feature*&>(GameCore::Definition::Feature*&)@plt>
    0x22cac43: mov    rdi,QWORD PTR [rbx+0x18]
    0x22cac47: mov    rsi,QWORD PTR [rbx+0x20]
    0x22cac4b: lea    rbx,[rbx+0x18]
    0x22cac4f: mov    r14,rsp
    0x22cac52: mov    rdx,r14
    0x22cac55: call   1e6ceb0 <std::__1::__wrap_iter<GameCore::Definition::Feature**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Feature**>, GameCore::Definition::Feature*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::push_back(GameCore::Definition::Feature*)::{lambda(GameCore::Definition::Feature const*, GameCore::Definition::Feature const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Feature**>, std::__1::__wrap_iter<GameCore::Definition::Feature**>, GameCore::Definition::Feature* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::push_back(GameCore::Definition::Feature*)::{lambda(GameCore::Definition::Feature const*, GameCore::Definition::Feature const*)#1})@plt>
    0x22cac5a: mov    rdi,rbx
    0x22cac5d: mov    rsi,rax
    0x22cac60: mov    rdx,r14
    0x22cac63: call   1f15170 <std::__1::__wrap_iter<GameCore::Definition::Feature**> std::__1::vector<GameCore::Definition::Feature*, std::__1::allocator<GameCore::Definition::Feature*> >::emplace<GameCore::Definition::Feature*&>(std::__1::__wrap_iter<GameCore::Definition::Feature* const*>, GameCore::Definition::Feature*&)@plt>
    0x22cac68: add    rsp,0x8
    0x22cac6c: pop    rbx
    0x22cac6d: pop    r14
    0x22cac6f: ret
    */
    throw "TODO: reconstruct 0x22cac10";
}
// XP2 pending 0x22929a0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::begin() {
    /* XP2 assembly
    0x22929a0: mov    rax,QWORD PTR [rdi]
    0x22929a3: ret
    */
    throw "TODO: reconstruct 0x22929a0";
}
// XP2 pending 0x20e3290
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::begin() const {
    /* XP2 assembly
    0x20e3290: mov    rax,QWORD PTR [rdi]
    0x20e3293: ret
    */
    throw "TODO: reconstruct 0x20e3290";
}
// XP2 pending 0x22929b0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::end() {
    /* XP2 assembly
    0x22929b0: mov    rax,QWORD PTR [rdi+0x8]
    0x22929b4: ret
    */
    throw "TODO: reconstruct 0x22929b0";
}
// XP2 pending 0x20e32a0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::end() const {
    /* XP2 assembly
    0x20e32a0: mov    rax,QWORD PTR [rdi+0x8]
    0x20e32a4: ret
    */
    throw "TODO: reconstruct 0x20e32a0";
}
// XP2 pending 0x2281f80
const GameCore::Definition::Feature * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2281f80: push   rbp
    0x2281f81: push   r15
    0x2281f83: push   r14
    0x2281f85: push   rbx
    0x2281f86: push   rax
    0x2281f87: mov    r15d,esi
    0x2281f8a: mov    rbx,QWORD PTR [rdi]
    0x2281f8d: mov    rbp,QWORD PTR [rdi+0x8]
    0x2281f91: xor    r14d,r14d
    0x2281f94: cmp    rbx,rbp
    0x2281f97: je     2281fbb
    0x2281f99: nop    DWORD PTR [rax+0x0]
    0x2281fa0: mov    rdi,QWORD PTR [rbx]
    0x2281fa3: call   1e9b1f0 <GameCore::Definition::Feature::GetDatabaseRowId() const@plt>
    0x2281fa8: cmp    eax,r15d
    0x2281fab: je     2281fb8
    0x2281fad: add    rbx,0x8
    0x2281fb1: cmp    rbp,rbx
    0x2281fb4: jne    2281fa0
    0x2281fb6: jmp    2281fbb
    0x2281fb8: mov    r14,QWORD PTR [rbx]
    0x2281fbb: mov    rax,r14
    0x2281fbe: add    rsp,0x8
    0x2281fc2: pop    rbx
    0x2281fc3: pop    r14
    0x2281fc5: pop    r15
    0x2281fc7: pop    rbp
    0x2281fc8: ret
    */
    throw "TODO: reconstruct 0x2281f80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_Floodplain>
// XP2 pending 0x2246a90
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_Floodplain>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246a90: xorps  xmm0,xmm0
    0x2246a93: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246a97: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2246a9b: movups XMMWORD PTR [rdi],xmm0
    0x2246a9e: ret
    */
    throw "TODO: reconstruct 0x2246a90";
}
// XP2 pending 0x22492f0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_Floodplain>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22492f0: push   rbx
    0x22492f1: mov    rbx,rdi
    0x22492f4: call   1ec9970 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_Floodplain>::clear()@plt>
    0x22492f9: lea    rdi,[rbx+0x18]
    0x22492fd: call   1e0d5a0 <std::__1::__vector_base<GameCore::Definition::Feature_Floodplain*, std::__1::allocator<GameCore::Definition::Feature_Floodplain*> >::~__vector_base()@plt>
    0x2249302: mov    rdi,rbx
    0x2249305: pop    rbx
    0x2249306: jmp    1e0d5a0 <std::__1::__vector_base<GameCore::Definition::Feature_Floodplain*, std::__1::allocator<GameCore::Definition::Feature_Floodplain*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x22492f0";
}
// XP2 pending 0x22a0980
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_Floodplain>::clear() {
    /* XP2 assembly
    0x22a0980: push   r15
    0x22a0982: push   r14
    0x22a0984: push   rbx
    0x22a0985: mov    r14,rdi
    0x22a0988: mov    rbx,QWORD PTR [r14]
    0x22a098b: mov    r15,QWORD PTR [r14+0x8]
    0x22a098f: cmp    rbx,r15
    0x22a0992: je     22a09b7
    0x22a0994: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a09a0: mov    rdi,QWORD PTR [rbx]
    0x22a09a3: test   rdi,rdi
    0x22a09a6: je     22a09ae
    0x22a09a8: mov    rax,QWORD PTR [rdi]
    0x22a09ab: call   QWORD PTR [rax+0x8]
    0x22a09ae: add    rbx,0x8
    0x22a09b2: cmp    r15,rbx
    0x22a09b5: jne    22a09a0
    0x22a09b7: mov    rax,QWORD PTR [r14]
    0x22a09ba: mov    rcx,QWORD PTR [r14+0x18]
    0x22a09be: mov    QWORD PTR [r14+0x8],rax
    0x22a09c2: mov    QWORD PTR [r14+0x20],rcx
    0x22a09c6: pop    rbx
    0x22a09c7: pop    r14
    0x22a09c9: pop    r15
    0x22a09cb: ret
    */
    throw "TODO: reconstruct 0x22a0980";
}
// XP2 pending 0x22cb6e0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_Floodplain>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22cb6e0: push   r14
    0x22cb6e2: push   rbx
    0x22cb6e3: push   rax
    0x22cb6e4: mov    rbx,rdi
    0x22cb6e7: mov    r14d,esi
    0x22cb6ea: mov    rsi,r14
    0x22cb6ed: call   1e4f100 <std::__1::vector<GameCore::Definition::Feature_Floodplain*, std::__1::allocator<GameCore::Definition::Feature_Floodplain*> >::reserve(unsigned long)@plt>
    0x22cb6f2: add    rbx,0x18
    0x22cb6f6: mov    rdi,rbx
    0x22cb6f9: mov    rsi,r14
    0x22cb6fc: add    rsp,0x8
    0x22cb700: pop    rbx
    0x22cb701: pop    r14
    0x22cb703: jmp    1e4f100 <std::__1::vector<GameCore::Definition::Feature_Floodplain*, std::__1::allocator<GameCore::Definition::Feature_Floodplain*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22cb6e0";
}
// XP2 pending 0x22cb730
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_Floodplain>::push_back(GameCore::Definition::Feature_Floodplain * value) {
    /* XP2 assembly
    0x22cb730: push   r14
    0x22cb732: push   rbx
    0x22cb733: push   rax
    0x22cb734: mov    rbx,rdi
    0x22cb737: mov    QWORD PTR [rsp],rsi
    0x22cb73b: test   rsi,rsi
    0x22cb73e: je     22cb788
    0x22cb740: mov    rax,QWORD PTR [rbx+0x8]
    0x22cb744: cmp    rax,QWORD PTR [rbx+0x10]
    0x22cb748: jae    22cb758
    0x22cb74a: mov    rcx,QWORD PTR [rsp]
    0x22cb74e: mov    QWORD PTR [rax],rcx
    0x22cb751: add    QWORD PTR [rbx+0x8],0x8
    0x22cb756: jmp    22cb763
    0x22cb758: mov    rsi,rsp
    0x22cb75b: mov    rdi,rbx
    0x22cb75e: call   1f1a800 <void std::__1::vector<GameCore::Definition::Feature_Floodplain*, std::__1::allocator<GameCore::Definition::Feature_Floodplain*> >::__emplace_back_slow_path<GameCore::Definition::Feature_Floodplain*&>(GameCore::Definition::Feature_Floodplain*&)@plt>
    0x22cb763: mov    rdi,QWORD PTR [rbx+0x18]
    0x22cb767: mov    rsi,QWORD PTR [rbx+0x20]
    0x22cb76b: lea    rbx,[rbx+0x18]
    0x22cb76f: mov    r14,rsp
    0x22cb772: mov    rdx,r14
    0x22cb775: call   1ee17c0 <std::__1::__wrap_iter<GameCore::Definition::Feature_Floodplain**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Feature_Floodplain**>, GameCore::Definition::Feature_Floodplain*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_Floodplain>::push_back(GameCore::Definition::Feature_Floodplain*)::{lambda(GameCore::Definition::Feature_Floodplain const*, GameCore::Definition::Feature_Floodplain const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Feature_Floodplain**>, std::__1::__wrap_iter<GameCore::Definition::Feature_Floodplain**>, GameCore::Definition::Feature_Floodplain* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_Floodplain>::push_back(GameCore::Definition::Feature_Floodplain*)::{lambda(GameCore::Definition::Feature_Floodplain const*, GameCore::Definition::Feature_Floodplain const*)#1})@plt>
    0x22cb77a: mov    rdi,rbx
    0x22cb77d: mov    rsi,rax
    0x22cb780: mov    rdx,r14
    0x22cb783: call   1f11380 <std::__1::__wrap_iter<GameCore::Definition::Feature_Floodplain**> std::__1::vector<GameCore::Definition::Feature_Floodplain*, std::__1::allocator<GameCore::Definition::Feature_Floodplain*> >::emplace<GameCore::Definition::Feature_Floodplain*&>(std::__1::__wrap_iter<GameCore::Definition::Feature_Floodplain* const*>, GameCore::Definition::Feature_Floodplain*&)@plt>
    0x22cb788: add    rsp,0x8
    0x22cb78c: pop    rbx
    0x22cb78d: pop    r14
    0x22cb78f: ret
    */
    throw "TODO: reconstruct 0x22cb730";
}
// XP2 pending 0x231bf40
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_Floodplain>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_Floodplain>::begin() {
    /* XP2 assembly
    0x231bf40: mov    rax,QWORD PTR [rdi]
    0x231bf43: ret
    */
    throw "TODO: reconstruct 0x231bf40";
}
// XP2 pending 0x231bf50
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_Floodplain>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_Floodplain>::end() {
    /* XP2 assembly
    0x231bf50: mov    rax,QWORD PTR [rdi+0x8]
    0x231bf54: ret
    */
    throw "TODO: reconstruct 0x231bf50";
}
// XP2 pending 0x22cb720
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_Floodplain>::size() const {
    /* XP2 assembly
    0x22cb720: mov    rax,QWORD PTR [rdi+0x8]
    0x22cb724: sub    rax,QWORD PTR [rdi]
    0x22cb727: shr    rax,0x3
    0x22cb72b: ret
    */
    throw "TODO: reconstruct 0x22cb720";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement>
// XP2 pending 0x2246ab0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246ab0: xorps  xmm0,xmm0
    0x2246ab3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246ab7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2246abb: movups XMMWORD PTR [rdi],xmm0
    0x2246abe: ret
    */
    throw "TODO: reconstruct 0x2246ab0";
}
// XP2 pending 0x22492b0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22492b0: push   rbx
    0x22492b1: mov    rbx,rdi
    0x22492b4: call   1e1b6e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement>::clear()@plt>
    0x22492b9: lea    rdi,[rbx+0x18]
    0x22492bd: call   1ef4db0 <std::__1::__vector_base<GameCore::Definition::Feature_UnitMovement*, std::__1::allocator<GameCore::Definition::Feature_UnitMovement*> >::~__vector_base()@plt>
    0x22492c2: mov    rdi,rbx
    0x22492c5: pop    rbx
    0x22492c6: jmp    1ef4db0 <std::__1::__vector_base<GameCore::Definition::Feature_UnitMovement*, std::__1::allocator<GameCore::Definition::Feature_UnitMovement*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x22492b0";
}
// XP2 pending 0x22a0a60
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement>::clear() {
    /* XP2 assembly
    0x22a0a60: push   r15
    0x22a0a62: push   r14
    0x22a0a64: push   rbx
    0x22a0a65: mov    r14,rdi
    0x22a0a68: mov    rbx,QWORD PTR [r14]
    0x22a0a6b: mov    r15,QWORD PTR [r14+0x8]
    0x22a0a6f: cmp    rbx,r15
    0x22a0a72: je     22a0a97
    0x22a0a74: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a0a80: mov    rdi,QWORD PTR [rbx]
    0x22a0a83: test   rdi,rdi
    0x22a0a86: je     22a0a8e
    0x22a0a88: mov    rax,QWORD PTR [rdi]
    0x22a0a8b: call   QWORD PTR [rax+0x8]
    0x22a0a8e: add    rbx,0x8
    0x22a0a92: cmp    r15,rbx
    0x22a0a95: jne    22a0a80
    0x22a0a97: mov    rax,QWORD PTR [r14]
    0x22a0a9a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a0a9e: mov    QWORD PTR [r14+0x8],rax
    0x22a0aa2: mov    QWORD PTR [r14+0x20],rcx
    0x22a0aa6: pop    rbx
    0x22a0aa7: pop    r14
    0x22a0aa9: pop    r15
    0x22a0aab: ret
    */
    throw "TODO: reconstruct 0x22a0a60";
}
// XP2 pending 0x22cc210
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22cc210: push   r14
    0x22cc212: push   rbx
    0x22cc213: push   rax
    0x22cc214: mov    rbx,rdi
    0x22cc217: mov    r14d,esi
    0x22cc21a: mov    rsi,r14
    0x22cc21d: call   1e28720 <std::__1::vector<GameCore::Definition::Feature_UnitMovement*, std::__1::allocator<GameCore::Definition::Feature_UnitMovement*> >::reserve(unsigned long)@plt>
    0x22cc222: add    rbx,0x18
    0x22cc226: mov    rdi,rbx
    0x22cc229: mov    rsi,r14
    0x22cc22c: add    rsp,0x8
    0x22cc230: pop    rbx
    0x22cc231: pop    r14
    0x22cc233: jmp    1e28720 <std::__1::vector<GameCore::Definition::Feature_UnitMovement*, std::__1::allocator<GameCore::Definition::Feature_UnitMovement*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22cc210";
}
// XP2 pending 0x22cc260
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement>::push_back(GameCore::Definition::Feature_UnitMovement * value) {
    /* XP2 assembly
    0x22cc260: push   r14
    0x22cc262: push   rbx
    0x22cc263: push   rax
    0x22cc264: mov    rbx,rdi
    0x22cc267: mov    QWORD PTR [rsp],rsi
    0x22cc26b: test   rsi,rsi
    0x22cc26e: je     22cc2b8
    0x22cc270: mov    rax,QWORD PTR [rbx+0x8]
    0x22cc274: cmp    rax,QWORD PTR [rbx+0x10]
    0x22cc278: jae    22cc288
    0x22cc27a: mov    rcx,QWORD PTR [rsp]
    0x22cc27e: mov    QWORD PTR [rax],rcx
    0x22cc281: add    QWORD PTR [rbx+0x8],0x8
    0x22cc286: jmp    22cc293
    0x22cc288: mov    rsi,rsp
    0x22cc28b: mov    rdi,rbx
    0x22cc28e: call   1e11830 <void std::__1::vector<GameCore::Definition::Feature_UnitMovement*, std::__1::allocator<GameCore::Definition::Feature_UnitMovement*> >::__emplace_back_slow_path<GameCore::Definition::Feature_UnitMovement*&>(GameCore::Definition::Feature_UnitMovement*&)@plt>
    0x22cc293: mov    rdi,QWORD PTR [rbx+0x18]
    0x22cc297: mov    rsi,QWORD PTR [rbx+0x20]
    0x22cc29b: lea    rbx,[rbx+0x18]
    0x22cc29f: mov    r14,rsp
    0x22cc2a2: mov    rdx,r14
    0x22cc2a5: call   1e017f0 <std::__1::__wrap_iter<GameCore::Definition::Feature_UnitMovement**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Feature_UnitMovement**>, GameCore::Definition::Feature_UnitMovement*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement>::push_back(GameCore::Definition::Feature_UnitMovement*)::{lambda(GameCore::Definition::Feature_UnitMovement const*, GameCore::Definition::Feature_UnitMovement const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Feature_UnitMovement**>, std::__1::__wrap_iter<GameCore::Definition::Feature_UnitMovement**>, GameCore::Definition::Feature_UnitMovement* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement>::push_back(GameCore::Definition::Feature_UnitMovement*)::{lambda(GameCore::Definition::Feature_UnitMovement const*, GameCore::Definition::Feature_UnitMovement const*)#1})@plt>
    0x22cc2aa: mov    rdi,rbx
    0x22cc2ad: mov    rsi,rax
    0x22cc2b0: mov    rdx,r14
    0x22cc2b3: call   1ee7e70 <std::__1::__wrap_iter<GameCore::Definition::Feature_UnitMovement**> std::__1::vector<GameCore::Definition::Feature_UnitMovement*, std::__1::allocator<GameCore::Definition::Feature_UnitMovement*> >::emplace<GameCore::Definition::Feature_UnitMovement*&>(std::__1::__wrap_iter<GameCore::Definition::Feature_UnitMovement* const*>, GameCore::Definition::Feature_UnitMovement*&)@plt>
    0x22cc2b8: add    rsp,0x8
    0x22cc2bc: pop    rbx
    0x22cc2bd: pop    r14
    0x22cc2bf: ret
    */
    throw "TODO: reconstruct 0x22cc260";
}
// XP2 pending 0x231bfb0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement>::begin() {
    /* XP2 assembly
    0x231bfb0: mov    rax,QWORD PTR [rdi]
    0x231bfb3: ret
    */
    throw "TODO: reconstruct 0x231bfb0";
}
// XP2 pending 0x231bfc0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement>::end() {
    /* XP2 assembly
    0x231bfc0: mov    rax,QWORD PTR [rdi+0x8]
    0x231bfc4: ret
    */
    throw "TODO: reconstruct 0x231bfc0";
}
// XP2 pending 0x2293210
const GameCore::Definition::Feature_UnitMovement * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2293210: push   rbp
    0x2293211: push   r15
    0x2293213: push   r14
    0x2293215: push   rbx
    0x2293216: push   rax
    0x2293217: mov    r15d,esi
    0x229321a: mov    rbx,QWORD PTR [rdi]
    0x229321d: mov    rbp,QWORD PTR [rdi+0x8]
    0x2293221: xor    r14d,r14d
    0x2293224: cmp    rbx,rbp
    0x2293227: je     229324b
    0x2293229: nop    DWORD PTR [rax+0x0]
    0x2293230: mov    rdi,QWORD PTR [rbx]
    0x2293233: call   1dfec10 <GameCore::Definition::Feature_UnitMovement::GetDatabaseRowId() const@plt>
    0x2293238: cmp    eax,r15d
    0x229323b: je     2293248
    0x229323d: add    rbx,0x8
    0x2293241: cmp    rbp,rbx
    0x2293244: jne    2293230
    0x2293246: jmp    229324b
    0x2293248: mov    r14,QWORD PTR [rbx]
    0x229324b: mov    rax,r14
    0x229324e: add    rsp,0x8
    0x2293252: pop    rbx
    0x2293253: pop    r14
    0x2293255: pop    r15
    0x2293257: pop    rbp
    0x2293258: ret
    */
    throw "TODO: reconstruct 0x2293210";
}
// XP2 pending 0x22cc250
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement>::size() const {
    /* XP2 assembly
    0x22cc250: mov    rax,QWORD PTR [rdi+0x8]
    0x22cc254: sub    rax,QWORD PTR [rdi]
    0x22cc257: shr    rax,0x3
    0x22cc25b: ret
    */
    throw "TODO: reconstruct 0x22cc250";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_XP2>
// XP2 pending 0x2246ac0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_XP2>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246ac0: xorps  xmm0,xmm0
    0x2246ac3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246ac7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2246acb: movups XMMWORD PTR [rdi],xmm0
    0x2246ace: ret
    */
    throw "TODO: reconstruct 0x2246ac0";
}
// XP2 pending 0x2249290
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_XP2>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2249290: push   rbx
    0x2249291: mov    rbx,rdi
    0x2249294: call   1e836a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_XP2>::clear()@plt>
    0x2249299: lea    rdi,[rbx+0x18]
    0x224929d: call   1fa6260 <std::__1::__vector_base<GameCore::Definition::Feature_XP2*, std::__1::allocator<GameCore::Definition::Feature_XP2*> >::~__vector_base()@plt>
    0x22492a2: mov    rdi,rbx
    0x22492a5: pop    rbx
    0x22492a6: jmp    1fa6260 <std::__1::__vector_base<GameCore::Definition::Feature_XP2*, std::__1::allocator<GameCore::Definition::Feature_XP2*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2249290";
}
// XP2 pending 0x22a0ad0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_XP2>::clear() {
    /* XP2 assembly
    0x22a0ad0: push   r15
    0x22a0ad2: push   r14
    0x22a0ad4: push   rbx
    0x22a0ad5: mov    r14,rdi
    0x22a0ad8: mov    rbx,QWORD PTR [r14]
    0x22a0adb: mov    r15,QWORD PTR [r14+0x8]
    0x22a0adf: cmp    rbx,r15
    0x22a0ae2: je     22a0b07
    0x22a0ae4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a0af0: mov    rdi,QWORD PTR [rbx]
    0x22a0af3: test   rdi,rdi
    0x22a0af6: je     22a0afe
    0x22a0af8: mov    rax,QWORD PTR [rdi]
    0x22a0afb: call   QWORD PTR [rax+0x8]
    0x22a0afe: add    rbx,0x8
    0x22a0b02: cmp    r15,rbx
    0x22a0b05: jne    22a0af0
    0x22a0b07: mov    rax,QWORD PTR [r14]
    0x22a0b0a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a0b0e: mov    QWORD PTR [r14+0x8],rax
    0x22a0b12: mov    QWORD PTR [r14+0x20],rcx
    0x22a0b16: pop    rbx
    0x22a0b17: pop    r14
    0x22a0b19: pop    r15
    0x22a0b1b: ret
    */
    throw "TODO: reconstruct 0x22a0ad0";
}
// XP2 pending 0x22cca40
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_XP2>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22cca40: push   r14
    0x22cca42: push   rbx
    0x22cca43: push   rax
    0x22cca44: mov    rbx,rdi
    0x22cca47: mov    r14d,esi
    0x22cca4a: mov    rsi,r14
    0x22cca4d: call   1f1e280 <std::__1::vector<GameCore::Definition::Feature_XP2*, std::__1::allocator<GameCore::Definition::Feature_XP2*> >::reserve(unsigned long)@plt>
    0x22cca52: add    rbx,0x18
    0x22cca56: mov    rdi,rbx
    0x22cca59: mov    rsi,r14
    0x22cca5c: add    rsp,0x8
    0x22cca60: pop    rbx
    0x22cca61: pop    r14
    0x22cca63: jmp    1f1e280 <std::__1::vector<GameCore::Definition::Feature_XP2*, std::__1::allocator<GameCore::Definition::Feature_XP2*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22cca40";
}
// XP2 pending 0x22cca90
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_XP2>::push_back(GameCore::Definition::Feature_XP2 * value) {
    /* XP2 assembly
    0x22cca90: push   r14
    0x22cca92: push   rbx
    0x22cca93: push   rax
    0x22cca94: mov    rbx,rdi
    0x22cca97: mov    QWORD PTR [rsp],rsi
    0x22cca9b: test   rsi,rsi
    0x22cca9e: je     22ccae8
    0x22ccaa0: mov    rax,QWORD PTR [rbx+0x8]
    0x22ccaa4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22ccaa8: jae    22ccab8
    0x22ccaaa: mov    rcx,QWORD PTR [rsp]
    0x22ccaae: mov    QWORD PTR [rax],rcx
    0x22ccab1: add    QWORD PTR [rbx+0x8],0x8
    0x22ccab6: jmp    22ccac3
    0x22ccab8: mov    rsi,rsp
    0x22ccabb: mov    rdi,rbx
    0x22ccabe: call   1fb7810 <void std::__1::vector<GameCore::Definition::Feature_XP2*, std::__1::allocator<GameCore::Definition::Feature_XP2*> >::__emplace_back_slow_path<GameCore::Definition::Feature_XP2*&>(GameCore::Definition::Feature_XP2*&)@plt>
    0x22ccac3: mov    rdi,QWORD PTR [rbx+0x18]
    0x22ccac7: mov    rsi,QWORD PTR [rbx+0x20]
    0x22ccacb: lea    rbx,[rbx+0x18]
    0x22ccacf: mov    r14,rsp
    0x22ccad2: mov    rdx,r14
    0x22ccad5: call   1f3be30 <std::__1::__wrap_iter<GameCore::Definition::Feature_XP2**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Feature_XP2**>, GameCore::Definition::Feature_XP2*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_XP2>::push_back(GameCore::Definition::Feature_XP2*)::{lambda(GameCore::Definition::Feature_XP2 const*, GameCore::Definition::Feature_XP2 const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Feature_XP2**>, std::__1::__wrap_iter<GameCore::Definition::Feature_XP2**>, GameCore::Definition::Feature_XP2* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_XP2>::push_back(GameCore::Definition::Feature_XP2*)::{lambda(GameCore::Definition::Feature_XP2 const*, GameCore::Definition::Feature_XP2 const*)#1})@plt>
    0x22ccada: mov    rdi,rbx
    0x22ccadd: mov    rsi,rax
    0x22ccae0: mov    rdx,r14
    0x22ccae3: call   1e600f0 <std::__1::__wrap_iter<GameCore::Definition::Feature_XP2**> std::__1::vector<GameCore::Definition::Feature_XP2*, std::__1::allocator<GameCore::Definition::Feature_XP2*> >::emplace<GameCore::Definition::Feature_XP2*&>(std::__1::__wrap_iter<GameCore::Definition::Feature_XP2* const*>, GameCore::Definition::Feature_XP2*&)@plt>
    0x22ccae8: add    rsp,0x8
    0x22ccaec: pop    rbx
    0x22ccaed: pop    r14
    0x22ccaef: ret
    */
    throw "TODO: reconstruct 0x22cca90";
}
// XP2 pending 0x231c010
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_XP2>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_XP2>::begin() {
    /* XP2 assembly
    0x231c010: mov    rax,QWORD PTR [rdi]
    0x231c013: ret
    */
    throw "TODO: reconstruct 0x231c010";
}
// XP2 pending 0x231c020
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_XP2>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_XP2>::end() {
    /* XP2 assembly
    0x231c020: mov    rax,QWORD PTR [rdi+0x8]
    0x231c024: ret
    */
    throw "TODO: reconstruct 0x231c020";
}
// XP2 pending 0x22cca80
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_XP2>::size() const {
    /* XP2 assembly
    0x22cca80: mov    rax,QWORD PTR [rdi+0x8]
    0x22cca84: sub    rax,QWORD PTR [rdi]
    0x22cca87: shr    rax,0x3
    0x22cca8b: ret
    */
    throw "TODO: reconstruct 0x22cca80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Flavor>
// XP2 pending 0x2246ae0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Flavor>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246ae0: xorps  xmm0,xmm0
    0x2246ae3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246ae7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2246aeb: movups XMMWORD PTR [rdi],xmm0
    0x2246aee: ret
    */
    throw "TODO: reconstruct 0x2246ae0";
}
// XP2 pending 0x2249250
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Flavor>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2249250: push   rbx
    0x2249251: mov    rbx,rdi
    0x2249254: call   1f3b5d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Flavor>::clear()@plt>
    0x2249259: lea    rdi,[rbx+0x18]
    0x224925d: call   1f58e70 <std::__1::__vector_base<GameCore::Definition::Flavor*, std::__1::allocator<GameCore::Definition::Flavor*> >::~__vector_base()@plt>
    0x2249262: mov    rdi,rbx
    0x2249265: pop    rbx
    0x2249266: jmp    1f58e70 <std::__1::__vector_base<GameCore::Definition::Flavor*, std::__1::allocator<GameCore::Definition::Flavor*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2249250";
}
// XP2 pending 0x22a0bb0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Flavor>::clear() {
    /* XP2 assembly
    0x22a0bb0: push   r15
    0x22a0bb2: push   r14
    0x22a0bb4: push   rbx
    0x22a0bb5: mov    r14,rdi
    0x22a0bb8: mov    rbx,QWORD PTR [r14]
    0x22a0bbb: mov    r15,QWORD PTR [r14+0x8]
    0x22a0bbf: cmp    rbx,r15
    0x22a0bc2: je     22a0be7
    0x22a0bc4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a0bd0: mov    rdi,QWORD PTR [rbx]
    0x22a0bd3: test   rdi,rdi
    0x22a0bd6: je     22a0bde
    0x22a0bd8: mov    rax,QWORD PTR [rdi]
    0x22a0bdb: call   QWORD PTR [rax+0x8]
    0x22a0bde: add    rbx,0x8
    0x22a0be2: cmp    r15,rbx
    0x22a0be5: jne    22a0bd0
    0x22a0be7: mov    rax,QWORD PTR [r14]
    0x22a0bea: mov    rcx,QWORD PTR [r14+0x18]
    0x22a0bee: mov    QWORD PTR [r14+0x8],rax
    0x22a0bf2: mov    QWORD PTR [r14+0x20],rcx
    0x22a0bf6: pop    rbx
    0x22a0bf7: pop    r14
    0x22a0bf9: pop    r15
    0x22a0bfb: ret
    */
    throw "TODO: reconstruct 0x22a0bb0";
}
// XP2 pending 0x22cd560
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Flavor>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22cd560: push   r14
    0x22cd562: push   rbx
    0x22cd563: push   rax
    0x22cd564: mov    rbx,rdi
    0x22cd567: mov    r14d,esi
    0x22cd56a: mov    rsi,r14
    0x22cd56d: call   1e144b0 <std::__1::vector<GameCore::Definition::Flavor*, std::__1::allocator<GameCore::Definition::Flavor*> >::reserve(unsigned long)@plt>
    0x22cd572: add    rbx,0x18
    0x22cd576: mov    rdi,rbx
    0x22cd579: mov    rsi,r14
    0x22cd57c: add    rsp,0x8
    0x22cd580: pop    rbx
    0x22cd581: pop    r14
    0x22cd583: jmp    1e144b0 <std::__1::vector<GameCore::Definition::Flavor*, std::__1::allocator<GameCore::Definition::Flavor*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22cd560";
}
// XP2 pending 0x22cd5b0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Flavor>::push_back(GameCore::Definition::Flavor * value) {
    /* XP2 assembly
    0x22cd5b0: push   r14
    0x22cd5b2: push   rbx
    0x22cd5b3: push   rax
    0x22cd5b4: mov    rbx,rdi
    0x22cd5b7: mov    QWORD PTR [rsp],rsi
    0x22cd5bb: test   rsi,rsi
    0x22cd5be: je     22cd608
    0x22cd5c0: mov    rax,QWORD PTR [rbx+0x8]
    0x22cd5c4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22cd5c8: jae    22cd5d8
    0x22cd5ca: mov    rcx,QWORD PTR [rsp]
    0x22cd5ce: mov    QWORD PTR [rax],rcx
    0x22cd5d1: add    QWORD PTR [rbx+0x8],0x8
    0x22cd5d6: jmp    22cd5e3
    0x22cd5d8: mov    rsi,rsp
    0x22cd5db: mov    rdi,rbx
    0x22cd5de: call   1f65a80 <void std::__1::vector<GameCore::Definition::Flavor*, std::__1::allocator<GameCore::Definition::Flavor*> >::__emplace_back_slow_path<GameCore::Definition::Flavor*&>(GameCore::Definition::Flavor*&)@plt>
    0x22cd5e3: mov    rdi,QWORD PTR [rbx+0x18]
    0x22cd5e7: mov    rsi,QWORD PTR [rbx+0x20]
    0x22cd5eb: lea    rbx,[rbx+0x18]
    0x22cd5ef: mov    r14,rsp
    0x22cd5f2: mov    rdx,r14
    0x22cd5f5: call   1e760a0 <std::__1::__wrap_iter<GameCore::Definition::Flavor**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Flavor**>, GameCore::Definition::Flavor*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Flavor>::push_back(GameCore::Definition::Flavor*)::{lambda(GameCore::Definition::Flavor const*, GameCore::Definition::Flavor const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Flavor**>, std::__1::__wrap_iter<GameCore::Definition::Flavor**>, GameCore::Definition::Flavor* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Flavor>::push_back(GameCore::Definition::Flavor*)::{lambda(GameCore::Definition::Flavor const*, GameCore::Definition::Flavor const*)#1})@plt>
    0x22cd5fa: mov    rdi,rbx
    0x22cd5fd: mov    rsi,rax
    0x22cd600: mov    rdx,r14
    0x22cd603: call   1ef7610 <std::__1::__wrap_iter<GameCore::Definition::Flavor**> std::__1::vector<GameCore::Definition::Flavor*, std::__1::allocator<GameCore::Definition::Flavor*> >::emplace<GameCore::Definition::Flavor*&>(std::__1::__wrap_iter<GameCore::Definition::Flavor* const*>, GameCore::Definition::Flavor*&)@plt>
    0x22cd608: add    rsp,0x8
    0x22cd60c: pop    rbx
    0x22cd60d: pop    r14
    0x22cd60f: ret
    */
    throw "TODO: reconstruct 0x22cd5b0";
}
// XP2 pending 0x231c080
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Flavor>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Flavor>::begin() {
    /* XP2 assembly
    0x231c080: mov    rax,QWORD PTR [rdi]
    0x231c083: ret
    */
    throw "TODO: reconstruct 0x231c080";
}
// XP2 pending 0x231c090
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Flavor>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Flavor>::end() {
    /* XP2 assembly
    0x231c090: mov    rax,QWORD PTR [rdi+0x8]
    0x231c094: ret
    */
    throw "TODO: reconstruct 0x231c090";
}
// XP2 pending 0x22cd5a0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Flavor>::size() const {
    /* XP2 assembly
    0x22cd5a0: mov    rax,QWORD PTR [rdi+0x8]
    0x22cd5a4: sub    rax,QWORD PTR [rdi]
    0x22cd5a7: shr    rax,0x3
    0x22cd5ab: ret
    */
    throw "TODO: reconstruct 0x22cd5a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>
// XP2 pending 0x2246af0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246af0: xorps  xmm0,xmm0
    0x2246af3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246af7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2246afb: movups XMMWORD PTR [rdi],xmm0
    0x2246afe: ret
    */
    throw "TODO: reconstruct 0x2246af0";
}
// XP2 pending 0x2249230
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2249230: push   rbx
    0x2249231: mov    rbx,rdi
    0x2249234: call   1e965e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>::clear()@plt>
    0x2249239: lea    rdi,[rbx+0x18]
    0x224923d: call   1e048a0 <std::__1::__vector_base<GameCore::Definition::GameSpeed*, std::__1::allocator<GameCore::Definition::GameSpeed*> >::~__vector_base()@plt>
    0x2249242: mov    rdi,rbx
    0x2249245: pop    rbx
    0x2249246: jmp    1e048a0 <std::__1::__vector_base<GameCore::Definition::GameSpeed*, std::__1::allocator<GameCore::Definition::GameSpeed*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2249230";
}
// XP2 pending 0x22a0c20
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>::clear() {
    /* XP2 assembly
    0x22a0c20: push   r15
    0x22a0c22: push   r14
    0x22a0c24: push   rbx
    0x22a0c25: mov    r14,rdi
    0x22a0c28: mov    rbx,QWORD PTR [r14]
    0x22a0c2b: mov    r15,QWORD PTR [r14+0x8]
    0x22a0c2f: cmp    rbx,r15
    0x22a0c32: je     22a0c57
    0x22a0c34: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a0c40: mov    rdi,QWORD PTR [rbx]
    0x22a0c43: test   rdi,rdi
    0x22a0c46: je     22a0c4e
    0x22a0c48: mov    rax,QWORD PTR [rdi]
    0x22a0c4b: call   QWORD PTR [rax+0x8]
    0x22a0c4e: add    rbx,0x8
    0x22a0c52: cmp    r15,rbx
    0x22a0c55: jne    22a0c40
    0x22a0c57: mov    rax,QWORD PTR [r14]
    0x22a0c5a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a0c5e: mov    QWORD PTR [r14+0x8],rax
    0x22a0c62: mov    QWORD PTR [r14+0x20],rcx
    0x22a0c66: pop    rbx
    0x22a0c67: pop    r14
    0x22a0c69: pop    r15
    0x22a0c6b: ret
    */
    throw "TODO: reconstruct 0x22a0c20";
}
// XP2 pending 0x22cdd90
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22cdd90: push   r14
    0x22cdd92: push   rbx
    0x22cdd93: push   rax
    0x22cdd94: mov    rbx,rdi
    0x22cdd97: mov    r14d,esi
    0x22cdd9a: mov    rsi,r14
    0x22cdd9d: call   1e7b660 <std::__1::vector<GameCore::Definition::GameSpeed*, std::__1::allocator<GameCore::Definition::GameSpeed*> >::reserve(unsigned long)@plt>
    0x22cdda2: add    rbx,0x18
    0x22cdda6: mov    rdi,rbx
    0x22cdda9: mov    rsi,r14
    0x22cddac: add    rsp,0x8
    0x22cddb0: pop    rbx
    0x22cddb1: pop    r14
    0x22cddb3: jmp    1e7b660 <std::__1::vector<GameCore::Definition::GameSpeed*, std::__1::allocator<GameCore::Definition::GameSpeed*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22cdd90";
}
// XP2 pending 0x22cdde0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>::push_back(GameCore::Definition::GameSpeed * value) {
    /* XP2 assembly
    0x22cdde0: push   r14
    0x22cdde2: push   rbx
    0x22cdde3: push   rax
    0x22cdde4: mov    rbx,rdi
    0x22cdde7: mov    QWORD PTR [rsp],rsi
    0x22cddeb: test   rsi,rsi
    0x22cddee: je     22cde38
    0x22cddf0: mov    rax,QWORD PTR [rbx+0x8]
    0x22cddf4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22cddf8: jae    22cde08
    0x22cddfa: mov    rcx,QWORD PTR [rsp]
    0x22cddfe: mov    QWORD PTR [rax],rcx
    0x22cde01: add    QWORD PTR [rbx+0x8],0x8
    0x22cde06: jmp    22cde13
    0x22cde08: mov    rsi,rsp
    0x22cde0b: mov    rdi,rbx
    0x22cde0e: call   1e9adc0 <void std::__1::vector<GameCore::Definition::GameSpeed*, std::__1::allocator<GameCore::Definition::GameSpeed*> >::__emplace_back_slow_path<GameCore::Definition::GameSpeed*&>(GameCore::Definition::GameSpeed*&)@plt>
    0x22cde13: mov    rdi,QWORD PTR [rbx+0x18]
    0x22cde17: mov    rsi,QWORD PTR [rbx+0x20]
    0x22cde1b: lea    rbx,[rbx+0x18]
    0x22cde1f: mov    r14,rsp
    0x22cde22: mov    rdx,r14
    0x22cde25: call   1e74760 <std::__1::__wrap_iter<GameCore::Definition::GameSpeed**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::GameSpeed**>, GameCore::Definition::GameSpeed*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>::push_back(GameCore::Definition::GameSpeed*)::{lambda(GameCore::Definition::GameSpeed const*, GameCore::Definition::GameSpeed const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::GameSpeed**>, std::__1::__wrap_iter<GameCore::Definition::GameSpeed**>, GameCore::Definition::GameSpeed* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>::push_back(GameCore::Definition::GameSpeed*)::{lambda(GameCore::Definition::GameSpeed const*, GameCore::Definition::GameSpeed const*)#1})@plt>
    0x22cde2a: mov    rdi,rbx
    0x22cde2d: mov    rsi,rax
    0x22cde30: mov    rdx,r14
    0x22cde33: call   1f32b40 <std::__1::__wrap_iter<GameCore::Definition::GameSpeed**> std::__1::vector<GameCore::Definition::GameSpeed*, std::__1::allocator<GameCore::Definition::GameSpeed*> >::emplace<GameCore::Definition::GameSpeed*&>(std::__1::__wrap_iter<GameCore::Definition::GameSpeed* const*>, GameCore::Definition::GameSpeed*&)@plt>
    0x22cde38: add    rsp,0x8
    0x22cde3c: pop    rbx
    0x22cde3d: pop    r14
    0x22cde3f: ret
    */
    throw "TODO: reconstruct 0x22cdde0";
}
// XP2 pending 0x2293a60
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>::begin() {
    /* XP2 assembly
    0x2293a60: mov    rax,QWORD PTR [rdi]
    0x2293a63: ret
    */
    throw "TODO: reconstruct 0x2293a60";
}
// XP2 pending 0x2293a70
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>::end() {
    /* XP2 assembly
    0x2293a70: mov    rax,QWORD PTR [rdi+0x8]
    0x2293a74: ret
    */
    throw "TODO: reconstruct 0x2293a70";
}
// XP2 pending 0x2294550
const GameCore::Definition::GameSpeed * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2294550: push   rbp
    0x2294551: push   r15
    0x2294553: push   r14
    0x2294555: push   rbx
    0x2294556: push   rax
    0x2294557: mov    r15d,esi
    0x229455a: mov    rbx,QWORD PTR [rdi]
    0x229455d: mov    rbp,QWORD PTR [rdi+0x8]
    0x2294561: xor    r14d,r14d
    0x2294564: cmp    rbx,rbp
    0x2294567: je     229458b
    0x2294569: nop    DWORD PTR [rax+0x0]
    0x2294570: mov    rdi,QWORD PTR [rbx]
    0x2294573: call   1e036f0 <GameCore::Definition::GameSpeed::GetDatabaseRowId() const@plt>
    0x2294578: cmp    eax,r15d
    0x229457b: je     2294588
    0x229457d: add    rbx,0x8
    0x2294581: cmp    rbp,rbx
    0x2294584: jne    2294570
    0x2294586: jmp    229458b
    0x2294588: mov    r14,QWORD PTR [rbx]
    0x229458b: mov    rax,r14
    0x229458e: add    rsp,0x8
    0x2294592: pop    rbx
    0x2294593: pop    r14
    0x2294595: pop    r15
    0x2294597: pop    rbp
    0x2294598: ret
    */
    throw "TODO: reconstruct 0x2294550";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling>
// XP2 pending 0x2246b10
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246b10: xorps  xmm0,xmm0
    0x2246b13: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246b17: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2246b1b: movups XMMWORD PTR [rdi],xmm0
    0x2246b1e: ret
    */
    throw "TODO: reconstruct 0x2246b10";
}
// XP2 pending 0x22491f0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22491f0: push   rbx
    0x22491f1: mov    rbx,rdi
    0x22491f4: call   1e18fe0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling>::clear()@plt>
    0x22491f9: lea    rdi,[rbx+0x18]
    0x22491fd: call   1e46920 <std::__1::__vector_base<GameCore::Definition::GameSpeed_Scaling*, std::__1::allocator<GameCore::Definition::GameSpeed_Scaling*> >::~__vector_base()@plt>
    0x2249202: mov    rdi,rbx
    0x2249205: pop    rbx
    0x2249206: jmp    1e46920 <std::__1::__vector_base<GameCore::Definition::GameSpeed_Scaling*, std::__1::allocator<GameCore::Definition::GameSpeed_Scaling*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x22491f0";
}
// XP2 pending 0x22a0d00
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling>::clear() {
    /* XP2 assembly
    0x22a0d00: push   r15
    0x22a0d02: push   r14
    0x22a0d04: push   rbx
    0x22a0d05: mov    r14,rdi
    0x22a0d08: mov    rbx,QWORD PTR [r14]
    0x22a0d0b: mov    r15,QWORD PTR [r14+0x8]
    0x22a0d0f: cmp    rbx,r15
    0x22a0d12: je     22a0d37
    0x22a0d14: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a0d20: mov    rdi,QWORD PTR [rbx]
    0x22a0d23: test   rdi,rdi
    0x22a0d26: je     22a0d2e
    0x22a0d28: mov    rax,QWORD PTR [rdi]
    0x22a0d2b: call   QWORD PTR [rax+0x8]
    0x22a0d2e: add    rbx,0x8
    0x22a0d32: cmp    r15,rbx
    0x22a0d35: jne    22a0d20
    0x22a0d37: mov    rax,QWORD PTR [r14]
    0x22a0d3a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a0d3e: mov    QWORD PTR [r14+0x8],rax
    0x22a0d42: mov    QWORD PTR [r14+0x20],rcx
    0x22a0d46: pop    rbx
    0x22a0d47: pop    r14
    0x22a0d49: pop    r15
    0x22a0d4b: ret
    */
    throw "TODO: reconstruct 0x22a0d00";
}
// XP2 pending 0x22ce8b0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22ce8b0: push   r14
    0x22ce8b2: push   rbx
    0x22ce8b3: push   rax
    0x22ce8b4: mov    rbx,rdi
    0x22ce8b7: mov    r14d,esi
    0x22ce8ba: mov    rsi,r14
    0x22ce8bd: call   1f2aab0 <std::__1::vector<GameCore::Definition::GameSpeed_Scaling*, std::__1::allocator<GameCore::Definition::GameSpeed_Scaling*> >::reserve(unsigned long)@plt>
    0x22ce8c2: add    rbx,0x18
    0x22ce8c6: mov    rdi,rbx
    0x22ce8c9: mov    rsi,r14
    0x22ce8cc: add    rsp,0x8
    0x22ce8d0: pop    rbx
    0x22ce8d1: pop    r14
    0x22ce8d3: jmp    1f2aab0 <std::__1::vector<GameCore::Definition::GameSpeed_Scaling*, std::__1::allocator<GameCore::Definition::GameSpeed_Scaling*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22ce8b0";
}
// XP2 pending 0x22ce900
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling>::push_back(GameCore::Definition::GameSpeed_Scaling * value) {
    /* XP2 assembly
    0x22ce900: push   r14
    0x22ce902: push   rbx
    0x22ce903: push   rax
    0x22ce904: mov    rbx,rdi
    0x22ce907: mov    QWORD PTR [rsp],rsi
    0x22ce90b: test   rsi,rsi
    0x22ce90e: je     22ce958
    0x22ce910: mov    rax,QWORD PTR [rbx+0x8]
    0x22ce914: cmp    rax,QWORD PTR [rbx+0x10]
    0x22ce918: jae    22ce928
    0x22ce91a: mov    rcx,QWORD PTR [rsp]
    0x22ce91e: mov    QWORD PTR [rax],rcx
    0x22ce921: add    QWORD PTR [rbx+0x8],0x8
    0x22ce926: jmp    22ce933
    0x22ce928: mov    rsi,rsp
    0x22ce92b: mov    rdi,rbx
    0x22ce92e: call   1edcc80 <void std::__1::vector<GameCore::Definition::GameSpeed_Scaling*, std::__1::allocator<GameCore::Definition::GameSpeed_Scaling*> >::__emplace_back_slow_path<GameCore::Definition::GameSpeed_Scaling*&>(GameCore::Definition::GameSpeed_Scaling*&)@plt>
    0x22ce933: mov    rdi,QWORD PTR [rbx+0x18]
    0x22ce937: mov    rsi,QWORD PTR [rbx+0x20]
    0x22ce93b: lea    rbx,[rbx+0x18]
    0x22ce93f: mov    r14,rsp
    0x22ce942: mov    rdx,r14
    0x22ce945: call   1f55d10 <std::__1::__wrap_iter<GameCore::Definition::GameSpeed_Scaling**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::GameSpeed_Scaling**>, GameCore::Definition::GameSpeed_Scaling*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling>::push_back(GameCore::Definition::GameSpeed_Scaling*)::{lambda(GameCore::Definition::GameSpeed_Scaling const*, GameCore::Definition::GameSpeed_Scaling const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::GameSpeed_Scaling**>, std::__1::__wrap_iter<GameCore::Definition::GameSpeed_Scaling**>, GameCore::Definition::GameSpeed_Scaling* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling>::push_back(GameCore::Definition::GameSpeed_Scaling*)::{lambda(GameCore::Definition::GameSpeed_Scaling const*, GameCore::Definition::GameSpeed_Scaling const*)#1})@plt>
    0x22ce94a: mov    rdi,rbx
    0x22ce94d: mov    rsi,rax
    0x22ce950: mov    rdx,r14
    0x22ce953: call   1f1b3b0 <std::__1::__wrap_iter<GameCore::Definition::GameSpeed_Scaling**> std::__1::vector<GameCore::Definition::GameSpeed_Scaling*, std::__1::allocator<GameCore::Definition::GameSpeed_Scaling*> >::emplace<GameCore::Definition::GameSpeed_Scaling*&>(std::__1::__wrap_iter<GameCore::Definition::GameSpeed_Scaling* const*>, GameCore::Definition::GameSpeed_Scaling*&)@plt>
    0x22ce958: add    rsp,0x8
    0x22ce95c: pop    rbx
    0x22ce95d: pop    r14
    0x22ce95f: ret
    */
    throw "TODO: reconstruct 0x22ce900";
}
// XP2 pending 0x2294190
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling>::begin() {
    /* XP2 assembly
    0x2294190: mov    rax,QWORD PTR [rdi]
    0x2294193: ret
    */
    throw "TODO: reconstruct 0x2294190";
}
// XP2 pending 0x22941a0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling>::end() {
    /* XP2 assembly
    0x22941a0: mov    rax,QWORD PTR [rdi+0x8]
    0x22941a4: ret
    */
    throw "TODO: reconstruct 0x22941a0";
}
// XP2 pending 0x2293a90
const GameCore::Definition::GameSpeed_Scaling * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2293a90: push   rbp
    0x2293a91: push   r15
    0x2293a93: push   r14
    0x2293a95: push   rbx
    0x2293a96: push   rax
    0x2293a97: mov    r15d,esi
    0x2293a9a: mov    rbx,QWORD PTR [rdi]
    0x2293a9d: mov    rbp,QWORD PTR [rdi+0x8]
    0x2293aa1: xor    r14d,r14d
    0x2293aa4: cmp    rbx,rbp
    0x2293aa7: je     2293acb
    0x2293aa9: nop    DWORD PTR [rax+0x0]
    0x2293ab0: mov    rdi,QWORD PTR [rbx]
    0x2293ab3: call   1f3db80 <GameCore::Definition::GameSpeed_Scaling::GetDatabaseRowId() const@plt>
    0x2293ab8: cmp    eax,r15d
    0x2293abb: je     2293ac8
    0x2293abd: add    rbx,0x8
    0x2293ac1: cmp    rbp,rbx
    0x2293ac4: jne    2293ab0
    0x2293ac6: jmp    2293acb
    0x2293ac8: mov    r14,QWORD PTR [rbx]
    0x2293acb: mov    rax,r14
    0x2293ace: add    rsp,0x8
    0x2293ad2: pop    rbx
    0x2293ad3: pop    r14
    0x2293ad5: pop    r15
    0x2293ad7: pop    rbp
    0x2293ad8: ret
    */
    throw "TODO: reconstruct 0x2293a90";
}
// XP2 pending 0x22ce8f0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling>::size() const {
    /* XP2 assembly
    0x22ce8f0: mov    rax,QWORD PTR [rdi+0x8]
    0x22ce8f4: sub    rax,QWORD PTR [rdi]
    0x22ce8f7: shr    rax,0x3
    0x22ce8fb: ret
    */
    throw "TODO: reconstruct 0x22ce8f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>
// XP2 pending 0x2246b30
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246b30: xorps  xmm0,xmm0
    0x2246b33: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246b37: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2246b3b: movups XMMWORD PTR [rdi],xmm0
    0x2246b3e: ret
    */
    throw "TODO: reconstruct 0x2246b30";
}
// XP2 pending 0x22491b0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22491b0: push   rbx
    0x22491b1: mov    rbx,rdi
    0x22491b4: call   1edfd70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>::clear()@plt>
    0x22491b9: lea    rdi,[rbx+0x18]
    0x22491bd: call   1e107f0 <std::__1::__vector_base<GameCore::Definition::GoodyHut*, std::__1::allocator<GameCore::Definition::GoodyHut*> >::~__vector_base()@plt>
    0x22491c2: mov    rdi,rbx
    0x22491c5: pop    rbx
    0x22491c6: jmp    1e107f0 <std::__1::__vector_base<GameCore::Definition::GoodyHut*, std::__1::allocator<GameCore::Definition::GoodyHut*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x22491b0";
}
// XP2 pending 0x22a0de0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>::clear() {
    /* XP2 assembly
    0x22a0de0: push   r15
    0x22a0de2: push   r14
    0x22a0de4: push   rbx
    0x22a0de5: mov    r14,rdi
    0x22a0de8: mov    rbx,QWORD PTR [r14]
    0x22a0deb: mov    r15,QWORD PTR [r14+0x8]
    0x22a0def: cmp    rbx,r15
    0x22a0df2: je     22a0e17
    0x22a0df4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a0e00: mov    rdi,QWORD PTR [rbx]
    0x22a0e03: test   rdi,rdi
    0x22a0e06: je     22a0e0e
    0x22a0e08: mov    rax,QWORD PTR [rdi]
    0x22a0e0b: call   QWORD PTR [rax+0x8]
    0x22a0e0e: add    rbx,0x8
    0x22a0e12: cmp    r15,rbx
    0x22a0e15: jne    22a0e00
    0x22a0e17: mov    rax,QWORD PTR [r14]
    0x22a0e1a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a0e1e: mov    QWORD PTR [r14+0x8],rax
    0x22a0e22: mov    QWORD PTR [r14+0x20],rcx
    0x22a0e26: pop    rbx
    0x22a0e27: pop    r14
    0x22a0e29: pop    r15
    0x22a0e2b: ret
    */
    throw "TODO: reconstruct 0x22a0de0";
}
// XP2 pending 0x22cf3e0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22cf3e0: push   r14
    0x22cf3e2: push   rbx
    0x22cf3e3: push   rax
    0x22cf3e4: mov    rbx,rdi
    0x22cf3e7: mov    r14d,esi
    0x22cf3ea: mov    rsi,r14
    0x22cf3ed: call   1e12700 <std::__1::vector<GameCore::Definition::GoodyHut*, std::__1::allocator<GameCore::Definition::GoodyHut*> >::reserve(unsigned long)@plt>
    0x22cf3f2: add    rbx,0x18
    0x22cf3f6: mov    rdi,rbx
    0x22cf3f9: mov    rsi,r14
    0x22cf3fc: add    rsp,0x8
    0x22cf400: pop    rbx
    0x22cf401: pop    r14
    0x22cf403: jmp    1e12700 <std::__1::vector<GameCore::Definition::GoodyHut*, std::__1::allocator<GameCore::Definition::GoodyHut*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22cf3e0";
}
// XP2 pending 0x22cf430
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>::push_back(GameCore::Definition::GoodyHut * value) {
    /* XP2 assembly
    0x22cf430: push   r14
    0x22cf432: push   rbx
    0x22cf433: push   rax
    0x22cf434: mov    rbx,rdi
    0x22cf437: mov    QWORD PTR [rsp],rsi
    0x22cf43b: test   rsi,rsi
    0x22cf43e: je     22cf488
    0x22cf440: mov    rax,QWORD PTR [rbx+0x8]
    0x22cf444: cmp    rax,QWORD PTR [rbx+0x10]
    0x22cf448: jae    22cf458
    0x22cf44a: mov    rcx,QWORD PTR [rsp]
    0x22cf44e: mov    QWORD PTR [rax],rcx
    0x22cf451: add    QWORD PTR [rbx+0x8],0x8
    0x22cf456: jmp    22cf463
    0x22cf458: mov    rsi,rsp
    0x22cf45b: mov    rdi,rbx
    0x22cf45e: call   1eaa7e0 <void std::__1::vector<GameCore::Definition::GoodyHut*, std::__1::allocator<GameCore::Definition::GoodyHut*> >::__emplace_back_slow_path<GameCore::Definition::GoodyHut*&>(GameCore::Definition::GoodyHut*&)@plt>
    0x22cf463: mov    rdi,QWORD PTR [rbx+0x18]
    0x22cf467: mov    rsi,QWORD PTR [rbx+0x20]
    0x22cf46b: lea    rbx,[rbx+0x18]
    0x22cf46f: mov    r14,rsp
    0x22cf472: mov    rdx,r14
    0x22cf475: call   1f8b4e0 <std::__1::__wrap_iter<GameCore::Definition::GoodyHut**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::GoodyHut**>, GameCore::Definition::GoodyHut*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>::push_back(GameCore::Definition::GoodyHut*)::{lambda(GameCore::Definition::GoodyHut const*, GameCore::Definition::GoodyHut const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::GoodyHut**>, std::__1::__wrap_iter<GameCore::Definition::GoodyHut**>, GameCore::Definition::GoodyHut* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>::push_back(GameCore::Definition::GoodyHut*)::{lambda(GameCore::Definition::GoodyHut const*, GameCore::Definition::GoodyHut const*)#1})@plt>
    0x22cf47a: mov    rdi,rbx
    0x22cf47d: mov    rsi,rax
    0x22cf480: mov    rdx,r14
    0x22cf483: call   1f95430 <std::__1::__wrap_iter<GameCore::Definition::GoodyHut**> std::__1::vector<GameCore::Definition::GoodyHut*, std::__1::allocator<GameCore::Definition::GoodyHut*> >::emplace<GameCore::Definition::GoodyHut*&>(std::__1::__wrap_iter<GameCore::Definition::GoodyHut* const*>, GameCore::Definition::GoodyHut*&)@plt>
    0x22cf488: add    rsp,0x8
    0x22cf48c: pop    rbx
    0x22cf48d: pop    r14
    0x22cf48f: ret
    */
    throw "TODO: reconstruct 0x22cf430";
}
// XP2 pending 0x22945d0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>::begin() {
    /* XP2 assembly
    0x22945d0: mov    rax,QWORD PTR [rdi]
    0x22945d3: ret
    */
    throw "TODO: reconstruct 0x22945d0";
}
// XP2 pending 0x22945e0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>::end() {
    /* XP2 assembly
    0x22945e0: mov    rax,QWORD PTR [rdi+0x8]
    0x22945e4: ret
    */
    throw "TODO: reconstruct 0x22945e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType>
// XP2 pending 0x2246b40
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246b40: xorps  xmm0,xmm0
    0x2246b43: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246b47: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2246b4b: movups XMMWORD PTR [rdi],xmm0
    0x2246b4e: ret
    */
    throw "TODO: reconstruct 0x2246b40";
}
// XP2 pending 0x2249190
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2249190: push   rbx
    0x2249191: mov    rbx,rdi
    0x2249194: call   1f094d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType>::clear()@plt>
    0x2249199: lea    rdi,[rbx+0x18]
    0x224919d: call   1edb230 <std::__1::__vector_base<GameCore::Definition::GoodyHutSubType*, std::__1::allocator<GameCore::Definition::GoodyHutSubType*> >::~__vector_base()@plt>
    0x22491a2: mov    rdi,rbx
    0x22491a5: pop    rbx
    0x22491a6: jmp    1edb230 <std::__1::__vector_base<GameCore::Definition::GoodyHutSubType*, std::__1::allocator<GameCore::Definition::GoodyHutSubType*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2249190";
}
// XP2 pending 0x22a0e50
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType>::clear() {
    /* XP2 assembly
    0x22a0e50: push   r15
    0x22a0e52: push   r14
    0x22a0e54: push   rbx
    0x22a0e55: mov    r14,rdi
    0x22a0e58: mov    rbx,QWORD PTR [r14]
    0x22a0e5b: mov    r15,QWORD PTR [r14+0x8]
    0x22a0e5f: cmp    rbx,r15
    0x22a0e62: je     22a0e87
    0x22a0e64: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a0e70: mov    rdi,QWORD PTR [rbx]
    0x22a0e73: test   rdi,rdi
    0x22a0e76: je     22a0e7e
    0x22a0e78: mov    rax,QWORD PTR [rdi]
    0x22a0e7b: call   QWORD PTR [rax+0x8]
    0x22a0e7e: add    rbx,0x8
    0x22a0e82: cmp    r15,rbx
    0x22a0e85: jne    22a0e70
    0x22a0e87: mov    rax,QWORD PTR [r14]
    0x22a0e8a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a0e8e: mov    QWORD PTR [r14+0x8],rax
    0x22a0e92: mov    QWORD PTR [r14+0x20],rcx
    0x22a0e96: pop    rbx
    0x22a0e97: pop    r14
    0x22a0e99: pop    r15
    0x22a0e9b: ret
    */
    throw "TODO: reconstruct 0x22a0e50";
}
// XP2 pending 0x22cfc10
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22cfc10: push   r14
    0x22cfc12: push   rbx
    0x22cfc13: push   rax
    0x22cfc14: mov    rbx,rdi
    0x22cfc17: mov    r14d,esi
    0x22cfc1a: mov    rsi,r14
    0x22cfc1d: call   1efc8c0 <std::__1::vector<GameCore::Definition::GoodyHutSubType*, std::__1::allocator<GameCore::Definition::GoodyHutSubType*> >::reserve(unsigned long)@plt>
    0x22cfc22: add    rbx,0x18
    0x22cfc26: mov    rdi,rbx
    0x22cfc29: mov    rsi,r14
    0x22cfc2c: add    rsp,0x8
    0x22cfc30: pop    rbx
    0x22cfc31: pop    r14
    0x22cfc33: jmp    1efc8c0 <std::__1::vector<GameCore::Definition::GoodyHutSubType*, std::__1::allocator<GameCore::Definition::GoodyHutSubType*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22cfc10";
}
// XP2 pending 0x22cfc60
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType>::push_back(GameCore::Definition::GoodyHutSubType * value) {
    /* XP2 assembly
    0x22cfc60: push   r14
    0x22cfc62: push   rbx
    0x22cfc63: push   rax
    0x22cfc64: mov    rbx,rdi
    0x22cfc67: mov    QWORD PTR [rsp],rsi
    0x22cfc6b: test   rsi,rsi
    0x22cfc6e: je     22cfcb8
    0x22cfc70: mov    rax,QWORD PTR [rbx+0x8]
    0x22cfc74: cmp    rax,QWORD PTR [rbx+0x10]
    0x22cfc78: jae    22cfc88
    0x22cfc7a: mov    rcx,QWORD PTR [rsp]
    0x22cfc7e: mov    QWORD PTR [rax],rcx
    0x22cfc81: add    QWORD PTR [rbx+0x8],0x8
    0x22cfc86: jmp    22cfc93
    0x22cfc88: mov    rsi,rsp
    0x22cfc8b: mov    rdi,rbx
    0x22cfc8e: call   1f3b3b0 <void std::__1::vector<GameCore::Definition::GoodyHutSubType*, std::__1::allocator<GameCore::Definition::GoodyHutSubType*> >::__emplace_back_slow_path<GameCore::Definition::GoodyHutSubType*&>(GameCore::Definition::GoodyHutSubType*&)@plt>
    0x22cfc93: mov    rdi,QWORD PTR [rbx+0x18]
    0x22cfc97: mov    rsi,QWORD PTR [rbx+0x20]
    0x22cfc9b: lea    rbx,[rbx+0x18]
    0x22cfc9f: mov    r14,rsp
    0x22cfca2: mov    rdx,r14
    0x22cfca5: call   1e08f50 <std::__1::__wrap_iter<GameCore::Definition::GoodyHutSubType**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::GoodyHutSubType**>, GameCore::Definition::GoodyHutSubType*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType>::push_back(GameCore::Definition::GoodyHutSubType*)::{lambda(GameCore::Definition::GoodyHutSubType const*, GameCore::Definition::GoodyHutSubType const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::GoodyHutSubType**>, std::__1::__wrap_iter<GameCore::Definition::GoodyHutSubType**>, GameCore::Definition::GoodyHutSubType* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType>::push_back(GameCore::Definition::GoodyHutSubType*)::{lambda(GameCore::Definition::GoodyHutSubType const*, GameCore::Definition::GoodyHutSubType const*)#1})@plt>
    0x22cfcaa: mov    rdi,rbx
    0x22cfcad: mov    rsi,rax
    0x22cfcb0: mov    rdx,r14
    0x22cfcb3: call   1e95050 <std::__1::__wrap_iter<GameCore::Definition::GoodyHutSubType**> std::__1::vector<GameCore::Definition::GoodyHutSubType*, std::__1::allocator<GameCore::Definition::GoodyHutSubType*> >::emplace<GameCore::Definition::GoodyHutSubType*&>(std::__1::__wrap_iter<GameCore::Definition::GoodyHutSubType* const*>, GameCore::Definition::GoodyHutSubType*&)@plt>
    0x22cfcb8: add    rsp,0x8
    0x22cfcbc: pop    rbx
    0x22cfcbd: pop    r14
    0x22cfcbf: ret
    */
    throw "TODO: reconstruct 0x22cfc60";
}
// XP2 pending 0x231c1e0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType>::begin() {
    /* XP2 assembly
    0x231c1e0: mov    rax,QWORD PTR [rdi]
    0x231c1e3: ret
    */
    throw "TODO: reconstruct 0x231c1e0";
}
// XP2 pending 0x231c1f0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType>::end() {
    /* XP2 assembly
    0x231c1f0: mov    rax,QWORD PTR [rdi+0x8]
    0x231c1f4: ret
    */
    throw "TODO: reconstruct 0x231c1f0";
}
// XP2 pending 0x2294630
const GameCore::Definition::GoodyHutSubType * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2294630: push   rbp
    0x2294631: push   r15
    0x2294633: push   r14
    0x2294635: push   rbx
    0x2294636: push   rax
    0x2294637: mov    r15d,esi
    0x229463a: mov    rbx,QWORD PTR [rdi]
    0x229463d: mov    rbp,QWORD PTR [rdi+0x8]
    0x2294641: xor    r14d,r14d
    0x2294644: cmp    rbx,rbp
    0x2294647: je     229466b
    0x2294649: nop    DWORD PTR [rax+0x0]
    0x2294650: mov    rdi,QWORD PTR [rbx]
    0x2294653: call   1e39da0 <GameCore::Definition::GoodyHutSubType::GetDatabaseRowId() const@plt>
    0x2294658: cmp    eax,r15d
    0x229465b: je     2294668
    0x229465d: add    rbx,0x8
    0x2294661: cmp    rbp,rbx
    0x2294664: jne    2294650
    0x2294666: jmp    229466b
    0x2294668: mov    r14,QWORD PTR [rbx]
    0x229466b: mov    rax,r14
    0x229466e: add    rsp,0x8
    0x2294672: pop    rbx
    0x2294673: pop    r14
    0x2294675: pop    r15
    0x2294677: pop    rbp
    0x2294678: ret
    */
    throw "TODO: reconstruct 0x2294630";
}
// XP2 pending 0x22cfc50
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType>::size() const {
    /* XP2 assembly
    0x22cfc50: mov    rax,QWORD PTR [rdi+0x8]
    0x22cfc54: sub    rax,QWORD PTR [rdi]
    0x22cfc57: shr    rax,0x3
    0x22cfc5b: ret
    */
    throw "TODO: reconstruct 0x22cfc50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType_XP2>
// XP2 pending 0x2246b50
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType_XP2>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246b50: xorps  xmm0,xmm0
    0x2246b53: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246b57: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2246b5b: movups XMMWORD PTR [rdi],xmm0
    0x2246b5e: ret
    */
    throw "TODO: reconstruct 0x2246b50";
}
// XP2 pending 0x2249170
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType_XP2>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2249170: push   rbx
    0x2249171: mov    rbx,rdi
    0x2249174: call   1f1cfe0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType_XP2>::clear()@plt>
    0x2249179: lea    rdi,[rbx+0x18]
    0x224917d: call   1eca0f0 <std::__1::__vector_base<GameCore::Definition::GoodyHutSubType_XP2*, std::__1::allocator<GameCore::Definition::GoodyHutSubType_XP2*> >::~__vector_base()@plt>
    0x2249182: mov    rdi,rbx
    0x2249185: pop    rbx
    0x2249186: jmp    1eca0f0 <std::__1::__vector_base<GameCore::Definition::GoodyHutSubType_XP2*, std::__1::allocator<GameCore::Definition::GoodyHutSubType_XP2*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2249170";
}
// XP2 pending 0x22a0ec0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType_XP2>::clear() {
    /* XP2 assembly
    0x22a0ec0: push   r15
    0x22a0ec2: push   r14
    0x22a0ec4: push   rbx
    0x22a0ec5: mov    r14,rdi
    0x22a0ec8: mov    rbx,QWORD PTR [r14]
    0x22a0ecb: mov    r15,QWORD PTR [r14+0x8]
    0x22a0ecf: cmp    rbx,r15
    0x22a0ed2: je     22a0ef7
    0x22a0ed4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a0ee0: mov    rdi,QWORD PTR [rbx]
    0x22a0ee3: test   rdi,rdi
    0x22a0ee6: je     22a0eee
    0x22a0ee8: mov    rax,QWORD PTR [rdi]
    0x22a0eeb: call   QWORD PTR [rax+0x8]
    0x22a0eee: add    rbx,0x8
    0x22a0ef2: cmp    r15,rbx
    0x22a0ef5: jne    22a0ee0
    0x22a0ef7: mov    rax,QWORD PTR [r14]
    0x22a0efa: mov    rcx,QWORD PTR [r14+0x18]
    0x22a0efe: mov    QWORD PTR [r14+0x8],rax
    0x22a0f02: mov    QWORD PTR [r14+0x20],rcx
    0x22a0f06: pop    rbx
    0x22a0f07: pop    r14
    0x22a0f09: pop    r15
    0x22a0f0b: ret
    */
    throw "TODO: reconstruct 0x22a0ec0";
}
// XP2 pending 0x22d0440
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType_XP2>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22d0440: push   r14
    0x22d0442: push   rbx
    0x22d0443: push   rax
    0x22d0444: mov    rbx,rdi
    0x22d0447: mov    r14d,esi
    0x22d044a: mov    rsi,r14
    0x22d044d: call   1ef8a30 <std::__1::vector<GameCore::Definition::GoodyHutSubType_XP2*, std::__1::allocator<GameCore::Definition::GoodyHutSubType_XP2*> >::reserve(unsigned long)@plt>
    0x22d0452: add    rbx,0x18
    0x22d0456: mov    rdi,rbx
    0x22d0459: mov    rsi,r14
    0x22d045c: add    rsp,0x8
    0x22d0460: pop    rbx
    0x22d0461: pop    r14
    0x22d0463: jmp    1ef8a30 <std::__1::vector<GameCore::Definition::GoodyHutSubType_XP2*, std::__1::allocator<GameCore::Definition::GoodyHutSubType_XP2*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22d0440";
}
// XP2 pending 0x22d0490
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType_XP2>::push_back(GameCore::Definition::GoodyHutSubType_XP2 * value) {
    /* XP2 assembly
    0x22d0490: push   r14
    0x22d0492: push   rbx
    0x22d0493: push   rax
    0x22d0494: mov    rbx,rdi
    0x22d0497: mov    QWORD PTR [rsp],rsi
    0x22d049b: test   rsi,rsi
    0x22d049e: je     22d04e8
    0x22d04a0: mov    rax,QWORD PTR [rbx+0x8]
    0x22d04a4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22d04a8: jae    22d04b8
    0x22d04aa: mov    rcx,QWORD PTR [rsp]
    0x22d04ae: mov    QWORD PTR [rax],rcx
    0x22d04b1: add    QWORD PTR [rbx+0x8],0x8
    0x22d04b6: jmp    22d04c3
    0x22d04b8: mov    rsi,rsp
    0x22d04bb: mov    rdi,rbx
    0x22d04be: call   1e40000 <void std::__1::vector<GameCore::Definition::GoodyHutSubType_XP2*, std::__1::allocator<GameCore::Definition::GoodyHutSubType_XP2*> >::__emplace_back_slow_path<GameCore::Definition::GoodyHutSubType_XP2*&>(GameCore::Definition::GoodyHutSubType_XP2*&)@plt>
    0x22d04c3: mov    rdi,QWORD PTR [rbx+0x18]
    0x22d04c7: mov    rsi,QWORD PTR [rbx+0x20]
    0x22d04cb: lea    rbx,[rbx+0x18]
    0x22d04cf: mov    r14,rsp
    0x22d04d2: mov    rdx,r14
    0x22d04d5: call   1e68a50 <std::__1::__wrap_iter<GameCore::Definition::GoodyHutSubType_XP2**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::GoodyHutSubType_XP2**>, GameCore::Definition::GoodyHutSubType_XP2*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType_XP2>::push_back(GameCore::Definition::GoodyHutSubType_XP2*)::{lambda(GameCore::Definition::GoodyHutSubType_XP2 const*, GameCore::Definition::GoodyHutSubType_XP2 const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::GoodyHutSubType_XP2**>, std::__1::__wrap_iter<GameCore::Definition::GoodyHutSubType_XP2**>, GameCore::Definition::GoodyHutSubType_XP2* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType_XP2>::push_back(GameCore::Definition::GoodyHutSubType_XP2*)::{lambda(GameCore::Definition::GoodyHutSubType_XP2 const*, GameCore::Definition::GoodyHutSubType_XP2 const*)#1})@plt>
    0x22d04da: mov    rdi,rbx
    0x22d04dd: mov    rsi,rax
    0x22d04e0: mov    rdx,r14
    0x22d04e3: call   1fb5700 <std::__1::__wrap_iter<GameCore::Definition::GoodyHutSubType_XP2**> std::__1::vector<GameCore::Definition::GoodyHutSubType_XP2*, std::__1::allocator<GameCore::Definition::GoodyHutSubType_XP2*> >::emplace<GameCore::Definition::GoodyHutSubType_XP2*&>(std::__1::__wrap_iter<GameCore::Definition::GoodyHutSubType_XP2* const*>, GameCore::Definition::GoodyHutSubType_XP2*&)@plt>
    0x22d04e8: add    rsp,0x8
    0x22d04ec: pop    rbx
    0x22d04ed: pop    r14
    0x22d04ef: ret
    */
    throw "TODO: reconstruct 0x22d0490";
}
// XP2 pending 0x231c240
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType_XP2>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType_XP2>::begin() {
    /* XP2 assembly
    0x231c240: mov    rax,QWORD PTR [rdi]
    0x231c243: ret
    */
    throw "TODO: reconstruct 0x231c240";
}
// XP2 pending 0x231c250
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType_XP2>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType_XP2>::end() {
    /* XP2 assembly
    0x231c250: mov    rax,QWORD PTR [rdi+0x8]
    0x231c254: ret
    */
    throw "TODO: reconstruct 0x231c250";
}
// XP2 pending 0x22d0480
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType_XP2>::size() const {
    /* XP2 assembly
    0x22d0480: mov    rax,QWORD PTR [rdi+0x8]
    0x22d0484: sub    rax,QWORD PTR [rdi]
    0x22d0487: shr    rax,0x3
    0x22d048b: ret
    */
    throw "TODO: reconstruct 0x22d0480";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>
// XP2 pending 0x2246b60
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246b60: xorps  xmm0,xmm0
    0x2246b63: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246b67: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2246b6b: movups XMMWORD PTR [rdi],xmm0
    0x2246b6e: ret
    */
    throw "TODO: reconstruct 0x2246b60";
}
// XP2 pending 0x2249150
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2249150: push   rbx
    0x2249151: mov    rbx,rdi
    0x2249154: call   1eef400 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>::clear()@plt>
    0x2249159: lea    rdi,[rbx+0x18]
    0x224915d: call   1f32bb0 <std::__1::__vector_base<GameCore::Definition::Gossip*, std::__1::allocator<GameCore::Definition::Gossip*> >::~__vector_base()@plt>
    0x2249162: mov    rdi,rbx
    0x2249165: pop    rbx
    0x2249166: jmp    1f32bb0 <std::__1::__vector_base<GameCore::Definition::Gossip*, std::__1::allocator<GameCore::Definition::Gossip*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2249150";
}
// XP2 pending 0x22a0f30
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>::clear() {
    /* XP2 assembly
    0x22a0f30: push   r15
    0x22a0f32: push   r14
    0x22a0f34: push   rbx
    0x22a0f35: mov    r14,rdi
    0x22a0f38: mov    rbx,QWORD PTR [r14]
    0x22a0f3b: mov    r15,QWORD PTR [r14+0x8]
    0x22a0f3f: cmp    rbx,r15
    0x22a0f42: je     22a0f67
    0x22a0f44: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a0f50: mov    rdi,QWORD PTR [rbx]
    0x22a0f53: test   rdi,rdi
    0x22a0f56: je     22a0f5e
    0x22a0f58: mov    rax,QWORD PTR [rdi]
    0x22a0f5b: call   QWORD PTR [rax+0x8]
    0x22a0f5e: add    rbx,0x8
    0x22a0f62: cmp    r15,rbx
    0x22a0f65: jne    22a0f50
    0x22a0f67: mov    rax,QWORD PTR [r14]
    0x22a0f6a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a0f6e: mov    QWORD PTR [r14+0x8],rax
    0x22a0f72: mov    QWORD PTR [r14+0x20],rcx
    0x22a0f76: pop    rbx
    0x22a0f77: pop    r14
    0x22a0f79: pop    r15
    0x22a0f7b: ret
    */
    throw "TODO: reconstruct 0x22a0f30";
}
// XP2 pending 0x22d0c70
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22d0c70: push   r14
    0x22d0c72: push   rbx
    0x22d0c73: push   rax
    0x22d0c74: mov    rbx,rdi
    0x22d0c77: mov    r14d,esi
    0x22d0c7a: mov    rsi,r14
    0x22d0c7d: call   1e304b0 <std::__1::vector<GameCore::Definition::Gossip*, std::__1::allocator<GameCore::Definition::Gossip*> >::reserve(unsigned long)@plt>
    0x22d0c82: add    rbx,0x18
    0x22d0c86: mov    rdi,rbx
    0x22d0c89: mov    rsi,r14
    0x22d0c8c: add    rsp,0x8
    0x22d0c90: pop    rbx
    0x22d0c91: pop    r14
    0x22d0c93: jmp    1e304b0 <std::__1::vector<GameCore::Definition::Gossip*, std::__1::allocator<GameCore::Definition::Gossip*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22d0c70";
}
// XP2 pending 0x22d0cc0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>::push_back(GameCore::Definition::Gossip * value) {
    /* XP2 assembly
    0x22d0cc0: push   r14
    0x22d0cc2: push   rbx
    0x22d0cc3: push   rax
    0x22d0cc4: mov    rbx,rdi
    0x22d0cc7: mov    QWORD PTR [rsp],rsi
    0x22d0ccb: test   rsi,rsi
    0x22d0cce: je     22d0d18
    0x22d0cd0: mov    rax,QWORD PTR [rbx+0x8]
    0x22d0cd4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22d0cd8: jae    22d0ce8
    0x22d0cda: mov    rcx,QWORD PTR [rsp]
    0x22d0cde: mov    QWORD PTR [rax],rcx
    0x22d0ce1: add    QWORD PTR [rbx+0x8],0x8
    0x22d0ce6: jmp    22d0cf3
    0x22d0ce8: mov    rsi,rsp
    0x22d0ceb: mov    rdi,rbx
    0x22d0cee: call   1f4d480 <void std::__1::vector<GameCore::Definition::Gossip*, std::__1::allocator<GameCore::Definition::Gossip*> >::__emplace_back_slow_path<GameCore::Definition::Gossip*&>(GameCore::Definition::Gossip*&)@plt>
    0x22d0cf3: mov    rdi,QWORD PTR [rbx+0x18]
    0x22d0cf7: mov    rsi,QWORD PTR [rbx+0x20]
    0x22d0cfb: lea    rbx,[rbx+0x18]
    0x22d0cff: mov    r14,rsp
    0x22d0d02: mov    rdx,r14
    0x22d0d05: call   1f78da0 <std::__1::__wrap_iter<GameCore::Definition::Gossip**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Gossip**>, GameCore::Definition::Gossip*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>::push_back(GameCore::Definition::Gossip*)::{lambda(GameCore::Definition::Gossip const*, GameCore::Definition::Gossip const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Gossip**>, std::__1::__wrap_iter<GameCore::Definition::Gossip**>, GameCore::Definition::Gossip* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>::push_back(GameCore::Definition::Gossip*)::{lambda(GameCore::Definition::Gossip const*, GameCore::Definition::Gossip const*)#1})@plt>
    0x22d0d0a: mov    rdi,rbx
    0x22d0d0d: mov    rsi,rax
    0x22d0d10: mov    rdx,r14
    0x22d0d13: call   1f074b0 <std::__1::__wrap_iter<GameCore::Definition::Gossip**> std::__1::vector<GameCore::Definition::Gossip*, std::__1::allocator<GameCore::Definition::Gossip*> >::emplace<GameCore::Definition::Gossip*&>(std::__1::__wrap_iter<GameCore::Definition::Gossip* const*>, GameCore::Definition::Gossip*&)@plt>
    0x22d0d18: add    rsp,0x8
    0x22d0d1c: pop    rbx
    0x22d0d1d: pop    r14
    0x22d0d1f: ret
    */
    throw "TODO: reconstruct 0x22d0cc0";
}
// XP2 pending 0x231c2a0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>::begin() {
    /* XP2 assembly
    0x231c2a0: mov    rax,QWORD PTR [rdi]
    0x231c2a3: ret
    */
    throw "TODO: reconstruct 0x231c2a0";
}
// XP2 pending 0x231c2b0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>::end() {
    /* XP2 assembly
    0x231c2b0: mov    rax,QWORD PTR [rdi+0x8]
    0x231c2b4: ret
    */
    throw "TODO: reconstruct 0x231c2b0";
}
// XP2 pending 0x295be00
const GameCore::Definition::Gossip * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>::At(uint32_t index) const {
    /* XP2 assembly
    0x295be00: mov    eax,esi
    0x295be02: mov    rcx,QWORD PTR [rdi+0x8]
    0x295be06: sub    rcx,QWORD PTR [rdi]
    0x295be09: sar    rcx,0x3
    0x295be0d: cmp    rcx,rax
    0x295be10: jbe    295be1a
    0x295be12: mov    rcx,QWORD PTR [rdi]
    0x295be15: mov    rax,QWORD PTR [rcx+rax*8]
    0x295be19: ret
    0x295be1a: xor    eax,eax
    0x295be1c: ret
    */
    throw "TODO: reconstruct 0x295be00";
}
// XP2 pending 0x2756db0
const GameCore::Definition::Gossip * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>::Find(uint32_t uiHashOrIndex) const {
    /* XP2 assembly
    0x2756db0: push   r15
    0x2756db2: push   r14
    0x2756db4: push   rbx
    0x2756db5: sub    rsp,0x10
    0x2756db9: mov    r14,rdi
    0x2756dbc: mov    DWORD PTR [rsp+0xc],esi
    0x2756dc0: mov    ebx,esi
    0x2756dc2: mov    rax,QWORD PTR [r14+0x8]
    0x2756dc6: sub    rax,QWORD PTR [r14]
    0x2756dc9: sar    rax,0x3
    0x2756dcd: cmp    rax,rbx
    0x2756dd0: jbe    2756ddb
    0x2756dd2: shl    rbx,0x3
    0x2756dd6: add    rbx,QWORD PTR [r14]
    0x2756dd9: jmp    2756e0c
    0x2756ddb: mov    rdi,QWORD PTR [r14+0x18]
    0x2756ddf: mov    rsi,QWORD PTR [r14+0x20]
    0x2756de3: lea    r15,[rsp+0xc]
    0x2756de8: mov    rdx,r15
    0x2756deb: call   1e39750 <std::__1::__wrap_iter<GameCore::Definition::Gossip* const*> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Gossip* const*>, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>::Find(unsigned int) const::{lambda(GameCore::Definition::Gossip const*, unsigned int)#1}>(std::__1::__wrap_iter<GameCore::Definition::Gossip* const*>, std::__1::__wrap_iter<GameCore::Definition::Gossip* const*>, unsigned int const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>::Find(unsigned int) const::{lambda(GameCore::Definition::Gossip const*, unsigned int)#1})@plt>
    0x2756df0: mov    rbx,rax
    0x2756df3: mov    rsi,QWORD PTR [r14+0x20]
    0x2756df7: lea    rcx,[rsp+0x8]
    0x2756dfc: mov    rdi,rbx
    0x2756dff: mov    rdx,r15
    0x2756e02: call   1f515d0 <std::__1::__wrap_iter<GameCore::Definition::Gossip* const*> std::__1::__upper_bound<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>::Find(unsigned int) const::{lambda(unsigned int, GameCore::Definition::Gossip const*)#1}&, std::__1::__wrap_iter<GameCore::Definition::Gossip* const*>, unsigned int>(std::__1::__wrap_iter<GameCore::Definition::Gossip* const*>, std::__1::__wrap_iter<GameCore::Definition::Gossip* const*>, unsigned int const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>::Find(unsigned int) const::{lambda(unsigned int, GameCore::Definition::Gossip const*)#1}&)@plt>
    0x2756e07: cmp    rbx,rax
    0x2756e0a: je     2756e11
    0x2756e0c: mov    rax,QWORD PTR [rbx]
    0x2756e0f: jmp    2756e13
    0x2756e11: xor    eax,eax
    0x2756e13: add    rsp,0x10
    0x2756e17: pop    rbx
    0x2756e18: pop    r14
    0x2756e1a: pop    r15
    0x2756e1c: ret
    */
    throw "TODO: reconstruct 0x2756db0";
}
// XP2 pending 0x22d0cb0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>::size() const {
    /* XP2 assembly
    0x22d0cb0: mov    rax,QWORD PTR [rdi+0x8]
    0x22d0cb4: sub    rax,QWORD PTR [rdi]
    0x22d0cb7: shr    rax,0x3
    0x22d0cbb: ret
    */
    throw "TODO: reconstruct 0x22d0cb0";
}
// XP2 pending 0x295bdf0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>::GetCount() const {
    /* XP2 assembly
    0x295bdf0: jmp    1e48f20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>::size() const@plt>
    */
    throw "TODO: reconstruct 0x295bdf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>
// XP2 pending 0x2246b70
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246b70: xorps  xmm0,xmm0
    0x2246b73: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246b77: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2246b7b: movups XMMWORD PTR [rdi],xmm0
    0x2246b7e: ret
    */
    throw "TODO: reconstruct 0x2246b70";
}
// XP2 pending 0x2249130
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2249130: push   rbx
    0x2249131: mov    rbx,rdi
    0x2249134: call   1e4c7b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::clear()@plt>
    0x2249139: lea    rdi,[rbx+0x18]
    0x224913d: call   1f04f80 <std::__1::__vector_base<GameCore::Definition::Government*, std::__1::allocator<GameCore::Definition::Government*> >::~__vector_base()@plt>
    0x2249142: mov    rdi,rbx
    0x2249145: pop    rbx
    0x2249146: jmp    1f04f80 <std::__1::__vector_base<GameCore::Definition::Government*, std::__1::allocator<GameCore::Definition::Government*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2249130";
}
// XP2 pending 0x22a0fa0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::clear() {
    /* XP2 assembly
    0x22a0fa0: push   r15
    0x22a0fa2: push   r14
    0x22a0fa4: push   rbx
    0x22a0fa5: mov    r14,rdi
    0x22a0fa8: mov    rbx,QWORD PTR [r14]
    0x22a0fab: mov    r15,QWORD PTR [r14+0x8]
    0x22a0faf: cmp    rbx,r15
    0x22a0fb2: je     22a0fd7
    0x22a0fb4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a0fc0: mov    rdi,QWORD PTR [rbx]
    0x22a0fc3: test   rdi,rdi
    0x22a0fc6: je     22a0fce
    0x22a0fc8: mov    rax,QWORD PTR [rdi]
    0x22a0fcb: call   QWORD PTR [rax+0x8]
    0x22a0fce: add    rbx,0x8
    0x22a0fd2: cmp    r15,rbx
    0x22a0fd5: jne    22a0fc0
    0x22a0fd7: mov    rax,QWORD PTR [r14]
    0x22a0fda: mov    rcx,QWORD PTR [r14+0x18]
    0x22a0fde: mov    QWORD PTR [r14+0x8],rax
    0x22a0fe2: mov    QWORD PTR [r14+0x20],rcx
    0x22a0fe6: pop    rbx
    0x22a0fe7: pop    r14
    0x22a0fe9: pop    r15
    0x22a0feb: ret
    */
    throw "TODO: reconstruct 0x22a0fa0";
}
// XP2 pending 0x22d14a0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22d14a0: push   r14
    0x22d14a2: push   rbx
    0x22d14a3: push   rax
    0x22d14a4: mov    rbx,rdi
    0x22d14a7: mov    r14d,esi
    0x22d14aa: mov    rsi,r14
    0x22d14ad: call   1fb2a80 <std::__1::vector<GameCore::Definition::Government*, std::__1::allocator<GameCore::Definition::Government*> >::reserve(unsigned long)@plt>
    0x22d14b2: add    rbx,0x18
    0x22d14b6: mov    rdi,rbx
    0x22d14b9: mov    rsi,r14
    0x22d14bc: add    rsp,0x8
    0x22d14c0: pop    rbx
    0x22d14c1: pop    r14
    0x22d14c3: jmp    1fb2a80 <std::__1::vector<GameCore::Definition::Government*, std::__1::allocator<GameCore::Definition::Government*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22d14a0";
}
// XP2 pending 0x22d14e0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::push_back(GameCore::Definition::Government * value) {
    /* XP2 assembly
    0x22d14e0: push   r14
    0x22d14e2: push   rbx
    0x22d14e3: push   rax
    0x22d14e4: mov    rbx,rdi
    0x22d14e7: mov    QWORD PTR [rsp],rsi
    0x22d14eb: test   rsi,rsi
    0x22d14ee: je     22d1538
    0x22d14f0: mov    rax,QWORD PTR [rbx+0x8]
    0x22d14f4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22d14f8: jae    22d1508
    0x22d14fa: mov    rcx,QWORD PTR [rsp]
    0x22d14fe: mov    QWORD PTR [rax],rcx
    0x22d1501: add    QWORD PTR [rbx+0x8],0x8
    0x22d1506: jmp    22d1513
    0x22d1508: mov    rsi,rsp
    0x22d150b: mov    rdi,rbx
    0x22d150e: call   1fa8e10 <void std::__1::vector<GameCore::Definition::Government*, std::__1::allocator<GameCore::Definition::Government*> >::__emplace_back_slow_path<GameCore::Definition::Government*&>(GameCore::Definition::Government*&)@plt>
    0x22d1513: mov    rdi,QWORD PTR [rbx+0x18]
    0x22d1517: mov    rsi,QWORD PTR [rbx+0x20]
    0x22d151b: lea    rbx,[rbx+0x18]
    0x22d151f: mov    r14,rsp
    0x22d1522: mov    rdx,r14
    0x22d1525: call   1f902e0 <std::__1::__wrap_iter<GameCore::Definition::Government**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Government**>, GameCore::Definition::Government*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::push_back(GameCore::Definition::Government*)::{lambda(GameCore::Definition::Government const*, GameCore::Definition::Government const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Government**>, std::__1::__wrap_iter<GameCore::Definition::Government**>, GameCore::Definition::Government* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::push_back(GameCore::Definition::Government*)::{lambda(GameCore::Definition::Government const*, GameCore::Definition::Government const*)#1})@plt>
    0x22d152a: mov    rdi,rbx
    0x22d152d: mov    rsi,rax
    0x22d1530: mov    rdx,r14
    0x22d1533: call   1ece120 <std::__1::__wrap_iter<GameCore::Definition::Government**> std::__1::vector<GameCore::Definition::Government*, std::__1::allocator<GameCore::Definition::Government*> >::emplace<GameCore::Definition::Government*&>(std::__1::__wrap_iter<GameCore::Definition::Government* const*>, GameCore::Definition::Government*&)@plt>
    0x22d1538: add    rsp,0x8
    0x22d153c: pop    rbx
    0x22d153d: pop    r14
    0x22d153f: ret
    */
    throw "TODO: reconstruct 0x22d14e0";
}
// XP2 pending 0x22949b0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::begin() {
    /* XP2 assembly
    0x22949b0: mov    rax,QWORD PTR [rdi]
    0x22949b3: ret
    */
    throw "TODO: reconstruct 0x22949b0";
}
// XP2 pending 0x203af90
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::begin() const {
    /* XP2 assembly
    0x203af90: mov    rax,QWORD PTR [rdi]
    0x203af93: ret
    */
    throw "TODO: reconstruct 0x203af90";
}
// XP2 pending 0x22949c0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::end() {
    /* XP2 assembly
    0x22949c0: mov    rax,QWORD PTR [rdi+0x8]
    0x22949c4: ret
    */
    throw "TODO: reconstruct 0x22949c0";
}
// XP2 pending 0x203afa0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::end() const {
    /* XP2 assembly
    0x203afa0: mov    rax,QWORD PTR [rdi+0x8]
    0x203afa4: ret
    */
    throw "TODO: reconstruct 0x203afa0";
}
// XP2 pending 0x2288450
const GameCore::Definition::Government * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2288450: push   rbp
    0x2288451: push   r15
    0x2288453: push   r14
    0x2288455: push   rbx
    0x2288456: push   rax
    0x2288457: mov    r15d,esi
    0x228845a: mov    rbx,QWORD PTR [rdi]
    0x228845d: mov    rbp,QWORD PTR [rdi+0x8]
    0x2288461: xor    r14d,r14d
    0x2288464: cmp    rbx,rbp
    0x2288467: je     228848b
    0x2288469: nop    DWORD PTR [rax+0x0]
    0x2288470: mov    rdi,QWORD PTR [rbx]
    0x2288473: call   1e9ae20 <GameCore::Definition::Government::GetDatabaseRowId() const@plt>
    0x2288478: cmp    eax,r15d
    0x228847b: je     2288488
    0x228847d: add    rbx,0x8
    0x2288481: cmp    rbp,rbx
    0x2288484: jne    2288470
    0x2288486: jmp    228848b
    0x2288488: mov    r14,QWORD PTR [rbx]
    0x228848b: mov    rax,r14
    0x228848e: add    rsp,0x8
    0x2288492: pop    rbx
    0x2288493: pop    r14
    0x2288495: pop    r15
    0x2288497: pop    rbp
    0x2288498: ret
    */
    throw "TODO: reconstruct 0x2288450";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentBonusName>
// XP2 pending 0x2246ba0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentBonusName>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246ba0: xorps  xmm0,xmm0
    0x2246ba3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246ba7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2246bab: movups XMMWORD PTR [rdi],xmm0
    0x2246bae: ret
    */
    throw "TODO: reconstruct 0x2246ba0";
}
// XP2 pending 0x22490d0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentBonusName>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22490d0: push   rbx
    0x22490d1: mov    rbx,rdi
    0x22490d4: call   1e62710 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentBonusName>::clear()@plt>
    0x22490d9: lea    rdi,[rbx+0x18]
    0x22490dd: call   1e08940 <std::__1::__vector_base<GameCore::Definition::GovernmentBonusName*, std::__1::allocator<GameCore::Definition::GovernmentBonusName*> >::~__vector_base()@plt>
    0x22490e2: mov    rdi,rbx
    0x22490e5: pop    rbx
    0x22490e6: jmp    1e08940 <std::__1::__vector_base<GameCore::Definition::GovernmentBonusName*, std::__1::allocator<GameCore::Definition::GovernmentBonusName*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x22490d0";
}
// XP2 pending 0x22a10f0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentBonusName>::clear() {
    /* XP2 assembly
    0x22a10f0: push   r15
    0x22a10f2: push   r14
    0x22a10f4: push   rbx
    0x22a10f5: mov    r14,rdi
    0x22a10f8: mov    rbx,QWORD PTR [r14]
    0x22a10fb: mov    r15,QWORD PTR [r14+0x8]
    0x22a10ff: cmp    rbx,r15
    0x22a1102: je     22a1127
    0x22a1104: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a1110: mov    rdi,QWORD PTR [rbx]
    0x22a1113: test   rdi,rdi
    0x22a1116: je     22a111e
    0x22a1118: mov    rax,QWORD PTR [rdi]
    0x22a111b: call   QWORD PTR [rax+0x8]
    0x22a111e: add    rbx,0x8
    0x22a1122: cmp    r15,rbx
    0x22a1125: jne    22a1110
    0x22a1127: mov    rax,QWORD PTR [r14]
    0x22a112a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a112e: mov    QWORD PTR [r14+0x8],rax
    0x22a1132: mov    QWORD PTR [r14+0x20],rcx
    0x22a1136: pop    rbx
    0x22a1137: pop    r14
    0x22a1139: pop    r15
    0x22a113b: ret
    */
    throw "TODO: reconstruct 0x22a10f0";
}
// XP2 pending 0x22d27d0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentBonusName>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22d27d0: push   r14
    0x22d27d2: push   rbx
    0x22d27d3: push   rax
    0x22d27d4: mov    rbx,rdi
    0x22d27d7: mov    r14d,esi
    0x22d27da: mov    rsi,r14
    0x22d27dd: call   1e5dcb0 <std::__1::vector<GameCore::Definition::GovernmentBonusName*, std::__1::allocator<GameCore::Definition::GovernmentBonusName*> >::reserve(unsigned long)@plt>
    0x22d27e2: add    rbx,0x18
    0x22d27e6: mov    rdi,rbx
    0x22d27e9: mov    rsi,r14
    0x22d27ec: add    rsp,0x8
    0x22d27f0: pop    rbx
    0x22d27f1: pop    r14
    0x22d27f3: jmp    1e5dcb0 <std::__1::vector<GameCore::Definition::GovernmentBonusName*, std::__1::allocator<GameCore::Definition::GovernmentBonusName*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22d27d0";
}
// XP2 pending 0x22d2820
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentBonusName>::push_back(GameCore::Definition::GovernmentBonusName * value) {
    /* XP2 assembly
    0x22d2820: push   r14
    0x22d2822: push   rbx
    0x22d2823: push   rax
    0x22d2824: mov    rbx,rdi
    0x22d2827: mov    QWORD PTR [rsp],rsi
    0x22d282b: test   rsi,rsi
    0x22d282e: je     22d2878
    0x22d2830: mov    rax,QWORD PTR [rbx+0x8]
    0x22d2834: cmp    rax,QWORD PTR [rbx+0x10]
    0x22d2838: jae    22d2848
    0x22d283a: mov    rcx,QWORD PTR [rsp]
    0x22d283e: mov    QWORD PTR [rax],rcx
    0x22d2841: add    QWORD PTR [rbx+0x8],0x8
    0x22d2846: jmp    22d2853
    0x22d2848: mov    rsi,rsp
    0x22d284b: mov    rdi,rbx
    0x22d284e: call   1f85410 <void std::__1::vector<GameCore::Definition::GovernmentBonusName*, std::__1::allocator<GameCore::Definition::GovernmentBonusName*> >::__emplace_back_slow_path<GameCore::Definition::GovernmentBonusName*&>(GameCore::Definition::GovernmentBonusName*&)@plt>
    0x22d2853: mov    rdi,QWORD PTR [rbx+0x18]
    0x22d2857: mov    rsi,QWORD PTR [rbx+0x20]
    0x22d285b: lea    rbx,[rbx+0x18]
    0x22d285f: mov    r14,rsp
    0x22d2862: mov    rdx,r14
    0x22d2865: call   1f87510 <std::__1::__wrap_iter<GameCore::Definition::GovernmentBonusName**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::GovernmentBonusName**>, GameCore::Definition::GovernmentBonusName*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentBonusName>::push_back(GameCore::Definition::GovernmentBonusName*)::{lambda(GameCore::Definition::GovernmentBonusName const*, GameCore::Definition::GovernmentBonusName const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::GovernmentBonusName**>, std::__1::__wrap_iter<GameCore::Definition::GovernmentBonusName**>, GameCore::Definition::GovernmentBonusName* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentBonusName>::push_back(GameCore::Definition::GovernmentBonusName*)::{lambda(GameCore::Definition::GovernmentBonusName const*, GameCore::Definition::GovernmentBonusName const*)#1})@plt>
    0x22d286a: mov    rdi,rbx
    0x22d286d: mov    rsi,rax
    0x22d2870: mov    rdx,r14
    0x22d2873: call   1e7c520 <std::__1::__wrap_iter<GameCore::Definition::GovernmentBonusName**> std::__1::vector<GameCore::Definition::GovernmentBonusName*, std::__1::allocator<GameCore::Definition::GovernmentBonusName*> >::emplace<GameCore::Definition::GovernmentBonusName*&>(std::__1::__wrap_iter<GameCore::Definition::GovernmentBonusName* const*>, GameCore::Definition::GovernmentBonusName*&)@plt>
    0x22d2878: add    rsp,0x8
    0x22d287c: pop    rbx
    0x22d287d: pop    r14
    0x22d287f: ret
    */
    throw "TODO: reconstruct 0x22d2820";
}
// XP2 pending 0x231c3b0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentBonusName>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentBonusName>::begin() {
    /* XP2 assembly
    0x231c3b0: mov    rax,QWORD PTR [rdi]
    0x231c3b3: ret
    */
    throw "TODO: reconstruct 0x231c3b0";
}
// XP2 pending 0x231c3c0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentBonusName>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentBonusName>::end() {
    /* XP2 assembly
    0x231c3c0: mov    rax,QWORD PTR [rdi+0x8]
    0x231c3c4: ret
    */
    throw "TODO: reconstruct 0x231c3c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>
// XP2 pending 0x2246bb0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246bb0: xorps  xmm0,xmm0
    0x2246bb3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246bb7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2246bbb: movups XMMWORD PTR [rdi],xmm0
    0x2246bbe: ret
    */
    throw "TODO: reconstruct 0x2246bb0";
}
// XP2 pending 0x22490b0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22490b0: push   rbx
    0x22490b1: mov    rbx,rdi
    0x22490b4: call   1e1a0f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>::clear()@plt>
    0x22490b9: lea    rdi,[rbx+0x18]
    0x22490bd: call   1e75940 <std::__1::__vector_base<GameCore::Definition::GovernmentSlot*, std::__1::allocator<GameCore::Definition::GovernmentSlot*> >::~__vector_base()@plt>
    0x22490c2: mov    rdi,rbx
    0x22490c5: pop    rbx
    0x22490c6: jmp    1e75940 <std::__1::__vector_base<GameCore::Definition::GovernmentSlot*, std::__1::allocator<GameCore::Definition::GovernmentSlot*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x22490b0";
}
// XP2 pending 0x22a1160
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>::clear() {
    /* XP2 assembly
    0x22a1160: push   r15
    0x22a1162: push   r14
    0x22a1164: push   rbx
    0x22a1165: mov    r14,rdi
    0x22a1168: mov    rbx,QWORD PTR [r14]
    0x22a116b: mov    r15,QWORD PTR [r14+0x8]
    0x22a116f: cmp    rbx,r15
    0x22a1172: je     22a1197
    0x22a1174: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a1180: mov    rdi,QWORD PTR [rbx]
    0x22a1183: test   rdi,rdi
    0x22a1186: je     22a118e
    0x22a1188: mov    rax,QWORD PTR [rdi]
    0x22a118b: call   QWORD PTR [rax+0x8]
    0x22a118e: add    rbx,0x8
    0x22a1192: cmp    r15,rbx
    0x22a1195: jne    22a1180
    0x22a1197: mov    rax,QWORD PTR [r14]
    0x22a119a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a119e: mov    QWORD PTR [r14+0x8],rax
    0x22a11a2: mov    QWORD PTR [r14+0x20],rcx
    0x22a11a6: pop    rbx
    0x22a11a7: pop    r14
    0x22a11a9: pop    r15
    0x22a11ab: ret
    */
    throw "TODO: reconstruct 0x22a1160";
}
// XP2 pending 0x22d3000
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22d3000: push   r14
    0x22d3002: push   rbx
    0x22d3003: push   rax
    0x22d3004: mov    rbx,rdi
    0x22d3007: mov    r14d,esi
    0x22d300a: mov    rsi,r14
    0x22d300d: call   1ed2d60 <std::__1::vector<GameCore::Definition::GovernmentSlot*, std::__1::allocator<GameCore::Definition::GovernmentSlot*> >::reserve(unsigned long)@plt>
    0x22d3012: add    rbx,0x18
    0x22d3016: mov    rdi,rbx
    0x22d3019: mov    rsi,r14
    0x22d301c: add    rsp,0x8
    0x22d3020: pop    rbx
    0x22d3021: pop    r14
    0x22d3023: jmp    1ed2d60 <std::__1::vector<GameCore::Definition::GovernmentSlot*, std::__1::allocator<GameCore::Definition::GovernmentSlot*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22d3000";
}
// XP2 pending 0x22d3040
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>::push_back(GameCore::Definition::GovernmentSlot * value) {
    /* XP2 assembly
    0x22d3040: push   r14
    0x22d3042: push   rbx
    0x22d3043: push   rax
    0x22d3044: mov    rbx,rdi
    0x22d3047: mov    QWORD PTR [rsp],rsi
    0x22d304b: test   rsi,rsi
    0x22d304e: je     22d3098
    0x22d3050: mov    rax,QWORD PTR [rbx+0x8]
    0x22d3054: cmp    rax,QWORD PTR [rbx+0x10]
    0x22d3058: jae    22d3068
    0x22d305a: mov    rcx,QWORD PTR [rsp]
    0x22d305e: mov    QWORD PTR [rax],rcx
    0x22d3061: add    QWORD PTR [rbx+0x8],0x8
    0x22d3066: jmp    22d3073
    0x22d3068: mov    rsi,rsp
    0x22d306b: mov    rdi,rbx
    0x22d306e: call   1e13a80 <void std::__1::vector<GameCore::Definition::GovernmentSlot*, std::__1::allocator<GameCore::Definition::GovernmentSlot*> >::__emplace_back_slow_path<GameCore::Definition::GovernmentSlot*&>(GameCore::Definition::GovernmentSlot*&)@plt>
    0x22d3073: mov    rdi,QWORD PTR [rbx+0x18]
    0x22d3077: mov    rsi,QWORD PTR [rbx+0x20]
    0x22d307b: lea    rbx,[rbx+0x18]
    0x22d307f: mov    r14,rsp
    0x22d3082: mov    rdx,r14
    0x22d3085: call   1e97d00 <std::__1::__wrap_iter<GameCore::Definition::GovernmentSlot**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::GovernmentSlot**>, GameCore::Definition::GovernmentSlot*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>::push_back(GameCore::Definition::GovernmentSlot*)::{lambda(GameCore::Definition::GovernmentSlot const*, GameCore::Definition::GovernmentSlot const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::GovernmentSlot**>, std::__1::__wrap_iter<GameCore::Definition::GovernmentSlot**>, GameCore::Definition::GovernmentSlot* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>::push_back(GameCore::Definition::GovernmentSlot*)::{lambda(GameCore::Definition::GovernmentSlot const*, GameCore::Definition::GovernmentSlot const*)#1})@plt>
    0x22d308a: mov    rdi,rbx
    0x22d308d: mov    rsi,rax
    0x22d3090: mov    rdx,r14
    0x22d3093: call   1e30af0 <std::__1::__wrap_iter<GameCore::Definition::GovernmentSlot**> std::__1::vector<GameCore::Definition::GovernmentSlot*, std::__1::allocator<GameCore::Definition::GovernmentSlot*> >::emplace<GameCore::Definition::GovernmentSlot*&>(std::__1::__wrap_iter<GameCore::Definition::GovernmentSlot* const*>, GameCore::Definition::GovernmentSlot*&)@plt>
    0x22d3098: add    rsp,0x8
    0x22d309c: pop    rbx
    0x22d309d: pop    r14
    0x22d309f: ret
    */
    throw "TODO: reconstruct 0x22d3040";
}
// XP2 pending 0x231c410
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>::begin() {
    /* XP2 assembly
    0x231c410: mov    rax,QWORD PTR [rdi]
    0x231c413: ret
    */
    throw "TODO: reconstruct 0x231c410";
}
// XP2 pending 0x203c790
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>::begin() const {
    /* XP2 assembly
    0x203c790: mov    rax,QWORD PTR [rdi]
    0x203c793: ret
    */
    throw "TODO: reconstruct 0x203c790";
}
// XP2 pending 0x231c420
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>::end() {
    /* XP2 assembly
    0x231c420: mov    rax,QWORD PTR [rdi+0x8]
    0x231c424: ret
    */
    throw "TODO: reconstruct 0x231c420";
}
// XP2 pending 0x203c7a0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>::end() const {
    /* XP2 assembly
    0x203c7a0: mov    rax,QWORD PTR [rdi+0x8]
    0x203c7a4: ret
    */
    throw "TODO: reconstruct 0x203c7a0";
}
// XP2 pending 0x2294e80
const GameCore::Definition::GovernmentSlot * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2294e80: push   rbp
    0x2294e81: push   r15
    0x2294e83: push   r14
    0x2294e85: push   rbx
    0x2294e86: push   rax
    0x2294e87: mov    r15d,esi
    0x2294e8a: mov    rbx,QWORD PTR [rdi]
    0x2294e8d: mov    rbp,QWORD PTR [rdi+0x8]
    0x2294e91: xor    r14d,r14d
    0x2294e94: cmp    rbx,rbp
    0x2294e97: je     2294ebb
    0x2294e99: nop    DWORD PTR [rax+0x0]
    0x2294ea0: mov    rdi,QWORD PTR [rbx]
    0x2294ea3: call   1ec3f90 <GameCore::Definition::GovernmentSlot::GetDatabaseRowId() const@plt>
    0x2294ea8: cmp    eax,r15d
    0x2294eab: je     2294eb8
    0x2294ead: add    rbx,0x8
    0x2294eb1: cmp    rbp,rbx
    0x2294eb4: jne    2294ea0
    0x2294eb6: jmp    2294ebb
    0x2294eb8: mov    r14,QWORD PTR [rbx]
    0x2294ebb: mov    rax,r14
    0x2294ebe: add    rsp,0x8
    0x2294ec2: pop    rbx
    0x2294ec3: pop    r14
    0x2294ec5: pop    r15
    0x2294ec7: pop    rbp
    0x2294ec8: ret
    */
    throw "TODO: reconstruct 0x2294e80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier>
// XP2 pending 0x2246bc0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246bc0: xorps  xmm0,xmm0
    0x2246bc3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246bc7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2246bcb: movups XMMWORD PTR [rdi],xmm0
    0x2246bce: ret
    */
    throw "TODO: reconstruct 0x2246bc0";
}
// XP2 pending 0x2249090
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2249090: push   rbx
    0x2249091: mov    rbx,rdi
    0x2249094: call   1e6aca0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier>::clear()@plt>
    0x2249099: lea    rdi,[rbx+0x18]
    0x224909d: call   1e4ff10 <std::__1::__vector_base<GameCore::Definition::GovernmentTier*, std::__1::allocator<GameCore::Definition::GovernmentTier*> >::~__vector_base()@plt>
    0x22490a2: mov    rdi,rbx
    0x22490a5: pop    rbx
    0x22490a6: jmp    1e4ff10 <std::__1::__vector_base<GameCore::Definition::GovernmentTier*, std::__1::allocator<GameCore::Definition::GovernmentTier*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2249090";
}
// XP2 pending 0x22a11d0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier>::clear() {
    /* XP2 assembly
    0x22a11d0: push   r15
    0x22a11d2: push   r14
    0x22a11d4: push   rbx
    0x22a11d5: mov    r14,rdi
    0x22a11d8: mov    rbx,QWORD PTR [r14]
    0x22a11db: mov    r15,QWORD PTR [r14+0x8]
    0x22a11df: cmp    rbx,r15
    0x22a11e2: je     22a1207
    0x22a11e4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a11f0: mov    rdi,QWORD PTR [rbx]
    0x22a11f3: test   rdi,rdi
    0x22a11f6: je     22a11fe
    0x22a11f8: mov    rax,QWORD PTR [rdi]
    0x22a11fb: call   QWORD PTR [rax+0x8]
    0x22a11fe: add    rbx,0x8
    0x22a1202: cmp    r15,rbx
    0x22a1205: jne    22a11f0
    0x22a1207: mov    rax,QWORD PTR [r14]
    0x22a120a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a120e: mov    QWORD PTR [r14+0x8],rax
    0x22a1212: mov    QWORD PTR [r14+0x20],rcx
    0x22a1216: pop    rbx
    0x22a1217: pop    r14
    0x22a1219: pop    r15
    0x22a121b: ret
    */
    throw "TODO: reconstruct 0x22a11d0";
}
// XP2 pending 0x22d3810
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22d3810: push   r14
    0x22d3812: push   rbx
    0x22d3813: push   rax
    0x22d3814: mov    rbx,rdi
    0x22d3817: mov    r14d,esi
    0x22d381a: mov    rsi,r14
    0x22d381d: call   1e62ca0 <std::__1::vector<GameCore::Definition::GovernmentTier*, std::__1::allocator<GameCore::Definition::GovernmentTier*> >::reserve(unsigned long)@plt>
    0x22d3822: add    rbx,0x18
    0x22d3826: mov    rdi,rbx
    0x22d3829: mov    rsi,r14
    0x22d382c: add    rsp,0x8
    0x22d3830: pop    rbx
    0x22d3831: pop    r14
    0x22d3833: jmp    1e62ca0 <std::__1::vector<GameCore::Definition::GovernmentTier*, std::__1::allocator<GameCore::Definition::GovernmentTier*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22d3810";
}
// XP2 pending 0x22d3860
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier>::push_back(GameCore::Definition::GovernmentTier * value) {
    /* XP2 assembly
    0x22d3860: push   r14
    0x22d3862: push   rbx
    0x22d3863: push   rax
    0x22d3864: mov    rbx,rdi
    0x22d3867: mov    QWORD PTR [rsp],rsi
    0x22d386b: test   rsi,rsi
    0x22d386e: je     22d38b8
    0x22d3870: mov    rax,QWORD PTR [rbx+0x8]
    0x22d3874: cmp    rax,QWORD PTR [rbx+0x10]
    0x22d3878: jae    22d3888
    0x22d387a: mov    rcx,QWORD PTR [rsp]
    0x22d387e: mov    QWORD PTR [rax],rcx
    0x22d3881: add    QWORD PTR [rbx+0x8],0x8
    0x22d3886: jmp    22d3893
    0x22d3888: mov    rsi,rsp
    0x22d388b: mov    rdi,rbx
    0x22d388e: call   1f61240 <void std::__1::vector<GameCore::Definition::GovernmentTier*, std::__1::allocator<GameCore::Definition::GovernmentTier*> >::__emplace_back_slow_path<GameCore::Definition::GovernmentTier*&>(GameCore::Definition::GovernmentTier*&)@plt>
    0x22d3893: mov    rdi,QWORD PTR [rbx+0x18]
    0x22d3897: mov    rsi,QWORD PTR [rbx+0x20]
    0x22d389b: lea    rbx,[rbx+0x18]
    0x22d389f: mov    r14,rsp
    0x22d38a2: mov    rdx,r14
    0x22d38a5: call   1eab830 <std::__1::__wrap_iter<GameCore::Definition::GovernmentTier**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::GovernmentTier**>, GameCore::Definition::GovernmentTier*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier>::push_back(GameCore::Definition::GovernmentTier*)::{lambda(GameCore::Definition::GovernmentTier const*, GameCore::Definition::GovernmentTier const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::GovernmentTier**>, std::__1::__wrap_iter<GameCore::Definition::GovernmentTier**>, GameCore::Definition::GovernmentTier* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier>::push_back(GameCore::Definition::GovernmentTier*)::{lambda(GameCore::Definition::GovernmentTier const*, GameCore::Definition::GovernmentTier const*)#1})@plt>
    0x22d38aa: mov    rdi,rbx
    0x22d38ad: mov    rsi,rax
    0x22d38b0: mov    rdx,r14
    0x22d38b3: call   1e976b0 <std::__1::__wrap_iter<GameCore::Definition::GovernmentTier**> std::__1::vector<GameCore::Definition::GovernmentTier*, std::__1::allocator<GameCore::Definition::GovernmentTier*> >::emplace<GameCore::Definition::GovernmentTier*&>(std::__1::__wrap_iter<GameCore::Definition::GovernmentTier* const*>, GameCore::Definition::GovernmentTier*&)@plt>
    0x22d38b8: add    rsp,0x8
    0x22d38bc: pop    rbx
    0x22d38bd: pop    r14
    0x22d38bf: ret
    */
    throw "TODO: reconstruct 0x22d3860";
}
// XP2 pending 0x2294de0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier>::begin() {
    /* XP2 assembly
    0x2294de0: mov    rax,QWORD PTR [rdi]
    0x2294de3: ret
    */
    throw "TODO: reconstruct 0x2294de0";
}
// XP2 pending 0x2294df0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier>::end() {
    /* XP2 assembly
    0x2294df0: mov    rax,QWORD PTR [rdi+0x8]
    0x2294df4: ret
    */
    throw "TODO: reconstruct 0x2294df0";
}
// XP2 pending 0x22843f0
const GameCore::Definition::GovernmentTier * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x22843f0: push   rbp
    0x22843f1: push   r15
    0x22843f3: push   r14
    0x22843f5: push   rbx
    0x22843f6: push   rax
    0x22843f7: mov    r15d,esi
    0x22843fa: mov    rbx,QWORD PTR [rdi]
    0x22843fd: mov    rbp,QWORD PTR [rdi+0x8]
    0x2284401: xor    r14d,r14d
    0x2284404: cmp    rbx,rbp
    0x2284407: je     228442b
    0x2284409: nop    DWORD PTR [rax+0x0]
    0x2284410: mov    rdi,QWORD PTR [rbx]
    0x2284413: call   1f3a070 <GameCore::Definition::GovernmentTier::GetDatabaseRowId() const@plt>
    0x2284418: cmp    eax,r15d
    0x228441b: je     2284428
    0x228441d: add    rbx,0x8
    0x2284421: cmp    rbp,rbx
    0x2284424: jne    2284410
    0x2284426: jmp    228442b
    0x2284428: mov    r14,QWORD PTR [rbx]
    0x228442b: mov    rax,r14
    0x228442e: add    rsp,0x8
    0x2284432: pop    rbx
    0x2284433: pop    r14
    0x2284435: pop    r15
    0x2284437: pop    rbp
    0x2284438: ret
    */
    throw "TODO: reconstruct 0x22843f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government_XP2>
// XP2 pending 0x2246b90
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government_XP2>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246b90: xorps  xmm0,xmm0
    0x2246b93: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246b97: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2246b9b: movups XMMWORD PTR [rdi],xmm0
    0x2246b9e: ret
    */
    throw "TODO: reconstruct 0x2246b90";
}
// XP2 pending 0x22490f0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government_XP2>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22490f0: push   rbx
    0x22490f1: mov    rbx,rdi
    0x22490f4: call   1e79b30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government_XP2>::clear()@plt>
    0x22490f9: lea    rdi,[rbx+0x18]
    0x22490fd: call   1e12440 <std::__1::__vector_base<GameCore::Definition::Government_XP2*, std::__1::allocator<GameCore::Definition::Government_XP2*> >::~__vector_base()@plt>
    0x2249102: mov    rdi,rbx
    0x2249105: pop    rbx
    0x2249106: jmp    1e12440 <std::__1::__vector_base<GameCore::Definition::Government_XP2*, std::__1::allocator<GameCore::Definition::Government_XP2*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x22490f0";
}
// XP2 pending 0x22a1080
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government_XP2>::clear() {
    /* XP2 assembly
    0x22a1080: push   r15
    0x22a1082: push   r14
    0x22a1084: push   rbx
    0x22a1085: mov    r14,rdi
    0x22a1088: mov    rbx,QWORD PTR [r14]
    0x22a108b: mov    r15,QWORD PTR [r14+0x8]
    0x22a108f: cmp    rbx,r15
    0x22a1092: je     22a10b7
    0x22a1094: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a10a0: mov    rdi,QWORD PTR [rbx]
    0x22a10a3: test   rdi,rdi
    0x22a10a6: je     22a10ae
    0x22a10a8: mov    rax,QWORD PTR [rdi]
    0x22a10ab: call   QWORD PTR [rax+0x8]
    0x22a10ae: add    rbx,0x8
    0x22a10b2: cmp    r15,rbx
    0x22a10b5: jne    22a10a0
    0x22a10b7: mov    rax,QWORD PTR [r14]
    0x22a10ba: mov    rcx,QWORD PTR [r14+0x18]
    0x22a10be: mov    QWORD PTR [r14+0x8],rax
    0x22a10c2: mov    QWORD PTR [r14+0x20],rcx
    0x22a10c6: pop    rbx
    0x22a10c7: pop    r14
    0x22a10c9: pop    r15
    0x22a10cb: ret
    */
    throw "TODO: reconstruct 0x22a1080";
}
// XP2 pending 0x22d1fb0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government_XP2>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22d1fb0: push   r14
    0x22d1fb2: push   rbx
    0x22d1fb3: push   rax
    0x22d1fb4: mov    rbx,rdi
    0x22d1fb7: mov    r14d,esi
    0x22d1fba: mov    rsi,r14
    0x22d1fbd: call   1e451e0 <std::__1::vector<GameCore::Definition::Government_XP2*, std::__1::allocator<GameCore::Definition::Government_XP2*> >::reserve(unsigned long)@plt>
    0x22d1fc2: add    rbx,0x18
    0x22d1fc6: mov    rdi,rbx
    0x22d1fc9: mov    rsi,r14
    0x22d1fcc: add    rsp,0x8
    0x22d1fd0: pop    rbx
    0x22d1fd1: pop    r14
    0x22d1fd3: jmp    1e451e0 <std::__1::vector<GameCore::Definition::Government_XP2*, std::__1::allocator<GameCore::Definition::Government_XP2*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22d1fb0";
}
// XP2 pending 0x22d2000
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government_XP2>::push_back(GameCore::Definition::Government_XP2 * value) {
    /* XP2 assembly
    0x22d2000: push   r14
    0x22d2002: push   rbx
    0x22d2003: push   rax
    0x22d2004: mov    rbx,rdi
    0x22d2007: mov    QWORD PTR [rsp],rsi
    0x22d200b: test   rsi,rsi
    0x22d200e: je     22d2058
    0x22d2010: mov    rax,QWORD PTR [rbx+0x8]
    0x22d2014: cmp    rax,QWORD PTR [rbx+0x10]
    0x22d2018: jae    22d2028
    0x22d201a: mov    rcx,QWORD PTR [rsp]
    0x22d201e: mov    QWORD PTR [rax],rcx
    0x22d2021: add    QWORD PTR [rbx+0x8],0x8
    0x22d2026: jmp    22d2033
    0x22d2028: mov    rsi,rsp
    0x22d202b: mov    rdi,rbx
    0x22d202e: call   1f3fd00 <void std::__1::vector<GameCore::Definition::Government_XP2*, std::__1::allocator<GameCore::Definition::Government_XP2*> >::__emplace_back_slow_path<GameCore::Definition::Government_XP2*&>(GameCore::Definition::Government_XP2*&)@plt>
    0x22d2033: mov    rdi,QWORD PTR [rbx+0x18]
    0x22d2037: mov    rsi,QWORD PTR [rbx+0x20]
    0x22d203b: lea    rbx,[rbx+0x18]
    0x22d203f: mov    r14,rsp
    0x22d2042: mov    rdx,r14
    0x22d2045: call   1e6dfd0 <std::__1::__wrap_iter<GameCore::Definition::Government_XP2**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Government_XP2**>, GameCore::Definition::Government_XP2*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government_XP2>::push_back(GameCore::Definition::Government_XP2*)::{lambda(GameCore::Definition::Government_XP2 const*, GameCore::Definition::Government_XP2 const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Government_XP2**>, std::__1::__wrap_iter<GameCore::Definition::Government_XP2**>, GameCore::Definition::Government_XP2* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government_XP2>::push_back(GameCore::Definition::Government_XP2*)::{lambda(GameCore::Definition::Government_XP2 const*, GameCore::Definition::Government_XP2 const*)#1})@plt>
    0x22d204a: mov    rdi,rbx
    0x22d204d: mov    rsi,rax
    0x22d2050: mov    rdx,r14
    0x22d2053: call   1e08970 <std::__1::__wrap_iter<GameCore::Definition::Government_XP2**> std::__1::vector<GameCore::Definition::Government_XP2*, std::__1::allocator<GameCore::Definition::Government_XP2*> >::emplace<GameCore::Definition::Government_XP2*&>(std::__1::__wrap_iter<GameCore::Definition::Government_XP2* const*>, GameCore::Definition::Government_XP2*&)@plt>
    0x22d2058: add    rsp,0x8
    0x22d205c: pop    rbx
    0x22d205d: pop    r14
    0x22d205f: ret
    */
    throw "TODO: reconstruct 0x22d2000";
}
// XP2 pending 0x231c350
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government_XP2>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government_XP2>::begin() {
    /* XP2 assembly
    0x231c350: mov    rax,QWORD PTR [rdi]
    0x231c353: ret
    */
    throw "TODO: reconstruct 0x231c350";
}
// XP2 pending 0x231c360
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government_XP2>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government_XP2>::end() {
    /* XP2 assembly
    0x231c360: mov    rax,QWORD PTR [rdi+0x8]
    0x231c364: ret
    */
    throw "TODO: reconstruct 0x231c360";
}
// XP2 pending 0x22d1ff0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government_XP2>::size() const {
    /* XP2 assembly
    0x22d1ff0: mov    rax,QWORD PTR [rdi+0x8]
    0x22d1ff4: sub    rax,QWORD PTR [rdi]
    0x22d1ff7: shr    rax,0x3
    0x22d1ffb: ret
    */
    throw "TODO: reconstruct 0x22d1ff0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign>
// XP2 pending 0x2246bf0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246bf0: xorps  xmm0,xmm0
    0x2246bf3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246bf7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2246bfb: movups XMMWORD PTR [rdi],xmm0
    0x2246bfe: ret
    */
    throw "TODO: reconstruct 0x2246bf0";
}
// XP2 pending 0x2249030
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2249030: push   rbx
    0x2249031: mov    rbx,rdi
    0x2249034: call   1ebf750 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign>::clear()@plt>
    0x2249039: lea    rdi,[rbx+0x18]
    0x224903d: call   1f75d50 <std::__1::__vector_base<GameCore::Definition::GovernorCannotAssign*, std::__1::allocator<GameCore::Definition::GovernorCannotAssign*> >::~__vector_base()@plt>
    0x2249042: mov    rdi,rbx
    0x2249045: pop    rbx
    0x2249046: jmp    1f75d50 <std::__1::__vector_base<GameCore::Definition::GovernorCannotAssign*, std::__1::allocator<GameCore::Definition::GovernorCannotAssign*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2249030";
}
// XP2 pending 0x22a1320
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign>::clear() {
    /* XP2 assembly
    0x22a1320: push   r15
    0x22a1322: push   r14
    0x22a1324: push   rbx
    0x22a1325: mov    r14,rdi
    0x22a1328: mov    rbx,QWORD PTR [r14]
    0x22a132b: mov    r15,QWORD PTR [r14+0x8]
    0x22a132f: cmp    rbx,r15
    0x22a1332: je     22a1357
    0x22a1334: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a1340: mov    rdi,QWORD PTR [rbx]
    0x22a1343: test   rdi,rdi
    0x22a1346: je     22a134e
    0x22a1348: mov    rax,QWORD PTR [rdi]
    0x22a134b: call   QWORD PTR [rax+0x8]
    0x22a134e: add    rbx,0x8
    0x22a1352: cmp    r15,rbx
    0x22a1355: jne    22a1340
    0x22a1357: mov    rax,QWORD PTR [r14]
    0x22a135a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a135e: mov    QWORD PTR [r14+0x8],rax
    0x22a1362: mov    QWORD PTR [r14+0x20],rcx
    0x22a1366: pop    rbx
    0x22a1367: pop    r14
    0x22a1369: pop    r15
    0x22a136b: ret
    */
    throw "TODO: reconstruct 0x22a1320";
}
// XP2 pending 0x22d5080
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22d5080: push   r14
    0x22d5082: push   rbx
    0x22d5083: push   rax
    0x22d5084: mov    rbx,rdi
    0x22d5087: mov    r14d,esi
    0x22d508a: mov    rsi,r14
    0x22d508d: call   1ed4f00 <std::__1::vector<GameCore::Definition::GovernorCannotAssign*, std::__1::allocator<GameCore::Definition::GovernorCannotAssign*> >::reserve(unsigned long)@plt>
    0x22d5092: add    rbx,0x18
    0x22d5096: mov    rdi,rbx
    0x22d5099: mov    rsi,r14
    0x22d509c: add    rsp,0x8
    0x22d50a0: pop    rbx
    0x22d50a1: pop    r14
    0x22d50a3: jmp    1ed4f00 <std::__1::vector<GameCore::Definition::GovernorCannotAssign*, std::__1::allocator<GameCore::Definition::GovernorCannotAssign*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22d5080";
}
// XP2 pending 0x22d50d0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign>::push_back(GameCore::Definition::GovernorCannotAssign * value) {
    /* XP2 assembly
    0x22d50d0: push   r14
    0x22d50d2: push   rbx
    0x22d50d3: push   rax
    0x22d50d4: mov    rbx,rdi
    0x22d50d7: mov    QWORD PTR [rsp],rsi
    0x22d50db: test   rsi,rsi
    0x22d50de: je     22d5128
    0x22d50e0: mov    rax,QWORD PTR [rbx+0x8]
    0x22d50e4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22d50e8: jae    22d50f8
    0x22d50ea: mov    rcx,QWORD PTR [rsp]
    0x22d50ee: mov    QWORD PTR [rax],rcx
    0x22d50f1: add    QWORD PTR [rbx+0x8],0x8
    0x22d50f6: jmp    22d5103
    0x22d50f8: mov    rsi,rsp
    0x22d50fb: mov    rdi,rbx
    0x22d50fe: call   1e5fd40 <void std::__1::vector<GameCore::Definition::GovernorCannotAssign*, std::__1::allocator<GameCore::Definition::GovernorCannotAssign*> >::__emplace_back_slow_path<GameCore::Definition::GovernorCannotAssign*&>(GameCore::Definition::GovernorCannotAssign*&)@plt>
    0x22d5103: mov    rdi,QWORD PTR [rbx+0x18]
    0x22d5107: mov    rsi,QWORD PTR [rbx+0x20]
    0x22d510b: lea    rbx,[rbx+0x18]
    0x22d510f: mov    r14,rsp
    0x22d5112: mov    rdx,r14
    0x22d5115: call   1ecca80 <std::__1::__wrap_iter<GameCore::Definition::GovernorCannotAssign**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::GovernorCannotAssign**>, GameCore::Definition::GovernorCannotAssign*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign>::push_back(GameCore::Definition::GovernorCannotAssign*)::{lambda(GameCore::Definition::GovernorCannotAssign const*, GameCore::Definition::GovernorCannotAssign const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::GovernorCannotAssign**>, std::__1::__wrap_iter<GameCore::Definition::GovernorCannotAssign**>, GameCore::Definition::GovernorCannotAssign* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign>::push_back(GameCore::Definition::GovernorCannotAssign*)::{lambda(GameCore::Definition::GovernorCannotAssign const*, GameCore::Definition::GovernorCannotAssign const*)#1})@plt>
    0x22d511a: mov    rdi,rbx
    0x22d511d: mov    rsi,rax
    0x22d5120: mov    rdx,r14
    0x22d5123: call   1e11d60 <std::__1::__wrap_iter<GameCore::Definition::GovernorCannotAssign**> std::__1::vector<GameCore::Definition::GovernorCannotAssign*, std::__1::allocator<GameCore::Definition::GovernorCannotAssign*> >::emplace<GameCore::Definition::GovernorCannotAssign*&>(std::__1::__wrap_iter<GameCore::Definition::GovernorCannotAssign* const*>, GameCore::Definition::GovernorCannotAssign*&)@plt>
    0x22d5128: add    rsp,0x8
    0x22d512c: pop    rbx
    0x22d512d: pop    r14
    0x22d512f: ret
    */
    throw "TODO: reconstruct 0x22d50d0";
}
// XP2 pending 0x231c540
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign>::begin() {
    /* XP2 assembly
    0x231c540: mov    rax,QWORD PTR [rdi]
    0x231c543: ret
    */
    throw "TODO: reconstruct 0x231c540";
}
// XP2 pending 0x242faa0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign>::begin() const {
    /* XP2 assembly
    0x242faa0: mov    rax,QWORD PTR [rdi]
    0x242faa3: ret
    */
    throw "TODO: reconstruct 0x242faa0";
}
// XP2 pending 0x231c550
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign>::end() {
    /* XP2 assembly
    0x231c550: mov    rax,QWORD PTR [rdi+0x8]
    0x231c554: ret
    */
    throw "TODO: reconstruct 0x231c550";
}
// XP2 pending 0x242fab0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign>::end() const {
    /* XP2 assembly
    0x242fab0: mov    rax,QWORD PTR [rdi+0x8]
    0x242fab4: ret
    */
    throw "TODO: reconstruct 0x242fab0";
}
// XP2 pending 0x21d5c10
const GameCore::Definition::GovernorCannotAssign * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign>::Find(uint32_t uiHashOrIndex) const {
    /* XP2 assembly
    0x21d5c10: push   r15
    0x21d5c12: push   r14
    0x21d5c14: push   rbx
    0x21d5c15: sub    rsp,0x10
    0x21d5c19: mov    r14,rdi
    0x21d5c1c: mov    DWORD PTR [rsp+0xc],esi
    0x21d5c20: mov    ebx,esi
    0x21d5c22: mov    rax,QWORD PTR [r14+0x8]
    0x21d5c26: sub    rax,QWORD PTR [r14]
    0x21d5c29: sar    rax,0x3
    0x21d5c2d: cmp    rax,rbx
    0x21d5c30: jbe    21d5c3b
    0x21d5c32: shl    rbx,0x3
    0x21d5c36: add    rbx,QWORD PTR [r14]
    0x21d5c39: jmp    21d5c6c
    0x21d5c3b: mov    rdi,QWORD PTR [r14+0x18]
    0x21d5c3f: mov    rsi,QWORD PTR [r14+0x20]
    0x21d5c43: lea    r15,[rsp+0xc]
    0x21d5c48: mov    rdx,r15
    0x21d5c4b: call   1faa770 <std::__1::__wrap_iter<GameCore::Definition::GovernorCannotAssign* const*> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::GovernorCannotAssign* const*>, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign>::Find(unsigned int) const::{lambda(GameCore::Definition::GovernorCannotAssign const*, unsigned int)#1}>(std::__1::__wrap_iter<GameCore::Definition::GovernorCannotAssign* const*>, std::__1::__wrap_iter<GameCore::Definition::GovernorCannotAssign* const*>, unsigned int const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign>::Find(unsigned int) const::{lambda(GameCore::Definition::GovernorCannotAssign const*, unsigned int)#1})@plt>
    0x21d5c50: mov    rbx,rax
    0x21d5c53: mov    rsi,QWORD PTR [r14+0x20]
    0x21d5c57: lea    rcx,[rsp+0x8]
    0x21d5c5c: mov    rdi,rbx
    0x21d5c5f: mov    rdx,r15
    0x21d5c62: call   1f39f50 <std::__1::__wrap_iter<GameCore::Definition::GovernorCannotAssign* const*> std::__1::__upper_bound<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign>::Find(unsigned int) const::{lambda(unsigned int, GameCore::Definition::GovernorCannotAssign const*)#1}&, std::__1::__wrap_iter<GameCore::Definition::GovernorCannotAssign* const*>, unsigned int>(std::__1::__wrap_iter<GameCore::Definition::GovernorCannotAssign* const*>, std::__1::__wrap_iter<GameCore::Definition::GovernorCannotAssign* const*>, unsigned int const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign>::Find(unsigned int) const::{lambda(unsigned int, GameCore::Definition::GovernorCannotAssign const*)#1}&)@plt>
    0x21d5c67: cmp    rbx,rax
    0x21d5c6a: je     21d5c71
    0x21d5c6c: mov    rax,QWORD PTR [rbx]
    0x21d5c6f: jmp    21d5c73
    0x21d5c71: xor    eax,eax
    0x21d5c73: add    rsp,0x10
    0x21d5c77: pop    rbx
    0x21d5c78: pop    r14
    0x21d5c7a: pop    r15
    0x21d5c7c: ret
    */
    throw "TODO: reconstruct 0x21d5c10";
}
// XP2 pending 0x22d50c0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign>::size() const {
    /* XP2 assembly
    0x22d50c0: mov    rax,QWORD PTR [rdi+0x8]
    0x22d50c4: sub    rax,QWORD PTR [rdi]
    0x22d50c7: shr    rax,0x3
    0x22d50cb: ret
    */
    throw "TODO: reconstruct 0x22d50c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>
// XP2 pending 0x2246c10
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246c10: xorps  xmm0,xmm0
    0x2246c13: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246c17: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2246c1b: movups XMMWORD PTR [rdi],xmm0
    0x2246c1e: ret
    */
    throw "TODO: reconstruct 0x2246c10";
}
// XP2 pending 0x2248ff0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2248ff0: push   rbx
    0x2248ff1: mov    rbx,rdi
    0x2248ff4: call   1e42470 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>::clear()@plt>
    0x2248ff9: lea    rdi,[rbx+0x18]
    0x2248ffd: call   1f40790 <std::__1::__vector_base<GameCore::Definition::GovernorPromotion*, std::__1::allocator<GameCore::Definition::GovernorPromotion*> >::~__vector_base()@plt>
    0x2249002: mov    rdi,rbx
    0x2249005: pop    rbx
    0x2249006: jmp    1f40790 <std::__1::__vector_base<GameCore::Definition::GovernorPromotion*, std::__1::allocator<GameCore::Definition::GovernorPromotion*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248ff0";
}
// XP2 pending 0x22a1400
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>::clear() {
    /* XP2 assembly
    0x22a1400: push   r15
    0x22a1402: push   r14
    0x22a1404: push   rbx
    0x22a1405: mov    r14,rdi
    0x22a1408: mov    rbx,QWORD PTR [r14]
    0x22a140b: mov    r15,QWORD PTR [r14+0x8]
    0x22a140f: cmp    rbx,r15
    0x22a1412: je     22a1437
    0x22a1414: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a1420: mov    rdi,QWORD PTR [rbx]
    0x22a1423: test   rdi,rdi
    0x22a1426: je     22a142e
    0x22a1428: mov    rax,QWORD PTR [rdi]
    0x22a142b: call   QWORD PTR [rax+0x8]
    0x22a142e: add    rbx,0x8
    0x22a1432: cmp    r15,rbx
    0x22a1435: jne    22a1420
    0x22a1437: mov    rax,QWORD PTR [r14]
    0x22a143a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a143e: mov    QWORD PTR [r14+0x8],rax
    0x22a1442: mov    QWORD PTR [r14+0x20],rcx
    0x22a1446: pop    rbx
    0x22a1447: pop    r14
    0x22a1449: pop    r15
    0x22a144b: ret
    */
    throw "TODO: reconstruct 0x22a1400";
}
// XP2 pending 0x22d5ba0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22d5ba0: push   r14
    0x22d5ba2: push   rbx
    0x22d5ba3: push   rax
    0x22d5ba4: mov    rbx,rdi
    0x22d5ba7: mov    r14d,esi
    0x22d5baa: mov    rsi,r14
    0x22d5bad: call   1fa65f0 <std::__1::vector<GameCore::Definition::GovernorPromotion*, std::__1::allocator<GameCore::Definition::GovernorPromotion*> >::reserve(unsigned long)@plt>
    0x22d5bb2: add    rbx,0x18
    0x22d5bb6: mov    rdi,rbx
    0x22d5bb9: mov    rsi,r14
    0x22d5bbc: add    rsp,0x8
    0x22d5bc0: pop    rbx
    0x22d5bc1: pop    r14
    0x22d5bc3: jmp    1fa65f0 <std::__1::vector<GameCore::Definition::GovernorPromotion*, std::__1::allocator<GameCore::Definition::GovernorPromotion*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22d5ba0";
}
// XP2 pending 0x22d5be0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>::push_back(GameCore::Definition::GovernorPromotion * value) {
    /* XP2 assembly
    0x22d5be0: push   r14
    0x22d5be2: push   rbx
    0x22d5be3: push   rax
    0x22d5be4: mov    rbx,rdi
    0x22d5be7: mov    QWORD PTR [rsp],rsi
    0x22d5beb: test   rsi,rsi
    0x22d5bee: je     22d5c38
    0x22d5bf0: mov    rax,QWORD PTR [rbx+0x8]
    0x22d5bf4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22d5bf8: jae    22d5c08
    0x22d5bfa: mov    rcx,QWORD PTR [rsp]
    0x22d5bfe: mov    QWORD PTR [rax],rcx
    0x22d5c01: add    QWORD PTR [rbx+0x8],0x8
    0x22d5c06: jmp    22d5c13
    0x22d5c08: mov    rsi,rsp
    0x22d5c0b: mov    rdi,rbx
    0x22d5c0e: call   1fac3f0 <void std::__1::vector<GameCore::Definition::GovernorPromotion*, std::__1::allocator<GameCore::Definition::GovernorPromotion*> >::__emplace_back_slow_path<GameCore::Definition::GovernorPromotion*&>(GameCore::Definition::GovernorPromotion*&)@plt>
    0x22d5c13: mov    rdi,QWORD PTR [rbx+0x18]
    0x22d5c17: mov    rsi,QWORD PTR [rbx+0x20]
    0x22d5c1b: lea    rbx,[rbx+0x18]
    0x22d5c1f: mov    r14,rsp
    0x22d5c22: mov    rdx,r14
    0x22d5c25: call   1e4f2b0 <std::__1::__wrap_iter<GameCore::Definition::GovernorPromotion**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::GovernorPromotion**>, GameCore::Definition::GovernorPromotion*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>::push_back(GameCore::Definition::GovernorPromotion*)::{lambda(GameCore::Definition::GovernorPromotion const*, GameCore::Definition::GovernorPromotion const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::GovernorPromotion**>, std::__1::__wrap_iter<GameCore::Definition::GovernorPromotion**>, GameCore::Definition::GovernorPromotion* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>::push_back(GameCore::Definition::GovernorPromotion*)::{lambda(GameCore::Definition::GovernorPromotion const*, GameCore::Definition::GovernorPromotion const*)#1})@plt>
    0x22d5c2a: mov    rdi,rbx
    0x22d5c2d: mov    rsi,rax
    0x22d5c30: mov    rdx,r14
    0x22d5c33: call   1e5fe40 <std::__1::__wrap_iter<GameCore::Definition::GovernorPromotion**> std::__1::vector<GameCore::Definition::GovernorPromotion*, std::__1::allocator<GameCore::Definition::GovernorPromotion*> >::emplace<GameCore::Definition::GovernorPromotion*&>(std::__1::__wrap_iter<GameCore::Definition::GovernorPromotion* const*>, GameCore::Definition::GovernorPromotion*&)@plt>
    0x22d5c38: add    rsp,0x8
    0x22d5c3c: pop    rbx
    0x22d5c3d: pop    r14
    0x22d5c3f: ret
    */
    throw "TODO: reconstruct 0x22d5be0";
}
// XP2 pending 0x2295640
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>::begin() {
    /* XP2 assembly
    0x2295640: mov    rax,QWORD PTR [rdi]
    0x2295643: ret
    */
    throw "TODO: reconstruct 0x2295640";
}
// XP2 pending 0x2104360
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>::begin() const {
    /* XP2 assembly
    0x2104360: mov    rax,QWORD PTR [rdi]
    0x2104363: ret
    */
    throw "TODO: reconstruct 0x2104360";
}
// XP2 pending 0x2295650
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>::end() {
    /* XP2 assembly
    0x2295650: mov    rax,QWORD PTR [rdi+0x8]
    0x2295654: ret
    */
    throw "TODO: reconstruct 0x2295650";
}
// XP2 pending 0x2104370
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>::end() const {
    /* XP2 assembly
    0x2104370: mov    rax,QWORD PTR [rdi+0x8]
    0x2104374: ret
    */
    throw "TODO: reconstruct 0x2104370";
}
// XP2 pending 0x2294f40
const GameCore::Definition::GovernorPromotion * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2294f40: push   rbp
    0x2294f41: push   r15
    0x2294f43: push   r14
    0x2294f45: push   rbx
    0x2294f46: push   rax
    0x2294f47: mov    r15d,esi
    0x2294f4a: mov    rbx,QWORD PTR [rdi]
    0x2294f4d: mov    rbp,QWORD PTR [rdi+0x8]
    0x2294f51: xor    r14d,r14d
    0x2294f54: cmp    rbx,rbp
    0x2294f57: je     2294f7b
    0x2294f59: nop    DWORD PTR [rax+0x0]
    0x2294f60: mov    rdi,QWORD PTR [rbx]
    0x2294f63: call   1e5f4f0 <GameCore::Definition::GovernorPromotion::GetDatabaseRowId() const@plt>
    0x2294f68: cmp    eax,r15d
    0x2294f6b: je     2294f78
    0x2294f6d: add    rbx,0x8
    0x2294f71: cmp    rbp,rbx
    0x2294f74: jne    2294f60
    0x2294f76: jmp    2294f7b
    0x2294f78: mov    r14,QWORD PTR [rbx]
    0x2294f7b: mov    rax,r14
    0x2294f7e: add    rsp,0x8
    0x2294f82: pop    rbx
    0x2294f83: pop    r14
    0x2294f85: pop    r15
    0x2294f87: pop    rbp
    0x2294f88: ret
    */
    throw "TODO: reconstruct 0x2294f40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition>
// XP2 pending 0x2246c20
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246c20: xorps  xmm0,xmm0
    0x2246c23: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246c27: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2246c2b: movups XMMWORD PTR [rdi],xmm0
    0x2246c2e: ret
    */
    throw "TODO: reconstruct 0x2246c20";
}
// XP2 pending 0x2248fd0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2248fd0: push   rbx
    0x2248fd1: mov    rbx,rdi
    0x2248fd4: call   1e32aa0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition>::clear()@plt>
    0x2248fd9: lea    rdi,[rbx+0x18]
    0x2248fdd: call   1e65ee0 <std::__1::__vector_base<GameCore::Definition::GovernorPromotionCondition*, std::__1::allocator<GameCore::Definition::GovernorPromotionCondition*> >::~__vector_base()@plt>
    0x2248fe2: mov    rdi,rbx
    0x2248fe5: pop    rbx
    0x2248fe6: jmp    1e65ee0 <std::__1::__vector_base<GameCore::Definition::GovernorPromotionCondition*, std::__1::allocator<GameCore::Definition::GovernorPromotionCondition*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248fd0";
}
// XP2 pending 0x22a1470
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition>::clear() {
    /* XP2 assembly
    0x22a1470: push   r15
    0x22a1472: push   r14
    0x22a1474: push   rbx
    0x22a1475: mov    r14,rdi
    0x22a1478: mov    rbx,QWORD PTR [r14]
    0x22a147b: mov    r15,QWORD PTR [r14+0x8]
    0x22a147f: cmp    rbx,r15
    0x22a1482: je     22a14a7
    0x22a1484: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a1490: mov    rdi,QWORD PTR [rbx]
    0x22a1493: test   rdi,rdi
    0x22a1496: je     22a149e
    0x22a1498: mov    rax,QWORD PTR [rdi]
    0x22a149b: call   QWORD PTR [rax+0x8]
    0x22a149e: add    rbx,0x8
    0x22a14a2: cmp    r15,rbx
    0x22a14a5: jne    22a1490
    0x22a14a7: mov    rax,QWORD PTR [r14]
    0x22a14aa: mov    rcx,QWORD PTR [r14+0x18]
    0x22a14ae: mov    QWORD PTR [r14+0x8],rax
    0x22a14b2: mov    QWORD PTR [r14+0x20],rcx
    0x22a14b6: pop    rbx
    0x22a14b7: pop    r14
    0x22a14b9: pop    r15
    0x22a14bb: ret
    */
    throw "TODO: reconstruct 0x22a1470";
}
// XP2 pending 0x22d63b0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22d63b0: push   r14
    0x22d63b2: push   rbx
    0x22d63b3: push   rax
    0x22d63b4: mov    rbx,rdi
    0x22d63b7: mov    r14d,esi
    0x22d63ba: mov    rsi,r14
    0x22d63bd: call   1f30f50 <std::__1::vector<GameCore::Definition::GovernorPromotionCondition*, std::__1::allocator<GameCore::Definition::GovernorPromotionCondition*> >::reserve(unsigned long)@plt>
    0x22d63c2: add    rbx,0x18
    0x22d63c6: mov    rdi,rbx
    0x22d63c9: mov    rsi,r14
    0x22d63cc: add    rsp,0x8
    0x22d63d0: pop    rbx
    0x22d63d1: pop    r14
    0x22d63d3: jmp    1f30f50 <std::__1::vector<GameCore::Definition::GovernorPromotionCondition*, std::__1::allocator<GameCore::Definition::GovernorPromotionCondition*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22d63b0";
}
// XP2 pending 0x22d6400
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition>::push_back(GameCore::Definition::GovernorPromotionCondition * value) {
    /* XP2 assembly
    0x22d6400: push   r14
    0x22d6402: push   rbx
    0x22d6403: push   rax
    0x22d6404: mov    rbx,rdi
    0x22d6407: mov    QWORD PTR [rsp],rsi
    0x22d640b: test   rsi,rsi
    0x22d640e: je     22d6458
    0x22d6410: mov    rax,QWORD PTR [rbx+0x8]
    0x22d6414: cmp    rax,QWORD PTR [rbx+0x10]
    0x22d6418: jae    22d6428
    0x22d641a: mov    rcx,QWORD PTR [rsp]
    0x22d641e: mov    QWORD PTR [rax],rcx
    0x22d6421: add    QWORD PTR [rbx+0x8],0x8
    0x22d6426: jmp    22d6433
    0x22d6428: mov    rsi,rsp
    0x22d642b: mov    rdi,rbx
    0x22d642e: call   1e3e470 <void std::__1::vector<GameCore::Definition::GovernorPromotionCondition*, std::__1::allocator<GameCore::Definition::GovernorPromotionCondition*> >::__emplace_back_slow_path<GameCore::Definition::GovernorPromotionCondition*&>(GameCore::Definition::GovernorPromotionCondition*&)@plt>
    0x22d6433: mov    rdi,QWORD PTR [rbx+0x18]
    0x22d6437: mov    rsi,QWORD PTR [rbx+0x20]
    0x22d643b: lea    rbx,[rbx+0x18]
    0x22d643f: mov    r14,rsp
    0x22d6442: mov    rdx,r14
    0x22d6445: call   1ebc270 <std::__1::__wrap_iter<GameCore::Definition::GovernorPromotionCondition**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::GovernorPromotionCondition**>, GameCore::Definition::GovernorPromotionCondition*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition>::push_back(GameCore::Definition::GovernorPromotionCondition*)::{lambda(GameCore::Definition::GovernorPromotionCondition const*, GameCore::Definition::GovernorPromotionCondition const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::GovernorPromotionCondition**>, std::__1::__wrap_iter<GameCore::Definition::GovernorPromotionCondition**>, GameCore::Definition::GovernorPromotionCondition* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition>::push_back(GameCore::Definition::GovernorPromotionCondition*)::{lambda(GameCore::Definition::GovernorPromotionCondition const*, GameCore::Definition::GovernorPromotionCondition const*)#1})@plt>
    0x22d644a: mov    rdi,rbx
    0x22d644d: mov    rsi,rax
    0x22d6450: mov    rdx,r14
    0x22d6453: call   1e11df0 <std::__1::__wrap_iter<GameCore::Definition::GovernorPromotionCondition**> std::__1::vector<GameCore::Definition::GovernorPromotionCondition*, std::__1::allocator<GameCore::Definition::GovernorPromotionCondition*> >::emplace<GameCore::Definition::GovernorPromotionCondition*&>(std::__1::__wrap_iter<GameCore::Definition::GovernorPromotionCondition* const*>, GameCore::Definition::GovernorPromotionCondition*&)@plt>
    0x22d6458: add    rsp,0x8
    0x22d645c: pop    rbx
    0x22d645d: pop    r14
    0x22d645f: ret
    */
    throw "TODO: reconstruct 0x22d6400";
}
// XP2 pending 0x2295a00
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition>::begin() {
    /* XP2 assembly
    0x2295a00: mov    rax,QWORD PTR [rdi]
    0x2295a03: ret
    */
    throw "TODO: reconstruct 0x2295a00";
}
// XP2 pending 0x2b0d920
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition>::begin() const {
    /* XP2 assembly
    0x2b0d920: mov    rax,QWORD PTR [rdi]
    0x2b0d923: ret
    */
    throw "TODO: reconstruct 0x2b0d920";
}
// XP2 pending 0x2295a10
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition>::end() {
    /* XP2 assembly
    0x2295a10: mov    rax,QWORD PTR [rdi+0x8]
    0x2295a14: ret
    */
    throw "TODO: reconstruct 0x2295a10";
}
// XP2 pending 0x2b0d930
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition>::end() const {
    /* XP2 assembly
    0x2b0d930: mov    rax,QWORD PTR [rdi+0x8]
    0x2b0d934: ret
    */
    throw "TODO: reconstruct 0x2b0d930";
}
// XP2 pending 0x2dcebb0
const GameCore::Definition::GovernorPromotionCondition * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition>::Find(uint32_t uiHashOrIndex) const {
    /* XP2 assembly
    0x2dcebb0: push   r15
    0x2dcebb2: push   r14
    0x2dcebb4: push   rbx
    0x2dcebb5: sub    rsp,0x10
    0x2dcebb9: mov    r14,rdi
    0x2dcebbc: mov    DWORD PTR [rsp+0xc],esi
    0x2dcebc0: mov    ebx,esi
    0x2dcebc2: mov    rax,QWORD PTR [r14+0x8]
    0x2dcebc6: sub    rax,QWORD PTR [r14]
    0x2dcebc9: sar    rax,0x3
    0x2dcebcd: cmp    rax,rbx
    0x2dcebd0: jbe    2dcebdb
    0x2dcebd2: shl    rbx,0x3
    0x2dcebd6: add    rbx,QWORD PTR [r14]
    0x2dcebd9: jmp    2dcec0c
    0x2dcebdb: mov    rdi,QWORD PTR [r14+0x18]
    0x2dcebdf: mov    rsi,QWORD PTR [r14+0x20]
    0x2dcebe3: lea    r15,[rsp+0xc]
    0x2dcebe8: mov    rdx,r15
    0x2dcebeb: call   1fa5a40 <std::__1::__wrap_iter<GameCore::Definition::GovernorPromotionCondition* const*> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::GovernorPromotionCondition* const*>, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition>::Find(unsigned int) const::{lambda(GameCore::Definition::GovernorPromotionCondition const*, unsigned int)#1}>(std::__1::__wrap_iter<GameCore::Definition::GovernorPromotionCondition* const*>, std::__1::__wrap_iter<GameCore::Definition::GovernorPromotionCondition* const*>, unsigned int const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition>::Find(unsigned int) const::{lambda(GameCore::Definition::GovernorPromotionCondition const*, unsigned int)#1})@plt>
    0x2dcebf0: mov    rbx,rax
    0x2dcebf3: mov    rsi,QWORD PTR [r14+0x20]
    0x2dcebf7: lea    rcx,[rsp+0x8]
    0x2dcebfc: mov    rdi,rbx
    0x2dcebff: mov    rdx,r15
    0x2dcec02: call   1f46d30 <std::__1::__wrap_iter<GameCore::Definition::GovernorPromotionCondition* const*> std::__1::__upper_bound<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition>::Find(unsigned int) const::{lambda(unsigned int, GameCore::Definition::GovernorPromotionCondition const*)#1}&, std::__1::__wrap_iter<GameCore::Definition::GovernorPromotionCondition* const*>, unsigned int>(std::__1::__wrap_iter<GameCore::Definition::GovernorPromotionCondition* const*>, std::__1::__wrap_iter<GameCore::Definition::GovernorPromotionCondition* const*>, unsigned int const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition>::Find(unsigned int) const::{lambda(unsigned int, GameCore::Definition::GovernorPromotionCondition const*)#1}&)@plt>
    0x2dcec07: cmp    rbx,rax
    0x2dcec0a: je     2dcec11
    0x2dcec0c: mov    rax,QWORD PTR [rbx]
    0x2dcec0f: jmp    2dcec13
    0x2dcec11: xor    eax,eax
    0x2dcec13: add    rsp,0x10
    0x2dcec17: pop    rbx
    0x2dcec18: pop    r14
    0x2dcec1a: pop    r15
    0x2dcec1c: ret
    */
    throw "TODO: reconstruct 0x2dcebb0";
}
// XP2 pending 0x22d63f0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition>::size() const {
    /* XP2 assembly
    0x22d63f0: mov    rax,QWORD PTR [rdi+0x8]
    0x22d63f4: sub    rax,QWORD PTR [rdi]
    0x22d63f7: shr    rax,0x3
    0x22d63fb: ret
    */
    throw "TODO: reconstruct 0x22d63f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor_XP2>
// XP2 pending 0x2246be0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor_XP2>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246be0: xorps  xmm0,xmm0
    0x2246be3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246be7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2246beb: movups XMMWORD PTR [rdi],xmm0
    0x2246bee: ret
    */
    throw "TODO: reconstruct 0x2246be0";
}
// XP2 pending 0x2249050
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor_XP2>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2249050: push   rbx
    0x2249051: mov    rbx,rdi
    0x2249054: call   1ef53c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor_XP2>::clear()@plt>
    0x2249059: lea    rdi,[rbx+0x18]
    0x224905d: call   1ecd290 <std::__1::__vector_base<GameCore::Definition::Governor_XP2*, std::__1::allocator<GameCore::Definition::Governor_XP2*> >::~__vector_base()@plt>
    0x2249062: mov    rdi,rbx
    0x2249065: pop    rbx
    0x2249066: jmp    1ecd290 <std::__1::__vector_base<GameCore::Definition::Governor_XP2*, std::__1::allocator<GameCore::Definition::Governor_XP2*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2249050";
}
// XP2 pending 0x22a12b0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor_XP2>::clear() {
    /* XP2 assembly
    0x22a12b0: push   r15
    0x22a12b2: push   r14
    0x22a12b4: push   rbx
    0x22a12b5: mov    r14,rdi
    0x22a12b8: mov    rbx,QWORD PTR [r14]
    0x22a12bb: mov    r15,QWORD PTR [r14+0x8]
    0x22a12bf: cmp    rbx,r15
    0x22a12c2: je     22a12e7
    0x22a12c4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a12d0: mov    rdi,QWORD PTR [rbx]
    0x22a12d3: test   rdi,rdi
    0x22a12d6: je     22a12de
    0x22a12d8: mov    rax,QWORD PTR [rdi]
    0x22a12db: call   QWORD PTR [rax+0x8]
    0x22a12de: add    rbx,0x8
    0x22a12e2: cmp    r15,rbx
    0x22a12e5: jne    22a12d0
    0x22a12e7: mov    rax,QWORD PTR [r14]
    0x22a12ea: mov    rcx,QWORD PTR [r14+0x18]
    0x22a12ee: mov    QWORD PTR [r14+0x8],rax
    0x22a12f2: mov    QWORD PTR [r14+0x20],rcx
    0x22a12f6: pop    rbx
    0x22a12f7: pop    r14
    0x22a12f9: pop    r15
    0x22a12fb: ret
    */
    throw "TODO: reconstruct 0x22a12b0";
}
// XP2 pending 0x22d4850
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor_XP2>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22d4850: push   r14
    0x22d4852: push   rbx
    0x22d4853: push   rax
    0x22d4854: mov    rbx,rdi
    0x22d4857: mov    r14d,esi
    0x22d485a: mov    rsi,r14
    0x22d485d: call   1f5cb30 <std::__1::vector<GameCore::Definition::Governor_XP2*, std::__1::allocator<GameCore::Definition::Governor_XP2*> >::reserve(unsigned long)@plt>
    0x22d4862: add    rbx,0x18
    0x22d4866: mov    rdi,rbx
    0x22d4869: mov    rsi,r14
    0x22d486c: add    rsp,0x8
    0x22d4870: pop    rbx
    0x22d4871: pop    r14
    0x22d4873: jmp    1f5cb30 <std::__1::vector<GameCore::Definition::Governor_XP2*, std::__1::allocator<GameCore::Definition::Governor_XP2*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22d4850";
}
// XP2 pending 0x22d48a0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor_XP2>::push_back(GameCore::Definition::Governor_XP2 * value) {
    /* XP2 assembly
    0x22d48a0: push   r14
    0x22d48a2: push   rbx
    0x22d48a3: push   rax
    0x22d48a4: mov    rbx,rdi
    0x22d48a7: mov    QWORD PTR [rsp],rsi
    0x22d48ab: test   rsi,rsi
    0x22d48ae: je     22d48f8
    0x22d48b0: mov    rax,QWORD PTR [rbx+0x8]
    0x22d48b4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22d48b8: jae    22d48c8
    0x22d48ba: mov    rcx,QWORD PTR [rsp]
    0x22d48be: mov    QWORD PTR [rax],rcx
    0x22d48c1: add    QWORD PTR [rbx+0x8],0x8
    0x22d48c6: jmp    22d48d3
    0x22d48c8: mov    rsi,rsp
    0x22d48cb: mov    rdi,rbx
    0x22d48ce: call   1e846a0 <void std::__1::vector<GameCore::Definition::Governor_XP2*, std::__1::allocator<GameCore::Definition::Governor_XP2*> >::__emplace_back_slow_path<GameCore::Definition::Governor_XP2*&>(GameCore::Definition::Governor_XP2*&)@plt>
    0x22d48d3: mov    rdi,QWORD PTR [rbx+0x18]
    0x22d48d7: mov    rsi,QWORD PTR [rbx+0x20]
    0x22d48db: lea    rbx,[rbx+0x18]
    0x22d48df: mov    r14,rsp
    0x22d48e2: mov    rdx,r14
    0x22d48e5: call   1ee1bc0 <std::__1::__wrap_iter<GameCore::Definition::Governor_XP2**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Governor_XP2**>, GameCore::Definition::Governor_XP2*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor_XP2>::push_back(GameCore::Definition::Governor_XP2*)::{lambda(GameCore::Definition::Governor_XP2 const*, GameCore::Definition::Governor_XP2 const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Governor_XP2**>, std::__1::__wrap_iter<GameCore::Definition::Governor_XP2**>, GameCore::Definition::Governor_XP2* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor_XP2>::push_back(GameCore::Definition::Governor_XP2*)::{lambda(GameCore::Definition::Governor_XP2 const*, GameCore::Definition::Governor_XP2 const*)#1})@plt>
    0x22d48ea: mov    rdi,rbx
    0x22d48ed: mov    rsi,rax
    0x22d48f0: mov    rdx,r14
    0x22d48f3: call   1e36ab0 <std::__1::__wrap_iter<GameCore::Definition::Governor_XP2**> std::__1::vector<GameCore::Definition::Governor_XP2*, std::__1::allocator<GameCore::Definition::Governor_XP2*> >::emplace<GameCore::Definition::Governor_XP2*&>(std::__1::__wrap_iter<GameCore::Definition::Governor_XP2* const*>, GameCore::Definition::Governor_XP2*&)@plt>
    0x22d48f8: add    rsp,0x8
    0x22d48fc: pop    rbx
    0x22d48fd: pop    r14
    0x22d48ff: ret
    */
    throw "TODO: reconstruct 0x22d48a0";
}
// XP2 pending 0x231c4e0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor_XP2>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor_XP2>::begin() {
    /* XP2 assembly
    0x231c4e0: mov    rax,QWORD PTR [rdi]
    0x231c4e3: ret
    */
    throw "TODO: reconstruct 0x231c4e0";
}
// XP2 pending 0x231c4f0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor_XP2>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor_XP2>::end() {
    /* XP2 assembly
    0x231c4f0: mov    rax,QWORD PTR [rdi+0x8]
    0x231c4f4: ret
    */
    throw "TODO: reconstruct 0x231c4f0";
}
// XP2 pending 0x22d4890
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor_XP2>::size() const {
    /* XP2 assembly
    0x22d4890: mov    rax,QWORD PTR [rdi+0x8]
    0x22d4894: sub    rax,QWORD PTR [rdi]
    0x22d4897: shr    rax,0x3
    0x22d489b: ret
    */
    throw "TODO: reconstruct 0x22d4890";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>
// XP2 pending 0x2246c70
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246c70: xorps  xmm0,xmm0
    0x2246c73: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246c77: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2246c7b: movups XMMWORD PTR [rdi],xmm0
    0x2246c7e: ret
    */
    throw "TODO: reconstruct 0x2246c70";
}
// XP2 pending 0x2248f30
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2248f30: push   rbx
    0x2248f31: mov    rbx,rdi
    0x2248f34: call   1f197d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::clear()@plt>
    0x2248f39: lea    rdi,[rbx+0x18]
    0x2248f3d: call   1edaae0 <std::__1::__vector_base<GameCore::Definition::GreatPersonClass*, std::__1::allocator<GameCore::Definition::GreatPersonClass*> >::~__vector_base()@plt>
    0x2248f42: mov    rdi,rbx
    0x2248f45: pop    rbx
    0x2248f46: jmp    1edaae0 <std::__1::__vector_base<GameCore::Definition::GreatPersonClass*, std::__1::allocator<GameCore::Definition::GreatPersonClass*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248f30";
}
// XP2 pending 0x22a16a0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::clear() {
    /* XP2 assembly
    0x22a16a0: push   r15
    0x22a16a2: push   r14
    0x22a16a4: push   rbx
    0x22a16a5: mov    r14,rdi
    0x22a16a8: mov    rbx,QWORD PTR [r14]
    0x22a16ab: mov    r15,QWORD PTR [r14+0x8]
    0x22a16af: cmp    rbx,r15
    0x22a16b2: je     22a16d7
    0x22a16b4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a16c0: mov    rdi,QWORD PTR [rbx]
    0x22a16c3: test   rdi,rdi
    0x22a16c6: je     22a16ce
    0x22a16c8: mov    rax,QWORD PTR [rdi]
    0x22a16cb: call   QWORD PTR [rax+0x8]
    0x22a16ce: add    rbx,0x8
    0x22a16d2: cmp    r15,rbx
    0x22a16d5: jne    22a16c0
    0x22a16d7: mov    rax,QWORD PTR [r14]
    0x22a16da: mov    rcx,QWORD PTR [r14+0x18]
    0x22a16de: mov    QWORD PTR [r14+0x8],rax
    0x22a16e2: mov    QWORD PTR [r14+0x20],rcx
    0x22a16e6: pop    rbx
    0x22a16e7: pop    r14
    0x22a16e9: pop    r15
    0x22a16eb: ret
    */
    throw "TODO: reconstruct 0x22a16a0";
}
// XP2 pending 0x22d77e0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22d77e0: push   r14
    0x22d77e2: push   rbx
    0x22d77e3: push   rax
    0x22d77e4: mov    rbx,rdi
    0x22d77e7: mov    r14d,esi
    0x22d77ea: mov    rsi,r14
    0x22d77ed: call   1e17100 <std::__1::vector<GameCore::Definition::GreatPersonClass*, std::__1::allocator<GameCore::Definition::GreatPersonClass*> >::reserve(unsigned long)@plt>
    0x22d77f2: add    rbx,0x18
    0x22d77f6: mov    rdi,rbx
    0x22d77f9: mov    rsi,r14
    0x22d77fc: add    rsp,0x8
    0x22d7800: pop    rbx
    0x22d7801: pop    r14
    0x22d7803: jmp    1e17100 <std::__1::vector<GameCore::Definition::GreatPersonClass*, std::__1::allocator<GameCore::Definition::GreatPersonClass*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22d77e0";
}
// XP2 pending 0x22d7820
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::push_back(GameCore::Definition::GreatPersonClass * value) {
    /* XP2 assembly
    0x22d7820: push   r14
    0x22d7822: push   rbx
    0x22d7823: push   rax
    0x22d7824: mov    rbx,rdi
    0x22d7827: mov    QWORD PTR [rsp],rsi
    0x22d782b: test   rsi,rsi
    0x22d782e: je     22d7878
    0x22d7830: mov    rax,QWORD PTR [rbx+0x8]
    0x22d7834: cmp    rax,QWORD PTR [rbx+0x10]
    0x22d7838: jae    22d7848
    0x22d783a: mov    rcx,QWORD PTR [rsp]
    0x22d783e: mov    QWORD PTR [rax],rcx
    0x22d7841: add    QWORD PTR [rbx+0x8],0x8
    0x22d7846: jmp    22d7853
    0x22d7848: mov    rsi,rsp
    0x22d784b: mov    rdi,rbx
    0x22d784e: call   1e81bf0 <void std::__1::vector<GameCore::Definition::GreatPersonClass*, std::__1::allocator<GameCore::Definition::GreatPersonClass*> >::__emplace_back_slow_path<GameCore::Definition::GreatPersonClass*&>(GameCore::Definition::GreatPersonClass*&)@plt>
    0x22d7853: mov    rdi,QWORD PTR [rbx+0x18]
    0x22d7857: mov    rsi,QWORD PTR [rbx+0x20]
    0x22d785b: lea    rbx,[rbx+0x18]
    0x22d785f: mov    r14,rsp
    0x22d7862: mov    rdx,r14
    0x22d7865: call   1ee25c0 <std::__1::__wrap_iter<GameCore::Definition::GreatPersonClass**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::GreatPersonClass**>, GameCore::Definition::GreatPersonClass*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::push_back(GameCore::Definition::GreatPersonClass*)::{lambda(GameCore::Definition::GreatPersonClass const*, GameCore::Definition::GreatPersonClass const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::GreatPersonClass**>, std::__1::__wrap_iter<GameCore::Definition::GreatPersonClass**>, GameCore::Definition::GreatPersonClass* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::push_back(GameCore::Definition::GreatPersonClass*)::{lambda(GameCore::Definition::GreatPersonClass const*, GameCore::Definition::GreatPersonClass const*)#1})@plt>
    0x22d786a: mov    rdi,rbx
    0x22d786d: mov    rsi,rax
    0x22d7870: mov    rdx,r14
    0x22d7873: call   1e13820 <std::__1::__wrap_iter<GameCore::Definition::GreatPersonClass**> std::__1::vector<GameCore::Definition::GreatPersonClass*, std::__1::allocator<GameCore::Definition::GreatPersonClass*> >::emplace<GameCore::Definition::GreatPersonClass*&>(std::__1::__wrap_iter<GameCore::Definition::GreatPersonClass* const*>, GameCore::Definition::GreatPersonClass*&)@plt>
    0x22d7878: add    rsp,0x8
    0x22d787c: pop    rbx
    0x22d787d: pop    r14
    0x22d787f: ret
    */
    throw "TODO: reconstruct 0x22d7820";
}
// XP2 pending 0x2295b50
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::begin() {
    /* XP2 assembly
    0x2295b50: mov    rax,QWORD PTR [rdi]
    0x2295b53: ret
    */
    throw "TODO: reconstruct 0x2295b50";
}
// XP2 pending 0x20a1060
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::begin() const {
    /* XP2 assembly
    0x20a1060: mov    rax,QWORD PTR [rdi]
    0x20a1063: ret
    */
    throw "TODO: reconstruct 0x20a1060";
}
// XP2 pending 0x2295b60
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::end() {
    /* XP2 assembly
    0x2295b60: mov    rax,QWORD PTR [rdi+0x8]
    0x2295b64: ret
    */
    throw "TODO: reconstruct 0x2295b60";
}
// XP2 pending 0x20a1070
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::end() const {
    /* XP2 assembly
    0x20a1070: mov    rax,QWORD PTR [rdi+0x8]
    0x20a1074: ret
    */
    throw "TODO: reconstruct 0x20a1070";
}
// XP2 pending 0x2287630
const GameCore::Definition::GreatPersonClass * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2287630: push   rbp
    0x2287631: push   r15
    0x2287633: push   r14
    0x2287635: push   rbx
    0x2287636: push   rax
    0x2287637: mov    r15d,esi
    0x228763a: mov    rbx,QWORD PTR [rdi]
    0x228763d: mov    rbp,QWORD PTR [rdi+0x8]
    0x2287641: xor    r14d,r14d
    0x2287644: cmp    rbx,rbp
    0x2287647: je     228766b
    0x2287649: nop    DWORD PTR [rax+0x0]
    0x2287650: mov    rdi,QWORD PTR [rbx]
    0x2287653: call   1f13a30 <GameCore::Definition::GreatPersonClass::GetDatabaseRowId() const@plt>
    0x2287658: cmp    eax,r15d
    0x228765b: je     2287668
    0x228765d: add    rbx,0x8
    0x2287661: cmp    rbp,rbx
    0x2287664: jne    2287650
    0x2287666: jmp    228766b
    0x2287668: mov    r14,QWORD PTR [rbx]
    0x228766b: mov    rax,r14
    0x228766e: add    rsp,0x8
    0x2287672: pop    rbx
    0x2287673: pop    r14
    0x2287675: pop    r15
    0x2287677: pop    rbp
    0x2287678: ret
    */
    throw "TODO: reconstruct 0x2287630";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>
// XP2 pending 0x2246cf0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246cf0: xorps  xmm0,xmm0
    0x2246cf3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246cf7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2246cfb: movups XMMWORD PTR [rdi],xmm0
    0x2246cfe: ret
    */
    throw "TODO: reconstruct 0x2246cf0";
}
// XP2 pending 0x2248e30
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2248e30: push   rbx
    0x2248e31: mov    rbx,rdi
    0x2248e34: call   1f0bdb0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::clear()@plt>
    0x2248e39: lea    rdi,[rbx+0x18]
    0x2248e3d: call   1e0d210 <std::__1::__vector_base<GameCore::Definition::GreatWorkObjectType*, std::__1::allocator<GameCore::Definition::GreatWorkObjectType*> >::~__vector_base()@plt>
    0x2248e42: mov    rdi,rbx
    0x2248e45: pop    rbx
    0x2248e46: jmp    1e0d210 <std::__1::__vector_base<GameCore::Definition::GreatWorkObjectType*, std::__1::allocator<GameCore::Definition::GreatWorkObjectType*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248e30";
}
// XP2 pending 0x22a1a20
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::clear() {
    /* XP2 assembly
    0x22a1a20: push   r15
    0x22a1a22: push   r14
    0x22a1a24: push   rbx
    0x22a1a25: mov    r14,rdi
    0x22a1a28: mov    rbx,QWORD PTR [r14]
    0x22a1a2b: mov    r15,QWORD PTR [r14+0x8]
    0x22a1a2f: cmp    rbx,r15
    0x22a1a32: je     22a1a57
    0x22a1a34: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a1a40: mov    rdi,QWORD PTR [rbx]
    0x22a1a43: test   rdi,rdi
    0x22a1a46: je     22a1a4e
    0x22a1a48: mov    rax,QWORD PTR [rdi]
    0x22a1a4b: call   QWORD PTR [rax+0x8]
    0x22a1a4e: add    rbx,0x8
    0x22a1a52: cmp    r15,rbx
    0x22a1a55: jne    22a1a40
    0x22a1a57: mov    rax,QWORD PTR [r14]
    0x22a1a5a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a1a5e: mov    QWORD PTR [r14+0x8],rax
    0x22a1a62: mov    QWORD PTR [r14+0x20],rcx
    0x22a1a66: pop    rbx
    0x22a1a67: pop    r14
    0x22a1a69: pop    r15
    0x22a1a6b: ret
    */
    throw "TODO: reconstruct 0x22a1a20";
}
// XP2 pending 0x22da9a0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22da9a0: push   r14
    0x22da9a2: push   rbx
    0x22da9a3: push   rax
    0x22da9a4: mov    rbx,rdi
    0x22da9a7: mov    r14d,esi
    0x22da9aa: mov    rsi,r14
    0x22da9ad: call   1f33510 <std::__1::vector<GameCore::Definition::GreatWorkObjectType*, std::__1::allocator<GameCore::Definition::GreatWorkObjectType*> >::reserve(unsigned long)@plt>
    0x22da9b2: add    rbx,0x18
    0x22da9b6: mov    rdi,rbx
    0x22da9b9: mov    rsi,r14
    0x22da9bc: add    rsp,0x8
    0x22da9c0: pop    rbx
    0x22da9c1: pop    r14
    0x22da9c3: jmp    1f33510 <std::__1::vector<GameCore::Definition::GreatWorkObjectType*, std::__1::allocator<GameCore::Definition::GreatWorkObjectType*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22da9a0";
}
// XP2 pending 0x22da9e0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::push_back(GameCore::Definition::GreatWorkObjectType * value) {
    /* XP2 assembly
    0x22da9e0: push   r14
    0x22da9e2: push   rbx
    0x22da9e3: push   rax
    0x22da9e4: mov    rbx,rdi
    0x22da9e7: mov    QWORD PTR [rsp],rsi
    0x22da9eb: test   rsi,rsi
    0x22da9ee: je     22daa38
    0x22da9f0: mov    rax,QWORD PTR [rbx+0x8]
    0x22da9f4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22da9f8: jae    22daa08
    0x22da9fa: mov    rcx,QWORD PTR [rsp]
    0x22da9fe: mov    QWORD PTR [rax],rcx
    0x22daa01: add    QWORD PTR [rbx+0x8],0x8
    0x22daa06: jmp    22daa13
    0x22daa08: mov    rsi,rsp
    0x22daa0b: mov    rdi,rbx
    0x22daa0e: call   1e9b050 <void std::__1::vector<GameCore::Definition::GreatWorkObjectType*, std::__1::allocator<GameCore::Definition::GreatWorkObjectType*> >::__emplace_back_slow_path<GameCore::Definition::GreatWorkObjectType*&>(GameCore::Definition::GreatWorkObjectType*&)@plt>
    0x22daa13: mov    rdi,QWORD PTR [rbx+0x18]
    0x22daa17: mov    rsi,QWORD PTR [rbx+0x20]
    0x22daa1b: lea    rbx,[rbx+0x18]
    0x22daa1f: mov    r14,rsp
    0x22daa22: mov    rdx,r14
    0x22daa25: call   1e460d0 <std::__1::__wrap_iter<GameCore::Definition::GreatWorkObjectType**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::GreatWorkObjectType**>, GameCore::Definition::GreatWorkObjectType*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::push_back(GameCore::Definition::GreatWorkObjectType*)::{lambda(GameCore::Definition::GreatWorkObjectType const*, GameCore::Definition::GreatWorkObjectType const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::GreatWorkObjectType**>, std::__1::__wrap_iter<GameCore::Definition::GreatWorkObjectType**>, GameCore::Definition::GreatWorkObjectType* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::push_back(GameCore::Definition::GreatWorkObjectType*)::{lambda(GameCore::Definition::GreatWorkObjectType const*, GameCore::Definition::GreatWorkObjectType const*)#1})@plt>
    0x22daa2a: mov    rdi,rbx
    0x22daa2d: mov    rsi,rax
    0x22daa30: mov    rdx,r14
    0x22daa33: call   1e02d00 <std::__1::__wrap_iter<GameCore::Definition::GreatWorkObjectType**> std::__1::vector<GameCore::Definition::GreatWorkObjectType*, std::__1::allocator<GameCore::Definition::GreatWorkObjectType*> >::emplace<GameCore::Definition::GreatWorkObjectType*&>(std::__1::__wrap_iter<GameCore::Definition::GreatWorkObjectType* const*>, GameCore::Definition::GreatWorkObjectType*&)@plt>
    0x22daa38: add    rsp,0x8
    0x22daa3c: pop    rbx
    0x22daa3d: pop    r14
    0x22daa3f: ret
    */
    throw "TODO: reconstruct 0x22da9e0";
}
// XP2 pending 0x2296890
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::begin() {
    /* XP2 assembly
    0x2296890: mov    rax,QWORD PTR [rdi]
    0x2296893: ret
    */
    throw "TODO: reconstruct 0x2296890";
}
// XP2 pending 0x203c0b0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::begin() const {
    /* XP2 assembly
    0x203c0b0: mov    rax,QWORD PTR [rdi]
    0x203c0b3: ret
    */
    throw "TODO: reconstruct 0x203c0b0";
}
// XP2 pending 0x22968a0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::end() {
    /* XP2 assembly
    0x22968a0: mov    rax,QWORD PTR [rdi+0x8]
    0x22968a4: ret
    */
    throw "TODO: reconstruct 0x22968a0";
}
// XP2 pending 0x203c0c0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::end() const {
    /* XP2 assembly
    0x203c0c0: mov    rax,QWORD PTR [rdi+0x8]
    0x203c0c4: ret
    */
    throw "TODO: reconstruct 0x203c0c0";
}
// XP2 pending 0x22876e0
const GameCore::Definition::GreatWorkObjectType * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x22876e0: push   rbp
    0x22876e1: push   r15
    0x22876e3: push   r14
    0x22876e5: push   rbx
    0x22876e6: push   rax
    0x22876e7: mov    r15d,esi
    0x22876ea: mov    rbx,QWORD PTR [rdi]
    0x22876ed: mov    rbp,QWORD PTR [rdi+0x8]
    0x22876f1: xor    r14d,r14d
    0x22876f4: cmp    rbx,rbp
    0x22876f7: je     228771b
    0x22876f9: nop    DWORD PTR [rax+0x0]
    0x2287700: mov    rdi,QWORD PTR [rbx]
    0x2287703: call   1e2b8d0 <GameCore::Definition::GreatWorkObjectType::GetDatabaseRowId() const@plt>
    0x2287708: cmp    eax,r15d
    0x228770b: je     2287718
    0x228770d: add    rbx,0x8
    0x2287711: cmp    rbp,rbx
    0x2287714: jne    2287700
    0x2287716: jmp    228771b
    0x2287718: mov    r14,QWORD PTR [rbx]
    0x228771b: mov    rax,r14
    0x228771e: add    rsp,0x8
    0x2287722: pop    rbx
    0x2287723: pop    r14
    0x2287725: pop    r15
    0x2287727: pop    rbp
    0x2287728: ret
    */
    throw "TODO: reconstruct 0x22876e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType>
// XP2 pending 0x2246d00
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246d00: xorps  xmm0,xmm0
    0x2246d03: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246d07: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2246d0b: movups XMMWORD PTR [rdi],xmm0
    0x2246d0e: ret
    */
    throw "TODO: reconstruct 0x2246d00";
}
// XP2 pending 0x2248e10
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2248e10: push   rbx
    0x2248e11: mov    rbx,rdi
    0x2248e14: call   1ecbff0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType>::clear()@plt>
    0x2248e19: lea    rdi,[rbx+0x18]
    0x2248e1d: call   1e06bc0 <std::__1::__vector_base<GameCore::Definition::GreatWorkSlotType*, std::__1::allocator<GameCore::Definition::GreatWorkSlotType*> >::~__vector_base()@plt>
    0x2248e22: mov    rdi,rbx
    0x2248e25: pop    rbx
    0x2248e26: jmp    1e06bc0 <std::__1::__vector_base<GameCore::Definition::GreatWorkSlotType*, std::__1::allocator<GameCore::Definition::GreatWorkSlotType*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248e10";
}
// XP2 pending 0x22a1a90
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType>::clear() {
    /* XP2 assembly
    0x22a1a90: push   r15
    0x22a1a92: push   r14
    0x22a1a94: push   rbx
    0x22a1a95: mov    r14,rdi
    0x22a1a98: mov    rbx,QWORD PTR [r14]
    0x22a1a9b: mov    r15,QWORD PTR [r14+0x8]
    0x22a1a9f: cmp    rbx,r15
    0x22a1aa2: je     22a1ac7
    0x22a1aa4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a1ab0: mov    rdi,QWORD PTR [rbx]
    0x22a1ab3: test   rdi,rdi
    0x22a1ab6: je     22a1abe
    0x22a1ab8: mov    rax,QWORD PTR [rdi]
    0x22a1abb: call   QWORD PTR [rax+0x8]
    0x22a1abe: add    rbx,0x8
    0x22a1ac2: cmp    r15,rbx
    0x22a1ac5: jne    22a1ab0
    0x22a1ac7: mov    rax,QWORD PTR [r14]
    0x22a1aca: mov    rcx,QWORD PTR [r14+0x18]
    0x22a1ace: mov    QWORD PTR [r14+0x8],rax
    0x22a1ad2: mov    QWORD PTR [r14+0x20],rcx
    0x22a1ad6: pop    rbx
    0x22a1ad7: pop    r14
    0x22a1ad9: pop    r15
    0x22a1adb: ret
    */
    throw "TODO: reconstruct 0x22a1a90";
}
// XP2 pending 0x22db1b0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22db1b0: push   r14
    0x22db1b2: push   rbx
    0x22db1b3: push   rax
    0x22db1b4: mov    rbx,rdi
    0x22db1b7: mov    r14d,esi
    0x22db1ba: mov    rsi,r14
    0x22db1bd: call   1ed6260 <std::__1::vector<GameCore::Definition::GreatWorkSlotType*, std::__1::allocator<GameCore::Definition::GreatWorkSlotType*> >::reserve(unsigned long)@plt>
    0x22db1c2: add    rbx,0x18
    0x22db1c6: mov    rdi,rbx
    0x22db1c9: mov    rsi,r14
    0x22db1cc: add    rsp,0x8
    0x22db1d0: pop    rbx
    0x22db1d1: pop    r14
    0x22db1d3: jmp    1ed6260 <std::__1::vector<GameCore::Definition::GreatWorkSlotType*, std::__1::allocator<GameCore::Definition::GreatWorkSlotType*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22db1b0";
}
// XP2 pending 0x22db200
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType>::push_back(GameCore::Definition::GreatWorkSlotType * value) {
    /* XP2 assembly
    0x22db200: push   r14
    0x22db202: push   rbx
    0x22db203: push   rax
    0x22db204: mov    rbx,rdi
    0x22db207: mov    QWORD PTR [rsp],rsi
    0x22db20b: test   rsi,rsi
    0x22db20e: je     22db258
    0x22db210: mov    rax,QWORD PTR [rbx+0x8]
    0x22db214: cmp    rax,QWORD PTR [rbx+0x10]
    0x22db218: jae    22db228
    0x22db21a: mov    rcx,QWORD PTR [rsp]
    0x22db21e: mov    QWORD PTR [rax],rcx
    0x22db221: add    QWORD PTR [rbx+0x8],0x8
    0x22db226: jmp    22db233
    0x22db228: mov    rsi,rsp
    0x22db22b: mov    rdi,rbx
    0x22db22e: call   1fb4b60 <void std::__1::vector<GameCore::Definition::GreatWorkSlotType*, std::__1::allocator<GameCore::Definition::GreatWorkSlotType*> >::__emplace_back_slow_path<GameCore::Definition::GreatWorkSlotType*&>(GameCore::Definition::GreatWorkSlotType*&)@plt>
    0x22db233: mov    rdi,QWORD PTR [rbx+0x18]
    0x22db237: mov    rsi,QWORD PTR [rbx+0x20]
    0x22db23b: lea    rbx,[rbx+0x18]
    0x22db23f: mov    r14,rsp
    0x22db242: mov    rdx,r14
    0x22db245: call   1f1f2c0 <std::__1::__wrap_iter<GameCore::Definition::GreatWorkSlotType**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::GreatWorkSlotType**>, GameCore::Definition::GreatWorkSlotType*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType>::push_back(GameCore::Definition::GreatWorkSlotType*)::{lambda(GameCore::Definition::GreatWorkSlotType const*, GameCore::Definition::GreatWorkSlotType const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::GreatWorkSlotType**>, std::__1::__wrap_iter<GameCore::Definition::GreatWorkSlotType**>, GameCore::Definition::GreatWorkSlotType* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType>::push_back(GameCore::Definition::GreatWorkSlotType*)::{lambda(GameCore::Definition::GreatWorkSlotType const*, GameCore::Definition::GreatWorkSlotType const*)#1})@plt>
    0x22db24a: mov    rdi,rbx
    0x22db24d: mov    rsi,rax
    0x22db250: mov    rdx,r14
    0x22db253: call   1f15eb0 <std::__1::__wrap_iter<GameCore::Definition::GreatWorkSlotType**> std::__1::vector<GameCore::Definition::GreatWorkSlotType*, std::__1::allocator<GameCore::Definition::GreatWorkSlotType*> >::emplace<GameCore::Definition::GreatWorkSlotType*&>(std::__1::__wrap_iter<GameCore::Definition::GreatWorkSlotType* const*>, GameCore::Definition::GreatWorkSlotType*&)@plt>
    0x22db258: add    rsp,0x8
    0x22db25c: pop    rbx
    0x22db25d: pop    r14
    0x22db25f: ret
    */
    throw "TODO: reconstruct 0x22db200";
}
// XP2 pending 0x231c8c0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType>::begin() {
    /* XP2 assembly
    0x231c8c0: mov    rax,QWORD PTR [rdi]
    0x231c8c3: ret
    */
    throw "TODO: reconstruct 0x231c8c0";
}
// XP2 pending 0x231c8d0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType>::end() {
    /* XP2 assembly
    0x231c8d0: mov    rax,QWORD PTR [rdi+0x8]
    0x231c8d4: ret
    */
    throw "TODO: reconstruct 0x231c8d0";
}
// XP2 pending 0x295cb90
const GameCore::Definition::GreatWorkSlotType * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType>::At(uint32_t index) const {
    /* XP2 assembly
    0x295cb90: mov    eax,esi
    0x295cb92: mov    rcx,QWORD PTR [rdi+0x8]
    0x295cb96: sub    rcx,QWORD PTR [rdi]
    0x295cb99: sar    rcx,0x3
    0x295cb9d: cmp    rcx,rax
    0x295cba0: jbe    295cbaa
    0x295cba2: mov    rcx,QWORD PTR [rdi]
    0x295cba5: mov    rax,QWORD PTR [rcx+rax*8]
    0x295cba9: ret
    0x295cbaa: xor    eax,eax
    0x295cbac: ret
    */
    throw "TODO: reconstruct 0x295cb90";
}
// XP2 pending 0x2296970
const GameCore::Definition::GreatWorkSlotType * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2296970: push   rbp
    0x2296971: push   r15
    0x2296973: push   r14
    0x2296975: push   rbx
    0x2296976: push   rax
    0x2296977: mov    r15d,esi
    0x229697a: mov    rbx,QWORD PTR [rdi]
    0x229697d: mov    rbp,QWORD PTR [rdi+0x8]
    0x2296981: xor    r14d,r14d
    0x2296984: cmp    rbx,rbp
    0x2296987: je     22969ab
    0x2296989: nop    DWORD PTR [rax+0x0]
    0x2296990: mov    rdi,QWORD PTR [rbx]
    0x2296993: call   1ebeb40 <GameCore::Definition::GreatWorkSlotType::GetDatabaseRowId() const@plt>
    0x2296998: cmp    eax,r15d
    0x229699b: je     22969a8
    0x229699d: add    rbx,0x8
    0x22969a1: cmp    rbp,rbx
    0x22969a4: jne    2296990
    0x22969a6: jmp    22969ab
    0x22969a8: mov    r14,QWORD PTR [rbx]
    0x22969ab: mov    rax,r14
    0x22969ae: add    rsp,0x8
    0x22969b2: pop    rbx
    0x22969b3: pop    r14
    0x22969b5: pop    r15
    0x22969b7: pop    rbp
    0x22969b8: ret
    */
    throw "TODO: reconstruct 0x2296970";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_ImprovementType>
// XP2 pending 0x2246ca0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_ImprovementType>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246ca0: xorps  xmm0,xmm0
    0x2246ca3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246ca7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2246cab: movups XMMWORD PTR [rdi],xmm0
    0x2246cae: ret
    */
    throw "TODO: reconstruct 0x2246ca0";
}
// XP2 pending 0x2248ed0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_ImprovementType>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2248ed0: push   rbx
    0x2248ed1: mov    rbx,rdi
    0x2248ed4: call   1fa1000 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_ImprovementType>::clear()@plt>
    0x2248ed9: lea    rdi,[rbx+0x18]
    0x2248edd: call   1e577c0 <std::__1::__vector_base<GameCore::Definition::GreatWork_ImprovementType*, std::__1::allocator<GameCore::Definition::GreatWork_ImprovementType*> >::~__vector_base()@plt>
    0x2248ee2: mov    rdi,rbx
    0x2248ee5: pop    rbx
    0x2248ee6: jmp    1e577c0 <std::__1::__vector_base<GameCore::Definition::GreatWork_ImprovementType*, std::__1::allocator<GameCore::Definition::GreatWork_ImprovementType*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248ed0";
}
// XP2 pending 0x22a17f0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_ImprovementType>::clear() {
    /* XP2 assembly
    0x22a17f0: push   r15
    0x22a17f2: push   r14
    0x22a17f4: push   rbx
    0x22a17f5: mov    r14,rdi
    0x22a17f8: mov    rbx,QWORD PTR [r14]
    0x22a17fb: mov    r15,QWORD PTR [r14+0x8]
    0x22a17ff: cmp    rbx,r15
    0x22a1802: je     22a1827
    0x22a1804: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a1810: mov    rdi,QWORD PTR [rbx]
    0x22a1813: test   rdi,rdi
    0x22a1816: je     22a181e
    0x22a1818: mov    rax,QWORD PTR [rdi]
    0x22a181b: call   QWORD PTR [rax+0x8]
    0x22a181e: add    rbx,0x8
    0x22a1822: cmp    r15,rbx
    0x22a1825: jne    22a1810
    0x22a1827: mov    rax,QWORD PTR [r14]
    0x22a182a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a182e: mov    QWORD PTR [r14+0x8],rax
    0x22a1832: mov    QWORD PTR [r14+0x20],rcx
    0x22a1836: pop    rbx
    0x22a1837: pop    r14
    0x22a1839: pop    r15
    0x22a183b: ret
    */
    throw "TODO: reconstruct 0x22a17f0";
}
// XP2 pending 0x22d9040
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_ImprovementType>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22d9040: push   r14
    0x22d9042: push   rbx
    0x22d9043: push   rax
    0x22d9044: mov    rbx,rdi
    0x22d9047: mov    r14d,esi
    0x22d904a: mov    rsi,r14
    0x22d904d: call   1f1a760 <std::__1::vector<GameCore::Definition::GreatWork_ImprovementType*, std::__1::allocator<GameCore::Definition::GreatWork_ImprovementType*> >::reserve(unsigned long)@plt>
    0x22d9052: add    rbx,0x18
    0x22d9056: mov    rdi,rbx
    0x22d9059: mov    rsi,r14
    0x22d905c: add    rsp,0x8
    0x22d9060: pop    rbx
    0x22d9061: pop    r14
    0x22d9063: jmp    1f1a760 <std::__1::vector<GameCore::Definition::GreatWork_ImprovementType*, std::__1::allocator<GameCore::Definition::GreatWork_ImprovementType*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22d9040";
}
// XP2 pending 0x22d9090
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_ImprovementType>::push_back(GameCore::Definition::GreatWork_ImprovementType * value) {
    /* XP2 assembly
    0x22d9090: push   r14
    0x22d9092: push   rbx
    0x22d9093: push   rax
    0x22d9094: mov    rbx,rdi
    0x22d9097: mov    QWORD PTR [rsp],rsi
    0x22d909b: test   rsi,rsi
    0x22d909e: je     22d90e8
    0x22d90a0: mov    rax,QWORD PTR [rbx+0x8]
    0x22d90a4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22d90a8: jae    22d90b8
    0x22d90aa: mov    rcx,QWORD PTR [rsp]
    0x22d90ae: mov    QWORD PTR [rax],rcx
    0x22d90b1: add    QWORD PTR [rbx+0x8],0x8
    0x22d90b6: jmp    22d90c3
    0x22d90b8: mov    rsi,rsp
    0x22d90bb: mov    rdi,rbx
    0x22d90be: call   1eade00 <void std::__1::vector<GameCore::Definition::GreatWork_ImprovementType*, std::__1::allocator<GameCore::Definition::GreatWork_ImprovementType*> >::__emplace_back_slow_path<GameCore::Definition::GreatWork_ImprovementType*&>(GameCore::Definition::GreatWork_ImprovementType*&)@plt>
    0x22d90c3: mov    rdi,QWORD PTR [rbx+0x18]
    0x22d90c7: mov    rsi,QWORD PTR [rbx+0x20]
    0x22d90cb: lea    rbx,[rbx+0x18]
    0x22d90cf: mov    r14,rsp
    0x22d90d2: mov    rdx,r14
    0x22d90d5: call   1e55220 <std::__1::__wrap_iter<GameCore::Definition::GreatWork_ImprovementType**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::GreatWork_ImprovementType**>, GameCore::Definition::GreatWork_ImprovementType*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_ImprovementType>::push_back(GameCore::Definition::GreatWork_ImprovementType*)::{lambda(GameCore::Definition::GreatWork_ImprovementType const*, GameCore::Definition::GreatWork_ImprovementType const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::GreatWork_ImprovementType**>, std::__1::__wrap_iter<GameCore::Definition::GreatWork_ImprovementType**>, GameCore::Definition::GreatWork_ImprovementType* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_ImprovementType>::push_back(GameCore::Definition::GreatWork_ImprovementType*)::{lambda(GameCore::Definition::GreatWork_ImprovementType const*, GameCore::Definition::GreatWork_ImprovementType const*)#1})@plt>
    0x22d90da: mov    rdi,rbx
    0x22d90dd: mov    rsi,rax
    0x22d90e0: mov    rdx,r14
    0x22d90e3: call   1ea1330 <std::__1::__wrap_iter<GameCore::Definition::GreatWork_ImprovementType**> std::__1::vector<GameCore::Definition::GreatWork_ImprovementType*, std::__1::allocator<GameCore::Definition::GreatWork_ImprovementType*> >::emplace<GameCore::Definition::GreatWork_ImprovementType*&>(std::__1::__wrap_iter<GameCore::Definition::GreatWork_ImprovementType* const*>, GameCore::Definition::GreatWork_ImprovementType*&)@plt>
    0x22d90e8: add    rsp,0x8
    0x22d90ec: pop    rbx
    0x22d90ed: pop    r14
    0x22d90ef: ret
    */
    throw "TODO: reconstruct 0x22d9090";
}
// XP2 pending 0x231c780
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_ImprovementType>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_ImprovementType>::begin() {
    /* XP2 assembly
    0x231c780: mov    rax,QWORD PTR [rdi]
    0x231c783: ret
    */
    throw "TODO: reconstruct 0x231c780";
}
// XP2 pending 0x231c790
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_ImprovementType>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_ImprovementType>::end() {
    /* XP2 assembly
    0x231c790: mov    rax,QWORD PTR [rdi+0x8]
    0x231c794: ret
    */
    throw "TODO: reconstruct 0x231c790";
}
// XP2 pending 0x264cd20
const GameCore::Definition::GreatWork_ImprovementType * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_ImprovementType>::Find(uint32_t uiHashOrIndex) const {
    /* XP2 assembly
    0x264cd20: push   r15
    0x264cd22: push   r14
    0x264cd24: push   rbx
    0x264cd25: sub    rsp,0x10
    0x264cd29: mov    r14,rdi
    0x264cd2c: mov    DWORD PTR [rsp+0xc],esi
    0x264cd30: mov    ebx,esi
    0x264cd32: mov    rax,QWORD PTR [r14+0x8]
    0x264cd36: sub    rax,QWORD PTR [r14]
    0x264cd39: sar    rax,0x3
    0x264cd3d: cmp    rax,rbx
    0x264cd40: jbe    264cd4b
    0x264cd42: shl    rbx,0x3
    0x264cd46: add    rbx,QWORD PTR [r14]
    0x264cd49: jmp    264cd7c
    0x264cd4b: mov    rdi,QWORD PTR [r14+0x18]
    0x264cd4f: mov    rsi,QWORD PTR [r14+0x20]
    0x264cd53: lea    r15,[rsp+0xc]
    0x264cd58: mov    rdx,r15
    0x264cd5b: call   1fa9b20 <std::__1::__wrap_iter<GameCore::Definition::GreatWork_ImprovementType* const*> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::GreatWork_ImprovementType* const*>, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_ImprovementType>::Find(unsigned int) const::{lambda(GameCore::Definition::GreatWork_ImprovementType const*, unsigned int)#1}>(std::__1::__wrap_iter<GameCore::Definition::GreatWork_ImprovementType* const*>, std::__1::__wrap_iter<GameCore::Definition::GreatWork_ImprovementType* const*>, unsigned int const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_ImprovementType>::Find(unsigned int) const::{lambda(GameCore::Definition::GreatWork_ImprovementType const*, unsigned int)#1})@plt>
    0x264cd60: mov    rbx,rax
    0x264cd63: mov    rsi,QWORD PTR [r14+0x20]
    0x264cd67: lea    rcx,[rsp+0x8]
    0x264cd6c: mov    rdi,rbx
    0x264cd6f: mov    rdx,r15
    0x264cd72: call   1ec82f0 <std::__1::__wrap_iter<GameCore::Definition::GreatWork_ImprovementType* const*> std::__1::__upper_bound<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_ImprovementType>::Find(unsigned int) const::{lambda(unsigned int, GameCore::Definition::GreatWork_ImprovementType const*)#1}&, std::__1::__wrap_iter<GameCore::Definition::GreatWork_ImprovementType* const*>, unsigned int>(std::__1::__wrap_iter<GameCore::Definition::GreatWork_ImprovementType* const*>, std::__1::__wrap_iter<GameCore::Definition::GreatWork_ImprovementType* const*>, unsigned int const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_ImprovementType>::Find(unsigned int) const::{lambda(unsigned int, GameCore::Definition::GreatWork_ImprovementType const*)#1}&)@plt>
    0x264cd77: cmp    rbx,rax
    0x264cd7a: je     264cd81
    0x264cd7c: mov    rax,QWORD PTR [rbx]
    0x264cd7f: jmp    264cd83
    0x264cd81: xor    eax,eax
    0x264cd83: add    rsp,0x10
    0x264cd87: pop    rbx
    0x264cd88: pop    r14
    0x264cd8a: pop    r15
    0x264cd8c: ret
    */
    throw "TODO: reconstruct 0x264cd20";
}
// XP2 pending 0x22d9080
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_ImprovementType>::size() const {
    /* XP2 assembly
    0x22d9080: mov    rax,QWORD PTR [rdi+0x8]
    0x22d9084: sub    rax,QWORD PTR [rdi]
    0x22d9087: shr    rax,0x3
    0x22d908b: ret
    */
    throw "TODO: reconstruct 0x22d9080";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_MODE>
// XP2 pending 0x2246cb0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_MODE>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246cb0: xorps  xmm0,xmm0
    0x2246cb3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246cb7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2246cbb: movups XMMWORD PTR [rdi],xmm0
    0x2246cbe: ret
    */
    throw "TODO: reconstruct 0x2246cb0";
}
// XP2 pending 0x2248eb0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_MODE>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2248eb0: push   rbx
    0x2248eb1: mov    rbx,rdi
    0x2248eb4: call   1e89fd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_MODE>::clear()@plt>
    0x2248eb9: lea    rdi,[rbx+0x18]
    0x2248ebd: call   1e56e70 <std::__1::__vector_base<GameCore::Definition::GreatWork_MODE*, std::__1::allocator<GameCore::Definition::GreatWork_MODE*> >::~__vector_base()@plt>
    0x2248ec2: mov    rdi,rbx
    0x2248ec5: pop    rbx
    0x2248ec6: jmp    1e56e70 <std::__1::__vector_base<GameCore::Definition::GreatWork_MODE*, std::__1::allocator<GameCore::Definition::GreatWork_MODE*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248eb0";
}
// XP2 pending 0x22a1860
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_MODE>::clear() {
    /* XP2 assembly
    0x22a1860: push   r15
    0x22a1862: push   r14
    0x22a1864: push   rbx
    0x22a1865: mov    r14,rdi
    0x22a1868: mov    rbx,QWORD PTR [r14]
    0x22a186b: mov    r15,QWORD PTR [r14+0x8]
    0x22a186f: cmp    rbx,r15
    0x22a1872: je     22a1897
    0x22a1874: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a1880: mov    rdi,QWORD PTR [rbx]
    0x22a1883: test   rdi,rdi
    0x22a1886: je     22a188e
    0x22a1888: mov    rax,QWORD PTR [rdi]
    0x22a188b: call   QWORD PTR [rax+0x8]
    0x22a188e: add    rbx,0x8
    0x22a1892: cmp    r15,rbx
    0x22a1895: jne    22a1880
    0x22a1897: mov    rax,QWORD PTR [r14]
    0x22a189a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a189e: mov    QWORD PTR [r14+0x8],rax
    0x22a18a2: mov    QWORD PTR [r14+0x20],rcx
    0x22a18a6: pop    rbx
    0x22a18a7: pop    r14
    0x22a18a9: pop    r15
    0x22a18ab: ret
    */
    throw "TODO: reconstruct 0x22a1860";
}
// XP2 pending 0x22d9870
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_MODE>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22d9870: push   r14
    0x22d9872: push   rbx
    0x22d9873: push   rax
    0x22d9874: mov    rbx,rdi
    0x22d9877: mov    r14d,esi
    0x22d987a: mov    rsi,r14
    0x22d987d: call   1eb8760 <std::__1::vector<GameCore::Definition::GreatWork_MODE*, std::__1::allocator<GameCore::Definition::GreatWork_MODE*> >::reserve(unsigned long)@plt>
    0x22d9882: add    rbx,0x18
    0x22d9886: mov    rdi,rbx
    0x22d9889: mov    rsi,r14
    0x22d988c: add    rsp,0x8
    0x22d9890: pop    rbx
    0x22d9891: pop    r14
    0x22d9893: jmp    1eb8760 <std::__1::vector<GameCore::Definition::GreatWork_MODE*, std::__1::allocator<GameCore::Definition::GreatWork_MODE*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22d9870";
}
// XP2 pending 0x22d98c0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_MODE>::push_back(GameCore::Definition::GreatWork_MODE * value) {
    /* XP2 assembly
    0x22d98c0: push   r14
    0x22d98c2: push   rbx
    0x22d98c3: push   rax
    0x22d98c4: mov    rbx,rdi
    0x22d98c7: mov    QWORD PTR [rsp],rsi
    0x22d98cb: test   rsi,rsi
    0x22d98ce: je     22d9918
    0x22d98d0: mov    rax,QWORD PTR [rbx+0x8]
    0x22d98d4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22d98d8: jae    22d98e8
    0x22d98da: mov    rcx,QWORD PTR [rsp]
    0x22d98de: mov    QWORD PTR [rax],rcx
    0x22d98e1: add    QWORD PTR [rbx+0x8],0x8
    0x22d98e6: jmp    22d98f3
    0x22d98e8: mov    rsi,rsp
    0x22d98eb: mov    rdi,rbx
    0x22d98ee: call   1e25c50 <void std::__1::vector<GameCore::Definition::GreatWork_MODE*, std::__1::allocator<GameCore::Definition::GreatWork_MODE*> >::__emplace_back_slow_path<GameCore::Definition::GreatWork_MODE*&>(GameCore::Definition::GreatWork_MODE*&)@plt>
    0x22d98f3: mov    rdi,QWORD PTR [rbx+0x18]
    0x22d98f7: mov    rsi,QWORD PTR [rbx+0x20]
    0x22d98fb: lea    rbx,[rbx+0x18]
    0x22d98ff: mov    r14,rsp
    0x22d9902: mov    rdx,r14
    0x22d9905: call   1e4f220 <std::__1::__wrap_iter<GameCore::Definition::GreatWork_MODE**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::GreatWork_MODE**>, GameCore::Definition::GreatWork_MODE*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_MODE>::push_back(GameCore::Definition::GreatWork_MODE*)::{lambda(GameCore::Definition::GreatWork_MODE const*, GameCore::Definition::GreatWork_MODE const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::GreatWork_MODE**>, std::__1::__wrap_iter<GameCore::Definition::GreatWork_MODE**>, GameCore::Definition::GreatWork_MODE* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_MODE>::push_back(GameCore::Definition::GreatWork_MODE*)::{lambda(GameCore::Definition::GreatWork_MODE const*, GameCore::Definition::GreatWork_MODE const*)#1})@plt>
    0x22d990a: mov    rdi,rbx
    0x22d990d: mov    rsi,rax
    0x22d9910: mov    rdx,r14
    0x22d9913: call   1e01490 <std::__1::__wrap_iter<GameCore::Definition::GreatWork_MODE**> std::__1::vector<GameCore::Definition::GreatWork_MODE*, std::__1::allocator<GameCore::Definition::GreatWork_MODE*> >::emplace<GameCore::Definition::GreatWork_MODE*&>(std::__1::__wrap_iter<GameCore::Definition::GreatWork_MODE* const*>, GameCore::Definition::GreatWork_MODE*&)@plt>
    0x22d9918: add    rsp,0x8
    0x22d991c: pop    rbx
    0x22d991d: pop    r14
    0x22d991f: ret
    */
    throw "TODO: reconstruct 0x22d98c0";
}
// XP2 pending 0x231c7e0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_MODE>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_MODE>::begin() {
    /* XP2 assembly
    0x231c7e0: mov    rax,QWORD PTR [rdi]
    0x231c7e3: ret
    */
    throw "TODO: reconstruct 0x231c7e0";
}
// XP2 pending 0x231c7f0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_MODE>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_MODE>::end() {
    /* XP2 assembly
    0x231c7f0: mov    rax,QWORD PTR [rdi+0x8]
    0x231c7f4: ret
    */
    throw "TODO: reconstruct 0x231c7f0";
}
// XP2 pending 0x22d98b0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_MODE>::size() const {
    /* XP2 assembly
    0x22d98b0: mov    rax,QWORD PTR [rdi+0x8]
    0x22d98b4: sub    rax,QWORD PTR [rdi]
    0x22d98b7: shr    rax,0x3
    0x22d98bb: ret
    */
    throw "TODO: reconstruct 0x22d98b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>
// XP2 pending 0x2246d10
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246d10: xorps  xmm0,xmm0
    0x2246d13: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246d17: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2246d1b: movups XMMWORD PTR [rdi],xmm0
    0x2246d1e: ret
    */
    throw "TODO: reconstruct 0x2246d10";
}
// XP2 pending 0x2248df0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2248df0: push   rbx
    0x2248df1: mov    rbx,rdi
    0x2248df4: call   1e7b8f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>::clear()@plt>
    0x2248df9: lea    rdi,[rbx+0x18]
    0x2248dfd: call   1f28a00 <std::__1::__vector_base<GameCore::Definition::Happiness*, std::__1::allocator<GameCore::Definition::Happiness*> >::~__vector_base()@plt>
    0x2248e02: mov    rdi,rbx
    0x2248e05: pop    rbx
    0x2248e06: jmp    1f28a00 <std::__1::__vector_base<GameCore::Definition::Happiness*, std::__1::allocator<GameCore::Definition::Happiness*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248df0";
}
// XP2 pending 0x22a1b00
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>::clear() {
    /* XP2 assembly
    0x22a1b00: push   r15
    0x22a1b02: push   r14
    0x22a1b04: push   rbx
    0x22a1b05: mov    r14,rdi
    0x22a1b08: mov    rbx,QWORD PTR [r14]
    0x22a1b0b: mov    r15,QWORD PTR [r14+0x8]
    0x22a1b0f: cmp    rbx,r15
    0x22a1b12: je     22a1b37
    0x22a1b14: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a1b20: mov    rdi,QWORD PTR [rbx]
    0x22a1b23: test   rdi,rdi
    0x22a1b26: je     22a1b2e
    0x22a1b28: mov    rax,QWORD PTR [rdi]
    0x22a1b2b: call   QWORD PTR [rax+0x8]
    0x22a1b2e: add    rbx,0x8
    0x22a1b32: cmp    r15,rbx
    0x22a1b35: jne    22a1b20
    0x22a1b37: mov    rax,QWORD PTR [r14]
    0x22a1b3a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a1b3e: mov    QWORD PTR [r14+0x8],rax
    0x22a1b42: mov    QWORD PTR [r14+0x20],rcx
    0x22a1b46: pop    rbx
    0x22a1b47: pop    r14
    0x22a1b49: pop    r15
    0x22a1b4b: ret
    */
    throw "TODO: reconstruct 0x22a1b00";
}
// XP2 pending 0x22db9e0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22db9e0: push   r14
    0x22db9e2: push   rbx
    0x22db9e3: push   rax
    0x22db9e4: mov    rbx,rdi
    0x22db9e7: mov    r14d,esi
    0x22db9ea: mov    rsi,r14
    0x22db9ed: call   1f79240 <std::__1::vector<GameCore::Definition::Happiness*, std::__1::allocator<GameCore::Definition::Happiness*> >::reserve(unsigned long)@plt>
    0x22db9f2: add    rbx,0x18
    0x22db9f6: mov    rdi,rbx
    0x22db9f9: mov    rsi,r14
    0x22db9fc: add    rsp,0x8
    0x22dba00: pop    rbx
    0x22dba01: pop    r14
    0x22dba03: jmp    1f79240 <std::__1::vector<GameCore::Definition::Happiness*, std::__1::allocator<GameCore::Definition::Happiness*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22db9e0";
}
// XP2 pending 0x22dba30
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>::push_back(GameCore::Definition::Happiness * value) {
    /* XP2 assembly
    0x22dba30: push   r14
    0x22dba32: push   rbx
    0x22dba33: push   rax
    0x22dba34: mov    rbx,rdi
    0x22dba37: mov    QWORD PTR [rsp],rsi
    0x22dba3b: test   rsi,rsi
    0x22dba3e: je     22dba88
    0x22dba40: mov    rax,QWORD PTR [rbx+0x8]
    0x22dba44: cmp    rax,QWORD PTR [rbx+0x10]
    0x22dba48: jae    22dba58
    0x22dba4a: mov    rcx,QWORD PTR [rsp]
    0x22dba4e: mov    QWORD PTR [rax],rcx
    0x22dba51: add    QWORD PTR [rbx+0x8],0x8
    0x22dba56: jmp    22dba63
    0x22dba58: mov    rsi,rsp
    0x22dba5b: mov    rdi,rbx
    0x22dba5e: call   1ef1c80 <void std::__1::vector<GameCore::Definition::Happiness*, std::__1::allocator<GameCore::Definition::Happiness*> >::__emplace_back_slow_path<GameCore::Definition::Happiness*&>(GameCore::Definition::Happiness*&)@plt>
    0x22dba63: mov    rdi,QWORD PTR [rbx+0x18]
    0x22dba67: mov    rsi,QWORD PTR [rbx+0x20]
    0x22dba6b: lea    rbx,[rbx+0x18]
    0x22dba6f: mov    r14,rsp
    0x22dba72: mov    rdx,r14
    0x22dba75: call   1f94fe0 <std::__1::__wrap_iter<GameCore::Definition::Happiness**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Happiness**>, GameCore::Definition::Happiness*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>::push_back(GameCore::Definition::Happiness*)::{lambda(GameCore::Definition::Happiness const*, GameCore::Definition::Happiness const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Happiness**>, std::__1::__wrap_iter<GameCore::Definition::Happiness**>, GameCore::Definition::Happiness* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>::push_back(GameCore::Definition::Happiness*)::{lambda(GameCore::Definition::Happiness const*, GameCore::Definition::Happiness const*)#1})@plt>
    0x22dba7a: mov    rdi,rbx
    0x22dba7d: mov    rsi,rax
    0x22dba80: mov    rdx,r14
    0x22dba83: call   1ee24a0 <std::__1::__wrap_iter<GameCore::Definition::Happiness**> std::__1::vector<GameCore::Definition::Happiness*, std::__1::allocator<GameCore::Definition::Happiness*> >::emplace<GameCore::Definition::Happiness*&>(std::__1::__wrap_iter<GameCore::Definition::Happiness* const*>, GameCore::Definition::Happiness*&)@plt>
    0x22dba88: add    rsp,0x8
    0x22dba8c: pop    rbx
    0x22dba8d: pop    r14
    0x22dba8f: ret
    */
    throw "TODO: reconstruct 0x22dba30";
}
// XP2 pending 0x231c920
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>::begin() {
    /* XP2 assembly
    0x231c920: mov    rax,QWORD PTR [rdi]
    0x231c923: ret
    */
    throw "TODO: reconstruct 0x231c920";
}
// XP2 pending 0x2473d70
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>::begin() const {
    /* XP2 assembly
    0x2473d70: mov    rax,QWORD PTR [rdi]
    0x2473d73: ret
    */
    throw "TODO: reconstruct 0x2473d70";
}
// XP2 pending 0x231c930
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>::end() {
    /* XP2 assembly
    0x231c930: mov    rax,QWORD PTR [rdi+0x8]
    0x231c934: ret
    */
    throw "TODO: reconstruct 0x231c930";
}
// XP2 pending 0x2473d80
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>::end() const {
    /* XP2 assembly
    0x2473d80: mov    rax,QWORD PTR [rdi+0x8]
    0x2473d84: ret
    */
    throw "TODO: reconstruct 0x2473d80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness_XP1>
// XP2 pending 0x2246d20
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness_XP1>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246d20: xorps  xmm0,xmm0
    0x2246d23: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246d27: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2246d2b: movups XMMWORD PTR [rdi],xmm0
    0x2246d2e: ret
    */
    throw "TODO: reconstruct 0x2246d20";
}
// XP2 pending 0x2248dd0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness_XP1>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2248dd0: push   rbx
    0x2248dd1: mov    rbx,rdi
    0x2248dd4: call   1e74270 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness_XP1>::clear()@plt>
    0x2248dd9: lea    rdi,[rbx+0x18]
    0x2248ddd: call   1e969d0 <std::__1::__vector_base<GameCore::Definition::Happiness_XP1*, std::__1::allocator<GameCore::Definition::Happiness_XP1*> >::~__vector_base()@plt>
    0x2248de2: mov    rdi,rbx
    0x2248de5: pop    rbx
    0x2248de6: jmp    1e969d0 <std::__1::__vector_base<GameCore::Definition::Happiness_XP1*, std::__1::allocator<GameCore::Definition::Happiness_XP1*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248dd0";
}
// XP2 pending 0x22a1b70
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness_XP1>::clear() {
    /* XP2 assembly
    0x22a1b70: push   r15
    0x22a1b72: push   r14
    0x22a1b74: push   rbx
    0x22a1b75: mov    r14,rdi
    0x22a1b78: mov    rbx,QWORD PTR [r14]
    0x22a1b7b: mov    r15,QWORD PTR [r14+0x8]
    0x22a1b7f: cmp    rbx,r15
    0x22a1b82: je     22a1ba7
    0x22a1b84: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a1b90: mov    rdi,QWORD PTR [rbx]
    0x22a1b93: test   rdi,rdi
    0x22a1b96: je     22a1b9e
    0x22a1b98: mov    rax,QWORD PTR [rdi]
    0x22a1b9b: call   QWORD PTR [rax+0x8]
    0x22a1b9e: add    rbx,0x8
    0x22a1ba2: cmp    r15,rbx
    0x22a1ba5: jne    22a1b90
    0x22a1ba7: mov    rax,QWORD PTR [r14]
    0x22a1baa: mov    rcx,QWORD PTR [r14+0x18]
    0x22a1bae: mov    QWORD PTR [r14+0x8],rax
    0x22a1bb2: mov    QWORD PTR [r14+0x20],rcx
    0x22a1bb6: pop    rbx
    0x22a1bb7: pop    r14
    0x22a1bb9: pop    r15
    0x22a1bbb: ret
    */
    throw "TODO: reconstruct 0x22a1b70";
}
// XP2 pending 0x22dc210
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness_XP1>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22dc210: push   r14
    0x22dc212: push   rbx
    0x22dc213: push   rax
    0x22dc214: mov    rbx,rdi
    0x22dc217: mov    r14d,esi
    0x22dc21a: mov    rsi,r14
    0x22dc21d: call   1e90bb0 <std::__1::vector<GameCore::Definition::Happiness_XP1*, std::__1::allocator<GameCore::Definition::Happiness_XP1*> >::reserve(unsigned long)@plt>
    0x22dc222: add    rbx,0x18
    0x22dc226: mov    rdi,rbx
    0x22dc229: mov    rsi,r14
    0x22dc22c: add    rsp,0x8
    0x22dc230: pop    rbx
    0x22dc231: pop    r14
    0x22dc233: jmp    1e90bb0 <std::__1::vector<GameCore::Definition::Happiness_XP1*, std::__1::allocator<GameCore::Definition::Happiness_XP1*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22dc210";
}
// XP2 pending 0x22dc260
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness_XP1>::push_back(GameCore::Definition::Happiness_XP1 * value) {
    /* XP2 assembly
    0x22dc260: push   r14
    0x22dc262: push   rbx
    0x22dc263: push   rax
    0x22dc264: mov    rbx,rdi
    0x22dc267: mov    QWORD PTR [rsp],rsi
    0x22dc26b: test   rsi,rsi
    0x22dc26e: je     22dc2b8
    0x22dc270: mov    rax,QWORD PTR [rbx+0x8]
    0x22dc274: cmp    rax,QWORD PTR [rbx+0x10]
    0x22dc278: jae    22dc288
    0x22dc27a: mov    rcx,QWORD PTR [rsp]
    0x22dc27e: mov    QWORD PTR [rax],rcx
    0x22dc281: add    QWORD PTR [rbx+0x8],0x8
    0x22dc286: jmp    22dc293
    0x22dc288: mov    rsi,rsp
    0x22dc28b: mov    rdi,rbx
    0x22dc28e: call   1e79160 <void std::__1::vector<GameCore::Definition::Happiness_XP1*, std::__1::allocator<GameCore::Definition::Happiness_XP1*> >::__emplace_back_slow_path<GameCore::Definition::Happiness_XP1*&>(GameCore::Definition::Happiness_XP1*&)@plt>
    0x22dc293: mov    rdi,QWORD PTR [rbx+0x18]
    0x22dc297: mov    rsi,QWORD PTR [rbx+0x20]
    0x22dc29b: lea    rbx,[rbx+0x18]
    0x22dc29f: mov    r14,rsp
    0x22dc2a2: mov    rdx,r14
    0x22dc2a5: call   1f85090 <std::__1::__wrap_iter<GameCore::Definition::Happiness_XP1**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Happiness_XP1**>, GameCore::Definition::Happiness_XP1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness_XP1>::push_back(GameCore::Definition::Happiness_XP1*)::{lambda(GameCore::Definition::Happiness_XP1 const*, GameCore::Definition::Happiness_XP1 const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Happiness_XP1**>, std::__1::__wrap_iter<GameCore::Definition::Happiness_XP1**>, GameCore::Definition::Happiness_XP1* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness_XP1>::push_back(GameCore::Definition::Happiness_XP1*)::{lambda(GameCore::Definition::Happiness_XP1 const*, GameCore::Definition::Happiness_XP1 const*)#1})@plt>
    0x22dc2aa: mov    rdi,rbx
    0x22dc2ad: mov    rsi,rax
    0x22dc2b0: mov    rdx,r14
    0x22dc2b3: call   1fad9a0 <std::__1::__wrap_iter<GameCore::Definition::Happiness_XP1**> std::__1::vector<GameCore::Definition::Happiness_XP1*, std::__1::allocator<GameCore::Definition::Happiness_XP1*> >::emplace<GameCore::Definition::Happiness_XP1*&>(std::__1::__wrap_iter<GameCore::Definition::Happiness_XP1* const*>, GameCore::Definition::Happiness_XP1*&)@plt>
    0x22dc2b8: add    rsp,0x8
    0x22dc2bc: pop    rbx
    0x22dc2bd: pop    r14
    0x22dc2bf: ret
    */
    throw "TODO: reconstruct 0x22dc260";
}
// XP2 pending 0x231c980
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness_XP1>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness_XP1>::begin() {
    /* XP2 assembly
    0x231c980: mov    rax,QWORD PTR [rdi]
    0x231c983: ret
    */
    throw "TODO: reconstruct 0x231c980";
}
// XP2 pending 0x231c990
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness_XP1>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness_XP1>::end() {
    /* XP2 assembly
    0x231c990: mov    rax,QWORD PTR [rdi+0x8]
    0x231c994: ret
    */
    throw "TODO: reconstruct 0x231c990";
}
// XP2 pending 0x22dc250
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness_XP1>::size() const {
    /* XP2 assembly
    0x22dc250: mov    rax,QWORD PTR [rdi+0x8]
    0x22dc254: sub    rax,QWORD PTR [rdi]
    0x22dc257: shr    rax,0x3
    0x22dc25b: ret
    */
    throw "TODO: reconstruct 0x22dc250";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>
// XP2 pending 0x2246d30
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246d30: xorps  xmm0,xmm0
    0x2246d33: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246d37: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2246d3b: movups XMMWORD PTR [rdi],xmm0
    0x2246d3e: ret
    */
    throw "TODO: reconstruct 0x2246d30";
}
// XP2 pending 0x2248db0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2248db0: push   rbx
    0x2248db1: mov    rbx,rdi
    0x2248db4: call   1f95f30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::clear()@plt>
    0x2248db9: lea    rdi,[rbx+0x18]
    0x2248dbd: call   1e75d20 <std::__1::__vector_base<GameCore::Definition::HeroClass*, std::__1::allocator<GameCore::Definition::HeroClass*> >::~__vector_base()@plt>
    0x2248dc2: mov    rdi,rbx
    0x2248dc5: pop    rbx
    0x2248dc6: jmp    1e75d20 <std::__1::__vector_base<GameCore::Definition::HeroClass*, std::__1::allocator<GameCore::Definition::HeroClass*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248db0";
}
// XP2 pending 0x22a1be0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::clear() {
    /* XP2 assembly
    0x22a1be0: push   r15
    0x22a1be2: push   r14
    0x22a1be4: push   rbx
    0x22a1be5: mov    r14,rdi
    0x22a1be8: mov    rbx,QWORD PTR [r14]
    0x22a1beb: mov    r15,QWORD PTR [r14+0x8]
    0x22a1bef: cmp    rbx,r15
    0x22a1bf2: je     22a1c17
    0x22a1bf4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a1c00: mov    rdi,QWORD PTR [rbx]
    0x22a1c03: test   rdi,rdi
    0x22a1c06: je     22a1c0e
    0x22a1c08: mov    rax,QWORD PTR [rdi]
    0x22a1c0b: call   QWORD PTR [rax+0x8]
    0x22a1c0e: add    rbx,0x8
    0x22a1c12: cmp    r15,rbx
    0x22a1c15: jne    22a1c00
    0x22a1c17: mov    rax,QWORD PTR [r14]
    0x22a1c1a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a1c1e: mov    QWORD PTR [r14+0x8],rax
    0x22a1c22: mov    QWORD PTR [r14+0x20],rcx
    0x22a1c26: pop    rbx
    0x22a1c27: pop    r14
    0x22a1c29: pop    r15
    0x22a1c2b: ret
    */
    throw "TODO: reconstruct 0x22a1be0";
}
// XP2 pending 0x22dca40
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22dca40: push   r14
    0x22dca42: push   rbx
    0x22dca43: push   rax
    0x22dca44: mov    rbx,rdi
    0x22dca47: mov    r14d,esi
    0x22dca4a: mov    rsi,r14
    0x22dca4d: call   1eec880 <std::__1::vector<GameCore::Definition::HeroClass*, std::__1::allocator<GameCore::Definition::HeroClass*> >::reserve(unsigned long)@plt>
    0x22dca52: add    rbx,0x18
    0x22dca56: mov    rdi,rbx
    0x22dca59: mov    rsi,r14
    0x22dca5c: add    rsp,0x8
    0x22dca60: pop    rbx
    0x22dca61: pop    r14
    0x22dca63: jmp    1eec880 <std::__1::vector<GameCore::Definition::HeroClass*, std::__1::allocator<GameCore::Definition::HeroClass*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22dca40";
}
// XP2 pending 0x22dca90
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::push_back(GameCore::Definition::HeroClass * value) {
    /* XP2 assembly
    0x22dca90: push   r14
    0x22dca92: push   rbx
    0x22dca93: push   rax
    0x22dca94: mov    rbx,rdi
    0x22dca97: mov    QWORD PTR [rsp],rsi
    0x22dca9b: test   rsi,rsi
    0x22dca9e: je     22dcae8
    0x22dcaa0: mov    rax,QWORD PTR [rbx+0x8]
    0x22dcaa4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22dcaa8: jae    22dcab8
    0x22dcaaa: mov    rcx,QWORD PTR [rsp]
    0x22dcaae: mov    QWORD PTR [rax],rcx
    0x22dcab1: add    QWORD PTR [rbx+0x8],0x8
    0x22dcab6: jmp    22dcac3
    0x22dcab8: mov    rsi,rsp
    0x22dcabb: mov    rdi,rbx
    0x22dcabe: call   1e398d0 <void std::__1::vector<GameCore::Definition::HeroClass*, std::__1::allocator<GameCore::Definition::HeroClass*> >::__emplace_back_slow_path<GameCore::Definition::HeroClass*&>(GameCore::Definition::HeroClass*&)@plt>
    0x22dcac3: mov    rdi,QWORD PTR [rbx+0x18]
    0x22dcac7: mov    rsi,QWORD PTR [rbx+0x20]
    0x22dcacb: lea    rbx,[rbx+0x18]
    0x22dcacf: mov    r14,rsp
    0x22dcad2: mov    rdx,r14
    0x22dcad5: call   1fa5e20 <std::__1::__wrap_iter<GameCore::Definition::HeroClass**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::HeroClass**>, GameCore::Definition::HeroClass*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::push_back(GameCore::Definition::HeroClass*)::{lambda(GameCore::Definition::HeroClass const*, GameCore::Definition::HeroClass const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::HeroClass**>, std::__1::__wrap_iter<GameCore::Definition::HeroClass**>, GameCore::Definition::HeroClass* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::push_back(GameCore::Definition::HeroClass*)::{lambda(GameCore::Definition::HeroClass const*, GameCore::Definition::HeroClass const*)#1})@plt>
    0x22dcada: mov    rdi,rbx
    0x22dcadd: mov    rsi,rax
    0x22dcae0: mov    rdx,r14
    0x22dcae3: call   1dff070 <std::__1::__wrap_iter<GameCore::Definition::HeroClass**> std::__1::vector<GameCore::Definition::HeroClass*, std::__1::allocator<GameCore::Definition::HeroClass*> >::emplace<GameCore::Definition::HeroClass*&>(std::__1::__wrap_iter<GameCore::Definition::HeroClass* const*>, GameCore::Definition::HeroClass*&)@plt>
    0x22dcae8: add    rsp,0x8
    0x22dcaec: pop    rbx
    0x22dcaed: pop    r14
    0x22dcaef: ret
    */
    throw "TODO: reconstruct 0x22dca90";
}
// XP2 pending 0x2296a50
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::begin() {
    /* XP2 assembly
    0x2296a50: mov    rax,QWORD PTR [rdi]
    0x2296a53: ret
    */
    throw "TODO: reconstruct 0x2296a50";
}
// XP2 pending 0x20e32c0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::begin() const {
    /* XP2 assembly
    0x20e32c0: mov    rax,QWORD PTR [rdi]
    0x20e32c3: ret
    */
    throw "TODO: reconstruct 0x20e32c0";
}
// XP2 pending 0x2296a60
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::end() {
    /* XP2 assembly
    0x2296a60: mov    rax,QWORD PTR [rdi+0x8]
    0x2296a64: ret
    */
    throw "TODO: reconstruct 0x2296a60";
}
// XP2 pending 0x20e32d0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::end() const {
    /* XP2 assembly
    0x20e32d0: mov    rax,QWORD PTR [rdi+0x8]
    0x20e32d4: ret
    */
    throw "TODO: reconstruct 0x20e32d0";
}
// XP2 pending 0x265a730
const GameCore::Definition::HeroClass * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::At(uint32_t index) const {
    /* XP2 assembly
    0x265a730: mov    eax,esi
    0x265a732: mov    rcx,QWORD PTR [rdi+0x8]
    0x265a736: sub    rcx,QWORD PTR [rdi]
    0x265a739: sar    rcx,0x3
    0x265a73d: cmp    rcx,rax
    0x265a740: jbe    265a74a
    0x265a742: mov    rcx,QWORD PTR [rdi]
    0x265a745: mov    rax,QWORD PTR [rcx+rax*8]
    0x265a749: ret
    0x265a74a: xor    eax,eax
    0x265a74c: ret
    */
    throw "TODO: reconstruct 0x265a730";
}
// XP2 pending 0x2296b10
const GameCore::Definition::HeroClass * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2296b10: push   rbp
    0x2296b11: push   r15
    0x2296b13: push   r14
    0x2296b15: push   rbx
    0x2296b16: push   rax
    0x2296b17: mov    r15d,esi
    0x2296b1a: mov    rbx,QWORD PTR [rdi]
    0x2296b1d: mov    rbp,QWORD PTR [rdi+0x8]
    0x2296b21: xor    r14d,r14d
    0x2296b24: cmp    rbx,rbp
    0x2296b27: je     2296b4b
    0x2296b29: nop    DWORD PTR [rax+0x0]
    0x2296b30: mov    rdi,QWORD PTR [rbx]
    0x2296b33: call   1e4b2b0 <GameCore::Definition::HeroClass::GetDatabaseRowId() const@plt>
    0x2296b38: cmp    eax,r15d
    0x2296b3b: je     2296b48
    0x2296b3d: add    rbx,0x8
    0x2296b41: cmp    rbp,rbx
    0x2296b44: jne    2296b30
    0x2296b46: jmp    2296b4b
    0x2296b48: mov    r14,QWORD PTR [rbx]
    0x2296b4b: mov    rax,r14
    0x2296b4e: add    rsp,0x8
    0x2296b52: pop    rbx
    0x2296b53: pop    r14
    0x2296b55: pop    r15
    0x2296b57: pop    rbp
    0x2296b58: ret
    */
    throw "TODO: reconstruct 0x2296b10";
}
// XP2 pending 0x265b730
const GameCore::Definition::HeroClass * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::Find(uint32_t uiHashOrIndex) const {
    /* XP2 assembly
    0x265b730: push   r15
    0x265b732: push   r14
    0x265b734: push   rbx
    0x265b735: sub    rsp,0x10
    0x265b739: mov    r14,rdi
    0x265b73c: mov    DWORD PTR [rsp+0xc],esi
    0x265b740: mov    ebx,esi
    0x265b742: mov    rax,QWORD PTR [r14+0x8]
    0x265b746: sub    rax,QWORD PTR [r14]
    0x265b749: sar    rax,0x3
    0x265b74d: cmp    rax,rbx
    0x265b750: jbe    265b75b
    0x265b752: shl    rbx,0x3
    0x265b756: add    rbx,QWORD PTR [r14]
    0x265b759: jmp    265b78c
    0x265b75b: mov    rdi,QWORD PTR [r14+0x18]
    0x265b75f: mov    rsi,QWORD PTR [r14+0x20]
    0x265b763: lea    r15,[rsp+0xc]
    0x265b768: mov    rdx,r15
    0x265b76b: call   1e7eb00 <std::__1::__wrap_iter<GameCore::Definition::HeroClass* const*> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::HeroClass* const*>, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::Find(unsigned int) const::{lambda(GameCore::Definition::HeroClass const*, unsigned int)#1}>(std::__1::__wrap_iter<GameCore::Definition::HeroClass* const*>, std::__1::__wrap_iter<GameCore::Definition::HeroClass* const*>, unsigned int const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::Find(unsigned int) const::{lambda(GameCore::Definition::HeroClass const*, unsigned int)#1})@plt>
    0x265b770: mov    rbx,rax
    0x265b773: mov    rsi,QWORD PTR [r14+0x20]
    0x265b777: lea    rcx,[rsp+0x8]
    0x265b77c: mov    rdi,rbx
    0x265b77f: mov    rdx,r15
    0x265b782: call   1fa37f0 <std::__1::__wrap_iter<GameCore::Definition::HeroClass* const*> std::__1::__upper_bound<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::Find(unsigned int) const::{lambda(unsigned int, GameCore::Definition::HeroClass const*)#1}&, std::__1::__wrap_iter<GameCore::Definition::HeroClass* const*>, unsigned int>(std::__1::__wrap_iter<GameCore::Definition::HeroClass* const*>, std::__1::__wrap_iter<GameCore::Definition::HeroClass* const*>, unsigned int const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::Find(unsigned int) const::{lambda(unsigned int, GameCore::Definition::HeroClass const*)#1}&)@plt>
    0x265b787: cmp    rbx,rax
    0x265b78a: je     265b791
    0x265b78c: mov    rax,QWORD PTR [rbx]
    0x265b78f: jmp    265b793
    0x265b791: xor    eax,eax
    0x265b793: add    rsp,0x10
    0x265b797: pop    rbx
    0x265b798: pop    r14
    0x265b79a: pop    r15
    0x265b79c: ret
    */
    throw "TODO: reconstruct 0x265b730";
}
// XP2 pending 0x22dca80
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::size() const {
    /* XP2 assembly
    0x22dca80: mov    rax,QWORD PTR [rdi+0x8]
    0x22dca84: sub    rax,QWORD PTR [rdi]
    0x22dca87: shr    rax,0x3
    0x22dca8b: ret
    */
    throw "TODO: reconstruct 0x22dca80";
}
// XP2 pending 0x265a5c0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::GetCount() const {
    /* XP2 assembly
    0x265a5c0: jmp    1e4cb30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::size() const@plt>
    */
    throw "TODO: reconstruct 0x265a5c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>
// XP2 pending 0x2246d60
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246d60: xorps  xmm0,xmm0
    0x2246d63: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246d67: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2246d6b: movups XMMWORD PTR [rdi],xmm0
    0x2246d6e: ret
    */
    throw "TODO: reconstruct 0x2246d60";
}
// XP2 pending 0x2248d50
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2248d50: push   rbx
    0x2248d51: mov    rbx,rdi
    0x2248d54: call   1e18d20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::clear()@plt>
    0x2248d59: lea    rdi,[rbx+0x18]
    0x2248d5d: call   1e3a3e0 <std::__1::__vector_base<GameCore::Definition::Improvement*, std::__1::allocator<GameCore::Definition::Improvement*> >::~__vector_base()@plt>
    0x2248d62: mov    rdi,rbx
    0x2248d65: pop    rbx
    0x2248d66: jmp    1e3a3e0 <std::__1::__vector_base<GameCore::Definition::Improvement*, std::__1::allocator<GameCore::Definition::Improvement*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248d50";
}
// XP2 pending 0x22a1d30
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::clear() {
    /* XP2 assembly
    0x22a1d30: push   r15
    0x22a1d32: push   r14
    0x22a1d34: push   rbx
    0x22a1d35: mov    r14,rdi
    0x22a1d38: mov    rbx,QWORD PTR [r14]
    0x22a1d3b: mov    r15,QWORD PTR [r14+0x8]
    0x22a1d3f: cmp    rbx,r15
    0x22a1d42: je     22a1d67
    0x22a1d44: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a1d50: mov    rdi,QWORD PTR [rbx]
    0x22a1d53: test   rdi,rdi
    0x22a1d56: je     22a1d5e
    0x22a1d58: mov    rax,QWORD PTR [rdi]
    0x22a1d5b: call   QWORD PTR [rax+0x8]
    0x22a1d5e: add    rbx,0x8
    0x22a1d62: cmp    r15,rbx
    0x22a1d65: jne    22a1d50
    0x22a1d67: mov    rax,QWORD PTR [r14]
    0x22a1d6a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a1d6e: mov    QWORD PTR [r14+0x8],rax
    0x22a1d72: mov    QWORD PTR [r14+0x20],rcx
    0x22a1d76: pop    rbx
    0x22a1d77: pop    r14
    0x22a1d79: pop    r15
    0x22a1d7b: ret
    */
    throw "TODO: reconstruct 0x22a1d30";
}
// XP2 pending 0x22dd870
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22dd870: push   r14
    0x22dd872: push   rbx
    0x22dd873: push   rax
    0x22dd874: mov    rbx,rdi
    0x22dd877: mov    r14d,esi
    0x22dd87a: mov    rsi,r14
    0x22dd87d: call   1ec7550 <std::__1::vector<GameCore::Definition::Improvement*, std::__1::allocator<GameCore::Definition::Improvement*> >::reserve(unsigned long)@plt>
    0x22dd882: add    rbx,0x18
    0x22dd886: mov    rdi,rbx
    0x22dd889: mov    rsi,r14
    0x22dd88c: add    rsp,0x8
    0x22dd890: pop    rbx
    0x22dd891: pop    r14
    0x22dd893: jmp    1ec7550 <std::__1::vector<GameCore::Definition::Improvement*, std::__1::allocator<GameCore::Definition::Improvement*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22dd870";
}
// XP2 pending 0x22dd8b0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::push_back(GameCore::Definition::Improvement * value) {
    /* XP2 assembly
    0x22dd8b0: push   r14
    0x22dd8b2: push   rbx
    0x22dd8b3: push   rax
    0x22dd8b4: mov    rbx,rdi
    0x22dd8b7: mov    QWORD PTR [rsp],rsi
    0x22dd8bb: test   rsi,rsi
    0x22dd8be: je     22dd908
    0x22dd8c0: mov    rax,QWORD PTR [rbx+0x8]
    0x22dd8c4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22dd8c8: jae    22dd8d8
    0x22dd8ca: mov    rcx,QWORD PTR [rsp]
    0x22dd8ce: mov    QWORD PTR [rax],rcx
    0x22dd8d1: add    QWORD PTR [rbx+0x8],0x8
    0x22dd8d6: jmp    22dd8e3
    0x22dd8d8: mov    rsi,rsp
    0x22dd8db: mov    rdi,rbx
    0x22dd8de: call   1e34650 <void std::__1::vector<GameCore::Definition::Improvement*, std::__1::allocator<GameCore::Definition::Improvement*> >::__emplace_back_slow_path<GameCore::Definition::Improvement*&>(GameCore::Definition::Improvement*&)@plt>
    0x22dd8e3: mov    rdi,QWORD PTR [rbx+0x18]
    0x22dd8e7: mov    rsi,QWORD PTR [rbx+0x20]
    0x22dd8eb: lea    rbx,[rbx+0x18]
    0x22dd8ef: mov    r14,rsp
    0x22dd8f2: mov    rdx,r14
    0x22dd8f5: call   1e170d0 <std::__1::__wrap_iter<GameCore::Definition::Improvement**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Improvement**>, GameCore::Definition::Improvement*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::push_back(GameCore::Definition::Improvement*)::{lambda(GameCore::Definition::Improvement const*, GameCore::Definition::Improvement const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Improvement**>, std::__1::__wrap_iter<GameCore::Definition::Improvement**>, GameCore::Definition::Improvement* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::push_back(GameCore::Definition::Improvement*)::{lambda(GameCore::Definition::Improvement const*, GameCore::Definition::Improvement const*)#1})@plt>
    0x22dd8fa: mov    rdi,rbx
    0x22dd8fd: mov    rsi,rax
    0x22dd900: mov    rdx,r14
    0x22dd903: call   1e475e0 <std::__1::__wrap_iter<GameCore::Definition::Improvement**> std::__1::vector<GameCore::Definition::Improvement*, std::__1::allocator<GameCore::Definition::Improvement*> >::emplace<GameCore::Definition::Improvement*&>(std::__1::__wrap_iter<GameCore::Definition::Improvement* const*>, GameCore::Definition::Improvement*&)@plt>
    0x22dd908: add    rsp,0x8
    0x22dd90c: pop    rbx
    0x22dd90d: pop    r14
    0x22dd90f: ret
    */
    throw "TODO: reconstruct 0x22dd8b0";
}
// XP2 pending 0x2296c80
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::begin() {
    /* XP2 assembly
    0x2296c80: mov    rax,QWORD PTR [rdi]
    0x2296c83: ret
    */
    throw "TODO: reconstruct 0x2296c80";
}
// XP2 pending 0x1fe2600
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::begin() const {
    /* XP2 assembly
    0x1fe2600: mov    rax,QWORD PTR [rdi]
    0x1fe2603: ret
    */
    throw "TODO: reconstruct 0x1fe2600";
}
// XP2 pending 0x2296c90
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::end() {
    /* XP2 assembly
    0x2296c90: mov    rax,QWORD PTR [rdi+0x8]
    0x2296c94: ret
    */
    throw "TODO: reconstruct 0x2296c90";
}
// XP2 pending 0x1fe2610
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::end() const {
    /* XP2 assembly
    0x1fe2610: mov    rax,QWORD PTR [rdi+0x8]
    0x1fe2614: ret
    */
    throw "TODO: reconstruct 0x1fe2610";
}
// XP2 pending 0x2282010
const GameCore::Definition::Improvement * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2282010: push   rbp
    0x2282011: push   r15
    0x2282013: push   r14
    0x2282015: push   rbx
    0x2282016: push   rax
    0x2282017: mov    r15d,esi
    0x228201a: mov    rbx,QWORD PTR [rdi]
    0x228201d: mov    rbp,QWORD PTR [rdi+0x8]
    0x2282021: xor    r14d,r14d
    0x2282024: cmp    rbx,rbp
    0x2282027: je     228204b
    0x2282029: nop    DWORD PTR [rax+0x0]
    0x2282030: mov    rdi,QWORD PTR [rbx]
    0x2282033: call   1ec2af0 <GameCore::Definition::Improvement::GetDatabaseRowId() const@plt>
    0x2282038: cmp    eax,r15d
    0x228203b: je     2282048
    0x228203d: add    rbx,0x8
    0x2282041: cmp    rbp,rbx
    0x2282044: jne    2282030
    0x2282046: jmp    228204b
    0x2282048: mov    r14,QWORD PTR [rbx]
    0x228204b: mov    rax,r14
    0x228204e: add    rsp,0x8
    0x2282052: pop    rbx
    0x2282053: pop    r14
    0x2282055: pop    r15
    0x2282057: pop    rbp
    0x2282058: ret
    */
    throw "TODO: reconstruct 0x2282010";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_MODE>
// XP2 pending 0x2246da0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_MODE>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246da0: xorps  xmm0,xmm0
    0x2246da3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246da7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2246dab: movups XMMWORD PTR [rdi],xmm0
    0x2246dae: ret
    */
    throw "TODO: reconstruct 0x2246da0";
}
// XP2 pending 0x2248cd0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_MODE>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2248cd0: push   rbx
    0x2248cd1: mov    rbx,rdi
    0x2248cd4: call   1e1fff0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_MODE>::clear()@plt>
    0x2248cd9: lea    rdi,[rbx+0x18]
    0x2248cdd: call   1e16690 <std::__1::__vector_base<GameCore::Definition::Improvement_MODE*, std::__1::allocator<GameCore::Definition::Improvement_MODE*> >::~__vector_base()@plt>
    0x2248ce2: mov    rdi,rbx
    0x2248ce5: pop    rbx
    0x2248ce6: jmp    1e16690 <std::__1::__vector_base<GameCore::Definition::Improvement_MODE*, std::__1::allocator<GameCore::Definition::Improvement_MODE*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248cd0";
}
// XP2 pending 0x22a1ef0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_MODE>::clear() {
    /* XP2 assembly
    0x22a1ef0: push   r15
    0x22a1ef2: push   r14
    0x22a1ef4: push   rbx
    0x22a1ef5: mov    r14,rdi
    0x22a1ef8: mov    rbx,QWORD PTR [r14]
    0x22a1efb: mov    r15,QWORD PTR [r14+0x8]
    0x22a1eff: cmp    rbx,r15
    0x22a1f02: je     22a1f27
    0x22a1f04: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a1f10: mov    rdi,QWORD PTR [rbx]
    0x22a1f13: test   rdi,rdi
    0x22a1f16: je     22a1f1e
    0x22a1f18: mov    rax,QWORD PTR [rdi]
    0x22a1f1b: call   QWORD PTR [rax+0x8]
    0x22a1f1e: add    rbx,0x8
    0x22a1f22: cmp    r15,rbx
    0x22a1f25: jne    22a1f10
    0x22a1f27: mov    rax,QWORD PTR [r14]
    0x22a1f2a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a1f2e: mov    QWORD PTR [r14+0x8],rax
    0x22a1f32: mov    QWORD PTR [r14+0x20],rcx
    0x22a1f36: pop    rbx
    0x22a1f37: pop    r14
    0x22a1f39: pop    r15
    0x22a1f3b: ret
    */
    throw "TODO: reconstruct 0x22a1ef0";
}
// XP2 pending 0x22de980
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_MODE>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22de980: push   r14
    0x22de982: push   rbx
    0x22de983: push   rax
    0x22de984: mov    rbx,rdi
    0x22de987: mov    r14d,esi
    0x22de98a: mov    rsi,r14
    0x22de98d: call   1f83c80 <std::__1::vector<GameCore::Definition::Improvement_MODE*, std::__1::allocator<GameCore::Definition::Improvement_MODE*> >::reserve(unsigned long)@plt>
    0x22de992: add    rbx,0x18
    0x22de996: mov    rdi,rbx
    0x22de999: mov    rsi,r14
    0x22de99c: add    rsp,0x8
    0x22de9a0: pop    rbx
    0x22de9a1: pop    r14
    0x22de9a3: jmp    1f83c80 <std::__1::vector<GameCore::Definition::Improvement_MODE*, std::__1::allocator<GameCore::Definition::Improvement_MODE*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22de980";
}
// XP2 pending 0x22de9d0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_MODE>::push_back(GameCore::Definition::Improvement_MODE * value) {
    /* XP2 assembly
    0x22de9d0: push   r14
    0x22de9d2: push   rbx
    0x22de9d3: push   rax
    0x22de9d4: mov    rbx,rdi
    0x22de9d7: mov    QWORD PTR [rsp],rsi
    0x22de9db: test   rsi,rsi
    0x22de9de: je     22dea28
    0x22de9e0: mov    rax,QWORD PTR [rbx+0x8]
    0x22de9e4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22de9e8: jae    22de9f8
    0x22de9ea: mov    rcx,QWORD PTR [rsp]
    0x22de9ee: mov    QWORD PTR [rax],rcx
    0x22de9f1: add    QWORD PTR [rbx+0x8],0x8
    0x22de9f6: jmp    22dea03
    0x22de9f8: mov    rsi,rsp
    0x22de9fb: mov    rdi,rbx
    0x22de9fe: call   1f3e6e0 <void std::__1::vector<GameCore::Definition::Improvement_MODE*, std::__1::allocator<GameCore::Definition::Improvement_MODE*> >::__emplace_back_slow_path<GameCore::Definition::Improvement_MODE*&>(GameCore::Definition::Improvement_MODE*&)@plt>
    0x22dea03: mov    rdi,QWORD PTR [rbx+0x18]
    0x22dea07: mov    rsi,QWORD PTR [rbx+0x20]
    0x22dea0b: lea    rbx,[rbx+0x18]
    0x22dea0f: mov    r14,rsp
    0x22dea12: mov    rdx,r14
    0x22dea15: call   1ec6ab0 <std::__1::__wrap_iter<GameCore::Definition::Improvement_MODE**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Improvement_MODE**>, GameCore::Definition::Improvement_MODE*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_MODE>::push_back(GameCore::Definition::Improvement_MODE*)::{lambda(GameCore::Definition::Improvement_MODE const*, GameCore::Definition::Improvement_MODE const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Improvement_MODE**>, std::__1::__wrap_iter<GameCore::Definition::Improvement_MODE**>, GameCore::Definition::Improvement_MODE* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_MODE>::push_back(GameCore::Definition::Improvement_MODE*)::{lambda(GameCore::Definition::Improvement_MODE const*, GameCore::Definition::Improvement_MODE const*)#1})@plt>
    0x22dea1a: mov    rdi,rbx
    0x22dea1d: mov    rsi,rax
    0x22dea20: mov    rdx,r14
    0x22dea23: call   1ec7450 <std::__1::__wrap_iter<GameCore::Definition::Improvement_MODE**> std::__1::vector<GameCore::Definition::Improvement_MODE*, std::__1::allocator<GameCore::Definition::Improvement_MODE*> >::emplace<GameCore::Definition::Improvement_MODE*&>(std::__1::__wrap_iter<GameCore::Definition::Improvement_MODE* const*>, GameCore::Definition::Improvement_MODE*&)@plt>
    0x22dea28: add    rsp,0x8
    0x22dea2c: pop    rbx
    0x22dea2d: pop    r14
    0x22dea2f: ret
    */
    throw "TODO: reconstruct 0x22de9d0";
}
// XP2 pending 0x231ca90
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_MODE>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_MODE>::begin() {
    /* XP2 assembly
    0x231ca90: mov    rax,QWORD PTR [rdi]
    0x231ca93: ret
    */
    throw "TODO: reconstruct 0x231ca90";
}
// XP2 pending 0x231caa0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_MODE>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_MODE>::end() {
    /* XP2 assembly
    0x231caa0: mov    rax,QWORD PTR [rdi+0x8]
    0x231caa4: ret
    */
    throw "TODO: reconstruct 0x231caa0";
}
// XP2 pending 0x22de9c0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_MODE>::size() const {
    /* XP2 assembly
    0x22de9c0: mov    rax,QWORD PTR [rdi+0x8]
    0x22de9c4: sub    rax,QWORD PTR [rdi]
    0x22de9c7: shr    rax,0x3
    0x22de9cb: ret
    */
    throw "TODO: reconstruct 0x22de9c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism>
// XP2 pending 0x2246db0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246db0: xorps  xmm0,xmm0
    0x2246db3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246db7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2246dbb: movups XMMWORD PTR [rdi],xmm0
    0x2246dbe: ret
    */
    throw "TODO: reconstruct 0x2246db0";
}
// XP2 pending 0x2248cb0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2248cb0: push   rbx
    0x2248cb1: mov    rbx,rdi
    0x2248cb4: call   1f38bb0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism>::clear()@plt>
    0x2248cb9: lea    rdi,[rbx+0x18]
    0x2248cbd: call   1e56110 <std::__1::__vector_base<GameCore::Definition::Improvement_Tourism*, std::__1::allocator<GameCore::Definition::Improvement_Tourism*> >::~__vector_base()@plt>
    0x2248cc2: mov    rdi,rbx
    0x2248cc5: pop    rbx
    0x2248cc6: jmp    1e56110 <std::__1::__vector_base<GameCore::Definition::Improvement_Tourism*, std::__1::allocator<GameCore::Definition::Improvement_Tourism*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248cb0";
}
// XP2 pending 0x22a1f60
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism>::clear() {
    /* XP2 assembly
    0x22a1f60: push   r15
    0x22a1f62: push   r14
    0x22a1f64: push   rbx
    0x22a1f65: mov    r14,rdi
    0x22a1f68: mov    rbx,QWORD PTR [r14]
    0x22a1f6b: mov    r15,QWORD PTR [r14+0x8]
    0x22a1f6f: cmp    rbx,r15
    0x22a1f72: je     22a1f97
    0x22a1f74: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a1f80: mov    rdi,QWORD PTR [rbx]
    0x22a1f83: test   rdi,rdi
    0x22a1f86: je     22a1f8e
    0x22a1f88: mov    rax,QWORD PTR [rdi]
    0x22a1f8b: call   QWORD PTR [rax+0x8]
    0x22a1f8e: add    rbx,0x8
    0x22a1f92: cmp    r15,rbx
    0x22a1f95: jne    22a1f80
    0x22a1f97: mov    rax,QWORD PTR [r14]
    0x22a1f9a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a1f9e: mov    QWORD PTR [r14+0x8],rax
    0x22a1fa2: mov    QWORD PTR [r14+0x20],rcx
    0x22a1fa6: pop    rbx
    0x22a1fa7: pop    r14
    0x22a1fa9: pop    r15
    0x22a1fab: ret
    */
    throw "TODO: reconstruct 0x22a1f60";
}
// XP2 pending 0x22df1b0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22df1b0: push   r14
    0x22df1b2: push   rbx
    0x22df1b3: push   rax
    0x22df1b4: mov    rbx,rdi
    0x22df1b7: mov    r14d,esi
    0x22df1ba: mov    rsi,r14
    0x22df1bd: call   1e34130 <std::__1::vector<GameCore::Definition::Improvement_Tourism*, std::__1::allocator<GameCore::Definition::Improvement_Tourism*> >::reserve(unsigned long)@plt>
    0x22df1c2: add    rbx,0x18
    0x22df1c6: mov    rdi,rbx
    0x22df1c9: mov    rsi,r14
    0x22df1cc: add    rsp,0x8
    0x22df1d0: pop    rbx
    0x22df1d1: pop    r14
    0x22df1d3: jmp    1e34130 <std::__1::vector<GameCore::Definition::Improvement_Tourism*, std::__1::allocator<GameCore::Definition::Improvement_Tourism*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22df1b0";
}
// XP2 pending 0x22df200
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism>::push_back(GameCore::Definition::Improvement_Tourism * value) {
    /* XP2 assembly
    0x22df200: push   r14
    0x22df202: push   rbx
    0x22df203: push   rax
    0x22df204: mov    rbx,rdi
    0x22df207: mov    QWORD PTR [rsp],rsi
    0x22df20b: test   rsi,rsi
    0x22df20e: je     22df258
    0x22df210: mov    rax,QWORD PTR [rbx+0x8]
    0x22df214: cmp    rax,QWORD PTR [rbx+0x10]
    0x22df218: jae    22df228
    0x22df21a: mov    rcx,QWORD PTR [rsp]
    0x22df21e: mov    QWORD PTR [rax],rcx
    0x22df221: add    QWORD PTR [rbx+0x8],0x8
    0x22df226: jmp    22df233
    0x22df228: mov    rsi,rsp
    0x22df22b: mov    rdi,rbx
    0x22df22e: call   1f331c0 <void std::__1::vector<GameCore::Definition::Improvement_Tourism*, std::__1::allocator<GameCore::Definition::Improvement_Tourism*> >::__emplace_back_slow_path<GameCore::Definition::Improvement_Tourism*&>(GameCore::Definition::Improvement_Tourism*&)@plt>
    0x22df233: mov    rdi,QWORD PTR [rbx+0x18]
    0x22df237: mov    rsi,QWORD PTR [rbx+0x20]
    0x22df23b: lea    rbx,[rbx+0x18]
    0x22df23f: mov    r14,rsp
    0x22df242: mov    rdx,r14
    0x22df245: call   1f210a0 <std::__1::__wrap_iter<GameCore::Definition::Improvement_Tourism**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Improvement_Tourism**>, GameCore::Definition::Improvement_Tourism*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism>::push_back(GameCore::Definition::Improvement_Tourism*)::{lambda(GameCore::Definition::Improvement_Tourism const*, GameCore::Definition::Improvement_Tourism const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Improvement_Tourism**>, std::__1::__wrap_iter<GameCore::Definition::Improvement_Tourism**>, GameCore::Definition::Improvement_Tourism* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism>::push_back(GameCore::Definition::Improvement_Tourism*)::{lambda(GameCore::Definition::Improvement_Tourism const*, GameCore::Definition::Improvement_Tourism const*)#1})@plt>
    0x22df24a: mov    rdi,rbx
    0x22df24d: mov    rsi,rax
    0x22df250: mov    rdx,r14
    0x22df253: call   1efb900 <std::__1::__wrap_iter<GameCore::Definition::Improvement_Tourism**> std::__1::vector<GameCore::Definition::Improvement_Tourism*, std::__1::allocator<GameCore::Definition::Improvement_Tourism*> >::emplace<GameCore::Definition::Improvement_Tourism*&>(std::__1::__wrap_iter<GameCore::Definition::Improvement_Tourism* const*>, GameCore::Definition::Improvement_Tourism*&)@plt>
    0x22df258: add    rsp,0x8
    0x22df25c: pop    rbx
    0x22df25d: pop    r14
    0x22df25f: ret
    */
    throw "TODO: reconstruct 0x22df200";
}
// XP2 pending 0x2298ba0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism>::begin() {
    /* XP2 assembly
    0x2298ba0: mov    rax,QWORD PTR [rdi]
    0x2298ba3: ret
    */
    throw "TODO: reconstruct 0x2298ba0";
}
// XP2 pending 0x2298bb0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism>::end() {
    /* XP2 assembly
    0x2298bb0: mov    rax,QWORD PTR [rdi+0x8]
    0x2298bb4: ret
    */
    throw "TODO: reconstruct 0x2298bb0";
}
// XP2 pending 0x22887d0
const GameCore::Definition::Improvement_Tourism * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x22887d0: push   rbp
    0x22887d1: push   r15
    0x22887d3: push   r14
    0x22887d5: push   rbx
    0x22887d6: push   rax
    0x22887d7: mov    r15d,esi
    0x22887da: mov    rbx,QWORD PTR [rdi]
    0x22887dd: mov    rbp,QWORD PTR [rdi+0x8]
    0x22887e1: xor    r14d,r14d
    0x22887e4: cmp    rbx,rbp
    0x22887e7: je     228880b
    0x22887e9: nop    DWORD PTR [rax+0x0]
    0x22887f0: mov    rdi,QWORD PTR [rbx]
    0x22887f3: call   1faac40 <GameCore::Definition::Improvement_Tourism::GetDatabaseRowId() const@plt>
    0x22887f8: cmp    eax,r15d
    0x22887fb: je     2288808
    0x22887fd: add    rbx,0x8
    0x2288801: cmp    rbp,rbx
    0x2288804: jne    22887f0
    0x2288806: jmp    228880b
    0x2288808: mov    r14,QWORD PTR [rbx]
    0x228880b: mov    rax,r14
    0x228880e: add    rsp,0x8
    0x2288812: pop    rbx
    0x2288813: pop    r14
    0x2288815: pop    r15
    0x2288817: pop    rbp
    0x2288818: ret
    */
    throw "TODO: reconstruct 0x22887d0";
}
// XP2 pending 0x22df1f0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism>::size() const {
    /* XP2 assembly
    0x22df1f0: mov    rax,QWORD PTR [rdi+0x8]
    0x22df1f4: sub    rax,QWORD PTR [rdi]
    0x22df1f7: shr    rax,0x3
    0x22df1fb: ret
    */
    throw "TODO: reconstruct 0x22df1f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2>
// XP2 pending 0x2246e20
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246e20: xorps  xmm0,xmm0
    0x2246e23: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246e27: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2246e2b: movups XMMWORD PTR [rdi],xmm0
    0x2246e2e: ret
    */
    throw "TODO: reconstruct 0x2246e20";
}
// XP2 pending 0x2248bd0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2248bd0: push   rbx
    0x2248bd1: mov    rbx,rdi
    0x2248bd4: call   1f950b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2>::clear()@plt>
    0x2248bd9: lea    rdi,[rbx+0x18]
    0x2248bdd: call   1f717b0 <std::__1::__vector_base<GameCore::Definition::Improvement_XP2*, std::__1::allocator<GameCore::Definition::Improvement_XP2*> >::~__vector_base()@plt>
    0x2248be2: mov    rdi,rbx
    0x2248be5: pop    rbx
    0x2248be6: jmp    1f717b0 <std::__1::__vector_base<GameCore::Definition::Improvement_XP2*, std::__1::allocator<GameCore::Definition::Improvement_XP2*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248bd0";
}
// XP2 pending 0x22a2270
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2>::clear() {
    /* XP2 assembly
    0x22a2270: push   r15
    0x22a2272: push   r14
    0x22a2274: push   rbx
    0x22a2275: mov    r14,rdi
    0x22a2278: mov    rbx,QWORD PTR [r14]
    0x22a227b: mov    r15,QWORD PTR [r14+0x8]
    0x22a227f: cmp    rbx,r15
    0x22a2282: je     22a22a7
    0x22a2284: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a2290: mov    rdi,QWORD PTR [rbx]
    0x22a2293: test   rdi,rdi
    0x22a2296: je     22a229e
    0x22a2298: mov    rax,QWORD PTR [rdi]
    0x22a229b: call   QWORD PTR [rax+0x8]
    0x22a229e: add    rbx,0x8
    0x22a22a2: cmp    r15,rbx
    0x22a22a5: jne    22a2290
    0x22a22a7: mov    rax,QWORD PTR [r14]
    0x22a22aa: mov    rcx,QWORD PTR [r14+0x18]
    0x22a22ae: mov    QWORD PTR [r14+0x8],rax
    0x22a22b2: mov    QWORD PTR [r14+0x20],rcx
    0x22a22b6: pop    rbx
    0x22a22b7: pop    r14
    0x22a22b9: pop    r15
    0x22a22bb: ret
    */
    throw "TODO: reconstruct 0x22a2270";
}
// XP2 pending 0x22e0be0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22e0be0: push   r14
    0x22e0be2: push   rbx
    0x22e0be3: push   rax
    0x22e0be4: mov    rbx,rdi
    0x22e0be7: mov    r14d,esi
    0x22e0bea: mov    rsi,r14
    0x22e0bed: call   1f2ffd0 <std::__1::vector<GameCore::Definition::Improvement_XP2*, std::__1::allocator<GameCore::Definition::Improvement_XP2*> >::reserve(unsigned long)@plt>
    0x22e0bf2: add    rbx,0x18
    0x22e0bf6: mov    rdi,rbx
    0x22e0bf9: mov    rsi,r14
    0x22e0bfc: add    rsp,0x8
    0x22e0c00: pop    rbx
    0x22e0c01: pop    r14
    0x22e0c03: jmp    1f2ffd0 <std::__1::vector<GameCore::Definition::Improvement_XP2*, std::__1::allocator<GameCore::Definition::Improvement_XP2*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22e0be0";
}
// XP2 pending 0x22e0c30
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2>::push_back(GameCore::Definition::Improvement_XP2 * value) {
    /* XP2 assembly
    0x22e0c30: push   r14
    0x22e0c32: push   rbx
    0x22e0c33: push   rax
    0x22e0c34: mov    rbx,rdi
    0x22e0c37: mov    QWORD PTR [rsp],rsi
    0x22e0c3b: test   rsi,rsi
    0x22e0c3e: je     22e0c88
    0x22e0c40: mov    rax,QWORD PTR [rbx+0x8]
    0x22e0c44: cmp    rax,QWORD PTR [rbx+0x10]
    0x22e0c48: jae    22e0c58
    0x22e0c4a: mov    rcx,QWORD PTR [rsp]
    0x22e0c4e: mov    QWORD PTR [rax],rcx
    0x22e0c51: add    QWORD PTR [rbx+0x8],0x8
    0x22e0c56: jmp    22e0c63
    0x22e0c58: mov    rsi,rsp
    0x22e0c5b: mov    rdi,rbx
    0x22e0c5e: call   1f818b0 <void std::__1::vector<GameCore::Definition::Improvement_XP2*, std::__1::allocator<GameCore::Definition::Improvement_XP2*> >::__emplace_back_slow_path<GameCore::Definition::Improvement_XP2*&>(GameCore::Definition::Improvement_XP2*&)@plt>
    0x22e0c63: mov    rdi,QWORD PTR [rbx+0x18]
    0x22e0c67: mov    rsi,QWORD PTR [rbx+0x20]
    0x22e0c6b: lea    rbx,[rbx+0x18]
    0x22e0c6f: mov    r14,rsp
    0x22e0c72: mov    rdx,r14
    0x22e0c75: call   1eac7f0 <std::__1::__wrap_iter<GameCore::Definition::Improvement_XP2**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Improvement_XP2**>, GameCore::Definition::Improvement_XP2*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2>::push_back(GameCore::Definition::Improvement_XP2*)::{lambda(GameCore::Definition::Improvement_XP2 const*, GameCore::Definition::Improvement_XP2 const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Improvement_XP2**>, std::__1::__wrap_iter<GameCore::Definition::Improvement_XP2**>, GameCore::Definition::Improvement_XP2* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2>::push_back(GameCore::Definition::Improvement_XP2*)::{lambda(GameCore::Definition::Improvement_XP2 const*, GameCore::Definition::Improvement_XP2 const*)#1})@plt>
    0x22e0c7a: mov    rdi,rbx
    0x22e0c7d: mov    rsi,rax
    0x22e0c80: mov    rdx,r14
    0x22e0c83: call   1f9b370 <std::__1::__wrap_iter<GameCore::Definition::Improvement_XP2**> std::__1::vector<GameCore::Definition::Improvement_XP2*, std::__1::allocator<GameCore::Definition::Improvement_XP2*> >::emplace<GameCore::Definition::Improvement_XP2*&>(std::__1::__wrap_iter<GameCore::Definition::Improvement_XP2* const*>, GameCore::Definition::Improvement_XP2*&)@plt>
    0x22e0c88: add    rsp,0x8
    0x22e0c8c: pop    rbx
    0x22e0c8d: pop    r14
    0x22e0c8f: ret
    */
    throw "TODO: reconstruct 0x22e0c30";
}
// XP2 pending 0x231cb90
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2>::begin() {
    /* XP2 assembly
    0x231cb90: mov    rax,QWORD PTR [rdi]
    0x231cb93: ret
    */
    throw "TODO: reconstruct 0x231cb90";
}
// XP2 pending 0x288c620
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2>::begin() const {
    /* XP2 assembly
    0x288c620: mov    rax,QWORD PTR [rdi]
    0x288c623: ret
    */
    throw "TODO: reconstruct 0x288c620";
}
// XP2 pending 0x231cba0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2>::end() {
    /* XP2 assembly
    0x231cba0: mov    rax,QWORD PTR [rdi+0x8]
    0x231cba4: ret
    */
    throw "TODO: reconstruct 0x231cba0";
}
// XP2 pending 0x288c630
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2>::end() const {
    /* XP2 assembly
    0x288c630: mov    rax,QWORD PTR [rdi+0x8]
    0x288c634: ret
    */
    throw "TODO: reconstruct 0x288c630";
}
// XP2 pending 0x22e0c20
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2>::size() const {
    /* XP2 assembly
    0x22e0c20: mov    rax,QWORD PTR [rdi+0x8]
    0x22e0c24: sub    rax,QWORD PTR [rdi]
    0x22e0c27: shr    rax,0x3
    0x22e0c2b: ret
    */
    throw "TODO: reconstruct 0x22e0c20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory>
// XP2 pending 0x2246e40
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246e40: xorps  xmm0,xmm0
    0x2246e43: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246e47: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2246e4b: movups XMMWORD PTR [rdi],xmm0
    0x2246e4e: ret
    */
    throw "TODO: reconstruct 0x2246e40";
}
// XP2 pending 0x2248b90
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2248b90: push   rbx
    0x2248b91: mov    rbx,rdi
    0x2248b94: call   1e29ae0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory>::clear()@plt>
    0x2248b99: lea    rdi,[rbx+0x18]
    0x2248b9d: call   1fa82b0 <std::__1::__vector_base<GameCore::Definition::Improvement_YieldsOutsideTerritory*, std::__1::allocator<GameCore::Definition::Improvement_YieldsOutsideTerritory*> >::~__vector_base()@plt>
    0x2248ba2: mov    rdi,rbx
    0x2248ba5: pop    rbx
    0x2248ba6: jmp    1fa82b0 <std::__1::__vector_base<GameCore::Definition::Improvement_YieldsOutsideTerritory*, std::__1::allocator<GameCore::Definition::Improvement_YieldsOutsideTerritory*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248b90";
}
// XP2 pending 0x22a2350
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory>::clear() {
    /* XP2 assembly
    0x22a2350: push   r15
    0x22a2352: push   r14
    0x22a2354: push   rbx
    0x22a2355: mov    r14,rdi
    0x22a2358: mov    rbx,QWORD PTR [r14]
    0x22a235b: mov    r15,QWORD PTR [r14+0x8]
    0x22a235f: cmp    rbx,r15
    0x22a2362: je     22a2387
    0x22a2364: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a2370: mov    rdi,QWORD PTR [rbx]
    0x22a2373: test   rdi,rdi
    0x22a2376: je     22a237e
    0x22a2378: mov    rax,QWORD PTR [rdi]
    0x22a237b: call   QWORD PTR [rax+0x8]
    0x22a237e: add    rbx,0x8
    0x22a2382: cmp    r15,rbx
    0x22a2385: jne    22a2370
    0x22a2387: mov    rax,QWORD PTR [r14]
    0x22a238a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a238e: mov    QWORD PTR [r14+0x8],rax
    0x22a2392: mov    QWORD PTR [r14+0x20],rcx
    0x22a2396: pop    rbx
    0x22a2397: pop    r14
    0x22a2399: pop    r15
    0x22a239b: ret
    */
    throw "TODO: reconstruct 0x22a2350";
}
// XP2 pending 0x22e1710
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22e1710: push   r14
    0x22e1712: push   rbx
    0x22e1713: push   rax
    0x22e1714: mov    rbx,rdi
    0x22e1717: mov    r14d,esi
    0x22e171a: mov    rsi,r14
    0x22e171d: call   1e28800 <std::__1::vector<GameCore::Definition::Improvement_YieldsOutsideTerritory*, std::__1::allocator<GameCore::Definition::Improvement_YieldsOutsideTerritory*> >::reserve(unsigned long)@plt>
    0x22e1722: add    rbx,0x18
    0x22e1726: mov    rdi,rbx
    0x22e1729: mov    rsi,r14
    0x22e172c: add    rsp,0x8
    0x22e1730: pop    rbx
    0x22e1731: pop    r14
    0x22e1733: jmp    1e28800 <std::__1::vector<GameCore::Definition::Improvement_YieldsOutsideTerritory*, std::__1::allocator<GameCore::Definition::Improvement_YieldsOutsideTerritory*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22e1710";
}
// XP2 pending 0x22e1760
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory>::push_back(GameCore::Definition::Improvement_YieldsOutsideTerritory * value) {
    /* XP2 assembly
    0x22e1760: push   r14
    0x22e1762: push   rbx
    0x22e1763: push   rax
    0x22e1764: mov    rbx,rdi
    0x22e1767: mov    QWORD PTR [rsp],rsi
    0x22e176b: test   rsi,rsi
    0x22e176e: je     22e17b8
    0x22e1770: mov    rax,QWORD PTR [rbx+0x8]
    0x22e1774: cmp    rax,QWORD PTR [rbx+0x10]
    0x22e1778: jae    22e1788
    0x22e177a: mov    rcx,QWORD PTR [rsp]
    0x22e177e: mov    QWORD PTR [rax],rcx
    0x22e1781: add    QWORD PTR [rbx+0x8],0x8
    0x22e1786: jmp    22e1793
    0x22e1788: mov    rsi,rsp
    0x22e178b: mov    rdi,rbx
    0x22e178e: call   1e90060 <void std::__1::vector<GameCore::Definition::Improvement_YieldsOutsideTerritory*, std::__1::allocator<GameCore::Definition::Improvement_YieldsOutsideTerritory*> >::__emplace_back_slow_path<GameCore::Definition::Improvement_YieldsOutsideTerritory*&>(GameCore::Definition::Improvement_YieldsOutsideTerritory*&)@plt>
    0x22e1793: mov    rdi,QWORD PTR [rbx+0x18]
    0x22e1797: mov    rsi,QWORD PTR [rbx+0x20]
    0x22e179b: lea    rbx,[rbx+0x18]
    0x22e179f: mov    r14,rsp
    0x22e17a2: mov    rdx,r14
    0x22e17a5: call   1efd3a0 <std::__1::__wrap_iter<GameCore::Definition::Improvement_YieldsOutsideTerritory**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Improvement_YieldsOutsideTerritory**>, GameCore::Definition::Improvement_YieldsOutsideTerritory*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory>::push_back(GameCore::Definition::Improvement_YieldsOutsideTerritory*)::{lambda(GameCore::Definition::Improvement_YieldsOutsideTerritory const*, GameCore::Definition::Improvement_YieldsOutsideTerritory const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Improvement_YieldsOutsideTerritory**>, std::__1::__wrap_iter<GameCore::Definition::Improvement_YieldsOutsideTerritory**>, GameCore::Definition::Improvement_YieldsOutsideTerritory* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory>::push_back(GameCore::Definition::Improvement_YieldsOutsideTerritory*)::{lambda(GameCore::Definition::Improvement_YieldsOutsideTerritory const*, GameCore::Definition::Improvement_YieldsOutsideTerritory const*)#1})@plt>
    0x22e17aa: mov    rdi,rbx
    0x22e17ad: mov    rsi,rax
    0x22e17b0: mov    rdx,r14
    0x22e17b3: call   1e8b230 <std::__1::__wrap_iter<GameCore::Definition::Improvement_YieldsOutsideTerritory**> std::__1::vector<GameCore::Definition::Improvement_YieldsOutsideTerritory*, std::__1::allocator<GameCore::Definition::Improvement_YieldsOutsideTerritory*> >::emplace<GameCore::Definition::Improvement_YieldsOutsideTerritory*&>(std::__1::__wrap_iter<GameCore::Definition::Improvement_YieldsOutsideTerritory* const*>, GameCore::Definition::Improvement_YieldsOutsideTerritory*&)@plt>
    0x22e17b8: add    rsp,0x8
    0x22e17bc: pop    rbx
    0x22e17bd: pop    r14
    0x22e17bf: ret
    */
    throw "TODO: reconstruct 0x22e1760";
}
// XP2 pending 0x231cc00
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory>::begin() {
    /* XP2 assembly
    0x231cc00: mov    rax,QWORD PTR [rdi]
    0x231cc03: ret
    */
    throw "TODO: reconstruct 0x231cc00";
}
// XP2 pending 0x289c420
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory>::begin() const {
    /* XP2 assembly
    0x289c420: mov    rax,QWORD PTR [rdi]
    0x289c423: ret
    */
    throw "TODO: reconstruct 0x289c420";
}
// XP2 pending 0x231cc10
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory>::end() {
    /* XP2 assembly
    0x231cc10: mov    rax,QWORD PTR [rdi+0x8]
    0x231cc14: ret
    */
    throw "TODO: reconstruct 0x231cc10";
}
// XP2 pending 0x289c430
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory>::end() const {
    /* XP2 assembly
    0x289c430: mov    rax,QWORD PTR [rdi+0x8]
    0x289c434: ret
    */
    throw "TODO: reconstruct 0x289c430";
}
// XP2 pending 0x22e1750
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory>::size() const {
    /* XP2 assembly
    0x22e1750: mov    rax,QWORD PTR [rdi+0x8]
    0x22e1754: sub    rax,QWORD PTR [rdi]
    0x22e1757: shr    rax,0x3
    0x22e175b: ret
    */
    throw "TODO: reconstruct 0x22e1750";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>
// XP2 pending 0x2246e60
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246e60: xorps  xmm0,xmm0
    0x2246e63: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246e67: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2246e6b: movups XMMWORD PTR [rdi],xmm0
    0x2246e6e: ret
    */
    throw "TODO: reconstruct 0x2246e60";
}
// XP2 pending 0x2248b50
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2248b50: push   rbx
    0x2248b51: mov    rbx,rdi
    0x2248b54: call   1f81300 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::clear()@plt>
    0x2248b59: lea    rdi,[rbx+0x18]
    0x2248b5d: call   1f73650 <std::__1::__vector_base<GameCore::Definition::Leader*, std::__1::allocator<GameCore::Definition::Leader*> >::~__vector_base()@plt>
    0x2248b62: mov    rdi,rbx
    0x2248b65: pop    rbx
    0x2248b66: jmp    1f73650 <std::__1::__vector_base<GameCore::Definition::Leader*, std::__1::allocator<GameCore::Definition::Leader*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248b50";
}
// XP2 pending 0x22a2430
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::clear() {
    /* XP2 assembly
    0x22a2430: push   r15
    0x22a2432: push   r14
    0x22a2434: push   rbx
    0x22a2435: mov    r14,rdi
    0x22a2438: mov    rbx,QWORD PTR [r14]
    0x22a243b: mov    r15,QWORD PTR [r14+0x8]
    0x22a243f: cmp    rbx,r15
    0x22a2442: je     22a2467
    0x22a2444: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a2450: mov    rdi,QWORD PTR [rbx]
    0x22a2453: test   rdi,rdi
    0x22a2456: je     22a245e
    0x22a2458: mov    rax,QWORD PTR [rdi]
    0x22a245b: call   QWORD PTR [rax+0x8]
    0x22a245e: add    rbx,0x8
    0x22a2462: cmp    r15,rbx
    0x22a2465: jne    22a2450
    0x22a2467: mov    rax,QWORD PTR [r14]
    0x22a246a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a246e: mov    QWORD PTR [r14+0x8],rax
    0x22a2472: mov    QWORD PTR [r14+0x20],rcx
    0x22a2476: pop    rbx
    0x22a2477: pop    r14
    0x22a2479: pop    r15
    0x22a247b: ret
    */
    throw "TODO: reconstruct 0x22a2430";
}
// XP2 pending 0x22e2240
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22e2240: push   r14
    0x22e2242: push   rbx
    0x22e2243: push   rax
    0x22e2244: mov    rbx,rdi
    0x22e2247: mov    r14d,esi
    0x22e224a: mov    rsi,r14
    0x22e224d: call   1ede800 <std::__1::vector<GameCore::Definition::Leader*, std::__1::allocator<GameCore::Definition::Leader*> >::reserve(unsigned long)@plt>
    0x22e2252: add    rbx,0x18
    0x22e2256: mov    rdi,rbx
    0x22e2259: mov    rsi,r14
    0x22e225c: add    rsp,0x8
    0x22e2260: pop    rbx
    0x22e2261: pop    r14
    0x22e2263: jmp    1ede800 <std::__1::vector<GameCore::Definition::Leader*, std::__1::allocator<GameCore::Definition::Leader*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22e2240";
}
// XP2 pending 0x22e2280
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::push_back(GameCore::Definition::Leader * value) {
    /* XP2 assembly
    0x22e2280: push   r14
    0x22e2282: push   rbx
    0x22e2283: push   rax
    0x22e2284: mov    rbx,rdi
    0x22e2287: mov    QWORD PTR [rsp],rsi
    0x22e228b: test   rsi,rsi
    0x22e228e: je     22e22d8
    0x22e2290: mov    rax,QWORD PTR [rbx+0x8]
    0x22e2294: cmp    rax,QWORD PTR [rbx+0x10]
    0x22e2298: jae    22e22a8
    0x22e229a: mov    rcx,QWORD PTR [rsp]
    0x22e229e: mov    QWORD PTR [rax],rcx
    0x22e22a1: add    QWORD PTR [rbx+0x8],0x8
    0x22e22a6: jmp    22e22b3
    0x22e22a8: mov    rsi,rsp
    0x22e22ab: mov    rdi,rbx
    0x22e22ae: call   1e722c0 <void std::__1::vector<GameCore::Definition::Leader*, std::__1::allocator<GameCore::Definition::Leader*> >::__emplace_back_slow_path<GameCore::Definition::Leader*&>(GameCore::Definition::Leader*&)@plt>
    0x22e22b3: mov    rdi,QWORD PTR [rbx+0x18]
    0x22e22b7: mov    rsi,QWORD PTR [rbx+0x20]
    0x22e22bb: lea    rbx,[rbx+0x18]
    0x22e22bf: mov    r14,rsp
    0x22e22c2: mov    rdx,r14
    0x22e22c5: call   1e95ba0 <std::__1::__wrap_iter<GameCore::Definition::Leader**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Leader**>, GameCore::Definition::Leader*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::push_back(GameCore::Definition::Leader*)::{lambda(GameCore::Definition::Leader const*, GameCore::Definition::Leader const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Leader**>, std::__1::__wrap_iter<GameCore::Definition::Leader**>, GameCore::Definition::Leader* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::push_back(GameCore::Definition::Leader*)::{lambda(GameCore::Definition::Leader const*, GameCore::Definition::Leader const*)#1})@plt>
    0x22e22ca: mov    rdi,rbx
    0x22e22cd: mov    rsi,rax
    0x22e22d0: mov    rdx,r14
    0x22e22d3: call   1f76dc0 <std::__1::__wrap_iter<GameCore::Definition::Leader**> std::__1::vector<GameCore::Definition::Leader*, std::__1::allocator<GameCore::Definition::Leader*> >::emplace<GameCore::Definition::Leader*&>(std::__1::__wrap_iter<GameCore::Definition::Leader* const*>, GameCore::Definition::Leader*&)@plt>
    0x22e22d8: add    rsp,0x8
    0x22e22dc: pop    rbx
    0x22e22dd: pop    r14
    0x22e22df: ret
    */
    throw "TODO: reconstruct 0x22e2280";
}
// XP2 pending 0x2299050
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::begin() {
    /* XP2 assembly
    0x2299050: mov    rax,QWORD PTR [rdi]
    0x2299053: ret
    */
    throw "TODO: reconstruct 0x2299050";
}
// XP2 pending 0x2104000
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::begin() const {
    /* XP2 assembly
    0x2104000: mov    rax,QWORD PTR [rdi]
    0x2104003: ret
    */
    throw "TODO: reconstruct 0x2104000";
}
// XP2 pending 0x2299060
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::end() {
    /* XP2 assembly
    0x2299060: mov    rax,QWORD PTR [rdi+0x8]
    0x2299064: ret
    */
    throw "TODO: reconstruct 0x2299060";
}
// XP2 pending 0x2104010
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::end() const {
    /* XP2 assembly
    0x2104010: mov    rax,QWORD PTR [rdi+0x8]
    0x2104014: ret
    */
    throw "TODO: reconstruct 0x2104010";
}
// XP2 pending 0x2282d20
const GameCore::Definition::Leader * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2282d20: push   rbp
    0x2282d21: push   r15
    0x2282d23: push   r14
    0x2282d25: push   rbx
    0x2282d26: push   rax
    0x2282d27: mov    r15d,esi
    0x2282d2a: mov    rbx,QWORD PTR [rdi]
    0x2282d2d: mov    rbp,QWORD PTR [rdi+0x8]
    0x2282d31: xor    r14d,r14d
    0x2282d34: cmp    rbx,rbp
    0x2282d37: je     2282d5b
    0x2282d39: nop    DWORD PTR [rax+0x0]
    0x2282d40: mov    rdi,QWORD PTR [rbx]
    0x2282d43: call   1ef5d00 <GameCore::Definition::Leader::GetDatabaseRowId() const@plt>
    0x2282d48: cmp    eax,r15d
    0x2282d4b: je     2282d58
    0x2282d4d: add    rbx,0x8
    0x2282d51: cmp    rbp,rbx
    0x2282d54: jne    2282d40
    0x2282d56: jmp    2282d5b
    0x2282d58: mov    r14,QWORD PTR [rbx]
    0x2282d5b: mov    rax,r14
    0x2282d5e: add    rsp,0x8
    0x2282d62: pop    rbx
    0x2282d63: pop    r14
    0x2282d65: pop    r15
    0x2282d67: pop    rbp
    0x2282d68: ret
    */
    throw "TODO: reconstruct 0x2282d20";
}
// XP2 pending 0x2d70c30
int32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::FindIndex(uint32_t uiHashOrIndex) const {
    /* XP2 assembly
    0x2d70c30: push   rax
    0x2d70c31: call   1e3bdf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::Find(unsigned int) const@plt>
    0x2d70c36: test   rax,rax
    0x2d70c39: je     2d70c44
    0x2d70c3b: mov    rdi,rax
    0x2d70c3e: pop    rax
    0x2d70c3f: jmp    1e947a0 <GameCore::Definition::Leader::GetCollectionIndex() const@plt>
    0x2d70c44: mov    eax,0xffffffff
    0x2d70c49: pop    rcx
    0x2d70c4a: ret
    */
    throw "TODO: reconstruct 0x2d70c30";
}
// XP2 pending 0x2d70b60
int32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::FindIndex(const char * t) const {
    /* XP2 assembly
    0x2d70b60: push   rbx
    0x2d70b61: mov    rbx,rdi
    0x2d70b64: mov    rdi,rsi
    0x2d70b67: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2d70b6c: mov    rdi,rbx
    0x2d70b6f: mov    esi,eax
    0x2d70b71: pop    rbx
    0x2d70b72: jmp    1e17d50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::FindIndex(unsigned int) const@plt>
    */
    throw "TODO: reconstruct 0x2d70b60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader_XP2>
// XP2 pending 0x2246e70
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader_XP2>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246e70: xorps  xmm0,xmm0
    0x2246e73: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246e77: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2246e7b: movups XMMWORD PTR [rdi],xmm0
    0x2246e7e: ret
    */
    throw "TODO: reconstruct 0x2246e70";
}
// XP2 pending 0x2248b30
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader_XP2>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2248b30: push   rbx
    0x2248b31: mov    rbx,rdi
    0x2248b34: call   1f9ccd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader_XP2>::clear()@plt>
    0x2248b39: lea    rdi,[rbx+0x18]
    0x2248b3d: call   1f9e890 <std::__1::__vector_base<GameCore::Definition::Leader_XP2*, std::__1::allocator<GameCore::Definition::Leader_XP2*> >::~__vector_base()@plt>
    0x2248b42: mov    rdi,rbx
    0x2248b45: pop    rbx
    0x2248b46: jmp    1f9e890 <std::__1::__vector_base<GameCore::Definition::Leader_XP2*, std::__1::allocator<GameCore::Definition::Leader_XP2*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248b30";
}
// XP2 pending 0x22a24a0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader_XP2>::clear() {
    /* XP2 assembly
    0x22a24a0: push   r15
    0x22a24a2: push   r14
    0x22a24a4: push   rbx
    0x22a24a5: mov    r14,rdi
    0x22a24a8: mov    rbx,QWORD PTR [r14]
    0x22a24ab: mov    r15,QWORD PTR [r14+0x8]
    0x22a24af: cmp    rbx,r15
    0x22a24b2: je     22a24d7
    0x22a24b4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a24c0: mov    rdi,QWORD PTR [rbx]
    0x22a24c3: test   rdi,rdi
    0x22a24c6: je     22a24ce
    0x22a24c8: mov    rax,QWORD PTR [rdi]
    0x22a24cb: call   QWORD PTR [rax+0x8]
    0x22a24ce: add    rbx,0x8
    0x22a24d2: cmp    r15,rbx
    0x22a24d5: jne    22a24c0
    0x22a24d7: mov    rax,QWORD PTR [r14]
    0x22a24da: mov    rcx,QWORD PTR [r14+0x18]
    0x22a24de: mov    QWORD PTR [r14+0x8],rax
    0x22a24e2: mov    QWORD PTR [r14+0x20],rcx
    0x22a24e6: pop    rbx
    0x22a24e7: pop    r14
    0x22a24e9: pop    r15
    0x22a24eb: ret
    */
    throw "TODO: reconstruct 0x22a24a0";
}
// XP2 pending 0x22e2a60
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader_XP2>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22e2a60: push   r14
    0x22e2a62: push   rbx
    0x22e2a63: push   rax
    0x22e2a64: mov    rbx,rdi
    0x22e2a67: mov    r14d,esi
    0x22e2a6a: mov    rsi,r14
    0x22e2a6d: call   1e08350 <std::__1::vector<GameCore::Definition::Leader_XP2*, std::__1::allocator<GameCore::Definition::Leader_XP2*> >::reserve(unsigned long)@plt>
    0x22e2a72: add    rbx,0x18
    0x22e2a76: mov    rdi,rbx
    0x22e2a79: mov    rsi,r14
    0x22e2a7c: add    rsp,0x8
    0x22e2a80: pop    rbx
    0x22e2a81: pop    r14
    0x22e2a83: jmp    1e08350 <std::__1::vector<GameCore::Definition::Leader_XP2*, std::__1::allocator<GameCore::Definition::Leader_XP2*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22e2a60";
}
// XP2 pending 0x22e2ab0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader_XP2>::push_back(GameCore::Definition::Leader_XP2 * value) {
    /* XP2 assembly
    0x22e2ab0: push   r14
    0x22e2ab2: push   rbx
    0x22e2ab3: push   rax
    0x22e2ab4: mov    rbx,rdi
    0x22e2ab7: mov    QWORD PTR [rsp],rsi
    0x22e2abb: test   rsi,rsi
    0x22e2abe: je     22e2b08
    0x22e2ac0: mov    rax,QWORD PTR [rbx+0x8]
    0x22e2ac4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22e2ac8: jae    22e2ad8
    0x22e2aca: mov    rcx,QWORD PTR [rsp]
    0x22e2ace: mov    QWORD PTR [rax],rcx
    0x22e2ad1: add    QWORD PTR [rbx+0x8],0x8
    0x22e2ad6: jmp    22e2ae3
    0x22e2ad8: mov    rsi,rsp
    0x22e2adb: mov    rdi,rbx
    0x22e2ade: call   1e00e30 <void std::__1::vector<GameCore::Definition::Leader_XP2*, std::__1::allocator<GameCore::Definition::Leader_XP2*> >::__emplace_back_slow_path<GameCore::Definition::Leader_XP2*&>(GameCore::Definition::Leader_XP2*&)@plt>
    0x22e2ae3: mov    rdi,QWORD PTR [rbx+0x18]
    0x22e2ae7: mov    rsi,QWORD PTR [rbx+0x20]
    0x22e2aeb: lea    rbx,[rbx+0x18]
    0x22e2aef: mov    r14,rsp
    0x22e2af2: mov    rdx,r14
    0x22e2af5: call   1e4bef0 <std::__1::__wrap_iter<GameCore::Definition::Leader_XP2**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Leader_XP2**>, GameCore::Definition::Leader_XP2*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader_XP2>::push_back(GameCore::Definition::Leader_XP2*)::{lambda(GameCore::Definition::Leader_XP2 const*, GameCore::Definition::Leader_XP2 const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Leader_XP2**>, std::__1::__wrap_iter<GameCore::Definition::Leader_XP2**>, GameCore::Definition::Leader_XP2* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader_XP2>::push_back(GameCore::Definition::Leader_XP2*)::{lambda(GameCore::Definition::Leader_XP2 const*, GameCore::Definition::Leader_XP2 const*)#1})@plt>
    0x22e2afa: mov    rdi,rbx
    0x22e2afd: mov    rsi,rax
    0x22e2b00: mov    rdx,r14
    0x22e2b03: call   1f80550 <std::__1::__wrap_iter<GameCore::Definition::Leader_XP2**> std::__1::vector<GameCore::Definition::Leader_XP2*, std::__1::allocator<GameCore::Definition::Leader_XP2*> >::emplace<GameCore::Definition::Leader_XP2*&>(std::__1::__wrap_iter<GameCore::Definition::Leader_XP2* const*>, GameCore::Definition::Leader_XP2*&)@plt>
    0x22e2b08: add    rsp,0x8
    0x22e2b0c: pop    rbx
    0x22e2b0d: pop    r14
    0x22e2b0f: ret
    */
    throw "TODO: reconstruct 0x22e2ab0";
}
// XP2 pending 0x231ccd0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader_XP2>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader_XP2>::begin() {
    /* XP2 assembly
    0x231ccd0: mov    rax,QWORD PTR [rdi]
    0x231ccd3: ret
    */
    throw "TODO: reconstruct 0x231ccd0";
}
// XP2 pending 0x231cce0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader_XP2>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader_XP2>::end() {
    /* XP2 assembly
    0x231cce0: mov    rax,QWORD PTR [rdi+0x8]
    0x231cce4: ret
    */
    throw "TODO: reconstruct 0x231cce0";
}
// XP2 pending 0x22e2aa0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader_XP2>::size() const {
    /* XP2 assembly
    0x22e2aa0: mov    rax,QWORD PTR [rdi+0x8]
    0x22e2aa4: sub    rax,QWORD PTR [rdi]
    0x22e2aa7: shr    rax,0x3
    0x22e2aab: ret
    */
    throw "TODO: reconstruct 0x22e2aa0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>
// XP2 pending 0x2246e90
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246e90: xorps  xmm0,xmm0
    0x2246e93: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246e97: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2246e9b: movups XMMWORD PTR [rdi],xmm0
    0x2246e9e: ret
    */
    throw "TODO: reconstruct 0x2246e90";
}
// XP2 pending 0x2248af0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2248af0: push   rbx
    0x2248af1: mov    rbx,rdi
    0x2248af4: call   1ea7f80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>::clear()@plt>
    0x2248af9: lea    rdi,[rbx+0x18]
    0x2248afd: call   1f65f10 <std::__1::__vector_base<GameCore::Definition::LoyaltyLevel*, std::__1::allocator<GameCore::Definition::LoyaltyLevel*> >::~__vector_base()@plt>
    0x2248b02: mov    rdi,rbx
    0x2248b05: pop    rbx
    0x2248b06: jmp    1f65f10 <std::__1::__vector_base<GameCore::Definition::LoyaltyLevel*, std::__1::allocator<GameCore::Definition::LoyaltyLevel*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248af0";
}
// XP2 pending 0x22a2580
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>::clear() {
    /* XP2 assembly
    0x22a2580: push   r15
    0x22a2582: push   r14
    0x22a2584: push   rbx
    0x22a2585: mov    r14,rdi
    0x22a2588: mov    rbx,QWORD PTR [r14]
    0x22a258b: mov    r15,QWORD PTR [r14+0x8]
    0x22a258f: cmp    rbx,r15
    0x22a2592: je     22a25b7
    0x22a2594: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a25a0: mov    rdi,QWORD PTR [rbx]
    0x22a25a3: test   rdi,rdi
    0x22a25a6: je     22a25ae
    0x22a25a8: mov    rax,QWORD PTR [rdi]
    0x22a25ab: call   QWORD PTR [rax+0x8]
    0x22a25ae: add    rbx,0x8
    0x22a25b2: cmp    r15,rbx
    0x22a25b5: jne    22a25a0
    0x22a25b7: mov    rax,QWORD PTR [r14]
    0x22a25ba: mov    rcx,QWORD PTR [r14+0x18]
    0x22a25be: mov    QWORD PTR [r14+0x8],rax
    0x22a25c2: mov    QWORD PTR [r14+0x20],rcx
    0x22a25c6: pop    rbx
    0x22a25c7: pop    r14
    0x22a25c9: pop    r15
    0x22a25cb: ret
    */
    throw "TODO: reconstruct 0x22a2580";
}
// XP2 pending 0x22e3590
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22e3590: push   r14
    0x22e3592: push   rbx
    0x22e3593: push   rax
    0x22e3594: mov    rbx,rdi
    0x22e3597: mov    r14d,esi
    0x22e359a: mov    rsi,r14
    0x22e359d: call   1fa8b30 <std::__1::vector<GameCore::Definition::LoyaltyLevel*, std::__1::allocator<GameCore::Definition::LoyaltyLevel*> >::reserve(unsigned long)@plt>
    0x22e35a2: add    rbx,0x18
    0x22e35a6: mov    rdi,rbx
    0x22e35a9: mov    rsi,r14
    0x22e35ac: add    rsp,0x8
    0x22e35b0: pop    rbx
    0x22e35b1: pop    r14
    0x22e35b3: jmp    1fa8b30 <std::__1::vector<GameCore::Definition::LoyaltyLevel*, std::__1::allocator<GameCore::Definition::LoyaltyLevel*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22e3590";
}
// XP2 pending 0x22e35e0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>::push_back(GameCore::Definition::LoyaltyLevel * value) {
    /* XP2 assembly
    0x22e35e0: push   r14
    0x22e35e2: push   rbx
    0x22e35e3: push   rax
    0x22e35e4: mov    rbx,rdi
    0x22e35e7: mov    QWORD PTR [rsp],rsi
    0x22e35eb: test   rsi,rsi
    0x22e35ee: je     22e3638
    0x22e35f0: mov    rax,QWORD PTR [rbx+0x8]
    0x22e35f4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22e35f8: jae    22e3608
    0x22e35fa: mov    rcx,QWORD PTR [rsp]
    0x22e35fe: mov    QWORD PTR [rax],rcx
    0x22e3601: add    QWORD PTR [rbx+0x8],0x8
    0x22e3606: jmp    22e3613
    0x22e3608: mov    rsi,rsp
    0x22e360b: mov    rdi,rbx
    0x22e360e: call   1e329a0 <void std::__1::vector<GameCore::Definition::LoyaltyLevel*, std::__1::allocator<GameCore::Definition::LoyaltyLevel*> >::__emplace_back_slow_path<GameCore::Definition::LoyaltyLevel*&>(GameCore::Definition::LoyaltyLevel*&)@plt>
    0x22e3613: mov    rdi,QWORD PTR [rbx+0x18]
    0x22e3617: mov    rsi,QWORD PTR [rbx+0x20]
    0x22e361b: lea    rbx,[rbx+0x18]
    0x22e361f: mov    r14,rsp
    0x22e3622: mov    rdx,r14
    0x22e3625: call   1fb53c0 <std::__1::__wrap_iter<GameCore::Definition::LoyaltyLevel**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::LoyaltyLevel**>, GameCore::Definition::LoyaltyLevel*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>::push_back(GameCore::Definition::LoyaltyLevel*)::{lambda(GameCore::Definition::LoyaltyLevel const*, GameCore::Definition::LoyaltyLevel const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::LoyaltyLevel**>, std::__1::__wrap_iter<GameCore::Definition::LoyaltyLevel**>, GameCore::Definition::LoyaltyLevel* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>::push_back(GameCore::Definition::LoyaltyLevel*)::{lambda(GameCore::Definition::LoyaltyLevel const*, GameCore::Definition::LoyaltyLevel const*)#1})@plt>
    0x22e362a: mov    rdi,rbx
    0x22e362d: mov    rsi,rax
    0x22e3630: mov    rdx,r14
    0x22e3633: call   1e31240 <std::__1::__wrap_iter<GameCore::Definition::LoyaltyLevel**> std::__1::vector<GameCore::Definition::LoyaltyLevel*, std::__1::allocator<GameCore::Definition::LoyaltyLevel*> >::emplace<GameCore::Definition::LoyaltyLevel*&>(std::__1::__wrap_iter<GameCore::Definition::LoyaltyLevel* const*>, GameCore::Definition::LoyaltyLevel*&)@plt>
    0x22e3638: add    rsp,0x8
    0x22e363c: pop    rbx
    0x22e363d: pop    r14
    0x22e363f: ret
    */
    throw "TODO: reconstruct 0x22e35e0";
}
// XP2 pending 0x231cd60
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>::begin() {
    /* XP2 assembly
    0x231cd60: mov    rax,QWORD PTR [rdi]
    0x231cd63: ret
    */
    throw "TODO: reconstruct 0x231cd60";
}
// XP2 pending 0x2878f20
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>::begin() const {
    /* XP2 assembly
    0x2878f20: mov    rax,QWORD PTR [rdi]
    0x2878f23: ret
    */
    throw "TODO: reconstruct 0x2878f20";
}
// XP2 pending 0x231cd70
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>::end() {
    /* XP2 assembly
    0x231cd70: mov    rax,QWORD PTR [rdi+0x8]
    0x231cd74: ret
    */
    throw "TODO: reconstruct 0x231cd70";
}
// XP2 pending 0x2878f30
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>::end() const {
    /* XP2 assembly
    0x2878f30: mov    rax,QWORD PTR [rdi+0x8]
    0x2878f34: ret
    */
    throw "TODO: reconstruct 0x2878f30";
}
// XP2 pending 0x295d440
const GameCore::Definition::LoyaltyLevel * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>::Find(uint32_t uiHashOrIndex) const {
    /* XP2 assembly
    0x295d440: push   r15
    0x295d442: push   r14
    0x295d444: push   rbx
    0x295d445: sub    rsp,0x10
    0x295d449: mov    r14,rdi
    0x295d44c: mov    DWORD PTR [rsp+0xc],esi
    0x295d450: mov    ebx,esi
    0x295d452: mov    rax,QWORD PTR [r14+0x8]
    0x295d456: sub    rax,QWORD PTR [r14]
    0x295d459: sar    rax,0x3
    0x295d45d: cmp    rax,rbx
    0x295d460: jbe    295d46b
    0x295d462: shl    rbx,0x3
    0x295d466: add    rbx,QWORD PTR [r14]
    0x295d469: jmp    295d49c
    0x295d46b: mov    rdi,QWORD PTR [r14+0x18]
    0x295d46f: mov    rsi,QWORD PTR [r14+0x20]
    0x295d473: lea    r15,[rsp+0xc]
    0x295d478: mov    rdx,r15
    0x295d47b: call   1e71a80 <std::__1::__wrap_iter<GameCore::Definition::LoyaltyLevel* const*> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::LoyaltyLevel* const*>, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>::Find(unsigned int) const::{lambda(GameCore::Definition::LoyaltyLevel const*, unsigned int)#1}>(std::__1::__wrap_iter<GameCore::Definition::LoyaltyLevel* const*>, std::__1::__wrap_iter<GameCore::Definition::LoyaltyLevel* const*>, unsigned int const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>::Find(unsigned int) const::{lambda(GameCore::Definition::LoyaltyLevel const*, unsigned int)#1})@plt>
    0x295d480: mov    rbx,rax
    0x295d483: mov    rsi,QWORD PTR [r14+0x20]
    0x295d487: lea    rcx,[rsp+0x8]
    0x295d48c: mov    rdi,rbx
    0x295d48f: mov    rdx,r15
    0x295d492: call   1ef9790 <std::__1::__wrap_iter<GameCore::Definition::LoyaltyLevel* const*> std::__1::__upper_bound<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>::Find(unsigned int) const::{lambda(unsigned int, GameCore::Definition::LoyaltyLevel const*)#1}&, std::__1::__wrap_iter<GameCore::Definition::LoyaltyLevel* const*>, unsigned int>(std::__1::__wrap_iter<GameCore::Definition::LoyaltyLevel* const*>, std::__1::__wrap_iter<GameCore::Definition::LoyaltyLevel* const*>, unsigned int const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>::Find(unsigned int) const::{lambda(unsigned int, GameCore::Definition::LoyaltyLevel const*)#1}&)@plt>
    0x295d497: cmp    rbx,rax
    0x295d49a: je     295d4a1
    0x295d49c: mov    rax,QWORD PTR [rbx]
    0x295d49f: jmp    295d4a3
    0x295d4a1: xor    eax,eax
    0x295d4a3: add    rsp,0x10
    0x295d4a7: pop    rbx
    0x295d4a8: pop    r14
    0x295d4aa: pop    r15
    0x295d4ac: ret
    */
    throw "TODO: reconstruct 0x295d440";
}
// XP2 pending 0x22e35d0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>::size() const {
    /* XP2 assembly
    0x22e35d0: mov    rax,QWORD PTR [rdi+0x8]
    0x22e35d4: sub    rax,QWORD PTR [rdi]
    0x22e35d7: shr    rax,0x3
    0x22e35db: ret
    */
    throw "TODO: reconstruct 0x22e35d0";
}
// XP2 pending 0x295d430
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>::GetCount() const {
    /* XP2 assembly
    0x295d430: jmp    1f33750 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>::size() const@plt>
    */
    throw "TODO: reconstruct 0x295d430";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature>
// XP2 pending 0x2246ee0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246ee0: xorps  xmm0,xmm0
    0x2246ee3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246ee7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2246eeb: movups XMMWORD PTR [rdi],xmm0
    0x2246eee: ret
    */
    throw "TODO: reconstruct 0x2246ee0";
}
// XP2 pending 0x2248a50
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2248a50: push   rbx
    0x2248a51: mov    rbx,rdi
    0x2248a54: call   1efdc40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature>::clear()@plt>
    0x2248a59: lea    rdi,[rbx+0x18]
    0x2248a5d: call   1f2a280 <std::__1::__vector_base<GameCore::Definition::MapTemperature*, std::__1::allocator<GameCore::Definition::MapTemperature*> >::~__vector_base()@plt>
    0x2248a62: mov    rdi,rbx
    0x2248a65: pop    rbx
    0x2248a66: jmp    1f2a280 <std::__1::__vector_base<GameCore::Definition::MapTemperature*, std::__1::allocator<GameCore::Definition::MapTemperature*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248a50";
}
// XP2 pending 0x22a27b0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature>::clear() {
    /* XP2 assembly
    0x22a27b0: push   r15
    0x22a27b2: push   r14
    0x22a27b4: push   rbx
    0x22a27b5: mov    r14,rdi
    0x22a27b8: mov    rbx,QWORD PTR [r14]
    0x22a27bb: mov    r15,QWORD PTR [r14+0x8]
    0x22a27bf: cmp    rbx,r15
    0x22a27c2: je     22a27e7
    0x22a27c4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a27d0: mov    rdi,QWORD PTR [rbx]
    0x22a27d3: test   rdi,rdi
    0x22a27d6: je     22a27de
    0x22a27d8: mov    rax,QWORD PTR [rdi]
    0x22a27db: call   QWORD PTR [rax+0x8]
    0x22a27de: add    rbx,0x8
    0x22a27e2: cmp    r15,rbx
    0x22a27e5: jne    22a27d0
    0x22a27e7: mov    rax,QWORD PTR [r14]
    0x22a27ea: mov    rcx,QWORD PTR [r14+0x18]
    0x22a27ee: mov    QWORD PTR [r14+0x8],rax
    0x22a27f2: mov    QWORD PTR [r14+0x20],rcx
    0x22a27f6: pop    rbx
    0x22a27f7: pop    r14
    0x22a27f9: pop    r15
    0x22a27fb: ret
    */
    throw "TODO: reconstruct 0x22a27b0";
}
// XP2 pending 0x22e5420
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22e5420: push   r14
    0x22e5422: push   rbx
    0x22e5423: push   rax
    0x22e5424: mov    rbx,rdi
    0x22e5427: mov    r14d,esi
    0x22e542a: mov    rsi,r14
    0x22e542d: call   1e6a7e0 <std::__1::vector<GameCore::Definition::MapTemperature*, std::__1::allocator<GameCore::Definition::MapTemperature*> >::reserve(unsigned long)@plt>
    0x22e5432: add    rbx,0x18
    0x22e5436: mov    rdi,rbx
    0x22e5439: mov    rsi,r14
    0x22e543c: add    rsp,0x8
    0x22e5440: pop    rbx
    0x22e5441: pop    r14
    0x22e5443: jmp    1e6a7e0 <std::__1::vector<GameCore::Definition::MapTemperature*, std::__1::allocator<GameCore::Definition::MapTemperature*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22e5420";
}
// XP2 pending 0x22e5470
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature>::push_back(GameCore::Definition::MapTemperature * value) {
    /* XP2 assembly
    0x22e5470: push   r14
    0x22e5472: push   rbx
    0x22e5473: push   rax
    0x22e5474: mov    rbx,rdi
    0x22e5477: mov    QWORD PTR [rsp],rsi
    0x22e547b: test   rsi,rsi
    0x22e547e: je     22e54c8
    0x22e5480: mov    rax,QWORD PTR [rbx+0x8]
    0x22e5484: cmp    rax,QWORD PTR [rbx+0x10]
    0x22e5488: jae    22e5498
    0x22e548a: mov    rcx,QWORD PTR [rsp]
    0x22e548e: mov    QWORD PTR [rax],rcx
    0x22e5491: add    QWORD PTR [rbx+0x8],0x8
    0x22e5496: jmp    22e54a3
    0x22e5498: mov    rsi,rsp
    0x22e549b: mov    rdi,rbx
    0x22e549e: call   1f66d60 <void std::__1::vector<GameCore::Definition::MapTemperature*, std::__1::allocator<GameCore::Definition::MapTemperature*> >::__emplace_back_slow_path<GameCore::Definition::MapTemperature*&>(GameCore::Definition::MapTemperature*&)@plt>
    0x22e54a3: mov    rdi,QWORD PTR [rbx+0x18]
    0x22e54a7: mov    rsi,QWORD PTR [rbx+0x20]
    0x22e54ab: lea    rbx,[rbx+0x18]
    0x22e54af: mov    r14,rsp
    0x22e54b2: mov    rdx,r14
    0x22e54b5: call   1eba090 <std::__1::__wrap_iter<GameCore::Definition::MapTemperature**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::MapTemperature**>, GameCore::Definition::MapTemperature*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature>::push_back(GameCore::Definition::MapTemperature*)::{lambda(GameCore::Definition::MapTemperature const*, GameCore::Definition::MapTemperature const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::MapTemperature**>, std::__1::__wrap_iter<GameCore::Definition::MapTemperature**>, GameCore::Definition::MapTemperature* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature>::push_back(GameCore::Definition::MapTemperature*)::{lambda(GameCore::Definition::MapTemperature const*, GameCore::Definition::MapTemperature const*)#1})@plt>
    0x22e54ba: mov    rdi,rbx
    0x22e54bd: mov    rsi,rax
    0x22e54c0: mov    rdx,r14
    0x22e54c3: call   1f7dc40 <std::__1::__wrap_iter<GameCore::Definition::MapTemperature**> std::__1::vector<GameCore::Definition::MapTemperature*, std::__1::allocator<GameCore::Definition::MapTemperature*> >::emplace<GameCore::Definition::MapTemperature*&>(std::__1::__wrap_iter<GameCore::Definition::MapTemperature* const*>, GameCore::Definition::MapTemperature*&)@plt>
    0x22e54c8: add    rsp,0x8
    0x22e54cc: pop    rbx
    0x22e54cd: pop    r14
    0x22e54cf: ret
    */
    throw "TODO: reconstruct 0x22e5470";
}
// XP2 pending 0x231ce80
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature>::begin() {
    /* XP2 assembly
    0x231ce80: mov    rax,QWORD PTR [rdi]
    0x231ce83: ret
    */
    throw "TODO: reconstruct 0x231ce80";
}
// XP2 pending 0x231ce90
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature>::end() {
    /* XP2 assembly
    0x231ce90: mov    rax,QWORD PTR [rdi+0x8]
    0x231ce94: ret
    */
    throw "TODO: reconstruct 0x231ce90";
}
// XP2 pending 0x2973e50
const GameCore::Definition::MapTemperature * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature>::Find(uint32_t uiHashOrIndex) const {
    /* XP2 assembly
    0x2973e50: push   r15
    0x2973e52: push   r14
    0x2973e54: push   rbx
    0x2973e55: sub    rsp,0x10
    0x2973e59: mov    r14,rdi
    0x2973e5c: mov    DWORD PTR [rsp+0xc],esi
    0x2973e60: mov    ebx,esi
    0x2973e62: mov    rax,QWORD PTR [r14+0x8]
    0x2973e66: sub    rax,QWORD PTR [r14]
    0x2973e69: sar    rax,0x3
    0x2973e6d: cmp    rax,rbx
    0x2973e70: jbe    2973e7b
    0x2973e72: shl    rbx,0x3
    0x2973e76: add    rbx,QWORD PTR [r14]
    0x2973e79: jmp    2973eac
    0x2973e7b: mov    rdi,QWORD PTR [r14+0x18]
    0x2973e7f: mov    rsi,QWORD PTR [r14+0x20]
    0x2973e83: lea    r15,[rsp+0xc]
    0x2973e88: mov    rdx,r15
    0x2973e8b: call   1edf2c0 <std::__1::__wrap_iter<GameCore::Definition::MapTemperature* const*> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::MapTemperature* const*>, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature>::Find(unsigned int) const::{lambda(GameCore::Definition::MapTemperature const*, unsigned int)#1}>(std::__1::__wrap_iter<GameCore::Definition::MapTemperature* const*>, std::__1::__wrap_iter<GameCore::Definition::MapTemperature* const*>, unsigned int const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature>::Find(unsigned int) const::{lambda(GameCore::Definition::MapTemperature const*, unsigned int)#1})@plt>
    0x2973e90: mov    rbx,rax
    0x2973e93: mov    rsi,QWORD PTR [r14+0x20]
    0x2973e97: lea    rcx,[rsp+0x8]
    0x2973e9c: mov    rdi,rbx
    0x2973e9f: mov    rdx,r15
    0x2973ea2: call   1edd510 <std::__1::__wrap_iter<GameCore::Definition::MapTemperature* const*> std::__1::__upper_bound<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature>::Find(unsigned int) const::{lambda(unsigned int, GameCore::Definition::MapTemperature const*)#1}&, std::__1::__wrap_iter<GameCore::Definition::MapTemperature* const*>, unsigned int>(std::__1::__wrap_iter<GameCore::Definition::MapTemperature* const*>, std::__1::__wrap_iter<GameCore::Definition::MapTemperature* const*>, unsigned int const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature>::Find(unsigned int) const::{lambda(unsigned int, GameCore::Definition::MapTemperature const*)#1}&)@plt>
    0x2973ea7: cmp    rbx,rax
    0x2973eaa: je     2973eb1
    0x2973eac: mov    rax,QWORD PTR [rbx]
    0x2973eaf: jmp    2973eb3
    0x2973eb1: xor    eax,eax
    0x2973eb3: add    rsp,0x10
    0x2973eb7: pop    rbx
    0x2973eb8: pop    r14
    0x2973eba: pop    r15
    0x2973ebc: ret
    */
    throw "TODO: reconstruct 0x2973e50";
}
// XP2 pending 0x22e5460
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature>::size() const {
    /* XP2 assembly
    0x22e5460: mov    rax,QWORD PTR [rdi+0x8]
    0x22e5464: sub    rax,QWORD PTR [rdi]
    0x22e5467: shr    rax,0x3
    0x22e546b: ret
    */
    throw "TODO: reconstruct 0x22e5460";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map_XP2>
// XP2 pending 0x2246ed0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map_XP2>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246ed0: xorps  xmm0,xmm0
    0x2246ed3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246ed7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2246edb: movups XMMWORD PTR [rdi],xmm0
    0x2246ede: ret
    */
    throw "TODO: reconstruct 0x2246ed0";
}
// XP2 pending 0x2248a70
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map_XP2>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2248a70: push   rbx
    0x2248a71: mov    rbx,rdi
    0x2248a74: call   1f5b010 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map_XP2>::clear()@plt>
    0x2248a79: lea    rdi,[rbx+0x18]
    0x2248a7d: call   1eac900 <std::__1::__vector_base<GameCore::Definition::Map_XP2*, std::__1::allocator<GameCore::Definition::Map_XP2*> >::~__vector_base()@plt>
    0x2248a82: mov    rdi,rbx
    0x2248a85: pop    rbx
    0x2248a86: jmp    1eac900 <std::__1::__vector_base<GameCore::Definition::Map_XP2*, std::__1::allocator<GameCore::Definition::Map_XP2*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248a70";
}
// XP2 pending 0x22a2740
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map_XP2>::clear() {
    /* XP2 assembly
    0x22a2740: push   r15
    0x22a2742: push   r14
    0x22a2744: push   rbx
    0x22a2745: mov    r14,rdi
    0x22a2748: mov    rbx,QWORD PTR [r14]
    0x22a274b: mov    r15,QWORD PTR [r14+0x8]
    0x22a274f: cmp    rbx,r15
    0x22a2752: je     22a2777
    0x22a2754: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a2760: mov    rdi,QWORD PTR [rbx]
    0x22a2763: test   rdi,rdi
    0x22a2766: je     22a276e
    0x22a2768: mov    rax,QWORD PTR [rdi]
    0x22a276b: call   QWORD PTR [rax+0x8]
    0x22a276e: add    rbx,0x8
    0x22a2772: cmp    r15,rbx
    0x22a2775: jne    22a2760
    0x22a2777: mov    rax,QWORD PTR [r14]
    0x22a277a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a277e: mov    QWORD PTR [r14+0x8],rax
    0x22a2782: mov    QWORD PTR [r14+0x20],rcx
    0x22a2786: pop    rbx
    0x22a2787: pop    r14
    0x22a2789: pop    r15
    0x22a278b: ret
    */
    throw "TODO: reconstruct 0x22a2740";
}
// XP2 pending 0x22e4bf0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map_XP2>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22e4bf0: push   r14
    0x22e4bf2: push   rbx
    0x22e4bf3: push   rax
    0x22e4bf4: mov    rbx,rdi
    0x22e4bf7: mov    r14d,esi
    0x22e4bfa: mov    rsi,r14
    0x22e4bfd: call   1ecbd40 <std::__1::vector<GameCore::Definition::Map_XP2*, std::__1::allocator<GameCore::Definition::Map_XP2*> >::reserve(unsigned long)@plt>
    0x22e4c02: add    rbx,0x18
    0x22e4c06: mov    rdi,rbx
    0x22e4c09: mov    rsi,r14
    0x22e4c0c: add    rsp,0x8
    0x22e4c10: pop    rbx
    0x22e4c11: pop    r14
    0x22e4c13: jmp    1ecbd40 <std::__1::vector<GameCore::Definition::Map_XP2*, std::__1::allocator<GameCore::Definition::Map_XP2*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22e4bf0";
}
// XP2 pending 0x22e4c40
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map_XP2>::push_back(GameCore::Definition::Map_XP2 * value) {
    /* XP2 assembly
    0x22e4c40: push   r14
    0x22e4c42: push   rbx
    0x22e4c43: push   rax
    0x22e4c44: mov    rbx,rdi
    0x22e4c47: mov    QWORD PTR [rsp],rsi
    0x22e4c4b: test   rsi,rsi
    0x22e4c4e: je     22e4c98
    0x22e4c50: mov    rax,QWORD PTR [rbx+0x8]
    0x22e4c54: cmp    rax,QWORD PTR [rbx+0x10]
    0x22e4c58: jae    22e4c68
    0x22e4c5a: mov    rcx,QWORD PTR [rsp]
    0x22e4c5e: mov    QWORD PTR [rax],rcx
    0x22e4c61: add    QWORD PTR [rbx+0x8],0x8
    0x22e4c66: jmp    22e4c73
    0x22e4c68: mov    rsi,rsp
    0x22e4c6b: mov    rdi,rbx
    0x22e4c6e: call   1e167a0 <void std::__1::vector<GameCore::Definition::Map_XP2*, std::__1::allocator<GameCore::Definition::Map_XP2*> >::__emplace_back_slow_path<GameCore::Definition::Map_XP2*&>(GameCore::Definition::Map_XP2*&)@plt>
    0x22e4c73: mov    rdi,QWORD PTR [rbx+0x18]
    0x22e4c77: mov    rsi,QWORD PTR [rbx+0x20]
    0x22e4c7b: lea    rbx,[rbx+0x18]
    0x22e4c7f: mov    r14,rsp
    0x22e4c82: mov    rdx,r14
    0x22e4c85: call   1ed0760 <std::__1::__wrap_iter<GameCore::Definition::Map_XP2**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Map_XP2**>, GameCore::Definition::Map_XP2*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map_XP2>::push_back(GameCore::Definition::Map_XP2*)::{lambda(GameCore::Definition::Map_XP2 const*, GameCore::Definition::Map_XP2 const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Map_XP2**>, std::__1::__wrap_iter<GameCore::Definition::Map_XP2**>, GameCore::Definition::Map_XP2* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map_XP2>::push_back(GameCore::Definition::Map_XP2*)::{lambda(GameCore::Definition::Map_XP2 const*, GameCore::Definition::Map_XP2 const*)#1})@plt>
    0x22e4c8a: mov    rdi,rbx
    0x22e4c8d: mov    rsi,rax
    0x22e4c90: mov    rdx,r14
    0x22e4c93: call   1f55630 <std::__1::__wrap_iter<GameCore::Definition::Map_XP2**> std::__1::vector<GameCore::Definition::Map_XP2*, std::__1::allocator<GameCore::Definition::Map_XP2*> >::emplace<GameCore::Definition::Map_XP2*&>(std::__1::__wrap_iter<GameCore::Definition::Map_XP2* const*>, GameCore::Definition::Map_XP2*&)@plt>
    0x22e4c98: add    rsp,0x8
    0x22e4c9c: pop    rbx
    0x22e4c9d: pop    r14
    0x22e4c9f: ret
    */
    throw "TODO: reconstruct 0x22e4c40";
}
// XP2 pending 0x231ce20
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map_XP2>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map_XP2>::begin() {
    /* XP2 assembly
    0x231ce20: mov    rax,QWORD PTR [rdi]
    0x231ce23: ret
    */
    throw "TODO: reconstruct 0x231ce20";
}
// XP2 pending 0x231ce30
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map_XP2>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map_XP2>::end() {
    /* XP2 assembly
    0x231ce30: mov    rax,QWORD PTR [rdi+0x8]
    0x231ce34: ret
    */
    throw "TODO: reconstruct 0x231ce30";
}
// XP2 pending 0x22e4c30
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map_XP2>::size() const {
    /* XP2 assembly
    0x22e4c30: mov    rax,QWORD PTR [rdi+0x8]
    0x22e4c34: sub    rax,QWORD PTR [rdi]
    0x22e4c37: shr    rax,0x3
    0x22e4c3b: ret
    */
    throw "TODO: reconstruct 0x22e4c30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>
// XP2 pending 0x2246ef0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246ef0: xorps  xmm0,xmm0
    0x2246ef3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246ef7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2246efb: movups XMMWORD PTR [rdi],xmm0
    0x2246efe: ret
    */
    throw "TODO: reconstruct 0x2246ef0";
}
// XP2 pending 0x2248a30
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2248a30: push   rbx
    0x2248a31: mov    rbx,rdi
    0x2248a34: call   1e04190 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>::clear()@plt>
    0x2248a39: lea    rdi,[rbx+0x18]
    0x2248a3d: call   1eb7f50 <std::__1::__vector_base<GameCore::Definition::MinorCivBonus*, std::__1::allocator<GameCore::Definition::MinorCivBonus*> >::~__vector_base()@plt>
    0x2248a42: mov    rdi,rbx
    0x2248a45: pop    rbx
    0x2248a46: jmp    1eb7f50 <std::__1::__vector_base<GameCore::Definition::MinorCivBonus*, std::__1::allocator<GameCore::Definition::MinorCivBonus*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248a30";
}
// XP2 pending 0x22a2820
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>::clear() {
    /* XP2 assembly
    0x22a2820: push   r15
    0x22a2822: push   r14
    0x22a2824: push   rbx
    0x22a2825: mov    r14,rdi
    0x22a2828: mov    rbx,QWORD PTR [r14]
    0x22a282b: mov    r15,QWORD PTR [r14+0x8]
    0x22a282f: cmp    rbx,r15
    0x22a2832: je     22a2857
    0x22a2834: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a2840: mov    rdi,QWORD PTR [rbx]
    0x22a2843: test   rdi,rdi
    0x22a2846: je     22a284e
    0x22a2848: mov    rax,QWORD PTR [rdi]
    0x22a284b: call   QWORD PTR [rax+0x8]
    0x22a284e: add    rbx,0x8
    0x22a2852: cmp    r15,rbx
    0x22a2855: jne    22a2840
    0x22a2857: mov    rax,QWORD PTR [r14]
    0x22a285a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a285e: mov    QWORD PTR [r14+0x8],rax
    0x22a2862: mov    QWORD PTR [r14+0x20],rcx
    0x22a2866: pop    rbx
    0x22a2867: pop    r14
    0x22a2869: pop    r15
    0x22a286b: ret
    */
    throw "TODO: reconstruct 0x22a2820";
}
// XP2 pending 0x22e5c50
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22e5c50: push   r14
    0x22e5c52: push   rbx
    0x22e5c53: push   rax
    0x22e5c54: mov    rbx,rdi
    0x22e5c57: mov    r14d,esi
    0x22e5c5a: mov    rsi,r14
    0x22e5c5d: call   1e01ce0 <std::__1::vector<GameCore::Definition::MinorCivBonus*, std::__1::allocator<GameCore::Definition::MinorCivBonus*> >::reserve(unsigned long)@plt>
    0x22e5c62: add    rbx,0x18
    0x22e5c66: mov    rdi,rbx
    0x22e5c69: mov    rsi,r14
    0x22e5c6c: add    rsp,0x8
    0x22e5c70: pop    rbx
    0x22e5c71: pop    r14
    0x22e5c73: jmp    1e01ce0 <std::__1::vector<GameCore::Definition::MinorCivBonus*, std::__1::allocator<GameCore::Definition::MinorCivBonus*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22e5c50";
}
// XP2 pending 0x22e5c90
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>::push_back(GameCore::Definition::MinorCivBonus * value) {
    /* XP2 assembly
    0x22e5c90: push   r14
    0x22e5c92: push   rbx
    0x22e5c93: push   rax
    0x22e5c94: mov    rbx,rdi
    0x22e5c97: mov    QWORD PTR [rsp],rsi
    0x22e5c9b: test   rsi,rsi
    0x22e5c9e: je     22e5ce8
    0x22e5ca0: mov    rax,QWORD PTR [rbx+0x8]
    0x22e5ca4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22e5ca8: jae    22e5cb8
    0x22e5caa: mov    rcx,QWORD PTR [rsp]
    0x22e5cae: mov    QWORD PTR [rax],rcx
    0x22e5cb1: add    QWORD PTR [rbx+0x8],0x8
    0x22e5cb6: jmp    22e5cc3
    0x22e5cb8: mov    rsi,rsp
    0x22e5cbb: mov    rdi,rbx
    0x22e5cbe: call   1e23e70 <void std::__1::vector<GameCore::Definition::MinorCivBonus*, std::__1::allocator<GameCore::Definition::MinorCivBonus*> >::__emplace_back_slow_path<GameCore::Definition::MinorCivBonus*&>(GameCore::Definition::MinorCivBonus*&)@plt>
    0x22e5cc3: mov    rdi,QWORD PTR [rbx+0x18]
    0x22e5cc7: mov    rsi,QWORD PTR [rbx+0x20]
    0x22e5ccb: lea    rbx,[rbx+0x18]
    0x22e5ccf: mov    r14,rsp
    0x22e5cd2: mov    rdx,r14
    0x22e5cd5: call   1f756e0 <std::__1::__wrap_iter<GameCore::Definition::MinorCivBonus**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::MinorCivBonus**>, GameCore::Definition::MinorCivBonus*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>::push_back(GameCore::Definition::MinorCivBonus*)::{lambda(GameCore::Definition::MinorCivBonus const*, GameCore::Definition::MinorCivBonus const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::MinorCivBonus**>, std::__1::__wrap_iter<GameCore::Definition::MinorCivBonus**>, GameCore::Definition::MinorCivBonus* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>::push_back(GameCore::Definition::MinorCivBonus*)::{lambda(GameCore::Definition::MinorCivBonus const*, GameCore::Definition::MinorCivBonus const*)#1})@plt>
    0x22e5cda: mov    rdi,rbx
    0x22e5cdd: mov    rsi,rax
    0x22e5ce0: mov    rdx,r14
    0x22e5ce3: call   1ecfec0 <std::__1::__wrap_iter<GameCore::Definition::MinorCivBonus**> std::__1::vector<GameCore::Definition::MinorCivBonus*, std::__1::allocator<GameCore::Definition::MinorCivBonus*> >::emplace<GameCore::Definition::MinorCivBonus*&>(std::__1::__wrap_iter<GameCore::Definition::MinorCivBonus* const*>, GameCore::Definition::MinorCivBonus*&)@plt>
    0x22e5ce8: add    rsp,0x8
    0x22e5cec: pop    rbx
    0x22e5ced: pop    r14
    0x22e5cef: ret
    */
    throw "TODO: reconstruct 0x22e5c90";
}
// XP2 pending 0x231cee0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>::begin() {
    /* XP2 assembly
    0x231cee0: mov    rax,QWORD PTR [rdi]
    0x231cee3: ret
    */
    throw "TODO: reconstruct 0x231cee0";
}
// XP2 pending 0x2604720
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>::begin() const {
    /* XP2 assembly
    0x2604720: mov    rax,QWORD PTR [rdi]
    0x2604723: ret
    */
    throw "TODO: reconstruct 0x2604720";
}
// XP2 pending 0x231cef0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>::end() {
    /* XP2 assembly
    0x231cef0: mov    rax,QWORD PTR [rdi+0x8]
    0x231cef4: ret
    */
    throw "TODO: reconstruct 0x231cef0";
}
// XP2 pending 0x2604730
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>::end() const {
    /* XP2 assembly
    0x2604730: mov    rax,QWORD PTR [rdi+0x8]
    0x2604734: ret
    */
    throw "TODO: reconstruct 0x2604730";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>
// XP2 pending 0x2246f00
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246f00: xorps  xmm0,xmm0
    0x2246f03: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246f07: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2246f0b: movups XMMWORD PTR [rdi],xmm0
    0x2246f0e: ret
    */
    throw "TODO: reconstruct 0x2246f00";
}
// XP2 pending 0x2248a10
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2248a10: push   rbx
    0x2248a11: mov    rbx,rdi
    0x2248a14: call   1ea0b80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::clear()@plt>
    0x2248a19: lea    rdi,[rbx+0x18]
    0x2248a1d: call   1edc990 <std::__1::__vector_base<GameCore::Definition::Moment*, std::__1::allocator<GameCore::Definition::Moment*> >::~__vector_base()@plt>
    0x2248a22: mov    rdi,rbx
    0x2248a25: pop    rbx
    0x2248a26: jmp    1edc990 <std::__1::__vector_base<GameCore::Definition::Moment*, std::__1::allocator<GameCore::Definition::Moment*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248a10";
}
// XP2 pending 0x22a2890
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::clear() {
    /* XP2 assembly
    0x22a2890: push   r15
    0x22a2892: push   r14
    0x22a2894: push   rbx
    0x22a2895: mov    r14,rdi
    0x22a2898: mov    rbx,QWORD PTR [r14]
    0x22a289b: mov    r15,QWORD PTR [r14+0x8]
    0x22a289f: cmp    rbx,r15
    0x22a28a2: je     22a28c7
    0x22a28a4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a28b0: mov    rdi,QWORD PTR [rbx]
    0x22a28b3: test   rdi,rdi
    0x22a28b6: je     22a28be
    0x22a28b8: mov    rax,QWORD PTR [rdi]
    0x22a28bb: call   QWORD PTR [rax+0x8]
    0x22a28be: add    rbx,0x8
    0x22a28c2: cmp    r15,rbx
    0x22a28c5: jne    22a28b0
    0x22a28c7: mov    rax,QWORD PTR [r14]
    0x22a28ca: mov    rcx,QWORD PTR [r14+0x18]
    0x22a28ce: mov    QWORD PTR [r14+0x8],rax
    0x22a28d2: mov    QWORD PTR [r14+0x20],rcx
    0x22a28d6: pop    rbx
    0x22a28d7: pop    r14
    0x22a28d9: pop    r15
    0x22a28db: ret
    */
    throw "TODO: reconstruct 0x22a2890";
}
// XP2 pending 0x22e6460
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22e6460: push   r14
    0x22e6462: push   rbx
    0x22e6463: push   rax
    0x22e6464: mov    rbx,rdi
    0x22e6467: mov    r14d,esi
    0x22e646a: mov    rsi,r14
    0x22e646d: call   1e054a0 <std::__1::vector<GameCore::Definition::Moment*, std::__1::allocator<GameCore::Definition::Moment*> >::reserve(unsigned long)@plt>
    0x22e6472: add    rbx,0x18
    0x22e6476: mov    rdi,rbx
    0x22e6479: mov    rsi,r14
    0x22e647c: add    rsp,0x8
    0x22e6480: pop    rbx
    0x22e6481: pop    r14
    0x22e6483: jmp    1e054a0 <std::__1::vector<GameCore::Definition::Moment*, std::__1::allocator<GameCore::Definition::Moment*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22e6460";
}
// XP2 pending 0x22e64b0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::push_back(GameCore::Definition::Moment * value) {
    /* XP2 assembly
    0x22e64b0: push   r14
    0x22e64b2: push   rbx
    0x22e64b3: push   rax
    0x22e64b4: mov    rbx,rdi
    0x22e64b7: mov    QWORD PTR [rsp],rsi
    0x22e64bb: test   rsi,rsi
    0x22e64be: je     22e6508
    0x22e64c0: mov    rax,QWORD PTR [rbx+0x8]
    0x22e64c4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22e64c8: jae    22e64d8
    0x22e64ca: mov    rcx,QWORD PTR [rsp]
    0x22e64ce: mov    QWORD PTR [rax],rcx
    0x22e64d1: add    QWORD PTR [rbx+0x8],0x8
    0x22e64d6: jmp    22e64e3
    0x22e64d8: mov    rsi,rsp
    0x22e64db: mov    rdi,rbx
    0x22e64de: call   1e8ddc0 <void std::__1::vector<GameCore::Definition::Moment*, std::__1::allocator<GameCore::Definition::Moment*> >::__emplace_back_slow_path<GameCore::Definition::Moment*&>(GameCore::Definition::Moment*&)@plt>
    0x22e64e3: mov    rdi,QWORD PTR [rbx+0x18]
    0x22e64e7: mov    rsi,QWORD PTR [rbx+0x20]
    0x22e64eb: lea    rbx,[rbx+0x18]
    0x22e64ef: mov    r14,rsp
    0x22e64f2: mov    rdx,r14
    0x22e64f5: call   1e2aa60 <std::__1::__wrap_iter<GameCore::Definition::Moment**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Moment**>, GameCore::Definition::Moment*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::push_back(GameCore::Definition::Moment*)::{lambda(GameCore::Definition::Moment const*, GameCore::Definition::Moment const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Moment**>, std::__1::__wrap_iter<GameCore::Definition::Moment**>, GameCore::Definition::Moment* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::push_back(GameCore::Definition::Moment*)::{lambda(GameCore::Definition::Moment const*, GameCore::Definition::Moment const*)#1})@plt>
    0x22e64fa: mov    rdi,rbx
    0x22e64fd: mov    rsi,rax
    0x22e6500: mov    rdx,r14
    0x22e6503: call   1fb5460 <std::__1::__wrap_iter<GameCore::Definition::Moment**> std::__1::vector<GameCore::Definition::Moment*, std::__1::allocator<GameCore::Definition::Moment*> >::emplace<GameCore::Definition::Moment*&>(std::__1::__wrap_iter<GameCore::Definition::Moment* const*>, GameCore::Definition::Moment*&)@plt>
    0x22e6508: add    rsp,0x8
    0x22e650c: pop    rbx
    0x22e650d: pop    r14
    0x22e650f: ret
    */
    throw "TODO: reconstruct 0x22e64b0";
}
// XP2 pending 0x2299d10
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::begin() {
    /* XP2 assembly
    0x2299d10: mov    rax,QWORD PTR [rdi]
    0x2299d13: ret
    */
    throw "TODO: reconstruct 0x2299d10";
}
// XP2 pending 0x2299d20
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::end() {
    /* XP2 assembly
    0x2299d20: mov    rax,QWORD PTR [rdi+0x8]
    0x2299d24: ret
    */
    throw "TODO: reconstruct 0x2299d20";
}
// XP2 pending 0x295be70
const GameCore::Definition::Moment * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::At(uint32_t index) const {
    /* XP2 assembly
    0x295be70: mov    eax,esi
    0x295be72: mov    rcx,QWORD PTR [rdi+0x8]
    0x295be76: sub    rcx,QWORD PTR [rdi]
    0x295be79: sar    rcx,0x3
    0x295be7d: cmp    rcx,rax
    0x295be80: jbe    295be8a
    0x295be82: mov    rcx,QWORD PTR [rdi]
    0x295be85: mov    rax,QWORD PTR [rcx+rax*8]
    0x295be89: ret
    0x295be8a: xor    eax,eax
    0x295be8c: ret
    */
    throw "TODO: reconstruct 0x295be70";
}
// XP2 pending 0x22e64a0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::size() const {
    /* XP2 assembly
    0x22e64a0: mov    rax,QWORD PTR [rdi+0x8]
    0x22e64a4: sub    rax,QWORD PTR [rdi]
    0x22e64a7: shr    rax,0x3
    0x22e64ab: ret
    */
    throw "TODO: reconstruct 0x22e64a0";
}
// XP2 pending 0x295be60
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::GetCount() const {
    /* XP2 assembly
    0x295be60: jmp    1e7e1f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::size() const@plt>
    */
    throw "TODO: reconstruct 0x295be60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentDataType>
// XP2 pending 0x2246f10
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentDataType>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246f10: xorps  xmm0,xmm0
    0x2246f13: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246f17: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2246f1b: movups XMMWORD PTR [rdi],xmm0
    0x2246f1e: ret
    */
    throw "TODO: reconstruct 0x2246f10";
}
// XP2 pending 0x22489f0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentDataType>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22489f0: push   rbx
    0x22489f1: mov    rbx,rdi
    0x22489f4: call   1f05e30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentDataType>::clear()@plt>
    0x22489f9: lea    rdi,[rbx+0x18]
    0x22489fd: call   1fa3b30 <std::__1::__vector_base<GameCore::Definition::MomentDataType*, std::__1::allocator<GameCore::Definition::MomentDataType*> >::~__vector_base()@plt>
    0x2248a02: mov    rdi,rbx
    0x2248a05: pop    rbx
    0x2248a06: jmp    1fa3b30 <std::__1::__vector_base<GameCore::Definition::MomentDataType*, std::__1::allocator<GameCore::Definition::MomentDataType*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x22489f0";
}
// XP2 pending 0x22a2900
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentDataType>::clear() {
    /* XP2 assembly
    0x22a2900: push   r15
    0x22a2902: push   r14
    0x22a2904: push   rbx
    0x22a2905: mov    r14,rdi
    0x22a2908: mov    rbx,QWORD PTR [r14]
    0x22a290b: mov    r15,QWORD PTR [r14+0x8]
    0x22a290f: cmp    rbx,r15
    0x22a2912: je     22a2937
    0x22a2914: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a2920: mov    rdi,QWORD PTR [rbx]
    0x22a2923: test   rdi,rdi
    0x22a2926: je     22a292e
    0x22a2928: mov    rax,QWORD PTR [rdi]
    0x22a292b: call   QWORD PTR [rax+0x8]
    0x22a292e: add    rbx,0x8
    0x22a2932: cmp    r15,rbx
    0x22a2935: jne    22a2920
    0x22a2937: mov    rax,QWORD PTR [r14]
    0x22a293a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a293e: mov    QWORD PTR [r14+0x8],rax
    0x22a2942: mov    QWORD PTR [r14+0x20],rcx
    0x22a2946: pop    rbx
    0x22a2947: pop    r14
    0x22a2949: pop    r15
    0x22a294b: ret
    */
    throw "TODO: reconstruct 0x22a2900";
}
// XP2 pending 0x22e6c90
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentDataType>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22e6c90: push   r14
    0x22e6c92: push   rbx
    0x22e6c93: push   rax
    0x22e6c94: mov    rbx,rdi
    0x22e6c97: mov    r14d,esi
    0x22e6c9a: mov    rsi,r14
    0x22e6c9d: call   1f67040 <std::__1::vector<GameCore::Definition::MomentDataType*, std::__1::allocator<GameCore::Definition::MomentDataType*> >::reserve(unsigned long)@plt>
    0x22e6ca2: add    rbx,0x18
    0x22e6ca6: mov    rdi,rbx
    0x22e6ca9: mov    rsi,r14
    0x22e6cac: add    rsp,0x8
    0x22e6cb0: pop    rbx
    0x22e6cb1: pop    r14
    0x22e6cb3: jmp    1f67040 <std::__1::vector<GameCore::Definition::MomentDataType*, std::__1::allocator<GameCore::Definition::MomentDataType*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22e6c90";
}
// XP2 pending 0x22e6ce0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentDataType>::push_back(GameCore::Definition::MomentDataType * value) {
    /* XP2 assembly
    0x22e6ce0: push   r14
    0x22e6ce2: push   rbx
    0x22e6ce3: push   rax
    0x22e6ce4: mov    rbx,rdi
    0x22e6ce7: mov    QWORD PTR [rsp],rsi
    0x22e6ceb: test   rsi,rsi
    0x22e6cee: je     22e6d38
    0x22e6cf0: mov    rax,QWORD PTR [rbx+0x8]
    0x22e6cf4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22e6cf8: jae    22e6d08
    0x22e6cfa: mov    rcx,QWORD PTR [rsp]
    0x22e6cfe: mov    QWORD PTR [rax],rcx
    0x22e6d01: add    QWORD PTR [rbx+0x8],0x8
    0x22e6d06: jmp    22e6d13
    0x22e6d08: mov    rsi,rsp
    0x22e6d0b: mov    rdi,rbx
    0x22e6d0e: call   1f75a40 <void std::__1::vector<GameCore::Definition::MomentDataType*, std::__1::allocator<GameCore::Definition::MomentDataType*> >::__emplace_back_slow_path<GameCore::Definition::MomentDataType*&>(GameCore::Definition::MomentDataType*&)@plt>
    0x22e6d13: mov    rdi,QWORD PTR [rbx+0x18]
    0x22e6d17: mov    rsi,QWORD PTR [rbx+0x20]
    0x22e6d1b: lea    rbx,[rbx+0x18]
    0x22e6d1f: mov    r14,rsp
    0x22e6d22: mov    rdx,r14
    0x22e6d25: call   1f87ca0 <std::__1::__wrap_iter<GameCore::Definition::MomentDataType**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::MomentDataType**>, GameCore::Definition::MomentDataType*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentDataType>::push_back(GameCore::Definition::MomentDataType*)::{lambda(GameCore::Definition::MomentDataType const*, GameCore::Definition::MomentDataType const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::MomentDataType**>, std::__1::__wrap_iter<GameCore::Definition::MomentDataType**>, GameCore::Definition::MomentDataType* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentDataType>::push_back(GameCore::Definition::MomentDataType*)::{lambda(GameCore::Definition::MomentDataType const*, GameCore::Definition::MomentDataType const*)#1})@plt>
    0x22e6d2a: mov    rdi,rbx
    0x22e6d2d: mov    rsi,rax
    0x22e6d30: mov    rdx,r14
    0x22e6d33: call   1e488a0 <std::__1::__wrap_iter<GameCore::Definition::MomentDataType**> std::__1::vector<GameCore::Definition::MomentDataType*, std::__1::allocator<GameCore::Definition::MomentDataType*> >::emplace<GameCore::Definition::MomentDataType*&>(std::__1::__wrap_iter<GameCore::Definition::MomentDataType* const*>, GameCore::Definition::MomentDataType*&)@plt>
    0x22e6d38: add    rsp,0x8
    0x22e6d3c: pop    rbx
    0x22e6d3d: pop    r14
    0x22e6d3f: ret
    */
    throw "TODO: reconstruct 0x22e6ce0";
}
// XP2 pending 0x231cf80
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentDataType>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentDataType>::begin() {
    /* XP2 assembly
    0x231cf80: mov    rax,QWORD PTR [rdi]
    0x231cf83: ret
    */
    throw "TODO: reconstruct 0x231cf80";
}
// XP2 pending 0x231cf90
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentDataType>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentDataType>::end() {
    /* XP2 assembly
    0x231cf90: mov    rax,QWORD PTR [rdi+0x8]
    0x231cf94: ret
    */
    throw "TODO: reconstruct 0x231cf90";
}
// XP2 pending 0x22e6cd0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentDataType>::size() const {
    /* XP2 assembly
    0x22e6cd0: mov    rax,QWORD PTR [rdi+0x8]
    0x22e6cd4: sub    rax,QWORD PTR [rdi]
    0x22e6cd7: shr    rax,0x3
    0x22e6cdb: ret
    */
    throw "TODO: reconstruct 0x22e6cd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentIllustrationType>
// XP2 pending 0x2246f30
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentIllustrationType>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246f30: xorps  xmm0,xmm0
    0x2246f33: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246f37: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2246f3b: movups XMMWORD PTR [rdi],xmm0
    0x2246f3e: ret
    */
    throw "TODO: reconstruct 0x2246f30";
}
// XP2 pending 0x22489b0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentIllustrationType>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22489b0: push   rbx
    0x22489b1: mov    rbx,rdi
    0x22489b4: call   1eb88a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentIllustrationType>::clear()@plt>
    0x22489b9: lea    rdi,[rbx+0x18]
    0x22489bd: call   1ee8fb0 <std::__1::__vector_base<GameCore::Definition::MomentIllustrationType*, std::__1::allocator<GameCore::Definition::MomentIllustrationType*> >::~__vector_base()@plt>
    0x22489c2: mov    rdi,rbx
    0x22489c5: pop    rbx
    0x22489c6: jmp    1ee8fb0 <std::__1::__vector_base<GameCore::Definition::MomentIllustrationType*, std::__1::allocator<GameCore::Definition::MomentIllustrationType*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x22489b0";
}
// XP2 pending 0x22a29e0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentIllustrationType>::clear() {
    /* XP2 assembly
    0x22a29e0: push   r15
    0x22a29e2: push   r14
    0x22a29e4: push   rbx
    0x22a29e5: mov    r14,rdi
    0x22a29e8: mov    rbx,QWORD PTR [r14]
    0x22a29eb: mov    r15,QWORD PTR [r14+0x8]
    0x22a29ef: cmp    rbx,r15
    0x22a29f2: je     22a2a17
    0x22a29f4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a2a00: mov    rdi,QWORD PTR [rbx]
    0x22a2a03: test   rdi,rdi
    0x22a2a06: je     22a2a0e
    0x22a2a08: mov    rax,QWORD PTR [rdi]
    0x22a2a0b: call   QWORD PTR [rax+0x8]
    0x22a2a0e: add    rbx,0x8
    0x22a2a12: cmp    r15,rbx
    0x22a2a15: jne    22a2a00
    0x22a2a17: mov    rax,QWORD PTR [r14]
    0x22a2a1a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a2a1e: mov    QWORD PTR [r14+0x8],rax
    0x22a2a22: mov    QWORD PTR [r14+0x20],rcx
    0x22a2a26: pop    rbx
    0x22a2a27: pop    r14
    0x22a2a29: pop    r15
    0x22a2a2b: ret
    */
    throw "TODO: reconstruct 0x22a29e0";
}
// XP2 pending 0x22e77c0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentIllustrationType>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22e77c0: push   r14
    0x22e77c2: push   rbx
    0x22e77c3: push   rax
    0x22e77c4: mov    rbx,rdi
    0x22e77c7: mov    r14d,esi
    0x22e77ca: mov    rsi,r14
    0x22e77cd: call   1e77410 <std::__1::vector<GameCore::Definition::MomentIllustrationType*, std::__1::allocator<GameCore::Definition::MomentIllustrationType*> >::reserve(unsigned long)@plt>
    0x22e77d2: add    rbx,0x18
    0x22e77d6: mov    rdi,rbx
    0x22e77d9: mov    rsi,r14
    0x22e77dc: add    rsp,0x8
    0x22e77e0: pop    rbx
    0x22e77e1: pop    r14
    0x22e77e3: jmp    1e77410 <std::__1::vector<GameCore::Definition::MomentIllustrationType*, std::__1::allocator<GameCore::Definition::MomentIllustrationType*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22e77c0";
}
// XP2 pending 0x22e7810
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentIllustrationType>::push_back(GameCore::Definition::MomentIllustrationType * value) {
    /* XP2 assembly
    0x22e7810: push   r14
    0x22e7812: push   rbx
    0x22e7813: push   rax
    0x22e7814: mov    rbx,rdi
    0x22e7817: mov    QWORD PTR [rsp],rsi
    0x22e781b: test   rsi,rsi
    0x22e781e: je     22e7868
    0x22e7820: mov    rax,QWORD PTR [rbx+0x8]
    0x22e7824: cmp    rax,QWORD PTR [rbx+0x10]
    0x22e7828: jae    22e7838
    0x22e782a: mov    rcx,QWORD PTR [rsp]
    0x22e782e: mov    QWORD PTR [rax],rcx
    0x22e7831: add    QWORD PTR [rbx+0x8],0x8
    0x22e7836: jmp    22e7843
    0x22e7838: mov    rsi,rsp
    0x22e783b: mov    rdi,rbx
    0x22e783e: call   1f20050 <void std::__1::vector<GameCore::Definition::MomentIllustrationType*, std::__1::allocator<GameCore::Definition::MomentIllustrationType*> >::__emplace_back_slow_path<GameCore::Definition::MomentIllustrationType*&>(GameCore::Definition::MomentIllustrationType*&)@plt>
    0x22e7843: mov    rdi,QWORD PTR [rbx+0x18]
    0x22e7847: mov    rsi,QWORD PTR [rbx+0x20]
    0x22e784b: lea    rbx,[rbx+0x18]
    0x22e784f: mov    r14,rsp
    0x22e7852: mov    rdx,r14
    0x22e7855: call   1e23fb0 <std::__1::__wrap_iter<GameCore::Definition::MomentIllustrationType**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::MomentIllustrationType**>, GameCore::Definition::MomentIllustrationType*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentIllustrationType>::push_back(GameCore::Definition::MomentIllustrationType*)::{lambda(GameCore::Definition::MomentIllustrationType const*, GameCore::Definition::MomentIllustrationType const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::MomentIllustrationType**>, std::__1::__wrap_iter<GameCore::Definition::MomentIllustrationType**>, GameCore::Definition::MomentIllustrationType* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentIllustrationType>::push_back(GameCore::Definition::MomentIllustrationType*)::{lambda(GameCore::Definition::MomentIllustrationType const*, GameCore::Definition::MomentIllustrationType const*)#1})@plt>
    0x22e785a: mov    rdi,rbx
    0x22e785d: mov    rsi,rax
    0x22e7860: mov    rdx,r14
    0x22e7863: call   1e1b1f0 <std::__1::__wrap_iter<GameCore::Definition::MomentIllustrationType**> std::__1::vector<GameCore::Definition::MomentIllustrationType*, std::__1::allocator<GameCore::Definition::MomentIllustrationType*> >::emplace<GameCore::Definition::MomentIllustrationType*&>(std::__1::__wrap_iter<GameCore::Definition::MomentIllustrationType* const*>, GameCore::Definition::MomentIllustrationType*&)@plt>
    0x22e7868: add    rsp,0x8
    0x22e786c: pop    rbx
    0x22e786d: pop    r14
    0x22e786f: ret
    */
    throw "TODO: reconstruct 0x22e7810";
}
// XP2 pending 0x231d010
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentIllustrationType>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentIllustrationType>::begin() {
    /* XP2 assembly
    0x231d010: mov    rax,QWORD PTR [rdi]
    0x231d013: ret
    */
    throw "TODO: reconstruct 0x231d010";
}
// XP2 pending 0x231d020
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentIllustrationType>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentIllustrationType>::end() {
    /* XP2 assembly
    0x231d020: mov    rax,QWORD PTR [rdi+0x8]
    0x231d024: ret
    */
    throw "TODO: reconstruct 0x231d020";
}
// XP2 pending 0x22e7800
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentIllustrationType>::size() const {
    /* XP2 assembly
    0x22e7800: mov    rax,QWORD PTR [rdi+0x8]
    0x22e7804: sub    rax,QWORD PTR [rdi]
    0x22e7807: shr    rax,0x3
    0x22e780b: ret
    */
    throw "TODO: reconstruct 0x22e7800";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Month>
// XP2 pending 0x2246f40
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Month>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246f40: xorps  xmm0,xmm0
    0x2246f43: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246f47: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2246f4b: movups XMMWORD PTR [rdi],xmm0
    0x2246f4e: ret
    */
    throw "TODO: reconstruct 0x2246f40";
}
// XP2 pending 0x2248990
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Month>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2248990: push   rbx
    0x2248991: mov    rbx,rdi
    0x2248994: call   1f36d10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Month>::clear()@plt>
    0x2248999: lea    rdi,[rbx+0x18]
    0x224899d: call   1e65520 <std::__1::__vector_base<GameCore::Definition::Month*, std::__1::allocator<GameCore::Definition::Month*> >::~__vector_base()@plt>
    0x22489a2: mov    rdi,rbx
    0x22489a5: pop    rbx
    0x22489a6: jmp    1e65520 <std::__1::__vector_base<GameCore::Definition::Month*, std::__1::allocator<GameCore::Definition::Month*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248990";
}
// XP2 pending 0x22a2a50
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Month>::clear() {
    /* XP2 assembly
    0x22a2a50: push   r15
    0x22a2a52: push   r14
    0x22a2a54: push   rbx
    0x22a2a55: mov    r14,rdi
    0x22a2a58: mov    rbx,QWORD PTR [r14]
    0x22a2a5b: mov    r15,QWORD PTR [r14+0x8]
    0x22a2a5f: cmp    rbx,r15
    0x22a2a62: je     22a2a87
    0x22a2a64: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a2a70: mov    rdi,QWORD PTR [rbx]
    0x22a2a73: test   rdi,rdi
    0x22a2a76: je     22a2a7e
    0x22a2a78: mov    rax,QWORD PTR [rdi]
    0x22a2a7b: call   QWORD PTR [rax+0x8]
    0x22a2a7e: add    rbx,0x8
    0x22a2a82: cmp    r15,rbx
    0x22a2a85: jne    22a2a70
    0x22a2a87: mov    rax,QWORD PTR [r14]
    0x22a2a8a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a2a8e: mov    QWORD PTR [r14+0x8],rax
    0x22a2a92: mov    QWORD PTR [r14+0x20],rcx
    0x22a2a96: pop    rbx
    0x22a2a97: pop    r14
    0x22a2a99: pop    r15
    0x22a2a9b: ret
    */
    throw "TODO: reconstruct 0x22a2a50";
}
// XP2 pending 0x22e7ff0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Month>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22e7ff0: push   r14
    0x22e7ff2: push   rbx
    0x22e7ff3: push   rax
    0x22e7ff4: mov    rbx,rdi
    0x22e7ff7: mov    r14d,esi
    0x22e7ffa: mov    rsi,r14
    0x22e7ffd: call   1e698e0 <std::__1::vector<GameCore::Definition::Month*, std::__1::allocator<GameCore::Definition::Month*> >::reserve(unsigned long)@plt>
    0x22e8002: add    rbx,0x18
    0x22e8006: mov    rdi,rbx
    0x22e8009: mov    rsi,r14
    0x22e800c: add    rsp,0x8
    0x22e8010: pop    rbx
    0x22e8011: pop    r14
    0x22e8013: jmp    1e698e0 <std::__1::vector<GameCore::Definition::Month*, std::__1::allocator<GameCore::Definition::Month*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22e7ff0";
}
// XP2 pending 0x22e8040
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Month>::push_back(GameCore::Definition::Month * value) {
    /* XP2 assembly
    0x22e8040: push   r14
    0x22e8042: push   rbx
    0x22e8043: push   rax
    0x22e8044: mov    rbx,rdi
    0x22e8047: mov    QWORD PTR [rsp],rsi
    0x22e804b: test   rsi,rsi
    0x22e804e: je     22e8098
    0x22e8050: mov    rax,QWORD PTR [rbx+0x8]
    0x22e8054: cmp    rax,QWORD PTR [rbx+0x10]
    0x22e8058: jae    22e8068
    0x22e805a: mov    rcx,QWORD PTR [rsp]
    0x22e805e: mov    QWORD PTR [rax],rcx
    0x22e8061: add    QWORD PTR [rbx+0x8],0x8
    0x22e8066: jmp    22e8073
    0x22e8068: mov    rsi,rsp
    0x22e806b: mov    rdi,rbx
    0x22e806e: call   1ebd930 <void std::__1::vector<GameCore::Definition::Month*, std::__1::allocator<GameCore::Definition::Month*> >::__emplace_back_slow_path<GameCore::Definition::Month*&>(GameCore::Definition::Month*&)@plt>
    0x22e8073: mov    rdi,QWORD PTR [rbx+0x18]
    0x22e8077: mov    rsi,QWORD PTR [rbx+0x20]
    0x22e807b: lea    rbx,[rbx+0x18]
    0x22e807f: mov    r14,rsp
    0x22e8082: mov    rdx,r14
    0x22e8085: call   1e74de0 <std::__1::__wrap_iter<GameCore::Definition::Month**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Month**>, GameCore::Definition::Month*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Month>::push_back(GameCore::Definition::Month*)::{lambda(GameCore::Definition::Month const*, GameCore::Definition::Month const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Month**>, std::__1::__wrap_iter<GameCore::Definition::Month**>, GameCore::Definition::Month* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Month>::push_back(GameCore::Definition::Month*)::{lambda(GameCore::Definition::Month const*, GameCore::Definition::Month const*)#1})@plt>
    0x22e808a: mov    rdi,rbx
    0x22e808d: mov    rsi,rax
    0x22e8090: mov    rdx,r14
    0x22e8093: call   1f7dd80 <std::__1::__wrap_iter<GameCore::Definition::Month**> std::__1::vector<GameCore::Definition::Month*, std::__1::allocator<GameCore::Definition::Month*> >::emplace<GameCore::Definition::Month*&>(std::__1::__wrap_iter<GameCore::Definition::Month* const*>, GameCore::Definition::Month*&)@plt>
    0x22e8098: add    rsp,0x8
    0x22e809c: pop    rbx
    0x22e809d: pop    r14
    0x22e809f: ret
    */
    throw "TODO: reconstruct 0x22e8040";
}
// XP2 pending 0x231d070
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Month>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Month>::begin() {
    /* XP2 assembly
    0x231d070: mov    rax,QWORD PTR [rdi]
    0x231d073: ret
    */
    throw "TODO: reconstruct 0x231d070";
}
// XP2 pending 0x231d080
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Month>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Month>::end() {
    /* XP2 assembly
    0x231d080: mov    rax,QWORD PTR [rdi+0x8]
    0x231d084: ret
    */
    throw "TODO: reconstruct 0x231d080";
}
// XP2 pending 0x2965180
const GameCore::Definition::Month * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Month>::At(uint32_t index) const {
    /* XP2 assembly
    0x2965180: mov    eax,esi
    0x2965182: mov    rcx,QWORD PTR [rdi+0x8]
    0x2965186: sub    rcx,QWORD PTR [rdi]
    0x2965189: sar    rcx,0x3
    0x296518d: cmp    rcx,rax
    0x2965190: jbe    296519a
    0x2965192: mov    rcx,QWORD PTR [rdi]
    0x2965195: mov    rax,QWORD PTR [rcx+rax*8]
    0x2965199: ret
    0x296519a: xor    eax,eax
    0x296519c: ret
    */
    throw "TODO: reconstruct 0x2965180";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>
// XP2 pending 0x2246f70
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246f70: xorps  xmm0,xmm0
    0x2246f73: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246f77: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2246f7b: movups XMMWORD PTR [rdi],xmm0
    0x2246f7e: ret
    */
    throw "TODO: reconstruct 0x2246f70";
}
// XP2 pending 0x2248930
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2248930: push   rbx
    0x2248931: mov    rbx,rdi
    0x2248934: call   1f1f900 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>::clear()@plt>
    0x2248939: lea    rdi,[rbx+0x18]
    0x224893d: call   1f2bca0 <std::__1::__vector_base<GameCore::Definition::NamedDesert*, std::__1::allocator<GameCore::Definition::NamedDesert*> >::~__vector_base()@plt>
    0x2248942: mov    rdi,rbx
    0x2248945: pop    rbx
    0x2248946: jmp    1f2bca0 <std::__1::__vector_base<GameCore::Definition::NamedDesert*, std::__1::allocator<GameCore::Definition::NamedDesert*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248930";
}
// XP2 pending 0x22a2ba0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>::clear() {
    /* XP2 assembly
    0x22a2ba0: push   r15
    0x22a2ba2: push   r14
    0x22a2ba4: push   rbx
    0x22a2ba5: mov    r14,rdi
    0x22a2ba8: mov    rbx,QWORD PTR [r14]
    0x22a2bab: mov    r15,QWORD PTR [r14+0x8]
    0x22a2baf: cmp    rbx,r15
    0x22a2bb2: je     22a2bd7
    0x22a2bb4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a2bc0: mov    rdi,QWORD PTR [rbx]
    0x22a2bc3: test   rdi,rdi
    0x22a2bc6: je     22a2bce
    0x22a2bc8: mov    rax,QWORD PTR [rdi]
    0x22a2bcb: call   QWORD PTR [rax+0x8]
    0x22a2bce: add    rbx,0x8
    0x22a2bd2: cmp    r15,rbx
    0x22a2bd5: jne    22a2bc0
    0x22a2bd7: mov    rax,QWORD PTR [r14]
    0x22a2bda: mov    rcx,QWORD PTR [r14+0x18]
    0x22a2bde: mov    QWORD PTR [r14+0x8],rax
    0x22a2be2: mov    QWORD PTR [r14+0x20],rcx
    0x22a2be6: pop    rbx
    0x22a2be7: pop    r14
    0x22a2be9: pop    r15
    0x22a2beb: ret
    */
    throw "TODO: reconstruct 0x22a2ba0";
}
// XP2 pending 0x22e8e20
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22e8e20: push   r14
    0x22e8e22: push   rbx
    0x22e8e23: push   rax
    0x22e8e24: mov    rbx,rdi
    0x22e8e27: mov    r14d,esi
    0x22e8e2a: mov    rsi,r14
    0x22e8e2d: call   1e4c540 <std::__1::vector<GameCore::Definition::NamedDesert*, std::__1::allocator<GameCore::Definition::NamedDesert*> >::reserve(unsigned long)@plt>
    0x22e8e32: add    rbx,0x18
    0x22e8e36: mov    rdi,rbx
    0x22e8e39: mov    rsi,r14
    0x22e8e3c: add    rsp,0x8
    0x22e8e40: pop    rbx
    0x22e8e41: pop    r14
    0x22e8e43: jmp    1e4c540 <std::__1::vector<GameCore::Definition::NamedDesert*, std::__1::allocator<GameCore::Definition::NamedDesert*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22e8e20";
}
// XP2 pending 0x22e8e70
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>::push_back(GameCore::Definition::NamedDesert * value) {
    /* XP2 assembly
    0x22e8e70: push   r14
    0x22e8e72: push   rbx
    0x22e8e73: push   rax
    0x22e8e74: mov    rbx,rdi
    0x22e8e77: mov    QWORD PTR [rsp],rsi
    0x22e8e7b: test   rsi,rsi
    0x22e8e7e: je     22e8ec8
    0x22e8e80: mov    rax,QWORD PTR [rbx+0x8]
    0x22e8e84: cmp    rax,QWORD PTR [rbx+0x10]
    0x22e8e88: jae    22e8e98
    0x22e8e8a: mov    rcx,QWORD PTR [rsp]
    0x22e8e8e: mov    QWORD PTR [rax],rcx
    0x22e8e91: add    QWORD PTR [rbx+0x8],0x8
    0x22e8e96: jmp    22e8ea3
    0x22e8e98: mov    rsi,rsp
    0x22e8e9b: mov    rdi,rbx
    0x22e8e9e: call   1f69d40 <void std::__1::vector<GameCore::Definition::NamedDesert*, std::__1::allocator<GameCore::Definition::NamedDesert*> >::__emplace_back_slow_path<GameCore::Definition::NamedDesert*&>(GameCore::Definition::NamedDesert*&)@plt>
    0x22e8ea3: mov    rdi,QWORD PTR [rbx+0x18]
    0x22e8ea7: mov    rsi,QWORD PTR [rbx+0x20]
    0x22e8eab: lea    rbx,[rbx+0x18]
    0x22e8eaf: mov    r14,rsp
    0x22e8eb2: mov    rdx,r14
    0x22e8eb5: call   1f64af0 <std::__1::__wrap_iter<GameCore::Definition::NamedDesert**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::NamedDesert**>, GameCore::Definition::NamedDesert*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>::push_back(GameCore::Definition::NamedDesert*)::{lambda(GameCore::Definition::NamedDesert const*, GameCore::Definition::NamedDesert const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::NamedDesert**>, std::__1::__wrap_iter<GameCore::Definition::NamedDesert**>, GameCore::Definition::NamedDesert* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>::push_back(GameCore::Definition::NamedDesert*)::{lambda(GameCore::Definition::NamedDesert const*, GameCore::Definition::NamedDesert const*)#1})@plt>
    0x22e8eba: mov    rdi,rbx
    0x22e8ebd: mov    rsi,rax
    0x22e8ec0: mov    rdx,r14
    0x22e8ec3: call   1f73150 <std::__1::__wrap_iter<GameCore::Definition::NamedDesert**> std::__1::vector<GameCore::Definition::NamedDesert*, std::__1::allocator<GameCore::Definition::NamedDesert*> >::emplace<GameCore::Definition::NamedDesert*&>(std::__1::__wrap_iter<GameCore::Definition::NamedDesert* const*>, GameCore::Definition::NamedDesert*&)@plt>
    0x22e8ec8: add    rsp,0x8
    0x22e8ecc: pop    rbx
    0x22e8ecd: pop    r14
    0x22e8ecf: ret
    */
    throw "TODO: reconstruct 0x22e8e70";
}
// XP2 pending 0x2299f00
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>::begin() {
    /* XP2 assembly
    0x2299f00: mov    rax,QWORD PTR [rdi]
    0x2299f03: ret
    */
    throw "TODO: reconstruct 0x2299f00";
}
// XP2 pending 0x2df2ae0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>::begin() const {
    /* XP2 assembly
    0x2df2ae0: mov    rax,QWORD PTR [rdi]
    0x2df2ae3: ret
    */
    throw "TODO: reconstruct 0x2df2ae0";
}
// XP2 pending 0x2299f10
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>::end() {
    /* XP2 assembly
    0x2299f10: mov    rax,QWORD PTR [rdi+0x8]
    0x2299f14: ret
    */
    throw "TODO: reconstruct 0x2299f10";
}
// XP2 pending 0x2df2af0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>::end() const {
    /* XP2 assembly
    0x2df2af0: mov    rax,QWORD PTR [rdi+0x8]
    0x2df2af4: ret
    */
    throw "TODO: reconstruct 0x2df2af0";
}
// XP2 pending 0x295d860
const GameCore::Definition::NamedDesert * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>::At(uint32_t index) const {
    /* XP2 assembly
    0x295d860: mov    eax,esi
    0x295d862: mov    rcx,QWORD PTR [rdi+0x8]
    0x295d866: sub    rcx,QWORD PTR [rdi]
    0x295d869: sar    rcx,0x3
    0x295d86d: cmp    rcx,rax
    0x295d870: jbe    295d87a
    0x295d872: mov    rcx,QWORD PTR [rdi]
    0x295d875: mov    rax,QWORD PTR [rcx+rax*8]
    0x295d879: ret
    0x295d87a: xor    eax,eax
    0x295d87c: ret
    */
    throw "TODO: reconstruct 0x295d860";
}
// XP2 pending 0x2299f90
const GameCore::Definition::NamedDesert * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2299f90: push   rbp
    0x2299f91: push   r15
    0x2299f93: push   r14
    0x2299f95: push   rbx
    0x2299f96: push   rax
    0x2299f97: mov    r15d,esi
    0x2299f9a: mov    rbx,QWORD PTR [rdi]
    0x2299f9d: mov    rbp,QWORD PTR [rdi+0x8]
    0x2299fa1: xor    r14d,r14d
    0x2299fa4: cmp    rbx,rbp
    0x2299fa7: je     2299fcb
    0x2299fa9: nop    DWORD PTR [rax+0x0]
    0x2299fb0: mov    rdi,QWORD PTR [rbx]
    0x2299fb3: call   1ef89d0 <GameCore::Definition::NamedDesert::GetDatabaseRowId() const@plt>
    0x2299fb8: cmp    eax,r15d
    0x2299fbb: je     2299fc8
    0x2299fbd: add    rbx,0x8
    0x2299fc1: cmp    rbp,rbx
    0x2299fc4: jne    2299fb0
    0x2299fc6: jmp    2299fcb
    0x2299fc8: mov    r14,QWORD PTR [rbx]
    0x2299fcb: mov    rax,r14
    0x2299fce: add    rsp,0x8
    0x2299fd2: pop    rbx
    0x2299fd3: pop    r14
    0x2299fd5: pop    r15
    0x2299fd7: pop    rbp
    0x2299fd8: ret
    */
    throw "TODO: reconstruct 0x2299f90";
}
// XP2 pending 0x22e8e60
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>::size() const {
    /* XP2 assembly
    0x22e8e60: mov    rax,QWORD PTR [rdi+0x8]
    0x22e8e64: sub    rax,QWORD PTR [rdi]
    0x22e8e67: shr    rax,0x3
    0x22e8e6b: ret
    */
    throw "TODO: reconstruct 0x22e8e60";
}
// XP2 pending 0x295d850
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>::GetCount() const {
    /* XP2 assembly
    0x295d850: jmp    1e7da30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>::size() const@plt>
    */
    throw "TODO: reconstruct 0x295d850";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake>
// XP2 pending 0x2246f90
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246f90: xorps  xmm0,xmm0
    0x2246f93: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246f97: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2246f9b: movups XMMWORD PTR [rdi],xmm0
    0x2246f9e: ret
    */
    throw "TODO: reconstruct 0x2246f90";
}
// XP2 pending 0x22488f0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22488f0: push   rbx
    0x22488f1: mov    rbx,rdi
    0x22488f4: call   1e67740 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake>::clear()@plt>
    0x22488f9: lea    rdi,[rbx+0x18]
    0x22488fd: call   1ea7600 <std::__1::__vector_base<GameCore::Definition::NamedLake*, std::__1::allocator<GameCore::Definition::NamedLake*> >::~__vector_base()@plt>
    0x2248902: mov    rdi,rbx
    0x2248905: pop    rbx
    0x2248906: jmp    1ea7600 <std::__1::__vector_base<GameCore::Definition::NamedLake*, std::__1::allocator<GameCore::Definition::NamedLake*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x22488f0";
}
// XP2 pending 0x22a2c80
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake>::clear() {
    /* XP2 assembly
    0x22a2c80: push   r15
    0x22a2c82: push   r14
    0x22a2c84: push   rbx
    0x22a2c85: mov    r14,rdi
    0x22a2c88: mov    rbx,QWORD PTR [r14]
    0x22a2c8b: mov    r15,QWORD PTR [r14+0x8]
    0x22a2c8f: cmp    rbx,r15
    0x22a2c92: je     22a2cb7
    0x22a2c94: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a2ca0: mov    rdi,QWORD PTR [rbx]
    0x22a2ca3: test   rdi,rdi
    0x22a2ca6: je     22a2cae
    0x22a2ca8: mov    rax,QWORD PTR [rdi]
    0x22a2cab: call   QWORD PTR [rax+0x8]
    0x22a2cae: add    rbx,0x8
    0x22a2cb2: cmp    r15,rbx
    0x22a2cb5: jne    22a2ca0
    0x22a2cb7: mov    rax,QWORD PTR [r14]
    0x22a2cba: mov    rcx,QWORD PTR [r14+0x18]
    0x22a2cbe: mov    QWORD PTR [r14+0x8],rax
    0x22a2cc2: mov    QWORD PTR [r14+0x20],rcx
    0x22a2cc6: pop    rbx
    0x22a2cc7: pop    r14
    0x22a2cc9: pop    r15
    0x22a2ccb: ret
    */
    throw "TODO: reconstruct 0x22a2c80";
}
// XP2 pending 0x22e9950
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22e9950: push   r14
    0x22e9952: push   rbx
    0x22e9953: push   rax
    0x22e9954: mov    rbx,rdi
    0x22e9957: mov    r14d,esi
    0x22e995a: mov    rsi,r14
    0x22e995d: call   1e8b700 <std::__1::vector<GameCore::Definition::NamedLake*, std::__1::allocator<GameCore::Definition::NamedLake*> >::reserve(unsigned long)@plt>
    0x22e9962: add    rbx,0x18
    0x22e9966: mov    rdi,rbx
    0x22e9969: mov    rsi,r14
    0x22e996c: add    rsp,0x8
    0x22e9970: pop    rbx
    0x22e9971: pop    r14
    0x22e9973: jmp    1e8b700 <std::__1::vector<GameCore::Definition::NamedLake*, std::__1::allocator<GameCore::Definition::NamedLake*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22e9950";
}
// XP2 pending 0x22e99a0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake>::push_back(GameCore::Definition::NamedLake * value) {
    /* XP2 assembly
    0x22e99a0: push   r14
    0x22e99a2: push   rbx
    0x22e99a3: push   rax
    0x22e99a4: mov    rbx,rdi
    0x22e99a7: mov    QWORD PTR [rsp],rsi
    0x22e99ab: test   rsi,rsi
    0x22e99ae: je     22e99f8
    0x22e99b0: mov    rax,QWORD PTR [rbx+0x8]
    0x22e99b4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22e99b8: jae    22e99c8
    0x22e99ba: mov    rcx,QWORD PTR [rsp]
    0x22e99be: mov    QWORD PTR [rax],rcx
    0x22e99c1: add    QWORD PTR [rbx+0x8],0x8
    0x22e99c6: jmp    22e99d3
    0x22e99c8: mov    rsi,rsp
    0x22e99cb: mov    rdi,rbx
    0x22e99ce: call   1e060c0 <void std::__1::vector<GameCore::Definition::NamedLake*, std::__1::allocator<GameCore::Definition::NamedLake*> >::__emplace_back_slow_path<GameCore::Definition::NamedLake*&>(GameCore::Definition::NamedLake*&)@plt>
    0x22e99d3: mov    rdi,QWORD PTR [rbx+0x18]
    0x22e99d7: mov    rsi,QWORD PTR [rbx+0x20]
    0x22e99db: lea    rbx,[rbx+0x18]
    0x22e99df: mov    r14,rsp
    0x22e99e2: mov    rdx,r14
    0x22e99e5: call   1f1fb90 <std::__1::__wrap_iter<GameCore::Definition::NamedLake**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::NamedLake**>, GameCore::Definition::NamedLake*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake>::push_back(GameCore::Definition::NamedLake*)::{lambda(GameCore::Definition::NamedLake const*, GameCore::Definition::NamedLake const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::NamedLake**>, std::__1::__wrap_iter<GameCore::Definition::NamedLake**>, GameCore::Definition::NamedLake* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake>::push_back(GameCore::Definition::NamedLake*)::{lambda(GameCore::Definition::NamedLake const*, GameCore::Definition::NamedLake const*)#1})@plt>
    0x22e99ea: mov    rdi,rbx
    0x22e99ed: mov    rsi,rax
    0x22e99f0: mov    rdx,r14
    0x22e99f3: call   1ef2e80 <std::__1::__wrap_iter<GameCore::Definition::NamedLake**> std::__1::vector<GameCore::Definition::NamedLake*, std::__1::allocator<GameCore::Definition::NamedLake*> >::emplace<GameCore::Definition::NamedLake*&>(std::__1::__wrap_iter<GameCore::Definition::NamedLake* const*>, GameCore::Definition::NamedLake*&)@plt>
    0x22e99f8: add    rsp,0x8
    0x22e99fc: pop    rbx
    0x22e99fd: pop    r14
    0x22e99ff: ret
    */
    throw "TODO: reconstruct 0x22e99a0";
}
// XP2 pending 0x229a010
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake>::begin() {
    /* XP2 assembly
    0x229a010: mov    rax,QWORD PTR [rdi]
    0x229a013: ret
    */
    throw "TODO: reconstruct 0x229a010";
}
// XP2 pending 0x2df2d50
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake>::begin() const {
    /* XP2 assembly
    0x2df2d50: mov    rax,QWORD PTR [rdi]
    0x2df2d53: ret
    */
    throw "TODO: reconstruct 0x2df2d50";
}
// XP2 pending 0x229a020
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake>::end() {
    /* XP2 assembly
    0x229a020: mov    rax,QWORD PTR [rdi+0x8]
    0x229a024: ret
    */
    throw "TODO: reconstruct 0x229a020";
}
// XP2 pending 0x2df2d60
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake>::end() const {
    /* XP2 assembly
    0x2df2d60: mov    rax,QWORD PTR [rdi+0x8]
    0x2df2d64: ret
    */
    throw "TODO: reconstruct 0x2df2d60";
}
// XP2 pending 0x229a0a0
const GameCore::Definition::NamedLake * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x229a0a0: push   rbp
    0x229a0a1: push   r15
    0x229a0a3: push   r14
    0x229a0a5: push   rbx
    0x229a0a6: push   rax
    0x229a0a7: mov    r15d,esi
    0x229a0aa: mov    rbx,QWORD PTR [rdi]
    0x229a0ad: mov    rbp,QWORD PTR [rdi+0x8]
    0x229a0b1: xor    r14d,r14d
    0x229a0b4: cmp    rbx,rbp
    0x229a0b7: je     229a0db
    0x229a0b9: nop    DWORD PTR [rax+0x0]
    0x229a0c0: mov    rdi,QWORD PTR [rbx]
    0x229a0c3: call   1fab240 <GameCore::Definition::NamedLake::GetDatabaseRowId() const@plt>
    0x229a0c8: cmp    eax,r15d
    0x229a0cb: je     229a0d8
    0x229a0cd: add    rbx,0x8
    0x229a0d1: cmp    rbp,rbx
    0x229a0d4: jne    229a0c0
    0x229a0d6: jmp    229a0db
    0x229a0d8: mov    r14,QWORD PTR [rbx]
    0x229a0db: mov    rax,r14
    0x229a0de: add    rsp,0x8
    0x229a0e2: pop    rbx
    0x229a0e3: pop    r14
    0x229a0e5: pop    r15
    0x229a0e7: pop    rbp
    0x229a0e8: ret
    */
    throw "TODO: reconstruct 0x229a0a0";
}
// XP2 pending 0x22e9990
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake>::size() const {
    /* XP2 assembly
    0x22e9990: mov    rax,QWORD PTR [rdi+0x8]
    0x22e9994: sub    rax,QWORD PTR [rdi]
    0x22e9997: shr    rax,0x3
    0x22e999b: ret
    */
    throw "TODO: reconstruct 0x22e9990";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>
// XP2 pending 0x2246fb0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246fb0: xorps  xmm0,xmm0
    0x2246fb3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246fb7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2246fbb: movups XMMWORD PTR [rdi],xmm0
    0x2246fbe: ret
    */
    throw "TODO: reconstruct 0x2246fb0";
}
// XP2 pending 0x22488b0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22488b0: push   rbx
    0x22488b1: mov    rbx,rdi
    0x22488b4: call   1e0acd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>::clear()@plt>
    0x22488b9: lea    rdi,[rbx+0x18]
    0x22488bd: call   1e48280 <std::__1::__vector_base<GameCore::Definition::NamedMountain*, std::__1::allocator<GameCore::Definition::NamedMountain*> >::~__vector_base()@plt>
    0x22488c2: mov    rdi,rbx
    0x22488c5: pop    rbx
    0x22488c6: jmp    1e48280 <std::__1::__vector_base<GameCore::Definition::NamedMountain*, std::__1::allocator<GameCore::Definition::NamedMountain*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x22488b0";
}
// XP2 pending 0x22a2d60
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>::clear() {
    /* XP2 assembly
    0x22a2d60: push   r15
    0x22a2d62: push   r14
    0x22a2d64: push   rbx
    0x22a2d65: mov    r14,rdi
    0x22a2d68: mov    rbx,QWORD PTR [r14]
    0x22a2d6b: mov    r15,QWORD PTR [r14+0x8]
    0x22a2d6f: cmp    rbx,r15
    0x22a2d72: je     22a2d97
    0x22a2d74: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a2d80: mov    rdi,QWORD PTR [rbx]
    0x22a2d83: test   rdi,rdi
    0x22a2d86: je     22a2d8e
    0x22a2d88: mov    rax,QWORD PTR [rdi]
    0x22a2d8b: call   QWORD PTR [rax+0x8]
    0x22a2d8e: add    rbx,0x8
    0x22a2d92: cmp    r15,rbx
    0x22a2d95: jne    22a2d80
    0x22a2d97: mov    rax,QWORD PTR [r14]
    0x22a2d9a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a2d9e: mov    QWORD PTR [r14+0x8],rax
    0x22a2da2: mov    QWORD PTR [r14+0x20],rcx
    0x22a2da6: pop    rbx
    0x22a2da7: pop    r14
    0x22a2da9: pop    r15
    0x22a2dab: ret
    */
    throw "TODO: reconstruct 0x22a2d60";
}
// XP2 pending 0x22ea480
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22ea480: push   r14
    0x22ea482: push   rbx
    0x22ea483: push   rax
    0x22ea484: mov    rbx,rdi
    0x22ea487: mov    r14d,esi
    0x22ea48a: mov    rsi,r14
    0x22ea48d: call   1f153c0 <std::__1::vector<GameCore::Definition::NamedMountain*, std::__1::allocator<GameCore::Definition::NamedMountain*> >::reserve(unsigned long)@plt>
    0x22ea492: add    rbx,0x18
    0x22ea496: mov    rdi,rbx
    0x22ea499: mov    rsi,r14
    0x22ea49c: add    rsp,0x8
    0x22ea4a0: pop    rbx
    0x22ea4a1: pop    r14
    0x22ea4a3: jmp    1f153c0 <std::__1::vector<GameCore::Definition::NamedMountain*, std::__1::allocator<GameCore::Definition::NamedMountain*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22ea480";
}
// XP2 pending 0x22ea4d0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>::push_back(GameCore::Definition::NamedMountain * value) {
    /* XP2 assembly
    0x22ea4d0: push   r14
    0x22ea4d2: push   rbx
    0x22ea4d3: push   rax
    0x22ea4d4: mov    rbx,rdi
    0x22ea4d7: mov    QWORD PTR [rsp],rsi
    0x22ea4db: test   rsi,rsi
    0x22ea4de: je     22ea528
    0x22ea4e0: mov    rax,QWORD PTR [rbx+0x8]
    0x22ea4e4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22ea4e8: jae    22ea4f8
    0x22ea4ea: mov    rcx,QWORD PTR [rsp]
    0x22ea4ee: mov    QWORD PTR [rax],rcx
    0x22ea4f1: add    QWORD PTR [rbx+0x8],0x8
    0x22ea4f6: jmp    22ea503
    0x22ea4f8: mov    rsi,rsp
    0x22ea4fb: mov    rdi,rbx
    0x22ea4fe: call   1e47fc0 <void std::__1::vector<GameCore::Definition::NamedMountain*, std::__1::allocator<GameCore::Definition::NamedMountain*> >::__emplace_back_slow_path<GameCore::Definition::NamedMountain*&>(GameCore::Definition::NamedMountain*&)@plt>
    0x22ea503: mov    rdi,QWORD PTR [rbx+0x18]
    0x22ea507: mov    rsi,QWORD PTR [rbx+0x20]
    0x22ea50b: lea    rbx,[rbx+0x18]
    0x22ea50f: mov    r14,rsp
    0x22ea512: mov    rdx,r14
    0x22ea515: call   1f7f9d0 <std::__1::__wrap_iter<GameCore::Definition::NamedMountain**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::NamedMountain**>, GameCore::Definition::NamedMountain*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>::push_back(GameCore::Definition::NamedMountain*)::{lambda(GameCore::Definition::NamedMountain const*, GameCore::Definition::NamedMountain const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::NamedMountain**>, std::__1::__wrap_iter<GameCore::Definition::NamedMountain**>, GameCore::Definition::NamedMountain* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>::push_back(GameCore::Definition::NamedMountain*)::{lambda(GameCore::Definition::NamedMountain const*, GameCore::Definition::NamedMountain const*)#1})@plt>
    0x22ea51a: mov    rdi,rbx
    0x22ea51d: mov    rsi,rax
    0x22ea520: mov    rdx,r14
    0x22ea523: call   1e67f00 <std::__1::__wrap_iter<GameCore::Definition::NamedMountain**> std::__1::vector<GameCore::Definition::NamedMountain*, std::__1::allocator<GameCore::Definition::NamedMountain*> >::emplace<GameCore::Definition::NamedMountain*&>(std::__1::__wrap_iter<GameCore::Definition::NamedMountain* const*>, GameCore::Definition::NamedMountain*&)@plt>
    0x22ea528: add    rsp,0x8
    0x22ea52c: pop    rbx
    0x22ea52d: pop    r14
    0x22ea52f: ret
    */
    throw "TODO: reconstruct 0x22ea4d0";
}
// XP2 pending 0x229a120
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>::begin() {
    /* XP2 assembly
    0x229a120: mov    rax,QWORD PTR [rdi]
    0x229a123: ret
    */
    throw "TODO: reconstruct 0x229a120";
}
// XP2 pending 0x2df2c10
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>::begin() const {
    /* XP2 assembly
    0x2df2c10: mov    rax,QWORD PTR [rdi]
    0x2df2c13: ret
    */
    throw "TODO: reconstruct 0x2df2c10";
}
// XP2 pending 0x229a130
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>::end() {
    /* XP2 assembly
    0x229a130: mov    rax,QWORD PTR [rdi+0x8]
    0x229a134: ret
    */
    throw "TODO: reconstruct 0x229a130";
}
// XP2 pending 0x2df2c20
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>::end() const {
    /* XP2 assembly
    0x2df2c20: mov    rax,QWORD PTR [rdi+0x8]
    0x2df2c24: ret
    */
    throw "TODO: reconstruct 0x2df2c20";
}
// XP2 pending 0x295da80
const GameCore::Definition::NamedMountain * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>::At(uint32_t index) const {
    /* XP2 assembly
    0x295da80: mov    eax,esi
    0x295da82: mov    rcx,QWORD PTR [rdi+0x8]
    0x295da86: sub    rcx,QWORD PTR [rdi]
    0x295da89: sar    rcx,0x3
    0x295da8d: cmp    rcx,rax
    0x295da90: jbe    295da9a
    0x295da92: mov    rcx,QWORD PTR [rdi]
    0x295da95: mov    rax,QWORD PTR [rcx+rax*8]
    0x295da99: ret
    0x295da9a: xor    eax,eax
    0x295da9c: ret
    */
    throw "TODO: reconstruct 0x295da80";
}
// XP2 pending 0x229a1b0
const GameCore::Definition::NamedMountain * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x229a1b0: push   rbp
    0x229a1b1: push   r15
    0x229a1b3: push   r14
    0x229a1b5: push   rbx
    0x229a1b6: push   rax
    0x229a1b7: mov    r15d,esi
    0x229a1ba: mov    rbx,QWORD PTR [rdi]
    0x229a1bd: mov    rbp,QWORD PTR [rdi+0x8]
    0x229a1c1: xor    r14d,r14d
    0x229a1c4: cmp    rbx,rbp
    0x229a1c7: je     229a1eb
    0x229a1c9: nop    DWORD PTR [rax+0x0]
    0x229a1d0: mov    rdi,QWORD PTR [rbx]
    0x229a1d3: call   1ebca10 <GameCore::Definition::NamedMountain::GetDatabaseRowId() const@plt>
    0x229a1d8: cmp    eax,r15d
    0x229a1db: je     229a1e8
    0x229a1dd: add    rbx,0x8
    0x229a1e1: cmp    rbp,rbx
    0x229a1e4: jne    229a1d0
    0x229a1e6: jmp    229a1eb
    0x229a1e8: mov    r14,QWORD PTR [rbx]
    0x229a1eb: mov    rax,r14
    0x229a1ee: add    rsp,0x8
    0x229a1f2: pop    rbx
    0x229a1f3: pop    r14
    0x229a1f5: pop    r15
    0x229a1f7: pop    rbp
    0x229a1f8: ret
    */
    throw "TODO: reconstruct 0x229a1b0";
}
// XP2 pending 0x22ea4c0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>::size() const {
    /* XP2 assembly
    0x22ea4c0: mov    rax,QWORD PTR [rdi+0x8]
    0x22ea4c4: sub    rax,QWORD PTR [rdi]
    0x22ea4c7: shr    rax,0x3
    0x22ea4cb: ret
    */
    throw "TODO: reconstruct 0x22ea4c0";
}
// XP2 pending 0x295da70
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>::GetCount() const {
    /* XP2 assembly
    0x295da70: jmp    1ebad80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>::size() const@plt>
    */
    throw "TODO: reconstruct 0x295da70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean>
// XP2 pending 0x2246fd0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246fd0: xorps  xmm0,xmm0
    0x2246fd3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246fd7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2246fdb: movups XMMWORD PTR [rdi],xmm0
    0x2246fde: ret
    */
    throw "TODO: reconstruct 0x2246fd0";
}
// XP2 pending 0x2248870
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2248870: push   rbx
    0x2248871: mov    rbx,rdi
    0x2248874: call   1e9bee0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean>::clear()@plt>
    0x2248879: lea    rdi,[rbx+0x18]
    0x224887d: call   1e20c20 <std::__1::__vector_base<GameCore::Definition::NamedOcean*, std::__1::allocator<GameCore::Definition::NamedOcean*> >::~__vector_base()@plt>
    0x2248882: mov    rdi,rbx
    0x2248885: pop    rbx
    0x2248886: jmp    1e20c20 <std::__1::__vector_base<GameCore::Definition::NamedOcean*, std::__1::allocator<GameCore::Definition::NamedOcean*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248870";
}
// XP2 pending 0x22a2e40
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean>::clear() {
    /* XP2 assembly
    0x22a2e40: push   r15
    0x22a2e42: push   r14
    0x22a2e44: push   rbx
    0x22a2e45: mov    r14,rdi
    0x22a2e48: mov    rbx,QWORD PTR [r14]
    0x22a2e4b: mov    r15,QWORD PTR [r14+0x8]
    0x22a2e4f: cmp    rbx,r15
    0x22a2e52: je     22a2e77
    0x22a2e54: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a2e60: mov    rdi,QWORD PTR [rbx]
    0x22a2e63: test   rdi,rdi
    0x22a2e66: je     22a2e6e
    0x22a2e68: mov    rax,QWORD PTR [rdi]
    0x22a2e6b: call   QWORD PTR [rax+0x8]
    0x22a2e6e: add    rbx,0x8
    0x22a2e72: cmp    r15,rbx
    0x22a2e75: jne    22a2e60
    0x22a2e77: mov    rax,QWORD PTR [r14]
    0x22a2e7a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a2e7e: mov    QWORD PTR [r14+0x8],rax
    0x22a2e82: mov    QWORD PTR [r14+0x20],rcx
    0x22a2e86: pop    rbx
    0x22a2e87: pop    r14
    0x22a2e89: pop    r15
    0x22a2e8b: ret
    */
    throw "TODO: reconstruct 0x22a2e40";
}
// XP2 pending 0x22eafb0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22eafb0: push   r14
    0x22eafb2: push   rbx
    0x22eafb3: push   rax
    0x22eafb4: mov    rbx,rdi
    0x22eafb7: mov    r14d,esi
    0x22eafba: mov    rsi,r14
    0x22eafbd: call   1f56ef0 <std::__1::vector<GameCore::Definition::NamedOcean*, std::__1::allocator<GameCore::Definition::NamedOcean*> >::reserve(unsigned long)@plt>
    0x22eafc2: add    rbx,0x18
    0x22eafc6: mov    rdi,rbx
    0x22eafc9: mov    rsi,r14
    0x22eafcc: add    rsp,0x8
    0x22eafd0: pop    rbx
    0x22eafd1: pop    r14
    0x22eafd3: jmp    1f56ef0 <std::__1::vector<GameCore::Definition::NamedOcean*, std::__1::allocator<GameCore::Definition::NamedOcean*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22eafb0";
}
// XP2 pending 0x22eb000
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean>::push_back(GameCore::Definition::NamedOcean * value) {
    /* XP2 assembly
    0x22eb000: push   r14
    0x22eb002: push   rbx
    0x22eb003: push   rax
    0x22eb004: mov    rbx,rdi
    0x22eb007: mov    QWORD PTR [rsp],rsi
    0x22eb00b: test   rsi,rsi
    0x22eb00e: je     22eb058
    0x22eb010: mov    rax,QWORD PTR [rbx+0x8]
    0x22eb014: cmp    rax,QWORD PTR [rbx+0x10]
    0x22eb018: jae    22eb028
    0x22eb01a: mov    rcx,QWORD PTR [rsp]
    0x22eb01e: mov    QWORD PTR [rax],rcx
    0x22eb021: add    QWORD PTR [rbx+0x8],0x8
    0x22eb026: jmp    22eb033
    0x22eb028: mov    rsi,rsp
    0x22eb02b: mov    rdi,rbx
    0x22eb02e: call   1fb4d10 <void std::__1::vector<GameCore::Definition::NamedOcean*, std::__1::allocator<GameCore::Definition::NamedOcean*> >::__emplace_back_slow_path<GameCore::Definition::NamedOcean*&>(GameCore::Definition::NamedOcean*&)@plt>
    0x22eb033: mov    rdi,QWORD PTR [rbx+0x18]
    0x22eb037: mov    rsi,QWORD PTR [rbx+0x20]
    0x22eb03b: lea    rbx,[rbx+0x18]
    0x22eb03f: mov    r14,rsp
    0x22eb042: mov    rdx,r14
    0x22eb045: call   1e25be0 <std::__1::__wrap_iter<GameCore::Definition::NamedOcean**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::NamedOcean**>, GameCore::Definition::NamedOcean*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean>::push_back(GameCore::Definition::NamedOcean*)::{lambda(GameCore::Definition::NamedOcean const*, GameCore::Definition::NamedOcean const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::NamedOcean**>, std::__1::__wrap_iter<GameCore::Definition::NamedOcean**>, GameCore::Definition::NamedOcean* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean>::push_back(GameCore::Definition::NamedOcean*)::{lambda(GameCore::Definition::NamedOcean const*, GameCore::Definition::NamedOcean const*)#1})@plt>
    0x22eb04a: mov    rdi,rbx
    0x22eb04d: mov    rsi,rax
    0x22eb050: mov    rdx,r14
    0x22eb053: call   1f72200 <std::__1::__wrap_iter<GameCore::Definition::NamedOcean**> std::__1::vector<GameCore::Definition::NamedOcean*, std::__1::allocator<GameCore::Definition::NamedOcean*> >::emplace<GameCore::Definition::NamedOcean*&>(std::__1::__wrap_iter<GameCore::Definition::NamedOcean* const*>, GameCore::Definition::NamedOcean*&)@plt>
    0x22eb058: add    rsp,0x8
    0x22eb05c: pop    rbx
    0x22eb05d: pop    r14
    0x22eb05f: ret
    */
    throw "TODO: reconstruct 0x22eb000";
}
// XP2 pending 0x229a230
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean>::begin() {
    /* XP2 assembly
    0x229a230: mov    rax,QWORD PTR [rdi]
    0x229a233: ret
    */
    throw "TODO: reconstruct 0x229a230";
}
// XP2 pending 0x2df2e90
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean>::begin() const {
    /* XP2 assembly
    0x2df2e90: mov    rax,QWORD PTR [rdi]
    0x2df2e93: ret
    */
    throw "TODO: reconstruct 0x2df2e90";
}
// XP2 pending 0x229a240
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean>::end() {
    /* XP2 assembly
    0x229a240: mov    rax,QWORD PTR [rdi+0x8]
    0x229a244: ret
    */
    throw "TODO: reconstruct 0x229a240";
}
// XP2 pending 0x2df2ea0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean>::end() const {
    /* XP2 assembly
    0x2df2ea0: mov    rax,QWORD PTR [rdi+0x8]
    0x2df2ea4: ret
    */
    throw "TODO: reconstruct 0x2df2ea0";
}
// XP2 pending 0x229a2c0
const GameCore::Definition::NamedOcean * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x229a2c0: push   rbp
    0x229a2c1: push   r15
    0x229a2c3: push   r14
    0x229a2c5: push   rbx
    0x229a2c6: push   rax
    0x229a2c7: mov    r15d,esi
    0x229a2ca: mov    rbx,QWORD PTR [rdi]
    0x229a2cd: mov    rbp,QWORD PTR [rdi+0x8]
    0x229a2d1: xor    r14d,r14d
    0x229a2d4: cmp    rbx,rbp
    0x229a2d7: je     229a2fb
    0x229a2d9: nop    DWORD PTR [rax+0x0]
    0x229a2e0: mov    rdi,QWORD PTR [rbx]
    0x229a2e3: call   1f4d990 <GameCore::Definition::NamedOcean::GetDatabaseRowId() const@plt>
    0x229a2e8: cmp    eax,r15d
    0x229a2eb: je     229a2f8
    0x229a2ed: add    rbx,0x8
    0x229a2f1: cmp    rbp,rbx
    0x229a2f4: jne    229a2e0
    0x229a2f6: jmp    229a2fb
    0x229a2f8: mov    r14,QWORD PTR [rbx]
    0x229a2fb: mov    rax,r14
    0x229a2fe: add    rsp,0x8
    0x229a302: pop    rbx
    0x229a303: pop    r14
    0x229a305: pop    r15
    0x229a307: pop    rbp
    0x229a308: ret
    */
    throw "TODO: reconstruct 0x229a2c0";
}
// XP2 pending 0x22eaff0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean>::size() const {
    /* XP2 assembly
    0x22eaff0: mov    rax,QWORD PTR [rdi+0x8]
    0x22eaff4: sub    rax,QWORD PTR [rdi]
    0x22eaff7: shr    rax,0x3
    0x22eaffb: ret
    */
    throw "TODO: reconstruct 0x22eaff0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>
// XP2 pending 0x2246ff0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246ff0: xorps  xmm0,xmm0
    0x2246ff3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246ff7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2246ffb: movups XMMWORD PTR [rdi],xmm0
    0x2246ffe: ret
    */
    throw "TODO: reconstruct 0x2246ff0";
}
// XP2 pending 0x2248830
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2248830: push   rbx
    0x2248831: mov    rbx,rdi
    0x2248834: call   1ede320 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>::clear()@plt>
    0x2248839: lea    rdi,[rbx+0x18]
    0x224883d: call   1e8fc90 <std::__1::__vector_base<GameCore::Definition::NamedRiver*, std::__1::allocator<GameCore::Definition::NamedRiver*> >::~__vector_base()@plt>
    0x2248842: mov    rdi,rbx
    0x2248845: pop    rbx
    0x2248846: jmp    1e8fc90 <std::__1::__vector_base<GameCore::Definition::NamedRiver*, std::__1::allocator<GameCore::Definition::NamedRiver*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248830";
}
// XP2 pending 0x22a2f20
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>::clear() {
    /* XP2 assembly
    0x22a2f20: push   r15
    0x22a2f22: push   r14
    0x22a2f24: push   rbx
    0x22a2f25: mov    r14,rdi
    0x22a2f28: mov    rbx,QWORD PTR [r14]
    0x22a2f2b: mov    r15,QWORD PTR [r14+0x8]
    0x22a2f2f: cmp    rbx,r15
    0x22a2f32: je     22a2f57
    0x22a2f34: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a2f40: mov    rdi,QWORD PTR [rbx]
    0x22a2f43: test   rdi,rdi
    0x22a2f46: je     22a2f4e
    0x22a2f48: mov    rax,QWORD PTR [rdi]
    0x22a2f4b: call   QWORD PTR [rax+0x8]
    0x22a2f4e: add    rbx,0x8
    0x22a2f52: cmp    r15,rbx
    0x22a2f55: jne    22a2f40
    0x22a2f57: mov    rax,QWORD PTR [r14]
    0x22a2f5a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a2f5e: mov    QWORD PTR [r14+0x8],rax
    0x22a2f62: mov    QWORD PTR [r14+0x20],rcx
    0x22a2f66: pop    rbx
    0x22a2f67: pop    r14
    0x22a2f69: pop    r15
    0x22a2f6b: ret
    */
    throw "TODO: reconstruct 0x22a2f20";
}
// XP2 pending 0x22ebae0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22ebae0: push   r14
    0x22ebae2: push   rbx
    0x22ebae3: push   rax
    0x22ebae4: mov    rbx,rdi
    0x22ebae7: mov    r14d,esi
    0x22ebaea: mov    rsi,r14
    0x22ebaed: call   1e64ae0 <std::__1::vector<GameCore::Definition::NamedRiver*, std::__1::allocator<GameCore::Definition::NamedRiver*> >::reserve(unsigned long)@plt>
    0x22ebaf2: add    rbx,0x18
    0x22ebaf6: mov    rdi,rbx
    0x22ebaf9: mov    rsi,r14
    0x22ebafc: add    rsp,0x8
    0x22ebb00: pop    rbx
    0x22ebb01: pop    r14
    0x22ebb03: jmp    1e64ae0 <std::__1::vector<GameCore::Definition::NamedRiver*, std::__1::allocator<GameCore::Definition::NamedRiver*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22ebae0";
}
// XP2 pending 0x22ebb30
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>::push_back(GameCore::Definition::NamedRiver * value) {
    /* XP2 assembly
    0x22ebb30: push   r14
    0x22ebb32: push   rbx
    0x22ebb33: push   rax
    0x22ebb34: mov    rbx,rdi
    0x22ebb37: mov    QWORD PTR [rsp],rsi
    0x22ebb3b: test   rsi,rsi
    0x22ebb3e: je     22ebb88
    0x22ebb40: mov    rax,QWORD PTR [rbx+0x8]
    0x22ebb44: cmp    rax,QWORD PTR [rbx+0x10]
    0x22ebb48: jae    22ebb58
    0x22ebb4a: mov    rcx,QWORD PTR [rsp]
    0x22ebb4e: mov    QWORD PTR [rax],rcx
    0x22ebb51: add    QWORD PTR [rbx+0x8],0x8
    0x22ebb56: jmp    22ebb63
    0x22ebb58: mov    rsi,rsp
    0x22ebb5b: mov    rdi,rbx
    0x22ebb5e: call   1e96c90 <void std::__1::vector<GameCore::Definition::NamedRiver*, std::__1::allocator<GameCore::Definition::NamedRiver*> >::__emplace_back_slow_path<GameCore::Definition::NamedRiver*&>(GameCore::Definition::NamedRiver*&)@plt>
    0x22ebb63: mov    rdi,QWORD PTR [rbx+0x18]
    0x22ebb67: mov    rsi,QWORD PTR [rbx+0x20]
    0x22ebb6b: lea    rbx,[rbx+0x18]
    0x22ebb6f: mov    r14,rsp
    0x22ebb72: mov    rdx,r14
    0x22ebb75: call   1f4b1e0 <std::__1::__wrap_iter<GameCore::Definition::NamedRiver**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::NamedRiver**>, GameCore::Definition::NamedRiver*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>::push_back(GameCore::Definition::NamedRiver*)::{lambda(GameCore::Definition::NamedRiver const*, GameCore::Definition::NamedRiver const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::NamedRiver**>, std::__1::__wrap_iter<GameCore::Definition::NamedRiver**>, GameCore::Definition::NamedRiver* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>::push_back(GameCore::Definition::NamedRiver*)::{lambda(GameCore::Definition::NamedRiver const*, GameCore::Definition::NamedRiver const*)#1})@plt>
    0x22ebb7a: mov    rdi,rbx
    0x22ebb7d: mov    rsi,rax
    0x22ebb80: mov    rdx,r14
    0x22ebb83: call   1e12ab0 <std::__1::__wrap_iter<GameCore::Definition::NamedRiver**> std::__1::vector<GameCore::Definition::NamedRiver*, std::__1::allocator<GameCore::Definition::NamedRiver*> >::emplace<GameCore::Definition::NamedRiver*&>(std::__1::__wrap_iter<GameCore::Definition::NamedRiver* const*>, GameCore::Definition::NamedRiver*&)@plt>
    0x22ebb88: add    rsp,0x8
    0x22ebb8c: pop    rbx
    0x22ebb8d: pop    r14
    0x22ebb8f: ret
    */
    throw "TODO: reconstruct 0x22ebb30";
}
// XP2 pending 0x229a340
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>::begin() {
    /* XP2 assembly
    0x229a340: mov    rax,QWORD PTR [rdi]
    0x229a343: ret
    */
    throw "TODO: reconstruct 0x229a340";
}
// XP2 pending 0x2dea2d0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>::begin() const {
    /* XP2 assembly
    0x2dea2d0: mov    rax,QWORD PTR [rdi]
    0x2dea2d3: ret
    */
    throw "TODO: reconstruct 0x2dea2d0";
}
// XP2 pending 0x229a350
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>::end() {
    /* XP2 assembly
    0x229a350: mov    rax,QWORD PTR [rdi+0x8]
    0x229a354: ret
    */
    throw "TODO: reconstruct 0x229a350";
}
// XP2 pending 0x2dea2e0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>::end() const {
    /* XP2 assembly
    0x2dea2e0: mov    rax,QWORD PTR [rdi+0x8]
    0x2dea2e4: ret
    */
    throw "TODO: reconstruct 0x2dea2e0";
}
// XP2 pending 0x229a3d0
const GameCore::Definition::NamedRiver * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x229a3d0: push   rbp
    0x229a3d1: push   r15
    0x229a3d3: push   r14
    0x229a3d5: push   rbx
    0x229a3d6: push   rax
    0x229a3d7: mov    r15d,esi
    0x229a3da: mov    rbx,QWORD PTR [rdi]
    0x229a3dd: mov    rbp,QWORD PTR [rdi+0x8]
    0x229a3e1: xor    r14d,r14d
    0x229a3e4: cmp    rbx,rbp
    0x229a3e7: je     229a40b
    0x229a3e9: nop    DWORD PTR [rax+0x0]
    0x229a3f0: mov    rdi,QWORD PTR [rbx]
    0x229a3f3: call   1f04000 <GameCore::Definition::NamedRiver::GetDatabaseRowId() const@plt>
    0x229a3f8: cmp    eax,r15d
    0x229a3fb: je     229a408
    0x229a3fd: add    rbx,0x8
    0x229a401: cmp    rbp,rbx
    0x229a404: jne    229a3f0
    0x229a406: jmp    229a40b
    0x229a408: mov    r14,QWORD PTR [rbx]
    0x229a40b: mov    rax,r14
    0x229a40e: add    rsp,0x8
    0x229a412: pop    rbx
    0x229a413: pop    r14
    0x229a415: pop    r15
    0x229a417: pop    rbp
    0x229a418: ret
    */
    throw "TODO: reconstruct 0x229a3d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea>
// XP2 pending 0x2247010
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247010: xorps  xmm0,xmm0
    0x2247013: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2247017: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224701b: movups XMMWORD PTR [rdi],xmm0
    0x224701e: ret
    */
    throw "TODO: reconstruct 0x2247010";
}
// XP2 pending 0x22487f0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22487f0: push   rbx
    0x22487f1: mov    rbx,rdi
    0x22487f4: call   1f9f980 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea>::clear()@plt>
    0x22487f9: lea    rdi,[rbx+0x18]
    0x22487fd: call   1fb4d40 <std::__1::__vector_base<GameCore::Definition::NamedSea*, std::__1::allocator<GameCore::Definition::NamedSea*> >::~__vector_base()@plt>
    0x2248802: mov    rdi,rbx
    0x2248805: pop    rbx
    0x2248806: jmp    1fb4d40 <std::__1::__vector_base<GameCore::Definition::NamedSea*, std::__1::allocator<GameCore::Definition::NamedSea*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x22487f0";
}
// XP2 pending 0x22a3000
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea>::clear() {
    /* XP2 assembly
    0x22a3000: push   r15
    0x22a3002: push   r14
    0x22a3004: push   rbx
    0x22a3005: mov    r14,rdi
    0x22a3008: mov    rbx,QWORD PTR [r14]
    0x22a300b: mov    r15,QWORD PTR [r14+0x8]
    0x22a300f: cmp    rbx,r15
    0x22a3012: je     22a3037
    0x22a3014: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a3020: mov    rdi,QWORD PTR [rbx]
    0x22a3023: test   rdi,rdi
    0x22a3026: je     22a302e
    0x22a3028: mov    rax,QWORD PTR [rdi]
    0x22a302b: call   QWORD PTR [rax+0x8]
    0x22a302e: add    rbx,0x8
    0x22a3032: cmp    r15,rbx
    0x22a3035: jne    22a3020
    0x22a3037: mov    rax,QWORD PTR [r14]
    0x22a303a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a303e: mov    QWORD PTR [r14+0x8],rax
    0x22a3042: mov    QWORD PTR [r14+0x20],rcx
    0x22a3046: pop    rbx
    0x22a3047: pop    r14
    0x22a3049: pop    r15
    0x22a304b: ret
    */
    throw "TODO: reconstruct 0x22a3000";
}
// XP2 pending 0x22ec610
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22ec610: push   r14
    0x22ec612: push   rbx
    0x22ec613: push   rax
    0x22ec614: mov    rbx,rdi
    0x22ec617: mov    r14d,esi
    0x22ec61a: mov    rsi,r14
    0x22ec61d: call   1f85020 <std::__1::vector<GameCore::Definition::NamedSea*, std::__1::allocator<GameCore::Definition::NamedSea*> >::reserve(unsigned long)@plt>
    0x22ec622: add    rbx,0x18
    0x22ec626: mov    rdi,rbx
    0x22ec629: mov    rsi,r14
    0x22ec62c: add    rsp,0x8
    0x22ec630: pop    rbx
    0x22ec631: pop    r14
    0x22ec633: jmp    1f85020 <std::__1::vector<GameCore::Definition::NamedSea*, std::__1::allocator<GameCore::Definition::NamedSea*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22ec610";
}
// XP2 pending 0x22ec660
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea>::push_back(GameCore::Definition::NamedSea * value) {
    /* XP2 assembly
    0x22ec660: push   r14
    0x22ec662: push   rbx
    0x22ec663: push   rax
    0x22ec664: mov    rbx,rdi
    0x22ec667: mov    QWORD PTR [rsp],rsi
    0x22ec66b: test   rsi,rsi
    0x22ec66e: je     22ec6b8
    0x22ec670: mov    rax,QWORD PTR [rbx+0x8]
    0x22ec674: cmp    rax,QWORD PTR [rbx+0x10]
    0x22ec678: jae    22ec688
    0x22ec67a: mov    rcx,QWORD PTR [rsp]
    0x22ec67e: mov    QWORD PTR [rax],rcx
    0x22ec681: add    QWORD PTR [rbx+0x8],0x8
    0x22ec686: jmp    22ec693
    0x22ec688: mov    rsi,rsp
    0x22ec68b: mov    rdi,rbx
    0x22ec68e: call   1e37410 <void std::__1::vector<GameCore::Definition::NamedSea*, std::__1::allocator<GameCore::Definition::NamedSea*> >::__emplace_back_slow_path<GameCore::Definition::NamedSea*&>(GameCore::Definition::NamedSea*&)@plt>
    0x22ec693: mov    rdi,QWORD PTR [rbx+0x18]
    0x22ec697: mov    rsi,QWORD PTR [rbx+0x20]
    0x22ec69b: lea    rbx,[rbx+0x18]
    0x22ec69f: mov    r14,rsp
    0x22ec6a2: mov    rdx,r14
    0x22ec6a5: call   1eac320 <std::__1::__wrap_iter<GameCore::Definition::NamedSea**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::NamedSea**>, GameCore::Definition::NamedSea*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea>::push_back(GameCore::Definition::NamedSea*)::{lambda(GameCore::Definition::NamedSea const*, GameCore::Definition::NamedSea const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::NamedSea**>, std::__1::__wrap_iter<GameCore::Definition::NamedSea**>, GameCore::Definition::NamedSea* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea>::push_back(GameCore::Definition::NamedSea*)::{lambda(GameCore::Definition::NamedSea const*, GameCore::Definition::NamedSea const*)#1})@plt>
    0x22ec6aa: mov    rdi,rbx
    0x22ec6ad: mov    rsi,rax
    0x22ec6b0: mov    rdx,r14
    0x22ec6b3: call   1e8cb10 <std::__1::__wrap_iter<GameCore::Definition::NamedSea**> std::__1::vector<GameCore::Definition::NamedSea*, std::__1::allocator<GameCore::Definition::NamedSea*> >::emplace<GameCore::Definition::NamedSea*&>(std::__1::__wrap_iter<GameCore::Definition::NamedSea* const*>, GameCore::Definition::NamedSea*&)@plt>
    0x22ec6b8: add    rsp,0x8
    0x22ec6bc: pop    rbx
    0x22ec6bd: pop    r14
    0x22ec6bf: ret
    */
    throw "TODO: reconstruct 0x22ec660";
}
// XP2 pending 0x229a450
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea>::begin() {
    /* XP2 assembly
    0x229a450: mov    rax,QWORD PTR [rdi]
    0x229a453: ret
    */
    throw "TODO: reconstruct 0x229a450";
}
// XP2 pending 0x2df2fd0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea>::begin() const {
    /* XP2 assembly
    0x2df2fd0: mov    rax,QWORD PTR [rdi]
    0x2df2fd3: ret
    */
    throw "TODO: reconstruct 0x2df2fd0";
}
// XP2 pending 0x229a460
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea>::end() {
    /* XP2 assembly
    0x229a460: mov    rax,QWORD PTR [rdi+0x8]
    0x229a464: ret
    */
    throw "TODO: reconstruct 0x229a460";
}
// XP2 pending 0x2df2fe0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea>::end() const {
    /* XP2 assembly
    0x2df2fe0: mov    rax,QWORD PTR [rdi+0x8]
    0x2df2fe4: ret
    */
    throw "TODO: reconstruct 0x2df2fe0";
}
// XP2 pending 0x229a4e0
const GameCore::Definition::NamedSea * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x229a4e0: push   rbp
    0x229a4e1: push   r15
    0x229a4e3: push   r14
    0x229a4e5: push   rbx
    0x229a4e6: push   rax
    0x229a4e7: mov    r15d,esi
    0x229a4ea: mov    rbx,QWORD PTR [rdi]
    0x229a4ed: mov    rbp,QWORD PTR [rdi+0x8]
    0x229a4f1: xor    r14d,r14d
    0x229a4f4: cmp    rbx,rbp
    0x229a4f7: je     229a51b
    0x229a4f9: nop    DWORD PTR [rax+0x0]
    0x229a500: mov    rdi,QWORD PTR [rbx]
    0x229a503: call   1e28a40 <GameCore::Definition::NamedSea::GetDatabaseRowId() const@plt>
    0x229a508: cmp    eax,r15d
    0x229a50b: je     229a518
    0x229a50d: add    rbx,0x8
    0x229a511: cmp    rbp,rbx
    0x229a514: jne    229a500
    0x229a516: jmp    229a51b
    0x229a518: mov    r14,QWORD PTR [rbx]
    0x229a51b: mov    rax,r14
    0x229a51e: add    rsp,0x8
    0x229a522: pop    rbx
    0x229a523: pop    r14
    0x229a525: pop    r15
    0x229a527: pop    rbp
    0x229a528: ret
    */
    throw "TODO: reconstruct 0x229a4e0";
}
// XP2 pending 0x22ec650
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea>::size() const {
    /* XP2 assembly
    0x22ec650: mov    rax,QWORD PTR [rdi+0x8]
    0x22ec654: sub    rax,QWORD PTR [rdi]
    0x22ec657: shr    rax,0x3
    0x22ec65b: ret
    */
    throw "TODO: reconstruct 0x22ec650";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>
// XP2 pending 0x2247030
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247030: xorps  xmm0,xmm0
    0x2247033: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2247037: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224703b: movups XMMWORD PTR [rdi],xmm0
    0x224703e: ret
    */
    throw "TODO: reconstruct 0x2247030";
}
// XP2 pending 0x22487b0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22487b0: push   rbx
    0x22487b1: mov    rbx,rdi
    0x22487b4: call   1e5c3b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>::clear()@plt>
    0x22487b9: lea    rdi,[rbx+0x18]
    0x22487bd: call   1f62f30 <std::__1::__vector_base<GameCore::Definition::NamedVolcano*, std::__1::allocator<GameCore::Definition::NamedVolcano*> >::~__vector_base()@plt>
    0x22487c2: mov    rdi,rbx
    0x22487c5: pop    rbx
    0x22487c6: jmp    1f62f30 <std::__1::__vector_base<GameCore::Definition::NamedVolcano*, std::__1::allocator<GameCore::Definition::NamedVolcano*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x22487b0";
}
// XP2 pending 0x22a30e0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>::clear() {
    /* XP2 assembly
    0x22a30e0: push   r15
    0x22a30e2: push   r14
    0x22a30e4: push   rbx
    0x22a30e5: mov    r14,rdi
    0x22a30e8: mov    rbx,QWORD PTR [r14]
    0x22a30eb: mov    r15,QWORD PTR [r14+0x8]
    0x22a30ef: cmp    rbx,r15
    0x22a30f2: je     22a3117
    0x22a30f4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a3100: mov    rdi,QWORD PTR [rbx]
    0x22a3103: test   rdi,rdi
    0x22a3106: je     22a310e
    0x22a3108: mov    rax,QWORD PTR [rdi]
    0x22a310b: call   QWORD PTR [rax+0x8]
    0x22a310e: add    rbx,0x8
    0x22a3112: cmp    r15,rbx
    0x22a3115: jne    22a3100
    0x22a3117: mov    rax,QWORD PTR [r14]
    0x22a311a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a311e: mov    QWORD PTR [r14+0x8],rax
    0x22a3122: mov    QWORD PTR [r14+0x20],rcx
    0x22a3126: pop    rbx
    0x22a3127: pop    r14
    0x22a3129: pop    r15
    0x22a312b: ret
    */
    throw "TODO: reconstruct 0x22a30e0";
}
// XP2 pending 0x22ed140
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22ed140: push   r14
    0x22ed142: push   rbx
    0x22ed143: push   rax
    0x22ed144: mov    rbx,rdi
    0x22ed147: mov    r14d,esi
    0x22ed14a: mov    rsi,r14
    0x22ed14d: call   1f53990 <std::__1::vector<GameCore::Definition::NamedVolcano*, std::__1::allocator<GameCore::Definition::NamedVolcano*> >::reserve(unsigned long)@plt>
    0x22ed152: add    rbx,0x18
    0x22ed156: mov    rdi,rbx
    0x22ed159: mov    rsi,r14
    0x22ed15c: add    rsp,0x8
    0x22ed160: pop    rbx
    0x22ed161: pop    r14
    0x22ed163: jmp    1f53990 <std::__1::vector<GameCore::Definition::NamedVolcano*, std::__1::allocator<GameCore::Definition::NamedVolcano*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22ed140";
}
// XP2 pending 0x22ed190
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>::push_back(GameCore::Definition::NamedVolcano * value) {
    /* XP2 assembly
    0x22ed190: push   r14
    0x22ed192: push   rbx
    0x22ed193: push   rax
    0x22ed194: mov    rbx,rdi
    0x22ed197: mov    QWORD PTR [rsp],rsi
    0x22ed19b: test   rsi,rsi
    0x22ed19e: je     22ed1e8
    0x22ed1a0: mov    rax,QWORD PTR [rbx+0x8]
    0x22ed1a4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22ed1a8: jae    22ed1b8
    0x22ed1aa: mov    rcx,QWORD PTR [rsp]
    0x22ed1ae: mov    QWORD PTR [rax],rcx
    0x22ed1b1: add    QWORD PTR [rbx+0x8],0x8
    0x22ed1b6: jmp    22ed1c3
    0x22ed1b8: mov    rsi,rsp
    0x22ed1bb: mov    rdi,rbx
    0x22ed1be: call   1f4f080 <void std::__1::vector<GameCore::Definition::NamedVolcano*, std::__1::allocator<GameCore::Definition::NamedVolcano*> >::__emplace_back_slow_path<GameCore::Definition::NamedVolcano*&>(GameCore::Definition::NamedVolcano*&)@plt>
    0x22ed1c3: mov    rdi,QWORD PTR [rbx+0x18]
    0x22ed1c7: mov    rsi,QWORD PTR [rbx+0x20]
    0x22ed1cb: lea    rbx,[rbx+0x18]
    0x22ed1cf: mov    r14,rsp
    0x22ed1d2: mov    rdx,r14
    0x22ed1d5: call   1f707b0 <std::__1::__wrap_iter<GameCore::Definition::NamedVolcano**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::NamedVolcano**>, GameCore::Definition::NamedVolcano*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>::push_back(GameCore::Definition::NamedVolcano*)::{lambda(GameCore::Definition::NamedVolcano const*, GameCore::Definition::NamedVolcano const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::NamedVolcano**>, std::__1::__wrap_iter<GameCore::Definition::NamedVolcano**>, GameCore::Definition::NamedVolcano* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>::push_back(GameCore::Definition::NamedVolcano*)::{lambda(GameCore::Definition::NamedVolcano const*, GameCore::Definition::NamedVolcano const*)#1})@plt>
    0x22ed1da: mov    rdi,rbx
    0x22ed1dd: mov    rsi,rax
    0x22ed1e0: mov    rdx,r14
    0x22ed1e3: call   1e6c1b0 <std::__1::__wrap_iter<GameCore::Definition::NamedVolcano**> std::__1::vector<GameCore::Definition::NamedVolcano*, std::__1::allocator<GameCore::Definition::NamedVolcano*> >::emplace<GameCore::Definition::NamedVolcano*&>(std::__1::__wrap_iter<GameCore::Definition::NamedVolcano* const*>, GameCore::Definition::NamedVolcano*&)@plt>
    0x22ed1e8: add    rsp,0x8
    0x22ed1ec: pop    rbx
    0x22ed1ed: pop    r14
    0x22ed1ef: ret
    */
    throw "TODO: reconstruct 0x22ed190";
}
// XP2 pending 0x229a560
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>::begin() {
    /* XP2 assembly
    0x229a560: mov    rax,QWORD PTR [rdi]
    0x229a563: ret
    */
    throw "TODO: reconstruct 0x229a560";
}
// XP2 pending 0x2dd96c0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>::begin() const {
    /* XP2 assembly
    0x2dd96c0: mov    rax,QWORD PTR [rdi]
    0x2dd96c3: ret
    */
    throw "TODO: reconstruct 0x2dd96c0";
}
// XP2 pending 0x229a570
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>::end() {
    /* XP2 assembly
    0x229a570: mov    rax,QWORD PTR [rdi+0x8]
    0x229a574: ret
    */
    throw "TODO: reconstruct 0x229a570";
}
// XP2 pending 0x2dd96d0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>::end() const {
    /* XP2 assembly
    0x2dd96d0: mov    rax,QWORD PTR [rdi+0x8]
    0x2dd96d4: ret
    */
    throw "TODO: reconstruct 0x2dd96d0";
}
// XP2 pending 0x229a5f0
const GameCore::Definition::NamedVolcano * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x229a5f0: push   rbp
    0x229a5f1: push   r15
    0x229a5f3: push   r14
    0x229a5f5: push   rbx
    0x229a5f6: push   rax
    0x229a5f7: mov    r15d,esi
    0x229a5fa: mov    rbx,QWORD PTR [rdi]
    0x229a5fd: mov    rbp,QWORD PTR [rdi+0x8]
    0x229a601: xor    r14d,r14d
    0x229a604: cmp    rbx,rbp
    0x229a607: je     229a62b
    0x229a609: nop    DWORD PTR [rax+0x0]
    0x229a610: mov    rdi,QWORD PTR [rbx]
    0x229a613: call   1f813c0 <GameCore::Definition::NamedVolcano::GetDatabaseRowId() const@plt>
    0x229a618: cmp    eax,r15d
    0x229a61b: je     229a628
    0x229a61d: add    rbx,0x8
    0x229a621: cmp    rbp,rbx
    0x229a624: jne    229a610
    0x229a626: jmp    229a62b
    0x229a628: mov    r14,QWORD PTR [rbx]
    0x229a62b: mov    rax,r14
    0x229a62e: add    rsp,0x8
    0x229a632: pop    rbx
    0x229a633: pop    r14
    0x229a635: pop    r15
    0x229a637: pop    rbp
    0x229a638: ret
    */
    throw "TODO: reconstruct 0x229a5f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>
// XP2 pending 0x2247050
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247050: xorps  xmm0,xmm0
    0x2247053: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2247057: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224705b: movups XMMWORD PTR [rdi],xmm0
    0x224705e: ret
    */
    throw "TODO: reconstruct 0x2247050";
}
// XP2 pending 0x2248770
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2248770: push   rbx
    0x2248771: mov    rbx,rdi
    0x2248774: call   1e75aa0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>::clear()@plt>
    0x2248779: lea    rdi,[rbx+0x18]
    0x224877d: call   1e91ee0 <std::__1::__vector_base<GameCore::Definition::NodeDefinition*, std::__1::allocator<GameCore::Definition::NodeDefinition*> >::~__vector_base()@plt>
    0x2248782: mov    rdi,rbx
    0x2248785: pop    rbx
    0x2248786: jmp    1e91ee0 <std::__1::__vector_base<GameCore::Definition::NodeDefinition*, std::__1::allocator<GameCore::Definition::NodeDefinition*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248770";
}
// XP2 pending 0x22a31c0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>::clear() {
    /* XP2 assembly
    0x22a31c0: push   r15
    0x22a31c2: push   r14
    0x22a31c4: push   rbx
    0x22a31c5: mov    r14,rdi
    0x22a31c8: mov    rbx,QWORD PTR [r14]
    0x22a31cb: mov    r15,QWORD PTR [r14+0x8]
    0x22a31cf: cmp    rbx,r15
    0x22a31d2: je     22a31f7
    0x22a31d4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a31e0: mov    rdi,QWORD PTR [rbx]
    0x22a31e3: test   rdi,rdi
    0x22a31e6: je     22a31ee
    0x22a31e8: mov    rax,QWORD PTR [rdi]
    0x22a31eb: call   QWORD PTR [rax+0x8]
    0x22a31ee: add    rbx,0x8
    0x22a31f2: cmp    r15,rbx
    0x22a31f5: jne    22a31e0
    0x22a31f7: mov    rax,QWORD PTR [r14]
    0x22a31fa: mov    rcx,QWORD PTR [r14+0x18]
    0x22a31fe: mov    QWORD PTR [r14+0x8],rax
    0x22a3202: mov    QWORD PTR [r14+0x20],rcx
    0x22a3206: pop    rbx
    0x22a3207: pop    r14
    0x22a3209: pop    r15
    0x22a320b: ret
    */
    throw "TODO: reconstruct 0x22a31c0";
}
// XP2 pending 0x22edc70
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22edc70: push   r14
    0x22edc72: push   rbx
    0x22edc73: push   rax
    0x22edc74: mov    rbx,rdi
    0x22edc77: mov    r14d,esi
    0x22edc7a: mov    rsi,r14
    0x22edc7d: call   1eea580 <std::__1::vector<GameCore::Definition::NodeDefinition*, std::__1::allocator<GameCore::Definition::NodeDefinition*> >::reserve(unsigned long)@plt>
    0x22edc82: add    rbx,0x18
    0x22edc86: mov    rdi,rbx
    0x22edc89: mov    rsi,r14
    0x22edc8c: add    rsp,0x8
    0x22edc90: pop    rbx
    0x22edc91: pop    r14
    0x22edc93: jmp    1eea580 <std::__1::vector<GameCore::Definition::NodeDefinition*, std::__1::allocator<GameCore::Definition::NodeDefinition*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22edc70";
}
// XP2 pending 0x22edcc0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>::push_back(GameCore::Definition::NodeDefinition * value) {
    /* XP2 assembly
    0x22edcc0: push   r14
    0x22edcc2: push   rbx
    0x22edcc3: push   rax
    0x22edcc4: mov    rbx,rdi
    0x22edcc7: mov    QWORD PTR [rsp],rsi
    0x22edccb: test   rsi,rsi
    0x22edcce: je     22edd18
    0x22edcd0: mov    rax,QWORD PTR [rbx+0x8]
    0x22edcd4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22edcd8: jae    22edce8
    0x22edcda: mov    rcx,QWORD PTR [rsp]
    0x22edcde: mov    QWORD PTR [rax],rcx
    0x22edce1: add    QWORD PTR [rbx+0x8],0x8
    0x22edce6: jmp    22edcf3
    0x22edce8: mov    rsi,rsp
    0x22edceb: mov    rdi,rbx
    0x22edcee: call   1ea9f40 <void std::__1::vector<GameCore::Definition::NodeDefinition*, std::__1::allocator<GameCore::Definition::NodeDefinition*> >::__emplace_back_slow_path<GameCore::Definition::NodeDefinition*&>(GameCore::Definition::NodeDefinition*&)@plt>
    0x22edcf3: mov    rdi,QWORD PTR [rbx+0x18]
    0x22edcf7: mov    rsi,QWORD PTR [rbx+0x20]
    0x22edcfb: lea    rbx,[rbx+0x18]
    0x22edcff: mov    r14,rsp
    0x22edd02: mov    rdx,r14
    0x22edd05: call   1e07640 <std::__1::__wrap_iter<GameCore::Definition::NodeDefinition**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::NodeDefinition**>, GameCore::Definition::NodeDefinition*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>::push_back(GameCore::Definition::NodeDefinition*)::{lambda(GameCore::Definition::NodeDefinition const*, GameCore::Definition::NodeDefinition const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::NodeDefinition**>, std::__1::__wrap_iter<GameCore::Definition::NodeDefinition**>, GameCore::Definition::NodeDefinition* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>::push_back(GameCore::Definition::NodeDefinition*)::{lambda(GameCore::Definition::NodeDefinition const*, GameCore::Definition::NodeDefinition const*)#1})@plt>
    0x22edd0a: mov    rdi,rbx
    0x22edd0d: mov    rsi,rax
    0x22edd10: mov    rdx,r14
    0x22edd13: call   1e636b0 <std::__1::__wrap_iter<GameCore::Definition::NodeDefinition**> std::__1::vector<GameCore::Definition::NodeDefinition*, std::__1::allocator<GameCore::Definition::NodeDefinition*> >::emplace<GameCore::Definition::NodeDefinition*&>(std::__1::__wrap_iter<GameCore::Definition::NodeDefinition* const*>, GameCore::Definition::NodeDefinition*&)@plt>
    0x22edd18: add    rsp,0x8
    0x22edd1c: pop    rbx
    0x22edd1d: pop    r14
    0x22edd1f: ret
    */
    throw "TODO: reconstruct 0x22edcc0";
}
// XP2 pending 0x231d320
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>::begin() {
    /* XP2 assembly
    0x231d320: mov    rax,QWORD PTR [rdi]
    0x231d323: ret
    */
    throw "TODO: reconstruct 0x231d320";
}
// XP2 pending 0x231d330
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>::end() {
    /* XP2 assembly
    0x231d330: mov    rax,QWORD PTR [rdi+0x8]
    0x231d334: ret
    */
    throw "TODO: reconstruct 0x231d330";
}
// XP2 pending 0x26b85e0
const GameCore::Definition::NodeDefinition * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>::At(uint32_t index) const {
    /* XP2 assembly
    0x26b85e0: mov    eax,esi
    0x26b85e2: mov    rcx,QWORD PTR [rdi+0x8]
    0x26b85e6: sub    rcx,QWORD PTR [rdi]
    0x26b85e9: sar    rcx,0x3
    0x26b85ed: cmp    rcx,rax
    0x26b85f0: jbe    26b85fa
    0x26b85f2: mov    rcx,QWORD PTR [rdi]
    0x26b85f5: mov    rax,QWORD PTR [rcx+rax*8]
    0x26b85f9: ret
    0x26b85fa: xor    eax,eax
    0x26b85fc: ret
    */
    throw "TODO: reconstruct 0x26b85e0";
}
// XP2 pending 0x26eee90
const GameCore::Definition::NodeDefinition * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>::Find(uint32_t uiHashOrIndex) const {
    /* XP2 assembly
    0x26eee90: push   r15
    0x26eee92: push   r14
    0x26eee94: push   rbx
    0x26eee95: sub    rsp,0x10
    0x26eee99: mov    r14,rdi
    0x26eee9c: mov    DWORD PTR [rsp+0xc],esi
    0x26eeea0: mov    ebx,esi
    0x26eeea2: mov    rax,QWORD PTR [r14+0x8]
    0x26eeea6: sub    rax,QWORD PTR [r14]
    0x26eeea9: sar    rax,0x3
    0x26eeead: cmp    rax,rbx
    0x26eeeb0: jbe    26eeebb
    0x26eeeb2: shl    rbx,0x3
    0x26eeeb6: add    rbx,QWORD PTR [r14]
    0x26eeeb9: jmp    26eeeec
    0x26eeebb: mov    rdi,QWORD PTR [r14+0x18]
    0x26eeebf: mov    rsi,QWORD PTR [r14+0x20]
    0x26eeec3: lea    r15,[rsp+0xc]
    0x26eeec8: mov    rdx,r15
    0x26eeecb: call   1e8e760 <std::__1::__wrap_iter<GameCore::Definition::NodeDefinition* const*> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::NodeDefinition* const*>, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>::Find(unsigned int) const::{lambda(GameCore::Definition::NodeDefinition const*, unsigned int)#1}>(std::__1::__wrap_iter<GameCore::Definition::NodeDefinition* const*>, std::__1::__wrap_iter<GameCore::Definition::NodeDefinition* const*>, unsigned int const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>::Find(unsigned int) const::{lambda(GameCore::Definition::NodeDefinition const*, unsigned int)#1})@plt>
    0x26eeed0: mov    rbx,rax
    0x26eeed3: mov    rsi,QWORD PTR [r14+0x20]
    0x26eeed7: lea    rcx,[rsp+0x8]
    0x26eeedc: mov    rdi,rbx
    0x26eeedf: mov    rdx,r15
    0x26eeee2: call   1e288e0 <std::__1::__wrap_iter<GameCore::Definition::NodeDefinition* const*> std::__1::__upper_bound<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>::Find(unsigned int) const::{lambda(unsigned int, GameCore::Definition::NodeDefinition const*)#1}&, std::__1::__wrap_iter<GameCore::Definition::NodeDefinition* const*>, unsigned int>(std::__1::__wrap_iter<GameCore::Definition::NodeDefinition* const*>, std::__1::__wrap_iter<GameCore::Definition::NodeDefinition* const*>, unsigned int const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>::Find(unsigned int) const::{lambda(unsigned int, GameCore::Definition::NodeDefinition const*)#1}&)@plt>
    0x26eeee7: cmp    rbx,rax
    0x26eeeea: je     26eeef1
    0x26eeeec: mov    rax,QWORD PTR [rbx]
    0x26eeeef: jmp    26eeef3
    0x26eeef1: xor    eax,eax
    0x26eeef3: add    rsp,0x10
    0x26eeef7: pop    rbx
    0x26eeef8: pop    r14
    0x26eeefa: pop    r15
    0x26eeefc: ret
    */
    throw "TODO: reconstruct 0x26eee90";
}
// XP2 pending 0x22edcb0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>::size() const {
    /* XP2 assembly
    0x22edcb0: mov    rax,QWORD PTR [rdi+0x8]
    0x22edcb4: sub    rax,QWORD PTR [rdi]
    0x22edcb7: shr    rax,0x3
    0x22edcbb: ret
    */
    throw "TODO: reconstruct 0x22edcb0";
}
// XP2 pending 0x26c19b0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>::GetCount() const {
    /* XP2 assembly
    0x26c19b0: jmp    1f906c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>::size() const@plt>
    */
    throw "TODO: reconstruct 0x26c19b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>
// XP2 pending 0x2247060
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247060: xorps  xmm0,xmm0
    0x2247063: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2247067: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224706b: movups XMMWORD PTR [rdi],xmm0
    0x224706e: ret
    */
    throw "TODO: reconstruct 0x2247060";
}
// XP2 pending 0x2248750
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2248750: push   rbx
    0x2248751: mov    rbx,rdi
    0x2248754: call   1f17a20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::clear()@plt>
    0x2248759: lea    rdi,[rbx+0x18]
    0x224875d: call   1e4c740 <std::__1::__vector_base<GameCore::Definition::Notification*, std::__1::allocator<GameCore::Definition::Notification*> >::~__vector_base()@plt>
    0x2248762: mov    rdi,rbx
    0x2248765: pop    rbx
    0x2248766: jmp    1e4c740 <std::__1::__vector_base<GameCore::Definition::Notification*, std::__1::allocator<GameCore::Definition::Notification*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248750";
}
// XP2 pending 0x22a3230
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::clear() {
    /* XP2 assembly
    0x22a3230: push   r15
    0x22a3232: push   r14
    0x22a3234: push   rbx
    0x22a3235: mov    r14,rdi
    0x22a3238: mov    rbx,QWORD PTR [r14]
    0x22a323b: mov    r15,QWORD PTR [r14+0x8]
    0x22a323f: cmp    rbx,r15
    0x22a3242: je     22a3267
    0x22a3244: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a3250: mov    rdi,QWORD PTR [rbx]
    0x22a3253: test   rdi,rdi
    0x22a3256: je     22a325e
    0x22a3258: mov    rax,QWORD PTR [rdi]
    0x22a325b: call   QWORD PTR [rax+0x8]
    0x22a325e: add    rbx,0x8
    0x22a3262: cmp    r15,rbx
    0x22a3265: jne    22a3250
    0x22a3267: mov    rax,QWORD PTR [r14]
    0x22a326a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a326e: mov    QWORD PTR [r14+0x8],rax
    0x22a3272: mov    QWORD PTR [r14+0x20],rcx
    0x22a3276: pop    rbx
    0x22a3277: pop    r14
    0x22a3279: pop    r15
    0x22a327b: ret
    */
    throw "TODO: reconstruct 0x22a3230";
}
// XP2 pending 0x22ee4a0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22ee4a0: push   r14
    0x22ee4a2: push   rbx
    0x22ee4a3: push   rax
    0x22ee4a4: mov    rbx,rdi
    0x22ee4a7: mov    r14d,esi
    0x22ee4aa: mov    rsi,r14
    0x22ee4ad: call   1ecd6c0 <std::__1::vector<GameCore::Definition::Notification*, std::__1::allocator<GameCore::Definition::Notification*> >::reserve(unsigned long)@plt>
    0x22ee4b2: add    rbx,0x18
    0x22ee4b6: mov    rdi,rbx
    0x22ee4b9: mov    rsi,r14
    0x22ee4bc: add    rsp,0x8
    0x22ee4c0: pop    rbx
    0x22ee4c1: pop    r14
    0x22ee4c3: jmp    1ecd6c0 <std::__1::vector<GameCore::Definition::Notification*, std::__1::allocator<GameCore::Definition::Notification*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22ee4a0";
}
// XP2 pending 0x22ee4f0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::push_back(GameCore::Definition::Notification * value) {
    /* XP2 assembly
    0x22ee4f0: push   r14
    0x22ee4f2: push   rbx
    0x22ee4f3: push   rax
    0x22ee4f4: mov    rbx,rdi
    0x22ee4f7: mov    QWORD PTR [rsp],rsi
    0x22ee4fb: test   rsi,rsi
    0x22ee4fe: je     22ee548
    0x22ee500: mov    rax,QWORD PTR [rbx+0x8]
    0x22ee504: cmp    rax,QWORD PTR [rbx+0x10]
    0x22ee508: jae    22ee518
    0x22ee50a: mov    rcx,QWORD PTR [rsp]
    0x22ee50e: mov    QWORD PTR [rax],rcx
    0x22ee511: add    QWORD PTR [rbx+0x8],0x8
    0x22ee516: jmp    22ee523
    0x22ee518: mov    rsi,rsp
    0x22ee51b: mov    rdi,rbx
    0x22ee51e: call   1ed41c0 <void std::__1::vector<GameCore::Definition::Notification*, std::__1::allocator<GameCore::Definition::Notification*> >::__emplace_back_slow_path<GameCore::Definition::Notification*&>(GameCore::Definition::Notification*&)@plt>
    0x22ee523: mov    rdi,QWORD PTR [rbx+0x18]
    0x22ee527: mov    rsi,QWORD PTR [rbx+0x20]
    0x22ee52b: lea    rbx,[rbx+0x18]
    0x22ee52f: mov    r14,rsp
    0x22ee532: mov    rdx,r14
    0x22ee535: call   1e07260 <std::__1::__wrap_iter<GameCore::Definition::Notification**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Notification**>, GameCore::Definition::Notification*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::push_back(GameCore::Definition::Notification*)::{lambda(GameCore::Definition::Notification const*, GameCore::Definition::Notification const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Notification**>, std::__1::__wrap_iter<GameCore::Definition::Notification**>, GameCore::Definition::Notification* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::push_back(GameCore::Definition::Notification*)::{lambda(GameCore::Definition::Notification const*, GameCore::Definition::Notification const*)#1})@plt>
    0x22ee53a: mov    rdi,rbx
    0x22ee53d: mov    rsi,rax
    0x22ee540: mov    rdx,r14
    0x22ee543: call   1eb3b90 <std::__1::__wrap_iter<GameCore::Definition::Notification**> std::__1::vector<GameCore::Definition::Notification*, std::__1::allocator<GameCore::Definition::Notification*> >::emplace<GameCore::Definition::Notification*&>(std::__1::__wrap_iter<GameCore::Definition::Notification* const*>, GameCore::Definition::Notification*&)@plt>
    0x22ee548: add    rsp,0x8
    0x22ee54c: pop    rbx
    0x22ee54d: pop    r14
    0x22ee54f: ret
    */
    throw "TODO: reconstruct 0x22ee4f0";
}
// XP2 pending 0x231d380
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::begin() {
    /* XP2 assembly
    0x231d380: mov    rax,QWORD PTR [rdi]
    0x231d383: ret
    */
    throw "TODO: reconstruct 0x231d380";
}
// XP2 pending 0x2d2fab0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::begin() const {
    /* XP2 assembly
    0x2d2fab0: mov    rax,QWORD PTR [rdi]
    0x2d2fab3: ret
    */
    throw "TODO: reconstruct 0x2d2fab0";
}
// XP2 pending 0x231d390
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::end() {
    /* XP2 assembly
    0x231d390: mov    rax,QWORD PTR [rdi+0x8]
    0x231d394: ret
    */
    throw "TODO: reconstruct 0x231d390";
}
// XP2 pending 0x2d2fac0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::end() const {
    /* XP2 assembly
    0x2d2fac0: mov    rax,QWORD PTR [rdi+0x8]
    0x2d2fac4: ret
    */
    throw "TODO: reconstruct 0x2d2fac0";
}
// XP2 pending 0x2c85120
const GameCore::Definition::Notification * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::At(uint32_t index) const {
    /* XP2 assembly
    0x2c85120: mov    eax,esi
    0x2c85122: mov    rcx,QWORD PTR [rdi+0x8]
    0x2c85126: sub    rcx,QWORD PTR [rdi]
    0x2c85129: sar    rcx,0x3
    0x2c8512d: cmp    rcx,rax
    0x2c85130: jbe    2c8513a
    0x2c85132: mov    rcx,QWORD PTR [rdi]
    0x2c85135: mov    rax,QWORD PTR [rcx+rax*8]
    0x2c85139: ret
    0x2c8513a: xor    eax,eax
    0x2c8513c: ret
    */
    throw "TODO: reconstruct 0x2c85120";
}
// XP2 pending 0x22ee4e0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::size() const {
    /* XP2 assembly
    0x22ee4e0: mov    rax,QWORD PTR [rdi+0x8]
    0x22ee4e4: sub    rax,QWORD PTR [rdi]
    0x22ee4e7: shr    rax,0x3
    0x22ee4eb: ret
    */
    throw "TODO: reconstruct 0x22ee4e0";
}
// XP2 pending 0x2c82d50
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::GetCount() const {
    /* XP2 assembly
    0x2c82d50: jmp    1ecf530 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::size() const@plt>
    */
    throw "TODO: reconstruct 0x2c82d50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition>
// XP2 pending 0x2247080
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247080: xorps  xmm0,xmm0
    0x2247083: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2247087: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224708b: movups XMMWORD PTR [rdi],xmm0
    0x224708e: ret
    */
    throw "TODO: reconstruct 0x2247080";
}
// XP2 pending 0x2248710
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2248710: push   rbx
    0x2248711: mov    rbx,rdi
    0x2248714: call   1f57830 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition>::clear()@plt>
    0x2248719: lea    rdi,[rbx+0x18]
    0x224871d: call   1eebcf0 <std::__1::__vector_base<GameCore::Definition::PlotEvalCondition*, std::__1::allocator<GameCore::Definition::PlotEvalCondition*> >::~__vector_base()@plt>
    0x2248722: mov    rdi,rbx
    0x2248725: pop    rbx
    0x2248726: jmp    1eebcf0 <std::__1::__vector_base<GameCore::Definition::PlotEvalCondition*, std::__1::allocator<GameCore::Definition::PlotEvalCondition*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248710";
}
// XP2 pending 0x22a3310
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition>::clear() {
    /* XP2 assembly
    0x22a3310: push   r15
    0x22a3312: push   r14
    0x22a3314: push   rbx
    0x22a3315: mov    r14,rdi
    0x22a3318: mov    rbx,QWORD PTR [r14]
    0x22a331b: mov    r15,QWORD PTR [r14+0x8]
    0x22a331f: cmp    rbx,r15
    0x22a3322: je     22a3347
    0x22a3324: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a3330: mov    rdi,QWORD PTR [rbx]
    0x22a3333: test   rdi,rdi
    0x22a3336: je     22a333e
    0x22a3338: mov    rax,QWORD PTR [rdi]
    0x22a333b: call   QWORD PTR [rax+0x8]
    0x22a333e: add    rbx,0x8
    0x22a3342: cmp    r15,rbx
    0x22a3345: jne    22a3330
    0x22a3347: mov    rax,QWORD PTR [r14]
    0x22a334a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a334e: mov    QWORD PTR [r14+0x8],rax
    0x22a3352: mov    QWORD PTR [r14+0x20],rcx
    0x22a3356: pop    rbx
    0x22a3357: pop    r14
    0x22a3359: pop    r15
    0x22a335b: ret
    */
    throw "TODO: reconstruct 0x22a3310";
}
// XP2 pending 0x22eefd0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22eefd0: push   r14
    0x22eefd2: push   rbx
    0x22eefd3: push   rax
    0x22eefd4: mov    rbx,rdi
    0x22eefd7: mov    r14d,esi
    0x22eefda: mov    rsi,r14
    0x22eefdd: call   1e42b10 <std::__1::vector<GameCore::Definition::PlotEvalCondition*, std::__1::allocator<GameCore::Definition::PlotEvalCondition*> >::reserve(unsigned long)@plt>
    0x22eefe2: add    rbx,0x18
    0x22eefe6: mov    rdi,rbx
    0x22eefe9: mov    rsi,r14
    0x22eefec: add    rsp,0x8
    0x22eeff0: pop    rbx
    0x22eeff1: pop    r14
    0x22eeff3: jmp    1e42b10 <std::__1::vector<GameCore::Definition::PlotEvalCondition*, std::__1::allocator<GameCore::Definition::PlotEvalCondition*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22eefd0";
}
// XP2 pending 0x22ef010
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition>::push_back(GameCore::Definition::PlotEvalCondition * value) {
    /* XP2 assembly
    0x22ef010: push   r14
    0x22ef012: push   rbx
    0x22ef013: push   rax
    0x22ef014: mov    rbx,rdi
    0x22ef017: mov    QWORD PTR [rsp],rsi
    0x22ef01b: test   rsi,rsi
    0x22ef01e: je     22ef068
    0x22ef020: mov    rax,QWORD PTR [rbx+0x8]
    0x22ef024: cmp    rax,QWORD PTR [rbx+0x10]
    0x22ef028: jae    22ef038
    0x22ef02a: mov    rcx,QWORD PTR [rsp]
    0x22ef02e: mov    QWORD PTR [rax],rcx
    0x22ef031: add    QWORD PTR [rbx+0x8],0x8
    0x22ef036: jmp    22ef043
    0x22ef038: mov    rsi,rsp
    0x22ef03b: mov    rdi,rbx
    0x22ef03e: call   1e648f0 <void std::__1::vector<GameCore::Definition::PlotEvalCondition*, std::__1::allocator<GameCore::Definition::PlotEvalCondition*> >::__emplace_back_slow_path<GameCore::Definition::PlotEvalCondition*&>(GameCore::Definition::PlotEvalCondition*&)@plt>
    0x22ef043: mov    rdi,QWORD PTR [rbx+0x18]
    0x22ef047: mov    rsi,QWORD PTR [rbx+0x20]
    0x22ef04b: lea    rbx,[rbx+0x18]
    0x22ef04f: mov    r14,rsp
    0x22ef052: mov    rdx,r14
    0x22ef055: call   1f31910 <std::__1::__wrap_iter<GameCore::Definition::PlotEvalCondition**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::PlotEvalCondition**>, GameCore::Definition::PlotEvalCondition*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition>::push_back(GameCore::Definition::PlotEvalCondition*)::{lambda(GameCore::Definition::PlotEvalCondition const*, GameCore::Definition::PlotEvalCondition const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::PlotEvalCondition**>, std::__1::__wrap_iter<GameCore::Definition::PlotEvalCondition**>, GameCore::Definition::PlotEvalCondition* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition>::push_back(GameCore::Definition::PlotEvalCondition*)::{lambda(GameCore::Definition::PlotEvalCondition const*, GameCore::Definition::PlotEvalCondition const*)#1})@plt>
    0x22ef05a: mov    rdi,rbx
    0x22ef05d: mov    rsi,rax
    0x22ef060: mov    rdx,r14
    0x22ef063: call   1f23230 <std::__1::__wrap_iter<GameCore::Definition::PlotEvalCondition**> std::__1::vector<GameCore::Definition::PlotEvalCondition*, std::__1::allocator<GameCore::Definition::PlotEvalCondition*> >::emplace<GameCore::Definition::PlotEvalCondition*&>(std::__1::__wrap_iter<GameCore::Definition::PlotEvalCondition* const*>, GameCore::Definition::PlotEvalCondition*&)@plt>
    0x22ef068: add    rsp,0x8
    0x22ef06c: pop    rbx
    0x22ef06d: pop    r14
    0x22ef06f: ret
    */
    throw "TODO: reconstruct 0x22ef010";
}
// XP2 pending 0x231d3f0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition>::begin() {
    /* XP2 assembly
    0x231d3f0: mov    rax,QWORD PTR [rdi]
    0x231d3f3: ret
    */
    throw "TODO: reconstruct 0x231d3f0";
}
// XP2 pending 0x231d400
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition>::end() {
    /* XP2 assembly
    0x231d400: mov    rax,QWORD PTR [rdi+0x8]
    0x231d404: ret
    */
    throw "TODO: reconstruct 0x231d400";
}
// XP2 pending 0x2126ab0
const GameCore::Definition::PlotEvalCondition * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition>::At(uint32_t index) const {
    /* XP2 assembly
    0x2126ab0: mov    eax,esi
    0x2126ab2: mov    rcx,QWORD PTR [rdi+0x8]
    0x2126ab6: sub    rcx,QWORD PTR [rdi]
    0x2126ab9: sar    rcx,0x3
    0x2126abd: cmp    rcx,rax
    0x2126ac0: jbe    2126aca
    0x2126ac2: mov    rcx,QWORD PTR [rdi]
    0x2126ac5: mov    rax,QWORD PTR [rcx+rax*8]
    0x2126ac9: ret
    0x2126aca: xor    eax,eax
    0x2126acc: ret
    */
    throw "TODO: reconstruct 0x2126ab0";
}
// XP2 pending 0x2112fb0
const GameCore::Definition::PlotEvalCondition * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2112fb0: push   rbp
    0x2112fb1: push   r15
    0x2112fb3: push   r14
    0x2112fb5: push   rbx
    0x2112fb6: push   rax
    0x2112fb7: mov    r15d,esi
    0x2112fba: mov    rbx,QWORD PTR [rdi]
    0x2112fbd: mov    rbp,QWORD PTR [rdi+0x8]
    0x2112fc1: xor    r14d,r14d
    0x2112fc4: cmp    rbx,rbp
    0x2112fc7: je     2112feb
    0x2112fc9: nop    DWORD PTR [rax+0x0]
    0x2112fd0: mov    rdi,QWORD PTR [rbx]
    0x2112fd3: call   1e70e60 <GameCore::Definition::PlotEvalCondition::GetDatabaseRowId() const@plt>
    0x2112fd8: cmp    eax,r15d
    0x2112fdb: je     2112fe8
    0x2112fdd: add    rbx,0x8
    0x2112fe1: cmp    rbp,rbx
    0x2112fe4: jne    2112fd0
    0x2112fe6: jmp    2112feb
    0x2112fe8: mov    r14,QWORD PTR [rbx]
    0x2112feb: mov    rax,r14
    0x2112fee: add    rsp,0x8
    0x2112ff2: pop    rbx
    0x2112ff3: pop    r14
    0x2112ff5: pop    r15
    0x2112ff7: pop    rbp
    0x2112ff8: ret
    */
    throw "TODO: reconstruct 0x2112fb0";
}
// XP2 pending 0x295c290
const GameCore::Definition::PlotEvalCondition * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition>::Find(uint32_t uiHashOrIndex) const {
    /* XP2 assembly
    0x295c290: push   r15
    0x295c292: push   r14
    0x295c294: push   rbx
    0x295c295: sub    rsp,0x10
    0x295c299: mov    r14,rdi
    0x295c29c: mov    DWORD PTR [rsp+0xc],esi
    0x295c2a0: mov    ebx,esi
    0x295c2a2: mov    rax,QWORD PTR [r14+0x8]
    0x295c2a6: sub    rax,QWORD PTR [r14]
    0x295c2a9: sar    rax,0x3
    0x295c2ad: cmp    rax,rbx
    0x295c2b0: jbe    295c2bb
    0x295c2b2: shl    rbx,0x3
    0x295c2b6: add    rbx,QWORD PTR [r14]
    0x295c2b9: jmp    295c2ec
    0x295c2bb: mov    rdi,QWORD PTR [r14+0x18]
    0x295c2bf: mov    rsi,QWORD PTR [r14+0x20]
    0x295c2c3: lea    r15,[rsp+0xc]
    0x295c2c8: mov    rdx,r15
    0x295c2cb: call   1f8df30 <std::__1::__wrap_iter<GameCore::Definition::PlotEvalCondition* const*> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::PlotEvalCondition* const*>, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition>::Find(unsigned int) const::{lambda(GameCore::Definition::PlotEvalCondition const*, unsigned int)#1}>(std::__1::__wrap_iter<GameCore::Definition::PlotEvalCondition* const*>, std::__1::__wrap_iter<GameCore::Definition::PlotEvalCondition* const*>, unsigned int const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition>::Find(unsigned int) const::{lambda(GameCore::Definition::PlotEvalCondition const*, unsigned int)#1})@plt>
    0x295c2d0: mov    rbx,rax
    0x295c2d3: mov    rsi,QWORD PTR [r14+0x20]
    0x295c2d7: lea    rcx,[rsp+0x8]
    0x295c2dc: mov    rdi,rbx
    0x295c2df: mov    rdx,r15
    0x295c2e2: call   1eb8a60 <std::__1::__wrap_iter<GameCore::Definition::PlotEvalCondition* const*> std::__1::__upper_bound<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition>::Find(unsigned int) const::{lambda(unsigned int, GameCore::Definition::PlotEvalCondition const*)#1}&, std::__1::__wrap_iter<GameCore::Definition::PlotEvalCondition* const*>, unsigned int>(std::__1::__wrap_iter<GameCore::Definition::PlotEvalCondition* const*>, std::__1::__wrap_iter<GameCore::Definition::PlotEvalCondition* const*>, unsigned int const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition>::Find(unsigned int) const::{lambda(unsigned int, GameCore::Definition::PlotEvalCondition const*)#1}&)@plt>
    0x295c2e7: cmp    rbx,rax
    0x295c2ea: je     295c2f1
    0x295c2ec: mov    rax,QWORD PTR [rbx]
    0x295c2ef: jmp    295c2f3
    0x295c2f1: xor    eax,eax
    0x295c2f3: add    rsp,0x10
    0x295c2f7: pop    rbx
    0x295c2f8: pop    r14
    0x295c2fa: pop    r15
    0x295c2fc: ret
    */
    throw "TODO: reconstruct 0x295c290";
}
// XP2 pending 0x2112fa0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition>::size() const {
    /* XP2 assembly
    0x2112fa0: mov    rax,QWORD PTR [rdi+0x8]
    0x2112fa4: sub    rax,QWORD PTR [rdi]
    0x2112fa7: shr    rax,0x3
    0x2112fab: ret
    */
    throw "TODO: reconstruct 0x2112fa0";
}
// XP2 pending 0x2112f90
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition>::GetCount() const {
    /* XP2 assembly
    0x2112f90: jmp    1e80ef0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition>::size() const@plt>
    */
    throw "TODO: reconstruct 0x2112f90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>
// XP2 pending 0x2247090
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247090: xorps  xmm0,xmm0
    0x2247093: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2247097: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224709b: movups XMMWORD PTR [rdi],xmm0
    0x224709e: ret
    */
    throw "TODO: reconstruct 0x2247090";
}
// XP2 pending 0x22486f0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22486f0: push   rbx
    0x22486f1: mov    rbx,rdi
    0x22486f4: call   1e9c650 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::clear()@plt>
    0x22486f9: lea    rdi,[rbx+0x18]
    0x22486fd: call   1ef84b0 <std::__1::__vector_base<GameCore::Definition::Policy*, std::__1::allocator<GameCore::Definition::Policy*> >::~__vector_base()@plt>
    0x2248702: mov    rdi,rbx
    0x2248705: pop    rbx
    0x2248706: jmp    1ef84b0 <std::__1::__vector_base<GameCore::Definition::Policy*, std::__1::allocator<GameCore::Definition::Policy*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x22486f0";
}
// XP2 pending 0x22a3380
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::clear() {
    /* XP2 assembly
    0x22a3380: push   r15
    0x22a3382: push   r14
    0x22a3384: push   rbx
    0x22a3385: mov    r14,rdi
    0x22a3388: mov    rbx,QWORD PTR [r14]
    0x22a338b: mov    r15,QWORD PTR [r14+0x8]
    0x22a338f: cmp    rbx,r15
    0x22a3392: je     22a33b7
    0x22a3394: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a33a0: mov    rdi,QWORD PTR [rbx]
    0x22a33a3: test   rdi,rdi
    0x22a33a6: je     22a33ae
    0x22a33a8: mov    rax,QWORD PTR [rdi]
    0x22a33ab: call   QWORD PTR [rax+0x8]
    0x22a33ae: add    rbx,0x8
    0x22a33b2: cmp    r15,rbx
    0x22a33b5: jne    22a33a0
    0x22a33b7: mov    rax,QWORD PTR [r14]
    0x22a33ba: mov    rcx,QWORD PTR [r14+0x18]
    0x22a33be: mov    QWORD PTR [r14+0x8],rax
    0x22a33c2: mov    QWORD PTR [r14+0x20],rcx
    0x22a33c6: pop    rbx
    0x22a33c7: pop    r14
    0x22a33c9: pop    r15
    0x22a33cb: ret
    */
    throw "TODO: reconstruct 0x22a3380";
}
// XP2 pending 0x22ef7f0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22ef7f0: push   r14
    0x22ef7f2: push   rbx
    0x22ef7f3: push   rax
    0x22ef7f4: mov    rbx,rdi
    0x22ef7f7: mov    r14d,esi
    0x22ef7fa: mov    rsi,r14
    0x22ef7fd: call   1e520d0 <std::__1::vector<GameCore::Definition::Policy*, std::__1::allocator<GameCore::Definition::Policy*> >::reserve(unsigned long)@plt>
    0x22ef802: add    rbx,0x18
    0x22ef806: mov    rdi,rbx
    0x22ef809: mov    rsi,r14
    0x22ef80c: add    rsp,0x8
    0x22ef810: pop    rbx
    0x22ef811: pop    r14
    0x22ef813: jmp    1e520d0 <std::__1::vector<GameCore::Definition::Policy*, std::__1::allocator<GameCore::Definition::Policy*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22ef7f0";
}
// XP2 pending 0x22ef830
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::push_back(GameCore::Definition::Policy * value) {
    /* XP2 assembly
    0x22ef830: push   r14
    0x22ef832: push   rbx
    0x22ef833: push   rax
    0x22ef834: mov    rbx,rdi
    0x22ef837: mov    QWORD PTR [rsp],rsi
    0x22ef83b: test   rsi,rsi
    0x22ef83e: je     22ef888
    0x22ef840: mov    rax,QWORD PTR [rbx+0x8]
    0x22ef844: cmp    rax,QWORD PTR [rbx+0x10]
    0x22ef848: jae    22ef858
    0x22ef84a: mov    rcx,QWORD PTR [rsp]
    0x22ef84e: mov    QWORD PTR [rax],rcx
    0x22ef851: add    QWORD PTR [rbx+0x8],0x8
    0x22ef856: jmp    22ef863
    0x22ef858: mov    rsi,rsp
    0x22ef85b: mov    rdi,rbx
    0x22ef85e: call   1ea2610 <void std::__1::vector<GameCore::Definition::Policy*, std::__1::allocator<GameCore::Definition::Policy*> >::__emplace_back_slow_path<GameCore::Definition::Policy*&>(GameCore::Definition::Policy*&)@plt>
    0x22ef863: mov    rdi,QWORD PTR [rbx+0x18]
    0x22ef867: mov    rsi,QWORD PTR [rbx+0x20]
    0x22ef86b: lea    rbx,[rbx+0x18]
    0x22ef86f: mov    r14,rsp
    0x22ef872: mov    rdx,r14
    0x22ef875: call   1e9b130 <std::__1::__wrap_iter<GameCore::Definition::Policy**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Policy**>, GameCore::Definition::Policy*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::push_back(GameCore::Definition::Policy*)::{lambda(GameCore::Definition::Policy const*, GameCore::Definition::Policy const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Policy**>, std::__1::__wrap_iter<GameCore::Definition::Policy**>, GameCore::Definition::Policy* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::push_back(GameCore::Definition::Policy*)::{lambda(GameCore::Definition::Policy const*, GameCore::Definition::Policy const*)#1})@plt>
    0x22ef87a: mov    rdi,rbx
    0x22ef87d: mov    rsi,rax
    0x22ef880: mov    rdx,r14
    0x22ef883: call   1edce60 <std::__1::__wrap_iter<GameCore::Definition::Policy**> std::__1::vector<GameCore::Definition::Policy*, std::__1::allocator<GameCore::Definition::Policy*> >::emplace<GameCore::Definition::Policy*&>(std::__1::__wrap_iter<GameCore::Definition::Policy* const*>, GameCore::Definition::Policy*&)@plt>
    0x22ef888: add    rsp,0x8
    0x22ef88c: pop    rbx
    0x22ef88d: pop    r14
    0x22ef88f: ret
    */
    throw "TODO: reconstruct 0x22ef830";
}
// XP2 pending 0x229a730
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::begin() {
    /* XP2 assembly
    0x229a730: mov    rax,QWORD PTR [rdi]
    0x229a733: ret
    */
    throw "TODO: reconstruct 0x229a730";
}
// XP2 pending 0x203b120
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::begin() const {
    /* XP2 assembly
    0x203b120: mov    rax,QWORD PTR [rdi]
    0x203b123: ret
    */
    throw "TODO: reconstruct 0x203b120";
}
// XP2 pending 0x229a740
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::end() {
    /* XP2 assembly
    0x229a740: mov    rax,QWORD PTR [rdi+0x8]
    0x229a744: ret
    */
    throw "TODO: reconstruct 0x229a740";
}
// XP2 pending 0x203b130
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::end() const {
    /* XP2 assembly
    0x203b130: mov    rax,QWORD PTR [rdi+0x8]
    0x203b134: ret
    */
    throw "TODO: reconstruct 0x203b130";
}
// XP2 pending 0x210c780
const GameCore::Definition::Policy * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x210c780: push   rbp
    0x210c781: push   r15
    0x210c783: push   r14
    0x210c785: push   rbx
    0x210c786: push   rax
    0x210c787: mov    r15d,esi
    0x210c78a: mov    rbx,QWORD PTR [rdi]
    0x210c78d: mov    rbp,QWORD PTR [rdi+0x8]
    0x210c791: xor    r14d,r14d
    0x210c794: cmp    rbx,rbp
    0x210c797: je     210c7bb
    0x210c799: nop    DWORD PTR [rax+0x0]
    0x210c7a0: mov    rdi,QWORD PTR [rbx]
    0x210c7a3: call   1e7f7b0 <GameCore::Definition::Policy::GetDatabaseRowId() const@plt>
    0x210c7a8: cmp    eax,r15d
    0x210c7ab: je     210c7b8
    0x210c7ad: add    rbx,0x8
    0x210c7b1: cmp    rbp,rbx
    0x210c7b4: jne    210c7a0
    0x210c7b6: jmp    210c7bb
    0x210c7b8: mov    r14,QWORD PTR [rbx]
    0x210c7bb: mov    rax,r14
    0x210c7be: add    rsp,0x8
    0x210c7c2: pop    rbx
    0x210c7c3: pop    r14
    0x210c7c5: pop    r15
    0x210c7c7: pop    rbp
    0x210c7c8: ret
    */
    throw "TODO: reconstruct 0x210c780";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>
// XP2 pending 0x22472e0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22472e0: xorps  xmm0,xmm0
    0x22472e3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x22472e7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x22472eb: movups XMMWORD PTR [rdi],xmm0
    0x22472ee: ret
    */
    throw "TODO: reconstruct 0x22472e0";
}
// XP2 pending 0x2248250
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2248250: push   rbx
    0x2248251: mov    rbx,rdi
    0x2248254: call   1f71240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::clear()@plt>
    0x2248259: lea    rdi,[rbx+0x18]
    0x224825d: call   1f06430 <std::__1::__vector_base<GameCore::Definition::Religion*, std::__1::allocator<GameCore::Definition::Religion*> >::~__vector_base()@plt>
    0x2248262: mov    rdi,rbx
    0x2248265: pop    rbx
    0x2248266: jmp    1f06430 <std::__1::__vector_base<GameCore::Definition::Religion*, std::__1::allocator<GameCore::Definition::Religion*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248250";
}
// XP2 pending 0x22a43b0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::clear() {
    /* XP2 assembly
    0x22a43b0: push   r15
    0x22a43b2: push   r14
    0x22a43b4: push   rbx
    0x22a43b5: mov    r14,rdi
    0x22a43b8: mov    rbx,QWORD PTR [r14]
    0x22a43bb: mov    r15,QWORD PTR [r14+0x8]
    0x22a43bf: cmp    rbx,r15
    0x22a43c2: je     22a43e7
    0x22a43c4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a43d0: mov    rdi,QWORD PTR [rbx]
    0x22a43d3: test   rdi,rdi
    0x22a43d6: je     22a43de
    0x22a43d8: mov    rax,QWORD PTR [rdi]
    0x22a43db: call   QWORD PTR [rax+0x8]
    0x22a43de: add    rbx,0x8
    0x22a43e2: cmp    r15,rbx
    0x22a43e5: jne    22a43d0
    0x22a43e7: mov    rax,QWORD PTR [r14]
    0x22a43ea: mov    rcx,QWORD PTR [r14+0x18]
    0x22a43ee: mov    QWORD PTR [r14+0x8],rax
    0x22a43f2: mov    QWORD PTR [r14+0x20],rcx
    0x22a43f6: pop    rbx
    0x22a43f7: pop    r14
    0x22a43f9: pop    r15
    0x22a43fb: ret
    */
    throw "TODO: reconstruct 0x22a43b0";
}
// XP2 pending 0x22fb960
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22fb960: push   r14
    0x22fb962: push   rbx
    0x22fb963: push   rax
    0x22fb964: mov    rbx,rdi
    0x22fb967: mov    r14d,esi
    0x22fb96a: mov    rsi,r14
    0x22fb96d: call   1f255c0 <std::__1::vector<GameCore::Definition::Religion*, std::__1::allocator<GameCore::Definition::Religion*> >::reserve(unsigned long)@plt>
    0x22fb972: add    rbx,0x18
    0x22fb976: mov    rdi,rbx
    0x22fb979: mov    rsi,r14
    0x22fb97c: add    rsp,0x8
    0x22fb980: pop    rbx
    0x22fb981: pop    r14
    0x22fb983: jmp    1f255c0 <std::__1::vector<GameCore::Definition::Religion*, std::__1::allocator<GameCore::Definition::Religion*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22fb960";
}
// XP2 pending 0x22fb9a0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::push_back(GameCore::Definition::Religion * value) {
    /* XP2 assembly
    0x22fb9a0: push   r14
    0x22fb9a2: push   rbx
    0x22fb9a3: push   rax
    0x22fb9a4: mov    rbx,rdi
    0x22fb9a7: mov    QWORD PTR [rsp],rsi
    0x22fb9ab: test   rsi,rsi
    0x22fb9ae: je     22fb9f8
    0x22fb9b0: mov    rax,QWORD PTR [rbx+0x8]
    0x22fb9b4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22fb9b8: jae    22fb9c8
    0x22fb9ba: mov    rcx,QWORD PTR [rsp]
    0x22fb9be: mov    QWORD PTR [rax],rcx
    0x22fb9c1: add    QWORD PTR [rbx+0x8],0x8
    0x22fb9c6: jmp    22fb9d3
    0x22fb9c8: mov    rsi,rsp
    0x22fb9cb: mov    rdi,rbx
    0x22fb9ce: call   1ebe180 <void std::__1::vector<GameCore::Definition::Religion*, std::__1::allocator<GameCore::Definition::Religion*> >::__emplace_back_slow_path<GameCore::Definition::Religion*&>(GameCore::Definition::Religion*&)@plt>
    0x22fb9d3: mov    rdi,QWORD PTR [rbx+0x18]
    0x22fb9d7: mov    rsi,QWORD PTR [rbx+0x20]
    0x22fb9db: lea    rbx,[rbx+0x18]
    0x22fb9df: mov    r14,rsp
    0x22fb9e2: mov    rdx,r14
    0x22fb9e5: call   1f2acf0 <std::__1::__wrap_iter<GameCore::Definition::Religion**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Religion**>, GameCore::Definition::Religion*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::push_back(GameCore::Definition::Religion*)::{lambda(GameCore::Definition::Religion const*, GameCore::Definition::Religion const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Religion**>, std::__1::__wrap_iter<GameCore::Definition::Religion**>, GameCore::Definition::Religion* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::push_back(GameCore::Definition::Religion*)::{lambda(GameCore::Definition::Religion const*, GameCore::Definition::Religion const*)#1})@plt>
    0x22fb9ea: mov    rdi,rbx
    0x22fb9ed: mov    rsi,rax
    0x22fb9f0: mov    rdx,r14
    0x22fb9f3: call   1fa6d10 <std::__1::__wrap_iter<GameCore::Definition::Religion**> std::__1::vector<GameCore::Definition::Religion*, std::__1::allocator<GameCore::Definition::Religion*> >::emplace<GameCore::Definition::Religion*&>(std::__1::__wrap_iter<GameCore::Definition::Religion* const*>, GameCore::Definition::Religion*&)@plt>
    0x22fb9f8: add    rsp,0x8
    0x22fb9fc: pop    rbx
    0x22fb9fd: pop    r14
    0x22fb9ff: ret
    */
    throw "TODO: reconstruct 0x22fb9a0";
}
// XP2 pending 0x231dc70
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::begin() {
    /* XP2 assembly
    0x231dc70: mov    rax,QWORD PTR [rdi]
    0x231dc73: ret
    */
    throw "TODO: reconstruct 0x231dc70";
}
// XP2 pending 0x217a4c0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::begin() const {
    /* XP2 assembly
    0x217a4c0: mov    rax,QWORD PTR [rdi]
    0x217a4c3: ret
    */
    throw "TODO: reconstruct 0x217a4c0";
}
// XP2 pending 0x231dc80
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::end() {
    /* XP2 assembly
    0x231dc80: mov    rax,QWORD PTR [rdi+0x8]
    0x231dc84: ret
    */
    throw "TODO: reconstruct 0x231dc80";
}
// XP2 pending 0x217a4d0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::end() const {
    /* XP2 assembly
    0x217a4d0: mov    rax,QWORD PTR [rdi+0x8]
    0x217a4d4: ret
    */
    throw "TODO: reconstruct 0x217a4d0";
}
// XP2 pending 0x2289e10
const GameCore::Definition::Religion * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2289e10: push   rbp
    0x2289e11: push   r15
    0x2289e13: push   r14
    0x2289e15: push   rbx
    0x2289e16: push   rax
    0x2289e17: mov    r15d,esi
    0x2289e1a: mov    rbx,QWORD PTR [rdi]
    0x2289e1d: mov    rbp,QWORD PTR [rdi+0x8]
    0x2289e21: xor    r14d,r14d
    0x2289e24: cmp    rbx,rbp
    0x2289e27: je     2289e4b
    0x2289e29: nop    DWORD PTR [rax+0x0]
    0x2289e30: mov    rdi,QWORD PTR [rbx]
    0x2289e33: call   1f88600 <GameCore::Definition::Religion::GetDatabaseRowId() const@plt>
    0x2289e38: cmp    eax,r15d
    0x2289e3b: je     2289e48
    0x2289e3d: add    rbx,0x8
    0x2289e41: cmp    rbp,rbx
    0x2289e44: jne    2289e30
    0x2289e46: jmp    2289e4b
    0x2289e48: mov    r14,QWORD PTR [rbx]
    0x2289e4b: mov    rax,r14
    0x2289e4e: add    rsp,0x8
    0x2289e52: pop    rbx
    0x2289e53: pop    r14
    0x2289e55: pop    r15
    0x2289e57: pop    rbp
    0x2289e58: ret
    */
    throw "TODO: reconstruct 0x2289e10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>
// XP2 pending 0x22467e0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22467e0: xorps  xmm0,xmm0
    0x22467e3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x22467e7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x22467eb: movups XMMWORD PTR [rdi],xmm0
    0x22467ee: ret
    */
    throw "TODO: reconstruct 0x22467e0";
}
// XP2 pending 0x2249850
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2249850: push   rbx
    0x2249851: mov    rbx,rdi
    0x2249854: call   1ee62a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>::clear()@plt>
    0x2249859: lea    rdi,[rbx+0x18]
    0x224985d: call   1fb21c0 <std::__1::__vector_base<GameCore::Definition::Defeat*, std::__1::allocator<GameCore::Definition::Defeat*> >::~__vector_base()@plt>
    0x2249862: mov    rdi,rbx
    0x2249865: pop    rbx
    0x2249866: jmp    1fb21c0 <std::__1::__vector_base<GameCore::Definition::Defeat*, std::__1::allocator<GameCore::Definition::Defeat*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2249850";
}
// XP2 pending 0x229f6b0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>::clear() {
    /* XP2 assembly
    0x229f6b0: push   r15
    0x229f6b2: push   r14
    0x229f6b4: push   rbx
    0x229f6b5: mov    r14,rdi
    0x229f6b8: mov    rbx,QWORD PTR [r14]
    0x229f6bb: mov    r15,QWORD PTR [r14+0x8]
    0x229f6bf: cmp    rbx,r15
    0x229f6c2: je     229f6e7
    0x229f6c4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229f6d0: mov    rdi,QWORD PTR [rbx]
    0x229f6d3: test   rdi,rdi
    0x229f6d6: je     229f6de
    0x229f6d8: mov    rax,QWORD PTR [rdi]
    0x229f6db: call   QWORD PTR [rax+0x8]
    0x229f6de: add    rbx,0x8
    0x229f6e2: cmp    r15,rbx
    0x229f6e5: jne    229f6d0
    0x229f6e7: mov    rax,QWORD PTR [r14]
    0x229f6ea: mov    rcx,QWORD PTR [r14+0x18]
    0x229f6ee: mov    QWORD PTR [r14+0x8],rax
    0x229f6f2: mov    QWORD PTR [r14+0x20],rcx
    0x229f6f6: pop    rbx
    0x229f6f7: pop    r14
    0x229f6f9: pop    r15
    0x229f6fb: ret
    */
    throw "TODO: reconstruct 0x229f6b0";
}
// XP2 pending 0x22bbac0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22bbac0: push   r14
    0x22bbac2: push   rbx
    0x22bbac3: push   rax
    0x22bbac4: mov    rbx,rdi
    0x22bbac7: mov    r14d,esi
    0x22bbaca: mov    rsi,r14
    0x22bbacd: call   1e7d5e0 <std::__1::vector<GameCore::Definition::Defeat*, std::__1::allocator<GameCore::Definition::Defeat*> >::reserve(unsigned long)@plt>
    0x22bbad2: add    rbx,0x18
    0x22bbad6: mov    rdi,rbx
    0x22bbad9: mov    rsi,r14
    0x22bbadc: add    rsp,0x8
    0x22bbae0: pop    rbx
    0x22bbae1: pop    r14
    0x22bbae3: jmp    1e7d5e0 <std::__1::vector<GameCore::Definition::Defeat*, std::__1::allocator<GameCore::Definition::Defeat*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22bbac0";
}
// XP2 pending 0x22bbb10
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>::push_back(GameCore::Definition::Defeat * value) {
    /* XP2 assembly
    0x22bbb10: push   r14
    0x22bbb12: push   rbx
    0x22bbb13: push   rax
    0x22bbb14: mov    rbx,rdi
    0x22bbb17: mov    QWORD PTR [rsp],rsi
    0x22bbb1b: test   rsi,rsi
    0x22bbb1e: je     22bbb68
    0x22bbb20: mov    rax,QWORD PTR [rbx+0x8]
    0x22bbb24: cmp    rax,QWORD PTR [rbx+0x10]
    0x22bbb28: jae    22bbb38
    0x22bbb2a: mov    rcx,QWORD PTR [rsp]
    0x22bbb2e: mov    QWORD PTR [rax],rcx
    0x22bbb31: add    QWORD PTR [rbx+0x8],0x8
    0x22bbb36: jmp    22bbb43
    0x22bbb38: mov    rsi,rsp
    0x22bbb3b: mov    rdi,rbx
    0x22bbb3e: call   1f5c1f0 <void std::__1::vector<GameCore::Definition::Defeat*, std::__1::allocator<GameCore::Definition::Defeat*> >::__emplace_back_slow_path<GameCore::Definition::Defeat*&>(GameCore::Definition::Defeat*&)@plt>
    0x22bbb43: mov    rdi,QWORD PTR [rbx+0x18]
    0x22bbb47: mov    rsi,QWORD PTR [rbx+0x20]
    0x22bbb4b: lea    rbx,[rbx+0x18]
    0x22bbb4f: mov    r14,rsp
    0x22bbb52: mov    rdx,r14
    0x22bbb55: call   1f43e60 <std::__1::__wrap_iter<GameCore::Definition::Defeat**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Defeat**>, GameCore::Definition::Defeat*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>::push_back(GameCore::Definition::Defeat*)::{lambda(GameCore::Definition::Defeat const*, GameCore::Definition::Defeat const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Defeat**>, std::__1::__wrap_iter<GameCore::Definition::Defeat**>, GameCore::Definition::Defeat* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>::push_back(GameCore::Definition::Defeat*)::{lambda(GameCore::Definition::Defeat const*, GameCore::Definition::Defeat const*)#1})@plt>
    0x22bbb5a: mov    rdi,rbx
    0x22bbb5d: mov    rsi,rax
    0x22bbb60: mov    rdx,r14
    0x22bbb63: call   1eb7b90 <std::__1::__wrap_iter<GameCore::Definition::Defeat**> std::__1::vector<GameCore::Definition::Defeat*, std::__1::allocator<GameCore::Definition::Defeat*> >::emplace<GameCore::Definition::Defeat*&>(std::__1::__wrap_iter<GameCore::Definition::Defeat* const*>, GameCore::Definition::Defeat*&)@plt>
    0x22bbb68: add    rsp,0x8
    0x22bbb6c: pop    rbx
    0x22bbb6d: pop    r14
    0x22bbb6f: ret
    */
    throw "TODO: reconstruct 0x22bbb10";
}
// XP2 pending 0x231b640
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>::begin() {
    /* XP2 assembly
    0x231b640: mov    rax,QWORD PTR [rdi]
    0x231b643: ret
    */
    throw "TODO: reconstruct 0x231b640";
}
// XP2 pending 0x2a349c0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>::begin() const {
    /* XP2 assembly
    0x2a349c0: mov    rax,QWORD PTR [rdi]
    0x2a349c3: ret
    */
    throw "TODO: reconstruct 0x2a349c0";
}
// XP2 pending 0x231b650
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>::end() {
    /* XP2 assembly
    0x231b650: mov    rax,QWORD PTR [rdi+0x8]
    0x231b654: ret
    */
    throw "TODO: reconstruct 0x231b650";
}
// XP2 pending 0x2a349d0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>::end() const {
    /* XP2 assembly
    0x2a349d0: mov    rax,QWORD PTR [rdi+0x8]
    0x2a349d4: ret
    */
    throw "TODO: reconstruct 0x2a349d0";
}
#endif // XP2 scaffold
