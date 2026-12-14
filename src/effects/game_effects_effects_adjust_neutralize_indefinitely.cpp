
#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustNeutralizeIndefinitely
// XP2 pending 0x2435ef0
GameEffects::Effects::AdjustNeutralizeIndefinitely::~AdjustNeutralizeIndefinitely() {
    /* XP2 assembly
    0x2435ef0: push   rbx
    0x2435ef1: mov    rbx,rdi
    0x2435ef4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435ef9: mov    rdi,rbx
    0x2435efc: pop    rbx
    0x2435efd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435ef0";
}
// XP2 pending 0x2584530
GameEffects::Effects::AdjustNeutralizeIndefinitely::AdjustNeutralizeIndefinitely() {
    /* XP2 assembly
    0x2584530: push   rbx
    0x2584531: mov    rbx,rdi
    0x2584534: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2584539: mov    rax,QWORD PTR [rip+0x159a580]        # 3b1eac0 <vtable for GameEffects::Effects::AdjustNeutralizeIndefinitely+0xccdc8>
    0x2584540: add    rax,0x10
    0x2584544: mov    QWORD PTR [rbx],rax
    0x2584547: pop    rbx
    0x2584548: ret
    */
    throw "TODO: reconstruct 0x2584530";
}
// XP2 pending 0x23a5600
const char * GameEffects::Effects::AdjustNeutralizeIndefinitely::GetTypeName() {
    /* XP2 assembly
    0x23a5600: lea    rax,[rip+0xaf8dce]        # 2e9e3d5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8ca5>
    0x23a5607: ret
    */
    throw "TODO: reconstruct 0x23a5600";
}
// XP2 pending 0x23a5610
void GameEffects::Effects::AdjustNeutralizeIndefinitely::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a5610: ret
    */
    throw "TODO: reconstruct 0x23a5610";
}
// XP2 pending 0x23a5620
bool GameEffects::Effects::AdjustNeutralizeIndefinitely::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x23a5620: push   rbx
    0x23a5621: sub    rsp,0x30
    0x23a5625: mov    rbx,rdi
    0x23a5628: lea    rdi,[rsp+0x10]
    0x23a562d: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x23a5632: lea    rsi,[rip+0xaf8dc2]        # 2e9e3fb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8ccb>
    0x23a5639: mov    rdi,rsp
    0x23a563c: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23a5641: mov    rsi,QWORD PTR [rsp]
    0x23a5645: mov    rdx,QWORD PTR [rsp+0x8]
    0x23a564a: lea    rdi,[rsp+0x10]
    0x23a564f: xor    ecx,ecx
    0x23a5651: call   1f73f40 <GameEffects::ArgumentProcessor::GetBooleanValue(eastl::basic_string_view<char>, bool) const@plt>
    0x23a5656: mov    BYTE PTR [rbx+0x8],al
    0x23a5659: lea    rdi,[rsp+0x10]
    0x23a565e: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23a5663: mov    al,0x1
    0x23a5665: add    rsp,0x30
    0x23a5669: pop    rbx
    0x23a566a: ret
    0x23a566b: mov    rbx,rax
    0x23a566e: lea    rdi,[rsp+0x10]
    0x23a5673: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23a5678: mov    rdi,rbx
    0x23a567b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23a5620";
}
// XP2 pending 0x23a5680
bool GameEffects::Effects::AdjustNeutralizeIndefinitely::Apply(GameEffects::PlayerReference object) {
    /* XP2 assembly
    0x23a5680: push   r14
    0x23a5682: push   rbx
    0x23a5683: push   rax
    0x23a5684: mov    rbx,rdi
    0x23a5687: mov    rdi,rsi
    0x23a568a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23a568f: mov    edi,eax
    0x23a5691: call   1f02000 <GameCore::Player::Governors::Edit(GameCore::PlayerTypes)@plt>
    0x23a5696: mov    r14,rax
    0x23a5699: cmp    BYTE PTR [rbx+0x8],0x0
    0x23a569d: je     23a56bb
    0x23a569f: xor    esi,esi
    0x23a56a1: mov    edx,0xffffffff
    0x23a56a6: mov    rdi,r14
    0x23a56a9: call   1efec10 <GameCore::Player::Governors::NeutralizeGovernor(GameCore::Governor::Instance*, int)@plt>
    0x23a56ae: mov    esi,0x1
    0x23a56b3: mov    rdi,r14
    0x23a56b6: call   1e159e0 <GameCore::Player::Governors::ChangeNeutralizedIndefinitely(int)@plt>
    0x23a56bb: mov    al,0x1
    0x23a56bd: add    rsp,0x8
    0x23a56c1: pop    rbx
    0x23a56c2: pop    r14
    0x23a56c4: ret
    */
    throw "TODO: reconstruct 0x23a5680";
}
// XP2 pending 0x23a56d0
bool GameEffects::Effects::AdjustNeutralizeIndefinitely::Remove(GameEffects::PlayerReference object) {
    /* XP2 assembly
    0x23a56d0: push   rbx
    0x23a56d1: mov    rbx,rdi
    0x23a56d4: mov    rdi,rsi
    0x23a56d7: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23a56dc: mov    edi,eax
    0x23a56de: call   1f02000 <GameCore::Player::Governors::Edit(GameCore::PlayerTypes)@plt>
    0x23a56e3: cmp    BYTE PTR [rbx+0x8],0x0
    0x23a56e7: je     23a56f6
    0x23a56e9: mov    esi,0xffffffff
    0x23a56ee: mov    rdi,rax
    0x23a56f1: call   1e159e0 <GameCore::Player::Governors::ChangeNeutralizedIndefinitely(int)@plt>
    0x23a56f6: mov    al,0x1
    0x23a56f8: pop    rbx
    0x23a56f9: ret
    */
    throw "TODO: reconstruct 0x23a56d0";
}
#endif // XP2 scaffold
