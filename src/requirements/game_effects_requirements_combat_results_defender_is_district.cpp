
#if 0 // XP2 scaffold
// GameEffects::Requirements::CombatResultsDefenderIsDistrict
// XP2 pending 0x2435060
GameEffects::Requirements::CombatResultsDefenderIsDistrict::~CombatResultsDefenderIsDistrict() {
    /* XP2 assembly
    0x2435060: push   rbx
    0x2435061: mov    rbx,rdi
    0x2435064: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2435069: mov    rdi,rbx
    0x243506c: pop    rbx
    0x243506d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435060";
}
// XP2 pending 0x25078e0
GameEffects::Requirements::CombatResultsDefenderIsDistrict::CombatResultsDefenderIsDistrict() {
    /* XP2 assembly
    0x25078e0: push   rbx
    0x25078e1: mov    rbx,rdi
    0x25078e4: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x25078e9: mov    rax,QWORD PTR [rip+0x1618108]        # 3b1f9f8 <vtable for GameEffects::Requirements::CombatResultsDefenderIsDistrict+0xd43e0>
    0x25078f0: add    rax,0x10
    0x25078f4: mov    QWORD PTR [rbx],rax
    0x25078f7: pop    rbx
    0x25078f8: ret
    */
    throw "TODO: reconstruct 0x25078e0";
}
// XP2 pending 0x2377fd0
const char * GameEffects::Requirements::CombatResultsDefenderIsDistrict::GetTypeName() {
    /* XP2 assembly
    0x2377fd0: lea    rax,[rip+0xb23dd9]        # 2e9bdb0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6680>
    0x2377fd7: ret
    */
    throw "TODO: reconstruct 0x2377fd0";
}
// XP2 pending 0x2377fe0
void GameEffects::Requirements::CombatResultsDefenderIsDistrict::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2377fe0: ret
    */
    throw "TODO: reconstruct 0x2377fe0";
}
// XP2 pending 0x2377ff0
bool GameEffects::Requirements::CombatResultsDefenderIsDistrict::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x2377ff0: push   rbx
    0x2377ff1: sub    rsp,0x20
    0x2377ff5: mov    rbx,rdi
    0x2377ff8: mov    rdi,rsp
    0x2377ffb: call   1e2fde0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::RequirementParameters const&)@plt>
    0x2378000: mov    rdi,rbx
    0x2378003: call   1effa70 <GameEffects::Requirements::ConstRequirement::GetSubject() const@plt>
    0x2378008: mov    rdi,QWORD PTR [rax]
    0x237800b: call   1f5b6a0 <GameEffects::ICombatResultsInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::ICombatResultsInterface>()@plt>
    0x2378010: test   rax,rax
    0x2378013: je     2378038
    0x2378015: mov    rcx,QWORD PTR [rax]
    0x2378018: mov    rdi,rax
    0x237801b: call   QWORD PTR [rcx]
    0x237801d: mov    esi,0x1
    0x2378022: mov    rdi,rax
    0x2378025: call   1f36f10 <GameCore::Combat::Results::GetDistrict(GameCore::Combat::CombatMemberTypes) const@plt>
    0x237802a: xor    esi,esi
    0x237802c: test   rax,rax
    0x237802f: sete   sil
    0x2378033: or     esi,0x2
    0x2378036: jmp    237803d
    0x2378038: mov    esi,0x3
    0x237803d: mov    rdi,rbx
    0x2378040: call   1e0c670 <GameEffects::Requirements::ConstRequirement::SetState(GameEffects::RequirementState)@plt>
    0x2378045: mov    rdi,rsp
    0x2378048: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x237804d: mov    al,0x1
    0x237804f: add    rsp,0x20
    0x2378053: pop    rbx
    0x2378054: ret
    0x2378055: jmp    2378059
    0x2378057: jmp    2378059
    0x2378059: mov    rbx,rax
    0x237805c: mov    rdi,rsp
    0x237805f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2378064: mov    rdi,rbx
    0x2378067: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2377ff0";
}
#endif // XP2 scaffold
