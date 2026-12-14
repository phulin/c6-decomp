
#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitCombatCapture
// XP2 pending 0x2432ce0
GameEffects::Effects::AdjustUnitCombatCapture::~AdjustUnitCombatCapture() {
    /* XP2 assembly
    0x2432ce0: push   rbx
    0x2432ce1: mov    rbx,rdi
    0x2432ce4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432ce9: mov    rdi,rbx
    0x2432cec: pop    rbx
    0x2432ced: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432ce0";
}
// XP2 pending 0x24b36e0
GameEffects::Effects::AdjustUnitCombatCapture::AdjustUnitCombatCapture() {
    /* XP2 assembly
    0x24b36e0: push   rbx
    0x24b36e1: mov    rbx,rdi
    0x24b36e4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b36e9: mov    rax,QWORD PTR [rip+0x166aec8]        # 3b1e5b8 <vtable for GameEffects::Effects::AdjustUnitCombatCapture+0xdc3e0>
    0x24b36f0: add    rax,0x10
    0x24b36f4: mov    QWORD PTR [rbx],rax
    0x24b36f7: pop    rbx
    0x24b36f8: ret
    */
    throw "TODO: reconstruct 0x24b36e0";
}
// XP2 pending 0x2355cc0
const char * GameEffects::Effects::AdjustUnitCombatCapture::GetTypeName() {
    /* XP2 assembly
    0x2355cc0: lea    rax,[rip+0xb42dff]        # 2e98ac6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3396>
    0x2355cc7: ret
    */
    throw "TODO: reconstruct 0x2355cc0";
}
// XP2 pending 0x2355cd0
void GameEffects::Effects::AdjustUnitCombatCapture::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2355cd0: ret
    */
    throw "TODO: reconstruct 0x2355cd0";
}
// XP2 pending 0x2355ce0
bool GameEffects::Effects::AdjustUnitCombatCapture::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2355ce0: push   rbx
    0x2355ce1: sub    rsp,0x40
    0x2355ce5: mov    rbx,rdi
    0x2355ce8: lea    rdi,[rsp+0x20]
    0x2355ced: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x2355cf2: lea    rsi,[rip+0xbdee7c]        # 2f34b75 <GameCore::INVALID_ID+0x5d>
    0x2355cf9: lea    rdi,[rsp+0x10]
    0x2355cfe: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2355d03: mov    rsi,QWORD PTR [rsp+0x10]
    0x2355d08: mov    rdx,QWORD PTR [rsp+0x18]
    0x2355d0d: lea    rdi,[rsp+0x20]
    0x2355d12: xor    ecx,ecx
    0x2355d14: call   1f73f40 <GameEffects::ArgumentProcessor::GetBooleanValue(eastl::basic_string_view<char>, bool) const@plt>
    0x2355d19: mov    BYTE PTR [rbx+0x8],al
    0x2355d1c: lea    rsi,[rip+0xbb3d57]        # 2f09a7a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x21a>
    0x2355d23: mov    rdi,rsp
    0x2355d26: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2355d2b: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2355d30: mov    rsi,QWORD PTR [rsp]
    0x2355d34: mov    rdx,QWORD PTR [rsp+0x8]
    0x2355d39: lea    rdi,[rsp+0x20]
    0x2355d3e: mov    r8d,0xffffffff
    0x2355d44: mov    rcx,rax
    0x2355d47: call   1eb2a90 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&, unsigned int) const@plt>
    0x2355d4c: mov    DWORD PTR [rbx+0xc],eax
    0x2355d4f: lea    rdi,[rsp+0x20]
    0x2355d54: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2355d59: mov    al,0x1
    0x2355d5b: add    rsp,0x40
    0x2355d5f: pop    rbx
    0x2355d60: ret
    0x2355d61: mov    rbx,rax
    0x2355d64: lea    rdi,[rsp+0x20]
    0x2355d69: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2355d6e: mov    rdi,rbx
    0x2355d71: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2355ce0";
}
// XP2 pending 0x2355d80
bool GameEffects::Effects::AdjustUnitCombatCapture::Apply(GameEffects::UnitReference object) {
    /* XP2 assembly
    0x2355d80: push   r14
    0x2355d82: push   rbx
    0x2355d83: push   rax
    0x2355d84: mov    r14,rsi
    0x2355d87: mov    rbx,rdi
    0x2355d8a: mov    rdi,r14
    0x2355d8d: call   1fae230 <GameCore::Unit::Instance::EditCombatModifiers()@plt>
    0x2355d92: movzx  esi,BYTE PTR [rbx+0x8]
    0x2355d96: mov    rdi,rax
    0x2355d99: call   1ea2e70 <GameCore::Unit::CombatModifiers::SetCaptureCombatUnits(bool)@plt>
    0x2355d9e: mov    rdi,r14
    0x2355da1: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2355da6: mov    edi,eax
    0x2355da8: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2355dad: mov    rdi,rax
    0x2355db0: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2355db5: mov    esi,DWORD PTR [rbx+0xc]
    0x2355db8: mov    rdi,rax
    0x2355dbb: call   1e77590 <GameCore::Player::Units::GetBuildUnit(GameCore::UnitTypes) const@plt>
    0x2355dc0: mov    DWORD PTR [rbx+0xc],eax
    0x2355dc3: cmp    eax,0xffffffff
    0x2355dc6: je     2355ddb
    0x2355dc8: mov    rdi,r14
    0x2355dcb: call   1fae230 <GameCore::Unit::Instance::EditCombatModifiers()@plt>
    0x2355dd0: mov    esi,DWORD PTR [rbx+0xc]
    0x2355dd3: mov    rdi,rax
    0x2355dd6: call   1f1bd30 <GameCore::Unit::CombatModifiers::SetCapturedCombatUnitType(GameCore::UnitTypes)@plt>
    0x2355ddb: mov    al,0x1
    0x2355ddd: add    rsp,0x8
    0x2355de1: pop    rbx
    0x2355de2: pop    r14
    0x2355de4: ret
    */
    throw "TODO: reconstruct 0x2355d80";
}
// XP2 pending 0x2355df0
bool GameEffects::Effects::AdjustUnitCombatCapture::Remove(GameEffects::UnitReference object) {
    /* XP2 assembly
    0x2355df0: push   r14
    0x2355df2: push   rbx
    0x2355df3: push   rax
    0x2355df4: mov    rbx,rsi
    0x2355df7: mov    r14,rdi
    0x2355dfa: mov    rdi,rbx
    0x2355dfd: call   1fae230 <GameCore::Unit::Instance::EditCombatModifiers()@plt>
    0x2355e02: xor    esi,esi
    0x2355e04: cmp    BYTE PTR [r14+0x8],0x0
    0x2355e09: sete   sil
    0x2355e0d: mov    rdi,rax
    0x2355e10: call   1ea2e70 <GameCore::Unit::CombatModifiers::SetCaptureCombatUnits(bool)@plt>
    0x2355e15: mov    rdi,rbx
    0x2355e18: call   1fae230 <GameCore::Unit::Instance::EditCombatModifiers()@plt>
    0x2355e1d: mov    esi,0xffffffff
    0x2355e22: mov    rdi,rax
    0x2355e25: call   1f1bd30 <GameCore::Unit::CombatModifiers::SetCapturedCombatUnitType(GameCore::UnitTypes)@plt>
    0x2355e2a: mov    al,0x1
    0x2355e2c: add    rsp,0x8
    0x2355e30: pop    rbx
    0x2355e31: pop    r14
    0x2355e33: ret
    */
    throw "TODO: reconstruct 0x2355df0";
}
#endif // XP2 scaffold
