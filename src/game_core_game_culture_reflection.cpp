
#if 0 // XP2 scaffold
// GameCore::GameCulture::Reflection::CivicNode1
// XP2 pending 0x2746870
GameCore::GameCulture::Reflection::CivicNode1::~CivicNode1() {
    /* XP2 assembly
    0x2746870: add    rdi,0x8
    0x2746874: jmp    1f954c0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::~vector()@plt>
    */
    throw "TODO: reconstruct 0x2746870";
}
// XP2 pending 0x2746a00
GameCore::GameCulture::Reflection::CivicNode1::CivicNode1() {
    /* XP2 assembly
    0x2746a00: push   rbx
    0x2746a01: mov    rbx,rdi
    0x2746a04: lea    rdi,[rbx+0x4]
    0x2746a08: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x2746a0d: add    rbx,0x8
    0x2746a11: mov    rdi,rbx
    0x2746a14: pop    rbx
    0x2746a15: jmp    1f3afd0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::vector()@plt>
    */
    throw "TODO: reconstruct 0x2746a00";
}
// XP2 pending 0x2746ca0
GameCore::GameCulture::Reflection::CivicNode1::CivicNode1(const GameCore::GameCulture::Reflection::CivicNode1 &) {
    /* XP2 assembly
    0x2746ca0: push   r14
    0x2746ca2: push   rbx
    0x2746ca3: push   rax
    0x2746ca4: mov    r14,rsi
    0x2746ca7: mov    rbx,rdi
    0x2746caa: mov    eax,DWORD PTR [r14]
    0x2746cad: mov    DWORD PTR [rbx],eax
    0x2746caf: lea    rdi,[rbx+0x4]
    0x2746cb3: lea    rsi,[r14+0x4]
    0x2746cb7: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2746cbc: add    rbx,0x8
    0x2746cc0: add    r14,0x8
    0x2746cc4: mov    rdi,rbx
    0x2746cc7: mov    rsi,r14
    0x2746cca: add    rsp,0x8
    0x2746cce: pop    rbx
    0x2746ccf: pop    r14
    0x2746cd1: jmp    1e3a570 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::vector(eastl::vector<GameCore::CivicTypes, eastl::allocator> const&)@plt>
    */
    throw "TODO: reconstruct 0x2746ca0";
}
// XP2 pending 0x2746f20
GameCore::GameCulture::Reflection::CivicNode1::CivicNode1(GameCore::GameCulture::Reflection::CivicNode1 &&) {
    /* XP2 assembly
    0x2746f20: push   r14
    0x2746f22: push   rbx
    0x2746f23: push   rax
    0x2746f24: mov    r14,rsi
    0x2746f27: mov    rbx,rdi
    0x2746f2a: mov    eax,DWORD PTR [r14]
    0x2746f2d: mov    DWORD PTR [rbx],eax
    0x2746f2f: lea    rdi,[rbx+0x4]
    0x2746f33: lea    rsi,[r14+0x4]
    0x2746f37: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2746f3c: add    rbx,0x8
    0x2746f40: add    r14,0x8
    0x2746f44: mov    rdi,rbx
    0x2746f47: mov    rsi,r14
    0x2746f4a: add    rsp,0x8
    0x2746f4e: pop    rbx
    0x2746f4f: pop    r14
    0x2746f51: jmp    1f490b0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::vector(eastl::vector<GameCore::CivicTypes, eastl::allocator>&&)@plt>
    */
    throw "TODO: reconstruct 0x2746f20";
}
// XP2 pending 0x2746fe0
GameCore::GameCulture::Reflection::CivicNode1 & GameCore::GameCulture::Reflection::CivicNode1::operator=(GameCore::GameCulture::Reflection::CivicNode1 &&) {
    /* XP2 assembly
    0x2746fe0: push   r14
    0x2746fe2: push   rbx
    0x2746fe3: push   rax
    0x2746fe4: mov    rbx,rsi
    0x2746fe7: mov    r14,rdi
    0x2746fea: mov    eax,DWORD PTR [rbx]
    0x2746fec: mov    DWORD PTR [r14],eax
    0x2746fef: lea    rdi,[r14+0x4]
    0x2746ff3: lea    rsi,[rbx+0x4]
    0x2746ff7: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2746ffc: lea    rdi,[r14+0x8]
    0x2747000: add    rbx,0x8
    0x2747004: mov    rsi,rbx
    0x2747007: call   1f40740 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::operator=(eastl::vector<GameCore::CivicTypes, eastl::allocator>&&)@plt>
    0x274700c: mov    rax,r14
    0x274700f: add    rsp,0x8
    0x2747013: pop    rbx
    0x2747014: pop    r14
    0x2747016: ret
    */
    throw "TODO: reconstruct 0x2746fe0";
}
// XP2 pending 0x2747060
GameCore::GameCulture::Reflection::CivicNode1 & GameCore::GameCulture::Reflection::CivicNode1::operator=(const GameCore::GameCulture::Reflection::CivicNode1 &) {
    /* XP2 assembly
    0x2747060: push   r14
    0x2747062: push   rbx
    0x2747063: push   rax
    0x2747064: mov    rbx,rsi
    0x2747067: mov    r14,rdi
    0x274706a: mov    eax,DWORD PTR [rbx]
    0x274706c: mov    DWORD PTR [r14],eax
    0x274706f: lea    rdi,[r14+0x4]
    0x2747073: lea    rsi,[rbx+0x4]
    0x2747077: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x274707c: lea    rdi,[r14+0x8]
    0x2747080: add    rbx,0x8
    0x2747084: mov    rsi,rbx
    0x2747087: call   1f31f80 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::operator=(eastl::vector<GameCore::CivicTypes, eastl::allocator> const&)@plt>
    0x274708c: mov    rax,r14
    0x274708f: add    rsp,0x8
    0x2747093: pop    rbx
    0x2747094: pop    r14
    0x2747096: ret
    */
    throw "TODO: reconstruct 0x2747060";
}
// XP2 pending 0x2746910
bool GameCore::GameCulture::Reflection::CivicNode1::operator==(const GameCore::GameCulture::Reflection::CivicNode1 & rhs) const {
    /* XP2 assembly
    0x2746910: push   r14
    0x2746912: push   rbx
    0x2746913: push   rax
    0x2746914: mov    r14,rsi
    0x2746917: mov    rbx,rdi
    0x274691a: mov    eax,DWORD PTR [rbx]
    0x274691c: cmp    eax,DWORD PTR [r14]
    0x274691f: jne    274694c
    0x2746921: lea    rdi,[rbx+0x4]
    0x2746925: lea    rsi,[r14+0x4]
    0x2746929: call   1f24c70 <FixedPointT<8u>::operator==(FixedPointT<8u> const&) const@plt>
    0x274692e: test   al,al
    0x2746930: je     274694c
    0x2746932: add    rbx,0x8
    0x2746936: add    r14,0x8
    0x274693a: mov    rdi,rbx
    0x274693d: mov    rsi,r14
    0x2746940: add    rsp,0x8
    0x2746944: pop    rbx
    0x2746945: pop    r14
    0x2746947: jmp    1fa6df0 <bool eastl::operator==<GameCore::CivicTypes, eastl::allocator>(eastl::vector<GameCore::CivicTypes, eastl::allocator> const&, eastl::vector<GameCore::CivicTypes, eastl::allocator> const&)@plt>
    0x274694c: xor    eax,eax
    0x274694e: add    rsp,0x8
    0x2746952: pop    rbx
    0x2746953: pop    r14
    0x2746955: ret
    */
    throw "TODO: reconstruct 0x2746910";
}
#endif // XP2 scaffold
