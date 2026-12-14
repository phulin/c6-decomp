
#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustFeaturePrereq
// XP2 pending 0x2431c30
GameEffects::Effects::AdjustFeaturePrereq::~AdjustFeaturePrereq() {
    /* XP2 assembly
    0x2431c30: push   rbx
    0x2431c31: mov    rbx,rdi
    0x2431c34: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431c39: mov    rdi,rbx
    0x2431c3c: pop    rbx
    0x2431c3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431c30";
}
// XP2 pending 0x2489a40
GameEffects::Effects::AdjustFeaturePrereq::AdjustFeaturePrereq() {
    /* XP2 assembly
    0x2489a40: push   rbx
    0x2489a41: mov    rbx,rdi
    0x2489a44: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2489a49: mov    rax,QWORD PTR [rip+0x1684138]        # 3b0db88 <vtable for GameEffects::Effects::AdjustFeaturePrereq+0xd05c0>
    0x2489a50: add    rax,0x10
    0x2489a54: mov    QWORD PTR [rbx],rax
    0x2489a57: pop    rbx
    0x2489a58: ret
    */
    throw "TODO: reconstruct 0x2489a40";
}
// XP2 pending 0x234c170
const char * GameEffects::Effects::AdjustFeaturePrereq::GetTypeName() {
    /* XP2 assembly
    0x234c170: lea    rax,[rip+0xb4ba21]        # 2e97b98 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2468>
    0x234c177: ret
    */
    throw "TODO: reconstruct 0x234c170";
}
// XP2 pending 0x234c180
void GameEffects::Effects::AdjustFeaturePrereq::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234c180: ret
    */
    throw "TODO: reconstruct 0x234c180";
}
#endif // XP2 scaffold
