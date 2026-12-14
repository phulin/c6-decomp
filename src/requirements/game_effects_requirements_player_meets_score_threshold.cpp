
#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerMeetsScoreThreshold
// XP2 pending 0x2387870
GameEffects::Requirements::PlayerMeetsScoreThreshold::~PlayerMeetsScoreThreshold() {
    /* XP2 assembly
    0x2387870: push   r15
    0x2387872: push   r14
    0x2387874: push   rbx
    0x2387875: mov    rbx,rdi
    0x2387878: mov    rax,QWORD PTR [rip+0x1794c19]        # 3b1c498 <vtable for GameEffects::Requirements::PlayerMeetsScoreThreshold+0xeec48>
    0x238787f: add    rax,0x10
    0x2387883: mov    QWORD PTR [rbx],rax
    0x2387886: lea    r14,[rbx+0x88]
    0x238788d: mov    rdi,r14
    0x2387890: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2387895: mov    rdi,r14
    0x2387898: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238789d: mov    rdi,rbx
    0x23878a0: pop    rbx
    0x23878a1: pop    r14
    0x23878a3: pop    r15
    0x23878a5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23878aa: mov    r15,rax
    0x23878ad: mov    rdi,r14
    0x23878b0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23878b5: mov    rdi,rbx
    0x23878b8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23878bd: mov    rdi,r15
    0x23878c0: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2387870";
}
// XP2 pending 0x23878d0
GameEffects::Requirements::PlayerMeetsScoreThreshold::~PlayerMeetsScoreThreshold() {
    /* XP2 assembly
    0x23878d0: push   rbx
    0x23878d1: mov    rbx,rdi
    0x23878d4: call   1f14e20 <GameEffects::Requirements::PlayerMeetsScoreThreshold::~PlayerMeetsScoreThreshold()@plt>
    0x23878d9: mov    rdi,rbx
    0x23878dc: pop    rbx
    0x23878dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23878d0";
}
// XP2 pending 0x2387690
void GameEffects::Requirements::PlayerMeetsScoreThreshold::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2387690: ret
    */
    throw "TODO: reconstruct 0x2387690";
}
// XP2 pending 0x23876a0
bool GameEffects::Requirements::PlayerMeetsScoreThreshold::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x23876a0: push   r15
    0x23876a2: push   r14
    0x23876a4: push   rbx
    0x23876a5: sub    rsp,0xa0
    0x23876ac: mov    r14,rdi
    0x23876af: lea    rdi,[rsp+0x50]
    0x23876b4: call   1e2fde0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::RequirementParameters const&)@plt>
    0x23876b9: lea    rsi,[rip+0xb154ee]        # 2e9cbae <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x747e>
    0x23876c0: lea    rdi,[rsp+0x40]
    0x23876c5: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23876ca: lea    rdi,[rsp+0x8]
    0x23876cf: mov    esi,0x64
    0x23876d4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23876d9: mov    rdx,QWORD PTR [rsp+0x40]
    0x23876de: mov    rcx,QWORD PTR [rsp+0x48]
    0x23876e3: lea    rdi,[rsp+0x10]
    0x23876e8: lea    rsi,[rsp+0x50]
    0x23876ed: lea    r8,[rsp+0x8]
    0x23876f2: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23876f7: lea    rdi,[rsp+0x10]
    0x23876fc: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2387701: mov    DWORD PTR [r14+0x98],eax
    0x2387708: lea    rsi,[rip+0xb154b5]        # 2e9cbc4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7494>
    0x238770f: lea    rdi,[rsp+0x30]
    0x2387714: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2387719: lea    rdi,[rsp+0x8]
    0x238771e: mov    esi,0x64
    0x2387723: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2387728: mov    rdx,QWORD PTR [rsp+0x30]
    0x238772d: mov    rcx,QWORD PTR [rsp+0x38]
    0x2387732: lea    rdi,[rsp+0x10]
    0x2387737: lea    rsi,[rsp+0x50]
    0x238773c: lea    r8,[rsp+0x8]
    0x2387741: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2387746: lea    rdi,[rsp+0x10]
    0x238774b: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2387750: mov    DWORD PTR [r14+0x9c],eax
    0x2387757: lea    rsi,[rip+0xb1547d]        # 2e9cbdb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x74ab>
    0x238775e: lea    rdi,[rsp+0x20]
    0x2387763: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2387768: lea    rdi,[rsp+0x8]
    0x238776d: mov    esi,0x64
    0x2387772: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2387777: mov    rdx,QWORD PTR [rsp+0x20]
    0x238777c: mov    rcx,QWORD PTR [rsp+0x28]
    0x2387781: lea    rdi,[rsp+0x10]
    0x2387786: lea    rsi,[rsp+0x50]
    0x238778b: lea    r8,[rsp+0x8]
    0x2387790: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2387795: lea    rdi,[rsp+0x10]
    0x238779a: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x238779f: mov    DWORD PTR [r14+0xa0],eax
    0x23877a6: call   1e3b090 <GameEffects::Instance::GetSignals()@plt>
    0x23877ab: mov    rbx,rax
    0x23877ae: lea    r15,[rsp+0x70]
    0x23877b3: mov    rdi,r15
    0x23877b6: mov    rsi,r14
    0x23877b9: call   2387850 <std::__1::function<void (GameCore::Player::Instance*)>::function<GameEffects::Requirements::PlayerMeetsScoreThreshold::OnInitialize(GameEffects::RequirementParameters const&)::$_217, void>(GameEffects::Requirements::PlayerMeetsScoreThreshold::OnInitialize(GameEffects::RequirementParameters const&)::$_217)>
    0x23877be: lea    rsi,[rbx+0x990]
    0x23877c5: lea    rdi,[rsp+0x10]
    0x23877ca: mov    rdx,r15
    0x23877cd: call   1f5dc00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance*)>)@plt>
    0x23877d2: add    r14,0x88
    0x23877d9: lea    rsi,[rsp+0x10]
    0x23877de: mov    rdi,r14
    0x23877e1: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x23877e6: lea    rdi,[rsp+0x10]
    0x23877eb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23877f0: lea    rdi,[rsp+0x70]
    0x23877f5: call   1e855e0 <std::__1::function<void (GameCore::Player::Instance*)>::~function()@plt>
    0x23877fa: lea    rdi,[rsp+0x50]
    0x23877ff: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2387804: mov    al,0x1
    0x2387806: add    rsp,0xa0
    0x238780d: pop    rbx
    0x238780e: pop    r14
    0x2387810: pop    r15
    0x2387812: ret
    0x2387813: mov    rbx,rax
    0x2387816: lea    rdi,[rsp+0x10]
    0x238781b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2387820: jmp    2387825
    0x2387822: mov    rbx,rax
    0x2387825: lea    rdi,[rsp+0x70]
    0x238782a: call   1e855e0 <std::__1::function<void (GameCore::Player::Instance*)>::~function()@plt>
    0x238782f: jmp    238783e
    0x2387831: jmp    238783b
    0x2387833: jmp    238783b
    0x2387835: jmp    238783b
    0x2387837: jmp    238783b
    0x2387839: jmp    238783b
    0x238783b: mov    rbx,rax
    0x238783e: lea    rdi,[rsp+0x50]
    0x2387843: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2387848: mov    rdi,rbx
    0x238784b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23876a0";
}
// XP2 pending 0x23878f0
GameEffects::RequirementState GameEffects::Requirements::PlayerMeetsScoreThreshold::Test() {
    /* XP2 assembly
    0x23878f0: push   rbp
    0x23878f1: push   r15
    0x23878f3: push   r14
    0x23878f5: push   r13
    0x23878f7: push   r12
    0x23878f9: push   rbx
    0x23878fa: sub    rsp,0x18
    0x23878fe: mov    r15,rdi
    0x2387901: call   1e0c690 <GameEffects::Requirements::SimpleRequirement::GetContext() const@plt>
    0x2387906: mov    rdi,QWORD PTR [rax]
    0x2387909: call   1f51c80 <GameEffects::IGameInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IGameInterface>()@plt>
    0x238790e: mov    rbx,rax
    0x2387911: mov    r14d,0x1
    0x2387917: test   rbx,rbx
    0x238791a: je     2387a03
    0x2387920: mov    rdi,r15
    0x2387923: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x2387928: mov    rbp,rax
    0x238792b: mov    rdi,QWORD PTR [rbp+0x0]
    0x238792f: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x2387934: mov    r12,rax
    0x2387937: test   r12,r12
    0x238793a: jne    2387951
    0x238793c: mov    rdi,QWORD PTR [rbp+0x0]
    0x2387940: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x2387945: mov    r12,rax
    0x2387948: test   r12,r12
    0x238794b: je     2387a03
    0x2387951: mov    rax,QWORD PTR [r12]
    0x2387955: mov    rdi,r12
    0x2387958: call   QWORD PTR [rax+0x10]
    0x238795b: mov    DWORD PTR [rsp+0xc],eax
    0x238795f: mov    rax,QWORD PTR [rbx]
    0x2387962: mov    rdi,rbx
    0x2387965: call   QWORD PTR [rax+0x8]
    0x2387968: test   rax,rax
    0x238796b: je     2387a03
    0x2387971: mov    rdi,rax
    0x2387974: call   1e18990 <GameCore::Game::Instance::GetPlayerManager() const@plt>
    0x2387979: mov    rdi,rax
    0x238797c: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x2387981: mov    rbp,rax
    0x2387984: mov    rdi,rbp
    0x2387987: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x238798c: mov    rbx,rax
    0x238798f: mov    rdi,rbp
    0x2387992: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2387997: mov    rbp,rax
    0x238799a: lea    rax,[rsp+0xc]
    0x238799f: mov    QWORD PTR [rsp+0x10],rax
    0x23879a4: cmp    rbx,rbp
    0x23879a7: je     2387a03
    0x23879a9: lea    r13,[rsp+0x10]
    0x23879ae: xchg   ax,ax
    0x23879b0: mov    rsi,QWORD PTR [rbx]
    0x23879b3: mov    rdi,r13
    0x23879b6: call   2404970 <GameEffects::Requirements::PlayerMeetsScoreThreshold::Test()::$_218::operator()(GameCore::Player::Instance const*) const>
    0x23879bb: test   al,al
    0x23879bd: jne    23879ca
    0x23879bf: add    rbx,0x8
    0x23879c3: cmp    rbp,rbx
    0x23879c6: jne    23879b0
    0x23879c8: jmp    2387a03
    0x23879ca: mov    rax,QWORD PTR [r12]
    0x23879ce: mov    rdi,r12
    0x23879d1: call   QWORD PTR [rax+0x8]
    0x23879d4: mov    rdi,rax
    0x23879d7: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x23879dc: mov    rdi,r15
    0x23879df: mov    esi,eax
    0x23879e1: call   1eb9be0 <GameEffects::Requirements::PlayerMeetsScoreThreshold::GetRequiredScoreThisDifficulty(GameCore::HandicapTypes)@plt>
    0x23879e6: mov    ebx,eax
    0x23879e8: mov    rax,QWORD PTR [r12]
    0x23879ec: mov    rdi,r12
    0x23879ef: call   QWORD PTR [rax+0x8]
    0x23879f2: mov    rdi,rax
    0x23879f5: call   1e3d8c0 <GameCore::Player::Instance::GetScore() const@plt>
    0x23879fa: xor    r14d,r14d
    0x23879fd: cmp    eax,ebx
    0x23879ff: setl   r14b
    0x2387a03: mov    eax,r14d
    0x2387a06: add    rsp,0x18
    0x2387a0a: pop    rbx
    0x2387a0b: pop    r12
    0x2387a0d: pop    r13
    0x2387a0f: pop    r14
    0x2387a11: pop    r15
    0x2387a13: pop    rbp
    0x2387a14: ret
    */
    throw "TODO: reconstruct 0x23878f0";
}
// XP2 pending 0x2387a60
void GameEffects::Requirements::PlayerMeetsScoreThreshold::OnGameTurnIncremented() {
    /* XP2 assembly
    0x2387a60: jmp    1e7f7a0 <GameEffects::Requirements::SimpleRequirement::Invalidate()@plt>
    */
    throw "TODO: reconstruct 0x2387a60";
}
// XP2 pending 0x2387a20
int GameEffects::Requirements::PlayerMeetsScoreThreshold::GetRequiredScoreThisDifficulty(GameCore::HandicapTypes eHandicap) {
    /* XP2 assembly
    0x2387a20: push   rbp
    0x2387a21: push   r14
    0x2387a23: push   rbx
    0x2387a24: mov    ebp,esi
    0x2387a26: mov    r14,rdi
    0x2387a29: call   1e9d690 <GameCore::Definitions::GetDifficultyDefinitions()@plt>
    0x2387a2e: mov    ebx,DWORD PTR [r14+0x9c]
    0x2387a35: imul   ebx,ebp
    0x2387a38: add    ebx,DWORD PTR [r14+0x98]
    0x2387a3f: mov    rdi,rax
    0x2387a42: call   1f68a60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::GetCount() const@plt>
    0x2387a47: add    eax,0xffffffff
    0x2387a4a: cmp    eax,ebp
    0x2387a4c: jne    2387a55
    0x2387a4e: add    ebx,DWORD PTR [r14+0xa0]
    0x2387a55: mov    eax,ebx
    0x2387a57: pop    rbx
    0x2387a58: pop    r14
    0x2387a5a: pop    rbp
    0x2387a5b: ret
    */
    throw "TODO: reconstruct 0x2387a20";
}
#endif // XP2 scaffold
