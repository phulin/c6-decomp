
#if 0 // XP2 scaffold
// GameCore::Player::Reflection::Constants1
// XP2 pending 0x27e33d0
GameCore::Player::Reflection::Constants1::Constants1() {
    /* XP2 assembly
    0x27e33d0: mov    QWORD PTR [rdi],0xffffffffffffffff
    0x27e33d7: mov    DWORD PTR [rdi+0x8],0xffffffff
    0x27e33de: ret
    */
    throw "TODO: reconstruct 0x27e33d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Reflection::Variants1
// XP2 pending 0x27d3610
GameCore::Player::Reflection::Variants1::Variants1() {
    /* XP2 assembly
    0x27d3610: push   r14
    0x27d3612: push   rbx
    0x27d3613: push   rax
    0x27d3614: mov    rbx,rdi
    0x27d3617: lea    r14,[rbx+0x18]
    0x27d361b: mov    rdi,r14
    0x27d361e: call   1e440e0 <Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27d3623: add    rbx,0x30
    0x27d3627: mov    rdi,rbx
    0x27d362a: call   1f79ae0 <Types::Vector<GameCore::DiplomaticVisibilityTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27d362f: add    rsp,0x8
    0x27d3633: pop    rbx
    0x27d3634: pop    r14
    0x27d3636: ret
    0x27d3637: mov    rbx,rax
    0x27d363a: mov    rdi,r14
    0x27d363d: call   1e1c180 <Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27d3642: mov    rdi,rbx
    0x27d3645: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27d3610";
}
// XP2 pending 0x27d3650
GameCore::Player::Reflection::Variants1::~Variants1() {
    /* XP2 assembly
    0x27d3650: push   rbx
    0x27d3651: mov    rbx,rdi
    0x27d3654: lea    rdi,[rbx+0x30]
    0x27d3658: call   1eb1b70 <Types::Vector<GameCore::DiplomaticVisibilityTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27d365d: add    rbx,0x18
    0x27d3661: mov    rdi,rbx
    0x27d3664: pop    rbx
    0x27d3665: jmp    1e1c180 <Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x27d3650";
}
// XP2 pending 0x27d3c80
GameCore::Player::Reflection::Variants1::Variants1(GameCore::Player::Reflection::Variants1 &&) {
    /* XP2 assembly
    0x27d3c80: push   r15
    0x27d3c82: push   r14
    0x27d3c84: push   rbx
    0x27d3c85: mov    r15,rsi
    0x27d3c88: mov    rbx,rdi
    0x27d3c8b: mov    rax,QWORD PTR [r15+0xd]
    0x27d3c8f: mov    QWORD PTR [rbx+0xd],rax
    0x27d3c93: movups xmm0,XMMWORD PTR [r15]
    0x27d3c97: movups XMMWORD PTR [rbx],xmm0
    0x27d3c9a: lea    r14,[rbx+0x18]
    0x27d3c9e: lea    rsi,[r15+0x18]
    0x27d3ca2: mov    rdi,r14
    0x27d3ca5: call   1f7fb30 <Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x27d3caa: add    rbx,0x30
    0x27d3cae: add    r15,0x30
    0x27d3cb2: mov    rdi,rbx
    0x27d3cb5: mov    rsi,r15
    0x27d3cb8: call   1fa42f0 <Types::Vector<GameCore::DiplomaticVisibilityTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::DiplomaticVisibilityTypes, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x27d3cbd: pop    rbx
    0x27d3cbe: pop    r14
    0x27d3cc0: pop    r15
    0x27d3cc2: ret
    0x27d3cc3: mov    rbx,rax
    0x27d3cc6: mov    rdi,r14
    0x27d3cc9: call   1e1c180 <Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27d3cce: mov    rdi,rbx
    0x27d3cd1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27d3c80";
}
// XP2 pending 0x27d47c0
GameCore::Player::Reflection::Variants1::Variants1(const GameCore::Player::Reflection::Variants1 &) {
    /* XP2 assembly
    0x27d47c0: push   r15
    0x27d47c2: push   r14
    0x27d47c4: push   rbx
    0x27d47c5: mov    r15,rsi
    0x27d47c8: mov    rbx,rdi
    0x27d47cb: mov    rax,QWORD PTR [r15+0xd]
    0x27d47cf: mov    QWORD PTR [rbx+0xd],rax
    0x27d47d3: movups xmm0,XMMWORD PTR [r15]
    0x27d47d7: movups XMMWORD PTR [rbx],xmm0
    0x27d47da: lea    r14,[rbx+0x18]
    0x27d47de: lea    rsi,[r15+0x18]
    0x27d47e2: mov    rdi,r14
    0x27d47e5: call   1e575a0 <Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27d47ea: add    rbx,0x30
    0x27d47ee: add    r15,0x30
    0x27d47f2: mov    rdi,rbx
    0x27d47f5: mov    rsi,r15
    0x27d47f8: call   1e12f50 <Types::Vector<GameCore::DiplomaticVisibilityTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::DiplomaticVisibilityTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27d47fd: pop    rbx
    0x27d47fe: pop    r14
    0x27d4800: pop    r15
    0x27d4802: ret
    0x27d4803: mov    rbx,rax
    0x27d4806: mov    rdi,r14
    0x27d4809: call   1e1c180 <Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27d480e: mov    rdi,rbx
    0x27d4811: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27d47c0";
}
// XP2 pending 0x27e34c0
GameCore::Player::Reflection::Variants1 & GameCore::Player::Reflection::Variants1::operator=(const GameCore::Player::Reflection::Variants1 &) {
    /* XP2 assembly
    0x27e34c0: push   r14
    0x27e34c2: push   rbx
    0x27e34c3: push   rax
    0x27e34c4: mov    rbx,rsi
    0x27e34c7: mov    r14,rdi
    0x27e34ca: mov    rax,QWORD PTR [rbx+0xd]
    0x27e34ce: mov    QWORD PTR [r14+0xd],rax
    0x27e34d2: movups xmm0,XMMWORD PTR [rbx]
    0x27e34d5: movups XMMWORD PTR [r14],xmm0
    0x27e34d9: lea    rdi,[r14+0x18]
    0x27e34dd: lea    rsi,[rbx+0x18]
    0x27e34e1: call   1e70870 <Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27e34e6: lea    rdi,[r14+0x30]
    0x27e34ea: add    rbx,0x30
    0x27e34ee: mov    rsi,rbx
    0x27e34f1: call   1e86cd0 <Types::Vector<GameCore::DiplomaticVisibilityTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::DiplomaticVisibilityTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27e34f6: mov    rax,r14
    0x27e34f9: add    rsp,0x8
    0x27e34fd: pop    rbx
    0x27e34fe: pop    r14
    0x27e3500: ret
    */
    throw "TODO: reconstruct 0x27e34c0";
}
#endif // XP2 scaffold
