
#if 0 // XP2 scaffold
// GameEffects::Requirements::Met
// XP2 pending 0x2430bc0
GameEffects::Requirements::Met::~Met() {
    /* XP2 assembly
    0x2430bc0: push   rbx
    0x2430bc1: mov    rbx,rdi
    0x2430bc4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2430bc9: mov    rdi,rbx
    0x2430bcc: pop    rbx
    0x2430bcd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2430bc0";
}
// XP2 pending 0x24544c0
GameEffects::Requirements::Met::Met() {
    /* XP2 assembly
    0x24544c0: push   rbx
    0x24544c1: mov    rbx,rdi
    0x24544c4: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x24544c9: mov    rax,QWORD PTR [rip+0x16c0648]        # 3b14b18 <vtable for GameEffects::Requirements::Met+0xdbb30>
    0x24544d0: add    rax,0x10
    0x24544d4: mov    QWORD PTR [rbx],rax
    0x24544d7: pop    rbx
    0x24544d8: ret
    */
    throw "TODO: reconstruct 0x24544c0";
}
// XP2 pending 0x233aa20
const char * GameEffects::Requirements::Met::GetTypeName() {
    /* XP2 assembly
    0x233aa20: lea    rax,[rip+0xad9468]        # 2e13e8f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x23df>
    0x233aa27: ret
    */
    throw "TODO: reconstruct 0x233aa20";
}
// XP2 pending 0x233aa30
void GameEffects::Requirements::Met::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x233aa30: push   rbx
    0x233aa31: mov    rbx,rdi
    0x233aa34: lea    rsi,[rip+0xb5bb0c]        # 2e96547 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe17>
    0x233aa3b: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x233aa40: lea    rsi,[rip+0xb5baa6]        # 2e964ed <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdbd>
    0x233aa47: mov    rdi,rbx
    0x233aa4a: pop    rbx
    0x233aa4b: jmp    1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    */
    throw "TODO: reconstruct 0x233aa30";
}
// XP2 pending 0x233aa50
bool GameEffects::Requirements::Met::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x233aa50: push   rax
    0x233aa51: xor    esi,esi
    0x233aa53: call   1e0c670 <GameEffects::Requirements::ConstRequirement::SetState(GameEffects::RequirementState)@plt>
    0x233aa58: mov    al,0x1
    0x233aa5a: pop    rcx
    0x233aa5b: ret
    */
    throw "TODO: reconstruct 0x233aa50";
}
#endif // XP2 scaffold
