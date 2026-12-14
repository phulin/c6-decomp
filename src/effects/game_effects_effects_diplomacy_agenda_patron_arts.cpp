
#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaPatronArts
// XP2 pending 0x24389c0
GameEffects::Effects::DiplomacyAgendaPatronArts::~DiplomacyAgendaPatronArts() {
    /* XP2 assembly
    0x24389c0: push   rbx
    0x24389c1: mov    rbx,rdi
    0x24389c4: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x24389c9: mov    rdi,rbx
    0x24389cc: pop    rbx
    0x24389cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24389c0";
}
// XP2 pending 0x261b2c0
GameEffects::Effects::DiplomacyAgendaPatronArts::DiplomacyAgendaPatronArts() {
    /* XP2 assembly
    0x261b2c0: push   rbx
    0x261b2c1: mov    rbx,rdi
    0x261b2c4: call   1f6ef40 <GameEffects::Effects::DiplomacySimpleEffect::DiplomacySimpleEffect()@plt>
    0x261b2c9: mov    rax,QWORD PTR [rip+0x14eb240]        # 3b06510 <vtable for GameEffects::Effects::DiplomacyAgendaPatronArts+0xa7fd8>
    0x261b2d0: add    rax,0x10
    0x261b2d4: mov    QWORD PTR [rbx],rax
    0x261b2d7: pop    rbx
    0x261b2d8: ret
    */
    throw "TODO: reconstruct 0x261b2c0";
}
// XP2 pending 0x23db8f0
const char * GameEffects::Effects::DiplomacyAgendaPatronArts::GetTypeName() {
    /* XP2 assembly
    0x23db8f0: lea    rax,[rip+0xac8a8f]        # 2ea4386 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xec56>
    0x23db8f7: ret
    */
    throw "TODO: reconstruct 0x23db8f0";
}
// XP2 pending 0x23db900
void GameEffects::Effects::DiplomacyAgendaPatronArts::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23db900: ret
    */
    throw "TODO: reconstruct 0x23db900";
}
// XP2 pending 0x23dbaa0
bool GameEffects::Effects::DiplomacyAgendaPatronArts::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x23dbaa0: push   rbp
    0x23dbaa1: push   r15
    0x23dbaa3: push   r14
    0x23dbaa5: push   r13
    0x23dbaa7: push   r12
    0x23dbaa9: push   rbx
    0x23dbaaa: sub    rsp,0x28
    0x23dbaae: mov    r15d,edx
    0x23dbab1: mov    rbx,rsi
    0x23dbab4: mov    r13,rdi
    0x23dbab7: mov    rdi,QWORD PTR [rbx]
    0x23dbaba: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x23dbabf: xor    esi,esi
    0x23dbac1: test   al,al
    0x23dbac3: je     23dbc31
    0x23dbac9: mov    rdi,r13
    0x23dbacc: call   1e33f80 <GameEffects::Effects::DiplomacyBaseEffect::GetOwner() const@plt>
    0x23dbad1: mov    rdi,rax
    0x23dbad4: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23dbad9: mov    rdi,rax
    0x23dbadc: call   1edf010 <GameCore::Player::Stats::GetNumGreatWorks() const@plt>
    0x23dbae1: mov    DWORD PTR [rsp+0x24],eax
    0x23dbae5: mov    rdi,QWORD PTR [rbx]
    0x23dbae8: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23dbaed: mov    rdi,rax
    0x23dbaf0: call   1edf010 <GameCore::Player::Stats::GetNumGreatWorks() const@plt>
    0x23dbaf5: mov    DWORD PTR [rsp+0x20],eax
    0x23dbaf9: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x23dbafe: mov    rdi,rax
    0x23dbb01: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x23dbb06: mov    rbp,rax
    0x23dbb09: mov    rdi,rbp
    0x23dbb0c: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x23dbb11: mov    r12,rax
    0x23dbb14: mov    rdi,rbp
    0x23dbb17: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x23dbb1c: mov    r14,rax
    0x23dbb1f: cmp    r12,r14
    0x23dbb22: je     23dbc1c
    0x23dbb28: mov    QWORD PTR [rsp+0x10],r13
    0x23dbb2d: mov    DWORD PTR [rsp+0xc],r15d
    0x23dbb32: mov    r13d,0x1
    0x23dbb38: mov    DWORD PTR [rsp+0x1c],0x1
    0x23dbb40: mov    r15,QWORD PTR [r12]
    0x23dbb44: mov    rdi,r15
    0x23dbb47: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23dbb4c: mov    ebp,eax
    0x23dbb4e: mov    rdi,QWORD PTR [rbx]
    0x23dbb51: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23dbb56: cmp    ebp,eax
    0x23dbb58: je     23dbb87
    0x23dbb5a: mov    rdi,r15
    0x23dbb5d: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x23dbb62: test   al,al
    0x23dbb64: je     23dbb87
    0x23dbb66: add    r13d,0x1
    0x23dbb6a: mov    rdi,r15
    0x23dbb6d: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23dbb72: mov    rdi,rax
    0x23dbb75: call   1edf010 <GameCore::Player::Stats::GetNumGreatWorks() const@plt>
    0x23dbb7a: xor    ecx,ecx
    0x23dbb7c: cmp    eax,DWORD PTR [rsp+0x20]
    0x23dbb80: setg   cl
    0x23dbb83: add    DWORD PTR [rsp+0x1c],ecx
    0x23dbb87: add    r12,0x8
    0x23dbb8b: cmp    r14,r12
    0x23dbb8e: jne    23dbb40
    0x23dbb90: mov    edx,r13d
    0x23dbb93: cmp    edx,0x1
    0x23dbb96: mov    esi,0x0
    0x23dbb9b: jle    23dbc10
    0x23dbb9d: cmp    DWORD PTR [rsp+0x20],0x0
    0x23dbba2: mov    edi,DWORD PTR [rsp+0x1c]
    0x23dbba6: jle    23dbbd4
    0x23dbba8: movss  xmm0,DWORD PTR [rip+0xa1f0bc]        # 2dfac6c <_fini+0xc98>
    0x23dbbb0: mov    rax,QWORD PTR [rsp+0x10]
    0x23dbbb5: subss  xmm0,DWORD PTR [rax+0x78]
    0x23dbbba: cvtsi2ss xmm1,edx
    0x23dbbbe: mulss  xmm1,xmm0
    0x23dbbc2: cvttss2si eax,xmm1
    0x23dbbc6: test   eax,eax
    0x23dbbc8: mov    ecx,0x1
    0x23dbbcd: cmovg  ecx,eax
    0x23dbbd0: cmp    edi,ecx
    0x23dbbd2: jle    23dbc20
    0x23dbbd4: cmp    DWORD PTR [rsp+0x24],0x0
    0x23dbbd9: jle    23dbc10
    0x23dbbdb: xorps  xmm0,xmm0
    0x23dbbde: cvtsi2ss xmm0,edi
    0x23dbbe2: movss  xmm1,DWORD PTR [rip+0xa1f082]        # 2dfac6c <_fini+0xc98>
    0x23dbbea: mov    r13,QWORD PTR [rsp+0x10]
    0x23dbbef: subss  xmm1,DWORD PTR [r13+0x7c]
    0x23dbbf5: cvtsi2ss xmm2,edx
    0x23dbbf9: mulss  xmm2,xmm1
    0x23dbbfd: ucomiss xmm0,xmm2
    0x23dbc00: mov    r15d,DWORD PTR [rsp+0xc]
    0x23dbc05: jb     23dbc31
    0x23dbc07: mov    esi,DWORD PTR [r13+0x84]
    0x23dbc0e: jmp    23dbc31
    0x23dbc10: mov    r15d,DWORD PTR [rsp+0xc]
    0x23dbc15: mov    r13,QWORD PTR [rsp+0x10]
    0x23dbc1a: jmp    23dbc31
    0x23dbc1c: xor    esi,esi
    0x23dbc1e: jmp    23dbc31
    0x23dbc20: mov    r13,QWORD PTR [rsp+0x10]
    0x23dbc25: mov    esi,DWORD PTR [r13+0x80]
    0x23dbc2c: mov    r15d,DWORD PTR [rsp+0xc]
    0x23dbc31: mov    rdi,r13
    0x23dbc34: call   1e8af70 <GameEffects::Effects::DiplomacyBaseEffect::SetModifierValue(int)@plt>
    0x23dbc39: mov    rdi,r13
    0x23dbc3c: mov    rsi,rbx
    0x23dbc3f: mov    edx,r15d
    0x23dbc42: call   1f1e1b0 <GameEffects::Effects::DiplomacySimpleEffect::Apply(GameCore::Player::Instance* const&, int)@plt>
    0x23dbc47: mov    al,0x1
    0x23dbc49: add    rsp,0x28
    0x23dbc4d: pop    rbx
    0x23dbc4e: pop    r12
    0x23dbc50: pop    r13
    0x23dbc52: pop    r14
    0x23dbc54: pop    r15
    0x23dbc56: pop    rbp
    0x23dbc57: ret
    */
    throw "TODO: reconstruct 0x23dbaa0";
}
// XP2 pending 0x23dbc60
bool GameEffects::Effects::DiplomacyAgendaPatronArts::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x23dbc60: mov    al,0x1
    0x23dbc62: ret
    */
    throw "TODO: reconstruct 0x23dbc60";
}
// XP2 pending 0x24389e0
const char * GameEffects::Effects::DiplomacyAgendaPatronArts::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x24389e0: lea    rax,[rip+0xa6d3f4]        # 2ea5ddb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x106ab>
    0x24389e7: ret
    */
    throw "TODO: reconstruct 0x24389e0";
}
// XP2 pending 0x23db910
bool GameEffects::Effects::DiplomacyAgendaPatronArts::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x23db910: push   rbx
    0x23db911: sub    rsp,0x70
    0x23db915: mov    rbx,rdi
    0x23db918: lea    rdi,[rsp+0x10]
    0x23db91d: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x23db922: lea    rsi,[rip+0xabe90c]        # 2e9a235 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4b05>
    0x23db929: lea    rdi,[rsp+0x60]
    0x23db92e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23db933: mov    rdi,rsp
    0x23db936: mov    esi,0x46
    0x23db93b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23db940: mov    rdx,QWORD PTR [rsp+0x60]
    0x23db945: mov    rcx,QWORD PTR [rsp+0x68]
    0x23db94a: lea    rdi,[rsp+0x8]
    0x23db94f: lea    rsi,[rsp+0x10]
    0x23db954: mov    r8,rsp
    0x23db957: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23db95c: lea    rdi,[rsp+0x8]
    0x23db961: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23db966: cvtsi2ss xmm0,eax
    0x23db96a: mulss  xmm0,DWORD PTR [rip+0xa22212]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x23db972: movss  DWORD PTR [rbx+0x78],xmm0
    0x23db977: lea    rsi,[rip+0xabe8c5]        # 2e9a243 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4b13>
    0x23db97e: lea    rdi,[rsp+0x50]
    0x23db983: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23db988: mov    rdi,rsp
    0x23db98b: mov    esi,0x1e
    0x23db990: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23db995: mov    rdx,QWORD PTR [rsp+0x50]
    0x23db99a: mov    rcx,QWORD PTR [rsp+0x58]
    0x23db99f: lea    rdi,[rsp+0x8]
    0x23db9a4: lea    rsi,[rsp+0x10]
    0x23db9a9: mov    r8,rsp
    0x23db9ac: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23db9b1: lea    rdi,[rsp+0x8]
    0x23db9b6: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23db9bb: xorps  xmm0,xmm0
    0x23db9be: cvtsi2ss xmm0,eax
    0x23db9c2: mulss  xmm0,DWORD PTR [rip+0xa221ba]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x23db9ca: movss  DWORD PTR [rbx+0x7c],xmm0
    0x23db9cf: lea    rsi,[rip+0xabe87e]        # 2e9a254 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4b24>
    0x23db9d6: lea    rdi,[rsp+0x40]
    0x23db9db: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23db9e0: mov    rdi,rsp
    0x23db9e3: mov    esi,0xfffffff8
    0x23db9e8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23db9ed: mov    rdx,QWORD PTR [rsp+0x40]
    0x23db9f2: mov    rcx,QWORD PTR [rsp+0x48]
    0x23db9f7: lea    rdi,[rsp+0x8]
    0x23db9fc: lea    rsi,[rsp+0x10]
    0x23dba01: mov    r8,rsp
    0x23dba04: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23dba09: lea    rdi,[rsp+0x8]
    0x23dba0e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23dba13: mov    DWORD PTR [rbx+0x80],eax
    0x23dba19: lea    rsi,[rip+0xabe847]        # 2e9a267 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4b37>
    0x23dba20: lea    rdi,[rsp+0x30]
    0x23dba25: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23dba2a: mov    rdi,rsp
    0x23dba2d: mov    esi,0x8
    0x23dba32: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23dba37: mov    rdx,QWORD PTR [rsp+0x30]
    0x23dba3c: mov    rcx,QWORD PTR [rsp+0x38]
    0x23dba41: lea    rdi,[rsp+0x8]
    0x23dba46: lea    rsi,[rsp+0x10]
    0x23dba4b: mov    r8,rsp
    0x23dba4e: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23dba53: lea    rdi,[rsp+0x8]
    0x23dba58: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23dba5d: mov    DWORD PTR [rbx+0x84],eax
    0x23dba63: lea    rdi,[rsp+0x10]
    0x23dba68: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23dba6d: mov    al,0x1
    0x23dba6f: add    rsp,0x70
    0x23dba73: pop    rbx
    0x23dba74: ret
    0x23dba75: jmp    23dba83
    0x23dba77: jmp    23dba83
    0x23dba79: jmp    23dba83
    0x23dba7b: jmp    23dba83
    0x23dba7d: jmp    23dba83
    0x23dba7f: jmp    23dba83
    0x23dba81: jmp    23dba83
    0x23dba83: mov    rbx,rax
    0x23dba86: lea    rdi,[rsp+0x10]
    0x23dba8b: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23dba90: mov    rdi,rbx
    0x23dba93: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23db910";
}
#endif // XP2 scaffold
