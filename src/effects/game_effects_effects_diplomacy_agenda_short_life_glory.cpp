
#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaShortLifeGlory
// XP2 pending 0x2436ad0
GameEffects::Effects::DiplomacyAgendaShortLifeGlory::~DiplomacyAgendaShortLifeGlory() {
    /* XP2 assembly
    0x2436ad0: push   rbx
    0x2436ad1: mov    rbx,rdi
    0x2436ad4: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2436ad9: mov    rdi,rbx
    0x2436adc: pop    rbx
    0x2436add: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2436ad0";
}
// XP2 pending 0x259c690
GameEffects::Effects::DiplomacyAgendaShortLifeGlory::DiplomacyAgendaShortLifeGlory() {
    /* XP2 assembly
    0x259c690: push   rbx
    0x259c691: mov    rbx,rdi
    0x259c694: call   1f6ef40 <GameEffects::Effects::DiplomacySimpleEffect::DiplomacySimpleEffect()@plt>
    0x259c699: mov    rax,QWORD PTR [rip+0x1571b78]        # 3b0e218 <vtable for GameEffects::Effects::DiplomacyAgendaShortLifeGlory+0xb9820>
    0x259c6a0: add    rax,0x10
    0x259c6a4: mov    QWORD PTR [rbx],rax
    0x259c6a7: pop    rbx
    0x259c6a8: ret
    */
    throw "TODO: reconstruct 0x259c690";
}
// XP2 pending 0x23ac340
const char * GameEffects::Effects::DiplomacyAgendaShortLifeGlory::GetTypeName() {
    /* XP2 assembly
    0x23ac340: lea    rax,[rip+0xaf2f10]        # 2e9f257 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9b27>
    0x23ac347: ret
    */
    throw "TODO: reconstruct 0x23ac340";
}
// XP2 pending 0x23ac350
void GameEffects::Effects::DiplomacyAgendaShortLifeGlory::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23ac350: ret
    */
    throw "TODO: reconstruct 0x23ac350";
}
// XP2 pending 0x23ac550
bool GameEffects::Effects::DiplomacyAgendaShortLifeGlory::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x23ac550: push   rbp
    0x23ac551: push   r15
    0x23ac553: push   r14
    0x23ac555: push   r13
    0x23ac557: push   r12
    0x23ac559: push   rbx
    0x23ac55a: push   rax
    0x23ac55b: mov    r14d,edx
    0x23ac55e: mov    r15,rsi
    0x23ac561: mov    r13,rdi
    0x23ac564: mov    rdi,QWORD PTR [r15]
    0x23ac567: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x23ac56c: xor    ebx,ebx
    0x23ac56e: test   al,al
    0x23ac570: je     23ac5eb
    0x23ac572: mov    rdi,QWORD PTR [r15]
    0x23ac575: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x23ac57a: mov    rbp,rax
    0x23ac57d: mov    rdi,rbp
    0x23ac580: call   1e7c360 <GameCore::Player::Diplomacy::IsAtWarWithAnyMajorCiv() const@plt>
    0x23ac585: test   al,al
    0x23ac587: je     23ac5a8
    0x23ac589: mov    r12d,DWORD PTR [r13+0x78]
    0x23ac58d: mov    rdi,rbp
    0x23ac590: call   1eceef0 <GameCore::Player::Diplomacy::GetNumWarsDeclared() const@plt>
    0x23ac595: mov    ebx,eax
    0x23ac597: mov    eax,DWORD PTR [r13+0x80]
    0x23ac59e: cmp    eax,ebx
    0x23ac5a0: cmovle ebx,eax
    0x23ac5a3: add    ebx,r12d
    0x23ac5a6: jmp    23ac5eb
    0x23ac5a8: mov    ebx,DWORD PTR [r13+0x84]
    0x23ac5af: mov    rdi,rbp
    0x23ac5b2: call   1f689a0 <GameCore::Player::Diplomacy::GetTurnLastWarInitiated() const@plt>
    0x23ac5b7: mov    r12d,eax
    0x23ac5ba: mov    rdi,rbp
    0x23ac5bd: call   1e123f0 <GameCore::Player::Diplomacy::GetTurnLastWarReceived() const@plt>
    0x23ac5c2: mov    ebp,eax
    0x23ac5c4: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x23ac5c9: mov    rdi,rax
    0x23ac5cc: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x23ac5d1: mov    ecx,DWORD PTR [r13+0x88]
    0x23ac5d8: test   ecx,ecx
    0x23ac5da: jle    23ac5eb
    0x23ac5dc: cmp    r12d,ebp
    0x23ac5df: cmovl  r12d,ebp
    0x23ac5e3: sub    eax,r12d
    0x23ac5e6: cdq
    0x23ac5e7: idiv   ecx
    0x23ac5e9: sub    ebx,eax
    0x23ac5eb: mov    rdi,r13
    0x23ac5ee: mov    esi,ebx
    0x23ac5f0: call   1e8af70 <GameEffects::Effects::DiplomacyBaseEffect::SetModifierValue(int)@plt>
    0x23ac5f5: mov    rdi,r13
    0x23ac5f8: mov    rsi,r15
    0x23ac5fb: mov    edx,r14d
    0x23ac5fe: call   1f1e1b0 <GameEffects::Effects::DiplomacySimpleEffect::Apply(GameCore::Player::Instance* const&, int)@plt>
    0x23ac603: mov    al,0x1
    0x23ac605: add    rsp,0x8
    0x23ac609: pop    rbx
    0x23ac60a: pop    r12
    0x23ac60c: pop    r13
    0x23ac60e: pop    r14
    0x23ac610: pop    r15
    0x23ac612: pop    rbp
    0x23ac613: ret
    */
    throw "TODO: reconstruct 0x23ac550";
}
// XP2 pending 0x23ac620
bool GameEffects::Effects::DiplomacyAgendaShortLifeGlory::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x23ac620: mov    al,0x1
    0x23ac622: ret
    */
    throw "TODO: reconstruct 0x23ac620";
}
// XP2 pending 0x23ac630
bool GameEffects::Effects::DiplomacyAgendaShortLifeGlory::SupportsRemove() const {
    /* XP2 assembly
    0x23ac630: xor    eax,eax
    0x23ac632: ret
    */
    throw "TODO: reconstruct 0x23ac630";
}
// XP2 pending 0x23ac640
void GameEffects::Effects::DiplomacyAgendaShortLifeGlory::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x23ac640: push   r14
    0x23ac642: push   rbx
    0x23ac643: sub    rsp,0x18
    0x23ac647: mov    r14,rsi
    0x23ac64a: mov    rbx,rdi
    0x23ac64d: mov    rax,QWORD PTR [rcx]
    0x23ac650: mov    QWORD PTR [rsp+0x8],rax
    0x23ac655: mov    rax,QWORD PTR [rcx+0x8]
    0x23ac659: mov    QWORD PTR [rsp+0x10],rax
    0x23ac65e: test   rax,rax
    0x23ac661: je     23ac66c
    0x23ac663: lock add QWORD PTR [rax+0x8],0x1
    0x23ac66c: lea    rcx,[rsp+0x8]
    0x23ac671: mov    rdi,rbx
    0x23ac674: mov    rsi,r14
    0x23ac677: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x23ac67c: lea    rdi,[rsp+0x8]
    0x23ac681: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23ac686: mov    esi,DWORD PTR [rbx+0x78]
    0x23ac689: mov    rdi,r14
    0x23ac68c: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x23ac691: mov    esi,DWORD PTR [rbx+0x7c]
    0x23ac694: mov    rdi,rax
    0x23ac697: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x23ac69c: mov    esi,DWORD PTR [rbx+0x80]
    0x23ac6a2: mov    rdi,rax
    0x23ac6a5: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x23ac6aa: mov    esi,DWORD PTR [rbx+0x84]
    0x23ac6b0: mov    rdi,rax
    0x23ac6b3: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x23ac6b8: mov    esi,DWORD PTR [rbx+0x88]
    0x23ac6be: mov    rdi,rax
    0x23ac6c1: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x23ac6c6: mov    rdi,r14
    0x23ac6c9: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x23ac6ce: lea    esi,[rax-0x4]
    0x23ac6d1: lea    rdx,[rip+0xaf2c02]        # 2e9f2da <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9baa>
    0x23ac6d8: mov    rdi,r14
    0x23ac6db: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x23ac6e0: mov    rdi,r14
    0x23ac6e3: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x23ac6e8: lea    esi,[rax-0x3]
    0x23ac6eb: lea    rdx,[rip+0xaf2bf6]        # 2e9f2e8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9bb8>
    0x23ac6f2: mov    rdi,r14
    0x23ac6f5: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x23ac6fa: mov    rdi,r14
    0x23ac6fd: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x23ac702: lea    esi,[rax-0x2]
    0x23ac705: lea    rdx,[rip+0xaf2bf1]        # 2e9f2fd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9bcd>
    0x23ac70c: mov    rdi,r14
    0x23ac70f: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x23ac714: mov    rdi,r14
    0x23ac717: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x23ac71c: lea    esi,[rax-0x1]
    0x23ac71f: lea    rdx,[rip+0xaf2beb]        # 2e9f311 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9be1>
    0x23ac726: mov    rdi,r14
    0x23ac729: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x23ac72e: mov    rdi,r14
    0x23ac731: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x23ac736: lea    rdx,[rip+0xaf2be4]        # 2e9f321 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9bf1>
    0x23ac73d: mov    rdi,r14
    0x23ac740: mov    esi,eax
    0x23ac742: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x23ac747: add    rsp,0x18
    0x23ac74b: pop    rbx
    0x23ac74c: pop    r14
    0x23ac74e: ret
    0x23ac74f: mov    rbx,rax
    0x23ac752: lea    rdi,[rsp+0x8]
    0x23ac757: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23ac75c: mov    rdi,rbx
    0x23ac75f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23ac640";
}
// XP2 pending 0x23ac360
const char * GameEffects::Effects::DiplomacyAgendaShortLifeGlory::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x23ac360: push   rax
    0x23ac361: cmp    esi,0xffffffff
    0x23ac364: je     23ac381
    0x23ac366: call   1f46140 <GameEffects::Effects::DiplomacyBaseEffect::GetCurrentValue(GameCore::PlayerTypes) const@plt>
    0x23ac36b: test   eax,eax
    0x23ac36d: lea    rcx,[rip+0xaf2f0c]        # 2e9f280 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9b50>
    0x23ac374: lea    rax,[rip+0xaf2f30]        # 2e9f2ab <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9b7b>
    0x23ac37b: cmovg  rax,rcx
    0x23ac37f: pop    rcx
    0x23ac380: ret
    0x23ac381: lea    rax,[rip+0xaf2f23]        # 2e9f2ab <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9b7b>
    0x23ac388: pop    rcx
    0x23ac389: ret
    */
    throw "TODO: reconstruct 0x23ac360";
}
// XP2 pending 0x23ac390
bool GameEffects::Effects::DiplomacyAgendaShortLifeGlory::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x23ac390: push   rbx
    0x23ac391: sub    rsp,0x80
    0x23ac398: mov    rbx,rdi
    0x23ac39b: lea    rdi,[rsp+0x10]
    0x23ac3a0: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x23ac3a5: lea    rsi,[rip+0xaf2f2e]        # 2e9f2da <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9baa>
    0x23ac3ac: lea    rdi,[rsp+0x70]
    0x23ac3b1: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23ac3b6: mov    rdi,rsp
    0x23ac3b9: mov    esi,0x5
    0x23ac3be: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23ac3c3: mov    rdx,QWORD PTR [rsp+0x70]
    0x23ac3c8: mov    rcx,QWORD PTR [rsp+0x78]
    0x23ac3cd: lea    rdi,[rsp+0x8]
    0x23ac3d2: lea    rsi,[rsp+0x10]
    0x23ac3d7: mov    r8,rsp
    0x23ac3da: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23ac3df: lea    rdi,[rsp+0x8]
    0x23ac3e4: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23ac3e9: mov    DWORD PTR [rbx+0x78],eax
    0x23ac3ec: lea    rsi,[rip+0xaf2ef5]        # 2e9f2e8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9bb8>
    0x23ac3f3: lea    rdi,[rsp+0x60]
    0x23ac3f8: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23ac3fd: mov    rdi,rsp
    0x23ac400: mov    esi,0x1
    0x23ac405: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23ac40a: mov    rdx,QWORD PTR [rsp+0x60]
    0x23ac40f: mov    rcx,QWORD PTR [rsp+0x68]
    0x23ac414: lea    rdi,[rsp+0x8]
    0x23ac419: lea    rsi,[rsp+0x10]
    0x23ac41e: mov    r8,rsp
    0x23ac421: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23ac426: lea    rdi,[rsp+0x8]
    0x23ac42b: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23ac430: mov    DWORD PTR [rbx+0x7c],eax
    0x23ac433: lea    rsi,[rip+0xaf2ec3]        # 2e9f2fd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9bcd>
    0x23ac43a: lea    rdi,[rsp+0x50]
    0x23ac43f: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23ac444: mov    rdi,rsp
    0x23ac447: mov    esi,0x5
    0x23ac44c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23ac451: mov    rdx,QWORD PTR [rsp+0x50]
    0x23ac456: mov    rcx,QWORD PTR [rsp+0x58]
    0x23ac45b: lea    rdi,[rsp+0x8]
    0x23ac460: lea    rsi,[rsp+0x10]
    0x23ac465: mov    r8,rsp
    0x23ac468: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23ac46d: lea    rdi,[rsp+0x8]
    0x23ac472: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23ac477: mov    DWORD PTR [rbx+0x80],eax
    0x23ac47d: lea    rsi,[rip+0xaf2e8d]        # 2e9f311 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9be1>
    0x23ac484: lea    rdi,[rsp+0x40]
    0x23ac489: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23ac48e: mov    rdi,rsp
    0x23ac491: mov    esi,0xfffffffd
    0x23ac496: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23ac49b: mov    rdx,QWORD PTR [rsp+0x40]
    0x23ac4a0: mov    rcx,QWORD PTR [rsp+0x48]
    0x23ac4a5: lea    rdi,[rsp+0x8]
    0x23ac4aa: lea    rsi,[rsp+0x10]
    0x23ac4af: mov    r8,rsp
    0x23ac4b2: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23ac4b7: lea    rdi,[rsp+0x8]
    0x23ac4bc: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23ac4c1: mov    DWORD PTR [rbx+0x84],eax
    0x23ac4c7: lea    rsi,[rip+0xaf2e53]        # 2e9f321 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9bf1>
    0x23ac4ce: lea    rdi,[rsp+0x30]
    0x23ac4d3: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23ac4d8: mov    rdi,rsp
    0x23ac4db: mov    esi,0x14
    0x23ac4e0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23ac4e5: mov    rdx,QWORD PTR [rsp+0x30]
    0x23ac4ea: mov    rcx,QWORD PTR [rsp+0x38]
    0x23ac4ef: lea    rdi,[rsp+0x8]
    0x23ac4f4: lea    rsi,[rsp+0x10]
    0x23ac4f9: mov    r8,rsp
    0x23ac4fc: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23ac501: lea    rdi,[rsp+0x8]
    0x23ac506: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23ac50b: mov    DWORD PTR [rbx+0x88],eax
    0x23ac511: lea    rdi,[rsp+0x10]
    0x23ac516: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23ac51b: mov    al,0x1
    0x23ac51d: add    rsp,0x80
    0x23ac524: pop    rbx
    0x23ac525: ret
    0x23ac526: jmp    23ac538
    0x23ac528: jmp    23ac538
    0x23ac52a: jmp    23ac538
    0x23ac52c: jmp    23ac538
    0x23ac52e: jmp    23ac538
    0x23ac530: jmp    23ac538
    0x23ac532: jmp    23ac538
    0x23ac534: jmp    23ac538
    0x23ac536: jmp    23ac538
    0x23ac538: mov    rbx,rax
    0x23ac53b: lea    rdi,[rsp+0x10]
    0x23ac540: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23ac545: mov    rdi,rbx
    0x23ac548: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23ac390";
}
#endif // XP2 scaffold
