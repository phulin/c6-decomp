
#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitProperty
// XP2 pending 0x2433590
GameEffects::Effects::AdjustUnitProperty::~AdjustUnitProperty() {
    /* XP2 assembly
    0x2433590: push   rbx
    0x2433591: mov    rbx,rdi
    0x2433594: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433599: mov    rdi,rbx
    0x243359c: pop    rbx
    0x243359d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433590";
}
// XP2 pending 0x24c64b0
GameEffects::Effects::AdjustUnitProperty::AdjustUnitProperty() {
    /* XP2 assembly
    0x24c64b0: push   rbx
    0x24c64b1: mov    rbx,rdi
    0x24c64b4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c64b9: mov    rax,QWORD PTR [rip+0x1641be0]        # 3b080a0 <vtable for GameEffects::Effects::AdjustUnitProperty+0xc3bd8>
    0x24c64c0: add    rax,0x10
    0x24c64c4: mov    QWORD PTR [rbx],rax
    0x24c64c7: pop    rbx
    0x24c64c8: ret
    */
    throw "TODO: reconstruct 0x24c64b0";
}
// XP2 pending 0x235a930
const char * GameEffects::Effects::AdjustUnitProperty::GetTypeName() {
    /* XP2 assembly
    0x235a930: lea    rax,[rip+0xab8b7d]        # 2e134b4 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1a04>
    0x235a937: ret
    */
    throw "TODO: reconstruct 0x235a930";
}
// XP2 pending 0x235a940
void GameEffects::Effects::AdjustUnitProperty::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235a940: ret
    */
    throw "TODO: reconstruct 0x235a940";
}
// XP2 pending 0x235a950
bool GameEffects::Effects::AdjustUnitProperty::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x235a950: push   rbx
    0x235a951: sub    rsp,0x60
    0x235a955: mov    rbx,rdi
    0x235a958: lea    rdi,[rsp+0x40]
    0x235a95d: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x235a962: lea    rsi,[rip+0xb3e24d]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x235a969: lea    rdi,[rsp+0x30]
    0x235a96e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x235a973: mov    rdi,rsp
    0x235a976: xor    esi,esi
    0x235a978: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x235a97d: mov    rdx,QWORD PTR [rsp+0x30]
    0x235a982: mov    rcx,QWORD PTR [rsp+0x38]
    0x235a987: lea    rdi,[rsp+0x8]
    0x235a98c: lea    rsi,[rsp+0x40]
    0x235a991: mov    r8,rsp
    0x235a994: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x235a999: lea    rdi,[rsp+0x8]
    0x235a99e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x235a9a3: mov    DWORD PTR [rbx+0xc],eax
    0x235a9a6: lea    rsi,[rip+0xb40102]        # 2e9aaaf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x537f>
    0x235a9ad: lea    rdi,[rsp+0x20]
    0x235a9b2: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x235a9b7: mov    rdx,QWORD PTR [rsp+0x20]
    0x235a9bc: mov    rcx,QWORD PTR [rsp+0x28]
    0x235a9c1: lea    r8,[rip+0xaa238a]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x235a9c8: lea    rdi,[rsp+0x8]
    0x235a9cd: lea    rsi,[rsp+0x40]
    0x235a9d2: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x235a9d7: test   BYTE PTR [rsp+0x8],0x1
    0x235a9dc: je     235a9e5
    0x235a9de: mov    rdi,QWORD PTR [rsp+0x18]
    0x235a9e3: jmp    235a9ea
    0x235a9e5: lea    rdi,[rsp+0x9]
    0x235a9ea: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x235a9ef: mov    DWORD PTR [rbx+0x8],eax
    0x235a9f2: lea    rdi,[rsp+0x8]
    0x235a9f7: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x235a9fc: lea    rdi,[rsp+0x40]
    0x235aa01: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x235aa06: mov    al,0x1
    0x235aa08: add    rsp,0x60
    0x235aa0c: pop    rbx
    0x235aa0d: ret
    0x235aa0e: mov    rbx,rax
    0x235aa11: lea    rdi,[rsp+0x8]
    0x235aa16: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x235aa1b: jmp    235aa24
    0x235aa1d: jmp    235aa21
    0x235aa1f: jmp    235aa21
    0x235aa21: mov    rbx,rax
    0x235aa24: lea    rdi,[rsp+0x40]
    0x235aa29: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x235aa2e: mov    rdi,rbx
    0x235aa31: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x235a950";
}
// XP2 pending 0x235aa40
bool GameEffects::Effects::AdjustUnitProperty::Apply(GameEffects::UnitReference object) {
    /* XP2 assembly
    0x235aa40: push   r14
    0x235aa42: push   rbx
    0x235aa43: push   rax
    0x235aa44: mov    r14,rdi
    0x235aa47: mov    rdi,rsi
    0x235aa4a: call   1ed45b0 <GameCore::Unit::Instance::EditDynamicProperties()@plt>
    0x235aa4f: mov    rbx,rax
    0x235aa52: mov    rax,QWORD PTR [rbx]
    0x235aa55: mov    esi,DWORD PTR [r14+0x8]
    0x235aa59: mov    rdi,rbx
    0x235aa5c: call   QWORD PTR [rax+0x70]
    0x235aa5f: mov    rdi,rax
    0x235aa62: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x235aa67: add    eax,DWORD PTR [r14+0xc]
    0x235aa6b: mov    rcx,QWORD PTR [rbx]
    0x235aa6e: mov    esi,DWORD PTR [r14+0x8]
    0x235aa72: mov    rdi,rbx
    0x235aa75: mov    edx,eax
    0x235aa77: call   QWORD PTR [rcx+0x90]
    0x235aa7d: mov    al,0x1
    0x235aa7f: add    rsp,0x8
    0x235aa83: pop    rbx
    0x235aa84: pop    r14
    0x235aa86: ret
    */
    throw "TODO: reconstruct 0x235aa40";
}
// XP2 pending 0x235aa90
bool GameEffects::Effects::AdjustUnitProperty::Remove(GameEffects::UnitReference object) {
    /* XP2 assembly
    0x235aa90: push   r14
    0x235aa92: push   rbx
    0x235aa93: push   rax
    0x235aa94: mov    r14,rdi
    0x235aa97: mov    rdi,rsi
    0x235aa9a: call   1ed45b0 <GameCore::Unit::Instance::EditDynamicProperties()@plt>
    0x235aa9f: mov    rbx,rax
    0x235aaa2: mov    rax,QWORD PTR [rbx]
    0x235aaa5: mov    esi,DWORD PTR [r14+0x8]
    0x235aaa9: mov    rdi,rbx
    0x235aaac: call   QWORD PTR [rax+0x70]
    0x235aaaf: mov    rdi,rax
    0x235aab2: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x235aab7: sub    eax,DWORD PTR [r14+0xc]
    0x235aabb: mov    rcx,QWORD PTR [rbx]
    0x235aabe: mov    esi,DWORD PTR [r14+0x8]
    0x235aac2: mov    rdi,rbx
    0x235aac5: mov    edx,eax
    0x235aac7: call   QWORD PTR [rcx+0x90]
    0x235aacd: mov    al,0x1
    0x235aacf: add    rsp,0x8
    0x235aad3: pop    rbx
    0x235aad4: pop    r14
    0x235aad6: ret
    */
    throw "TODO: reconstruct 0x235aa90";
}
#endif // XP2 scaffold
