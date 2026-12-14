
#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScore
// XP2 pending 0x2435fd0
GameEffects::Effects::AdjustPlayerEraScore::~AdjustPlayerEraScore() {
    /* XP2 assembly
    0x2435fd0: push   rbx
    0x2435fd1: mov    rbx,rdi
    0x2435fd4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435fd9: mov    rdi,rbx
    0x2435fdc: pop    rbx
    0x2435fdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435fd0";
}
// XP2 pending 0x2586ad0
GameEffects::Effects::AdjustPlayerEraScore::AdjustPlayerEraScore() {
    /* XP2 assembly
    0x2586ad0: push   rbx
    0x2586ad1: mov    rbx,rdi
    0x2586ad4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2586ad9: mov    rax,QWORD PTR [rip+0x1596f10]        # 3b1d9f0 <vtable for GameEffects::Effects::AdjustPlayerEraScore+0xcb898>
    0x2586ae0: add    rax,0x10
    0x2586ae4: mov    QWORD PTR [rbx],rax
    0x2586ae7: pop    rbx
    0x2586ae8: ret
    */
    throw "TODO: reconstruct 0x2586ad0";
}
// XP2 pending 0x23a5c80
const char * GameEffects::Effects::AdjustPlayerEraScore::GetTypeName() {
    /* XP2 assembly
    0x23a5c80: lea    rax,[rip+0xaf88c9]        # 2e9e550 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8e20>
    0x23a5c87: ret
    */
    throw "TODO: reconstruct 0x23a5c80";
}
// XP2 pending 0x23a5c90
void GameEffects::Effects::AdjustPlayerEraScore::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a5c90: ret
    */
    throw "TODO: reconstruct 0x23a5c90";
}
// XP2 pending 0x23a5ca0
bool GameEffects::Effects::AdjustPlayerEraScore::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x23a5ca0: push   rbx
    0x23a5ca1: sub    rsp,0x50
    0x23a5ca5: mov    rbx,rdi
    0x23a5ca8: lea    rdi,[rsp+0x30]
    0x23a5cad: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x23a5cb2: lea    rsi,[rip+0xaf2efd]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x23a5cb9: lea    rdi,[rsp+0x20]
    0x23a5cbe: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23a5cc3: mov    rdi,rsp
    0x23a5cc6: xor    esi,esi
    0x23a5cc8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23a5ccd: mov    rdx,QWORD PTR [rsp+0x20]
    0x23a5cd2: mov    rcx,QWORD PTR [rsp+0x28]
    0x23a5cd7: lea    rdi,[rsp+0x8]
    0x23a5cdc: lea    rsi,[rsp+0x30]
    0x23a5ce1: mov    r8,rsp
    0x23a5ce4: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23a5ce9: lea    rdi,[rsp+0x8]
    0x23a5cee: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23a5cf3: mov    DWORD PTR [rbx+0x8],eax
    0x23a5cf6: lea    rsi,[rip+0xaf8883]        # 2e9e580 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8e50>
    0x23a5cfd: lea    rdi,[rsp+0x10]
    0x23a5d02: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23a5d07: mov    rdi,rsp
    0x23a5d0a: mov    esi,0x1
    0x23a5d0f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23a5d14: mov    rdx,QWORD PTR [rsp+0x10]
    0x23a5d19: mov    rcx,QWORD PTR [rsp+0x18]
    0x23a5d1e: lea    rdi,[rsp+0x8]
    0x23a5d23: lea    rsi,[rsp+0x30]
    0x23a5d28: mov    r8,rsp
    0x23a5d2b: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23a5d30: lea    rdi,[rsp+0x8]
    0x23a5d35: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23a5d3a: mov    DWORD PTR [rbx+0xc],eax
    0x23a5d3d: lea    rdi,[rsp+0x30]
    0x23a5d42: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23a5d47: mov    al,0x1
    0x23a5d49: add    rsp,0x50
    0x23a5d4d: pop    rbx
    0x23a5d4e: ret
    0x23a5d4f: jmp    23a5d55
    0x23a5d51: jmp    23a5d55
    0x23a5d53: jmp    23a5d55
    0x23a5d55: mov    rbx,rax
    0x23a5d58: lea    rdi,[rsp+0x30]
    0x23a5d5d: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23a5d62: mov    rdi,rbx
    0x23a5d65: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23a5ca0";
}
// XP2 pending 0x23a5d70
bool GameEffects::Effects::AdjustPlayerEraScore::Apply(GameEffects::PlayerReference object) {
    /* XP2 assembly
    0x23a5d70: push   r15
    0x23a5d72: push   r14
    0x23a5d74: push   rbx
    0x23a5d75: mov    rbx,rsi
    0x23a5d78: mov    r14,rdi
    0x23a5d7b: call   1f724a0 <GameCore::Game::Eras::Edit()@plt>
    0x23a5d80: mov    r15,rax
    0x23a5d83: mov    rdi,rbx
    0x23a5d86: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23a5d8b: mov    edx,DWORD PTR [r14+0x8]
    0x23a5d8f: mov    rdi,r15
    0x23a5d92: mov    esi,eax
    0x23a5d94: call   1f9a000 <GameCore::Game::Eras::ChangeExtraScorePerPrideMoment(GameCore::PlayerTypes, int)@plt>
    0x23a5d99: call   1f724a0 <GameCore::Game::Eras::Edit()@plt>
    0x23a5d9e: mov    r15,rax
    0x23a5da1: mov    rdi,rbx
    0x23a5da4: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23a5da9: mov    edx,DWORD PTR [r14+0xc]
    0x23a5dad: mov    rdi,r15
    0x23a5db0: mov    esi,eax
    0x23a5db2: call   1f32190 <GameCore::Game::Eras::SetMinScoreForExtraEraScore(GameCore::PlayerTypes, int)@plt>
    0x23a5db7: mov    al,0x1
    0x23a5db9: pop    rbx
    0x23a5dba: pop    r14
    0x23a5dbc: pop    r15
    0x23a5dbe: ret
    */
    throw "TODO: reconstruct 0x23a5d70";
}
// XP2 pending 0x23a5dc0
bool GameEffects::Effects::AdjustPlayerEraScore::Remove(GameEffects::PlayerReference object) {
    /* XP2 assembly
    0x23a5dc0: push   r15
    0x23a5dc2: push   r14
    0x23a5dc4: push   rbx
    0x23a5dc5: mov    rbx,rsi
    0x23a5dc8: mov    r14,rdi
    0x23a5dcb: call   1f724a0 <GameCore::Game::Eras::Edit()@plt>
    0x23a5dd0: mov    r15,rax
    0x23a5dd3: mov    rdi,rbx
    0x23a5dd6: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23a5ddb: xor    edx,edx
    0x23a5ddd: sub    edx,DWORD PTR [r14+0x8]
    0x23a5de1: mov    rdi,r15
    0x23a5de4: mov    esi,eax
    0x23a5de6: call   1f9a000 <GameCore::Game::Eras::ChangeExtraScorePerPrideMoment(GameCore::PlayerTypes, int)@plt>
    0x23a5deb: call   1f724a0 <GameCore::Game::Eras::Edit()@plt>
    0x23a5df0: mov    r14,rax
    0x23a5df3: mov    rdi,rbx
    0x23a5df6: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23a5dfb: mov    edx,0x1
    0x23a5e00: mov    rdi,r14
    0x23a5e03: mov    esi,eax
    0x23a5e05: call   1f32190 <GameCore::Game::Eras::SetMinScoreForExtraEraScore(GameCore::PlayerTypes, int)@plt>
    0x23a5e0a: mov    al,0x1
    0x23a5e0c: pop    rbx
    0x23a5e0d: pop    r14
    0x23a5e0f: pop    r15
    0x23a5e11: ret
    */
    throw "TODO: reconstruct 0x23a5dc0";
}
#endif // XP2 scaffold
