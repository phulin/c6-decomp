
#if 0 // XP2 scaffold
// GameEffects::Requirements::UnitDeathSpecificUnitType
// XP2 pending 0x2435610
GameEffects::Requirements::UnitDeathSpecificUnitType::~UnitDeathSpecificUnitType() {
    /* XP2 assembly
    0x2435610: push   rbx
    0x2435611: mov    rbx,rdi
    0x2435614: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2435619: mov    rdi,rbx
    0x243561c: pop    rbx
    0x243561d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435610";
}
// XP2 pending 0x2557460
GameEffects::Requirements::UnitDeathSpecificUnitType::UnitDeathSpecificUnitType() {
    /* XP2 assembly
    0x2557460: push   rbx
    0x2557461: mov    rbx,rdi
    0x2557464: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x2557469: mov    rax,QWORD PTR [rip+0x15b76f0]        # 3b0eb60 <vtable for GameEffects::Requirements::UnitDeathSpecificUnitType+0xbfe28>
    0x2557470: add    rax,0x10
    0x2557474: mov    QWORD PTR [rbx],rax
    0x2557477: pop    rbx
    0x2557478: ret
    */
    throw "TODO: reconstruct 0x2557460";
}
// XP2 pending 0x2396440
const char * GameEffects::Requirements::UnitDeathSpecificUnitType::GetTypeName() {
    /* XP2 assembly
    0x2396440: lea    rax,[rip+0xb07219]        # 2e9d660 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7f30>
    0x2396447: ret
    */
    throw "TODO: reconstruct 0x2396440";
}
// XP2 pending 0x2396450
void GameEffects::Requirements::UnitDeathSpecificUnitType::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2396450: ret
    */
    throw "TODO: reconstruct 0x2396450";
}
// XP2 pending 0x2396460
bool GameEffects::Requirements::UnitDeathSpecificUnitType::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x2396460: push   rbp
    0x2396461: push   r14
    0x2396463: push   rbx
    0x2396464: sub    rsp,0x30
    0x2396468: mov    r14,rdi
    0x239646b: lea    rdi,[rsp+0x10]
    0x2396470: call   1e2fde0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::RequirementParameters const&)@plt>
    0x2396475: lea    rsi,[rip+0xb735fe]        # 2f09a7a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x21a>
    0x239647c: mov    rdi,rsp
    0x239647f: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2396484: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2396489: mov    rsi,QWORD PTR [rsp]
    0x239648d: mov    rdx,QWORD PTR [rsp+0x8]
    0x2396492: lea    rdi,[rsp+0x10]
    0x2396497: mov    r8d,0xffffffff
    0x239649d: mov    rcx,rax
    0x23964a0: call   1eb2a90 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&, unsigned int) const@plt>
    0x23964a5: mov    ebp,eax
    0x23964a7: mov    rdi,r14
    0x23964aa: call   1effa70 <GameEffects::Requirements::ConstRequirement::GetSubject() const@plt>
    0x23964af: mov    rdi,QWORD PTR [rax]
    0x23964b2: call   1e01390 <GameEffects::IUnitDeathInterface* GameEffects::IModifierObject::TryQueryInterface<GameEffects::IUnitDeathInterface>()@plt>
    0x23964b7: mov    rbx,rax
    0x23964ba: mov    esi,0x3
    0x23964bf: cmp    ebp,0xffffffff
    0x23964c2: je     23964df
    0x23964c4: test   rbx,rbx
    0x23964c7: je     23964df
    0x23964c9: mov    rax,QWORD PTR [rbx]
    0x23964cc: mov    rdi,rbx
    0x23964cf: call   QWORD PTR [rax]
    0x23964d1: xor    ecx,ecx
    0x23964d3: cmp    eax,ebp
    0x23964d5: sete   cl
    0x23964d8: mov    esi,0x3
    0x23964dd: sub    esi,ecx
    0x23964df: test   rbx,rbx
    0x23964e2: je     23964f0
    0x23964e4: mov    bl,0x1
    0x23964e6: mov    rdi,r14
    0x23964e9: call   1e0c670 <GameEffects::Requirements::ConstRequirement::SetState(GameEffects::RequirementState)@plt>
    0x23964ee: jmp    23964f2
    0x23964f0: xor    ebx,ebx
    0x23964f2: lea    rdi,[rsp+0x10]
    0x23964f7: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23964fc: mov    eax,ebx
    0x23964fe: add    rsp,0x30
    0x2396502: pop    rbx
    0x2396503: pop    r14
    0x2396505: pop    rbp
    0x2396506: ret
    0x2396507: jmp    2396509
    0x2396509: mov    rbx,rax
    0x239650c: lea    rdi,[rsp+0x10]
    0x2396511: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2396516: mov    rdi,rbx
    0x2396519: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2396460";
}
#endif // XP2 scaffold
