
#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDisablePatronage
// XP2 pending 0x2435da0
GameEffects::Effects::AdjustDisablePatronage::~AdjustDisablePatronage() {
    /* XP2 assembly
    0x2435da0: push   rbx
    0x2435da1: mov    rbx,rdi
    0x2435da4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435da9: mov    rdi,rbx
    0x2435dac: pop    rbx
    0x2435dad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435da0";
}
// XP2 pending 0x25813d0
GameEffects::Effects::AdjustDisablePatronage::AdjustDisablePatronage() {
    /* XP2 assembly
    0x25813d0: push   rbx
    0x25813d1: mov    rbx,rdi
    0x25813d4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25813d9: mov    rax,QWORD PTR [rip+0x159dfe8]        # 3b1f3c8 <vtable for GameEffects::Effects::AdjustDisablePatronage+0xcdc90>
    0x25813e0: add    rax,0x10
    0x25813e4: mov    QWORD PTR [rbx],rax
    0x25813e7: pop    rbx
    0x25813e8: ret
    */
    throw "TODO: reconstruct 0x25813d0";
}
// XP2 pending 0x23a4810
const char * GameEffects::Effects::AdjustDisablePatronage::GetTypeName() {
    /* XP2 assembly
    0x23a4810: lea    rax,[rip+0xaf98eb]        # 2e9e102 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x89d2>
    0x23a4817: ret
    */
    throw "TODO: reconstruct 0x23a4810";
}
// XP2 pending 0x23a4820
void GameEffects::Effects::AdjustDisablePatronage::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a4820: ret
    */
    throw "TODO: reconstruct 0x23a4820";
}
// XP2 pending 0x23a4830
bool GameEffects::Effects::AdjustDisablePatronage::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x23a4830: push   rbx
    0x23a4831: sub    rsp,0x40
    0x23a4835: mov    rbx,rdi
    0x23a4838: lea    rdi,[rsp+0x20]
    0x23a483d: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x23a4842: lea    rsi,[rip+0xa66714]        # 2e0af5d <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x1bd>
    0x23a4849: lea    rdi,[rsp+0x10]
    0x23a484e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23a4853: mov    rsi,QWORD PTR [rsp+0x10]
    0x23a4858: mov    rdx,QWORD PTR [rsp+0x18]
    0x23a485d: lea    rdi,[rsp+0x20]
    0x23a4862: xor    ecx,ecx
    0x23a4864: call   1f73f40 <GameEffects::ArgumentProcessor::GetBooleanValue(eastl::basic_string_view<char>, bool) const@plt>
    0x23a4869: mov    BYTE PTR [rbx+0x8],al
    0x23a486c: lea    rsi,[rip+0xaf28a1]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x23a4873: mov    rdi,rsp
    0x23a4876: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23a487b: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x23a4880: mov    rsi,QWORD PTR [rsp]
    0x23a4884: mov    rdx,QWORD PTR [rsp+0x8]
    0x23a4889: lea    rdi,[rsp+0x20]
    0x23a488e: mov    r8d,0xffffffff
    0x23a4894: mov    rcx,rax
    0x23a4897: call   1f04d70 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, unsigned int) const@plt>
    0x23a489c: mov    DWORD PTR [rbx+0xc],eax
    0x23a489f: lea    rdi,[rsp+0x20]
    0x23a48a4: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23a48a9: mov    al,0x1
    0x23a48ab: add    rsp,0x40
    0x23a48af: pop    rbx
    0x23a48b0: ret
    0x23a48b1: mov    rbx,rax
    0x23a48b4: lea    rdi,[rsp+0x20]
    0x23a48b9: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23a48be: mov    rdi,rbx
    0x23a48c1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23a4830";
}
// XP2 pending 0x23a48d0
bool GameEffects::Effects::AdjustDisablePatronage::Apply(GameEffects::PlayerReference object) {
    /* XP2 assembly
    0x23a48d0: push   rbx
    0x23a48d1: mov    rbx,rdi
    0x23a48d4: mov    rdi,rsi
    0x23a48d7: call   1fb7c30 <GameCore::Player::Instance::EditGreatPeoplePoints()@plt>
    0x23a48dc: mov    esi,DWORD PTR [rbx+0xc]
    0x23a48df: movzx  edx,BYTE PTR [rbx+0x8]
    0x23a48e3: mov    rdi,rax
    0x23a48e6: call   1ec6590 <GameCore::Player::GreatPeoplePoints::SetNoPatronageWith(GameCore::YieldTypes, bool)@plt>
    0x23a48eb: mov    al,0x1
    0x23a48ed: pop    rbx
    0x23a48ee: ret
    */
    throw "TODO: reconstruct 0x23a48d0";
}
// XP2 pending 0x23a48f0
bool GameEffects::Effects::AdjustDisablePatronage::Remove(GameEffects::PlayerReference object) {
    /* XP2 assembly
    0x23a48f0: push   rbx
    0x23a48f1: mov    rbx,rdi
    0x23a48f4: mov    rdi,rsi
    0x23a48f7: call   1fb7c30 <GameCore::Player::Instance::EditGreatPeoplePoints()@plt>
    0x23a48fc: mov    esi,DWORD PTR [rbx+0xc]
    0x23a48ff: xor    edx,edx
    0x23a4901: cmp    BYTE PTR [rbx+0x8],0x0
    0x23a4905: sete   dl
    0x23a4908: mov    rdi,rax
    0x23a490b: call   1ec6590 <GameCore::Player::GreatPeoplePoints::SetNoPatronageWith(GameCore::YieldTypes, bool)@plt>
    0x23a4910: mov    al,0x1
    0x23a4912: pop    rbx
    0x23a4913: ret
    */
    throw "TODO: reconstruct 0x23a48f0";
}
// XP2 pending 0x23a4920
bool GameEffects::Effects::AdjustDisablePatronage::SupportsRemove() const {
    /* XP2 assembly
    0x23a4920: mov    al,0x1
    0x23a4922: ret
    */
    throw "TODO: reconstruct 0x23a4920";
}
#endif // XP2 scaffold
