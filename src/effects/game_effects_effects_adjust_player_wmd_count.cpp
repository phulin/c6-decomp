
#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerWMDCount
// XP2 pending 0x24326a0
GameEffects::Effects::AdjustPlayerWMDCount::~AdjustPlayerWMDCount() {
    /* XP2 assembly
    0x24326a0: push   rbx
    0x24326a1: mov    rbx,rdi
    0x24326a4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24326a9: mov    rdi,rbx
    0x24326ac: pop    rbx
    0x24326ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24326a0";
}
// XP2 pending 0x24a4490
GameEffects::Effects::AdjustPlayerWMDCount::AdjustPlayerWMDCount() {
    /* XP2 assembly
    0x24a4490: push   rbx
    0x24a4491: mov    rbx,rdi
    0x24a4494: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24a4499: mov    rax,QWORD PTR [rip+0x167c8f8]        # 3b20d98 <vtable for GameEffects::Effects::AdjustPlayerWMDCount+0xe0710>
    0x24a44a0: add    rax,0x10
    0x24a44a4: mov    QWORD PTR [rbx],rax
    0x24a44a7: pop    rbx
    0x24a44a8: ret
    */
    throw "TODO: reconstruct 0x24a4490";
}
// XP2 pending 0x23523d0
const char * GameEffects::Effects::AdjustPlayerWMDCount::GetTypeName() {
    /* XP2 assembly
    0x23523d0: lea    rax,[rip+0xac1168]        # 2e1353f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1a8f>
    0x23523d7: ret
    */
    throw "TODO: reconstruct 0x23523d0";
}
// XP2 pending 0x23523e0
void GameEffects::Effects::AdjustPlayerWMDCount::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23523e0: ret
    */
    throw "TODO: reconstruct 0x23523e0";
}
// XP2 pending 0x23523f0
bool GameEffects::Effects::AdjustPlayerWMDCount::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x23523f0: push   rbx
    0x23523f1: sub    rsp,0x50
    0x23523f5: mov    rbx,rdi
    0x23523f8: lea    rdi,[rsp+0x30]
    0x23523fd: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x2352402: lea    rsi,[rip+0xc0ee15]        # 2f6121e <Serialization::CurrentVersion+0x4e>
    0x2352409: lea    rdi,[rsp+0x20]
    0x235240e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2352413: call   1f62f10 <GameCore::Definitions::GetWMDDefinitions()@plt>
    0x2352418: mov    rsi,QWORD PTR [rsp+0x20]
    0x235241d: mov    rdx,QWORD PTR [rsp+0x28]
    0x2352422: lea    rdi,[rsp+0x30]
    0x2352427: mov    r8d,0xffffffff
    0x235242d: mov    rcx,rax
    0x2352430: call   1e1d930 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD> const&, unsigned int) const@plt>
    0x2352435: mov    DWORD PTR [rbx+0x8],eax
    0x2352438: lea    rsi,[rip+0xb46777]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x235243f: lea    rdi,[rsp+0x10]
    0x2352444: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2352449: mov    rdi,rsp
    0x235244c: xor    esi,esi
    0x235244e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2352453: mov    rdx,QWORD PTR [rsp+0x10]
    0x2352458: mov    rcx,QWORD PTR [rsp+0x18]
    0x235245d: lea    rdi,[rsp+0x8]
    0x2352462: lea    rsi,[rsp+0x30]
    0x2352467: mov    r8,rsp
    0x235246a: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x235246f: lea    rdi,[rsp+0x8]
    0x2352474: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2352479: mov    DWORD PTR [rbx+0xc],eax
    0x235247c: lea    rdi,[rsp+0x30]
    0x2352481: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2352486: mov    al,0x1
    0x2352488: add    rsp,0x50
    0x235248c: pop    rbx
    0x235248d: ret
    0x235248e: jmp    2352492
    0x2352490: jmp    2352492
    0x2352492: mov    rbx,rax
    0x2352495: lea    rdi,[rsp+0x30]
    0x235249a: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x235249f: mov    rdi,rbx
    0x23524a2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23523f0";
}
// XP2 pending 0x23524b0
bool GameEffects::Effects::AdjustPlayerWMDCount::Apply(GameEffects::PlayerReference object) {
    /* XP2 assembly
    0x23524b0: push   r14
    0x23524b2: push   rbx
    0x23524b3: push   rax
    0x23524b4: mov    r14,rsi
    0x23524b7: mov    rbx,rdi
    0x23524ba: mov    rdi,r14
    0x23524bd: call   1fa30d0 <GameCore::Player::Instance::EditWMDs()@plt>
    0x23524c2: mov    esi,DWORD PTR [rbx+0x8]
    0x23524c5: mov    edx,DWORD PTR [rbx+0xc]
    0x23524c8: mov    rdi,rax
    0x23524cb: call   1ea5300 <GameCore::Player::WMDs::ChangeWeaponCount(GameCore::WMDTypes, int)@plt>
    0x23524d0: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x23524d5: mov    rdi,rax
    0x23524d8: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x23524dd: lea    rdi,[rax+0x15f0]
    0x23524e4: mov    edx,DWORD PTR [rbx+0xc]
    0x23524e7: mov    rsi,r14
    0x23524ea: call   1e7a330 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Player::Instance*, int)@plt>
    0x23524ef: mov    al,0x1
    0x23524f1: add    rsp,0x8
    0x23524f5: pop    rbx
    0x23524f6: pop    r14
    0x23524f8: ret
    */
    throw "TODO: reconstruct 0x23524b0";
}
// XP2 pending 0x2352500
bool GameEffects::Effects::AdjustPlayerWMDCount::Remove(GameEffects::PlayerReference object) {
    /* XP2 assembly
    0x2352500: xor    eax,eax
    0x2352502: ret
    */
    throw "TODO: reconstruct 0x2352500";
}
// XP2 pending 0x2352510
bool GameEffects::Effects::AdjustPlayerWMDCount::SupportsRemove() const {
    /* XP2 assembly
    0x2352510: xor    eax,eax
    0x2352512: ret
    */
    throw "TODO: reconstruct 0x2352510";
}
#endif // XP2 scaffold
