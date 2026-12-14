
#if 0 // XP2 scaffold
// GameEffects::Requirements::CombatResultsAttackingUnitHasTag
// XP2 pending 0x2435040
GameEffects::Requirements::CombatResultsAttackingUnitHasTag::~CombatResultsAttackingUnitHasTag() {
    /* XP2 assembly
    0x2435040: push   rbx
    0x2435041: mov    rbx,rdi
    0x2435044: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2435049: mov    rdi,rbx
    0x243504c: pop    rbx
    0x243504d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435040";
}
// XP2 pending 0x2507100
GameEffects::Requirements::CombatResultsAttackingUnitHasTag::CombatResultsAttackingUnitHasTag() {
    /* XP2 assembly
    0x2507100: push   rbx
    0x2507101: mov    rbx,rdi
    0x2507104: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x2507109: mov    rax,QWORD PTR [rip+0x1607fc0]        # 3b0f0d0 <vtable for GameEffects::Requirements::CombatResultsAttackingUnitHasTag+0xc3b98>
    0x2507110: add    rax,0x10
    0x2507114: mov    QWORD PTR [rbx],rax
    0x2507117: pop    rbx
    0x2507118: ret
    */
    throw "TODO: reconstruct 0x2507100";
}
// XP2 pending 0x2377eb0
const char * GameEffects::Requirements::CombatResultsAttackingUnitHasTag::GetTypeName() {
    /* XP2 assembly
    0x2377eb0: lea    rax,[rip+0xb23ec7]        # 2e9bd7e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x664e>
    0x2377eb7: ret
    */
    throw "TODO: reconstruct 0x2377eb0";
}
// XP2 pending 0x2377ec0
void GameEffects::Requirements::CombatResultsAttackingUnitHasTag::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2377ec0: ret
    */
    throw "TODO: reconstruct 0x2377ec0";
}
// XP2 pending 0x2377ed0
bool GameEffects::Requirements::CombatResultsAttackingUnitHasTag::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x2377ed0: push   rbp
    0x2377ed1: push   rbx
    0x2377ed2: sub    rsp,0x48
    0x2377ed6: mov    rbx,rdi
    0x2377ed9: lea    rdi,[rsp+0x28]
    0x2377ede: call   1e2fde0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::RequirementParameters const&)@plt>
    0x2377ee3: lea    rsi,[rip+0xc112a7]        # 2f89191 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x171>
    0x2377eea: lea    rdi,[rsp+0x18]
    0x2377eef: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2377ef4: mov    rdx,QWORD PTR [rsp+0x18]
    0x2377ef9: mov    rcx,QWORD PTR [rsp+0x20]
    0x2377efe: lea    r8,[rip+0xa84e4d]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2377f05: mov    rdi,rsp
    0x2377f08: lea    rsi,[rsp+0x28]
    0x2377f0d: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x2377f12: mov    rdi,rbx
    0x2377f15: call   1effa70 <GameEffects::Requirements::ConstRequirement::GetSubject() const@plt>
    0x2377f1a: mov    rdi,QWORD PTR [rax]
    0x2377f1d: call   1f5b6a0 <GameEffects::ICombatResultsInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::ICombatResultsInterface>()@plt>
    0x2377f22: mov    ebp,0x3
    0x2377f27: test   rax,rax
    0x2377f2a: je     2377f7f
    0x2377f2c: mov    rcx,QWORD PTR [rax]
    0x2377f2f: mov    rdi,rax
    0x2377f32: call   QWORD PTR [rcx]
    0x2377f34: xor    esi,esi
    0x2377f36: mov    rdi,rax
    0x2377f39: call   1e6d1a0 <GameCore::Combat::Results::GetUnit(GameCore::Combat::CombatMemberTypes) const@plt>
    0x2377f3e: test   rax,rax
    0x2377f41: je     2377f7f
    0x2377f43: mov    rdi,rax
    0x2377f46: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2377f4b: mov    edi,eax
    0x2377f4d: call   1eef570 <GameCore::Types::GetHash(GameCore::UnitTypes)@plt>
    0x2377f52: mov    ebp,eax
    0x2377f54: call   1e4b5b0 <GameCore::Context::Globals::GetTags()@plt>
    0x2377f59: test   BYTE PTR [rsp],0x1
    0x2377f5d: je     2377f66
    0x2377f5f: mov    rdx,QWORD PTR [rsp+0x10]
    0x2377f64: jmp    2377f6b
    0x2377f66: lea    rdx,[rsp+0x1]
    0x2377f6b: mov    rdi,rax
    0x2377f6e: mov    esi,ebp
    0x2377f70: call   1f3be20 <GameCore::Tag::Repository::HasTag(unsigned int, char const*) const@plt>
    0x2377f75: movzx  eax,al
    0x2377f78: mov    ebp,0x3
    0x2377f7d: sub    ebp,eax
    0x2377f7f: mov    rdi,rbx
    0x2377f82: mov    esi,ebp
    0x2377f84: call   1e0c670 <GameEffects::Requirements::ConstRequirement::SetState(GameEffects::RequirementState)@plt>
    0x2377f89: mov    rdi,rsp
    0x2377f8c: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2377f91: lea    rdi,[rsp+0x28]
    0x2377f96: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2377f9b: mov    al,0x1
    0x2377f9d: add    rsp,0x48
    0x2377fa1: pop    rbx
    0x2377fa2: pop    rbp
    0x2377fa3: ret
    0x2377fa4: jmp    2377faa
    0x2377fa6: jmp    2377faa
    0x2377fa8: jmp    2377faa
    0x2377faa: mov    rbx,rax
    0x2377fad: mov    rdi,rsp
    0x2377fb0: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2377fb5: jmp    2377fba
    0x2377fb7: mov    rbx,rax
    0x2377fba: lea    rdi,[rsp+0x28]
    0x2377fbf: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2377fc4: mov    rdi,rbx
    0x2377fc7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2377ed0";
}
#endif // XP2 scaffold
