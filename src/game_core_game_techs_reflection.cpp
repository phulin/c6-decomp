
#if 0 // XP2 scaffold
// GameCore::GameTechs::Reflection::TechNode1
// XP2 pending 0x276a3a0
GameCore::GameTechs::Reflection::TechNode1::~TechNode1() {
    /* XP2 assembly
    0x276a3a0: add    rdi,0x8
    0x276a3a4: jmp    1f88920 <eastl::vector<GameCore::TechTypes, eastl::allocator>::~vector()@plt>
    */
    throw "TODO: reconstruct 0x276a3a0";
}
// XP2 pending 0x276a510
GameCore::GameTechs::Reflection::TechNode1::TechNode1() {
    /* XP2 assembly
    0x276a510: push   rbx
    0x276a511: mov    rbx,rdi
    0x276a514: lea    rdi,[rbx+0x4]
    0x276a518: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x276a51d: add    rbx,0x8
    0x276a521: mov    rdi,rbx
    0x276a524: pop    rbx
    0x276a525: jmp    1f2dfa0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::vector()@plt>
    */
    throw "TODO: reconstruct 0x276a510";
}
// XP2 pending 0x276a7b0
GameCore::GameTechs::Reflection::TechNode1::TechNode1(const GameCore::GameTechs::Reflection::TechNode1 &) {
    /* XP2 assembly
    0x276a7b0: push   r14
    0x276a7b2: push   rbx
    0x276a7b3: push   rax
    0x276a7b4: mov    r14,rsi
    0x276a7b7: mov    rbx,rdi
    0x276a7ba: mov    eax,DWORD PTR [r14]
    0x276a7bd: mov    DWORD PTR [rbx],eax
    0x276a7bf: lea    rdi,[rbx+0x4]
    0x276a7c3: lea    rsi,[r14+0x4]
    0x276a7c7: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x276a7cc: add    rbx,0x8
    0x276a7d0: add    r14,0x8
    0x276a7d4: mov    rdi,rbx
    0x276a7d7: mov    rsi,r14
    0x276a7da: add    rsp,0x8
    0x276a7de: pop    rbx
    0x276a7df: pop    r14
    0x276a7e1: jmp    1e470d0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::vector(eastl::vector<GameCore::TechTypes, eastl::allocator> const&)@plt>
    */
    throw "TODO: reconstruct 0x276a7b0";
}
// XP2 pending 0x276aa30
GameCore::GameTechs::Reflection::TechNode1::TechNode1(GameCore::GameTechs::Reflection::TechNode1 &&) {
    /* XP2 assembly
    0x276aa30: push   r14
    0x276aa32: push   rbx
    0x276aa33: push   rax
    0x276aa34: mov    r14,rsi
    0x276aa37: mov    rbx,rdi
    0x276aa3a: mov    eax,DWORD PTR [r14]
    0x276aa3d: mov    DWORD PTR [rbx],eax
    0x276aa3f: lea    rdi,[rbx+0x4]
    0x276aa43: lea    rsi,[r14+0x4]
    0x276aa47: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x276aa4c: add    rbx,0x8
    0x276aa50: add    r14,0x8
    0x276aa54: mov    rdi,rbx
    0x276aa57: mov    rsi,r14
    0x276aa5a: add    rsp,0x8
    0x276aa5e: pop    rbx
    0x276aa5f: pop    r14
    0x276aa61: jmp    1e73d50 <eastl::vector<GameCore::TechTypes, eastl::allocator>::vector(eastl::vector<GameCore::TechTypes, eastl::allocator>&&)@plt>
    */
    throw "TODO: reconstruct 0x276aa30";
}
// XP2 pending 0x276aaf0
GameCore::GameTechs::Reflection::TechNode1 & GameCore::GameTechs::Reflection::TechNode1::operator=(GameCore::GameTechs::Reflection::TechNode1 &&) {
    /* XP2 assembly
    0x276aaf0: push   r14
    0x276aaf2: push   rbx
    0x276aaf3: push   rax
    0x276aaf4: mov    rbx,rsi
    0x276aaf7: mov    r14,rdi
    0x276aafa: mov    eax,DWORD PTR [rbx]
    0x276aafc: mov    DWORD PTR [r14],eax
    0x276aaff: lea    rdi,[r14+0x4]
    0x276ab03: lea    rsi,[rbx+0x4]
    0x276ab07: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x276ab0c: lea    rdi,[r14+0x8]
    0x276ab10: add    rbx,0x8
    0x276ab14: mov    rsi,rbx
    0x276ab17: call   1f98730 <eastl::vector<GameCore::TechTypes, eastl::allocator>::operator=(eastl::vector<GameCore::TechTypes, eastl::allocator>&&)@plt>
    0x276ab1c: mov    rax,r14
    0x276ab1f: add    rsp,0x8
    0x276ab23: pop    rbx
    0x276ab24: pop    r14
    0x276ab26: ret
    */
    throw "TODO: reconstruct 0x276aaf0";
}
// XP2 pending 0x276ab70
GameCore::GameTechs::Reflection::TechNode1 & GameCore::GameTechs::Reflection::TechNode1::operator=(const GameCore::GameTechs::Reflection::TechNode1 &) {
    /* XP2 assembly
    0x276ab70: push   r14
    0x276ab72: push   rbx
    0x276ab73: push   rax
    0x276ab74: mov    rbx,rsi
    0x276ab77: mov    r14,rdi
    0x276ab7a: mov    eax,DWORD PTR [rbx]
    0x276ab7c: mov    DWORD PTR [r14],eax
    0x276ab7f: lea    rdi,[r14+0x4]
    0x276ab83: lea    rsi,[rbx+0x4]
    0x276ab87: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x276ab8c: lea    rdi,[r14+0x8]
    0x276ab90: add    rbx,0x8
    0x276ab94: mov    rsi,rbx
    0x276ab97: call   1e872e0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::operator=(eastl::vector<GameCore::TechTypes, eastl::allocator> const&)@plt>
    0x276ab9c: mov    rax,r14
    0x276ab9f: add    rsp,0x8
    0x276aba3: pop    rbx
    0x276aba4: pop    r14
    0x276aba6: ret
    */
    throw "TODO: reconstruct 0x276ab70";
}
// XP2 pending 0x276a420
bool GameCore::GameTechs::Reflection::TechNode1::operator==(const GameCore::GameTechs::Reflection::TechNode1 & rhs) const {
    /* XP2 assembly
    0x276a420: push   r14
    0x276a422: push   rbx
    0x276a423: push   rax
    0x276a424: mov    r14,rsi
    0x276a427: mov    rbx,rdi
    0x276a42a: mov    eax,DWORD PTR [rbx]
    0x276a42c: cmp    eax,DWORD PTR [r14]
    0x276a42f: jne    276a45c
    0x276a431: lea    rdi,[rbx+0x4]
    0x276a435: lea    rsi,[r14+0x4]
    0x276a439: call   1f24c70 <FixedPointT<8u>::operator==(FixedPointT<8u> const&) const@plt>
    0x276a43e: test   al,al
    0x276a440: je     276a45c
    0x276a442: add    rbx,0x8
    0x276a446: add    r14,0x8
    0x276a44a: mov    rdi,rbx
    0x276a44d: mov    rsi,r14
    0x276a450: add    rsp,0x8
    0x276a454: pop    rbx
    0x276a455: pop    r14
    0x276a457: jmp    1f32870 <bool eastl::operator==<GameCore::TechTypes, eastl::allocator>(eastl::vector<GameCore::TechTypes, eastl::allocator> const&, eastl::vector<GameCore::TechTypes, eastl::allocator> const&)@plt>
    0x276a45c: xor    eax,eax
    0x276a45e: add    rsp,0x8
    0x276a462: pop    rbx
    0x276a463: pop    r14
    0x276a465: ret
    */
    throw "TODO: reconstruct 0x276a420";
}
#endif // XP2 scaffold
