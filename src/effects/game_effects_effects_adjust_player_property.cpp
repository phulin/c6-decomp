
#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerProperty
// XP2 pending 0x24322d0
GameEffects::Effects::AdjustPlayerProperty::~AdjustPlayerProperty() {
    /* XP2 assembly
    0x24322d0: push   rbx
    0x24322d1: mov    rbx,rdi
    0x24322d4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24322d9: mov    rdi,rbx
    0x24322dc: pop    rbx
    0x24322dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24322d0";
}
// XP2 pending 0x249ade0
GameEffects::Effects::AdjustPlayerProperty::AdjustPlayerProperty() {
    /* XP2 assembly
    0x249ade0: push   rbx
    0x249ade1: mov    rbx,rdi
    0x249ade4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x249ade9: mov    rax,QWORD PTR [rip+0x167f5d0]        # 3b1a3c0 <vtable for GameEffects::Effects::AdjustPlayerProperty+0xdae08>
    0x249adf0: add    rax,0x10
    0x249adf4: mov    QWORD PTR [rbx],rax
    0x249adf7: pop    rbx
    0x249adf8: ret
    */
    throw "TODO: reconstruct 0x249ade0";
}
// XP2 pending 0x234fa80
const char * GameEffects::Effects::AdjustPlayerProperty::GetTypeName() {
    /* XP2 assembly
    0x234fa80: lea    rax,[rip+0xac3034]        # 2e12abb <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x100b>
    0x234fa87: ret
    */
    throw "TODO: reconstruct 0x234fa80";
}
// XP2 pending 0x234fa90
void GameEffects::Effects::AdjustPlayerProperty::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234fa90: ret
    */
    throw "TODO: reconstruct 0x234fa90";
}
// XP2 pending 0x234faa0
bool GameEffects::Effects::AdjustPlayerProperty::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x234faa0: push   rbx
    0x234faa1: sub    rsp,0x60
    0x234faa5: mov    rbx,rdi
    0x234faa8: lea    rdi,[rsp+0x40]
    0x234faad: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x234fab2: lea    rsi,[rip+0xb490fd]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x234fab9: lea    rdi,[rsp+0x30]
    0x234fabe: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x234fac3: mov    rdi,rsp
    0x234fac6: xor    esi,esi
    0x234fac8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x234facd: mov    rdx,QWORD PTR [rsp+0x30]
    0x234fad2: mov    rcx,QWORD PTR [rsp+0x38]
    0x234fad7: lea    rdi,[rsp+0x8]
    0x234fadc: lea    rsi,[rsp+0x40]
    0x234fae1: mov    r8,rsp
    0x234fae4: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x234fae9: lea    rdi,[rsp+0x8]
    0x234faee: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x234faf3: mov    DWORD PTR [rbx+0xc],eax
    0x234faf6: lea    rsi,[rip+0xb4afb2]        # 2e9aaaf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x537f>
    0x234fafd: lea    rdi,[rsp+0x20]
    0x234fb02: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x234fb07: mov    rdx,QWORD PTR [rsp+0x20]
    0x234fb0c: mov    rcx,QWORD PTR [rsp+0x28]
    0x234fb11: lea    r8,[rip+0xaad23a]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x234fb18: lea    rdi,[rsp+0x8]
    0x234fb1d: lea    rsi,[rsp+0x40]
    0x234fb22: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x234fb27: test   BYTE PTR [rsp+0x8],0x1
    0x234fb2c: je     234fb35
    0x234fb2e: mov    rdi,QWORD PTR [rsp+0x18]
    0x234fb33: jmp    234fb3a
    0x234fb35: lea    rdi,[rsp+0x9]
    0x234fb3a: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x234fb3f: mov    DWORD PTR [rbx+0x8],eax
    0x234fb42: lea    rdi,[rsp+0x8]
    0x234fb47: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x234fb4c: lea    rdi,[rsp+0x40]
    0x234fb51: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x234fb56: mov    al,0x1
    0x234fb58: add    rsp,0x60
    0x234fb5c: pop    rbx
    0x234fb5d: ret
    0x234fb5e: mov    rbx,rax
    0x234fb61: lea    rdi,[rsp+0x8]
    0x234fb66: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x234fb6b: jmp    234fb74
    0x234fb6d: jmp    234fb71
    0x234fb6f: jmp    234fb71
    0x234fb71: mov    rbx,rax
    0x234fb74: lea    rdi,[rsp+0x40]
    0x234fb79: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x234fb7e: mov    rdi,rbx
    0x234fb81: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x234faa0";
}
// XP2 pending 0x234fb90
bool GameEffects::Effects::AdjustPlayerProperty::Apply(GameEffects::PlayerReference object) {
    /* XP2 assembly
    0x234fb90: push   r15
    0x234fb92: push   r14
    0x234fb94: push   rbx
    0x234fb95: mov    r14,rsi
    0x234fb98: mov    r15,rdi
    0x234fb9b: mov    rdi,r14
    0x234fb9e: call   1e35260 <GameCore::Player::Instance::EditDynamicProperties()@plt>
    0x234fba3: mov    rbx,rax
    0x234fba6: mov    rax,QWORD PTR [rbx]
    0x234fba9: mov    esi,DWORD PTR [r15+0x8]
    0x234fbad: mov    rdi,rbx
    0x234fbb0: call   QWORD PTR [rax+0x70]
    0x234fbb3: mov    rdi,rax
    0x234fbb6: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x234fbbb: add    eax,DWORD PTR [r15+0xc]
    0x234fbbf: mov    rcx,QWORD PTR [rbx]
    0x234fbc2: mov    esi,DWORD PTR [r15+0x8]
    0x234fbc6: mov    rdi,rbx
    0x234fbc9: mov    edx,eax
    0x234fbcb: call   QWORD PTR [rcx+0x90]
    0x234fbd1: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x234fbd6: mov    rdi,rax
    0x234fbd9: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x234fbde: lea    rdi,[rax+0x960]
    0x234fbe5: mov    edx,DWORD PTR [r15+0x8]
    0x234fbe9: mov    ecx,DWORD PTR [r15+0xc]
    0x234fbed: mov    rsi,r14
    0x234fbf0: call   1e10ac0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Player::Instance const*, unsigned int, int)@plt>
    0x234fbf5: mov    al,0x1
    0x234fbf7: pop    rbx
    0x234fbf8: pop    r14
    0x234fbfa: pop    r15
    0x234fbfc: ret
    */
    throw "TODO: reconstruct 0x234fb90";
}
// XP2 pending 0x234fc00
bool GameEffects::Effects::AdjustPlayerProperty::Remove(GameEffects::PlayerReference object) {
    /* XP2 assembly
    0x234fc00: push   r15
    0x234fc02: push   r14
    0x234fc04: push   rbx
    0x234fc05: mov    r14,rsi
    0x234fc08: mov    r15,rdi
    0x234fc0b: mov    rdi,r14
    0x234fc0e: call   1e35260 <GameCore::Player::Instance::EditDynamicProperties()@plt>
    0x234fc13: mov    rbx,rax
    0x234fc16: mov    rax,QWORD PTR [rbx]
    0x234fc19: mov    esi,DWORD PTR [r15+0x8]
    0x234fc1d: mov    rdi,rbx
    0x234fc20: call   QWORD PTR [rax+0x70]
    0x234fc23: mov    rdi,rax
    0x234fc26: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x234fc2b: sub    eax,DWORD PTR [r15+0xc]
    0x234fc2f: mov    rcx,QWORD PTR [rbx]
    0x234fc32: mov    esi,DWORD PTR [r15+0x8]
    0x234fc36: mov    rdi,rbx
    0x234fc39: mov    edx,eax
    0x234fc3b: call   QWORD PTR [rcx+0x90]
    0x234fc41: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x234fc46: mov    rdi,rax
    0x234fc49: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x234fc4e: lea    rdi,[rax+0x960]
    0x234fc55: mov    edx,DWORD PTR [r15+0x8]
    0x234fc59: xor    ecx,ecx
    0x234fc5b: sub    ecx,DWORD PTR [r15+0xc]
    0x234fc5f: mov    rsi,r14
    0x234fc62: call   1e10ac0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Player::Instance const*, unsigned int, int)@plt>
    0x234fc67: mov    al,0x1
    0x234fc69: pop    rbx
    0x234fc6a: pop    r14
    0x234fc6c: pop    r15
    0x234fc6e: ret
    */
    throw "TODO: reconstruct 0x234fc00";
}
#endif // XP2 scaffold
