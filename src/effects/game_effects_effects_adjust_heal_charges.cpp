
#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustHealCharges
// XP2 pending 0x2431e80
GameEffects::Effects::AdjustHealCharges::~AdjustHealCharges() {
    /* XP2 assembly
    0x2431e80: push   rbx
    0x2431e81: mov    rbx,rdi
    0x2431e84: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431e89: mov    rdi,rbx
    0x2431e8c: pop    rbx
    0x2431e8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431e80";
}
// XP2 pending 0x248fb60
GameEffects::Effects::AdjustHealCharges::AdjustHealCharges() {
    /* XP2 assembly
    0x248fb60: push   rbx
    0x248fb61: mov    rbx,rdi
    0x248fb64: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x248fb69: mov    rax,QWORD PTR [rip+0x168f588]        # 3b1f0f8 <vtable for GameEffects::Effects::AdjustHealCharges+0xe0fd0>
    0x248fb70: add    rax,0x10
    0x248fb74: mov    QWORD PTR [rbx],rax
    0x248fb77: pop    rbx
    0x248fb78: ret
    */
    throw "TODO: reconstruct 0x248fb60";
}
// XP2 pending 0x234d540
const char * GameEffects::Effects::AdjustHealCharges::GetTypeName() {
    /* XP2 assembly
    0x234d540: lea    rax,[rip+0xb4a84d]        # 2e97d94 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2664>
    0x234d547: ret
    */
    throw "TODO: reconstruct 0x234d540";
}
// XP2 pending 0x234d550
void GameEffects::Effects::AdjustHealCharges::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234d550: ret
    */
    throw "TODO: reconstruct 0x234d550";
}
// XP2 pending 0x234d560
bool GameEffects::Effects::AdjustHealCharges::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x234d560: push   rbx
    0x234d561: sub    rsp,0x40
    0x234d565: mov    rbx,rdi
    0x234d568: lea    rdi,[rsp+0x20]
    0x234d56d: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x234d572: lea    rsi,[rip+0xb4b63d]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x234d579: lea    rdi,[rsp+0x10]
    0x234d57e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x234d583: mov    rdi,rsp
    0x234d586: xor    esi,esi
    0x234d588: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x234d58d: mov    rdx,QWORD PTR [rsp+0x10]
    0x234d592: mov    rcx,QWORD PTR [rsp+0x18]
    0x234d597: lea    rdi,[rsp+0x8]
    0x234d59c: lea    rsi,[rsp+0x20]
    0x234d5a1: mov    r8,rsp
    0x234d5a4: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x234d5a9: lea    rdi,[rsp+0x8]
    0x234d5ae: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x234d5b3: mov    DWORD PTR [rbx+0x8],eax
    0x234d5b6: lea    rdi,[rsp+0x20]
    0x234d5bb: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x234d5c0: mov    al,0x1
    0x234d5c2: add    rsp,0x40
    0x234d5c6: pop    rbx
    0x234d5c7: ret
    0x234d5c8: jmp    234d5ca
    0x234d5ca: mov    rbx,rax
    0x234d5cd: lea    rdi,[rsp+0x20]
    0x234d5d2: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x234d5d7: mov    rdi,rbx
    0x234d5da: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x234d560";
}
// XP2 pending 0x234d5e0
bool GameEffects::Effects::AdjustHealCharges::Apply(GameEffects::UnitReference object) {
    /* XP2 assembly
    0x234d5e0: push   rbx
    0x234d5e1: mov    rbx,rdi
    0x234d5e4: mov    rdi,rsi
    0x234d5e7: call   1fa0230 <GameCore::Unit::Instance::EditReligion()@plt>
    0x234d5ec: mov    esi,DWORD PTR [rbx+0x8]
    0x234d5ef: mov    rdi,rax
    0x234d5f2: call   1fb9718 <GameCore::Unit::Religion::ChangeReligiousHealCharges(int)@plt>
    0x234d5f7: mov    al,0x1
    0x234d5f9: pop    rbx
    0x234d5fa: ret
    */
    throw "TODO: reconstruct 0x234d5e0";
}
// XP2 pending 0x234d600
bool GameEffects::Effects::AdjustHealCharges::Remove(GameEffects::UnitReference object) {
    /* XP2 assembly
    0x234d600: push   rbx
    0x234d601: mov    rbx,rdi
    0x234d604: mov    rdi,rsi
    0x234d607: call   1fa0230 <GameCore::Unit::Instance::EditReligion()@plt>
    0x234d60c: xor    esi,esi
    0x234d60e: sub    esi,DWORD PTR [rbx+0x8]
    0x234d611: mov    rdi,rax
    0x234d614: call   1fb9718 <GameCore::Unit::Religion::ChangeReligiousHealCharges(int)@plt>
    0x234d619: mov    al,0x1
    0x234d61b: pop    rbx
    0x234d61c: ret
    */
    throw "TODO: reconstruct 0x234d600";
}
#endif // XP2 scaffold
