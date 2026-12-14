
#if 0 // XP2 scaffold
// GameEffects::Effects::BecomeCitySuzerain
// XP2 pending 0x2433b40
GameEffects::Effects::BecomeCitySuzerain::~BecomeCitySuzerain() {
    /* XP2 assembly
    0x2433b40: push   rbx
    0x2433b41: mov    rbx,rdi
    0x2433b44: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433b49: mov    rdi,rbx
    0x2433b4c: pop    rbx
    0x2433b4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433b40";
}
// XP2 pending 0x24d14d0
GameEffects::Effects::BecomeCitySuzerain::BecomeCitySuzerain() {
    /* XP2 assembly
    0x24d14d0: push   rbx
    0x24d14d1: mov    rbx,rdi
    0x24d14d4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24d14d9: mov    rax,QWORD PTR [rip+0x1643bf8]        # 3b150d8 <vtable for GameEffects::Effects::BecomeCitySuzerain+0xcf820>
    0x24d14e0: add    rax,0x10
    0x24d14e4: mov    QWORD PTR [rbx],rax
    0x24d14e7: pop    rbx
    0x24d14e8: ret
    */
    throw "TODO: reconstruct 0x24d14d0";
}
// XP2 pending 0x235e720
const char * GameEffects::Effects::BecomeCitySuzerain::GetTypeName() {
    /* XP2 assembly
    0x235e720: lea    rax,[rip+0xb3b086]        # 2e997ad <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x407d>
    0x235e727: ret
    */
    throw "TODO: reconstruct 0x235e720";
}
// XP2 pending 0x235e730
void GameEffects::Effects::BecomeCitySuzerain::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235e730: ret
    */
    throw "TODO: reconstruct 0x235e730";
}
#endif // XP2 scaffold
