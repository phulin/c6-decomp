
#if 0 // XP2 scaffold
// GameEffects::Effects::GrantPlayerYieldUnitCost
// XP2 pending 0x2434730
GameEffects::Effects::GrantPlayerYieldUnitCost::~GrantPlayerYieldUnitCost() {
    /* XP2 assembly
    0x2434730: push   rbx
    0x2434731: mov    rbx,rdi
    0x2434734: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434739: mov    rdi,rbx
    0x243473c: pop    rbx
    0x243473d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434730";
}
// XP2 pending 0x24ebcd0
GameEffects::Effects::GrantPlayerYieldUnitCost::GrantPlayerYieldUnitCost() {
    /* XP2 assembly
    0x24ebcd0: push   rbx
    0x24ebcd1: mov    rbx,rdi
    0x24ebcd4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24ebcd9: mov    rax,QWORD PTR [rip+0x162b808]        # 3b174e8 <vtable for GameEffects::Effects::GrantPlayerYieldUnitCost+0xce780>
    0x24ebce0: add    rax,0x10
    0x24ebce4: mov    QWORD PTR [rbx],rax
    0x24ebce7: pop    rbx
    0x24ebce8: ret
    */
    throw "TODO: reconstruct 0x24ebcd0";
}
// XP2 pending 0x236c2f0
const char * GameEffects::Effects::GrantPlayerYieldUnitCost::GetTypeName() {
    /* XP2 assembly
    0x236c2f0: lea    rax,[rip+0xb2ee03]        # 2e9b0fa <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x59ca>
    0x236c2f7: ret
    */
    throw "TODO: reconstruct 0x236c2f0";
}
// XP2 pending 0x236c300
void GameEffects::Effects::GrantPlayerYieldUnitCost::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236c300: ret
    */
    throw "TODO: reconstruct 0x236c300";
}
// XP2 pending 0x236c310
bool GameEffects::Effects::GrantPlayerYieldUnitCost::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x236c310: push   rbx
    0x236c311: sub    rsp,0x50
    0x236c315: mov    rbx,rdi
    0x236c318: lea    rdi,[rsp+0x30]
    0x236c31d: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x236c322: lea    rsi,[rip+0xb2adeb]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x236c329: lea    rdi,[rsp+0x20]
    0x236c32e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x236c333: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x236c338: mov    rsi,QWORD PTR [rsp+0x20]
    0x236c33d: mov    rdx,QWORD PTR [rsp+0x28]
    0x236c342: lea    rdi,[rsp+0x30]
    0x236c347: xor    r8d,r8d
    0x236c34a: mov    rcx,rax
    0x236c34d: call   1f04d70 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, unsigned int) const@plt>
    0x236c352: mov    DWORD PTR [rbx+0x8],eax
    0x236c355: lea    rsi,[rip+0xb2edca]        # 2e9b126 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x59f6>
    0x236c35c: lea    rdi,[rsp+0x10]
    0x236c361: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x236c366: mov    rdi,rsp
    0x236c369: xor    esi,esi
    0x236c36b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x236c370: mov    rdx,QWORD PTR [rsp+0x10]
    0x236c375: mov    rcx,QWORD PTR [rsp+0x18]
    0x236c37a: lea    rdi,[rsp+0x8]
    0x236c37f: lea    rsi,[rsp+0x30]
    0x236c384: mov    r8,rsp
    0x236c387: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x236c38c: lea    rdi,[rsp+0x8]
    0x236c391: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x236c396: mov    DWORD PTR [rbx+0xc],eax
    0x236c399: lea    rdi,[rsp+0x30]
    0x236c39e: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x236c3a3: mov    al,0x1
    0x236c3a5: add    rsp,0x50
    0x236c3a9: pop    rbx
    0x236c3aa: ret
    0x236c3ab: jmp    236c3af
    0x236c3ad: jmp    236c3af
    0x236c3af: mov    rbx,rax
    0x236c3b2: lea    rdi,[rsp+0x30]
    0x236c3b7: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x236c3bc: mov    rdi,rbx
    0x236c3bf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x236c310";
}
// XP2 pending 0x236c3d0
bool GameEffects::Effects::GrantPlayerYieldUnitCost::Apply(GameEffects::UnitReference object) {
    /* XP2 assembly
    0x236c3d0: push   r15
    0x236c3d2: push   r14
    0x236c3d4: push   r13
    0x236c3d6: push   r12
    0x236c3d8: push   rbx
    0x236c3d9: sub    rsp,0x30
    0x236c3dd: mov    rbx,rsi
    0x236c3e0: mov    r15,rdi
    0x236c3e3: test   rbx,rbx
    0x236c3e6: je     236c51a
    0x236c3ec: mov    rdi,rbx
    0x236c3ef: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x236c3f4: mov    edi,eax
    0x236c3f6: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x236c3fb: mov    r14,rax
    0x236c3fe: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x236c403: mov    r12,rax
    0x236c406: mov    rdi,rbx
    0x236c409: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x236c40e: mov    rdi,r12
    0x236c411: mov    esi,eax
    0x236c413: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x236c418: mov    rbx,rax
    0x236c41b: test   rbx,rbx
    0x236c41e: je     236c51a
    0x236c424: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x236c429: mov    r12,rax
    0x236c42c: mov    rdi,rbx
    0x236c42f: call   1f58450 <GameCore::Definition::Unit::GetCost() const@plt>
    0x236c434: mov    rcx,QWORD PTR [rip+0x17a05c5]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x236c43b: mov    edx,DWORD PTR [rcx]
    0x236c43d: mov    rdi,r12
    0x236c440: mov    esi,eax
    0x236c442: call   1eae660 <GameCore::Rules::Economic::Instance::CalculatePurchaseCostFromProductionCost(int, GameCore::YieldTypes)@plt>
    0x236c447: mov    ebx,eax
    0x236c449: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x236c44e: mov    rdi,rax
    0x236c451: mov    esi,ebx
    0x236c453: call   1dff6e0 <GameCore::Rules::Economic::Instance::AdjustForGameSpeed(int)@plt>
    0x236c458: lea    r12,[rsp+0x10]
    0x236c45d: mov    rdi,r12
    0x236c460: mov    esi,eax
    0x236c462: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x236c467: mov    rbx,rsp
    0x236c46a: xor    esi,esi
    0x236c46c: mov    rdi,rbx
    0x236c46f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x236c474: mov    rdi,r12
    0x236c477: mov    rsi,rbx
    0x236c47a: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x236c47f: test   al,al
    0x236c481: je     236c51a
    0x236c487: mov    esi,DWORD PTR [r15+0xc]
    0x236c48b: lea    rbx,[rsp+0x8]
    0x236c490: mov    rdi,rbx
    0x236c493: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x236c498: lea    r12,[rsp+0x28]
    0x236c49d: lea    rsi,[rsp+0x10]
    0x236c4a2: mov    rdi,r12
    0x236c4a5: mov    rdx,rbx
    0x236c4a8: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x236c4ad: lea    rbx,[rsp+0x20]
    0x236c4b2: mov    esi,0x64
    0x236c4b7: mov    rdi,rbx
    0x236c4ba: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x236c4bf: mov    r13,rsp
    0x236c4c2: mov    rdi,r13
    0x236c4c5: mov    rsi,r12
    0x236c4c8: mov    rdx,rbx
    0x236c4cb: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x236c4d0: lea    rbx,[rsp+0x8]
    0x236c4d5: xor    esi,esi
    0x236c4d7: mov    rdi,rbx
    0x236c4da: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x236c4df: mov    rdi,r13
    0x236c4e2: mov    rsi,rbx
    0x236c4e5: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x236c4ea: test   al,al
    0x236c4ec: je     236c51a
    0x236c4ee: mov    ebx,DWORD PTR [r15+0x8]
    0x236c4f2: mov    rdi,rsp
    0x236c4f5: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x236c4fa: lea    r15,[rsp+0x18]
    0x236c4ff: mov    rdi,r15
    0x236c502: mov    esi,eax
    0x236c504: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x236c509: mov    rdi,r14
    0x236c50c: mov    esi,ebx
    0x236c50e: mov    rdx,r15
    0x236c511: call   1e4a930 <GameCore::Player::Instance::GrantYield(GameCore::YieldTypes, FixedPointT<8u>)@plt>
    0x236c516: mov    al,0x1
    0x236c518: jmp    236c51c
    0x236c51a: xor    eax,eax
    0x236c51c: add    rsp,0x30
    0x236c520: pop    rbx
    0x236c521: pop    r12
    0x236c523: pop    r13
    0x236c525: pop    r14
    0x236c527: pop    r15
    0x236c529: ret
    */
    throw "TODO: reconstruct 0x236c3d0";
}
// XP2 pending 0x236c530
bool GameEffects::Effects::GrantPlayerYieldUnitCost::Remove(GameEffects::UnitReference object) {
    /* XP2 assembly
    0x236c530: mov    al,0x1
    0x236c532: ret
    */
    throw "TODO: reconstruct 0x236c530";
}
#endif // XP2 scaffold
