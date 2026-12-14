
#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityProperty
// XP2 pending 0x2431420
GameEffects::Effects::AdjustCityProperty::~AdjustCityProperty() {
    /* XP2 assembly
    0x2431420: push   rbx
    0x2431421: mov    rbx,rdi
    0x2431424: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431429: mov    rdi,rbx
    0x243142c: pop    rbx
    0x243142d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431420";
}
// XP2 pending 0x2477300
GameEffects::Effects::AdjustCityProperty::AdjustCityProperty() {
    /* XP2 assembly
    0x2477300: push   rbx
    0x2477301: mov    rbx,rdi
    0x2477304: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2477309: mov    rax,QWORD PTR [rip+0x16aa930]        # 3b21c40 <vtable for GameEffects::Effects::AdjustCityProperty+0xe6828>
    0x2477310: add    rax,0x10
    0x2477314: mov    QWORD PTR [rbx],rax
    0x2477317: pop    rbx
    0x2477318: ret
    */
    throw "TODO: reconstruct 0x2477300";
}
// XP2 pending 0x23476b0
const char * GameEffects::Effects::AdjustCityProperty::GetTypeName() {
    /* XP2 assembly
    0x23476b0: lea    rax,[rip+0xaca998]        # 2e1204f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x59f>
    0x23476b7: ret
    */
    throw "TODO: reconstruct 0x23476b0";
}
// XP2 pending 0x23476c0
void GameEffects::Effects::AdjustCityProperty::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23476c0: ret
    */
    throw "TODO: reconstruct 0x23476c0";
}
// XP2 pending 0x23476d0
bool GameEffects::Effects::AdjustCityProperty::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x23476d0: push   rbx
    0x23476d1: sub    rsp,0x60
    0x23476d5: mov    rbx,rdi
    0x23476d8: lea    rdi,[rsp+0x40]
    0x23476dd: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x23476e2: lea    rsi,[rip+0xb514cd]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x23476e9: lea    rdi,[rsp+0x30]
    0x23476ee: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23476f3: mov    rdi,rsp
    0x23476f6: xor    esi,esi
    0x23476f8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23476fd: mov    rdx,QWORD PTR [rsp+0x30]
    0x2347702: mov    rcx,QWORD PTR [rsp+0x38]
    0x2347707: lea    rdi,[rsp+0x8]
    0x234770c: lea    rsi,[rsp+0x40]
    0x2347711: mov    r8,rsp
    0x2347714: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2347719: lea    rdi,[rsp+0x8]
    0x234771e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2347723: mov    DWORD PTR [rbx+0xc],eax
    0x2347726: lea    rsi,[rip+0xb53382]        # 2e9aaaf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x537f>
    0x234772d: lea    rdi,[rsp+0x20]
    0x2347732: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2347737: mov    rdx,QWORD PTR [rsp+0x20]
    0x234773c: mov    rcx,QWORD PTR [rsp+0x28]
    0x2347741: lea    r8,[rip+0xab560a]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2347748: lea    rdi,[rsp+0x8]
    0x234774d: lea    rsi,[rsp+0x40]
    0x2347752: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x2347757: test   BYTE PTR [rsp+0x8],0x1
    0x234775c: je     2347765
    0x234775e: mov    rdi,QWORD PTR [rsp+0x18]
    0x2347763: jmp    234776a
    0x2347765: lea    rdi,[rsp+0x9]
    0x234776a: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x234776f: mov    DWORD PTR [rbx+0x8],eax
    0x2347772: lea    rdi,[rsp+0x8]
    0x2347777: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x234777c: lea    rdi,[rsp+0x40]
    0x2347781: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2347786: mov    al,0x1
    0x2347788: add    rsp,0x60
    0x234778c: pop    rbx
    0x234778d: ret
    0x234778e: mov    rbx,rax
    0x2347791: lea    rdi,[rsp+0x8]
    0x2347796: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x234779b: jmp    23477a4
    0x234779d: jmp    23477a1
    0x234779f: jmp    23477a1
    0x23477a1: mov    rbx,rax
    0x23477a4: lea    rdi,[rsp+0x40]
    0x23477a9: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23477ae: mov    rdi,rbx
    0x23477b1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23476d0";
}
// XP2 pending 0x23477c0
bool GameEffects::Effects::AdjustCityProperty::Apply(GameEffects::CityReference object) {
    /* XP2 assembly
    0x23477c0: push   r15
    0x23477c2: push   r14
    0x23477c4: push   rbx
    0x23477c5: mov    r14,rsi
    0x23477c8: mov    r15,rdi
    0x23477cb: mov    rdi,r14
    0x23477ce: call   1f1c170 <GameCore::City::Instance::EditDynamicProperties()@plt>
    0x23477d3: mov    rbx,rax
    0x23477d6: mov    rax,QWORD PTR [rbx]
    0x23477d9: mov    esi,DWORD PTR [r15+0x8]
    0x23477dd: mov    rdi,rbx
    0x23477e0: call   QWORD PTR [rax+0x70]
    0x23477e3: mov    rdi,rax
    0x23477e6: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x23477eb: add    eax,DWORD PTR [r15+0xc]
    0x23477ef: mov    rcx,QWORD PTR [rbx]
    0x23477f2: mov    esi,DWORD PTR [r15+0x8]
    0x23477f6: mov    rdi,rbx
    0x23477f9: mov    edx,eax
    0x23477fb: call   QWORD PTR [rcx+0x90]
    0x2347801: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x2347806: mov    rdi,rax
    0x2347809: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x234780e: lea    rdi,[rax+0x1920]
    0x2347815: mov    edx,DWORD PTR [r15+0x8]
    0x2347819: mov    ecx,DWORD PTR [r15+0xc]
    0x234781d: mov    rsi,r14
    0x2347820: call   1e00bd0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance const*, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::City::Instance const*, unsigned int, int)@plt>
    0x2347825: mov    al,0x1
    0x2347827: pop    rbx
    0x2347828: pop    r14
    0x234782a: pop    r15
    0x234782c: ret
    */
    throw "TODO: reconstruct 0x23477c0";
}
// XP2 pending 0x2347830
bool GameEffects::Effects::AdjustCityProperty::Remove(GameEffects::CityReference object) {
    /* XP2 assembly
    0x2347830: push   r15
    0x2347832: push   r14
    0x2347834: push   rbx
    0x2347835: mov    r14,rsi
    0x2347838: mov    r15,rdi
    0x234783b: mov    rdi,r14
    0x234783e: call   1f1c170 <GameCore::City::Instance::EditDynamicProperties()@plt>
    0x2347843: mov    rbx,rax
    0x2347846: mov    rax,QWORD PTR [rbx]
    0x2347849: mov    esi,DWORD PTR [r15+0x8]
    0x234784d: mov    rdi,rbx
    0x2347850: call   QWORD PTR [rax+0x70]
    0x2347853: mov    rdi,rax
    0x2347856: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x234785b: sub    eax,DWORD PTR [r15+0xc]
    0x234785f: mov    rcx,QWORD PTR [rbx]
    0x2347862: mov    esi,DWORD PTR [r15+0x8]
    0x2347866: mov    rdi,rbx
    0x2347869: mov    edx,eax
    0x234786b: call   QWORD PTR [rcx+0x90]
    0x2347871: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x2347876: mov    rdi,rax
    0x2347879: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x234787e: lea    rdi,[rax+0x1920]
    0x2347885: mov    edx,DWORD PTR [r15+0x8]
    0x2347889: xor    ecx,ecx
    0x234788b: sub    ecx,DWORD PTR [r15+0xc]
    0x234788f: mov    rsi,r14
    0x2347892: call   1e00bd0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance const*, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::City::Instance const*, unsigned int, int)@plt>
    0x2347897: mov    al,0x1
    0x2347899: pop    rbx
    0x234789a: pop    r14
    0x234789c: pop    r15
    0x234789e: ret
    */
    throw "TODO: reconstruct 0x2347830";
}
#endif // XP2 scaffold
