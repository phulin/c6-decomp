
#if 0 // XP2 scaffold
// GameEffects::Requirements::UnitDeathKilledByUnit
// XP2 pending 0x24355f0
GameEffects::Requirements::UnitDeathKilledByUnit::~UnitDeathKilledByUnit() {
    /* XP2 assembly
    0x24355f0: push   rbx
    0x24355f1: mov    rbx,rdi
    0x24355f4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x24355f9: mov    rdi,rbx
    0x24355fc: pop    rbx
    0x24355fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24355f0";
}
// XP2 pending 0x2556c80
GameEffects::Requirements::UnitDeathKilledByUnit::UnitDeathKilledByUnit() {
    /* XP2 assembly
    0x2556c80: push   rbx
    0x2556c81: mov    rbx,rdi
    0x2556c84: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x2556c89: mov    rax,QWORD PTR [rip+0x15bc5a8]        # 3b13238 <vtable for GameEffects::Requirements::UnitDeathKilledByUnit+0xc45e0>
    0x2556c90: add    rax,0x10
    0x2556c94: mov    QWORD PTR [rbx],rax
    0x2556c97: pop    rbx
    0x2556c98: ret
    */
    throw "TODO: reconstruct 0x2556c80";
}
// XP2 pending 0x23963a0
const char * GameEffects::Requirements::UnitDeathKilledByUnit::GetTypeName() {
    /* XP2 assembly
    0x23963a0: lea    rax,[rip+0xb07294]        # 2e9d63b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7f0b>
    0x23963a7: ret
    */
    throw "TODO: reconstruct 0x23963a0";
}
// XP2 pending 0x23963b0
void GameEffects::Requirements::UnitDeathKilledByUnit::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23963b0: ret
    */
    throw "TODO: reconstruct 0x23963b0";
}
// XP2 pending 0x23963c0
bool GameEffects::Requirements::UnitDeathKilledByUnit::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x23963c0: push   rbp
    0x23963c1: push   rbx
    0x23963c2: sub    rsp,0x28
    0x23963c6: mov    rbx,rdi
    0x23963c9: lea    rdi,[rsp+0x8]
    0x23963ce: call   1e2fde0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::RequirementParameters const&)@plt>
    0x23963d3: mov    rdi,rbx
    0x23963d6: call   1effa70 <GameEffects::Requirements::ConstRequirement::GetSubject() const@plt>
    0x23963db: mov    rdi,QWORD PTR [rax]
    0x23963de: call   1e01390 <GameEffects::IUnitDeathInterface* GameEffects::IModifierObject::TryQueryInterface<GameEffects::IUnitDeathInterface>()@plt>
    0x23963e3: test   rax,rax
    0x23963e6: je     239640a
    0x23963e8: mov    rcx,QWORD PTR [rax]
    0x23963eb: mov    rdi,rax
    0x23963ee: call   QWORD PTR [rcx+0x10]
    0x23963f1: xor    esi,esi
    0x23963f3: cmp    eax,0xffffffff
    0x23963f6: sete   sil
    0x23963fa: or     esi,0x2
    0x23963fd: mov    bpl,0x1
    0x2396400: mov    rdi,rbx
    0x2396403: call   1e0c670 <GameEffects::Requirements::ConstRequirement::SetState(GameEffects::RequirementState)@plt>
    0x2396408: jmp    239640c
    0x239640a: xor    ebp,ebp
    0x239640c: lea    rdi,[rsp+0x8]
    0x2396411: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2396416: mov    eax,ebp
    0x2396418: add    rsp,0x28
    0x239641c: pop    rbx
    0x239641d: pop    rbp
    0x239641e: ret
    0x239641f: mov    rbx,rax
    0x2396422: lea    rdi,[rsp+0x8]
    0x2396427: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x239642c: mov    rdi,rbx
    0x239642f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23963c0";
}
#endif // XP2 scaffold
