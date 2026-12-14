
#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitEraStrengthModifier
// XP2 pending 0x2432e80
GameEffects::Effects::AdjustUnitEraStrengthModifier::~AdjustUnitEraStrengthModifier() {
    /* XP2 assembly
    0x2432e80: push   rbx
    0x2432e81: mov    rbx,rdi
    0x2432e84: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432e89: mov    rdi,rbx
    0x2432e8c: pop    rbx
    0x2432e8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432e80";
}
// XP2 pending 0x24b6cd0
GameEffects::Effects::AdjustUnitEraStrengthModifier::AdjustUnitEraStrengthModifier() {
    /* XP2 assembly
    0x24b6cd0: push   rbx
    0x24b6cd1: mov    rbx,rdi
    0x24b6cd4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b6cd9: mov    rax,QWORD PTR [rip+0x165a540]        # 3b11220 <vtable for GameEffects::Effects::AdjustUnitEraStrengthModifier+0xcea08>
    0x24b6ce0: add    rax,0x10
    0x24b6ce4: mov    QWORD PTR [rbx],rax
    0x24b6ce7: pop    rbx
    0x24b6ce8: ret
    */
    throw "TODO: reconstruct 0x24b6cd0";
}
// XP2 pending 0x2357110
const char * GameEffects::Effects::AdjustUnitEraStrengthModifier::GetTypeName() {
    /* XP2 assembly
    0x2357110: lea    rax,[rip+0xb41bd0]        # 2e98ce7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x35b7>
    0x2357117: ret
    */
    throw "TODO: reconstruct 0x2357110";
}
// XP2 pending 0x2357120
void GameEffects::Effects::AdjustUnitEraStrengthModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2357120: ret
    */
    throw "TODO: reconstruct 0x2357120";
}
// XP2 pending 0x2357130
bool GameEffects::Effects::AdjustUnitEraStrengthModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2357130: push   rbx
    0x2357131: sub    rsp,0x40
    0x2357135: mov    rbx,rdi
    0x2357138: lea    rdi,[rsp+0x20]
    0x235713d: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x2357142: lea    rsi,[rip+0xb41a6d]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x2357149: lea    rdi,[rsp+0x10]
    0x235714e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2357153: mov    rdi,rsp
    0x2357156: xor    esi,esi
    0x2357158: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x235715d: mov    rdx,QWORD PTR [rsp+0x10]
    0x2357162: mov    rcx,QWORD PTR [rsp+0x18]
    0x2357167: lea    rdi,[rsp+0x8]
    0x235716c: lea    rsi,[rsp+0x20]
    0x2357171: mov    r8,rsp
    0x2357174: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2357179: lea    rdi,[rsp+0x8]
    0x235717e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2357183: mov    DWORD PTR [rbx+0x8],eax
    0x2357186: lea    rdi,[rsp+0x20]
    0x235718b: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2357190: mov    al,0x1
    0x2357192: add    rsp,0x40
    0x2357196: pop    rbx
    0x2357197: ret
    0x2357198: jmp    235719a
    0x235719a: mov    rbx,rax
    0x235719d: lea    rdi,[rsp+0x20]
    0x23571a2: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23571a7: mov    rdi,rbx
    0x23571aa: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2357130";
}
// XP2 pending 0x23571b0
bool GameEffects::Effects::AdjustUnitEraStrengthModifier::Apply(GameEffects::UnitReference object) {
    /* XP2 assembly
    0x23571b0: push   r14
    0x23571b2: push   rbx
    0x23571b3: push   rax
    0x23571b4: mov    rbx,rsi
    0x23571b7: mov    r14,rdi
    0x23571ba: xor    esi,esi
    0x23571bc: mov    rdi,rbx
    0x23571bf: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x23571c4: test   eax,eax
    0x23571c6: jle    23571d4
    0x23571c8: mov    esi,DWORD PTR [r14+0x8]
    0x23571cc: mov    rdi,rbx
    0x23571cf: call   1ed70f0 <GameCore::Unit::Instance::ChangeEraStrengthModifier(int)@plt>
    0x23571d4: mov    al,0x1
    0x23571d6: add    rsp,0x8
    0x23571da: pop    rbx
    0x23571db: pop    r14
    0x23571dd: ret
    */
    throw "TODO: reconstruct 0x23571b0";
}
// XP2 pending 0x23571e0
bool GameEffects::Effects::AdjustUnitEraStrengthModifier::Remove(GameEffects::UnitReference object) {
    /* XP2 assembly
    0x23571e0: push   r14
    0x23571e2: push   rbx
    0x23571e3: push   rax
    0x23571e4: mov    rbx,rsi
    0x23571e7: mov    r14,rdi
    0x23571ea: xor    esi,esi
    0x23571ec: mov    rdi,rbx
    0x23571ef: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x23571f4: test   eax,eax
    0x23571f6: jle    2357206
    0x23571f8: mov    esi,DWORD PTR [r14+0x8]
    0x23571fc: neg    esi
    0x23571fe: mov    rdi,rbx
    0x2357201: call   1ed70f0 <GameCore::Unit::Instance::ChangeEraStrengthModifier(int)@plt>
    0x2357206: mov    al,0x1
    0x2357208: add    rsp,0x8
    0x235720c: pop    rbx
    0x235720d: pop    r14
    0x235720f: ret
    */
    throw "TODO: reconstruct 0x23571e0";
}
// XP2 pending 0x2357210
bool GameEffects::Effects::AdjustUnitEraStrengthModifier::SupportsRemove() const {
    /* XP2 assembly
    0x2357210: mov    al,0x1
    0x2357212: ret
    */
    throw "TODO: reconstruct 0x2357210";
}
#endif // XP2 scaffold
