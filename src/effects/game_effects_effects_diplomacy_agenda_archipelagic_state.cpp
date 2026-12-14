
#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaArchipelagicState
// XP2 pending 0x2433c80
GameEffects::Effects::DiplomacyAgendaArchipelagicState::~DiplomacyAgendaArchipelagicState() {
    /* XP2 assembly
    0x2433c80: push   rbx
    0x2433c81: mov    rbx,rdi
    0x2433c84: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2433c89: mov    rdi,rbx
    0x2433c8c: pop    rbx
    0x2433c8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433c80";
}
// XP2 pending 0x24d4ae0
GameEffects::Effects::DiplomacyAgendaArchipelagicState::DiplomacyAgendaArchipelagicState() {
    /* XP2 assembly
    0x24d4ae0: push   rbx
    0x24d4ae1: mov    rbx,rdi
    0x24d4ae4: call   1f6ef40 <GameEffects::Effects::DiplomacySimpleEffect::DiplomacySimpleEffect()@plt>
    0x24d4ae9: mov    rax,QWORD PTR [rip+0x16468e8]        # 3b1b3d8 <vtable for GameEffects::Effects::DiplomacyAgendaArchipelagicState+0xd53c0>
    0x24d4af0: add    rax,0x10
    0x24d4af4: mov    QWORD PTR [rbx],rax
    0x24d4af7: add    rbx,0x78
    0x24d4afb: mov    rdi,rbx
    0x24d4afe: pop    rbx
    0x24d4aff: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x24d4ae0";
}
// XP2 pending 0x2360100
const char * GameEffects::Effects::DiplomacyAgendaArchipelagicState::GetTypeName() {
    /* XP2 assembly
    0x2360100: lea    rax,[rip+0xb39aa8]        # 2e99baf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x447f>
    0x2360107: ret
    */
    throw "TODO: reconstruct 0x2360100";
}
// XP2 pending 0x2360110
void GameEffects::Effects::DiplomacyAgendaArchipelagicState::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2360110: ret
    */
    throw "TODO: reconstruct 0x2360110";
}
// XP2 pending 0x23603a0
bool GameEffects::Effects::DiplomacyAgendaArchipelagicState::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x23603a0: push   rbp
    0x23603a1: push   r15
    0x23603a3: push   r14
    0x23603a5: push   r13
    0x23603a7: push   r12
    0x23603a9: push   rbx
    0x23603aa: sub    rsp,0x48
    0x23603ae: mov    ebp,edx
    0x23603b0: mov    r12,rsi
    0x23603b3: mov    rbx,rdi
    0x23603b6: mov    rdi,QWORD PTR [r12]
    0x23603ba: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x23603bf: xor    r14d,r14d
    0x23603c2: test   al,al
    0x23603c4: je     2360584
    0x23603ca: mov    rdi,QWORD PTR [r12]
    0x23603ce: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23603d3: mov    rdi,rax
    0x23603d6: call   1e34c60 <GameCore::Player::Stats::GetNumCities() const@plt>
    0x23603db: test   eax,eax
    0x23603dd: jle    2360584
    0x23603e3: mov    DWORD PTR [rsp+0x1c],ebp
    0x23603e7: mov    r14,rsp
    0x23603ea: mov    rdi,r14
    0x23603ed: mov    rsi,rbx
    0x23603f0: mov    rdx,r12
    0x23603f3: call   1e16300 <GameEffects::Effects::DiplomacyAgendaArchipelagicState::GetIslandPercentage(GameCore::Player::Instance* const&)@plt>
    0x23603f8: lea    rbp,[rbx+0x78]
    0x23603fc: mov    rdi,r14
    0x23603ff: mov    rsi,rbp
    0x2360402: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2360407: test   al,al
    0x2360409: je     2360464
    0x236040b: lea    r15,[rsp+0x40]
    0x2360410: mov    rdx,rsp
    0x2360413: mov    rdi,r15
    0x2360416: mov    rsi,rbp
    0x2360419: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x236041e: lea    r14,[rsp+0x38]
    0x2360423: mov    rdi,r14
    0x2360426: mov    rsi,r15
    0x2360429: mov    rdx,rbp
    0x236042c: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x2360431: mov    esi,DWORD PTR [rbx+0x88]
    0x2360437: lea    r15,[rsp+0x30]
    0x236043c: mov    rdi,r15
    0x236043f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2360444: lea    rbp,[rsp+0x10]
    0x2360449: mov    rdi,rbp
    0x236044c: mov    rsi,r14
    0x236044f: mov    rdx,r15
    0x2360452: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x2360457: mov    rdi,rbp
    0x236045a: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x236045f: jmp    236057d
    0x2360464: mov    QWORD PTR [rsp+0x20],rbx
    0x2360469: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x236046e: mov    rdi,rax
    0x2360471: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x2360476: mov    rbx,rax
    0x2360479: mov    rdi,rbx
    0x236047c: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2360481: mov    rbp,rax
    0x2360484: mov    rdi,rbx
    0x2360487: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x236048c: mov    r15,rax
    0x236048f: cmp    rbp,r15
    0x2360492: je     236051f
    0x2360498: mov    eax,0x1
    0x236049d: mov    QWORD PTR [rsp+0x8],rax
    0x23604a2: mov    DWORD PTR [rsp+0x4],0x1
    0x23604aa: nop    WORD PTR [rax+rax*1+0x0]
    0x23604b0: mov    r14,QWORD PTR [rbp+0x0]
    0x23604b4: mov    QWORD PTR [rsp+0x10],r14
    0x23604b9: mov    rdi,r14
    0x23604bc: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23604c1: mov    r13d,eax
    0x23604c4: mov    rdi,QWORD PTR [r12]
    0x23604c8: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23604cd: cmp    r13d,eax
    0x23604d0: je     2360514
    0x23604d2: mov    rdi,r14
    0x23604d5: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x23604da: test   al,al
    0x23604dc: je     2360514
    0x23604de: mov    rax,QWORD PTR [rsp+0x8]
    0x23604e3: add    eax,0x1
    0x23604e6: mov    QWORD PTR [rsp+0x8],rax
    0x23604eb: lea    rbx,[rsp+0x28]
    0x23604f0: mov    rdi,rbx
    0x23604f3: mov    rsi,QWORD PTR [rsp+0x20]
    0x23604f8: lea    rdx,[rsp+0x10]
    0x23604fd: call   1e16300 <GameEffects::Effects::DiplomacyAgendaArchipelagicState::GetIslandPercentage(GameCore::Player::Instance* const&)@plt>
    0x2360502: mov    rdi,rbx
    0x2360505: mov    rsi,rsp
    0x2360508: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x236050d: movzx  eax,al
    0x2360510: add    DWORD PTR [rsp+0x4],eax
    0x2360514: add    rbp,0x8
    0x2360518: cmp    r15,rbp
    0x236051b: jne    23604b0
    0x236051d: jmp    2360531
    0x236051f: mov    DWORD PTR [rsp+0x4],0x1
    0x2360527: mov    eax,0x1
    0x236052c: mov    QWORD PTR [rsp+0x8],rax
    0x2360531: lea    rbp,[rsp+0x10]
    0x2360536: xor    r14d,r14d
    0x2360539: xor    esi,esi
    0x236053b: mov    rdi,rbp
    0x236053e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2360543: mov    rdi,rsp
    0x2360546: mov    rsi,rbp
    0x2360549: call   1f24c70 <FixedPointT<8u>::operator==(FixedPointT<8u> const&) const@plt>
    0x236054e: test   al,al
    0x2360550: mov    rcx,QWORD PTR [rsp+0x8]
    0x2360555: mov    edx,DWORD PTR [rsp+0x4]
    0x2360559: cmovne edx,ecx
    0x236055c: mov    eax,ecx
    0x236055e: shr    eax,0x1f
    0x2360561: add    eax,ecx
    0x2360563: sar    eax,1
    0x2360565: cmp    edx,eax
    0x2360567: mov    rbx,QWORD PTR [rsp+0x20]
    0x236056c: jg     2360580
    0x236056e: lea    eax,[rcx+0x1]
    0x2360571: sub    eax,edx
    0x2360573: imul   eax,DWORD PTR [rbx+0x8c]
    0x236057a: cdq
    0x236057b: idiv   ecx
    0x236057d: mov    r14d,eax
    0x2360580: mov    ebp,DWORD PTR [rsp+0x1c]
    0x2360584: mov    rdi,rbx
    0x2360587: mov    esi,r14d
    0x236058a: call   1e8af70 <GameEffects::Effects::DiplomacyBaseEffect::SetModifierValue(int)@plt>
    0x236058f: mov    rdi,rbx
    0x2360592: mov    rsi,r12
    0x2360595: mov    edx,ebp
    0x2360597: call   1f1e1b0 <GameEffects::Effects::DiplomacySimpleEffect::Apply(GameCore::Player::Instance* const&, int)@plt>
    0x236059c: mov    al,0x1
    0x236059e: add    rsp,0x48
    0x23605a2: pop    rbx
    0x23605a3: pop    r12
    0x23605a5: pop    r13
    0x23605a7: pop    r14
    0x23605a9: pop    r15
    0x23605ab: pop    rbp
    0x23605ac: ret
    */
    throw "TODO: reconstruct 0x23603a0";
}
// XP2 pending 0x23606e0
bool GameEffects::Effects::DiplomacyAgendaArchipelagicState::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x23606e0: mov    al,0x1
    0x23606e2: ret
    */
    throw "TODO: reconstruct 0x23606e0";
}
// XP2 pending 0x23606f0
bool GameEffects::Effects::DiplomacyAgendaArchipelagicState::SupportsRemove() const {
    /* XP2 assembly
    0x23606f0: xor    eax,eax
    0x23606f2: ret
    */
    throw "TODO: reconstruct 0x23606f0";
}
// XP2 pending 0x2360700
void GameEffects::Effects::DiplomacyAgendaArchipelagicState::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x2360700: push   rbx
    0x2360701: sub    rsp,0x10
    0x2360705: mov    rax,QWORD PTR [rcx]
    0x2360708: mov    QWORD PTR [rsp],rax
    0x236070c: mov    rax,QWORD PTR [rcx+0x8]
    0x2360710: mov    QWORD PTR [rsp+0x8],rax
    0x2360715: test   rax,rax
    0x2360718: je     2360723
    0x236071a: lock add QWORD PTR [rax+0x8],0x1
    0x2360723: mov    rcx,rsp
    0x2360726: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x236072b: mov    rdi,rsp
    0x236072e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2360733: add    rsp,0x10
    0x2360737: pop    rbx
    0x2360738: ret
    0x2360739: mov    rbx,rax
    0x236073c: mov    rdi,rsp
    0x236073f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2360744: mov    rdi,rbx
    0x2360747: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2360700";
}
// XP2 pending 0x2433ca0
const char * GameEffects::Effects::DiplomacyAgendaArchipelagicState::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2433ca0: lea    rax,[rip+0xa71b22]        # 2ea57c9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x10099>
    0x2433ca7: ret
    */
    throw "TODO: reconstruct 0x2433ca0";
}
// XP2 pending 0x23605b0
GameCore::FixedPoint GameEffects::Effects::DiplomacyAgendaArchipelagicState::GetIslandPercentage(const GameEffects::PlayerReference & object) {
    /* XP2 assembly
    0x23605b0: push   rbp
    0x23605b1: push   r15
    0x23605b3: push   r14
    0x23605b5: push   r13
    0x23605b7: push   r12
    0x23605b9: push   rbx
    0x23605ba: sub    rsp,0x18
    0x23605be: mov    r13,rdx
    0x23605c1: mov    rbx,rsi
    0x23605c4: mov    r15,rdi
    0x23605c7: mov    rdi,QWORD PTR [r13+0x0]
    0x23605cb: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23605d0: mov    rdi,rax
    0x23605d3: call   1e34c60 <GameCore::Player::Stats::GetNumCities() const@plt>
    0x23605d8: mov    r12d,eax
    0x23605db: test   r12d,r12d
    0x23605de: je     23606ba
    0x23605e4: lea    r14,[rsp+0x10]
    0x23605e9: xor    esi,esi
    0x23605eb: mov    rdi,r14
    0x23605ee: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23605f3: mov    rdi,QWORD PTR [r13+0x0]
    0x23605f7: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23605fc: mov    edx,DWORD PTR [rbx+0x7c]
    0x23605ff: mov    esi,0x1
    0x2360604: mov    rdi,rax
    0x2360607: call   1facef0 <GameCore::Player::Stats::GetNumCitiesOnLandmassOfSize(int, int) const@plt>
    0x236060c: lea    esi,[rax+rax*2]
    0x236060f: lea    rbp,[rsp+0x8]
    0x2360614: mov    rdi,rbp
    0x2360617: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x236061c: mov    rdi,r14
    0x236061f: mov    rsi,rbp
    0x2360622: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2360627: mov    rdi,QWORD PTR [r13+0x0]
    0x236062b: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x2360630: mov    esi,DWORD PTR [rbx+0x7c]
    0x2360633: mov    edx,DWORD PTR [rbx+0x80]
    0x2360639: add    esi,0x1
    0x236063c: mov    rdi,rax
    0x236063f: call   1facef0 <GameCore::Player::Stats::GetNumCitiesOnLandmassOfSize(int, int) const@plt>
    0x2360644: lea    esi,[rax+rax*1]
    0x2360647: lea    rbp,[rsp+0x8]
    0x236064c: mov    rdi,rbp
    0x236064f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2360654: mov    rdi,r14
    0x2360657: mov    rsi,rbp
    0x236065a: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x236065f: mov    rdi,QWORD PTR [r13+0x0]
    0x2360663: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x2360668: mov    esi,DWORD PTR [rbx+0x80]
    0x236066e: mov    edx,DWORD PTR [rbx+0x84]
    0x2360674: add    esi,0x1
    0x2360677: mov    rdi,rax
    0x236067a: call   1facef0 <GameCore::Player::Stats::GetNumCitiesOnLandmassOfSize(int, int) const@plt>
    0x236067f: lea    rbx,[rsp+0x8]
    0x2360684: mov    rdi,rbx
    0x2360687: mov    esi,eax
    0x2360689: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x236068e: mov    rdi,r14
    0x2360691: mov    rsi,rbx
    0x2360694: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2360699: lea    esi,[r12+r12*2]
    0x236069d: lea    rbx,[rsp+0x8]
    0x23606a2: mov    rdi,rbx
    0x23606a5: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23606aa: mov    rdi,r15
    0x23606ad: mov    rsi,r14
    0x23606b0: mov    rdx,rbx
    0x23606b3: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x23606b8: jmp    23606c4
    0x23606ba: xor    esi,esi
    0x23606bc: mov    rdi,r15
    0x23606bf: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23606c4: mov    rax,r15
    0x23606c7: add    rsp,0x18
    0x23606cb: pop    rbx
    0x23606cc: pop    r12
    0x23606ce: pop    r13
    0x23606d0: pop    r14
    0x23606d2: pop    r15
    0x23606d4: pop    rbp
    0x23606d5: ret
    */
    throw "TODO: reconstruct 0x23605b0";
}
// XP2 pending 0x2360120
bool GameEffects::Effects::DiplomacyAgendaArchipelagicState::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2360120: push   r14
    0x2360122: push   rbx
    0x2360123: sub    rsp,0x98
    0x236012a: mov    rbx,rdi
    0x236012d: lea    rdi,[rsp+0x18]
    0x2360132: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x2360137: lea    rsi,[rip+0xb39a9c]        # 2e99bda <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x44aa>
    0x236013e: lea    rdi,[rsp+0x88]
    0x2360146: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x236014b: lea    rdi,[rsp+0x10]
    0x2360150: mov    esi,0x14
    0x2360155: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x236015a: mov    rdx,QWORD PTR [rsp+0x88]
    0x2360162: mov    rcx,QWORD PTR [rsp+0x90]
    0x236016a: lea    rdi,[rsp+0x8]
    0x236016f: lea    rsi,[rsp+0x18]
    0x2360174: lea    r8,[rsp+0x10]
    0x2360179: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x236017e: lea    rdi,[rsp+0x8]
    0x2360183: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2360188: mulss  xmm0,DWORD PTR [rip+0xa9d9f4]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x2360190: lea    r14,[rbx+0x78]
    0x2360194: mov    rdi,r14
    0x2360197: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x236019c: lea    rsi,[rip+0xb39a52]        # 2e99bf5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x44c5>
    0x23601a3: lea    rdi,[rsp+0x78]
    0x23601a8: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23601ad: lea    rdi,[rsp+0x10]
    0x23601b2: mov    esi,0x7
    0x23601b7: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23601bc: mov    rdx,QWORD PTR [rsp+0x78]
    0x23601c1: mov    rcx,QWORD PTR [rsp+0x80]
    0x23601c9: lea    rdi,[rsp+0x8]
    0x23601ce: lea    rsi,[rsp+0x18]
    0x23601d3: lea    r8,[rsp+0x10]
    0x23601d8: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23601dd: lea    rdi,[rsp+0x8]
    0x23601e2: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23601e7: mov    DWORD PTR [rbx+0x7c],eax
    0x23601ea: lea    rsi,[rip+0xb39a18]        # 2e99c09 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x44d9>
    0x23601f1: lea    rdi,[rsp+0x68]
    0x23601f6: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23601fb: lea    rdi,[rsp+0x10]
    0x2360200: mov    esi,0x13
    0x2360205: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x236020a: mov    rdx,QWORD PTR [rsp+0x68]
    0x236020f: mov    rcx,QWORD PTR [rsp+0x70]
    0x2360214: lea    rdi,[rsp+0x8]
    0x2360219: lea    rsi,[rsp+0x18]
    0x236021e: lea    r8,[rsp+0x10]
    0x2360223: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2360228: lea    rdi,[rsp+0x8]
    0x236022d: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2360232: mov    DWORD PTR [rbx+0x80],eax
    0x2360238: lea    rsi,[rip+0xb399df]        # 2e99c1e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x44ee>
    0x236023f: lea    rdi,[rsp+0x58]
    0x2360244: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2360249: lea    rdi,[rsp+0x10]
    0x236024e: mov    esi,0x25
    0x2360253: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2360258: mov    rdx,QWORD PTR [rsp+0x58]
    0x236025d: mov    rcx,QWORD PTR [rsp+0x60]
    0x2360262: lea    rdi,[rsp+0x8]
    0x2360267: lea    rsi,[rsp+0x18]
    0x236026c: lea    r8,[rsp+0x10]
    0x2360271: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2360276: lea    rdi,[rsp+0x8]
    0x236027b: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2360280: mov    DWORD PTR [rbx+0x84],eax
    0x2360286: lea    rsi,[rip+0xb399a5]        # 2e99c32 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4502>
    0x236028d: lea    rdi,[rsp+0x48]
    0x2360292: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2360297: lea    rdi,[rsp+0x10]
    0x236029c: mov    esi,0x8
    0x23602a1: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23602a6: mov    rdx,QWORD PTR [rsp+0x48]
    0x23602ab: mov    rcx,QWORD PTR [rsp+0x50]
    0x23602b0: lea    rdi,[rsp+0x8]
    0x23602b5: lea    rsi,[rsp+0x18]
    0x23602ba: lea    r8,[rsp+0x10]
    0x23602bf: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23602c4: lea    rdi,[rsp+0x8]
    0x23602c9: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23602ce: mov    DWORD PTR [rbx+0x88],eax
    0x23602d4: lea    rsi,[rip+0xb3996b]        # 2e99c46 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4516>
    0x23602db: lea    rdi,[rsp+0x38]
    0x23602e0: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23602e5: lea    rdi,[rsp+0x10]
    0x23602ea: mov    esi,0xfffffff8
    0x23602ef: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23602f4: mov    rdx,QWORD PTR [rsp+0x38]
    0x23602f9: mov    rcx,QWORD PTR [rsp+0x40]
    0x23602fe: lea    rdi,[rsp+0x8]
    0x2360303: lea    rsi,[rsp+0x18]
    0x2360308: lea    r8,[rsp+0x10]
    0x236030d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2360312: lea    rdi,[rsp+0x8]
    0x2360317: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x236031c: mov    DWORD PTR [rbx+0x8c],eax
    0x2360322: lea    rbx,[rsp+0x8]
    0x2360327: movss  xmm0,DWORD PTR [rip+0xa9d855]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x236032f: mov    rdi,rbx
    0x2360332: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x2360337: mov    rdi,r14
    0x236033a: mov    rsi,rbx
    0x236033d: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2360342: test   al,al
    0x2360344: cmove  rbx,r14
    0x2360348: mov    rdi,r14
    0x236034b: mov    rsi,rbx
    0x236034e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2360353: lea    rdi,[rsp+0x18]
    0x2360358: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x236035d: mov    al,0x1
    0x236035f: add    rsp,0x98
    0x2360366: pop    rbx
    0x2360367: pop    r14
    0x2360369: ret
    0x236036a: jmp    2360382
    0x236036c: jmp    2360382
    0x236036e: jmp    2360382
    0x2360370: jmp    2360382
    0x2360372: jmp    2360382
    0x2360374: jmp    2360382
    0x2360376: jmp    2360382
    0x2360378: jmp    2360382
    0x236037a: jmp    2360382
    0x236037c: jmp    2360382
    0x236037e: jmp    2360382
    0x2360380: jmp    2360382
    0x2360382: mov    rbx,rax
    0x2360385: lea    rdi,[rsp+0x18]
    0x236038a: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x236038f: mov    rdi,rbx
    0x2360392: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2360120";
}
#endif // XP2 scaffold
