
#if 0 // XP2 scaffold
// GameEffects::IRequirement
// XP2 pending 0x241e7a0
GameEffects::IRequirement::IRequirement() {
    /* XP2 assembly
    0x241e7a0: xorps  xmm0,xmm0
    0x241e7a3: movups XMMWORD PTR [rdi+0x8],xmm0
    0x241e7a7: mov    rax,QWORD PTR [rip+0x16fa812]        # 3b18fc0 <vtable for GameEffects::IRequirement+0xa8998>
    0x241e7ae: add    rax,0x10
    0x241e7b2: mov    QWORD PTR [rdi],rax
    0x241e7b5: ret
    */
    throw "TODO: reconstruct 0x241e7a0";
}
// XP2 pending 0x243a530
GameEffects::IRequirement::~IRequirement() {
    /* XP2 assembly
    0x243a530: add    rdi,0x8
    0x243a534: jmp    1e341c0 <std::__1::weak_ptr<GameEffects::IRequirement>::~weak_ptr()@plt>
    */
    throw "TODO: reconstruct 0x243a530";
}
// XP2 pending 0x243a540
GameEffects::IRequirement::~IRequirement() {
    /* XP2 assembly
    0x243a540: ud2
    */
    throw "TODO: reconstruct 0x243a540";
}
#endif // XP2 scaffold
