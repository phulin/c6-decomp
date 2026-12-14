
#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerGainTilesEnRoute
// XP2 pending 0x2436270
GameEffects::Effects::AdjustPlayerGainTilesEnRoute::~AdjustPlayerGainTilesEnRoute() {
    /* XP2 assembly
    0x2436270: push   rbx
    0x2436271: mov    rbx,rdi
    0x2436274: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436279: mov    rdi,rbx
    0x243627c: pop    rbx
    0x243627d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2436270";
}
// XP2 pending 0x258dbb0
GameEffects::Effects::AdjustPlayerGainTilesEnRoute::AdjustPlayerGainTilesEnRoute() {
    /* XP2 assembly
    0x258dbb0: push   rbx
    0x258dbb1: mov    rbx,rdi
    0x258dbb4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x258dbb9: mov    rax,QWORD PTR [rip+0x1585dc0]        # 3b13980 <vtable for GameEffects::Effects::AdjustPlayerGainTilesEnRoute+0xc0b08>
    0x258dbc0: add    rax,0x10
    0x258dbc4: mov    QWORD PTR [rbx],rax
    0x258dbc7: pop    rbx
    0x258dbc8: ret
    */
    throw "TODO: reconstruct 0x258dbb0";
}
// XP2 pending 0x23a75e0
const char * GameEffects::Effects::AdjustPlayerGainTilesEnRoute::GetTypeName() {
    /* XP2 assembly
    0x23a75e0: lea    rax,[rip+0xaf73aa]        # 2e9e991 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9261>
    0x23a75e7: ret
    */
    throw "TODO: reconstruct 0x23a75e0";
}
// XP2 pending 0x23a75f0
void GameEffects::Effects::AdjustPlayerGainTilesEnRoute::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a75f0: ret
    */
    throw "TODO: reconstruct 0x23a75f0";
}
// XP2 pending 0x23a7600
bool GameEffects::Effects::AdjustPlayerGainTilesEnRoute::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x23a7600: push   rbx
    0x23a7601: sub    rsp,0x40
    0x23a7605: mov    rbx,rdi
    0x23a7608: lea    rdi,[rsp+0x20]
    0x23a760d: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x23a7612: lea    rsi,[rip+0xaf73a7]        # 2e9e9c0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9290>
    0x23a7619: lea    rdi,[rsp+0x10]
    0x23a761e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23a7623: mov    rdi,rsp
    0x23a7626: xor    esi,esi
    0x23a7628: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23a762d: mov    rdx,QWORD PTR [rsp+0x10]
    0x23a7632: mov    rcx,QWORD PTR [rsp+0x18]
    0x23a7637: lea    rdi,[rsp+0x8]
    0x23a763c: lea    rsi,[rsp+0x20]
    0x23a7641: mov    r8,rsp
    0x23a7644: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23a7649: lea    rdi,[rsp+0x8]
    0x23a764e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23a7653: mov    DWORD PTR [rbx+0x8],eax
    0x23a7656: lea    rdi,[rsp+0x20]
    0x23a765b: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23a7660: mov    al,0x1
    0x23a7662: add    rsp,0x40
    0x23a7666: pop    rbx
    0x23a7667: ret
    0x23a7668: jmp    23a766a
    0x23a766a: mov    rbx,rax
    0x23a766d: lea    rdi,[rsp+0x20]
    0x23a7672: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23a7677: mov    rdi,rbx
    0x23a767a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23a7600";
}
// XP2 pending 0x23a7680
bool GameEffects::Effects::AdjustPlayerGainTilesEnRoute::Apply(GameEffects::PlayerReference object) {
    /* XP2 assembly
    0x23a7680: push   rbx
    0x23a7681: mov    rbx,rdi
    0x23a7684: mov    rdi,rsi
    0x23a7687: call   1e6dc60 <GameCore::Player::Instance::EditTrade()@plt>
    0x23a768c: mov    esi,DWORD PTR [rbx+0x8]
    0x23a768f: mov    rdi,rax
    0x23a7692: call   1f4ee40 <GameCore::Player::Trade::SetGainTilesEnRouteRadius(int)@plt>
    0x23a7697: mov    al,0x1
    0x23a7699: pop    rbx
    0x23a769a: ret
    */
    throw "TODO: reconstruct 0x23a7680";
}
// XP2 pending 0x23a76a0
bool GameEffects::Effects::AdjustPlayerGainTilesEnRoute::Remove(GameEffects::PlayerReference object) {
    /* XP2 assembly
    0x23a76a0: push   rbx
    0x23a76a1: mov    rbx,rdi
    0x23a76a4: mov    rdi,rsi
    0x23a76a7: call   1e6dc60 <GameCore::Player::Instance::EditTrade()@plt>
    0x23a76ac: xor    esi,esi
    0x23a76ae: sub    esi,DWORD PTR [rbx+0x8]
    0x23a76b1: mov    rdi,rax
    0x23a76b4: call   1f4ee40 <GameCore::Player::Trade::SetGainTilesEnRouteRadius(int)@plt>
    0x23a76b9: mov    al,0x1
    0x23a76bb: pop    rbx
    0x23a76bc: ret
    */
    throw "TODO: reconstruct 0x23a76a0";
}
#endif // XP2 scaffold
