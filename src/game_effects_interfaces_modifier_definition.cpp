
#if 0 // XP2 scaffold
// GameEffects::IModifierDefinition
// XP2 pending 0x241ea00
GameEffects::IModifierDefinition::IModifierDefinition() {
    /* XP2 assembly
    0x241ea00: xorps  xmm0,xmm0
    0x241ea03: movups XMMWORD PTR [rdi+0x8],xmm0
    0x241ea07: mov    rax,QWORD PTR [rip+0x16f0bd2]        # 3b0f5e0 <vtable for GameEffects::IModifierDefinition+0x9ee98>
    0x241ea0e: add    rax,0x10
    0x241ea12: mov    QWORD PTR [rdi],rax
    0x241ea15: ret
    */
    throw "TODO: reconstruct 0x241ea00";
}
// XP2 pending 0x243a640
GameEffects::IModifierDefinition::~IModifierDefinition() {
    /* XP2 assembly
    0x243a640: add    rdi,0x8
    0x243a644: jmp    1ea82a0 <std::__1::weak_ptr<GameEffects::IModifierDefinition>::~weak_ptr()@plt>
    */
    throw "TODO: reconstruct 0x243a640";
}
// XP2 pending 0x243a650
GameEffects::IModifierDefinition::~IModifierDefinition() {
    /* XP2 assembly
    0x243a650: ud2
    */
    throw "TODO: reconstruct 0x243a650";
}
#endif // XP2 scaffold
