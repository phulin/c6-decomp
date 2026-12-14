
#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>
// XP2 pending 0x22470e0
c6::ProjectDefinitions::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22470e0: xorps  xmm0,xmm0
    0x22470e3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x22470e7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x22470eb: movups XMMWORD PTR [rdi],xmm0
    0x22470ee: ret
    */
    throw "TODO: reconstruct 0x22470e0";
}
// XP2 pending 0x2248650
c6::ProjectDefinitions::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2248650: push   rbx
    0x2248651: mov    rbx,rdi
    0x2248654: call   1e7a4f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::clear()@plt>
    0x2248659: lea    rdi,[rbx+0x18]
    0x224865d: call   1f54e60 <std::__1::__vector_base<GameCore::Definition::Project*, std::__1::allocator<GameCore::Definition::Project*> >::~__vector_base()@plt>
    0x2248662: mov    rdi,rbx
    0x2248665: pop    rbx
    0x2248666: jmp    1f54e60 <std::__1::__vector_base<GameCore::Definition::Project*, std::__1::allocator<GameCore::Definition::Project*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248650";
}
// XP2 pending 0x22a35b0
void c6::ProjectDefinitions::clear() {
    /* XP2 assembly
    0x22a35b0: push   r15
    0x22a35b2: push   r14
    0x22a35b4: push   rbx
    0x22a35b5: mov    r14,rdi
    0x22a35b8: mov    rbx,QWORD PTR [r14]
    0x22a35bb: mov    r15,QWORD PTR [r14+0x8]
    0x22a35bf: cmp    rbx,r15
    0x22a35c2: je     22a35e7
    0x22a35c4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a35d0: mov    rdi,QWORD PTR [rbx]
    0x22a35d3: test   rdi,rdi
    0x22a35d6: je     22a35de
    0x22a35d8: mov    rax,QWORD PTR [rdi]
    0x22a35db: call   QWORD PTR [rax+0x8]
    0x22a35de: add    rbx,0x8
    0x22a35e2: cmp    r15,rbx
    0x22a35e5: jne    22a35d0
    0x22a35e7: mov    rax,QWORD PTR [r14]
    0x22a35ea: mov    rcx,QWORD PTR [r14+0x18]
    0x22a35ee: mov    QWORD PTR [r14+0x8],rax
    0x22a35f2: mov    QWORD PTR [r14+0x20],rcx
    0x22a35f6: pop    rbx
    0x22a35f7: pop    r14
    0x22a35f9: pop    r15
    0x22a35fb: ret
    */
    throw "TODO: reconstruct 0x22a35b0";
}
// XP2 pending 0x22f1120
void c6::ProjectDefinitions::reserve(uint32_t count) {
    /* XP2 assembly
    0x22f1120: push   r14
    0x22f1122: push   rbx
    0x22f1123: push   rax
    0x22f1124: mov    rbx,rdi
    0x22f1127: mov    r14d,esi
    0x22f112a: mov    rsi,r14
    0x22f112d: call   1f5e1a0 <std::__1::vector<GameCore::Definition::Project*, std::__1::allocator<GameCore::Definition::Project*> >::reserve(unsigned long)@plt>
    0x22f1132: add    rbx,0x18
    0x22f1136: mov    rdi,rbx
    0x22f1139: mov    rsi,r14
    0x22f113c: add    rsp,0x8
    0x22f1140: pop    rbx
    0x22f1141: pop    r14
    0x22f1143: jmp    1f5e1a0 <std::__1::vector<GameCore::Definition::Project*, std::__1::allocator<GameCore::Definition::Project*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22f1120";
}
// XP2 pending 0x22f1160
void c6::ProjectDefinitions::push_back(GameCore::Definition::Project * value) {
    /* XP2 assembly
    0x22f1160: push   r14
    0x22f1162: push   rbx
    0x22f1163: push   rax
    0x22f1164: mov    rbx,rdi
    0x22f1167: mov    QWORD PTR [rsp],rsi
    0x22f116b: test   rsi,rsi
    0x22f116e: je     22f11b8
    0x22f1170: mov    rax,QWORD PTR [rbx+0x8]
    0x22f1174: cmp    rax,QWORD PTR [rbx+0x10]
    0x22f1178: jae    22f1188
    0x22f117a: mov    rcx,QWORD PTR [rsp]
    0x22f117e: mov    QWORD PTR [rax],rcx
    0x22f1181: add    QWORD PTR [rbx+0x8],0x8
    0x22f1186: jmp    22f1193
    0x22f1188: mov    rsi,rsp
    0x22f118b: mov    rdi,rbx
    0x22f118e: call   1efd2b0 <void std::__1::vector<GameCore::Definition::Project*, std::__1::allocator<GameCore::Definition::Project*> >::__emplace_back_slow_path<GameCore::Definition::Project*&>(GameCore::Definition::Project*&)@plt>
    0x22f1193: mov    rdi,QWORD PTR [rbx+0x18]
    0x22f1197: mov    rsi,QWORD PTR [rbx+0x20]
    0x22f119b: lea    rbx,[rbx+0x18]
    0x22f119f: mov    r14,rsp
    0x22f11a2: mov    rdx,r14
    0x22f11a5: call   1f8b6f0 <std::__1::__wrap_iter<GameCore::Definition::Project**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Project**>, GameCore::Definition::Project*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::push_back(GameCore::Definition::Project*)::{lambda(GameCore::Definition::Project const*, GameCore::Definition::Project const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Project**>, std::__1::__wrap_iter<GameCore::Definition::Project**>, GameCore::Definition::Project* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::push_back(GameCore::Definition::Project*)::{lambda(GameCore::Definition::Project const*, GameCore::Definition::Project const*)#1})@plt>
    0x22f11aa: mov    rdi,rbx
    0x22f11ad: mov    rsi,rax
    0x22f11b0: mov    rdx,r14
    0x22f11b3: call   1e7c160 <std::__1::__wrap_iter<GameCore::Definition::Project**> std::__1::vector<GameCore::Definition::Project*, std::__1::allocator<GameCore::Definition::Project*> >::emplace<GameCore::Definition::Project*&>(std::__1::__wrap_iter<GameCore::Definition::Project* const*>, GameCore::Definition::Project*&)@plt>
    0x22f11b8: add    rsp,0x8
    0x22f11bc: pop    rbx
    0x22f11bd: pop    r14
    0x22f11bf: ret
    */
    throw "TODO: reconstruct 0x22f1160";
}
// XP2 pending 0x229abf0
c6::ProjectDefinitions::iterator c6::ProjectDefinitions::begin() {
    /* XP2 assembly
    0x229abf0: mov    rax,QWORD PTR [rdi]
    0x229abf3: ret
    */
    throw "TODO: reconstruct 0x229abf0";
}
// XP2 pending 0x1fe2750
c6::ProjectDefinitions::const_iterator c6::ProjectDefinitions::begin() const {
    /* XP2 assembly
    0x1fe2750: mov    rax,QWORD PTR [rdi]
    0x1fe2753: ret
    */
    throw "TODO: reconstruct 0x1fe2750";
}
// XP2 pending 0x229ac00
c6::ProjectDefinitions::iterator c6::ProjectDefinitions::end() {
    /* XP2 assembly
    0x229ac00: mov    rax,QWORD PTR [rdi+0x8]
    0x229ac04: ret
    */
    throw "TODO: reconstruct 0x229ac00";
}
// XP2 pending 0x1fe2760
c6::ProjectDefinitions::const_iterator c6::ProjectDefinitions::end() const {
    /* XP2 assembly
    0x1fe2760: mov    rax,QWORD PTR [rdi+0x8]
    0x1fe2764: ret
    */
    throw "TODO: reconstruct 0x1fe2760";
}
// XP2 pending 0x210e360
const GameCore::Definition::Project * c6::ProjectDefinitions::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x210e360: push   rbp
    0x210e361: push   r15
    0x210e363: push   r14
    0x210e365: push   rbx
    0x210e366: push   rax
    0x210e367: mov    r15d,esi
    0x210e36a: mov    rbx,QWORD PTR [rdi]
    0x210e36d: mov    rbp,QWORD PTR [rdi+0x8]
    0x210e371: xor    r14d,r14d
    0x210e374: cmp    rbx,rbp
    0x210e377: je     210e39b
    0x210e379: nop    DWORD PTR [rax+0x0]
    0x210e380: mov    rdi,QWORD PTR [rbx]
    0x210e383: call   1f79110 <GameCore::Definition::Project::GetDatabaseRowId() const@plt>
    0x210e388: cmp    eax,r15d
    0x210e38b: je     210e398
    0x210e38d: add    rbx,0x8
    0x210e391: cmp    rbp,rbx
    0x210e394: jne    210e380
    0x210e396: jmp    210e39b
    0x210e398: mov    r14,QWORD PTR [rbx]
    0x210e39b: mov    rax,r14
    0x210e39e: add    rsp,0x8
    0x210e3a2: pop    rbx
    0x210e3a3: pop    r14
    0x210e3a5: pop    r15
    0x210e3a7: pop    rbp
    0x210e3a8: ret
    */
    throw "TODO: reconstruct 0x210e360";
}
#endif // XP2 scaffold
