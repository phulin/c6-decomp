
#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaHorseLord
// XP2 pending 0x2438930
GameEffects::Effects::DiplomacyAgendaHorseLord::~DiplomacyAgendaHorseLord() {
    /* XP2 assembly
    0x2438930: push   rbx
    0x2438931: mov    rbx,rdi
    0x2438934: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2438939: mov    rdi,rbx
    0x243893c: pop    rbx
    0x243893d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2438930";
}
// XP2 pending 0x261a150
GameEffects::Effects::DiplomacyAgendaHorseLord::DiplomacyAgendaHorseLord() {
    /* XP2 assembly
    0x261a150: push   rbx
    0x261a151: mov    rbx,rdi
    0x261a154: call   1f6ef40 <GameEffects::Effects::DiplomacySimpleEffect::DiplomacySimpleEffect()@plt>
    0x261a159: mov    rax,QWORD PTR [rip+0x14fcfa0]        # 3b17100 <vtable for GameEffects::Effects::DiplomacyAgendaHorseLord+0xb8e08>
    0x261a160: add    rax,0x10
    0x261a164: mov    QWORD PTR [rbx],rax
    0x261a167: pop    rbx
    0x261a168: ret
    */
    throw "TODO: reconstruct 0x261a150";
}
// XP2 pending 0x23da8c0
const char * GameEffects::Effects::DiplomacyAgendaHorseLord::GetTypeName() {
    /* XP2 assembly
    0x23da8c0: lea    rax,[rip+0xac9a1d]        # 2ea42e4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xebb4>
    0x23da8c7: ret
    */
    throw "TODO: reconstruct 0x23da8c0";
}
// XP2 pending 0x23da8d0
void GameEffects::Effects::DiplomacyAgendaHorseLord::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23da8d0: ret
    */
    throw "TODO: reconstruct 0x23da8d0";
}
// XP2 pending 0x23daaf0
bool GameEffects::Effects::DiplomacyAgendaHorseLord::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x23daaf0: push   rbp
    0x23daaf1: push   r15
    0x23daaf3: push   r14
    0x23daaf5: push   r13
    0x23daaf7: push   r12
    0x23daaf9: push   rbx
    0x23daafa: push   rax
    0x23daafb: mov    r14d,edx
    0x23daafe: mov    r15,rsi
    0x23dab01: mov    r13,rdi
    0x23dab04: cmp    DWORD PTR [r13+0x78],0xffffffff
    0x23dab09: je     23dac57
    0x23dab0f: mov    rdi,r13
    0x23dab12: call   1e33f80 <GameEffects::Effects::DiplomacyBaseEffect::GetOwner() const@plt>
    0x23dab17: mov    rdi,rax
    0x23dab1a: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23dab1f: mov    esi,DWORD PTR [r13+0x78]
    0x23dab23: mov    rdi,rax
    0x23dab26: call   1e6a4c0 <GameCore::Player::Stats::GetNumUnitsOfPromotionClass(GameCore::UnitPromotionClassTypes) const@plt>
    0x23dab2b: mov    ebp,eax
    0x23dab2d: cmp    DWORD PTR [r13+0x7c],0xffffffff
    0x23dab32: je     23dab52
    0x23dab34: mov    rdi,r13
    0x23dab37: call   1e33f80 <GameEffects::Effects::DiplomacyBaseEffect::GetOwner() const@plt>
    0x23dab3c: mov    rdi,rax
    0x23dab3f: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23dab44: mov    esi,DWORD PTR [r13+0x7c]
    0x23dab48: mov    rdi,rax
    0x23dab4b: call   1e6a4c0 <GameCore::Player::Stats::GetNumUnitsOfPromotionClass(GameCore::UnitPromotionClassTypes) const@plt>
    0x23dab50: add    ebp,eax
    0x23dab52: xor    ebx,ebx
    0x23dab54: test   ebp,ebp
    0x23dab56: je     23dac7c
    0x23dab5c: mov    rdi,QWORD PTR [r15]
    0x23dab5f: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x23dab64: test   al,al
    0x23dab66: je     23dac62
    0x23dab6c: mov    rdi,QWORD PTR [r15]
    0x23dab6f: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23dab74: mov    esi,DWORD PTR [r13+0x78]
    0x23dab78: mov    rdi,rax
    0x23dab7b: call   1e6a4c0 <GameCore::Player::Stats::GetNumUnitsOfPromotionClass(GameCore::UnitPromotionClassTypes) const@plt>
    0x23dab80: mov    ebx,eax
    0x23dab82: cmp    DWORD PTR [r13+0x7c],0xffffffff
    0x23dab87: je     23dab9f
    0x23dab89: mov    rdi,QWORD PTR [r15]
    0x23dab8c: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23dab91: mov    esi,DWORD PTR [r13+0x7c]
    0x23dab95: mov    rdi,rax
    0x23dab98: call   1e6a4c0 <GameCore::Player::Stats::GetNumUnitsOfPromotionClass(GameCore::UnitPromotionClassTypes) const@plt>
    0x23dab9d: add    ebx,eax
    0x23dab9f: test   ebx,ebx
    0x23daba1: je     23dac5b
    0x23daba7: mov    DWORD PTR [rsp+0x4],r14d
    0x23dabac: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x23dabb1: mov    rdi,rax
    0x23dabb4: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x23dabb9: mov    rbp,rax
    0x23dabbc: mov    rdi,rbp
    0x23dabbf: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x23dabc4: mov    rbx,rax
    0x23dabc7: mov    rdi,rbp
    0x23dabca: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x23dabcf: mov    r12,rax
    0x23dabd2: cmp    rbx,r12
    0x23dabd5: je     23dac49
    0x23dabd7: nop    WORD PTR [rax+rax*1+0x0]
    0x23dabe0: mov    rbp,QWORD PTR [rbx]
    0x23dabe3: mov    rdi,rbp
    0x23dabe6: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23dabeb: mov    r14d,eax
    0x23dabee: mov    rdi,QWORD PTR [r15]
    0x23dabf1: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23dabf6: cmp    r14d,eax
    0x23dabf9: je     23dac40
    0x23dabfb: mov    rdi,rbp
    0x23dabfe: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x23dac03: test   al,al
    0x23dac05: je     23dac40
    0x23dac07: mov    rdi,rbp
    0x23dac0a: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23dac0f: mov    esi,DWORD PTR [r13+0x78]
    0x23dac13: mov    rdi,rax
    0x23dac16: call   1e6a4c0 <GameCore::Player::Stats::GetNumUnitsOfPromotionClass(GameCore::UnitPromotionClassTypes) const@plt>
    0x23dac1b: cmp    DWORD PTR [r13+0x7c],0xffffffff
    0x23dac20: je     23dac40
    0x23dac22: mov    rdi,rbp
    0x23dac25: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23dac2a: mov    esi,DWORD PTR [r13+0x7c]
    0x23dac2e: mov    rdi,rax
    0x23dac31: call   1e6a4c0 <GameCore::Player::Stats::GetNumUnitsOfPromotionClass(GameCore::UnitPromotionClassTypes) const@plt>
    0x23dac36: cs nop WORD PTR [rax+rax*1+0x0]
    0x23dac40: add    rbx,0x8
    0x23dac44: cmp    r12,rbx
    0x23dac47: jne    23dabe0
    0x23dac49: mov    ebx,DWORD PTR [r13+0x88]
    0x23dac50: mov    r14d,DWORD PTR [rsp+0x4]
    0x23dac55: jmp    23dac62
    0x23dac57: xor    ebx,ebx
    0x23dac59: jmp    23dac7c
    0x23dac5b: mov    ebx,DWORD PTR [r13+0x8c]
    0x23dac62: mov    rdi,r13
    0x23dac65: mov    esi,ebx
    0x23dac67: call   1e8af70 <GameEffects::Effects::DiplomacyBaseEffect::SetModifierValue(int)@plt>
    0x23dac6c: mov    rdi,r13
    0x23dac6f: mov    rsi,r15
    0x23dac72: mov    edx,r14d
    0x23dac75: call   1f1e1b0 <GameEffects::Effects::DiplomacySimpleEffect::Apply(GameCore::Player::Instance* const&, int)@plt>
    0x23dac7a: mov    bl,0x1
    0x23dac7c: mov    eax,ebx
    0x23dac7e: add    rsp,0x8
    0x23dac82: pop    rbx
    0x23dac83: pop    r12
    0x23dac85: pop    r13
    0x23dac87: pop    r14
    0x23dac89: pop    r15
    0x23dac8b: pop    rbp
    0x23dac8c: ret
    */
    throw "TODO: reconstruct 0x23daaf0";
}
// XP2 pending 0x23dac90
bool GameEffects::Effects::DiplomacyAgendaHorseLord::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x23dac90: mov    al,0x1
    0x23dac92: ret
    */
    throw "TODO: reconstruct 0x23dac90";
}
// XP2 pending 0x2438950
const char * GameEffects::Effects::DiplomacyAgendaHorseLord::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2438950: lea    rax,[rip+0xa6d40b]        # 2ea5d62 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x10632>
    0x2438957: ret
    */
    throw "TODO: reconstruct 0x2438950";
}
// XP2 pending 0x23da8e0
bool GameEffects::Effects::DiplomacyAgendaHorseLord::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x23da8e0: push   rbx
    0x23da8e1: sub    rsp,0x90
    0x23da8e8: mov    rbx,rdi
    0x23da8eb: lea    rdi,[rsp+0x10]
    0x23da8f0: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x23da8f5: lea    rsi,[rip+0xac9a0b]        # 2ea4307 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xebd7>
    0x23da8fc: lea    rdi,[rsp+0x80]
    0x23da904: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23da909: call   1f1f8f0 <GameCore::Definitions::GetUnitPromotionClassDefinitions()@plt>
    0x23da90e: mov    rsi,QWORD PTR [rsp+0x80]
    0x23da916: mov    rdx,QWORD PTR [rsp+0x88]
    0x23da91e: lea    rdi,[rsp+0x10]
    0x23da923: mov    r8d,0xffffffff
    0x23da929: mov    rcx,rax
    0x23da92c: call   1e1bbf0 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> const&, unsigned int) const@plt>
    0x23da931: mov    DWORD PTR [rbx+0x78],eax
    0x23da934: lea    rsi,[rip+0xac99dc]        # 2ea4317 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xebe7>
    0x23da93b: lea    rdi,[rsp+0x70]
    0x23da940: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23da945: call   1f1f8f0 <GameCore::Definitions::GetUnitPromotionClassDefinitions()@plt>
    0x23da94a: mov    rsi,QWORD PTR [rsp+0x70]
    0x23da94f: mov    rdx,QWORD PTR [rsp+0x78]
    0x23da954: lea    rdi,[rsp+0x10]
    0x23da959: mov    r8d,0xffffffff
    0x23da95f: mov    rcx,rax
    0x23da962: call   1e1bbf0 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> const&, unsigned int) const@plt>
    0x23da967: mov    DWORD PTR [rbx+0x7c],eax
    0x23da96a: lea    rsi,[rip+0xabf8c4]        # 2e9a235 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4b05>
    0x23da971: lea    rdi,[rsp+0x60]
    0x23da976: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23da97b: mov    rdi,rsp
    0x23da97e: mov    esi,0x46
    0x23da983: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23da988: mov    rdx,QWORD PTR [rsp+0x60]
    0x23da98d: mov    rcx,QWORD PTR [rsp+0x68]
    0x23da992: lea    rdi,[rsp+0x8]
    0x23da997: lea    rsi,[rsp+0x10]
    0x23da99c: mov    r8,rsp
    0x23da99f: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23da9a4: lea    rdi,[rsp+0x8]
    0x23da9a9: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23da9ae: cvtsi2ss xmm0,eax
    0x23da9b2: mulss  xmm0,DWORD PTR [rip+0xa231ca]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x23da9ba: movss  DWORD PTR [rbx+0x80],xmm0
    0x23da9c2: lea    rsi,[rip+0xabf87a]        # 2e9a243 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4b13>
    0x23da9c9: lea    rdi,[rsp+0x50]
    0x23da9ce: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23da9d3: mov    rdi,rsp
    0x23da9d6: mov    esi,0x1e
    0x23da9db: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23da9e0: mov    rdx,QWORD PTR [rsp+0x50]
    0x23da9e5: mov    rcx,QWORD PTR [rsp+0x58]
    0x23da9ea: lea    rdi,[rsp+0x8]
    0x23da9ef: lea    rsi,[rsp+0x10]
    0x23da9f4: mov    r8,rsp
    0x23da9f7: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23da9fc: lea    rdi,[rsp+0x8]
    0x23daa01: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23daa06: xorps  xmm0,xmm0
    0x23daa09: cvtsi2ss xmm0,eax
    0x23daa0d: mulss  xmm0,DWORD PTR [rip+0xa2316f]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x23daa15: movss  DWORD PTR [rbx+0x84],xmm0
    0x23daa1d: lea    rsi,[rip+0xabf830]        # 2e9a254 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4b24>
    0x23daa24: lea    rdi,[rsp+0x40]
    0x23daa29: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23daa2e: mov    rdi,rsp
    0x23daa31: mov    esi,0x6
    0x23daa36: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23daa3b: mov    rdx,QWORD PTR [rsp+0x40]
    0x23daa40: mov    rcx,QWORD PTR [rsp+0x48]
    0x23daa45: lea    rdi,[rsp+0x8]
    0x23daa4a: lea    rsi,[rsp+0x10]
    0x23daa4f: mov    r8,rsp
    0x23daa52: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23daa57: lea    rdi,[rsp+0x8]
    0x23daa5c: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23daa61: mov    DWORD PTR [rbx+0x88],eax
    0x23daa67: lea    rsi,[rip+0xabf7f9]        # 2e9a267 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4b37>
    0x23daa6e: lea    rdi,[rsp+0x30]
    0x23daa73: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23daa78: mov    rdi,rsp
    0x23daa7b: mov    esi,0xfffffff9
    0x23daa80: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23daa85: mov    rdx,QWORD PTR [rsp+0x30]
    0x23daa8a: mov    rcx,QWORD PTR [rsp+0x38]
    0x23daa8f: lea    rdi,[rsp+0x8]
    0x23daa94: lea    rsi,[rsp+0x10]
    0x23daa99: mov    r8,rsp
    0x23daa9c: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23daaa1: lea    rdi,[rsp+0x8]
    0x23daaa6: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23daaab: mov    DWORD PTR [rbx+0x8c],eax
    0x23daab1: lea    rdi,[rsp+0x10]
    0x23daab6: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23daabb: mov    al,0x1
    0x23daabd: add    rsp,0x90
    0x23daac4: pop    rbx
    0x23daac5: ret
    0x23daac6: jmp    23daad6
    0x23daac8: jmp    23daad6
    0x23daaca: jmp    23daad6
    0x23daacc: jmp    23daad6
    0x23daace: jmp    23daad6
    0x23daad0: jmp    23daad6
    0x23daad2: jmp    23daad6
    0x23daad4: jmp    23daad6
    0x23daad6: mov    rbx,rax
    0x23daad9: lea    rdi,[rsp+0x10]
    0x23daade: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23daae3: mov    rdi,rbx
    0x23daae6: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23da8e0";
}
#endif // XP2 scaffold
