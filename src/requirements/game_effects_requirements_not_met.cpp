
#if 0 // XP2 scaffold
// GameEffects::Requirements::NotMet
// XP2 pending 0x2430c00
GameEffects::Requirements::NotMet::~NotMet() {
    /* XP2 assembly
    0x2430c00: push   rbx
    0x2430c01: mov    rbx,rdi
    0x2430c04: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2430c09: mov    rdi,rbx
    0x2430c0c: pop    rbx
    0x2430c0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2430c00";
}
// XP2 pending 0x24554a0
GameEffects::Requirements::NotMet::NotMet() {
    /* XP2 assembly
    0x24554a0: push   rbx
    0x24554a1: mov    rbx,rdi
    0x24554a4: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x24554a9: mov    rax,QWORD PTR [rip+0x16c4380]        # 3b19830 <vtable for GameEffects::Requirements::NotMet+0xe0688>
    0x24554b0: add    rax,0x10
    0x24554b4: mov    QWORD PTR [rbx],rax
    0x24554b7: pop    rbx
    0x24554b8: ret
    */
    throw "TODO: reconstruct 0x24554a0";
}
// XP2 pending 0x233aaa0
const char * GameEffects::Requirements::NotMet::GetTypeName() {
    /* XP2 assembly
    0x233aaa0: lea    rax,[rip+0xad93f8]        # 2e13e9f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x23ef>
    0x233aaa7: ret
    */
    throw "TODO: reconstruct 0x233aaa0";
}
// XP2 pending 0x233aab0
void GameEffects::Requirements::NotMet::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x233aab0: push   rbx
    0x233aab1: mov    rbx,rdi
    0x233aab4: lea    rsi,[rip+0xb5baea]        # 2e965a5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe75>
    0x233aabb: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x233aac0: lea    rsi,[rip+0xb5bae6]        # 2e965ad <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe7d>
    0x233aac7: mov    rdi,rbx
    0x233aaca: pop    rbx
    0x233aacb: jmp    1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    */
    throw "TODO: reconstruct 0x233aab0";
}
// XP2 pending 0x233aad0
bool GameEffects::Requirements::NotMet::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x233aad0: push   rax
    0x233aad1: mov    esi,0x1
    0x233aad6: call   1e0c670 <GameEffects::Requirements::ConstRequirement::SetState(GameEffects::RequirementState)@plt>
    0x233aadb: mov    al,0x1
    0x233aadd: pop    rcx
    0x233aade: ret
    */
    throw "TODO: reconstruct 0x233aad0";
}
#endif // XP2 scaffold
