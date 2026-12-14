
#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictProperty
// XP2 pending 0x2431980
GameEffects::Effects::AdjustDistrictProperty::~AdjustDistrictProperty() {
    /* XP2 assembly
    0x2431980: push   rbx
    0x2431981: mov    rbx,rdi
    0x2431984: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431989: mov    rdi,rbx
    0x243198c: pop    rbx
    0x243198d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431980";
}
// XP2 pending 0x2483eb0
GameEffects::Effects::AdjustDistrictProperty::AdjustDistrictProperty() {
    /* XP2 assembly
    0x2483eb0: push   rbx
    0x2483eb1: mov    rbx,rdi
    0x2483eb4: call   1f9d890 <GameEffects::Effects::DistrictEffect::DistrictEffect()@plt>
    0x2483eb9: mov    rax,QWORD PTR [rip+0x1697180]        # 3b1b040 <vtable for GameEffects::Effects::AdjustDistrictProperty+0xde4f8>
    0x2483ec0: add    rax,0x10
    0x2483ec4: mov    QWORD PTR [rbx],rax
    0x2483ec7: pop    rbx
    0x2483ec8: ret
    */
    throw "TODO: reconstruct 0x2483eb0";
}
// XP2 pending 0x234aa20
const char * GameEffects::Effects::AdjustDistrictProperty::GetTypeName() {
    /* XP2 assembly
    0x234aa20: lea    rax,[rip+0xac79bb]        # 2e123e2 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x932>
    0x234aa27: ret
    */
    throw "TODO: reconstruct 0x234aa20";
}
// XP2 pending 0x234aa30
void GameEffects::Effects::AdjustDistrictProperty::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234aa30: ret
    */
    throw "TODO: reconstruct 0x234aa30";
}
// XP2 pending 0x234aa40
bool GameEffects::Effects::AdjustDistrictProperty::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x234aa40: push   rbx
    0x234aa41: sub    rsp,0x60
    0x234aa45: mov    rbx,rdi
    0x234aa48: lea    rdi,[rsp+0x40]
    0x234aa4d: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x234aa52: lea    rsi,[rip+0xb4e15d]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x234aa59: lea    rdi,[rsp+0x30]
    0x234aa5e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x234aa63: mov    rdi,rsp
    0x234aa66: xor    esi,esi
    0x234aa68: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x234aa6d: mov    rdx,QWORD PTR [rsp+0x30]
    0x234aa72: mov    rcx,QWORD PTR [rsp+0x38]
    0x234aa77: lea    rdi,[rsp+0x8]
    0x234aa7c: lea    rsi,[rsp+0x40]
    0x234aa81: mov    r8,rsp
    0x234aa84: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x234aa89: lea    rdi,[rsp+0x8]
    0x234aa8e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x234aa93: mov    DWORD PTR [rbx+0xc],eax
    0x234aa96: lea    rsi,[rip+0xb50012]        # 2e9aaaf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x537f>
    0x234aa9d: lea    rdi,[rsp+0x20]
    0x234aaa2: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x234aaa7: mov    rdx,QWORD PTR [rsp+0x20]
    0x234aaac: mov    rcx,QWORD PTR [rsp+0x28]
    0x234aab1: lea    r8,[rip+0xab229a]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x234aab8: lea    rdi,[rsp+0x8]
    0x234aabd: lea    rsi,[rsp+0x40]
    0x234aac2: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x234aac7: test   BYTE PTR [rsp+0x8],0x1
    0x234aacc: je     234aad5
    0x234aace: mov    rdi,QWORD PTR [rsp+0x18]
    0x234aad3: jmp    234aada
    0x234aad5: lea    rdi,[rsp+0x9]
    0x234aada: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x234aadf: mov    DWORD PTR [rbx+0x8],eax
    0x234aae2: lea    rdi,[rsp+0x8]
    0x234aae7: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x234aaec: lea    rdi,[rsp+0x40]
    0x234aaf1: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x234aaf6: mov    al,0x1
    0x234aaf8: add    rsp,0x60
    0x234aafc: pop    rbx
    0x234aafd: ret
    0x234aafe: mov    rbx,rax
    0x234ab01: lea    rdi,[rsp+0x8]
    0x234ab06: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x234ab0b: jmp    234ab14
    0x234ab0d: jmp    234ab11
    0x234ab0f: jmp    234ab11
    0x234ab11: mov    rbx,rax
    0x234ab14: lea    rdi,[rsp+0x40]
    0x234ab19: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x234ab1e: mov    rdi,rbx
    0x234ab21: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x234aa40";
}
// XP2 pending 0x234ab30
bool GameEffects::Effects::AdjustDistrictProperty::Apply(GameEffects::DistrictReference object) {
    /* XP2 assembly
    0x234ab30: push   r14
    0x234ab32: push   rbx
    0x234ab33: push   rax
    0x234ab34: mov    r14,rdi
    0x234ab37: mov    rdi,rsi
    0x234ab3a: call   1e77e20 <GameCore::District::Instance::EditDynamicProperties()@plt>
    0x234ab3f: mov    rbx,rax
    0x234ab42: mov    rax,QWORD PTR [rbx]
    0x234ab45: mov    esi,DWORD PTR [r14+0x8]
    0x234ab49: mov    rdi,rbx
    0x234ab4c: call   QWORD PTR [rax+0x70]
    0x234ab4f: mov    rdi,rax
    0x234ab52: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x234ab57: add    eax,DWORD PTR [r14+0xc]
    0x234ab5b: mov    rcx,QWORD PTR [rbx]
    0x234ab5e: mov    esi,DWORD PTR [r14+0x8]
    0x234ab62: mov    rdi,rbx
    0x234ab65: mov    edx,eax
    0x234ab67: call   QWORD PTR [rcx+0x90]
    0x234ab6d: mov    al,0x1
    0x234ab6f: add    rsp,0x8
    0x234ab73: pop    rbx
    0x234ab74: pop    r14
    0x234ab76: ret
    */
    throw "TODO: reconstruct 0x234ab30";
}
// XP2 pending 0x234ab80
bool GameEffects::Effects::AdjustDistrictProperty::Remove(GameEffects::DistrictReference object) {
    /* XP2 assembly
    0x234ab80: push   r14
    0x234ab82: push   rbx
    0x234ab83: push   rax
    0x234ab84: mov    r14,rdi
    0x234ab87: mov    rdi,rsi
    0x234ab8a: call   1e77e20 <GameCore::District::Instance::EditDynamicProperties()@plt>
    0x234ab8f: mov    rbx,rax
    0x234ab92: mov    rax,QWORD PTR [rbx]
    0x234ab95: mov    esi,DWORD PTR [r14+0x8]
    0x234ab99: mov    rdi,rbx
    0x234ab9c: call   QWORD PTR [rax+0x70]
    0x234ab9f: mov    rdi,rax
    0x234aba2: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x234aba7: sub    eax,DWORD PTR [r14+0xc]
    0x234abab: mov    rcx,QWORD PTR [rbx]
    0x234abae: mov    esi,DWORD PTR [r14+0x8]
    0x234abb2: mov    rdi,rbx
    0x234abb5: mov    edx,eax
    0x234abb7: call   QWORD PTR [rcx+0x90]
    0x234abbd: mov    al,0x1
    0x234abbf: add    rsp,0x8
    0x234abc3: pop    rbx
    0x234abc4: pop    r14
    0x234abc6: ret
    */
    throw "TODO: reconstruct 0x234ab80";
}
#endif // XP2 scaffold
