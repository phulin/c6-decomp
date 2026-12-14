
#if 0 // XP2 scaffold
// GameEffects::ArgumentFunction
// XP2 pending 0x2325c10
GameEffects::ArgumentFunction::ArgumentFunction() {
    /* XP2 assembly
    0x2325c10: mov    rax,QWORD PTR [rip+0x17eb5b1]        # 3b111c8 <vtable for GameEffects::ArgumentFunction+0xe8ce8>
    0x2325c17: add    rax,0x10
    0x2325c1b: mov    QWORD PTR [rdi],rax
    0x2325c1e: jmp    1f89130 <GameEffects::ArgumentFunction::Add(GameEffects::ArgumentFunction*)@plt>
    */
    throw "TODO: reconstruct 0x2325c10";
}
// XP2 pending 0x2325cd0
GameEffects::ArgumentFunction::~ArgumentFunction() {
    /* XP2 assembly
    0x2325cd0: ud2
    */
    throw "TODO: reconstruct 0x2325cd0";
}
// XP2 pending 0x233df80
GameEffects::ArgumentFunction::~ArgumentFunction() {
    /* XP2 assembly
    0x233df80: push   rax
    0x233df81: mov    rax,QWORD PTR [rip+0x17d3240]        # 3b111c8 <vtable for GameEffects::ArgumentFunction+0xe8ce8>
    0x233df88: add    rax,0x10
    0x233df8c: mov    QWORD PTR [rdi],rax
    0x233df8f: call   1f355a0 <GameEffects::ArgumentFunction::Remove(GameEffects::ArgumentFunction*)@plt>
    0x233df94: pop    rax
    0x233df95: ret
    0x233df96: mov    rdi,rax
    0x233df99: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x233df80";
}
#endif // XP2 scaffold
