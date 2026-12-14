
#if 0 // XP2 scaffold
// GameEffects::Effects::AddBelief
// XP2 pending 0x2430e30
GameEffects::Effects::AddBelief::~AddBelief() {
    /* XP2 assembly
    0x2430e30: push   rbx
    0x2430e31: mov    rbx,rdi
    0x2430e34: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2430e39: mov    rdi,rbx
    0x2430e3c: pop    rbx
    0x2430e3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2430e30";
}
// XP2 pending 0x2468a70
GameEffects::Effects::AddBelief::AddBelief() {
    /* XP2 assembly
    0x2468a70: push   rbx
    0x2468a71: mov    rbx,rdi
    0x2468a74: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2468a79: mov    rax,QWORD PTR [rip+0x16b7d10]        # 3b20790 <vtable for GameEffects::Effects::AddBelief+0xe6eb8>
    0x2468a80: add    rax,0x10
    0x2468a84: mov    QWORD PTR [rbx],rax
    0x2468a87: pop    rbx
    0x2468a88: ret
    */
    throw "TODO: reconstruct 0x2468a70";
}
// XP2 pending 0x23438c0
const char * GameEffects::Effects::AddBelief::GetTypeName() {
    /* XP2 assembly
    0x23438c0: lea    rax,[rip+0xb53750]        # 2e97017 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x18e7>
    0x23438c7: ret
    */
    throw "TODO: reconstruct 0x23438c0";
}
// XP2 pending 0x23438d0
void GameEffects::Effects::AddBelief::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23438d0: push   rbx
    0x23438d1: mov    rbx,rdi
    0x23438d4: lea    rsi,[rip+0xc3ca17]        # 2f802f2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameHeroesManager, GameCore::Game::HeroesManager>+0x162>
    0x23438db: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x23438e0: lea    rsi,[rip+0xb53742]        # 2e97029 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x18f9>
    0x23438e7: mov    rdi,rbx
    0x23438ea: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23438ef: mov    rdi,rbx
    0x23438f2: call   1efed40 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IPlayerInterface>()@plt>
    0x23438f7: lea    rsi,[rip+0xb53759]        # 2e97057 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1927>
    0x23438fe: mov    rdi,rbx
    0x2343901: pop    rbx
    0x2343902: jmp    1ef6180 <GameEffects::TypeInfo::GameCapability(char const*)@plt>
    */
    throw "TODO: reconstruct 0x23438d0";
}
// XP2 pending 0x2343910
bool GameEffects::Effects::AddBelief::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2343910: push   rbx
    0x2343911: sub    rsp,0x40
    0x2343915: mov    rbx,rdi
    0x2343918: lea    rdi,[rsp+0x20]
    0x234391d: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x2343922: lea    rsi,[rip+0xb5528d]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x2343929: lea    rdi,[rsp+0x10]
    0x234392e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2343933: mov    rdi,rsp
    0x2343936: mov    esi,0x1
    0x234393b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2343940: mov    rdx,QWORD PTR [rsp+0x10]
    0x2343945: mov    rcx,QWORD PTR [rsp+0x18]
    0x234394a: lea    rdi,[rsp+0x8]
    0x234394f: lea    rsi,[rsp+0x20]
    0x2343954: mov    r8,rsp
    0x2343957: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x234395c: lea    rdi,[rsp+0x8]
    0x2343961: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2343966: mov    DWORD PTR [rbx+0x8],eax
    0x2343969: lea    rdi,[rsp+0x20]
    0x234396e: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2343973: mov    al,0x1
    0x2343975: add    rsp,0x40
    0x2343979: pop    rbx
    0x234397a: ret
    0x234397b: jmp    234397d
    0x234397d: mov    rbx,rax
    0x2343980: lea    rdi,[rsp+0x20]
    0x2343985: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x234398a: mov    rdi,rbx
    0x234398d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2343910";
}
// XP2 pending 0x23439a0
bool GameEffects::Effects::AddBelief::Apply(GameEffects::PlayerReference object) {
    /* XP2 assembly
    0x23439a0: push   rbx
    0x23439a1: mov    rbx,rdi
    0x23439a4: mov    rdi,rsi
    0x23439a7: call   1e6e590 <GameCore::Player::Instance::EditReligion()@plt>
    0x23439ac: mov    esi,DWORD PTR [rbx+0x8]
    0x23439af: mov    rdi,rax
    0x23439b2: call   1ef5cd0 <GameCore::Player::Religion::ChangeNumBeliefsEarned(int)@plt>
    0x23439b7: mov    al,0x1
    0x23439b9: pop    rbx
    0x23439ba: ret
    */
    throw "TODO: reconstruct 0x23439a0";
}
// XP2 pending 0x23439c0
bool GameEffects::Effects::AddBelief::Remove(GameEffects::PlayerReference object) {
    /* XP2 assembly
    0x23439c0: xor    eax,eax
    0x23439c2: ret
    */
    throw "TODO: reconstruct 0x23439c0";
}
// XP2 pending 0x23439d0
bool GameEffects::Effects::AddBelief::SupportsRemove() const {
    /* XP2 assembly
    0x23439d0: xor    eax,eax
    0x23439d2: ret
    */
    throw "TODO: reconstruct 0x23439d0";
}
#endif // XP2 scaffold
