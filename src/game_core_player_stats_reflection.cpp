
#if 0 // XP2 scaffold
// GameCore::PlayerStats::Reflection::Variants1
// XP2 pending 0x27ea810
GameCore::PlayerStats::Reflection::Variants1::Variants1() {
    /* XP2 assembly
    0x27ea810: push   r14
    0x27ea812: push   rbx
    0x27ea813: sub    rsp,0x18
    0x27ea817: mov    rbx,rdi
    0x27ea81a: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27ea81f: lea    rdi,[rsp+0x10]
    0x27ea824: xor    esi,esi
    0x27ea826: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x27ea82b: lea    rdi,[rsp+0x8]
    0x27ea830: xor    esi,esi
    0x27ea832: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x27ea837: lea    rdi,[rbx+0x30]
    0x27ea83b: lea    rdx,[rsp+0x10]
    0x27ea840: lea    rcx,[rsp+0x8]
    0x27ea845: mov    esi,0x1
    0x27ea84a: call   1fa8c80 <GameAttribute::GameAttribute(bool, FixedPointT<8u>, FixedPointT<8u>)@plt>
    0x27ea84f: add    rsp,0x18
    0x27ea853: pop    rbx
    0x27ea854: pop    r14
    0x27ea856: ret
    0x27ea857: mov    r14,rax
    0x27ea85a: mov    rdi,rbx
    0x27ea85d: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27ea862: mov    rdi,r14
    0x27ea865: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27ea810";
}
// XP2 pending 0x27ea870
GameCore::PlayerStats::Reflection::Variants1::~Variants1() {
    /* XP2 assembly
    0x27ea870: push   rbx
    0x27ea871: mov    rbx,rdi
    0x27ea874: lea    rdi,[rbx+0x30]
    0x27ea878: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x27ea87d: mov    rdi,rbx
    0x27ea880: pop    rbx
    0x27ea881: jmp    1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x27ea870";
}
// XP2 pending 0x27ea890
GameCore::PlayerStats::Reflection::Variants1 & GameCore::PlayerStats::Reflection::Variants1::operator=(const GameCore::PlayerStats::Reflection::Variants1 &) {
    /* XP2 assembly
    0x27ea890: push   r14
    0x27ea892: push   rbx
    0x27ea893: push   rax
    0x27ea894: mov    rbx,rsi
    0x27ea897: mov    r14,rdi
    0x27ea89a: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27ea89f: movups xmm0,XMMWORD PTR [rbx+0x18]
    0x27ea8a3: movups XMMWORD PTR [r14+0x18],xmm0
    0x27ea8a8: mov    eax,DWORD PTR [rbx+0x28]
    0x27ea8ab: mov    DWORD PTR [r14+0x28],eax
    0x27ea8af: lea    rdi,[r14+0x30]
    0x27ea8b3: add    rbx,0x30
    0x27ea8b7: mov    rsi,rbx
    0x27ea8ba: call   1edb2b0 <GameAttribute::operator=(GameAttribute const&)@plt>
    0x27ea8bf: mov    rax,r14
    0x27ea8c2: add    rsp,0x8
    0x27ea8c6: pop    rbx
    0x27ea8c7: pop    r14
    0x27ea8c9: ret
    */
    throw "TODO: reconstruct 0x27ea890";
}
// XP2 pending 0x27eb450
GameCore::PlayerStats::Reflection::Variants1::Variants1(GameCore::PlayerStats::Reflection::Variants1 &&) {
    /* XP2 assembly
    0x27eb450: push   r14
    0x27eb452: push   rbx
    0x27eb453: push   rax
    0x27eb454: mov    rbx,rsi
    0x27eb457: mov    r14,rdi
    0x27eb45a: call   1e8b000 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x27eb45f: mov    eax,DWORD PTR [rbx+0x28]
    0x27eb462: mov    DWORD PTR [r14+0x28],eax
    0x27eb466: movups xmm0,XMMWORD PTR [rbx+0x18]
    0x27eb46a: movups XMMWORD PTR [r14+0x18],xmm0
    0x27eb46f: lea    rdi,[r14+0x30]
    0x27eb473: add    rbx,0x30
    0x27eb477: mov    rsi,rbx
    0x27eb47a: call   1e335d0 <GameAttribute::GameAttribute(GameAttribute&&)@plt>
    0x27eb47f: add    rsp,0x8
    0x27eb483: pop    rbx
    0x27eb484: pop    r14
    0x27eb486: ret
    0x27eb487: mov    rbx,rax
    0x27eb48a: mov    rdi,r14
    0x27eb48d: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27eb492: mov    rdi,rbx
    0x27eb495: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27eb450";
}
// XP2 pending 0x27ebac0
GameCore::PlayerStats::Reflection::Variants1::Variants1(const GameCore::PlayerStats::Reflection::Variants1 &) {
    /* XP2 assembly
    0x27ebac0: push   r14
    0x27ebac2: push   rbx
    0x27ebac3: push   rax
    0x27ebac4: mov    rbx,rsi
    0x27ebac7: mov    r14,rdi
    0x27ebaca: call   1eaacc0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27ebacf: mov    eax,DWORD PTR [rbx+0x28]
    0x27ebad2: mov    DWORD PTR [r14+0x28],eax
    0x27ebad6: movups xmm0,XMMWORD PTR [rbx+0x18]
    0x27ebada: movups XMMWORD PTR [r14+0x18],xmm0
    0x27ebadf: lea    rdi,[r14+0x30]
    0x27ebae3: add    rbx,0x30
    0x27ebae7: mov    rsi,rbx
    0x27ebaea: call   1edfc40 <GameAttribute::GameAttribute(GameAttribute const&)@plt>
    0x27ebaef: add    rsp,0x8
    0x27ebaf3: pop    rbx
    0x27ebaf4: pop    r14
    0x27ebaf6: ret
    0x27ebaf7: mov    rbx,rax
    0x27ebafa: mov    rdi,r14
    0x27ebafd: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27ebb02: mov    rdi,rbx
    0x27ebb05: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27ebac0";
}
#endif // XP2 scaffold
