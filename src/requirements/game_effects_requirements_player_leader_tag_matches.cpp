
#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerLeaderTagMatches
// XP2 pending 0x2435300
GameEffects::Requirements::PlayerLeaderTagMatches::~PlayerLeaderTagMatches() {
    /* XP2 assembly
    0x2435300: push   rbx
    0x2435301: mov    rbx,rdi
    0x2435304: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2435309: mov    rdi,rbx
    0x243530c: pop    rbx
    0x243530d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435300";
}
// XP2 pending 0x2531f40
GameEffects::Requirements::PlayerLeaderTagMatches::PlayerLeaderTagMatches() {
    /* XP2 assembly
    0x2531f40: push   rbx
    0x2531f41: mov    rbx,rdi
    0x2531f44: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x2531f49: mov    rax,QWORD PTR [rip+0x15de960]        # 3b108b0 <vtable for GameEffects::Requirements::PlayerLeaderTagMatches+0xc3798>
    0x2531f50: add    rax,0x10
    0x2531f54: mov    QWORD PTR [rbx],rax
    0x2531f57: pop    rbx
    0x2531f58: ret
    */
    throw "TODO: reconstruct 0x2531f40";
}
// XP2 pending 0x23870d0
const char * GameEffects::Requirements::PlayerLeaderTagMatches::GetTypeName() {
    /* XP2 assembly
    0x23870d0: lea    rax,[rip+0xb15a27]        # 2e9cafe <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x73ce>
    0x23870d7: ret
    */
    throw "TODO: reconstruct 0x23870d0";
}
// XP2 pending 0x23870e0
void GameEffects::Requirements::PlayerLeaderTagMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23870e0: push   rbx
    0x23870e1: mov    rbx,rdi
    0x23870e4: lea    rsi,[rip+0xc020a6]        # 2f89191 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x171>
    0x23870eb: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23870f0: lea    rsi,[rip+0xbf8966]        # 2f7fa5d <typeinfo name for GameCore::Lua::IGameEffects+0x37d>
    0x23870f7: mov    rdi,rax
    0x23870fa: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23870ff: mov    rdi,rax
    0x2387102: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x2387107: mov    rdi,rbx
    0x238710a: pop    rbx
    0x238710b: jmp    1efed40 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IPlayerInterface>()@plt>
    */
    throw "TODO: reconstruct 0x23870e0";
}
// XP2 pending 0x2387110
bool GameEffects::Requirements::PlayerLeaderTagMatches::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x2387110: push   rbp
    0x2387111: push   r15
    0x2387113: push   r14
    0x2387115: push   rbx
    0x2387116: sub    rsp,0x48
    0x238711a: mov    r14,rdi
    0x238711d: lea    rdi,[rsp+0x28]
    0x2387122: call   1e2fde0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::RequirementParameters const&)@plt>
    0x2387127: lea    rsi,[rip+0xc02063]        # 2f89191 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x171>
    0x238712e: lea    rdi,[rsp+0x18]
    0x2387133: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2387138: mov    rdx,QWORD PTR [rsp+0x18]
    0x238713d: mov    rcx,QWORD PTR [rsp+0x20]
    0x2387142: lea    r8,[rip+0xa75c09]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2387149: mov    rdi,rsp
    0x238714c: lea    rsi,[rsp+0x28]
    0x2387151: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x2387156: mov    al,BYTE PTR [rsp]
    0x2387159: test   al,0x1
    0x238715b: je     2387164
    0x238715d: mov    rax,QWORD PTR [rsp+0x8]
    0x2387162: jmp    2387169
    0x2387164: shr    al,1
    0x2387166: movzx  eax,al
    0x2387169: mov    ebp,0x3
    0x238716e: test   rax,rax
    0x2387171: je     23871ee
    0x2387173: mov    rdi,r14
    0x2387176: call   1effa70 <GameEffects::Requirements::ConstRequirement::GetSubject() const@plt>
    0x238717b: mov    rdi,QWORD PTR [rax]
    0x238717e: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x2387183: mov    rbx,rax
    0x2387186: test   rbx,rbx
    0x2387189: je     23871ee
    0x238718b: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x2387190: mov    r15,rax
    0x2387193: mov    rax,QWORD PTR [rbx]
    0x2387196: mov    rdi,rbx
    0x2387199: call   QWORD PTR [rax+0x10]
    0x238719c: mov    rdi,r15
    0x238719f: mov    esi,eax
    0x23871a1: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x23871a6: mov    rdi,rax
    0x23871a9: call   1fb8a60 <GameCore::Configuration::Player::Instance::GetLeaderTypeID() const@plt>
    0x23871ae: mov    ebx,eax
    0x23871b0: call   1f50f90 <GameCore::Definitions::GetLeaderDefinitions()@plt>
    0x23871b5: mov    rdi,rax
    0x23871b8: mov    esi,ebx
    0x23871ba: call   1e3bdf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::Find(unsigned int) const@plt>
    0x23871bf: mov    rbx,rax
    0x23871c2: test   rbx,rbx
    0x23871c5: je     23871ee
    0x23871c7: call   1e4b5b0 <GameCore::Context::Globals::GetTags()@plt>
    0x23871cc: mov    rbp,rax
    0x23871cf: mov    rdi,rbx
    0x23871d2: call   1ee2bf0 <GameCore::Definition::Leader::GetLeaderTypeHash() const@plt>
    0x23871d7: mov    rdx,rsp
    0x23871da: mov    rdi,rbp
    0x23871dd: mov    esi,eax
    0x23871df: call   1f00520 <GameCore::Tag::Repository::HasTag(unsigned int, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x23871e4: movzx  eax,al
    0x23871e7: mov    ebp,0x3
    0x23871ec: sub    ebp,eax
    0x23871ee: mov    rdi,r14
    0x23871f1: mov    esi,ebp
    0x23871f3: call   1e0c670 <GameEffects::Requirements::ConstRequirement::SetState(GameEffects::RequirementState)@plt>
    0x23871f8: mov    rdi,rsp
    0x23871fb: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2387200: lea    rdi,[rsp+0x28]
    0x2387205: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x238720a: mov    al,0x1
    0x238720c: add    rsp,0x48
    0x2387210: pop    rbx
    0x2387211: pop    r14
    0x2387213: pop    r15
    0x2387215: pop    rbp
    0x2387216: ret
    0x2387217: jmp    238721f
    0x2387219: jmp    238721f
    0x238721b: jmp    238721f
    0x238721d: jmp    238721f
    0x238721f: mov    rbx,rax
    0x2387222: mov    rdi,rsp
    0x2387225: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x238722a: jmp    238722f
    0x238722c: mov    rbx,rax
    0x238722f: lea    rdi,[rsp+0x28]
    0x2387234: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2387239: mov    rdi,rbx
    0x238723c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2387110";
}
#endif // XP2 scaffold
