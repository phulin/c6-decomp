
#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerTypeMatches
// XP2 pending 0x2435360
GameEffects::Requirements::PlayerTypeMatches::~PlayerTypeMatches() {
    /* XP2 assembly
    0x2435360: push   rbx
    0x2435361: mov    rbx,rdi
    0x2435364: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2435369: mov    rdi,rbx
    0x243536c: pop    rbx
    0x243536d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435360";
}
// XP2 pending 0x2538220
GameEffects::Requirements::PlayerTypeMatches::PlayerTypeMatches() {
    /* XP2 assembly
    0x2538220: push   rbx
    0x2538221: mov    rbx,rdi
    0x2538224: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x2538229: mov    rax,QWORD PTR [rip+0x15e3570]        # 3b1b7a0 <vtable for GameEffects::Requirements::PlayerTypeMatches+0xce2c8>
    0x2538230: add    rax,0x10
    0x2538234: mov    QWORD PTR [rbx],rax
    0x2538237: pop    rbx
    0x2538238: ret
    */
    throw "TODO: reconstruct 0x2538220";
}
// XP2 pending 0x2389470
const char * GameEffects::Requirements::PlayerTypeMatches::GetTypeName() {
    /* XP2 assembly
    0x2389470: lea    rax,[rip+0xb138e4]        # 2e9cd5b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x762b>
    0x2389477: ret
    */
    throw "TODO: reconstruct 0x2389470";
}
// XP2 pending 0x2389480
void GameEffects::Requirements::PlayerTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2389480: ret
    */
    throw "TODO: reconstruct 0x2389480";
}
#endif // XP2 scaffold
