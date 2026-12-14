
#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerLeaderTypeMatches
// XP2 pending 0x2435320
GameEffects::Requirements::PlayerLeaderTypeMatches::~PlayerLeaderTypeMatches() {
    /* XP2 assembly
    0x2435320: push   rbx
    0x2435321: mov    rbx,rdi
    0x2435324: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2435329: mov    rdi,rbx
    0x243532c: pop    rbx
    0x243532d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435320";
}
// XP2 pending 0x2532730
GameEffects::Requirements::PlayerLeaderTypeMatches::PlayerLeaderTypeMatches() {
    /* XP2 assembly
    0x2532730: push   rbx
    0x2532731: mov    rbx,rdi
    0x2532734: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x2532739: mov    rax,QWORD PTR [rip+0x15de8e0]        # 3b11020 <vtable for GameEffects::Requirements::PlayerLeaderTypeMatches+0xc3e28>
    0x2532740: add    rax,0x10
    0x2532744: mov    QWORD PTR [rbx],rax
    0x2532747: pop    rbx
    0x2532748: ret
    */
    throw "TODO: reconstruct 0x2532730";
}
// XP2 pending 0x2387250
const char * GameEffects::Requirements::PlayerLeaderTypeMatches::GetTypeName() {
    /* XP2 assembly
    0x2387250: lea    rax,[rip+0xb158cd]        # 2e9cb24 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x73f4>
    0x2387257: ret
    */
    throw "TODO: reconstruct 0x2387250";
}
// XP2 pending 0x2387260
void GameEffects::Requirements::PlayerLeaderTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2387260: push   rbx
    0x2387261: mov    rbx,rdi
    0x2387264: lea    rsi,[rip+0xb15866]        # 2e9cad1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x73a1>
    0x238726b: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x2387270: lea    rsi,[rip+0xb158d4]        # 2e9cb4b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x741b>
    0x2387277: mov    rdi,rax
    0x238727a: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x238727f: mov    rdi,rax
    0x2387282: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x2387287: mov    rdi,rbx
    0x238728a: pop    rbx
    0x238728b: jmp    1efed40 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IPlayerInterface>()@plt>
    */
    throw "TODO: reconstruct 0x2387260";
}
// XP2 pending 0x2387290
bool GameEffects::Requirements::PlayerLeaderTypeMatches::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x2387290: push   rbp
    0x2387291: push   r15
    0x2387293: push   r14
    0x2387295: push   rbx
    0x2387296: sub    rsp,0x48
    0x238729a: mov    r14,rdi
    0x238729d: lea    rdi,[rsp+0x28]
    0x23872a2: call   1e2fde0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::RequirementParameters const&)@plt>
    0x23872a7: lea    rsi,[rip+0xb15823]        # 2e9cad1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x73a1>
    0x23872ae: lea    rdi,[rsp+0x18]
    0x23872b3: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23872b8: mov    rdx,QWORD PTR [rsp+0x18]
    0x23872bd: mov    rcx,QWORD PTR [rsp+0x20]
    0x23872c2: lea    r8,[rip+0xa75a89]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x23872c9: mov    rdi,rsp
    0x23872cc: lea    rsi,[rsp+0x28]
    0x23872d1: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x23872d6: mov    al,BYTE PTR [rsp]
    0x23872d9: test   al,0x1
    0x23872db: je     23872e4
    0x23872dd: mov    rax,QWORD PTR [rsp+0x8]
    0x23872e2: jmp    23872e9
    0x23872e4: shr    al,1
    0x23872e6: movzx  eax,al
    0x23872e9: mov    r15d,0x3
    0x23872ef: test   rax,rax
    0x23872f2: je     2387388
    0x23872f8: mov    rdi,r14
    0x23872fb: call   1effa70 <GameEffects::Requirements::ConstRequirement::GetSubject() const@plt>
    0x2387300: mov    rdi,QWORD PTR [rax]
    0x2387303: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x2387308: mov    rbp,rax
    0x238730b: test   rbp,rbp
    0x238730e: je     2387388
    0x2387310: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x2387315: mov    rbx,rax
    0x2387318: mov    rax,QWORD PTR [rbp+0x0]
    0x238731c: mov    rdi,rbp
    0x238731f: call   QWORD PTR [rax+0x10]
    0x2387322: mov    rdi,rbx
    0x2387325: mov    esi,eax
    0x2387327: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x238732c: xor    esi,esi
    0x238732e: mov    rdi,rax
    0x2387331: call   1fb94b8 <GameCore::Configuration::Player::Instance::GetLeaderTypeName(bool) const@plt>
    0x2387336: mov    rbx,rax
    0x2387339: test   rbx,rbx
    0x238733c: je     2387388
    0x238733e: mov    rdi,rbx
    0x2387341: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2387346: mov    cl,BYTE PTR [rsp]
    0x2387349: test   cl,0x1
    0x238734c: je     238735a
    0x238734e: mov    rcx,QWORD PTR [rsp+0x8]
    0x2387353: cmp    rax,rcx
    0x2387356: je     2387364
    0x2387358: jmp    2387388
    0x238735a: shr    cl,1
    0x238735c: movzx  ecx,cl
    0x238735f: cmp    rax,rcx
    0x2387362: jne    2387388
    0x2387364: mov    rdi,rsp
    0x2387367: xor    esi,esi
    0x2387369: mov    rdx,0xffffffffffffffff
    0x2387370: mov    rcx,rbx
    0x2387373: mov    r8,rax
    0x2387376: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x238737b: cmp    eax,0x1
    0x238737e: mov    r15d,0x3
    0x2387384: sbb    r15d,0x0
    0x2387388: mov    rdi,r14
    0x238738b: mov    esi,r15d
    0x238738e: call   1e0c670 <GameEffects::Requirements::ConstRequirement::SetState(GameEffects::RequirementState)@plt>
    0x2387393: mov    rdi,rsp
    0x2387396: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x238739b: lea    rdi,[rsp+0x28]
    0x23873a0: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23873a5: mov    al,0x1
    0x23873a7: add    rsp,0x48
    0x23873ab: pop    rbx
    0x23873ac: pop    r14
    0x23873ae: pop    r15
    0x23873b0: pop    rbp
    0x23873b1: ret
    0x23873b2: mov    rdi,rax
    0x23873b5: call   1fcd1f0 <__clang_call_terminate>
    0x23873ba: jmp    23873be
    0x23873bc: jmp    23873be
    0x23873be: mov    rbx,rax
    0x23873c1: mov    rdi,rsp
    0x23873c4: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23873c9: jmp    23873ce
    0x23873cb: mov    rbx,rax
    0x23873ce: lea    rdi,[rsp+0x28]
    0x23873d3: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23873d8: mov    rdi,rbx
    0x23873db: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2387290";
}
#endif // XP2 scaffold
