
#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerNoOccupationPenalties
// XP2 pending 0x2432210
GameEffects::Effects::AdjustPlayerNoOccupationPenalties::~AdjustPlayerNoOccupationPenalties() {
    /* XP2 assembly
    0x2432210: push   rbx
    0x2432211: mov    rbx,rdi
    0x2432214: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432219: mov    rdi,rbx
    0x243221c: pop    rbx
    0x243221d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432210";
}
// XP2 pending 0x2498da0
GameEffects::Effects::AdjustPlayerNoOccupationPenalties::AdjustPlayerNoOccupationPenalties() {
    /* XP2 assembly
    0x2498da0: push   rbx
    0x2498da1: mov    rbx,rdi
    0x2498da4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2498da9: mov    rax,QWORD PTR [rip+0x16819e0]        # 3b1a790 <vtable for GameEffects::Effects::AdjustPlayerNoOccupationPenalties+0xdb598>
    0x2498db0: add    rax,0x10
    0x2498db4: mov    QWORD PTR [rbx],rax
    0x2498db7: pop    rbx
    0x2498db8: ret
    */
    throw "TODO: reconstruct 0x2498da0";
}
// XP2 pending 0x234f500
const char * GameEffects::Effects::AdjustPlayerNoOccupationPenalties::GetTypeName() {
    /* XP2 assembly
    0x234f500: lea    rax,[rip+0xb48c78]        # 2e9817f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2a4f>
    0x234f507: ret
    */
    throw "TODO: reconstruct 0x234f500";
}
// XP2 pending 0x234f510
void GameEffects::Effects::AdjustPlayerNoOccupationPenalties::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234f510: ret
    */
    throw "TODO: reconstruct 0x234f510";
}
// XP2 pending 0x234f520
bool GameEffects::Effects::AdjustPlayerNoOccupationPenalties::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x234f520: push   rbx
    0x234f521: sub    rsp,0x30
    0x234f525: mov    rbx,rdi
    0x234f528: lea    rdi,[rsp+0x10]
    0x234f52d: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x234f532: lea    rsi,[rip+0xb48c73]        # 2e981ac <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2a7c>
    0x234f539: mov    rdi,rsp
    0x234f53c: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x234f541: mov    rsi,QWORD PTR [rsp]
    0x234f545: mov    rdx,QWORD PTR [rsp+0x8]
    0x234f54a: lea    rdi,[rsp+0x10]
    0x234f54f: mov    ecx,0x1
    0x234f554: call   1f73f40 <GameEffects::ArgumentProcessor::GetBooleanValue(eastl::basic_string_view<char>, bool) const@plt>
    0x234f559: mov    BYTE PTR [rbx+0x8],al
    0x234f55c: lea    rdi,[rsp+0x10]
    0x234f561: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x234f566: mov    al,0x1
    0x234f568: add    rsp,0x30
    0x234f56c: pop    rbx
    0x234f56d: ret
    0x234f56e: mov    rbx,rax
    0x234f571: lea    rdi,[rsp+0x10]
    0x234f576: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x234f57b: mov    rdi,rbx
    0x234f57e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x234f520";
}
// XP2 pending 0x234f590
bool GameEffects::Effects::AdjustPlayerNoOccupationPenalties::Apply(GameEffects::PlayerReference object) {
    /* XP2 assembly
    0x234f590: push   rbx
    0x234f591: mov    rbx,rdi
    0x234f594: mov    rdi,rsi
    0x234f597: call   1e9d610 <GameCore::Player::Instance::EditDiplomacy()@plt>
    0x234f59c: movzx  esi,BYTE PTR [rbx+0x8]
    0x234f5a0: mov    rdi,rax
    0x234f5a3: call   1e24390 <GameCore::Player::Diplomacy::SetNoOccupationPenalties(bool)@plt>
    0x234f5a8: mov    al,0x1
    0x234f5aa: pop    rbx
    0x234f5ab: ret
    */
    throw "TODO: reconstruct 0x234f590";
}
// XP2 pending 0x234f5b0
bool GameEffects::Effects::AdjustPlayerNoOccupationPenalties::Remove(GameEffects::PlayerReference object) {
    /* XP2 assembly
    0x234f5b0: push   rbx
    0x234f5b1: mov    rbx,rdi
    0x234f5b4: mov    rdi,rsi
    0x234f5b7: call   1e9d610 <GameCore::Player::Instance::EditDiplomacy()@plt>
    0x234f5bc: xor    esi,esi
    0x234f5be: cmp    BYTE PTR [rbx+0x8],0x0
    0x234f5c2: sete   sil
    0x234f5c6: mov    rdi,rax
    0x234f5c9: call   1e24390 <GameCore::Player::Diplomacy::SetNoOccupationPenalties(bool)@plt>
    0x234f5ce: mov    al,0x1
    0x234f5d0: pop    rbx
    0x234f5d1: ret
    */
    throw "TODO: reconstruct 0x234f5b0";
}
#endif // XP2 scaffold
