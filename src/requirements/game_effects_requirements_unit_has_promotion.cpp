
#if 0 // XP2 scaffold
// GameEffects::Requirements::UnitHasPromotion
// XP2 pending 0x2435690
GameEffects::Requirements::UnitHasPromotion::~UnitHasPromotion() {
    /* XP2 assembly
    0x2435690: push   rbx
    0x2435691: mov    rbx,rdi
    0x2435694: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2435699: mov    rdi,rbx
    0x243569c: pop    rbx
    0x243569d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435690";
}
// XP2 pending 0x255a630
GameEffects::Requirements::UnitHasPromotion::UnitHasPromotion() {
    /* XP2 assembly
    0x255a630: push   rbx
    0x255a631: mov    rbx,rdi
    0x255a634: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x255a639: mov    rax,QWORD PTR [rip+0x15c5a40]        # 3b20080 <vtable for GameEffects::Requirements::UnitHasPromotion+0xd0f88>
    0x255a640: add    rax,0x10
    0x255a644: mov    QWORD PTR [rbx],rax
    0x255a647: pop    rbx
    0x255a648: ret
    */
    throw "TODO: reconstruct 0x255a630";
}
// XP2 pending 0x2396fb0
const char * GameEffects::Requirements::UnitHasPromotion::GetTypeName() {
    /* XP2 assembly
    0x2396fb0: lea    rax,[rip+0xb0679b]        # 2e9d752 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8022>
    0x2396fb7: ret
    */
    throw "TODO: reconstruct 0x2396fb0";
}
// XP2 pending 0x2396fc0
void GameEffects::Requirements::UnitHasPromotion::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2396fc0: ret
    */
    throw "TODO: reconstruct 0x2396fc0";
}
// XP2 pending 0x2396fd0
bool GameEffects::Requirements::UnitHasPromotion::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x2396fd0: push   rbp
    0x2396fd1: push   r14
    0x2396fd3: push   rbx
    0x2396fd4: sub    rsp,0x30
    0x2396fd8: mov    rbx,rdi
    0x2396fdb: lea    rdi,[rsp+0x10]
    0x2396fe0: call   1e2fde0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::RequirementParameters const&)@plt>
    0x2396fe5: lea    rsi,[rip+0xa717aa]        # 2e08796 <typeinfo name for GameCore::AI::StateVector+0x8e6>
    0x2396fec: mov    rdi,rsp
    0x2396fef: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2396ff4: call   1e0f950 <GameCore::Definitions::GetUnitPromotionDefinitions()@plt>
    0x2396ff9: mov    rsi,QWORD PTR [rsp]
    0x2396ffd: mov    rdx,QWORD PTR [rsp+0x8]
    0x2397002: lea    rdi,[rsp+0x10]
    0x2397007: mov    r8d,0xffffffff
    0x239700d: mov    rcx,rax
    0x2397010: call   1e44050 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion> const&, unsigned int) const@plt>
    0x2397015: mov    r14d,eax
    0x2397018: mov    rdi,rbx
    0x239701b: call   1effa70 <GameEffects::Requirements::ConstRequirement::GetSubject() const@plt>
    0x2397020: mov    rdi,QWORD PTR [rax]
    0x2397023: call   1e5e290 <GameEffects::IUnitInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IUnitInterface>()@plt>
    0x2397028: mov    ebp,0x3
    0x239702d: test   rax,rax
    0x2397030: je     239705d
    0x2397032: mov    rcx,QWORD PTR [rax]
    0x2397035: mov    rdi,rax
    0x2397038: call   QWORD PTR [rcx+0x8]
    0x239703b: test   rax,rax
    0x239703e: je     239705d
    0x2397040: mov    rdi,rax
    0x2397043: call   1f52b00 <GameCore::Unit::Instance::GetExperience() const@plt>
    0x2397048: mov    rdi,rax
    0x239704b: mov    esi,r14d
    0x239704e: call   1fb8f18 <GameCore::Unit::Experience::HasPromotion(GameCore::UnitPromotionTypes) const@plt>
    0x2397053: movzx  eax,al
    0x2397056: mov    ebp,0x3
    0x239705b: sub    ebp,eax
    0x239705d: mov    rdi,rbx
    0x2397060: mov    esi,ebp
    0x2397062: call   1e0c670 <GameEffects::Requirements::ConstRequirement::SetState(GameEffects::RequirementState)@plt>
    0x2397067: lea    rdi,[rsp+0x10]
    0x239706c: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2397071: mov    al,0x1
    0x2397073: add    rsp,0x30
    0x2397077: pop    rbx
    0x2397078: pop    r14
    0x239707a: pop    rbp
    0x239707b: ret
    0x239707c: jmp    2397080
    0x239707e: jmp    2397080
    0x2397080: mov    rbx,rax
    0x2397083: lea    rdi,[rsp+0x10]
    0x2397088: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x239708d: mov    rdi,rbx
    0x2397090: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2396fd0";
}
#endif // XP2 scaffold
