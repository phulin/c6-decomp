
#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGameProperty
// XP2 pending 0x2431d80
GameEffects::Effects::AdjustGameProperty::~AdjustGameProperty() {
    /* XP2 assembly
    0x2431d80: push   rbx
    0x2431d81: mov    rbx,rdi
    0x2431d84: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431d89: mov    rdi,rbx
    0x2431d8c: pop    rbx
    0x2431d8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431d80";
}
// XP2 pending 0x248d000
GameEffects::Effects::AdjustGameProperty::AdjustGameProperty() {
    /* XP2 assembly
    0x248d000: push   rbx
    0x248d001: mov    rbx,rdi
    0x248d004: call   1e18760 <GameEffects::Effects::GameEffect::GameEffect()@plt>
    0x248d009: mov    rax,QWORD PTR [rip+0x1682740]        # 3b0f750 <vtable for GameEffects::Effects::AdjustGameProperty+0xd1b48>
    0x248d010: add    rax,0x10
    0x248d014: mov    QWORD PTR [rbx],rax
    0x248d017: pop    rbx
    0x248d018: ret
    */
    throw "TODO: reconstruct 0x248d000";
}
// XP2 pending 0x234cb70
const char * GameEffects::Effects::AdjustGameProperty::GetTypeName() {
    /* XP2 assembly
    0x234cb70: lea    rax,[rip+0xac5b09]        # 2e12680 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xbd0>
    0x234cb77: ret
    */
    throw "TODO: reconstruct 0x234cb70";
}
// XP2 pending 0x234cb80
void GameEffects::Effects::AdjustGameProperty::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234cb80: ret
    */
    throw "TODO: reconstruct 0x234cb80";
}
// XP2 pending 0x234cb90
bool GameEffects::Effects::AdjustGameProperty::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x234cb90: push   rbx
    0x234cb91: sub    rsp,0x60
    0x234cb95: mov    rbx,rdi
    0x234cb98: lea    rdi,[rsp+0x40]
    0x234cb9d: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x234cba2: lea    rsi,[rip+0xb4c00d]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x234cba9: lea    rdi,[rsp+0x30]
    0x234cbae: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x234cbb3: mov    rdi,rsp
    0x234cbb6: xor    esi,esi
    0x234cbb8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x234cbbd: mov    rdx,QWORD PTR [rsp+0x30]
    0x234cbc2: mov    rcx,QWORD PTR [rsp+0x38]
    0x234cbc7: lea    rdi,[rsp+0x8]
    0x234cbcc: lea    rsi,[rsp+0x40]
    0x234cbd1: mov    r8,rsp
    0x234cbd4: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x234cbd9: lea    rdi,[rsp+0x8]
    0x234cbde: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x234cbe3: mov    DWORD PTR [rbx+0xc],eax
    0x234cbe6: lea    rsi,[rip+0xb4dec2]        # 2e9aaaf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x537f>
    0x234cbed: lea    rdi,[rsp+0x20]
    0x234cbf2: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x234cbf7: mov    rdx,QWORD PTR [rsp+0x20]
    0x234cbfc: mov    rcx,QWORD PTR [rsp+0x28]
    0x234cc01: lea    r8,[rip+0xab014a]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x234cc08: lea    rdi,[rsp+0x8]
    0x234cc0d: lea    rsi,[rsp+0x40]
    0x234cc12: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x234cc17: test   BYTE PTR [rsp+0x8],0x1
    0x234cc1c: je     234cc25
    0x234cc1e: mov    rdi,QWORD PTR [rsp+0x18]
    0x234cc23: jmp    234cc2a
    0x234cc25: lea    rdi,[rsp+0x9]
    0x234cc2a: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x234cc2f: mov    DWORD PTR [rbx+0x8],eax
    0x234cc32: lea    rdi,[rsp+0x8]
    0x234cc37: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x234cc3c: lea    rdi,[rsp+0x40]
    0x234cc41: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x234cc46: mov    al,0x1
    0x234cc48: add    rsp,0x60
    0x234cc4c: pop    rbx
    0x234cc4d: ret
    0x234cc4e: mov    rbx,rax
    0x234cc51: lea    rdi,[rsp+0x8]
    0x234cc56: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x234cc5b: jmp    234cc64
    0x234cc5d: jmp    234cc61
    0x234cc5f: jmp    234cc61
    0x234cc61: mov    rbx,rax
    0x234cc64: lea    rdi,[rsp+0x40]
    0x234cc69: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x234cc6e: mov    rdi,rbx
    0x234cc71: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x234cb90";
}
// XP2 pending 0x234cc80
bool GameEffects::Effects::AdjustGameProperty::Apply(GameEffects::GameReference object) {
    /* XP2 assembly
    0x234cc80: push   r14
    0x234cc82: push   rbx
    0x234cc83: push   rax
    0x234cc84: mov    r14,rdi
    0x234cc87: mov    rdi,rsi
    0x234cc8a: call   1f21da0 <GameCore::Game::Instance::EditDynamicProperties()@plt>
    0x234cc8f: mov    rbx,rax
    0x234cc92: mov    rax,QWORD PTR [rbx]
    0x234cc95: mov    esi,DWORD PTR [r14+0x8]
    0x234cc99: mov    rdi,rbx
    0x234cc9c: call   QWORD PTR [rax+0x70]
    0x234cc9f: mov    rdi,rax
    0x234cca2: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x234cca7: add    eax,DWORD PTR [r14+0xc]
    0x234ccab: mov    rcx,QWORD PTR [rbx]
    0x234ccae: mov    esi,DWORD PTR [r14+0x8]
    0x234ccb2: mov    rdi,rbx
    0x234ccb5: mov    edx,eax
    0x234ccb7: call   QWORD PTR [rcx+0x90]
    0x234ccbd: mov    al,0x1
    0x234ccbf: add    rsp,0x8
    0x234ccc3: pop    rbx
    0x234ccc4: pop    r14
    0x234ccc6: ret
    */
    throw "TODO: reconstruct 0x234cc80";
}
// XP2 pending 0x234ccd0
bool GameEffects::Effects::AdjustGameProperty::Remove(GameEffects::GameReference object) {
    /* XP2 assembly
    0x234ccd0: push   r14
    0x234ccd2: push   rbx
    0x234ccd3: push   rax
    0x234ccd4: mov    r14,rdi
    0x234ccd7: mov    rdi,rsi
    0x234ccda: call   1f21da0 <GameCore::Game::Instance::EditDynamicProperties()@plt>
    0x234ccdf: mov    rbx,rax
    0x234cce2: mov    rax,QWORD PTR [rbx]
    0x234cce5: mov    esi,DWORD PTR [r14+0x8]
    0x234cce9: mov    rdi,rbx
    0x234ccec: call   QWORD PTR [rax+0x70]
    0x234ccef: mov    rdi,rax
    0x234ccf2: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x234ccf7: sub    eax,DWORD PTR [r14+0xc]
    0x234ccfb: mov    rcx,QWORD PTR [rbx]
    0x234ccfe: mov    esi,DWORD PTR [r14+0x8]
    0x234cd02: mov    rdi,rbx
    0x234cd05: mov    edx,eax
    0x234cd07: call   QWORD PTR [rcx+0x90]
    0x234cd0d: mov    al,0x1
    0x234cd0f: add    rsp,0x8
    0x234cd13: pop    rbx
    0x234cd14: pop    r14
    0x234cd16: ret
    */
    throw "TODO: reconstruct 0x234ccd0";
}
#endif // XP2 scaffold
