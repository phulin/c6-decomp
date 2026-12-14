
#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaRavenBanner
// XP2 pending 0x24389f0
GameEffects::Effects::DiplomacyAgendaRavenBanner::~DiplomacyAgendaRavenBanner() {
    /* XP2 assembly
    0x24389f0: push   rbx
    0x24389f1: mov    rbx,rdi
    0x24389f4: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x24389f9: mov    rdi,rbx
    0x24389fc: pop    rbx
    0x24389fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24389f0";
}
// XP2 pending 0x261b890
GameEffects::Effects::DiplomacyAgendaRavenBanner::DiplomacyAgendaRavenBanner() {
    /* XP2 assembly
    0x261b890: push   rbx
    0x261b891: mov    rbx,rdi
    0x261b894: call   1f6ef40 <GameEffects::Effects::DiplomacySimpleEffect::DiplomacySimpleEffect()@plt>
    0x261b899: mov    rax,QWORD PTR [rip+0x14ef7a0]        # 3b0b040 <vtable for GameEffects::Effects::DiplomacyAgendaRavenBanner+0xaca48>
    0x261b8a0: add    rax,0x10
    0x261b8a4: mov    QWORD PTR [rbx],rax
    0x261b8a7: pop    rbx
    0x261b8a8: ret
    */
    throw "TODO: reconstruct 0x261b890";
}
// XP2 pending 0x23dbc70
const char * GameEffects::Effects::DiplomacyAgendaRavenBanner::GetTypeName() {
    /* XP2 assembly
    0x23dbc70: lea    rax,[rip+0xac8736]        # 2ea43ad <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xec7d>
    0x23dbc77: ret
    */
    throw "TODO: reconstruct 0x23dbc70";
}
// XP2 pending 0x23dbc80
void GameEffects::Effects::DiplomacyAgendaRavenBanner::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23dbc80: ret
    */
    throw "TODO: reconstruct 0x23dbc80";
}
// XP2 pending 0x23dbe20
bool GameEffects::Effects::DiplomacyAgendaRavenBanner::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x23dbe20: push   rbp
    0x23dbe21: push   r15
    0x23dbe23: push   r14
    0x23dbe25: push   r13
    0x23dbe27: push   r12
    0x23dbe29: push   rbx
    0x23dbe2a: sub    rsp,0x28
    0x23dbe2e: mov    r15d,edx
    0x23dbe31: mov    rbx,rsi
    0x23dbe34: mov    r13,rdi
    0x23dbe37: mov    rdi,QWORD PTR [rbx]
    0x23dbe3a: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x23dbe3f: xor    esi,esi
    0x23dbe41: test   al,al
    0x23dbe43: je     23dbfb1
    0x23dbe49: mov    rdi,r13
    0x23dbe4c: call   1e33f80 <GameEffects::Effects::DiplomacyBaseEffect::GetOwner() const@plt>
    0x23dbe51: mov    rdi,rax
    0x23dbe54: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23dbe59: mov    rdi,rax
    0x23dbe5c: call   1ea67b0 <GameCore::Player::Stats::GetGoldSpentLevying() const@plt>
    0x23dbe61: mov    DWORD PTR [rsp+0x24],eax
    0x23dbe65: mov    rdi,QWORD PTR [rbx]
    0x23dbe68: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23dbe6d: mov    rdi,rax
    0x23dbe70: call   1ea67b0 <GameCore::Player::Stats::GetGoldSpentLevying() const@plt>
    0x23dbe75: mov    DWORD PTR [rsp+0x20],eax
    0x23dbe79: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x23dbe7e: mov    rdi,rax
    0x23dbe81: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x23dbe86: mov    rbp,rax
    0x23dbe89: mov    rdi,rbp
    0x23dbe8c: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x23dbe91: mov    r12,rax
    0x23dbe94: mov    rdi,rbp
    0x23dbe97: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x23dbe9c: mov    r14,rax
    0x23dbe9f: cmp    r12,r14
    0x23dbea2: je     23dbf9c
    0x23dbea8: mov    QWORD PTR [rsp+0x10],r13
    0x23dbead: mov    DWORD PTR [rsp+0xc],r15d
    0x23dbeb2: mov    r13d,0x1
    0x23dbeb8: mov    DWORD PTR [rsp+0x1c],0x1
    0x23dbec0: mov    r15,QWORD PTR [r12]
    0x23dbec4: mov    rdi,r15
    0x23dbec7: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23dbecc: mov    ebp,eax
    0x23dbece: mov    rdi,QWORD PTR [rbx]
    0x23dbed1: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23dbed6: cmp    ebp,eax
    0x23dbed8: je     23dbf07
    0x23dbeda: mov    rdi,r15
    0x23dbedd: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x23dbee2: test   al,al
    0x23dbee4: je     23dbf07
    0x23dbee6: add    r13d,0x1
    0x23dbeea: mov    rdi,r15
    0x23dbeed: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23dbef2: mov    rdi,rax
    0x23dbef5: call   1ea67b0 <GameCore::Player::Stats::GetGoldSpentLevying() const@plt>
    0x23dbefa: xor    ecx,ecx
    0x23dbefc: cmp    eax,DWORD PTR [rsp+0x20]
    0x23dbf00: setg   cl
    0x23dbf03: add    DWORD PTR [rsp+0x1c],ecx
    0x23dbf07: add    r12,0x8
    0x23dbf0b: cmp    r14,r12
    0x23dbf0e: jne    23dbec0
    0x23dbf10: mov    edx,r13d
    0x23dbf13: cmp    edx,0x1
    0x23dbf16: mov    esi,0x0
    0x23dbf1b: jle    23dbf90
    0x23dbf1d: cmp    DWORD PTR [rsp+0x20],0x0
    0x23dbf22: mov    edi,DWORD PTR [rsp+0x1c]
    0x23dbf26: jle    23dbf54
    0x23dbf28: movss  xmm0,DWORD PTR [rip+0xa1ed3c]        # 2dfac6c <_fini+0xc98>
    0x23dbf30: mov    rax,QWORD PTR [rsp+0x10]
    0x23dbf35: subss  xmm0,DWORD PTR [rax+0x78]
    0x23dbf3a: cvtsi2ss xmm1,edx
    0x23dbf3e: mulss  xmm1,xmm0
    0x23dbf42: cvttss2si eax,xmm1
    0x23dbf46: test   eax,eax
    0x23dbf48: mov    ecx,0x1
    0x23dbf4d: cmovg  ecx,eax
    0x23dbf50: cmp    edi,ecx
    0x23dbf52: jle    23dbfa0
    0x23dbf54: cmp    DWORD PTR [rsp+0x24],0x0
    0x23dbf59: jle    23dbf90
    0x23dbf5b: xorps  xmm0,xmm0
    0x23dbf5e: cvtsi2ss xmm0,edi
    0x23dbf62: movss  xmm1,DWORD PTR [rip+0xa1ed02]        # 2dfac6c <_fini+0xc98>
    0x23dbf6a: mov    r13,QWORD PTR [rsp+0x10]
    0x23dbf6f: subss  xmm1,DWORD PTR [r13+0x7c]
    0x23dbf75: cvtsi2ss xmm2,edx
    0x23dbf79: mulss  xmm2,xmm1
    0x23dbf7d: ucomiss xmm0,xmm2
    0x23dbf80: mov    r15d,DWORD PTR [rsp+0xc]
    0x23dbf85: jb     23dbfb1
    0x23dbf87: mov    esi,DWORD PTR [r13+0x84]
    0x23dbf8e: jmp    23dbfb1
    0x23dbf90: mov    r15d,DWORD PTR [rsp+0xc]
    0x23dbf95: mov    r13,QWORD PTR [rsp+0x10]
    0x23dbf9a: jmp    23dbfb1
    0x23dbf9c: xor    esi,esi
    0x23dbf9e: jmp    23dbfb1
    0x23dbfa0: mov    r13,QWORD PTR [rsp+0x10]
    0x23dbfa5: mov    esi,DWORD PTR [r13+0x80]
    0x23dbfac: mov    r15d,DWORD PTR [rsp+0xc]
    0x23dbfb1: mov    rdi,r13
    0x23dbfb4: call   1e8af70 <GameEffects::Effects::DiplomacyBaseEffect::SetModifierValue(int)@plt>
    0x23dbfb9: mov    rdi,r13
    0x23dbfbc: mov    rsi,rbx
    0x23dbfbf: mov    edx,r15d
    0x23dbfc2: call   1f1e1b0 <GameEffects::Effects::DiplomacySimpleEffect::Apply(GameCore::Player::Instance* const&, int)@plt>
    0x23dbfc7: mov    al,0x1
    0x23dbfc9: add    rsp,0x28
    0x23dbfcd: pop    rbx
    0x23dbfce: pop    r12
    0x23dbfd0: pop    r13
    0x23dbfd2: pop    r14
    0x23dbfd4: pop    r15
    0x23dbfd6: pop    rbp
    0x23dbfd7: ret
    */
    throw "TODO: reconstruct 0x23dbe20";
}
// XP2 pending 0x23dbfe0
bool GameEffects::Effects::DiplomacyAgendaRavenBanner::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x23dbfe0: mov    al,0x1
    0x23dbfe2: ret
    */
    throw "TODO: reconstruct 0x23dbfe0";
}
// XP2 pending 0x2438a10
const char * GameEffects::Effects::DiplomacyAgendaRavenBanner::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2438a10: lea    rax,[rip+0xa6d3f0]        # 2ea5e07 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x106d7>
    0x2438a17: ret
    */
    throw "TODO: reconstruct 0x2438a10";
}
// XP2 pending 0x23dbc90
bool GameEffects::Effects::DiplomacyAgendaRavenBanner::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x23dbc90: push   rbx
    0x23dbc91: sub    rsp,0x70
    0x23dbc95: mov    rbx,rdi
    0x23dbc98: lea    rdi,[rsp+0x10]
    0x23dbc9d: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x23dbca2: lea    rsi,[rip+0xabe58c]        # 2e9a235 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4b05>
    0x23dbca9: lea    rdi,[rsp+0x60]
    0x23dbcae: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23dbcb3: mov    rdi,rsp
    0x23dbcb6: mov    esi,0x46
    0x23dbcbb: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23dbcc0: mov    rdx,QWORD PTR [rsp+0x60]
    0x23dbcc5: mov    rcx,QWORD PTR [rsp+0x68]
    0x23dbcca: lea    rdi,[rsp+0x8]
    0x23dbccf: lea    rsi,[rsp+0x10]
    0x23dbcd4: mov    r8,rsp
    0x23dbcd7: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23dbcdc: lea    rdi,[rsp+0x8]
    0x23dbce1: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23dbce6: cvtsi2ss xmm0,eax
    0x23dbcea: mulss  xmm0,DWORD PTR [rip+0xa21e92]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x23dbcf2: movss  DWORD PTR [rbx+0x78],xmm0
    0x23dbcf7: lea    rsi,[rip+0xabe545]        # 2e9a243 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4b13>
    0x23dbcfe: lea    rdi,[rsp+0x50]
    0x23dbd03: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23dbd08: mov    rdi,rsp
    0x23dbd0b: mov    esi,0x1e
    0x23dbd10: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23dbd15: mov    rdx,QWORD PTR [rsp+0x50]
    0x23dbd1a: mov    rcx,QWORD PTR [rsp+0x58]
    0x23dbd1f: lea    rdi,[rsp+0x8]
    0x23dbd24: lea    rsi,[rsp+0x10]
    0x23dbd29: mov    r8,rsp
    0x23dbd2c: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23dbd31: lea    rdi,[rsp+0x8]
    0x23dbd36: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23dbd3b: xorps  xmm0,xmm0
    0x23dbd3e: cvtsi2ss xmm0,eax
    0x23dbd42: mulss  xmm0,DWORD PTR [rip+0xa21e3a]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x23dbd4a: movss  DWORD PTR [rbx+0x7c],xmm0
    0x23dbd4f: lea    rsi,[rip+0xabe4fe]        # 2e9a254 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4b24>
    0x23dbd56: lea    rdi,[rsp+0x40]
    0x23dbd5b: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23dbd60: mov    rdi,rsp
    0x23dbd63: mov    esi,0x8
    0x23dbd68: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23dbd6d: mov    rdx,QWORD PTR [rsp+0x40]
    0x23dbd72: mov    rcx,QWORD PTR [rsp+0x48]
    0x23dbd77: lea    rdi,[rsp+0x8]
    0x23dbd7c: lea    rsi,[rsp+0x10]
    0x23dbd81: mov    r8,rsp
    0x23dbd84: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23dbd89: lea    rdi,[rsp+0x8]
    0x23dbd8e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23dbd93: mov    DWORD PTR [rbx+0x80],eax
    0x23dbd99: lea    rsi,[rip+0xabe4c7]        # 2e9a267 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4b37>
    0x23dbda0: lea    rdi,[rsp+0x30]
    0x23dbda5: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23dbdaa: mov    rdi,rsp
    0x23dbdad: mov    esi,0xfffffff8
    0x23dbdb2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23dbdb7: mov    rdx,QWORD PTR [rsp+0x30]
    0x23dbdbc: mov    rcx,QWORD PTR [rsp+0x38]
    0x23dbdc1: lea    rdi,[rsp+0x8]
    0x23dbdc6: lea    rsi,[rsp+0x10]
    0x23dbdcb: mov    r8,rsp
    0x23dbdce: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23dbdd3: lea    rdi,[rsp+0x8]
    0x23dbdd8: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23dbddd: mov    DWORD PTR [rbx+0x84],eax
    0x23dbde3: lea    rdi,[rsp+0x10]
    0x23dbde8: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23dbded: mov    al,0x1
    0x23dbdef: add    rsp,0x70
    0x23dbdf3: pop    rbx
    0x23dbdf4: ret
    0x23dbdf5: jmp    23dbe03
    0x23dbdf7: jmp    23dbe03
    0x23dbdf9: jmp    23dbe03
    0x23dbdfb: jmp    23dbe03
    0x23dbdfd: jmp    23dbe03
    0x23dbdff: jmp    23dbe03
    0x23dbe01: jmp    23dbe03
    0x23dbe03: mov    rbx,rax
    0x23dbe06: lea    rdi,[rsp+0x10]
    0x23dbe0b: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23dbe10: mov    rdi,rbx
    0x23dbe13: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23dbc90";
}
#endif // XP2 scaffold
