
#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerImmediateTradingPost
// XP2 pending 0x24362d0
GameEffects::Effects::AdjustPlayerImmediateTradingPost::~AdjustPlayerImmediateTradingPost() {
    /* XP2 assembly
    0x24362d0: push   rbx
    0x24362d1: mov    rbx,rdi
    0x24362d4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24362d9: mov    rdi,rbx
    0x24362dc: pop    rbx
    0x24362dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24362d0";
}
// XP2 pending 0x258ec10
GameEffects::Effects::AdjustPlayerImmediateTradingPost::AdjustPlayerImmediateTradingPost() {
    /* XP2 assembly
    0x258ec10: push   rbx
    0x258ec11: mov    rbx,rdi
    0x258ec14: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x258ec19: mov    rax,QWORD PTR [rip+0x158b8c0]        # 3b1a4e0 <vtable for GameEffects::Effects::AdjustPlayerImmediateTradingPost+0xc7488>
    0x258ec20: add    rax,0x10
    0x258ec24: mov    QWORD PTR [rbx],rax
    0x258ec27: pop    rbx
    0x258ec28: ret
    */
    throw "TODO: reconstruct 0x258ec10";
}
// XP2 pending 0x23a78d0
const char * GameEffects::Effects::AdjustPlayerImmediateTradingPost::GetTypeName() {
    /* XP2 assembly
    0x23a78d0: lea    rax,[rip+0xaf713f]        # 2e9ea16 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x92e6>
    0x23a78d7: ret
    */
    throw "TODO: reconstruct 0x23a78d0";
}
// XP2 pending 0x23a78e0
void GameEffects::Effects::AdjustPlayerImmediateTradingPost::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a78e0: ret
    */
    throw "TODO: reconstruct 0x23a78e0";
}
// XP2 pending 0x23a78f0
bool GameEffects::Effects::AdjustPlayerImmediateTradingPost::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x23a78f0: push   rbx
    0x23a78f1: sub    rsp,0x40
    0x23a78f5: mov    rbx,rdi
    0x23a78f8: lea    rdi,[rsp+0x20]
    0x23a78fd: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x23a7902: lea    rsi,[rip+0xaf7139]        # 2e9ea42 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9312>
    0x23a7909: lea    rdi,[rsp+0x10]
    0x23a790e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23a7913: mov    rdi,rsp
    0x23a7916: xor    esi,esi
    0x23a7918: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23a791d: mov    rdx,QWORD PTR [rsp+0x10]
    0x23a7922: mov    rcx,QWORD PTR [rsp+0x18]
    0x23a7927: lea    rdi,[rsp+0x8]
    0x23a792c: lea    rsi,[rsp+0x20]
    0x23a7931: mov    r8,rsp
    0x23a7934: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23a7939: lea    rdi,[rsp+0x8]
    0x23a793e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23a7943: mov    DWORD PTR [rbx+0x8],eax
    0x23a7946: lea    rdi,[rsp+0x20]
    0x23a794b: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23a7950: mov    al,0x1
    0x23a7952: add    rsp,0x40
    0x23a7956: pop    rbx
    0x23a7957: ret
    0x23a7958: jmp    23a795a
    0x23a795a: mov    rbx,rax
    0x23a795d: lea    rdi,[rsp+0x20]
    0x23a7962: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23a7967: mov    rdi,rbx
    0x23a796a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23a78f0";
}
// XP2 pending 0x23a7970
bool GameEffects::Effects::AdjustPlayerImmediateTradingPost::Apply(GameEffects::PlayerReference object) {
    /* XP2 assembly
    0x23a7970: push   rbx
    0x23a7971: mov    rbx,rdi
    0x23a7974: mov    rdi,rsi
    0x23a7977: call   1e6dc60 <GameCore::Player::Instance::EditTrade()@plt>
    0x23a797c: mov    esi,DWORD PTR [rbx+0x8]
    0x23a797f: mov    rdi,rax
    0x23a7982: call   1f69e40 <GameCore::Player::Trade::ChangeImmediateTradingPost(int)@plt>
    0x23a7987: mov    al,0x1
    0x23a7989: pop    rbx
    0x23a798a: ret
    */
    throw "TODO: reconstruct 0x23a7970";
}
// XP2 pending 0x23a7990
bool GameEffects::Effects::AdjustPlayerImmediateTradingPost::Remove(GameEffects::PlayerReference object) {
    /* XP2 assembly
    0x23a7990: push   rbx
    0x23a7991: mov    rbx,rdi
    0x23a7994: mov    rdi,rsi
    0x23a7997: call   1e6dc60 <GameCore::Player::Instance::EditTrade()@plt>
    0x23a799c: xor    esi,esi
    0x23a799e: sub    esi,DWORD PTR [rbx+0x8]
    0x23a79a1: mov    rdi,rax
    0x23a79a4: call   1f69e40 <GameCore::Player::Trade::ChangeImmediateTradingPost(int)@plt>
    0x23a79a9: mov    al,0x1
    0x23a79ab: pop    rbx
    0x23a79ac: ret
    */
    throw "TODO: reconstruct 0x23a7990";
}
#endif // XP2 scaffold
