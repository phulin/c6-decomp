
#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCultureBombConvertsCity
// XP2 pending 0x24317f0
GameEffects::Effects::AdjustCultureBombConvertsCity::~AdjustCultureBombConvertsCity() {
    /* XP2 assembly
    0x24317f0: push   rbx
    0x24317f1: mov    rbx,rdi
    0x24317f4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24317f9: mov    rdi,rbx
    0x24317fc: pop    rbx
    0x24317fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24317f0";
}
// XP2 pending 0x2480300
GameEffects::Effects::AdjustCultureBombConvertsCity::AdjustCultureBombConvertsCity() {
    /* XP2 assembly
    0x2480300: push   rbx
    0x2480301: mov    rbx,rdi
    0x2480304: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2480309: mov    rax,QWORD PTR [rip+0x169d8f0]        # 3b1dc00 <vtable for GameEffects::Effects::AdjustCultureBombConvertsCity+0xe17b8>
    0x2480310: add    rax,0x10
    0x2480314: mov    QWORD PTR [rbx],rax
    0x2480317: pop    rbx
    0x2480318: ret
    */
    throw "TODO: reconstruct 0x2480300";
}
// XP2 pending 0x2349db0
const char * GameEffects::Effects::AdjustCultureBombConvertsCity::GetTypeName() {
    /* XP2 assembly
    0x2349db0: lea    rax,[rip+0xb4da97]        # 2e9784e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x211e>
    0x2349db7: ret
    */
    throw "TODO: reconstruct 0x2349db0";
}
// XP2 pending 0x2349dc0
void GameEffects::Effects::AdjustCultureBombConvertsCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2349dc0: ret
    */
    throw "TODO: reconstruct 0x2349dc0";
}
// XP2 pending 0x2349dd0
bool GameEffects::Effects::AdjustCultureBombConvertsCity::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2349dd0: push   rbx
    0x2349dd1: sub    rsp,0x30
    0x2349dd5: mov    rbx,rdi
    0x2349dd8: lea    rdi,[rsp+0x10]
    0x2349ddd: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x2349de2: lea    rsi,[rip+0xc0e583]        # 2f5836c <Serialization::CurrentVersion+0x410>
    0x2349de9: mov    rdi,rsp
    0x2349dec: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2349df1: mov    rsi,QWORD PTR [rsp]
    0x2349df5: mov    rdx,QWORD PTR [rsp+0x8]
    0x2349dfa: lea    rdi,[rsp+0x10]
    0x2349dff: mov    ecx,0x1
    0x2349e04: call   1f73f40 <GameEffects::ArgumentProcessor::GetBooleanValue(eastl::basic_string_view<char>, bool) const@plt>
    0x2349e09: mov    BYTE PTR [rbx+0x8],al
    0x2349e0c: lea    rdi,[rsp+0x10]
    0x2349e11: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2349e16: mov    al,0x1
    0x2349e18: add    rsp,0x30
    0x2349e1c: pop    rbx
    0x2349e1d: ret
    0x2349e1e: mov    rbx,rax
    0x2349e21: lea    rdi,[rsp+0x10]
    0x2349e26: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2349e2b: mov    rdi,rbx
    0x2349e2e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2349dd0";
}
// XP2 pending 0x2349e40
bool GameEffects::Effects::AdjustCultureBombConvertsCity::Apply(GameEffects::PlayerReference object) {
    /* XP2 assembly
    0x2349e40: push   rbx
    0x2349e41: mov    rbx,rdi
    0x2349e44: mov    rdi,rsi
    0x2349e47: call   1ebd660 <GameCore::Player::Instance::EditCulture()@plt>
    0x2349e4c: movzx  esi,BYTE PTR [rbx+0x8]
    0x2349e50: mov    rdi,rax
    0x2349e53: call   1e5a4c0 <GameCore::Player::Culture::SetCultureBombConvertsCity(bool)@plt>
    0x2349e58: mov    al,0x1
    0x2349e5a: pop    rbx
    0x2349e5b: ret
    */
    throw "TODO: reconstruct 0x2349e40";
}
// XP2 pending 0x2349e60
bool GameEffects::Effects::AdjustCultureBombConvertsCity::Remove(GameEffects::PlayerReference object) {
    /* XP2 assembly
    0x2349e60: push   rbx
    0x2349e61: mov    rbx,rdi
    0x2349e64: mov    rdi,rsi
    0x2349e67: call   1ebd660 <GameCore::Player::Instance::EditCulture()@plt>
    0x2349e6c: xor    esi,esi
    0x2349e6e: cmp    BYTE PTR [rbx+0x8],0x0
    0x2349e72: sete   sil
    0x2349e76: mov    rdi,rax
    0x2349e79: call   1e5a4c0 <GameCore::Player::Culture::SetCultureBombConvertsCity(bool)@plt>
    0x2349e7e: mov    al,0x1
    0x2349e80: pop    rbx
    0x2349e81: ret
    */
    throw "TODO: reconstruct 0x2349e60";
}
#endif // XP2 scaffold
