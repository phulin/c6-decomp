
#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaLordMines
// XP2 pending 0x2433e40
GameEffects::Effects::DiplomacyAgendaLordMines::~DiplomacyAgendaLordMines() {
    /* XP2 assembly
    0x2433e40: push   rbx
    0x2433e41: mov    rbx,rdi
    0x2433e44: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2433e49: mov    rdi,rbx
    0x2433e4c: pop    rbx
    0x2433e4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433e40";
}
// XP2 pending 0x24d8510
GameEffects::Effects::DiplomacyAgendaLordMines::DiplomacyAgendaLordMines() {
    /* XP2 assembly
    0x24d8510: push   rbx
    0x24d8511: mov    rbx,rdi
    0x24d8514: call   1f6ef40 <GameEffects::Effects::DiplomacySimpleEffect::DiplomacySimpleEffect()@plt>
    0x24d8519: mov    rax,QWORD PTR [rip+0x163bec0]        # 3b143e0 <vtable for GameEffects::Effects::DiplomacyAgendaLordMines+0xcdc48>
    0x24d8520: add    rax,0x10
    0x24d8524: mov    QWORD PTR [rbx],rax
    0x24d8527: pop    rbx
    0x24d8528: ret
    */
    throw "TODO: reconstruct 0x24d8510";
}
// XP2 pending 0x23632e0
const char * GameEffects::Effects::DiplomacyAgendaLordMines::GetTypeName() {
    /* XP2 assembly
    0x23632e0: lea    rax,[rip+0xb36f28]        # 2e9a20f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4adf>
    0x23632e7: ret
    */
    throw "TODO: reconstruct 0x23632e0";
}
// XP2 pending 0x23632f0
void GameEffects::Effects::DiplomacyAgendaLordMines::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23632f0: ret
    */
    throw "TODO: reconstruct 0x23632f0";
}
// XP2 pending 0x2363490
bool GameEffects::Effects::DiplomacyAgendaLordMines::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x2363490: push   rbp
    0x2363491: push   r15
    0x2363493: push   r14
    0x2363495: push   r13
    0x2363497: push   r12
    0x2363499: push   rbx
    0x236349a: sub    rsp,0x28
    0x236349e: mov    r15d,edx
    0x23634a1: mov    r13,rsi
    0x23634a4: mov    rbx,rdi
    0x23634a7: mov    rdi,QWORD PTR [r13+0x0]
    0x23634ab: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x23634b0: xor    esi,esi
    0x23634b2: test   al,al
    0x23634b4: je     2363612
    0x23634ba: mov    QWORD PTR [rsp+0x8],rbx
    0x23634bf: mov    rdi,rbx
    0x23634c2: call   1e33f80 <GameEffects::Effects::DiplomacyBaseEffect::GetOwner() const@plt>
    0x23634c7: mov    rdi,rax
    0x23634ca: call   1fb1030 <GameCore::Player::Instance::GetTreasury() const@plt>
    0x23634cf: lea    rdi,[rsp+0x20]
    0x23634d4: mov    rsi,rax
    0x23634d7: call   1ecc5e0 <GameCore::Player::Treasury::GetLastIncome() const@plt>
    0x23634dc: mov    rdi,QWORD PTR [r13+0x0]
    0x23634e0: call   1fb1030 <GameCore::Player::Instance::GetTreasury() const@plt>
    0x23634e5: lea    rdi,[rsp+0x10]
    0x23634ea: mov    rsi,rax
    0x23634ed: call   1ecc5e0 <GameCore::Player::Treasury::GetLastIncome() const@plt>
    0x23634f2: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x23634f7: mov    rdi,rax
    0x23634fa: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x23634ff: mov    rbx,rax
    0x2363502: mov    rdi,rbx
    0x2363505: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x236350a: mov    rbp,rax
    0x236350d: mov    rdi,rbx
    0x2363510: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2363515: mov    r14,rax
    0x2363518: cmp    rbp,r14
    0x236351b: je     236360b
    0x2363521: mov    DWORD PTR [rsp],r15d
    0x2363525: mov    ebx,0x1
    0x236352a: mov    DWORD PTR [rsp+0x4],0x1
    0x2363532: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2363540: mov    r15,QWORD PTR [rbp+0x0]
    0x2363544: mov    rdi,r15
    0x2363547: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x236354c: mov    r12d,eax
    0x236354f: mov    rdi,QWORD PTR [r13+0x0]
    0x2363553: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2363558: cmp    r12d,eax
    0x236355b: je     236359e
    0x236355d: mov    rdi,r15
    0x2363560: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x2363565: test   al,al
    0x2363567: je     236359e
    0x2363569: add    ebx,0x1
    0x236356c: mov    rdi,r15
    0x236356f: call   1fb1030 <GameCore::Player::Instance::GetTreasury() const@plt>
    0x2363574: mov    r15d,ebx
    0x2363577: lea    rbx,[rsp+0x18]
    0x236357c: mov    rdi,rbx
    0x236357f: mov    rsi,rax
    0x2363582: call   1ecc5e0 <GameCore::Player::Treasury::GetLastIncome() const@plt>
    0x2363587: mov    rdi,rbx
    0x236358a: mov    ebx,r15d
    0x236358d: lea    rsi,[rsp+0x10]
    0x2363592: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2363597: movzx  eax,al
    0x236359a: add    DWORD PTR [rsp+0x4],eax
    0x236359e: add    rbp,0x8
    0x23635a2: cmp    r14,rbp
    0x23635a5: jne    2363540
    0x23635a7: cmp    ebx,0x1
    0x23635aa: jle    2363607
    0x23635ac: movss  xmm0,DWORD PTR [rip+0xa976b8]        # 2dfac6c <_fini+0xc98>
    0x23635b4: movaps xmm2,xmm0
    0x23635b7: mov    eax,ebx
    0x23635b9: mov    rbx,QWORD PTR [rsp+0x8]
    0x23635be: subss  xmm2,DWORD PTR [rbx+0x78]
    0x23635c3: cvtsi2ss xmm1,eax
    0x23635c7: mulss  xmm2,xmm1
    0x23635cb: cvttss2si eax,xmm2
    0x23635cf: test   eax,eax
    0x23635d1: mov    ecx,0x1
    0x23635d6: cmovg  ecx,eax
    0x23635d9: mov    eax,DWORD PTR [rsp+0x4]
    0x23635dd: cmp    eax,ecx
    0x23635df: jle    2363639
    0x23635e1: xorps  xmm2,xmm2
    0x23635e4: cvtsi2ss xmm2,eax
    0x23635e8: subss  xmm0,DWORD PTR [rbx+0x7c]
    0x23635ed: mulss  xmm0,xmm1
    0x23635f1: ucomiss xmm2,xmm0
    0x23635f4: mov    r15d,DWORD PTR [rsp]
    0x23635f8: mov    esi,0x0
    0x23635fd: jb     2363612
    0x23635ff: mov    esi,DWORD PTR [rbx+0x84]
    0x2363605: jmp    2363612
    0x2363607: mov    r15d,DWORD PTR [rsp]
    0x236360b: mov    rbx,QWORD PTR [rsp+0x8]
    0x2363610: xor    esi,esi
    0x2363612: mov    rdi,rbx
    0x2363615: call   1e8af70 <GameEffects::Effects::DiplomacyBaseEffect::SetModifierValue(int)@plt>
    0x236361a: mov    rdi,rbx
    0x236361d: mov    rsi,r13
    0x2363620: mov    edx,r15d
    0x2363623: call   1f1e1b0 <GameEffects::Effects::DiplomacySimpleEffect::Apply(GameCore::Player::Instance* const&, int)@plt>
    0x2363628: mov    al,0x1
    0x236362a: add    rsp,0x28
    0x236362e: pop    rbx
    0x236362f: pop    r12
    0x2363631: pop    r13
    0x2363633: pop    r14
    0x2363635: pop    r15
    0x2363637: pop    rbp
    0x2363638: ret
    0x2363639: mov    esi,DWORD PTR [rbx+0x80]
    0x236363f: mov    r15d,DWORD PTR [rsp]
    0x2363643: jmp    2363612
    */
    throw "TODO: reconstruct 0x2363490";
}
// XP2 pending 0x2363650
bool GameEffects::Effects::DiplomacyAgendaLordMines::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x2363650: mov    al,0x1
    0x2363652: ret
    */
    throw "TODO: reconstruct 0x2363650";
}
// XP2 pending 0x2433e60
const char * GameEffects::Effects::DiplomacyAgendaLordMines::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2433e60: lea    rax,[rip+0xa71abc]        # 2ea5923 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x101f3>
    0x2433e67: ret
    */
    throw "TODO: reconstruct 0x2433e60";
}
// XP2 pending 0x2363300
bool GameEffects::Effects::DiplomacyAgendaLordMines::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2363300: push   rbx
    0x2363301: sub    rsp,0x70
    0x2363305: mov    rbx,rdi
    0x2363308: lea    rdi,[rsp+0x10]
    0x236330d: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x2363312: lea    rsi,[rip+0xb36f1c]        # 2e9a235 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4b05>
    0x2363319: lea    rdi,[rsp+0x60]
    0x236331e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2363323: mov    rdi,rsp
    0x2363326: mov    esi,0x41
    0x236332b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2363330: mov    rdx,QWORD PTR [rsp+0x60]
    0x2363335: mov    rcx,QWORD PTR [rsp+0x68]
    0x236333a: lea    rdi,[rsp+0x8]
    0x236333f: lea    rsi,[rsp+0x10]
    0x2363344: mov    r8,rsp
    0x2363347: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x236334c: lea    rdi,[rsp+0x8]
    0x2363351: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2363356: cvtsi2ss xmm0,eax
    0x236335a: mulss  xmm0,DWORD PTR [rip+0xa9a822]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x2363362: movss  DWORD PTR [rbx+0x78],xmm0
    0x2363367: lea    rsi,[rip+0xb36ed5]        # 2e9a243 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4b13>
    0x236336e: lea    rdi,[rsp+0x50]
    0x2363373: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2363378: mov    rdi,rsp
    0x236337b: mov    esi,0x1e
    0x2363380: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2363385: mov    rdx,QWORD PTR [rsp+0x50]
    0x236338a: mov    rcx,QWORD PTR [rsp+0x58]
    0x236338f: lea    rdi,[rsp+0x8]
    0x2363394: lea    rsi,[rsp+0x10]
    0x2363399: mov    r8,rsp
    0x236339c: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23633a1: lea    rdi,[rsp+0x8]
    0x23633a6: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23633ab: xorps  xmm0,xmm0
    0x23633ae: cvtsi2ss xmm0,eax
    0x23633b2: mulss  xmm0,DWORD PTR [rip+0xa9a7ca]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x23633ba: movss  DWORD PTR [rbx+0x7c],xmm0
    0x23633bf: lea    rsi,[rip+0xb36e8e]        # 2e9a254 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4b24>
    0x23633c6: lea    rdi,[rsp+0x40]
    0x23633cb: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23633d0: mov    rdi,rsp
    0x23633d3: mov    esi,0x6
    0x23633d8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23633dd: mov    rdx,QWORD PTR [rsp+0x40]
    0x23633e2: mov    rcx,QWORD PTR [rsp+0x48]
    0x23633e7: lea    rdi,[rsp+0x8]
    0x23633ec: lea    rsi,[rsp+0x10]
    0x23633f1: mov    r8,rsp
    0x23633f4: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23633f9: lea    rdi,[rsp+0x8]
    0x23633fe: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2363403: mov    DWORD PTR [rbx+0x80],eax
    0x2363409: lea    rsi,[rip+0xb36e57]        # 2e9a267 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4b37>
    0x2363410: lea    rdi,[rsp+0x30]
    0x2363415: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x236341a: mov    rdi,rsp
    0x236341d: mov    esi,0xfffffffa
    0x2363422: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2363427: mov    rdx,QWORD PTR [rsp+0x30]
    0x236342c: mov    rcx,QWORD PTR [rsp+0x38]
    0x2363431: lea    rdi,[rsp+0x8]
    0x2363436: lea    rsi,[rsp+0x10]
    0x236343b: mov    r8,rsp
    0x236343e: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2363443: lea    rdi,[rsp+0x8]
    0x2363448: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x236344d: mov    DWORD PTR [rbx+0x84],eax
    0x2363453: lea    rdi,[rsp+0x10]
    0x2363458: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x236345d: mov    al,0x1
    0x236345f: add    rsp,0x70
    0x2363463: pop    rbx
    0x2363464: ret
    0x2363465: jmp    2363473
    0x2363467: jmp    2363473
    0x2363469: jmp    2363473
    0x236346b: jmp    2363473
    0x236346d: jmp    2363473
    0x236346f: jmp    2363473
    0x2363471: jmp    2363473
    0x2363473: mov    rbx,rax
    0x2363476: lea    rdi,[rsp+0x10]
    0x236347b: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2363480: mov    rdi,rbx
    0x2363483: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2363300";
}
#endif // XP2 scaffold
