
#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAccumulatingBonus
// XP2 pending 0x24357f0
GameEffects::Effects::AdjustAccumulatingBonus::~AdjustAccumulatingBonus() {
    /* XP2 assembly
    0x24357f0: push   rbx
    0x24357f1: mov    rbx,rdi
    0x24357f4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24357f9: mov    rdi,rbx
    0x24357fc: pop    rbx
    0x24357fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24357f0";
}
// XP2 pending 0x25736b0
GameEffects::Effects::AdjustAccumulatingBonus::AdjustAccumulatingBonus() {
    /* XP2 assembly
    0x25736b0: push   rbx
    0x25736b1: mov    rbx,rdi
    0x25736b4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25736b9: mov    rax,QWORD PTR [rip+0x15a9de8]        # 3b1d4a8 <vtable for GameEffects::Effects::AdjustAccumulatingBonus+0xcd6d0>
    0x25736c0: add    rax,0x10
    0x25736c4: mov    QWORD PTR [rbx],rax
    0x25736c7: pop    rbx
    0x25736c8: ret
    */
    throw "TODO: reconstruct 0x25736b0";
}
// XP2 pending 0x23a1510
const char * GameEffects::Effects::AdjustAccumulatingBonus::GetTypeName() {
    /* XP2 assembly
    0x23a1510: lea    rax,[rip+0xafc784]        # 2e9dc9b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x856b>
    0x23a1517: ret
    */
    throw "TODO: reconstruct 0x23a1510";
}
// XP2 pending 0x23a1520
void GameEffects::Effects::AdjustAccumulatingBonus::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a1520: ret
    */
    throw "TODO: reconstruct 0x23a1520";
}
// XP2 pending 0x23a1530
bool GameEffects::Effects::AdjustAccumulatingBonus::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x23a1530: push   rbx
    0x23a1531: sub    rsp,0x70
    0x23a1535: mov    rbx,rdi
    0x23a1538: lea    rdi,[rsp+0x50]
    0x23a153d: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x23a1542: lea    rsi,[rip+0xb6f4be]        # 2f10a07 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x4b7>
    0x23a1549: lea    rdi,[rsp+0x40]
    0x23a154e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23a1553: mov    rdi,rsp
    0x23a1556: mov    esi,0xa
    0x23a155b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23a1560: mov    rdx,QWORD PTR [rsp+0x40]
    0x23a1565: mov    rcx,QWORD PTR [rsp+0x48]
    0x23a156a: lea    rdi,[rsp+0x8]
    0x23a156f: lea    rsi,[rsp+0x50]
    0x23a1574: mov    r8,rsp
    0x23a1577: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23a157c: lea    rdi,[rsp+0x8]
    0x23a1581: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23a1586: mov    DWORD PTR [rbx+0x8],eax
    0x23a1589: lea    rsi,[rip+0xb6f459]        # 2f109e9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x499>
    0x23a1590: lea    rdi,[rsp+0x30]
    0x23a1595: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23a159a: mov    rdi,rsp
    0x23a159d: mov    esi,0xa
    0x23a15a2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23a15a7: mov    rdx,QWORD PTR [rsp+0x30]
    0x23a15ac: mov    rcx,QWORD PTR [rsp+0x38]
    0x23a15b1: lea    rdi,[rsp+0x8]
    0x23a15b6: lea    rsi,[rsp+0x50]
    0x23a15bb: mov    r8,rsp
    0x23a15be: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23a15c3: lea    rdi,[rsp+0x8]
    0x23a15c8: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23a15cd: mov    DWORD PTR [rbx+0xc],eax
    0x23a15d0: lea    rsi,[rip+0xb02aaa]        # 2ea4081 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe951>
    0x23a15d7: lea    rdi,[rsp+0x20]
    0x23a15dc: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23a15e1: mov    rdx,QWORD PTR [rsp+0x20]
    0x23a15e6: mov    rcx,QWORD PTR [rsp+0x28]
    0x23a15eb: lea    rdi,[rsp+0x8]
    0x23a15f0: lea    rsi,[rsp+0x50]
    0x23a15f5: xor    r8d,r8d
    0x23a15f8: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x23a15fd: test   BYTE PTR [rsp+0x8],0x1
    0x23a1602: je     23a160b
    0x23a1604: mov    rdi,QWORD PTR [rsp+0x18]
    0x23a1609: jmp    23a1610
    0x23a160b: lea    rdi,[rsp+0x9]
    0x23a1610: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x23a1615: cmp    eax,0xffffffff
    0x23a1618: mov    ecx,0xc819e0a3
    0x23a161d: cmovne ecx,eax
    0x23a1620: mov    DWORD PTR [rbx+0x10],ecx
    0x23a1623: lea    rdi,[rsp+0x8]
    0x23a1628: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23a162d: lea    rdi,[rsp+0x50]
    0x23a1632: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23a1637: mov    al,0x1
    0x23a1639: add    rsp,0x70
    0x23a163d: pop    rbx
    0x23a163e: ret
    0x23a163f: mov    rbx,rax
    0x23a1642: lea    rdi,[rsp+0x8]
    0x23a1647: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23a164c: jmp    23a1659
    0x23a164e: jmp    23a1656
    0x23a1650: jmp    23a1656
    0x23a1652: jmp    23a1656
    0x23a1654: jmp    23a1656
    0x23a1656: mov    rbx,rax
    0x23a1659: lea    rdi,[rsp+0x50]
    0x23a165e: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23a1663: mov    rdi,rbx
    0x23a1666: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23a1530";
}
// XP2 pending 0x23a1670
bool GameEffects::Effects::AdjustAccumulatingBonus::Apply(GameEffects::PlayerReference object) {
    /* XP2 assembly
    0x23a1670: mov    al,0x1
    0x23a1672: ret
    */
    throw "TODO: reconstruct 0x23a1670";
}
// XP2 pending 0x23a1680
bool GameEffects::Effects::AdjustAccumulatingBonus::Remove(GameEffects::PlayerReference object) {
    /* XP2 assembly
    0x23a1680: mov    al,0x1
    0x23a1682: ret
    */
    throw "TODO: reconstruct 0x23a1680";
}
#endif // XP2 scaffold
