
#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerNukeLover
// XP2 pending 0x2534f90
GameEffects::Requirements::PlayerNukeLover::PlayerNukeLover() {
    /* XP2 assembly
    0x2534f90: push   r14
    0x2534f92: push   rbx
    0x2534f93: push   rax
    0x2534f94: mov    rbx,rdi
    0x2534f97: call   1ec2360 <GameEffects::Requirements::SimpleRequirement::SimpleRequirement()@plt>
    0x2534f9c: mov    rax,QWORD PTR [rip+0x15d759d]        # 3b0c540 <vtable for GameEffects::Requirements::PlayerNukeLover+0xdea80>
    0x2534fa3: add    rax,0x10
    0x2534fa7: mov    QWORD PTR [rbx],rax
    0x2534faa: lea    rdi,[rbx+0x98]
    0x2534fb1: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2534fb6: add    rsp,0x8
    0x2534fba: pop    rbx
    0x2534fbb: pop    r14
    0x2534fbd: ret
    0x2534fbe: mov    r14,rax
    0x2534fc1: mov    rdi,rbx
    0x2534fc4: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2534fc9: mov    rdi,r14
    0x2534fcc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2534f90";
}
// XP2 pending 0x23884c0
GameEffects::Requirements::PlayerNukeLover::~PlayerNukeLover() {
    /* XP2 assembly
    0x23884c0: push   r15
    0x23884c2: push   r14
    0x23884c4: push   rbx
    0x23884c5: mov    rbx,rdi
    0x23884c8: mov    rax,QWORD PTR [rip+0x1784071]        # 3b0c540 <vtable for GameEffects::Requirements::PlayerNukeLover+0xdea80>
    0x23884cf: add    rax,0x10
    0x23884d3: mov    QWORD PTR [rbx],rax
    0x23884d6: lea    r14,[rbx+0x98]
    0x23884dd: mov    rdi,r14
    0x23884e0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23884e5: mov    rdi,r14
    0x23884e8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23884ed: mov    rdi,rbx
    0x23884f0: pop    rbx
    0x23884f1: pop    r14
    0x23884f3: pop    r15
    0x23884f5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23884fa: mov    r15,rax
    0x23884fd: mov    rdi,r14
    0x2388500: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2388505: mov    rdi,rbx
    0x2388508: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238850d: mov    rdi,r15
    0x2388510: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23884c0";
}
// XP2 pending 0x2388520
GameEffects::Requirements::PlayerNukeLover::~PlayerNukeLover() {
    /* XP2 assembly
    0x2388520: push   rbx
    0x2388521: mov    rbx,rdi
    0x2388524: call   1ec0290 <GameEffects::Requirements::PlayerNukeLover::~PlayerNukeLover()@plt>
    0x2388529: mov    rdi,rbx
    0x238852c: pop    rbx
    0x238852d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2388520";
}
// XP2 pending 0x2388290
const char * GameEffects::Requirements::PlayerNukeLover::GetTypeName() {
    /* XP2 assembly
    0x2388290: lea    rax,[rip+0xb149c8]        # 2e9cc5f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x752f>
    0x2388297: ret
    */
    throw "TODO: reconstruct 0x2388290";
}
// XP2 pending 0x23882a0
void GameEffects::Requirements::PlayerNukeLover::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23882a0: ret
    */
    throw "TODO: reconstruct 0x23882a0";
}
// XP2 pending 0x23882b0
bool GameEffects::Requirements::PlayerNukeLover::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x23882b0: push   r15
    0x23882b2: push   r14
    0x23882b4: push   rbx
    0x23882b5: sub    rsp,0xb0
    0x23882bc: mov    r14,rdi
    0x23882bf: lea    rdi,[rsp+0x20]
    0x23882c4: call   1e2fde0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::RequirementParameters const&)@plt>
    0x23882c9: lea    rsi,[rip+0xb149ad]        # 2e9cc7d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x754d>
    0x23882d0: lea    rdi,[rsp+0x70]
    0x23882d5: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23882da: lea    rdi,[rsp+0x8]
    0x23882df: mov    esi,0x1
    0x23882e4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23882e9: mov    rdx,QWORD PTR [rsp+0x70]
    0x23882ee: mov    rcx,QWORD PTR [rsp+0x78]
    0x23882f3: lea    rdi,[rsp+0x10]
    0x23882f8: lea    rsi,[rsp+0x20]
    0x23882fd: lea    r8,[rsp+0x8]
    0x2388302: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2388307: lea    rdi,[rsp+0x10]
    0x238830c: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2388311: mov    DWORD PTR [r14+0x88],eax
    0x2388318: lea    rsi,[rip+0xb1496c]        # 2e9cc8b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x755b>
    0x238831f: lea    rdi,[rsp+0x60]
    0x2388324: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2388329: lea    rdi,[rsp+0x8]
    0x238832e: mov    esi,0x1
    0x2388333: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2388338: mov    rdx,QWORD PTR [rsp+0x60]
    0x238833d: mov    rcx,QWORD PTR [rsp+0x68]
    0x2388342: lea    rdi,[rsp+0x10]
    0x2388347: lea    rsi,[rsp+0x20]
    0x238834c: lea    r8,[rsp+0x8]
    0x2388351: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2388356: lea    rdi,[rsp+0x10]
    0x238835b: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2388360: mov    DWORD PTR [r14+0x8c],eax
    0x2388367: lea    rsi,[rip+0xb13dd0]        # 2e9c13e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6a0e>
    0x238836e: lea    rdi,[rsp+0x50]
    0x2388373: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2388378: lea    rdi,[rsp+0x8]
    0x238837d: xor    esi,esi
    0x238837f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2388384: mov    rdx,QWORD PTR [rsp+0x50]
    0x2388389: mov    rcx,QWORD PTR [rsp+0x58]
    0x238838e: lea    rdi,[rsp+0x10]
    0x2388393: lea    rsi,[rsp+0x20]
    0x2388398: lea    r8,[rsp+0x8]
    0x238839d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23883a2: lea    rdi,[rsp+0x10]
    0x23883a7: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23883ac: mov    DWORD PTR [r14+0x90],eax
    0x23883b3: lea    rsi,[rip+0xb13d98]        # 2e9c152 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6a22>
    0x23883ba: lea    rdi,[rsp+0x40]
    0x23883bf: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23883c4: mov    rsi,QWORD PTR [rsp+0x40]
    0x23883c9: mov    rdx,QWORD PTR [rsp+0x48]
    0x23883ce: lea    rdi,[rsp+0x20]
    0x23883d3: xor    ecx,ecx
    0x23883d5: call   1f73f40 <GameEffects::ArgumentProcessor::GetBooleanValue(eastl::basic_string_view<char>, bool) const@plt>
    0x23883da: mov    BYTE PTR [r14+0x94],al
    0x23883e1: call   1e3b090 <GameEffects::Instance::GetSignals()@plt>
    0x23883e6: mov    rbx,rax
    0x23883e9: lea    r15,[rsp+0x80]
    0x23883f1: mov    rdi,r15
    0x23883f4: mov    rsi,r14
    0x23883f7: call   23884a0 <std::__1::function<void (GameCore::Player::Instance*)>::function<GameEffects::Requirements::PlayerNukeLover::OnInitialize(GameEffects::RequirementParameters const&)::$_222, void>(GameEffects::Requirements::PlayerNukeLover::OnInitialize(GameEffects::RequirementParameters const&)::$_222)>
    0x23883fc: lea    rsi,[rbx+0x990]
    0x2388403: lea    rdi,[rsp+0x10]
    0x2388408: mov    rdx,r15
    0x238840b: call   1f5dc00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance*)>)@plt>
    0x2388410: add    r14,0x98
    0x2388417: lea    rsi,[rsp+0x10]
    0x238841c: mov    rdi,r14
    0x238841f: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2388424: lea    rdi,[rsp+0x10]
    0x2388429: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238842e: lea    rdi,[rsp+0x80]
    0x2388436: call   1e855e0 <std::__1::function<void (GameCore::Player::Instance*)>::~function()@plt>
    0x238843b: lea    rdi,[rsp+0x20]
    0x2388440: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2388445: mov    al,0x1
    0x2388447: add    rsp,0xb0
    0x238844e: pop    rbx
    0x238844f: pop    r14
    0x2388451: pop    r15
    0x2388453: ret
    0x2388454: mov    rbx,rax
    0x2388457: lea    rdi,[rsp+0x10]
    0x238845c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2388461: jmp    2388466
    0x2388463: mov    rbx,rax
    0x2388466: lea    rdi,[rsp+0x80]
    0x238846e: call   1e855e0 <std::__1::function<void (GameCore::Player::Instance*)>::~function()@plt>
    0x2388473: jmp    2388484
    0x2388475: jmp    2388481
    0x2388477: jmp    2388481
    0x2388479: jmp    2388481
    0x238847b: jmp    2388481
    0x238847d: jmp    2388481
    0x238847f: jmp    2388481
    0x2388481: mov    rbx,rax
    0x2388484: lea    rdi,[rsp+0x20]
    0x2388489: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x238848e: mov    rdi,rbx
    0x2388491: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23882b0";
}
// XP2 pending 0x2388540
GameEffects::RequirementState GameEffects::Requirements::PlayerNukeLover::Test() {
    /* XP2 assembly
    0x2388540: push   rbp
    0x2388541: push   r15
    0x2388543: push   r14
    0x2388545: push   r13
    0x2388547: push   r12
    0x2388549: push   rbx
    0x238854a: push   rax
    0x238854b: mov    r15,rdi
    0x238854e: call   1e0c690 <GameEffects::Requirements::SimpleRequirement::GetContext() const@plt>
    0x2388553: mov    rdi,QWORD PTR [rax]
    0x2388556: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x238855b: mov    rcx,QWORD PTR [rax]
    0x238855e: mov    rdi,rax
    0x2388561: call   QWORD PTR [rcx+0x8]
    0x2388564: mov    r14,rax
    0x2388567: mov    rdi,r15
    0x238856a: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x238856f: mov    rdi,QWORD PTR [rax]
    0x2388572: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x2388577: mov    rcx,QWORD PTR [rax]
    0x238857a: mov    rdi,rax
    0x238857d: call   QWORD PTR [rcx+0x8]
    0x2388580: mov    r12,rax
    0x2388583: mov    rdi,r14
    0x2388586: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x238858b: mov    ebp,eax
    0x238858d: mov    rdi,r12
    0x2388590: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2388595: mov    ecx,eax
    0x2388597: mov    eax,0x1
    0x238859c: cmp    ebp,ecx
    0x238859e: je     238863a
    0x23885a4: xor    ebp,ebp
    0x23885a6: xor    r13d,r13d
    0x23885a9: nop    DWORD PTR [rax+0x0]
    0x23885b0: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x23885b5: mov    rdi,rax
    0x23885b8: mov    esi,ebp
    0x23885ba: call   1ed3bb0 <GameCore::Player::Manager::GetValidPlayer(GameCore::PlayerTypes) const@plt>
    0x23885bf: test   rax,rax
    0x23885c2: je     23885e4
    0x23885c4: mov    rdi,rax
    0x23885c7: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x23885cc: mov    rbx,rax
    0x23885cf: mov    rdi,r12
    0x23885d2: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23885d7: mov    rdi,rbx
    0x23885da: mov    esi,eax
    0x23885dc: call   1f8aa10 <GameCore::Player::Diplomacy::NukesUsedAgainstMe(GameCore::PlayerTypes) const@plt>
    0x23885e1: add    r13d,eax
    0x23885e4: add    ebp,0x1
    0x23885e7: cmp    ebp,0x40
    0x23885ea: jne    23885b0
    0x23885ec: mov    rdi,r14
    0x23885ef: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23885f4: mov    rbp,rax
    0x23885f7: mov    rdi,r12
    0x23885fa: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23885ff: mov    rdi,rbp
    0x2388602: mov    esi,eax
    0x2388604: call   1ee8660 <GameCore::Player::Stats::GetOtherPlayerKnownWMDCount(GameCore::PlayerTypes) const@plt>
    0x2388609: mov    ecx,eax
    0x238860b: imul   r13d,DWORD PTR [r15+0x88]
    0x2388613: imul   ecx,DWORD PTR [r15+0x8c]
    0x238861b: add    ecx,r13d
    0x238861e: cmp    BYTE PTR [r15+0x94],0x0
    0x2388626: mov    edx,DWORD PTR [r15+0x90]
    0x238862d: je     2388649
    0x238862f: xor    eax,eax
    0x2388631: cmp    ecx,edx
    0x2388633: jl     238863a
    0x2388635: mov    eax,0x1
    0x238863a: add    rsp,0x8
    0x238863e: pop    rbx
    0x238863f: pop    r12
    0x2388641: pop    r13
    0x2388643: pop    r14
    0x2388645: pop    r15
    0x2388647: pop    rbp
    0x2388648: ret
    0x2388649: xor    eax,eax
    0x238864b: cmp    ecx,edx
    0x238864d: jle    2388635
    0x238864f: jmp    238863a
    */
    throw "TODO: reconstruct 0x2388540";
}
// XP2 pending 0x2388660
void GameEffects::Requirements::PlayerNukeLover::OnTurnStarted(const GameEffects::PlayerReference player) {
    /* XP2 assembly
    0x2388660: push   rbp
    0x2388661: push   r14
    0x2388663: push   rbx
    0x2388664: mov    r14,rsi
    0x2388667: mov    rbx,rdi
    0x238866a: call   1e0c690 <GameEffects::Requirements::SimpleRequirement::GetContext() const@plt>
    0x238866f: mov    rdi,QWORD PTR [rax]
    0x2388672: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x2388677: mov    rcx,QWORD PTR [rax]
    0x238867a: mov    rdi,rax
    0x238867d: call   QWORD PTR [rcx+0x8]
    0x2388680: mov    rdi,rax
    0x2388683: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2388688: mov    ebp,eax
    0x238868a: mov    rdi,r14
    0x238868d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2388692: cmp    ebp,eax
    0x2388694: jne    23886a2
    0x2388696: mov    rdi,rbx
    0x2388699: pop    rbx
    0x238869a: pop    r14
    0x238869c: pop    rbp
    0x238869d: jmp    1e7f7a0 <GameEffects::Requirements::SimpleRequirement::Invalidate()@plt>
    0x23886a2: pop    rbx
    0x23886a3: pop    r14
    0x23886a5: pop    rbp
    0x23886a6: ret
    */
    throw "TODO: reconstruct 0x2388660";
}
#endif // XP2 scaffold
