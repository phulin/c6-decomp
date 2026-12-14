
#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustBonusRate
// XP2 pending 0x2435910
GameEffects::Effects::AdjustBonusRate::~AdjustBonusRate() {
    /* XP2 assembly
    0x2435910: push   rbx
    0x2435911: mov    rbx,rdi
    0x2435914: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435919: mov    rdi,rbx
    0x243591c: pop    rbx
    0x243591d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435910";
}
// XP2 pending 0x2575710
GameEffects::Effects::AdjustBonusRate::AdjustBonusRate() {
    /* XP2 assembly
    0x2575710: push   rbx
    0x2575711: mov    rbx,rdi
    0x2575714: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2575719: mov    rax,QWORD PTR [rip+0x1594ca8]        # 3b0a3c8 <vtable for GameEffects::Effects::AdjustBonusRate+0xba250>
    0x2575720: add    rax,0x10
    0x2575724: mov    QWORD PTR [rbx],rax
    0x2575727: pop    rbx
    0x2575728: ret
    */
    throw "TODO: reconstruct 0x2575710";
}
// XP2 pending 0x23a1ee0
const char * GameEffects::Effects::AdjustBonusRate::GetTypeName() {
    /* XP2 assembly
    0x23a1ee0: lea    rax,[rip+0xafbe82]        # 2e9dd69 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8639>
    0x23a1ee7: ret
    */
    throw "TODO: reconstruct 0x23a1ee0";
}
// XP2 pending 0x23a1ef0
void GameEffects::Effects::AdjustBonusRate::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a1ef0: ret
    */
    throw "TODO: reconstruct 0x23a1ef0";
}
// XP2 pending 0x23a1f00
bool GameEffects::Effects::AdjustBonusRate::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x23a1f00: push   rbx
    0x23a1f01: sub    rsp,0x60
    0x23a1f05: mov    rbx,rdi
    0x23a1f08: lea    rdi,[rsp+0x40]
    0x23a1f0d: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x23a1f12: lea    rsi,[rip+0xafbe69]        # 2e9dd82 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8652>
    0x23a1f19: lea    rdi,[rsp+0x30]
    0x23a1f1e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23a1f23: mov    rdi,rsp
    0x23a1f26: xor    esi,esi
    0x23a1f28: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23a1f2d: mov    rdx,QWORD PTR [rsp+0x30]
    0x23a1f32: mov    rcx,QWORD PTR [rsp+0x38]
    0x23a1f37: lea    rdi,[rsp+0x8]
    0x23a1f3c: lea    rsi,[rsp+0x40]
    0x23a1f41: mov    r8,rsp
    0x23a1f44: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23a1f49: lea    rdi,[rsp+0x8]
    0x23a1f4e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23a1f53: mov    DWORD PTR [rbx+0x8],eax
    0x23a1f56: lea    rsi,[rip+0xb02124]        # 2ea4081 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe951>
    0x23a1f5d: lea    rdi,[rsp+0x20]
    0x23a1f62: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23a1f67: mov    rdx,QWORD PTR [rsp+0x20]
    0x23a1f6c: mov    rcx,QWORD PTR [rsp+0x28]
    0x23a1f71: lea    r8,[rip+0xa5adda]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x23a1f78: lea    rdi,[rsp+0x8]
    0x23a1f7d: lea    rsi,[rsp+0x40]
    0x23a1f82: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x23a1f87: test   BYTE PTR [rsp+0x8],0x1
    0x23a1f8c: je     23a1f95
    0x23a1f8e: mov    rdi,QWORD PTR [rsp+0x18]
    0x23a1f93: jmp    23a1f9a
    0x23a1f95: lea    rdi,[rsp+0x9]
    0x23a1f9a: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x23a1f9f: mov    DWORD PTR [rbx+0xc],eax
    0x23a1fa2: lea    rdi,[rsp+0x8]
    0x23a1fa7: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23a1fac: lea    rdi,[rsp+0x40]
    0x23a1fb1: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23a1fb6: mov    al,0x1
    0x23a1fb8: add    rsp,0x60
    0x23a1fbc: pop    rbx
    0x23a1fbd: ret
    0x23a1fbe: mov    rbx,rax
    0x23a1fc1: lea    rdi,[rsp+0x8]
    0x23a1fc6: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23a1fcb: jmp    23a1fd4
    0x23a1fcd: jmp    23a1fd1
    0x23a1fcf: jmp    23a1fd1
    0x23a1fd1: mov    rbx,rax
    0x23a1fd4: lea    rdi,[rsp+0x40]
    0x23a1fd9: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23a1fde: mov    rdi,rbx
    0x23a1fe1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23a1f00";
}
// XP2 pending 0x23a1ff0
bool GameEffects::Effects::AdjustBonusRate::Apply(GameEffects::PlayerReference object) {
    /* XP2 assembly
    0x23a1ff0: mov    al,0x1
    0x23a1ff2: ret
    */
    throw "TODO: reconstruct 0x23a1ff0";
}
// XP2 pending 0x23a2000
bool GameEffects::Effects::AdjustBonusRate::Remove(GameEffects::PlayerReference object) {
    /* XP2 assembly
    0x23a2000: mov    al,0x1
    0x23a2002: ret
    */
    throw "TODO: reconstruct 0x23a2000";
}
#endif // XP2 scaffold
