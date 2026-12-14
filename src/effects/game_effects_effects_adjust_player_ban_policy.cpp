
#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerBanPolicy
// XP2 pending 0x2437ca0
GameEffects::Effects::AdjustPlayerBanPolicy::~AdjustPlayerBanPolicy() {
    /* XP2 assembly
    0x2437ca0: push   rbx
    0x2437ca1: mov    rbx,rdi
    0x2437ca4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437ca9: mov    rdi,rbx
    0x2437cac: pop    rbx
    0x2437cad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437ca0";
}
// XP2 pending 0x25fb990
GameEffects::Effects::AdjustPlayerBanPolicy::AdjustPlayerBanPolicy() {
    /* XP2 assembly
    0x25fb990: push   rbx
    0x25fb991: mov    rbx,rdi
    0x25fb994: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25fb999: mov    rax,QWORD PTR [rip+0x151b7e8]        # 3b17188 <vtable for GameEffects::Effects::AdjustPlayerBanPolicy+0xbc740>
    0x25fb9a0: add    rax,0x10
    0x25fb9a4: mov    QWORD PTR [rbx],rax
    0x25fb9a7: pop    rbx
    0x25fb9a8: ret
    */
    throw "TODO: reconstruct 0x25fb990";
}
// XP2 pending 0x23d2a20
const char * GameEffects::Effects::AdjustPlayerBanPolicy::GetTypeName() {
    /* XP2 assembly
    0x23d2a20: lea    rax,[rip+0xad042e]        # 2ea2e55 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd725>
    0x23d2a27: ret
    */
    throw "TODO: reconstruct 0x23d2a20";
}
// XP2 pending 0x23d2a30
void GameEffects::Effects::AdjustPlayerBanPolicy::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d2a30: ret
    */
    throw "TODO: reconstruct 0x23d2a30";
}
// XP2 pending 0x23d2a40
bool GameEffects::Effects::AdjustPlayerBanPolicy::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x23d2a40: push   rbx
    0x23d2a41: sub    rsp,0x30
    0x23d2a45: mov    rbx,rdi
    0x23d2a48: lea    rdi,[rsp+0x10]
    0x23d2a4d: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x23d2a52: lea    rsi,[rip+0xa4434e]        # 2e16da7 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x337>
    0x23d2a59: mov    rdi,rsp
    0x23d2a5c: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23d2a61: call   1e958b0 <GameCore::Definitions::GetPolicyDefinitions()@plt>
    0x23d2a66: mov    rsi,QWORD PTR [rsp]
    0x23d2a6a: mov    rdx,QWORD PTR [rsp+0x8]
    0x23d2a6f: lea    rdi,[rsp+0x10]
    0x23d2a74: mov    r8d,0xffffffff
    0x23d2a7a: mov    rcx,rax
    0x23d2a7d: call   1eba490 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> const&, unsigned int) const@plt>
    0x23d2a82: mov    DWORD PTR [rbx+0x8],eax
    0x23d2a85: lea    rdi,[rsp+0x10]
    0x23d2a8a: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23d2a8f: mov    al,0x1
    0x23d2a91: add    rsp,0x30
    0x23d2a95: pop    rbx
    0x23d2a96: ret
    0x23d2a97: mov    rbx,rax
    0x23d2a9a: lea    rdi,[rsp+0x10]
    0x23d2a9f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23d2aa4: mov    rdi,rbx
    0x23d2aa7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23d2a40";
}
// XP2 pending 0x23d2ab0
bool GameEffects::Effects::AdjustPlayerBanPolicy::Apply(GameEffects::PlayerReference object) {
    /* XP2 assembly
    0x23d2ab0: push   rbx
    0x23d2ab1: mov    rbx,rdi
    0x23d2ab4: mov    rdi,rsi
    0x23d2ab7: call   1ebd660 <GameCore::Player::Instance::EditCulture()@plt>
    0x23d2abc: mov    esi,DWORD PTR [rbx+0x8]
    0x23d2abf: mov    edx,0x1
    0x23d2ac4: mov    rdi,rax
    0x23d2ac7: call   1e7d2a0 <GameCore::Player::Culture::SetPolicyBanned(GameCore::PolicyTypes, bool)@plt>
    0x23d2acc: mov    al,0x1
    0x23d2ace: pop    rbx
    0x23d2acf: ret
    */
    throw "TODO: reconstruct 0x23d2ab0";
}
// XP2 pending 0x23d2ad0
bool GameEffects::Effects::AdjustPlayerBanPolicy::Remove(GameEffects::PlayerReference object) {
    /* XP2 assembly
    0x23d2ad0: push   rbx
    0x23d2ad1: mov    rbx,rdi
    0x23d2ad4: mov    rdi,rsi
    0x23d2ad7: call   1ebd660 <GameCore::Player::Instance::EditCulture()@plt>
    0x23d2adc: mov    esi,DWORD PTR [rbx+0x8]
    0x23d2adf: xor    edx,edx
    0x23d2ae1: mov    rdi,rax
    0x23d2ae4: call   1e7d2a0 <GameCore::Player::Culture::SetPolicyBanned(GameCore::PolicyTypes, bool)@plt>
    0x23d2ae9: mov    al,0x1
    0x23d2aeb: pop    rbx
    0x23d2aec: ret
    */
    throw "TODO: reconstruct 0x23d2ad0";
}
// XP2 pending 0x23d2af0
bool GameEffects::Effects::AdjustPlayerBanPolicy::SupportsRemove() const {
    /* XP2 assembly
    0x23d2af0: mov    al,0x1
    0x23d2af2: ret
    */
    throw "TODO: reconstruct 0x23d2af0";
}
#endif // XP2 scaffold
