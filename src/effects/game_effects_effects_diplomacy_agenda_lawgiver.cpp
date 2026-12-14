
#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaLawgiver
// XP2 pending 0x2438990
GameEffects::Effects::DiplomacyAgendaLawgiver::~DiplomacyAgendaLawgiver() {
    /* XP2 assembly
    0x2438990: push   rbx
    0x2438991: mov    rbx,rdi
    0x2438994: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2438999: mov    rdi,rbx
    0x243899c: pop    rbx
    0x243899d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2438990";
}
// XP2 pending 0x261acf0
GameEffects::Effects::DiplomacyAgendaLawgiver::DiplomacyAgendaLawgiver() {
    /* XP2 assembly
    0x261acf0: push   rbx
    0x261acf1: mov    rbx,rdi
    0x261acf4: call   1f6ef40 <GameEffects::Effects::DiplomacySimpleEffect::DiplomacySimpleEffect()@plt>
    0x261acf9: mov    rax,QWORD PTR [rip+0x14ee780]        # 3b09480 <vtable for GameEffects::Effects::DiplomacyAgendaLawgiver+0xab008>
    0x261ad00: add    rax,0x10
    0x261ad04: mov    QWORD PTR [rbx],rax
    0x261ad07: pop    rbx
    0x261ad08: ret
    */
    throw "TODO: reconstruct 0x261acf0";
}
// XP2 pending 0x23db3d0
const char * GameEffects::Effects::DiplomacyAgendaLawgiver::GetTypeName() {
    /* XP2 assembly
    0x23db3d0: lea    rax,[rip+0xac8f76]        # 2ea434d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xec1d>
    0x23db3d7: ret
    */
    throw "TODO: reconstruct 0x23db3d0";
}
// XP2 pending 0x23db3e0
void GameEffects::Effects::DiplomacyAgendaLawgiver::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23db3e0: ret
    */
    throw "TODO: reconstruct 0x23db3e0";
}
// XP2 pending 0x23db5d0
bool GameEffects::Effects::DiplomacyAgendaLawgiver::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x23db5d0: push   rbp
    0x23db5d1: push   r15
    0x23db5d3: push   r14
    0x23db5d5: push   r13
    0x23db5d7: push   r12
    0x23db5d9: push   rbx
    0x23db5da: sub    rsp,0x28
    0x23db5de: mov    r15d,edx
    0x23db5e1: mov    rbx,rsi
    0x23db5e4: mov    r12,rdi
    0x23db5e7: mov    rdi,QWORD PTR [rbx]
    0x23db5ea: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x23db5ef: xor    r13d,r13d
    0x23db5f2: test   al,al
    0x23db5f4: je     23db762
    0x23db5fa: mov    rdi,r12
    0x23db5fd: call   1e33f80 <GameEffects::Effects::DiplomacyBaseEffect::GetOwner() const@plt>
    0x23db602: mov    QWORD PTR [rsp+0x20],rax
    0x23db607: lea    rsi,[rsp+0x20]
    0x23db60c: mov    rdi,r12
    0x23db60f: call   1e2f930 <GameEffects::Effects::DiplomacyAgendaLawgiver::ComputeLawgiverStatus(GameCore::Player::Instance* const&)@plt>
    0x23db614: mov    rdi,r12
    0x23db617: mov    rsi,rbx
    0x23db61a: call   1e2f930 <GameEffects::Effects::DiplomacyAgendaLawgiver::ComputeLawgiverStatus(GameCore::Player::Instance* const&)@plt>
    0x23db61f: mov    DWORD PTR [rsp+0x1c],eax
    0x23db623: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x23db628: mov    rdi,rax
    0x23db62b: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x23db630: mov    r14,rax
    0x23db633: mov    rdi,r14
    0x23db636: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x23db63b: mov    rbp,rax
    0x23db63e: mov    rdi,r14
    0x23db641: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x23db646: mov    r14,rax
    0x23db649: cmp    rbp,r14
    0x23db64c: je     23db762
    0x23db652: mov    QWORD PTR [rsp+0x10],r12
    0x23db657: mov    DWORD PTR [rsp+0xc],r15d
    0x23db65c: mov    r13d,0x1
    0x23db662: mov    DWORD PTR [rsp+0x18],0x1
    0x23db66a: nop    WORD PTR [rax+rax*1+0x0]
    0x23db670: mov    r15,QWORD PTR [rbp+0x0]
    0x23db674: mov    QWORD PTR [rsp+0x20],r15
    0x23db679: mov    rdi,r15
    0x23db67c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23db681: mov    r12d,eax
    0x23db684: mov    rdi,QWORD PTR [rbx]
    0x23db687: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23db68c: cmp    r12d,eax
    0x23db68f: je     23db6bd
    0x23db691: mov    rdi,r15
    0x23db694: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x23db699: test   al,al
    0x23db69b: je     23db6bd
    0x23db69d: add    r13d,0x1
    0x23db6a1: mov    rdi,QWORD PTR [rsp+0x10]
    0x23db6a6: lea    rsi,[rsp+0x20]
    0x23db6ab: call   1e2f930 <GameEffects::Effects::DiplomacyAgendaLawgiver::ComputeLawgiverStatus(GameCore::Player::Instance* const&)@plt>
    0x23db6b0: xor    ecx,ecx
    0x23db6b2: cmp    eax,DWORD PTR [rsp+0x1c]
    0x23db6b6: setg   cl
    0x23db6b9: add    DWORD PTR [rsp+0x18],ecx
    0x23db6bd: add    rbp,0x8
    0x23db6c1: cmp    r14,rbp
    0x23db6c4: jne    23db670
    0x23db6c6: cmp    r13d,0x1
    0x23db6ca: jle    23db73a
    0x23db6cc: movss  xmm0,DWORD PTR [rip+0xa1f598]        # 2dfac6c <_fini+0xc98>
    0x23db6d4: movaps xmm2,xmm0
    0x23db6d7: mov    r12,QWORD PTR [rsp+0x10]
    0x23db6dc: subss  xmm2,DWORD PTR [r12+0x78]
    0x23db6e3: cvtsi2ss xmm1,r13d
    0x23db6e8: mulss  xmm2,xmm1
    0x23db6ec: cvttss2si eax,xmm2
    0x23db6f0: test   eax,eax
    0x23db6f2: mov    ecx,0x1
    0x23db6f7: cmovg  ecx,eax
    0x23db6fa: mov    eax,DWORD PTR [rsp+0x18]
    0x23db6fe: cmp    eax,ecx
    0x23db700: jle    23db749
    0x23db702: cmp    DWORD PTR [rsp+0x1c],0x63
    0x23db707: mov    r13d,0x0
    0x23db70d: jg     23db758
    0x23db70f: xorps  xmm2,xmm2
    0x23db712: cvtsi2ss xmm2,eax
    0x23db716: mov    r12,QWORD PTR [rsp+0x10]
    0x23db71b: subss  xmm0,DWORD PTR [r12+0x7c]
    0x23db722: mulss  xmm0,xmm1
    0x23db726: ucomiss xmm2,xmm0
    0x23db729: mov    r15d,DWORD PTR [rsp+0xc]
    0x23db72e: jb     23db762
    0x23db730: mov    r13d,DWORD PTR [r12+0x84]
    0x23db738: jmp    23db762
    0x23db73a: mov    r15d,DWORD PTR [rsp+0xc]
    0x23db73f: mov    r12,QWORD PTR [rsp+0x10]
    0x23db744: xor    r13d,r13d
    0x23db747: jmp    23db762
    0x23db749: mov    r13d,DWORD PTR [r12+0x80]
    0x23db751: mov    r15d,DWORD PTR [rsp+0xc]
    0x23db756: jmp    23db762
    0x23db758: mov    r15d,DWORD PTR [rsp+0xc]
    0x23db75d: mov    r12,QWORD PTR [rsp+0x10]
    0x23db762: mov    rdi,r12
    0x23db765: mov    esi,r13d
    0x23db768: call   1e8af70 <GameEffects::Effects::DiplomacyBaseEffect::SetModifierValue(int)@plt>
    0x23db76d: mov    rdi,r12
    0x23db770: mov    rsi,rbx
    0x23db773: mov    edx,r15d
    0x23db776: call   1f1e1b0 <GameEffects::Effects::DiplomacySimpleEffect::Apply(GameCore::Player::Instance* const&, int)@plt>
    0x23db77b: mov    al,0x1
    0x23db77d: add    rsp,0x28
    0x23db781: pop    rbx
    0x23db782: pop    r12
    0x23db784: pop    r13
    0x23db786: pop    r14
    0x23db788: pop    r15
    0x23db78a: pop    rbp
    0x23db78b: ret
    */
    throw "TODO: reconstruct 0x23db5d0";
}
// XP2 pending 0x23db8e0
bool GameEffects::Effects::DiplomacyAgendaLawgiver::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x23db8e0: mov    al,0x1
    0x23db8e2: ret
    */
    throw "TODO: reconstruct 0x23db8e0";
}
// XP2 pending 0x24389b0
const char * GameEffects::Effects::DiplomacyAgendaLawgiver::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x24389b0: lea    rax,[rip+0xa6d3fe]        # 2ea5db5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x10685>
    0x24389b7: ret
    */
    throw "TODO: reconstruct 0x24389b0";
}
// XP2 pending 0x23db3f0
bool GameEffects::Effects::DiplomacyAgendaLawgiver::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x23db3f0: push   rbx
    0x23db3f1: sub    rsp,0x80
    0x23db3f8: mov    rbx,rdi
    0x23db3fb: lea    rdi,[rsp+0x10]
    0x23db400: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x23db405: lea    rsi,[rip+0xabee29]        # 2e9a235 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4b05>
    0x23db40c: lea    rdi,[rsp+0x70]
    0x23db411: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23db416: mov    rdi,rsp
    0x23db419: mov    esi,0x46
    0x23db41e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23db423: mov    rdx,QWORD PTR [rsp+0x70]
    0x23db428: mov    rcx,QWORD PTR [rsp+0x78]
    0x23db42d: lea    rdi,[rsp+0x8]
    0x23db432: lea    rsi,[rsp+0x10]
    0x23db437: mov    r8,rsp
    0x23db43a: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23db43f: lea    rdi,[rsp+0x8]
    0x23db444: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23db449: cvtsi2ss xmm0,eax
    0x23db44d: mulss  xmm0,DWORD PTR [rip+0xa2272f]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x23db455: movss  DWORD PTR [rbx+0x78],xmm0
    0x23db45a: lea    rsi,[rip+0xabede2]        # 2e9a243 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4b13>
    0x23db461: lea    rdi,[rsp+0x60]
    0x23db466: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23db46b: mov    rdi,rsp
    0x23db46e: mov    esi,0x1e
    0x23db473: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23db478: mov    rdx,QWORD PTR [rsp+0x60]
    0x23db47d: mov    rcx,QWORD PTR [rsp+0x68]
    0x23db482: lea    rdi,[rsp+0x8]
    0x23db487: lea    rsi,[rsp+0x10]
    0x23db48c: mov    r8,rsp
    0x23db48f: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23db494: lea    rdi,[rsp+0x8]
    0x23db499: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23db49e: xorps  xmm0,xmm0
    0x23db4a1: cvtsi2ss xmm0,eax
    0x23db4a5: mulss  xmm0,DWORD PTR [rip+0xa226d7]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x23db4ad: movss  DWORD PTR [rbx+0x7c],xmm0
    0x23db4b2: lea    rsi,[rip+0xabed9b]        # 2e9a254 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4b24>
    0x23db4b9: lea    rdi,[rsp+0x50]
    0x23db4be: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23db4c3: mov    rdi,rsp
    0x23db4c6: mov    esi,0x8
    0x23db4cb: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23db4d0: mov    rdx,QWORD PTR [rsp+0x50]
    0x23db4d5: mov    rcx,QWORD PTR [rsp+0x58]
    0x23db4da: lea    rdi,[rsp+0x8]
    0x23db4df: lea    rsi,[rsp+0x10]
    0x23db4e4: mov    r8,rsp
    0x23db4e7: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23db4ec: lea    rdi,[rsp+0x8]
    0x23db4f1: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23db4f6: mov    DWORD PTR [rbx+0x80],eax
    0x23db4fc: lea    rsi,[rip+0xabed64]        # 2e9a267 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4b37>
    0x23db503: lea    rdi,[rsp+0x40]
    0x23db508: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23db50d: mov    rdi,rsp
    0x23db510: mov    esi,0xfffffff8
    0x23db515: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23db51a: mov    rdx,QWORD PTR [rsp+0x40]
    0x23db51f: mov    rcx,QWORD PTR [rsp+0x48]
    0x23db524: lea    rdi,[rsp+0x8]
    0x23db529: lea    rsi,[rsp+0x10]
    0x23db52e: mov    r8,rsp
    0x23db531: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23db536: lea    rdi,[rsp+0x8]
    0x23db53b: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23db540: mov    DWORD PTR [rbx+0x84],eax
    0x23db546: lea    rsi,[rip+0xac8e21]        # 2ea436e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xec3e>
    0x23db54d: lea    rdi,[rsp+0x30]
    0x23db552: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23db557: mov    rdi,rsp
    0x23db55a: mov    esi,0x32
    0x23db55f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23db564: mov    rdx,QWORD PTR [rsp+0x30]
    0x23db569: mov    rcx,QWORD PTR [rsp+0x38]
    0x23db56e: lea    rdi,[rsp+0x8]
    0x23db573: lea    rsi,[rsp+0x10]
    0x23db578: mov    r8,rsp
    0x23db57b: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23db580: lea    rdi,[rsp+0x8]
    0x23db585: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23db58a: mov    DWORD PTR [rbx+0x88],eax
    0x23db590: lea    rdi,[rsp+0x10]
    0x23db595: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23db59a: mov    al,0x1
    0x23db59c: add    rsp,0x80
    0x23db5a3: pop    rbx
    0x23db5a4: ret
    0x23db5a5: jmp    23db5b7
    0x23db5a7: jmp    23db5b7
    0x23db5a9: jmp    23db5b7
    0x23db5ab: jmp    23db5b7
    0x23db5ad: jmp    23db5b7
    0x23db5af: jmp    23db5b7
    0x23db5b1: jmp    23db5b7
    0x23db5b3: jmp    23db5b7
    0x23db5b5: jmp    23db5b7
    0x23db5b7: mov    rbx,rax
    0x23db5ba: lea    rdi,[rsp+0x10]
    0x23db5bf: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23db5c4: mov    rdi,rbx
    0x23db5c7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23db3f0";
}
// XP2 pending 0x23db790
int GameEffects::Effects::DiplomacyAgendaLawgiver::ComputeLawgiverStatus(const GameEffects::PlayerReference & object) {
    /* XP2 assembly
    0x23db790: push   rbp
    0x23db791: push   r15
    0x23db793: push   r14
    0x23db795: push   r13
    0x23db797: push   r12
    0x23db799: push   rbx
    0x23db79a: sub    rsp,0x28
    0x23db79e: mov    QWORD PTR [rsp+0x10],rdi
    0x23db7a3: mov    rdi,QWORD PTR [rsi]
    0x23db7a6: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x23db7ab: mov    rbx,rax
    0x23db7ae: mov    rdi,rbx
    0x23db7b1: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x23db7b6: mov    QWORD PTR [rsp+0x8],rax
    0x23db7bb: mov    rdi,rbx
    0x23db7be: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x23db7c3: mov    QWORD PTR [rsp],rax
    0x23db7c7: lea    rdi,[rsp+0x8]
    0x23db7cc: mov    rsi,rsp
    0x23db7cf: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x23db7d4: test   al,al
    0x23db7d6: je     23db8ca
    0x23db7dc: xor    ebp,ebp
    0x23db7de: lea    rbx,[rsp+0x8]
    0x23db7e3: xor    r12d,r12d
    0x23db7e6: cs nop WORD PTR [rax+rax*1+0x0]
    0x23db7f0: mov    r13d,ebp
    0x23db7f3: mov    r15,rbx
    0x23db7f6: mov    rdi,rbx
    0x23db7f9: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x23db7fe: mov    r14,rax
    0x23db801: mov    rdi,r14
    0x23db804: call   1f88fd0 <GameCore::City::Instance::GetCulturalIdentity() const@plt>
    0x23db809: lea    rbx,[rsp+0x18]
    0x23db80e: mov    rdi,rbx
    0x23db811: mov    rsi,rax
    0x23db814: call   1ec7fe0 <GameCore::City::CulturalIdentity::GetLoyalty() const@plt>
    0x23db819: mov    rdi,rbx
    0x23db81c: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23db821: mov    ebp,eax
    0x23db823: add    ebp,r13d
    0x23db826: mov    rdi,r14
    0x23db829: call   1e792a0 <GameCore::City::Instance::GetGrowth() const@plt>
    0x23db82e: mov    rdi,rax
    0x23db831: call   1fb9258 <GameCore::City::Growth::GetHappiness() const@plt>
    0x23db836: mov    ebx,eax
    0x23db838: call   1e77520 <GameCore::Definitions::GetHappinessDefinitions()@plt>
    0x23db83d: mov    rdi,rax
    0x23db840: mov    esi,ebx
    0x23db842: call   1f42550 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>::At(unsigned int) const@plt>
    0x23db847: mov    r13,rax
    0x23db84a: lea    rbx,[rsp+0x20]
    0x23db84f: mov    rdi,rbx
    0x23db852: mov    rsi,r13
    0x23db855: call   1f2e680 <GameCore::Definition::Happiness::GetNonFoodYieldModifier() const@plt>
    0x23db85a: mov    rdi,rbx
    0x23db85d: call   1e84330 <GameCore::Optional<float>::IsValid() const@plt>
    0x23db862: test   al,al
    0x23db864: je     23db87f
    0x23db866: mov    rdi,rbx
    0x23db869: mov    rsi,r13
    0x23db86c: call   1f2e680 <GameCore::Definition::Happiness::GetNonFoodYieldModifier() const@plt>
    0x23db871: mov    rdi,rbx
    0x23db874: call   1f1b6c0 <GameCore::Optional<float>::Get()@plt>
    0x23db879: cvttss2si eax,DWORD PTR [rax]
    0x23db87d: add    ebp,eax
    0x23db87f: mov    rdi,r14
    0x23db882: call   1f5db80 <GameCore::City::IInstance::GetOriginalOwner() const@plt>
    0x23db887: mov    ebx,eax
    0x23db889: mov    rdi,r14
    0x23db88c: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x23db891: cmp    ebx,eax
    0x23db893: je     23db8a0
    0x23db895: mov    rax,QWORD PTR [rsp+0x10]
    0x23db89a: add    ebp,DWORD PTR [rax+0x88]
    0x23db8a0: mov    rbx,r15
    0x23db8a3: add    r12d,0x1
    0x23db8a7: mov    rdi,rbx
    0x23db8aa: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x23db8af: mov    rdi,rbx
    0x23db8b2: mov    rsi,rsp
    0x23db8b5: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x23db8ba: test   al,al
    0x23db8bc: jne    23db7f0
    0x23db8c2: mov    eax,ebp
    0x23db8c4: cdq
    0x23db8c5: idiv   r12d
    0x23db8c8: jmp    23db8cc
    0x23db8ca: xor    eax,eax
    0x23db8cc: add    rsp,0x28
    0x23db8d0: pop    rbx
    0x23db8d1: pop    r12
    0x23db8d3: pop    r13
    0x23db8d5: pop    r14
    0x23db8d7: pop    r15
    0x23db8d9: pop    rbp
    0x23db8da: ret
    */
    throw "TODO: reconstruct 0x23db790";
}
#endif // XP2 scaffold
