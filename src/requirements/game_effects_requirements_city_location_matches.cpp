
#if 0 // XP2 scaffold
// GameEffects::Requirements::CityLocationMatches
// XP2 pending 0x2434fc0
GameEffects::Requirements::CityLocationMatches::~CityLocationMatches() {
    /* XP2 assembly
    0x2434fc0: push   rbx
    0x2434fc1: mov    rbx,rdi
    0x2434fc4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2434fc9: mov    rdi,rbx
    0x2434fcc: pop    rbx
    0x2434fcd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434fc0";
}
// XP2 pending 0x25049a0
GameEffects::Requirements::CityLocationMatches::CityLocationMatches() {
    /* XP2 assembly
    0x25049a0: push   rbx
    0x25049a1: mov    rbx,rdi
    0x25049a4: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x25049a9: mov    rax,QWORD PTR [rip+0x161c438]        # 3b20de8 <vtable for GameEffects::Requirements::CityLocationMatches+0xd5d30>
    0x25049b0: add    rax,0x10
    0x25049b4: mov    QWORD PTR [rbx],rax
    0x25049b7: pop    rbx
    0x25049b8: ret
    */
    throw "TODO: reconstruct 0x25049a0";
}
// XP2 pending 0x23776f0
const char * GameEffects::Requirements::CityLocationMatches::GetTypeName() {
    /* XP2 assembly
    0x23776f0: lea    rax,[rip+0xb244e4]        # 2e9bbdb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x64ab>
    0x23776f7: ret
    */
    throw "TODO: reconstruct 0x23776f0";
}
// XP2 pending 0x2377700
void GameEffects::Requirements::CityLocationMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2377700: push   r14
    0x2377702: push   rbx
    0x2377703: push   rax
    0x2377704: mov    rbx,rdi
    0x2377707: lea    rsi,[rip+0xb244ef]        # 2e9bbfd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x64cd>
    0x237770e: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x2377713: mov    rdi,rax
    0x2377716: call   1e761a0 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::ICityInterface>()@plt>
    0x237771b: lea    rsi,[rip+0xc0d012]        # 2f84734 <typeinfo name for GameCore::Messages::BaseMessage+0x54>
    0x2377722: mov    rdi,rbx
    0x2377725: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x237772a: lea    r14,[rip+0xc08dbb]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x2377731: mov    rdi,rax
    0x2377734: mov    rsi,r14
    0x2377737: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x237773c: mov    rdi,rax
    0x237773f: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x2377744: lea    rsi,[rip+0xa9c05f]        # 2e137aa <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1cfa>
    0x237774b: mov    rdi,rbx
    0x237774e: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x2377753: mov    rdi,rax
    0x2377756: mov    rsi,r14
    0x2377759: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x237775e: mov    rdi,rax
    0x2377761: add    rsp,0x8
    0x2377765: pop    rbx
    0x2377766: pop    r14
    0x2377768: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    throw "TODO: reconstruct 0x2377700";
}
// XP2 pending 0x2377770
bool GameEffects::Requirements::CityLocationMatches::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x2377770: push   rbp
    0x2377771: push   r14
    0x2377773: push   rbx
    0x2377774: sub    rsp,0x60
    0x2377778: mov    r14,rdi
    0x237777b: lea    rdi,[rsp+0x40]
    0x2377780: call   1e2fde0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::RequirementParameters const&)@plt>
    0x2377785: lea    rdi,[rsp+0x18]
    0x237778a: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x237778f: lea    rsi,[rip+0xc0cf9e]        # 2f84734 <typeinfo name for GameCore::Messages::BaseMessage+0x54>
    0x2377796: lea    rdi,[rsp+0x30]
    0x237779b: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23777a0: lea    rdi,[rsp+0x8]
    0x23777a5: mov    esi,0xffffffff
    0x23777aa: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23777af: mov    rdx,QWORD PTR [rsp+0x30]
    0x23777b4: mov    rcx,QWORD PTR [rsp+0x38]
    0x23777b9: lea    rdi,[rsp+0x10]
    0x23777be: lea    rsi,[rsp+0x40]
    0x23777c3: lea    r8,[rsp+0x8]
    0x23777c8: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23777cd: lea    rdi,[rsp+0x10]
    0x23777d2: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23777d7: mov    DWORD PTR [rsp+0x18],eax
    0x23777db: lea    rsi,[rip+0xa9bfc8]        # 2e137aa <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1cfa>
    0x23777e2: lea    rdi,[rsp+0x20]
    0x23777e7: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23777ec: lea    rdi,[rsp+0x8]
    0x23777f1: mov    esi,0xffffffff
    0x23777f6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23777fb: mov    rdx,QWORD PTR [rsp+0x20]
    0x2377800: mov    rcx,QWORD PTR [rsp+0x28]
    0x2377805: lea    rdi,[rsp+0x10]
    0x237780a: lea    rsi,[rsp+0x40]
    0x237780f: lea    r8,[rsp+0x8]
    0x2377814: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2377819: lea    rdi,[rsp+0x10]
    0x237781e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2377823: mov    DWORD PTR [rsp+0x1c],eax
    0x2377827: mov    rdi,r14
    0x237782a: call   1effa70 <GameEffects::Requirements::ConstRequirement::GetSubject() const@plt>
    0x237782f: mov    rdi,QWORD PTR [rax]
    0x2377832: call   1e63040 <GameEffects::ICityInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::ICityInterface>()@plt>
    0x2377837: mov    rbx,rax
    0x237783a: lea    rdi,[rsp+0x18]
    0x237783f: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2377844: xor    ebp,ebp
    0x2377846: test   rbx,rbx
    0x2377849: je     237788e
    0x237784b: test   al,al
    0x237784d: je     237788e
    0x237784f: mov    rax,QWORD PTR [rbx]
    0x2377852: mov    rdi,rbx
    0x2377855: call   QWORD PTR [rax+0x8]
    0x2377858: test   rax,rax
    0x237785b: je     237787e
    0x237785d: mov    rdi,rax
    0x2377860: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x2377865: lea    rsi,[rsp+0x18]
    0x237786a: mov    rdi,rax
    0x237786d: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x2377872: movzx  eax,al
    0x2377875: mov    esi,0x3
    0x237787a: sub    esi,eax
    0x237787c: jmp    2377883
    0x237787e: mov    esi,0x3
    0x2377883: mov    bpl,0x1
    0x2377886: mov    rdi,r14
    0x2377889: call   1e0c670 <GameEffects::Requirements::ConstRequirement::SetState(GameEffects::RequirementState)@plt>
    0x237788e: lea    rdi,[rsp+0x40]
    0x2377893: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2377898: mov    eax,ebp
    0x237789a: add    rsp,0x60
    0x237789e: pop    rbx
    0x237789f: pop    r14
    0x23778a1: pop    rbp
    0x23778a2: ret
    0x23778a3: jmp    23778ad
    0x23778a5: jmp    23778ad
    0x23778a7: jmp    23778ad
    0x23778a9: jmp    23778ad
    0x23778ab: jmp    23778ad
    0x23778ad: mov    rbx,rax
    0x23778b0: lea    rdi,[rsp+0x40]
    0x23778b5: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23778ba: mov    rdi,rbx
    0x23778bd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2377770";
}
#endif // XP2 scaffold
