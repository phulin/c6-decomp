
#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaFlatEarther
// XP2 pending 0x2438900
GameEffects::Effects::DiplomacyAgendaFlatEarther::~DiplomacyAgendaFlatEarther() {
    /* XP2 assembly
    0x2438900: push   rbx
    0x2438901: mov    rbx,rdi
    0x2438904: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2438909: mov    rdi,rbx
    0x243890c: pop    rbx
    0x243890d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2438900";
}
// XP2 pending 0x2619b80
GameEffects::Effects::DiplomacyAgendaFlatEarther::DiplomacyAgendaFlatEarther() {
    /* XP2 assembly
    0x2619b80: push   rbx
    0x2619b81: mov    rbx,rdi
    0x2619b84: call   1f6ef40 <GameEffects::Effects::DiplomacySimpleEffect::DiplomacySimpleEffect()@plt>
    0x2619b89: mov    rax,QWORD PTR [rip+0x14ecec8]        # 3b06a58 <vtable for GameEffects::Effects::DiplomacyAgendaFlatEarther+0xa8820>
    0x2619b90: add    rax,0x10
    0x2619b94: mov    QWORD PTR [rbx],rax
    0x2619b97: pop    rbx
    0x2619b98: ret
    */
    throw "TODO: reconstruct 0x2619b80";
}
// XP2 pending 0x23da5c0
const char * GameEffects::Effects::DiplomacyAgendaFlatEarther::GetTypeName() {
    /* XP2 assembly
    0x23da5c0: lea    rax,[rip+0xac9c9c]        # 2ea4263 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xeb33>
    0x23da5c7: ret
    */
    throw "TODO: reconstruct 0x23da5c0";
}
// XP2 pending 0x23da5d0
void GameEffects::Effects::DiplomacyAgendaFlatEarther::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23da5d0: ret
    */
    throw "TODO: reconstruct 0x23da5d0";
}
// XP2 pending 0x23da750
bool GameEffects::Effects::DiplomacyAgendaFlatEarther::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x23da750: push   rbp
    0x23da751: push   r15
    0x23da753: push   r14
    0x23da755: push   r13
    0x23da757: push   r12
    0x23da759: push   rbx
    0x23da75a: sub    rsp,0x18
    0x23da75e: mov    r14d,edx
    0x23da761: mov    r13,rsi
    0x23da764: mov    rbx,rdi
    0x23da767: mov    rdi,QWORD PTR [r13+0x0]
    0x23da76b: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x23da770: xor    ebp,ebp
    0x23da772: test   al,al
    0x23da774: je     23da87c
    0x23da77a: mov    rdi,QWORD PTR [r13+0x0]
    0x23da77e: call   1ea4060 <GameCore::Player::Instance::HasCircumnavigatedWorld() const@plt>
    0x23da783: xor    ebp,ebp
    0x23da785: test   al,al
    0x23da787: je     23da78c
    0x23da789: mov    ebp,DWORD PTR [rbx+0x7c]
    0x23da78c: mov    QWORD PTR [rsp+0x8],rbx
    0x23da791: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x23da796: mov    rbx,rax
    0x23da799: lea    rdi,[rip+0xac9b31]        # 2ea42d1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xeba1>
    0x23da7a0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x23da7a5: mov    rdi,rbx
    0x23da7a8: mov    esi,eax
    0x23da7aa: call   1e008d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::Find(unsigned int) const@plt>
    0x23da7af: mov    rbx,rax
    0x23da7b2: test   rbx,rbx
    0x23da7b5: je     23da877
    0x23da7bb: mov    DWORD PTR [rsp+0x14],r14d
    0x23da7c0: mov    rdi,QWORD PTR [r13+0x0]
    0x23da7c4: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x23da7c9: mov    r12,rax
    0x23da7cc: mov    rdi,rbx
    0x23da7cf: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x23da7d4: xor    r15d,r15d
    0x23da7d7: xor    edx,edx
    0x23da7d9: xor    ecx,ecx
    0x23da7db: mov    rdi,r12
    0x23da7de: mov    esi,eax
    0x23da7e0: call   1e72460 <GameCore::Player::Districts::GetNumDistrictsOfType(GameCore::DistrictTypes, bool, bool) const@plt>
    0x23da7e5: mov    r12d,eax
    0x23da7e8: mov    rax,QWORD PTR [rsp+0x8]
    0x23da7ed: imul   r12d,DWORD PTR [rax+0x80]
    0x23da7f5: add    r12d,ebp
    0x23da7f8: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x23da7fd: mov    rbx,rax
    0x23da800: mov    rdi,rbx
    0x23da803: call   1e14930 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::begin() const@plt>
    0x23da808: mov    rbp,rax
    0x23da80b: mov    rdi,rbx
    0x23da80e: call   1e2c7e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::end() const@plt>
    0x23da813: mov    rbx,rax
    0x23da816: cmp    rbp,rbx
    0x23da819: je     23da858
    0x23da81b: xor    r15d,r15d
    0x23da81e: xchg   ax,ax
    0x23da820: mov    rdi,QWORD PTR [rbp+0x0]
    0x23da824: call   1e84ee0 <GameCore::Definition::Project::IsSpaceRace() const@plt>
    0x23da829: test   al,al
    0x23da82b: je     23da84f
    0x23da82d: mov    rdi,QWORD PTR [r13+0x0]
    0x23da831: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23da836: mov    r14,rax
    0x23da839: mov    rdi,QWORD PTR [rbp+0x0]
    0x23da83d: call   1e54a70 <GameCore::Definition::Project::GetCollectionIndex() const@plt>
    0x23da842: mov    rdi,r14
    0x23da845: mov    esi,eax
    0x23da847: call   1f46820 <GameCore::Player::Stats::GetNumProjectsAdvanced(GameCore::ProjectTypes) const@plt>
    0x23da84c: add    r15d,eax
    0x23da84f: add    rbp,0x8
    0x23da853: cmp    rbx,rbp
    0x23da856: jne    23da820
    0x23da858: mov    rbx,QWORD PTR [rsp+0x8]
    0x23da85d: imul   r15d,DWORD PTR [rbx+0x84]
    0x23da865: add    r12d,r15d
    0x23da868: mov    ebp,r12d
    0x23da86b: mov    r14d,DWORD PTR [rsp+0x14]
    0x23da870: jne    23da87c
    0x23da872: mov    ebp,DWORD PTR [rbx+0x78]
    0x23da875: jmp    23da87c
    0x23da877: mov    rbx,QWORD PTR [rsp+0x8]
    0x23da87c: mov    rdi,rbx
    0x23da87f: mov    esi,ebp
    0x23da881: call   1e8af70 <GameEffects::Effects::DiplomacyBaseEffect::SetModifierValue(int)@plt>
    0x23da886: mov    rdi,rbx
    0x23da889: mov    rsi,r13
    0x23da88c: mov    edx,r14d
    0x23da88f: call   1f1e1b0 <GameEffects::Effects::DiplomacySimpleEffect::Apply(GameCore::Player::Instance* const&, int)@plt>
    0x23da894: mov    al,0x1
    0x23da896: add    rsp,0x18
    0x23da89a: pop    rbx
    0x23da89b: pop    r12
    0x23da89d: pop    r13
    0x23da89f: pop    r14
    0x23da8a1: pop    r15
    0x23da8a3: pop    rbp
    0x23da8a4: ret
    */
    throw "TODO: reconstruct 0x23da750";
}
// XP2 pending 0x23da8b0
bool GameEffects::Effects::DiplomacyAgendaFlatEarther::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x23da8b0: mov    al,0x1
    0x23da8b2: ret
    */
    throw "TODO: reconstruct 0x23da8b0";
}
// XP2 pending 0x2438920
const char * GameEffects::Effects::DiplomacyAgendaFlatEarther::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2438920: lea    rax,[rip+0xa6d411]        # 2ea5d38 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x10608>
    0x2438927: ret
    */
    throw "TODO: reconstruct 0x2438920";
}
// XP2 pending 0x23da5e0
bool GameEffects::Effects::DiplomacyAgendaFlatEarther::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x23da5e0: push   rbx
    0x23da5e1: sub    rsp,0x70
    0x23da5e5: mov    rbx,rdi
    0x23da5e8: lea    rdi,[rsp+0x10]
    0x23da5ed: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x23da5f2: lea    rsi,[rip+0xabfc5b]        # 2e9a254 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4b24>
    0x23da5f9: lea    rdi,[rsp+0x60]
    0x23da5fe: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23da603: mov    rdi,rsp
    0x23da606: mov    esi,0x8
    0x23da60b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23da610: mov    rdx,QWORD PTR [rsp+0x60]
    0x23da615: mov    rcx,QWORD PTR [rsp+0x68]
    0x23da61a: lea    rdi,[rsp+0x8]
    0x23da61f: lea    rsi,[rsp+0x10]
    0x23da624: mov    r8,rsp
    0x23da627: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23da62c: lea    rdi,[rsp+0x8]
    0x23da631: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23da636: mov    DWORD PTR [rbx+0x78],eax
    0x23da639: lea    rsi,[rip+0xac9c48]        # 2ea4288 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xeb58>
    0x23da640: lea    rdi,[rsp+0x50]
    0x23da645: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23da64a: mov    rdi,rsp
    0x23da64d: mov    esi,0xfffffffe
    0x23da652: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23da657: mov    rdx,QWORD PTR [rsp+0x50]
    0x23da65c: mov    rcx,QWORD PTR [rsp+0x58]
    0x23da661: lea    rdi,[rsp+0x8]
    0x23da666: lea    rsi,[rsp+0x10]
    0x23da66b: mov    r8,rsp
    0x23da66e: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23da673: lea    rdi,[rsp+0x8]
    0x23da678: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23da67d: mov    DWORD PTR [rbx+0x7c],eax
    0x23da680: lea    rsi,[rip+0xac9c1d]        # 2ea42a4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xeb74>
    0x23da687: lea    rdi,[rsp+0x40]
    0x23da68c: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23da691: mov    rdi,rsp
    0x23da694: mov    esi,0xffffffff
    0x23da699: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23da69e: mov    rdx,QWORD PTR [rsp+0x40]
    0x23da6a3: mov    rcx,QWORD PTR [rsp+0x48]
    0x23da6a8: lea    rdi,[rsp+0x8]
    0x23da6ad: lea    rsi,[rsp+0x10]
    0x23da6b2: mov    r8,rsp
    0x23da6b5: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23da6ba: lea    rdi,[rsp+0x8]
    0x23da6bf: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23da6c4: mov    DWORD PTR [rbx+0x80],eax
    0x23da6ca: lea    rsi,[rip+0xac9be8]        # 2ea42b9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xeb89>
    0x23da6d1: lea    rdi,[rsp+0x30]
    0x23da6d6: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23da6db: mov    rdi,rsp
    0x23da6de: mov    esi,0xffffffff
    0x23da6e3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23da6e8: mov    rdx,QWORD PTR [rsp+0x30]
    0x23da6ed: mov    rcx,QWORD PTR [rsp+0x38]
    0x23da6f2: lea    rdi,[rsp+0x8]
    0x23da6f7: lea    rsi,[rsp+0x10]
    0x23da6fc: mov    r8,rsp
    0x23da6ff: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23da704: lea    rdi,[rsp+0x8]
    0x23da709: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23da70e: mov    DWORD PTR [rbx+0x84],eax
    0x23da714: lea    rdi,[rsp+0x10]
    0x23da719: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23da71e: mov    al,0x1
    0x23da720: add    rsp,0x70
    0x23da724: pop    rbx
    0x23da725: ret
    0x23da726: jmp    23da734
    0x23da728: jmp    23da734
    0x23da72a: jmp    23da734
    0x23da72c: jmp    23da734
    0x23da72e: jmp    23da734
    0x23da730: jmp    23da734
    0x23da732: jmp    23da734
    0x23da734: mov    rbx,rax
    0x23da737: lea    rdi,[rsp+0x10]
    0x23da73c: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23da741: mov    rdi,rbx
    0x23da744: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23da5e0";
}
#endif // XP2 scaffold
