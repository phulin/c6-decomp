
#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitEnableWallAttackWholeGame
// XP2 pending 0x2438530
GameEffects::Effects::AdjustUnitEnableWallAttackWholeGame::~AdjustUnitEnableWallAttackWholeGame() {
    /* XP2 assembly
    0x2438530: push   rbx
    0x2438531: mov    rbx,rdi
    0x2438534: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438539: mov    rdi,rbx
    0x243853c: pop    rbx
    0x243853d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2438530";
}
// XP2 pending 0x2611dc0
GameEffects::Effects::AdjustUnitEnableWallAttackWholeGame::AdjustUnitEnableWallAttackWholeGame() {
    /* XP2 assembly
    0x2611dc0: push   rbx
    0x2611dc1: mov    rbx,rdi
    0x2611dc4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2611dc9: mov    rax,QWORD PTR [rip+0x14fb538]        # 3b0d308 <vtable for GameEffects::Effects::AdjustUnitEnableWallAttackWholeGame+0xaff60>
    0x2611dd0: add    rax,0x10
    0x2611dd4: mov    QWORD PTR [rbx],rax
    0x2611dd7: pop    rbx
    0x2611dd8: ret
    */
    throw "TODO: reconstruct 0x2611dc0";
}
// XP2 pending 0x23d7bc0
const char * GameEffects::Effects::AdjustUnitEnableWallAttackWholeGame::GetTypeName() {
    /* XP2 assembly
    0x23d7bc0: lea    rax,[rip+0xacc0c5]        # 2ea3c8c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe55c>
    0x23d7bc7: ret
    */
    throw "TODO: reconstruct 0x23d7bc0";
}
// XP2 pending 0x23d7bd0
void GameEffects::Effects::AdjustUnitEnableWallAttackWholeGame::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d7bd0: ret
    */
    throw "TODO: reconstruct 0x23d7bd0";
}
// XP2 pending 0x23d7be0
bool GameEffects::Effects::AdjustUnitEnableWallAttackWholeGame::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x23d7be0: push   rbx
    0x23d7be1: sub    rsp,0x30
    0x23d7be5: mov    rbx,rdi
    0x23d7be8: lea    rdi,[rsp+0x10]
    0x23d7bed: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x23d7bf2: lea    rsi,[rip+0xa33315]        # 2e0af0e <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x16e>
    0x23d7bf9: mov    rdi,rsp
    0x23d7bfc: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23d7c01: mov    rsi,QWORD PTR [rsp]
    0x23d7c05: mov    rdx,QWORD PTR [rsp+0x8]
    0x23d7c0a: lea    rdi,[rsp+0x10]
    0x23d7c0f: xor    ecx,ecx
    0x23d7c11: call   1f73f40 <GameEffects::ArgumentProcessor::GetBooleanValue(eastl::basic_string_view<char>, bool) const@plt>
    0x23d7c16: mov    BYTE PTR [rbx+0x8],al
    0x23d7c19: lea    rdi,[rsp+0x10]
    0x23d7c1e: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23d7c23: mov    al,0x1
    0x23d7c25: add    rsp,0x30
    0x23d7c29: pop    rbx
    0x23d7c2a: ret
    0x23d7c2b: mov    rbx,rax
    0x23d7c2e: lea    rdi,[rsp+0x10]
    0x23d7c33: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23d7c38: mov    rdi,rbx
    0x23d7c3b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23d7be0";
}
// XP2 pending 0x23d7c40
bool GameEffects::Effects::AdjustUnitEnableWallAttackWholeGame::Apply(GameEffects::PlayerReference object) {
    /* XP2 assembly
    0x23d7c40: push   rbx
    0x23d7c41: mov    bl,BYTE PTR [rdi+0x8]
    0x23d7c44: mov    rdi,rsi
    0x23d7c47: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x23d7c4c: cmp    bl,0x0
    0x23d7c4f: je     23d7c58
    0x23d7c51: mov    esi,0x1
    0x23d7c56: jmp    23d7c5d
    0x23d7c58: mov    esi,0xffffffff
    0x23d7c5d: mov    rdi,rax
    0x23d7c60: call   1fb7aa0 <GameCore::Player::Units::ChangeEnableWallAttackWholeGame(int)@plt>
    0x23d7c65: mov    al,0x1
    0x23d7c67: pop    rbx
    0x23d7c68: ret
    */
    throw "TODO: reconstruct 0x23d7c40";
}
// XP2 pending 0x23d7c70
bool GameEffects::Effects::AdjustUnitEnableWallAttackWholeGame::Remove(GameEffects::PlayerReference object) {
    /* XP2 assembly
    0x23d7c70: push   rbx
    0x23d7c71: mov    bl,BYTE PTR [rdi+0x8]
    0x23d7c74: mov    rdi,rsi
    0x23d7c77: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x23d7c7c: cmp    bl,0x0
    0x23d7c7f: je     23d7c88
    0x23d7c81: mov    esi,0xffffffff
    0x23d7c86: jmp    23d7c8d
    0x23d7c88: mov    esi,0x1
    0x23d7c8d: mov    rdi,rax
    0x23d7c90: call   1fb7aa0 <GameCore::Player::Units::ChangeEnableWallAttackWholeGame(int)@plt>
    0x23d7c95: mov    al,0x1
    0x23d7c97: pop    rbx
    0x23d7c98: ret
    */
    throw "TODO: reconstruct 0x23d7c70";
}
#endif // XP2 scaffold
