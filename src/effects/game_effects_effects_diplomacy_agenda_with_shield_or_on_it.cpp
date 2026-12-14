
#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaWithShieldOrOnIt
// XP2 pending 0x2433fd0
GameEffects::Effects::DiplomacyAgendaWithShieldOrOnIt::~DiplomacyAgendaWithShieldOrOnIt() {
    /* XP2 assembly
    0x2433fd0: push   rbx
    0x2433fd1: mov    rbx,rdi
    0x2433fd4: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2433fd9: mov    rdi,rbx
    0x2433fdc: pop    rbx
    0x2433fdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433fd0";
}
// XP2 pending 0x24db370
GameEffects::Effects::DiplomacyAgendaWithShieldOrOnIt::DiplomacyAgendaWithShieldOrOnIt() {
    /* XP2 assembly
    0x24db370: push   rbx
    0x24db371: mov    rbx,rdi
    0x24db374: call   1f6ef40 <GameEffects::Effects::DiplomacySimpleEffect::DiplomacySimpleEffect()@plt>
    0x24db379: mov    rax,QWORD PTR [rip+0x162d6e8]        # 3b08a68 <vtable for GameEffects::Effects::DiplomacyAgendaWithShieldOrOnIt+0xc1cd0>
    0x24db380: add    rax,0x10
    0x24db384: mov    QWORD PTR [rbx],rax
    0x24db387: pop    rbx
    0x24db388: ret
    */
    throw "TODO: reconstruct 0x24db370";
}
// XP2 pending 0x2365140
const char * GameEffects::Effects::DiplomacyAgendaWithShieldOrOnIt::GetTypeName() {
    /* XP2 assembly
    0x2365140: lea    rax,[rip+0xb354ed]        # 2e9a634 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4f04>
    0x2365147: ret
    */
    throw "TODO: reconstruct 0x2365140";
}
// XP2 pending 0x2365150
void GameEffects::Effects::DiplomacyAgendaWithShieldOrOnIt::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2365150: ret
    */
    throw "TODO: reconstruct 0x2365150";
}
// XP2 pending 0x2365970
bool GameEffects::Effects::DiplomacyAgendaWithShieldOrOnIt::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x2365970: push   rbp
    0x2365971: push   r14
    0x2365973: push   rbx
    0x2365974: mov    r14d,edx
    0x2365977: mov    rbx,rsi
    0x236597a: mov    rbp,rdi
    0x236597d: mov    rdi,QWORD PTR [rbx]
    0x2365980: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2365985: mov    rdi,rbp
    0x2365988: mov    esi,eax
    0x236598a: call   1ef3350 <GameEffects::Effects::DiplomacyAgendaWithShieldOrOnIt::CalculateScore(GameCore::PlayerTypes) const@plt>
    0x236598f: mov    rdi,rbp
    0x2365992: mov    esi,eax
    0x2365994: call   1e8af70 <GameEffects::Effects::DiplomacyBaseEffect::SetModifierValue(int)@plt>
    0x2365999: mov    rdi,rbp
    0x236599c: mov    rsi,rbx
    0x236599f: mov    edx,r14d
    0x23659a2: call   1f1e1b0 <GameEffects::Effects::DiplomacySimpleEffect::Apply(GameCore::Player::Instance* const&, int)@plt>
    0x23659a7: mov    rdi,rbp
    0x23659aa: mov    rsi,rbx
    0x23659ad: mov    edx,r14d
    0x23659b0: call   1e5f5c0 <GameEffects::Effects::DiplomacySimpleEffect::Remove(GameCore::Player::Instance* const&, int)@plt>
    0x23659b5: mov    al,0x1
    0x23659b7: pop    rbx
    0x23659b8: pop    r14
    0x23659ba: pop    rbp
    0x23659bb: ret
    */
    throw "TODO: reconstruct 0x2365970";
}
// XP2 pending 0x23659c0
bool GameEffects::Effects::DiplomacyAgendaWithShieldOrOnIt::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x23659c0: push   rax
    0x23659c1: call   1e5f5c0 <GameEffects::Effects::DiplomacySimpleEffect::Remove(GameCore::Player::Instance* const&, int)@plt>
    0x23659c6: mov    al,0x1
    0x23659c8: pop    rcx
    0x23659c9: ret
    */
    throw "TODO: reconstruct 0x23659c0";
}
// XP2 pending 0x23659d0
bool GameEffects::Effects::DiplomacyAgendaWithShieldOrOnIt::SupportsRemove() const {
    /* XP2 assembly
    0x23659d0: xor    eax,eax
    0x23659d2: ret
    */
    throw "TODO: reconstruct 0x23659d0";
}
// XP2 pending 0x23659e0
void GameEffects::Effects::DiplomacyAgendaWithShieldOrOnIt::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x23659e0: push   rbx
    0x23659e1: sub    rsp,0x10
    0x23659e5: mov    rax,QWORD PTR [rcx]
    0x23659e8: mov    QWORD PTR [rsp],rax
    0x23659ec: mov    rax,QWORD PTR [rcx+0x8]
    0x23659f0: mov    QWORD PTR [rsp+0x8],rax
    0x23659f5: test   rax,rax
    0x23659f8: je     2365a03
    0x23659fa: lock add QWORD PTR [rax+0x8],0x1
    0x2365a03: mov    rcx,rsp
    0x2365a06: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x2365a0b: mov    rdi,rsp
    0x2365a0e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2365a13: add    rsp,0x10
    0x2365a17: pop    rbx
    0x2365a18: ret
    0x2365a19: mov    rbx,rax
    0x2365a1c: mov    rdi,rsp
    0x2365a1f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2365a24: mov    rdi,rbx
    0x2365a27: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23659e0";
}
// XP2 pending 0x2365480
const char * GameEffects::Effects::DiplomacyAgendaWithShieldOrOnIt::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2365480: push   rbx
    0x2365481: mov    rbx,rdi
    0x2365484: cmp    esi,0xffffffff
    0x2365487: je     23654a2
    0x2365489: mov    rdi,rbx
    0x236548c: call   1f46140 <GameEffects::Effects::DiplomacyBaseEffect::GetCurrentValue(GameCore::PlayerTypes) const@plt>
    0x2365491: cmp    eax,DWORD PTR [rbx+0x94]
    0x2365497: jle    23654ac
    0x2365499: lea    rax,[rip+0xb35237]        # 2e9a6d7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4fa7>
    0x23654a0: pop    rbx
    0x23654a1: ret
    0x23654a2: xor    eax,eax
    0x23654a4: cmp    eax,DWORD PTR [rbx+0x94]
    0x23654aa: jg     2365499
    0x23654ac: cmp    eax,DWORD PTR [rbx+0x98]
    0x23654b2: lea    rcx,[rip+0xb35259]        # 2e9a712 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4fe2>
    0x23654b9: lea    rax,[rip+0xb3528d]        # 2e9a74d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x501d>
    0x23654c0: cmovl  rax,rcx
    0x23654c4: pop    rbx
    0x23654c5: ret
    */
    throw "TODO: reconstruct 0x2365480";
}
// XP2 pending 0x2365160
bool GameEffects::Effects::DiplomacyAgendaWithShieldOrOnIt::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2365160: push   rbx
    0x2365161: sub    rsp,0xc0
    0x2365168: mov    rbx,rdi
    0x236516b: lea    rdi,[rsp+0x10]
    0x2365170: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x2365175: lea    rsi,[rip+0xb354e5]        # 2e9a661 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4f31>
    0x236517c: lea    rdi,[rsp+0xb0]
    0x2365184: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2365189: mov    rdi,rsp
    0x236518c: mov    esi,0x6
    0x2365191: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2365196: mov    rdx,QWORD PTR [rsp+0xb0]
    0x236519e: mov    rcx,QWORD PTR [rsp+0xb8]
    0x23651a6: lea    rdi,[rsp+0x8]
    0x23651ab: lea    rsi,[rsp+0x10]
    0x23651b0: mov    r8,rsp
    0x23651b3: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23651b8: lea    rdi,[rsp+0x8]
    0x23651bd: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23651c2: mov    DWORD PTR [rbx+0x78],eax
    0x23651c5: lea    rsi,[rip+0xb3481e]        # 2e999ea <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x42ba>
    0x23651cc: lea    rdi,[rsp+0xa0]
    0x23651d4: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23651d9: mov    rdi,rsp
    0x23651dc: mov    esi,0xb
    0x23651e1: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23651e6: mov    rdx,QWORD PTR [rsp+0xa0]
    0x23651ee: mov    rcx,QWORD PTR [rsp+0xa8]
    0x23651f6: lea    rdi,[rsp+0x8]
    0x23651fb: lea    rsi,[rsp+0x10]
    0x2365200: mov    r8,rsp
    0x2365203: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2365208: lea    rdi,[rsp+0x8]
    0x236520d: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2365212: mov    DWORD PTR [rbx+0x7c],eax
    0x2365215: lea    rsi,[rip+0xb35454]        # 2e9a670 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4f40>
    0x236521c: lea    rdi,[rsp+0x90]
    0x2365224: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2365229: mov    rdi,rsp
    0x236522c: mov    esi,0xfffffffc
    0x2365231: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2365236: mov    rdx,QWORD PTR [rsp+0x90]
    0x236523e: mov    rcx,QWORD PTR [rsp+0x98]
    0x2365246: lea    rdi,[rsp+0x8]
    0x236524b: lea    rsi,[rsp+0x10]
    0x2365250: mov    r8,rsp
    0x2365253: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2365258: lea    rdi,[rsp+0x8]
    0x236525d: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2365262: mov    DWORD PTR [rbx+0x80],eax
    0x2365268: lea    rsi,[rip+0xb35413]        # 2e9a682 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4f52>
    0x236526f: lea    rdi,[rsp+0x80]
    0x2365277: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x236527c: mov    rdi,rsp
    0x236527f: mov    esi,0xf
    0x2365284: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2365289: mov    rdx,QWORD PTR [rsp+0x80]
    0x2365291: mov    rcx,QWORD PTR [rsp+0x88]
    0x2365299: lea    rdi,[rsp+0x8]
    0x236529e: lea    rsi,[rsp+0x10]
    0x23652a3: mov    r8,rsp
    0x23652a6: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23652ab: lea    rdi,[rsp+0x8]
    0x23652b0: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23652b5: mov    DWORD PTR [rbx+0x84],eax
    0x23652bb: lea    rsi,[rip+0xb353df]        # 2e9a6a1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4f71>
    0x23652c2: lea    rdi,[rsp+0x70]
    0x23652c7: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23652cc: mov    rdi,rsp
    0x23652cf: mov    esi,0xfffffff8
    0x23652d4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23652d9: mov    rdx,QWORD PTR [rsp+0x70]
    0x23652de: mov    rcx,QWORD PTR [rsp+0x78]
    0x23652e3: lea    rdi,[rsp+0x8]
    0x23652e8: lea    rsi,[rsp+0x10]
    0x23652ed: mov    r8,rsp
    0x23652f0: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23652f5: lea    rdi,[rsp+0x8]
    0x23652fa: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23652ff: mov    DWORD PTR [rbx+0x88],eax
    0x2365305: lea    rsi,[rip+0xb353a9]        # 2e9a6b5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4f85>
    0x236530c: lea    rdi,[rsp+0x60]
    0x2365311: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2365316: mov    rdi,rsp
    0x2365319: mov    esi,0x1e
    0x236531e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2365323: mov    rdx,QWORD PTR [rsp+0x60]
    0x2365328: mov    rcx,QWORD PTR [rsp+0x68]
    0x236532d: lea    rdi,[rsp+0x8]
    0x2365332: lea    rsi,[rsp+0x10]
    0x2365337: mov    r8,rsp
    0x236533a: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x236533f: lea    rdi,[rsp+0x8]
    0x2365344: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2365349: mov    DWORD PTR [rbx+0x8c],eax
    0x236534f: lea    rsi,[rip+0xb346a5]        # 2e999fb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x42cb>
    0x2365356: lea    rdi,[rsp+0x50]
    0x236535b: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2365360: mov    rdi,rsp
    0x2365363: mov    esi,0xa
    0x2365368: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x236536d: mov    rdx,QWORD PTR [rsp+0x50]
    0x2365372: mov    rcx,QWORD PTR [rsp+0x58]
    0x2365377: lea    rdi,[rsp+0x8]
    0x236537c: lea    rsi,[rsp+0x10]
    0x2365381: mov    r8,rsp
    0x2365384: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2365389: lea    rdi,[rsp+0x8]
    0x236538e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2365393: mov    DWORD PTR [rbx+0x90],eax
    0x2365399: lea    rsi,[rip+0xb37082]        # 2e9c422 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6cf2>
    0x23653a0: lea    rdi,[rsp+0x40]
    0x23653a5: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23653aa: mov    rdi,rsp
    0x23653ad: mov    esi,0x5
    0x23653b2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23653b7: mov    rdx,QWORD PTR [rsp+0x40]
    0x23653bc: mov    rcx,QWORD PTR [rsp+0x48]
    0x23653c1: lea    rdi,[rsp+0x8]
    0x23653c6: lea    rsi,[rsp+0x10]
    0x23653cb: mov    r8,rsp
    0x23653ce: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23653d3: lea    rdi,[rsp+0x8]
    0x23653d8: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23653dd: mov    DWORD PTR [rbx+0x94],eax
    0x23653e3: lea    rsi,[rip+0xb37060]        # 2e9c44a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6d1a>
    0x23653ea: lea    rdi,[rsp+0x30]
    0x23653ef: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23653f4: mov    rdi,rsp
    0x23653f7: mov    esi,0xfffffffb
    0x23653fc: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2365401: mov    rdx,QWORD PTR [rsp+0x30]
    0x2365406: mov    rcx,QWORD PTR [rsp+0x38]
    0x236540b: lea    rdi,[rsp+0x8]
    0x2365410: lea    rsi,[rsp+0x10]
    0x2365415: mov    r8,rsp
    0x2365418: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x236541d: lea    rdi,[rsp+0x8]
    0x2365422: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2365427: mov    DWORD PTR [rbx+0x98],eax
    0x236542d: lea    rdi,[rsp+0x10]
    0x2365432: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2365437: mov    al,0x1
    0x2365439: add    rsp,0xc0
    0x2365440: pop    rbx
    0x2365441: ret
    0x2365442: jmp    2365464
    0x2365444: jmp    2365464
    0x2365446: jmp    2365464
    0x2365448: jmp    2365464
    0x236544a: jmp    2365464
    0x236544c: jmp    2365464
    0x236544e: jmp    2365464
    0x2365450: jmp    2365464
    0x2365452: jmp    2365464
    0x2365454: jmp    2365464
    0x2365456: jmp    2365464
    0x2365458: jmp    2365464
    0x236545a: jmp    2365464
    0x236545c: jmp    2365464
    0x236545e: jmp    2365464
    0x2365460: jmp    2365464
    0x2365462: jmp    2365464
    0x2365464: mov    rbx,rax
    0x2365467: lea    rdi,[rsp+0x10]
    0x236546c: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2365471: mov    rdi,rbx
    0x2365474: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2365160";
}
// XP2 pending 0x23654d0
int GameEffects::Effects::DiplomacyAgendaWithShieldOrOnIt::CalculateScore(GameCore::PlayerTypes otherPlayer) const {
    /* XP2 assembly
    0x23654d0: push   rbp
    0x23654d1: push   r15
    0x23654d3: push   r14
    0x23654d5: push   r13
    0x23654d7: push   r12
    0x23654d9: push   rbx
    0x23654da: sub    rsp,0x78
    0x23654de: mov    r14d,esi
    0x23654e1: mov    r13,rdi
    0x23654e4: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x23654e9: mov    rdi,rax
    0x23654ec: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x23654f1: mov    DWORD PTR [rsp+0x1c],eax
    0x23654f5: mov    rdi,r13
    0x23654f8: call   1e33f80 <GameEffects::Effects::DiplomacyBaseEffect::GetOwner() const@plt>
    0x23654fd: mov    rbx,rax
    0x2365500: mov    rdi,rbx
    0x2365503: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2365508: mov    rdi,rax
    0x236550b: mov    esi,r14d
    0x236550e: call   1fb9448 <GameCore::Player::Diplomacy::HasMet(GameCore::PlayerTypes) const@plt>
    0x2365513: xor    ebp,ebp
    0x2365515: test   al,al
    0x2365517: je     2365939
    0x236551d: mov    QWORD PTR [rsp+0x20],rbx
    0x2365522: mov    rdi,rbx
    0x2365525: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x236552a: mov    rdi,rax
    0x236552d: call   1f49a30 <GameCore::Player::Diplomacy::GetBlackboard() const@plt>
    0x2365532: mov    edi,r14d
    0x2365535: call   1f4fc50 <GameCore::Context::Globals::EditPlayer(GameCore::PlayerTypes)@plt>
    0x236553a: mov    rbx,rax
    0x236553d: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2365542: mov    rdi,rax
    0x2365545: call   1f0a5d0 <GameCore::Game::Instance::GetPlayerManager()@plt>
    0x236554a: mov    rdi,rax
    0x236554d: call   1e4ff40 <GameCore::Player::Manager::GetWasEverAliveMajorIDs() const@plt>
    0x2365552: mov    r15,rax
    0x2365555: mov    rdi,r15
    0x2365558: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x236555d: mov    rbp,rax
    0x2365560: mov    rdi,r15
    0x2365563: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2365568: mov    r15,rax
    0x236556b: cmp    rbp,r15
    0x236556e: mov    DWORD PTR [rsp+0x8],r14d
    0x2365573: mov    QWORD PTR [rsp+0x30],r13
    0x2365578: mov    r12d,0x7fffffff
    0x236557e: je     23655f2
    0x2365580: cmp    DWORD PTR [rbp+0x0],r14d
    0x2365584: je     23655e0
    0x2365586: mov    rdi,rbx
    0x2365589: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x236558e: mov    esi,DWORD PTR [rbp+0x0]
    0x2365591: mov    rdi,rax
    0x2365594: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x2365599: mov    r14d,eax
    0x236559c: mov    rdi,rbx
    0x236559f: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x23655a4: mov    esi,DWORD PTR [rbp+0x0]
    0x23655a7: mov    rdi,rax
    0x23655aa: call   1fac6a0 <GameCore::Player::Diplomacy::GetAtWarChangeTurn(GameCore::PlayerTypes) const@plt>
    0x23655af: mov    ecx,DWORD PTR [rsp+0x1c]
    0x23655b3: sub    ecx,eax
    0x23655b5: test   r14b,r14b
    0x23655b8: jne    2365732
    0x23655be: test   ecx,ecx
    0x23655c0: jg     23655c7
    0x23655c2: mov    ecx,0x1
    0x23655c7: mov    eax,DWORD PTR [r13+0x84]
    0x23655ce: cmp    ecx,eax
    0x23655d0: mov    r14d,DWORD PTR [rsp+0x8]
    0x23655d5: jle    23655d9
    0x23655d7: mov    ecx,eax
    0x23655d9: cmp    ecx,r12d
    0x23655dc: cmovle r12d,ecx
    0x23655e0: add    rbp,0x4
    0x23655e4: cmp    r15,rbp
    0x23655e7: jne    2365580
    0x23655e9: test   r12d,r12d
    0x23655ec: jle    236576b
    0x23655f2: mov    esi,DWORD PTR [r13+0x84]
    0x23655f9: cmp    r12d,esi
    0x23655fc: cmovle esi,r12d
    0x2365600: lea    rbx,[rsp+0x70]
    0x2365605: mov    rdi,rbx
    0x2365608: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x236560d: mov    esi,DWORD PTR [r13+0x84]
    0x2365614: mov    rbp,rsp
    0x2365617: mov    rdi,rbp
    0x236561a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x236561f: lea    r14,[rsp+0x38]
    0x2365624: mov    rdi,r14
    0x2365627: mov    rsi,rbx
    0x236562a: mov    rdx,rbp
    0x236562d: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x2365632: mov    esi,DWORD PTR [r13+0x80]
    0x2365639: lea    rbx,[rsp+0x18]
    0x236563e: mov    rdi,rbx
    0x2365641: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2365646: mov    rbp,rsp
    0x2365649: mov    rdi,rbp
    0x236564c: mov    rsi,r14
    0x236564f: mov    rdx,rbx
    0x2365652: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x2365657: lea    rbx,[rsp+0x18]
    0x236565c: xor    esi,esi
    0x236565e: mov    rdi,rbx
    0x2365661: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2365666: mov    rdi,rbp
    0x2365669: mov    rsi,rbx
    0x236566c: call   1f46d50 <FixedPointT<8u>::operator>=(FixedPointT<8u> const&) const@plt>
    0x2365671: test   al,al
    0x2365673: mov    r15,QWORD PTR [rsp+0x20]
    0x2365678: mov    rdi,rsp
    0x236567b: je     2365684
    0x236567d: call   1e8b4c0 <FixedPointT<8u>::Ceil() const@plt>
    0x2365682: jmp    2365689
    0x2365684: call   1eff410 <FixedPointT<8u>::Floor() const@plt>
    0x2365689: mov    r13d,eax
    0x236568c: mov    r14d,DWORD PTR [rsp+0x8]
    0x2365691: mov    rdi,r15
    0x2365694: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2365699: mov    edx,0x84c5abf2
    0x236569e: mov    ecx,0xffffffff
    0x23656a3: xor    r8d,r8d
    0x23656a6: mov    rdi,rax
    0x23656a9: mov    esi,r14d
    0x23656ac: call   1ed38f0 <GameCore::Player::Diplomacy::GetIncursionsSince(GameCore::PlayerTypes, GameCore::PromiseTypes, int, Types::Vector<GameCore::Player::IncursionData, Types::LinearAlloc::Default<1u, 0u> >*) const@plt>
    0x23656b1: test   eax,eax
    0x23656b3: jle    23657c7
    0x23656b9: lea    rbp,[rsp+0x68]
    0x23656be: mov    esi,0x1
    0x23656c3: mov    rdi,rbp
    0x23656c6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23656cb: lea    r14,[rsp+0x18]
    0x23656d0: lea    rdx,[rsp+0x38]
    0x23656d5: mov    rdi,r14
    0x23656d8: mov    rsi,rbp
    0x23656db: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x23656e0: mov    rax,QWORD PTR [rsp+0x30]
    0x23656e5: mov    esi,DWORD PTR [rax+0x78]
    0x23656e8: lea    rbp,[rsp+0x60]
    0x23656ed: mov    rdi,rbp
    0x23656f0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23656f5: lea    r15,[rsp+0x10]
    0x23656fa: mov    rdi,r15
    0x23656fd: mov    rsi,rbp
    0x2365700: mov    rdx,r14
    0x2365703: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x2365708: lea    rbp,[rsp+0x58]
    0x236570d: xor    esi,esi
    0x236570f: mov    rdi,rbp
    0x2365712: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2365717: mov    rdi,r15
    0x236571a: mov    rsi,rbp
    0x236571d: call   1f46d50 <FixedPointT<8u>::operator>=(FixedPointT<8u> const&) const@plt>
    0x2365722: lea    rdi,[rsp+0x10]
    0x2365727: test   al,al
    0x2365729: je     2365739
    0x236572b: call   1e8b4c0 <FixedPointT<8u>::Ceil() const@plt>
    0x2365730: jmp    236573e
    0x2365732: mov    r14d,DWORD PTR [rsp+0x8]
    0x2365737: jmp    236576d
    0x2365739: call   1eff410 <FixedPointT<8u>::Floor() const@plt>
    0x236573e: mov    ebp,eax
    0x2365740: test   ebp,ebp
    0x2365742: mov    r14d,DWORD PTR [rsp+0x8]
    0x2365747: mov    r15,QWORD PTR [rsp+0x20]
    0x236574c: jg     2365766
    0x236574e: mov    rdi,r15
    0x2365751: call   1e9d610 <GameCore::Player::Instance::EditDiplomacy()@plt>
    0x2365756: mov    edx,0x84c5abf2
    0x236575b: mov    rdi,rax
    0x236575e: mov    esi,r14d
    0x2365761: call   1f32010 <GameCore::Player::Diplomacy::ClearIncursionData(GameCore::PlayerTypes, GameCore::PromiseTypes)@plt>
    0x2365766: add    r13d,ebp
    0x2365769: jmp    23657c7
    0x236576b: xor    ecx,ecx
    0x236576d: mov    r15,QWORD PTR [rsp+0x20]
    0x2365772: cmp    ecx,DWORD PTR [r13+0x7c]
    0x2365776: mov    r13d,0x0
    0x236577c: jl     23657c7
    0x236577e: mov    rax,QWORD PTR [rsp+0x30]
    0x2365783: mov    r13d,DWORD PTR [rax+0x78]
    0x2365787: mov    rdi,r15
    0x236578a: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x236578f: mov    edx,0x84c5abf2
    0x2365794: mov    ecx,0xffffffff
    0x2365799: xor    r8d,r8d
    0x236579c: mov    rdi,rax
    0x236579f: mov    esi,r14d
    0x23657a2: call   1ed38f0 <GameCore::Player::Diplomacy::GetIncursionsSince(GameCore::PlayerTypes, GameCore::PromiseTypes, int, Types::Vector<GameCore::Player::IncursionData, Types::LinearAlloc::Default<1u, 0u> >*) const@plt>
    0x23657a7: test   eax,eax
    0x23657a9: jg     23657c7
    0x23657ab: mov    rdi,r15
    0x23657ae: call   1e9d610 <GameCore::Player::Instance::EditDiplomacy()@plt>
    0x23657b3: mov    edx,0x84c5abf2
    0x23657b8: mov    rdi,rax
    0x23657bb: mov    esi,r14d
    0x23657be: mov    ecx,DWORD PTR [rsp+0x1c]
    0x23657c2: call   1f51df0 <GameCore::Player::Diplomacy::AddIncursionData(GameCore::PlayerTypes, GameCore::PromiseTypes, int)@plt>
    0x23657c7: lea    rbp,[rsp+0x38]
    0x23657cc: mov    rdi,rbp
    0x23657cf: call   1f33550 <Types::Vector<GameCore::Player::IncursionData, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x23657d4: mov    rdi,r15
    0x23657d7: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x23657dc: mov    edx,0xc704ab6b
    0x23657e1: mov    ecx,0xffffffff
    0x23657e6: mov    rdi,rax
    0x23657e9: mov    esi,r14d
    0x23657ec: mov    r8,rbp
    0x23657ef: call   1ed38f0 <GameCore::Player::Diplomacy::GetIncursionsSince(GameCore::PlayerTypes, GameCore::PromiseTypes, int, Types::Vector<GameCore::Player::IncursionData, Types::LinearAlloc::Default<1u, 0u> >*) const@plt>
    0x23657f4: test   eax,eax
    0x23657f6: mov    rbx,QWORD PTR [rsp+0x30]
    0x23657fb: jle    2365906
    0x2365801: lea    rdi,[rsp+0x38]
    0x2365806: call   1e93df0 <Types::Vector<GameCore::Player::IncursionData, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x236580b: test   eax,eax
    0x236580d: je     2365906
    0x2365813: xor    ebp,ebp
    0x2365815: lea    r14,[rsp+0x38]
    0x236581a: lea    r15,[rsp+0x28]
    0x236581f: lea    r12,[rsp+0x18]
    0x2365824: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2365830: mov    rdi,r14
    0x2365833: mov    rsi,rbp
    0x2365836: call   1e23040 <Types::Vector<GameCore::Player::IncursionData, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x236583b: mov    ecx,DWORD PTR [rsp+0x1c]
    0x236583f: sub    ecx,DWORD PTR [rax]
    0x2365841: jns    2365845
    0x2365843: xor    ecx,ecx
    0x2365845: mov    esi,DWORD PTR [rbx+0x8c]
    0x236584b: cmp    ecx,esi
    0x236584d: jle    2365851
    0x236584f: mov    ecx,esi
    0x2365851: sub    esi,ecx
    0x2365853: mov    rdi,r15
    0x2365856: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x236585b: mov    esi,DWORD PTR [rbx+0x8c]
    0x2365861: mov    rdi,r12
    0x2365864: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2365869: mov    rdi,rsp
    0x236586c: mov    rsi,r15
    0x236586f: mov    rdx,r12
    0x2365872: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x2365877: mov    QWORD PTR [rsp+0x8],rbp
    0x236587c: mov    rax,rbx
    0x236587f: mov    r15,r14
    0x2365882: mov    esi,DWORD PTR [rax+0x88]
    0x2365888: lea    r14,[rsp+0x50]
    0x236588d: mov    rdi,r14
    0x2365890: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2365895: mov    rdi,r12
    0x2365898: mov    rsi,r14
    0x236589b: mov    rdx,rsp
    0x236589e: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x23658a3: xor    esi,esi
    0x23658a5: lea    rbp,[rsp+0x10]
    0x23658aa: mov    rdi,rbp
    0x23658ad: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23658b2: mov    DWORD PTR [rsp+0x20],r13d
    0x23658b7: mov    rdi,r12
    0x23658ba: mov    rsi,rbp
    0x23658bd: call   1f46d50 <FixedPointT<8u>::operator>=(FixedPointT<8u> const&) const@plt>
    0x23658c2: mov    rdi,r12
    0x23658c5: test   al,al
    0x23658c7: je     23658d0
    0x23658c9: call   1e8b4c0 <FixedPointT<8u>::Ceil() const@plt>
    0x23658ce: jmp    23658d5
    0x23658d0: call   1eff410 <FixedPointT<8u>::Floor() const@plt>
    0x23658d5: mov    r14,r15
    0x23658d8: lea    r15,[rsp+0x28]
    0x23658dd: mov    r13d,DWORD PTR [rsp+0x20]
    0x23658e2: add    r13d,eax
    0x23658e5: mov    rbp,QWORD PTR [rsp+0x8]
    0x23658ea: add    rbp,0x1
    0x23658ee: mov    rdi,r14
    0x23658f1: call   1e93df0 <Types::Vector<GameCore::Player::IncursionData, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x23658f6: mov    eax,eax
    0x23658f8: cmp    rbp,rax
    0x23658fb: mov    rbx,QWORD PTR [rsp+0x30]
    0x2365900: jb     2365830
    0x2365906: mov    eax,DWORD PTR [rbx+0x90]
    0x236590c: mov    ebp,eax
    0x236590e: neg    ebp
    0x2365910: cmp    r13d,ebp
    0x2365913: cmovge ebp,r13d
    0x2365917: cmp    ebp,eax
    0x2365919: cmovg  ebp,eax
    0x236591c: cmp    ebp,DWORD PTR [rbx+0x94]
    0x2365922: jg     236592f
    0x2365924: xor    eax,eax
    0x2365926: cmp    ebp,DWORD PTR [rbx+0x98]
    0x236592c: cmovge ebp,eax
    0x236592f: lea    rdi,[rsp+0x38]
    0x2365934: call   1f0fdd0 <Types::Vector<GameCore::Player::IncursionData, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2365939: mov    eax,ebp
    0x236593b: add    rsp,0x78
    0x236593f: pop    rbx
    0x2365940: pop    r12
    0x2365942: pop    r13
    0x2365944: pop    r14
    0x2365946: pop    r15
    0x2365948: pop    rbp
    0x2365949: ret
    0x236594a: jmp    2365952
    0x236594c: jmp    2365952
    0x236594e: jmp    2365952
    0x2365950: jmp    2365952
    0x2365952: mov    rbx,rax
    0x2365955: lea    rdi,[rsp+0x38]
    0x236595a: call   1f0fdd0 <Types::Vector<GameCore::Player::IncursionData, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x236595f: mov    rdi,rbx
    0x2365962: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23654d0";
}
#endif // XP2 scaffold
