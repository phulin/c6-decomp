
#if 0 // XP2 scaffold
// GameEffects::IModifier
// XP2 pending 0x241c000
GameEffects::IModifier::IModifier() {
    /* XP2 assembly
    0x241c000: xorps  xmm0,xmm0
    0x241c003: movups XMMWORD PTR [rdi+0x8],xmm0
    0x241c007: mov    rax,QWORD PTR [rip+0x16f8032]        # 3b14040 <vtable for GameEffects::IModifier+0xa3d48>
    0x241c00e: add    rax,0x10
    0x241c012: mov    QWORD PTR [rdi],rax
    0x241c015: ret
    */
    throw "TODO: reconstruct 0x241c000";
}
// XP2 pending 0x2439c60
GameEffects::IModifier::~IModifier() {
    /* XP2 assembly
    0x2439c60: add    rdi,0x8
    0x2439c64: jmp    1e0bd20 <std::__1::weak_ptr<GameEffects::IModifier>::~weak_ptr()@plt>
    */
    throw "TODO: reconstruct 0x2439c60";
}
// XP2 pending 0x2439c70
GameEffects::IModifier::~IModifier() {
    /* XP2 assembly
    0x2439c70: ud2
    */
    throw "TODO: reconstruct 0x2439c70";
}
#endif // XP2 scaffold
