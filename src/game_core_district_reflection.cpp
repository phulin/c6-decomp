
#if 0 // XP2 scaffold
// GameCore::District::Reflection::Constants1
// XP2 pending 0x2726770
GameCore::District::Reflection::Constants1::Constants1() {
    /* XP2 assembly
    0x2726770: add    rdi,0x4
    0x2726774: jmp    1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    */
    throw "TODO: reconstruct 0x2726770";
}
// XP2 pending 0x2726b60
GameCore::District::Reflection::Constants1::Constants1(GameCore::District::Reflection::Constants1 &&) {
    /* XP2 assembly
    0x2726b60: push   r14
    0x2726b62: push   rbx
    0x2726b63: push   rax
    0x2726b64: mov    rbx,rsi
    0x2726b67: mov    r14,rdi
    0x2726b6a: mov    eax,DWORD PTR [rbx]
    0x2726b6c: mov    DWORD PTR [r14],eax
    0x2726b6f: lea    rdi,[r14+0x4]
    0x2726b73: lea    rsi,[rbx+0x4]
    0x2726b77: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2726b7c: mov    al,BYTE PTR [rbx+0x10]
    0x2726b7f: mov    BYTE PTR [r14+0x10],al
    0x2726b83: mov    eax,DWORD PTR [rbx+0xc]
    0x2726b86: mov    DWORD PTR [r14+0xc],eax
    0x2726b8a: add    rsp,0x8
    0x2726b8e: pop    rbx
    0x2726b8f: pop    r14
    0x2726b91: ret
    */
    throw "TODO: reconstruct 0x2726b60";
}
// XP2 pending 0x27274f0
GameCore::District::Reflection::Constants1::Constants1(const GameCore::District::Reflection::Constants1 &) {
    /* XP2 assembly
    0x27274f0: push   r14
    0x27274f2: push   rbx
    0x27274f3: push   rax
    0x27274f4: mov    rbx,rsi
    0x27274f7: mov    r14,rdi
    0x27274fa: mov    eax,DWORD PTR [rbx]
    0x27274fc: mov    DWORD PTR [r14],eax
    0x27274ff: lea    rdi,[r14+0x4]
    0x2727503: lea    rsi,[rbx+0x4]
    0x2727507: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x272750c: mov    al,BYTE PTR [rbx+0x10]
    0x272750f: mov    BYTE PTR [r14+0x10],al
    0x2727513: mov    eax,DWORD PTR [rbx+0xc]
    0x2727516: mov    DWORD PTR [r14+0xc],eax
    0x272751a: add    rsp,0x8
    0x272751e: pop    rbx
    0x272751f: pop    r14
    0x2727521: ret
    */
    throw "TODO: reconstruct 0x27274f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::District::Reflection::Variants1
// XP2 pending 0x2726780
GameCore::District::Reflection::Variants1::Variants1() {
    /* XP2 assembly
    0x2726780: add    rdi,0x28
    0x2726784: jmp    1f33080 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    throw "TODO: reconstruct 0x2726780";
}
// XP2 pending 0x27267c0
GameCore::District::Reflection::Variants1::~Variants1() {
    /* XP2 assembly
    0x27267c0: add    rdi,0x28
    0x27267c4: jmp    1f312c0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x27267c0";
}
// XP2 pending 0x2726ba0
GameCore::District::Reflection::Variants1::Variants1(GameCore::District::Reflection::Variants1 &&) {
    /* XP2 assembly
    0x2726ba0: mov    eax,DWORD PTR [rsi+0x20]
    0x2726ba3: mov    DWORD PTR [rdi+0x20],eax
    0x2726ba6: movups xmm0,XMMWORD PTR [rsi]
    0x2726ba9: movups xmm1,XMMWORD PTR [rsi+0x10]
    0x2726bad: movups XMMWORD PTR [rdi+0x10],xmm1
    0x2726bb1: movups XMMWORD PTR [rdi],xmm0
    0x2726bb4: add    rdi,0x28
    0x2726bb8: add    rsi,0x28
    0x2726bbc: jmp    1f48140 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    */
    throw "TODO: reconstruct 0x2726ba0";
}
// XP2 pending 0x2727530
GameCore::District::Reflection::Variants1::Variants1(const GameCore::District::Reflection::Variants1 &) {
    /* XP2 assembly
    0x2727530: mov    eax,DWORD PTR [rsi+0x20]
    0x2727533: mov    DWORD PTR [rdi+0x20],eax
    0x2727536: movups xmm0,XMMWORD PTR [rsi]
    0x2727539: movups xmm1,XMMWORD PTR [rsi+0x10]
    0x272753d: movups XMMWORD PTR [rdi+0x10],xmm1
    0x2727541: movups XMMWORD PTR [rdi],xmm0
    0x2727544: add    rdi,0x28
    0x2727548: add    rsi,0x28
    0x272754c: jmp    1f42210 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    */
    throw "TODO: reconstruct 0x2727530";
}
// XP2 pending 0x2728720
GameCore::District::Reflection::Variants1 & GameCore::District::Reflection::Variants1::operator=(const GameCore::District::Reflection::Variants1 &) {
    /* XP2 assembly
    0x2728720: push   rbx
    0x2728721: mov    rbx,rdi
    0x2728724: mov    eax,DWORD PTR [rsi+0x20]
    0x2728727: mov    DWORD PTR [rbx+0x20],eax
    0x272872a: movups xmm0,XMMWORD PTR [rsi]
    0x272872d: movups xmm1,XMMWORD PTR [rsi+0x10]
    0x2728731: movups XMMWORD PTR [rbx+0x10],xmm1
    0x2728735: movups XMMWORD PTR [rbx],xmm0
    0x2728738: lea    rdi,[rbx+0x28]
    0x272873c: add    rsi,0x28
    0x2728740: call   1e8f0f0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2728745: mov    rax,rbx
    0x2728748: pop    rbx
    0x2728749: ret
    */
    throw "TODO: reconstruct 0x2728720";
}
#endif // XP2 scaffold
