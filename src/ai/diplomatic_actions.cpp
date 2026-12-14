
#if 0 // XP2 scaffold
// GameCore::AI::ActionEvalVector
// XP2 pending 0x20756c0
GameCore::AI::ActionEvalVector::~ActionEvalVector() {
    /* XP2 assembly
    0x20756c0: push   rbx
    0x20756c1: mov    rbx,rdi
    0x20756c4: mov    rax,QWORD PTR [rip+0x1aa6d55]        # 3b1c420 <vtable for GameCore::AI::ActionEvalVector+0x111c20>
    0x20756cb: add    rax,0x10
    0x20756cf: mov    QWORD PTR [rbx],rax
    0x20756d2: lea    rdi,[rbx+0x28]
    0x20756d6: call   1e99a60 <Types::Vector<GameCore::AI::DiplomaticActionHandler, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticActionHandler, 64u, 1u, 0u> >::~Vector()@plt>
    0x20756db: mov    rdi,rbx
    0x20756de: pop    rbx
    0x20756df: jmp    1e147b0 <Platform::Job::~Job()@plt>
    */
    throw "TODO: reconstruct 0x20756c0";
}
// XP2 pending 0x208ec90
GameCore::AI::ActionEvalVector::~ActionEvalVector() {
    /* XP2 assembly
    0x208ec90: push   rbx
    0x208ec91: mov    rbx,rdi
    0x208ec94: call   1f4bfa0 <GameCore::AI::ActionEvalVector::~ActionEvalVector()@plt>
    0x208ec99: mov    rdi,rbx
    0x208ec9c: pop    rbx
    0x208ec9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x208ec90";
}
// XP2 pending 0x20757a0
GameCore::AI::ActionEvalVector & GameCore::AI::ActionEvalVector::operator=(GameCore::AI::ActionEvalVector &&) {
    /* XP2 assembly
    0x20757a0: push   r14
    0x20757a2: push   rbx
    0x20757a3: push   rax
    0x20757a4: mov    r14,rsi
    0x20757a7: mov    rbx,rdi
    0x20757aa: call   1e8ae10 <Platform::Job::operator=(Platform::Job const&)@plt>
    0x20757af: lea    rdi,[rbx+0x28]
    0x20757b3: lea    rsi,[r14+0x28]
    0x20757b7: call   1faf170 <Types::Vector<GameCore::AI::DiplomaticActionHandler, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticActionHandler, 64u, 1u, 0u> >::operator=(Types::Vector<GameCore::AI::DiplomaticActionHandler, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticActionHandler, 64u, 1u, 0u> >&&)@plt>
    0x20757bc: mov    al,BYTE PTR [r14+0x2250]
    0x20757c3: mov    BYTE PTR [rbx+0x2250],al
    0x20757c9: mov    rax,rbx
    0x20757cc: add    rsp,0x8
    0x20757d0: pop    rbx
    0x20757d1: pop    r14
    0x20757d3: ret
    */
    throw "TODO: reconstruct 0x20757a0";
}
// XP2 pending 0x2086380
GameCore::AI::ActionEvalVector::ActionEvalVector() {
    /* XP2 assembly
    0x2086380: push   r14
    0x2086382: push   rbx
    0x2086383: push   rax
    0x2086384: mov    rbx,rdi
    0x2086387: call   1f4b010 <Platform::Job::Job()@plt>
    0x208638c: mov    rax,QWORD PTR [rip+0x1a9608d]        # 3b1c420 <vtable for GameCore::AI::ActionEvalVector+0x111c20>
    0x2086393: add    rax,0x10
    0x2086397: mov    QWORD PTR [rbx],rax
    0x208639a: lea    rdi,[rbx+0x28]
    0x208639e: call   1ec4b70 <Types::Vector<GameCore::AI::DiplomaticActionHandler, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticActionHandler, 64u, 1u, 0u> >::Vector()@plt>
    0x20863a3: mov    BYTE PTR [rbx+0x2250],0x0
    0x20863aa: add    rsp,0x8
    0x20863ae: pop    rbx
    0x20863af: pop    r14
    0x20863b1: ret
    0x20863b2: mov    r14,rax
    0x20863b5: mov    rdi,rbx
    0x20863b8: call   1e147b0 <Platform::Job::~Job()@plt>
    0x20863bd: mov    rdi,r14
    0x20863c0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2086380";
}
// XP2 pending 0x20863d0
void GameCore::AI::ActionEvalVector::Initialize(int numPlayers) {
    /* XP2 assembly
    0x20863d0: add    rdi,0x28
    0x20863d4: movsxd rsi,esi
    0x20863d7: jmp    1f6e8a0 <Types::Vector<GameCore::AI::DiplomaticActionHandler, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticActionHandler, 64u, 1u, 0u> >::resize(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x20863d0";
}
// XP2 pending 0x206d4d0
void GameCore::AI::ActionEvalVector::Uninitialize() {
    /* XP2 assembly
    0x206d4d0: push   rbx
    0x206d4d1: mov    rbx,rdi
    0x206d4d4: lea    rdi,[rbx+0x28]
    0x206d4d8: call   1f0ad60 <Types::Vector<GameCore::AI::DiplomaticActionHandler, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticActionHandler, 64u, 1u, 0u> >::clear()@plt>
    0x206d4dd: mov    BYTE PTR [rbx+0x2250],0x0
    0x206d4e4: pop    rbx
    0x206d4e5: ret
    */
    throw "TODO: reconstruct 0x206d4d0";
}
// XP2 pending 0x20863e0
void GameCore::AI::ActionEvalVector::Execute(const uint32 nThreadID) {
    /* XP2 assembly
    0x20863e0: push   r15
    0x20863e2: push   r14
    0x20863e4: push   rbx
    0x20863e5: mov    r14,rdi
    0x20863e8: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20863ed: mov    rdi,rax
    0x20863f0: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x20863f5: lea    r15,[r14+0x28]
    0x20863f9: mov    rdi,r15
    0x20863fc: call   1e3ca80 <Types::Vector<GameCore::AI::DiplomaticActionHandler, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticActionHandler, 64u, 1u, 0u> >::begin()@plt>
    0x2086401: mov    rbx,rax
    0x2086404: mov    rdi,r15
    0x2086407: call   1f15da0 <Types::Vector<GameCore::AI::DiplomaticActionHandler, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticActionHandler, 64u, 1u, 0u> >::end()@plt>
    0x208640c: mov    r15,rax
    0x208640f: cmp    rbx,r15
    0x2086412: je     2086440
    0x2086414: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2086420: cmp    DWORD PTR [rbx+0x10],0xffffffff
    0x2086424: je     2086434
    0x2086426: cmp    DWORD PTR [rbx+0x14],0xffffffff
    0x208642a: je     2086434
    0x208642c: mov    rdi,rbx
    0x208642f: call   1f71ff0 <GameCore::AI::DiplomaticActionHandler::Execute(unsigned int)@plt>
    0x2086434: add    rbx,0x88
    0x208643b: cmp    r15,rbx
    0x208643e: jne    2086420
    0x2086440: mov    BYTE PTR [r14+0x2250],0x1
    0x2086448: pop    rbx
    0x2086449: pop    r14
    0x208644b: pop    r15
    0x208644d: ret
    */
    throw "TODO: reconstruct 0x20863e0";
}
// XP2 pending 0x206da20
bool GameCore::AI::ActionEvalVector::IsReady() const {
    /* XP2 assembly
    0x206da20: mov    al,BYTE PTR [rdi+0x2250]
    0x206da26: ret
    */
    throw "TODO: reconstruct 0x206da20";
}
// XP2 pending 0x20825a0
void GameCore::AI::ActionEvalVector::ResetTurn() {
    /* XP2 assembly
    0x20825a0: mov    BYTE PTR [rdi+0x2250],0x0
    0x20825a7: ret
    */
    throw "TODO: reconstruct 0x20825a0";
}
// XP2 pending 0x2084460
AutoVariableString GameCore::AI::ActionEvalVector::toString() const {
    /* XP2 assembly
    0x2084460: push   r14
    0x2084462: push   rbx
    0x2084463: push   rax
    0x2084464: mov    r14,rsi
    0x2084467: mov    rbx,rdi
    0x208446a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x208446f: mov    esi,0x80
    0x2084474: mov    rdi,rbx
    0x2084477: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x208447c: movzx  edx,BYTE PTR [r14+0x2250]
    0x2084484: lea    rsi,[rip+0xd81f40]        # 2e063cb <typeinfo name for GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::PlayerTypes, int, int>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::PlayerTypes, int, int))::{lambda(GameCore::PlayerTypes, int, int)#1}+0xdb>
    0x208448b: xor    eax,eax
    0x208448d: mov    rdi,rbx
    0x2084490: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2084495: add    r14,0x28
    0x2084499: mov    rdi,rbx
    0x208449c: mov    rsi,r14
    0x208449f: call   1e19cd0 <AutoVariableString& operator<< <GameCore::AI::DiplomaticActionHandler, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticActionHandler, 64u, 1u, 0u> >(AutoVariableString&, Types::Vector<GameCore::AI::DiplomaticActionHandler, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticActionHandler, 64u, 1u, 0u> > const&)@plt>
    0x20844a4: mov    rax,rbx
    0x20844a7: add    rsp,0x8
    0x20844ab: pop    rbx
    0x20844ac: pop    r14
    0x20844ae: ret
    0x20844af: mov    r14,rax
    0x20844b2: mov    rdi,rbx
    0x20844b5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20844ba: mov    rdi,r14
    0x20844bd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2084460";
}
// XP2 pending 0x206d490
GameCore::AI::ActionEvalVector::iterator GameCore::AI::ActionEvalVector::begin() {
    /* XP2 assembly
    0x206d490: add    rdi,0x28
    0x206d494: jmp    1e3ca80 <Types::Vector<GameCore::AI::DiplomaticActionHandler, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticActionHandler, 64u, 1u, 0u> >::begin()@plt>
    */
    throw "TODO: reconstruct 0x206d490";
}
// XP2 pending 0x206d4a0
GameCore::AI::ActionEvalVector::iterator GameCore::AI::ActionEvalVector::end() {
    /* XP2 assembly
    0x206d4a0: add    rdi,0x28
    0x206d4a4: jmp    1f15da0 <Types::Vector<GameCore::AI::DiplomaticActionHandler, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticActionHandler, 64u, 1u, 0u> >::end()@plt>
    */
    throw "TODO: reconstruct 0x206d4a0";
}
// XP2 pending 0x206da00
GameCore::AI::DiplomaticActionHandler & GameCore::AI::ActionEvalVector::operator[](int i) {
    /* XP2 assembly
    0x206da00: add    rdi,0x28
    0x206da04: movsxd rsi,esi
    0x206da07: jmp    1fae4d0 <Types::Vector<GameCore::AI::DiplomaticActionHandler, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticActionHandler, 64u, 1u, 0u> >::operator[](unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x206da00";
}
// XP2 pending 0x206d980
const GameCore::AI::DiplomaticActionHandler & GameCore::AI::ActionEvalVector::operator[](int i) const {
    /* XP2 assembly
    0x206d980: add    rdi,0x28
    0x206d984: movsxd rsi,esi
    0x206d987: jmp    1ea8550 <Types::Vector<GameCore::AI::DiplomaticActionHandler, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticActionHandler, 64u, 1u, 0u> >::operator[](unsigned long) const@plt>
    */
    throw "TODO: reconstruct 0x206d980";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::DeclareFriendEvaluator
// XP2 pending 0x2086450
GameCore::FixedPoint GameCore::AI::DeclareFriendEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x2086450: push   rbp
    0x2086451: push   r15
    0x2086453: push   r14
    0x2086455: push   r13
    0x2086457: push   r12
    0x2086459: push   rbx
    0x208645a: sub    rsp,0x28
    0x208645e: mov    r12,rcx
    0x2086461: mov    r15,rdx
    0x2086464: mov    r14,rsi
    0x2086467: mov    rbx,rdi
    0x208646a: mov    rdi,r15
    0x208646d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2086472: mov    rdi,r12
    0x2086475: mov    esi,eax
    0x2086477: call   1ea4cf0 <GameCore::AI::Diplomatic::IsMajorThreat(GameCore::PlayerTypes) const@plt>
    0x208647c: test   al,al
    0x208647e: je     2086494
    0x2086480: mov    rsi,QWORD PTR [rip+0x1a85f01]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x2086487: mov    rdi,rbx
    0x208648a: call   1e27920 <FixedPointT<8u>::operator-() const@plt>
    0x208648f: jmp    2086629
    0x2086494: mov    QWORD PTR [rsp+0x20],rbx
    0x2086499: mov    rbp,QWORD PTR [rip+0x1a951f8]        # 3b1b698 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_FRIENDSHIP-0xe52e0>
    0x20864a0: mov    r8d,DWORD PTR [rbp+0x0]
    0x20864a4: lea    r13,[rsp+0x18]
    0x20864a9: mov    rdi,r13
    0x20864ac: mov    rsi,r14
    0x20864af: mov    rdx,r15
    0x20864b2: mov    rcx,r12
    0x20864b5: call   1ec45b0 <GameCore::AI::DiploActions::GetActionCost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x20864ba: mov    r8d,DWORD PTR [rbp+0x0]
    0x20864be: mov    DWORD PTR [rsp],0x0
    0x20864c5: lea    rbx,[rsp+0x10]
    0x20864ca: mov    r9d,0x1
    0x20864d0: mov    rdi,rbx
    0x20864d3: mov    rdx,r15
    0x20864d6: mov    rcx,r12
    0x20864d9: call   1f46f80 <GameCore::AI::DiploActions::GetThreatValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x20864de: mov    rdi,r13
    0x20864e1: mov    rsi,rbx
    0x20864e4: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x20864e9: mov    r8d,DWORD PTR [rbp+0x0]
    0x20864ed: mov    DWORD PTR [rsp],0x1
    0x20864f4: lea    rbx,[rsp+0x10]
    0x20864f9: mov    r9d,0x1
    0x20864ff: mov    rdi,rbx
    0x2086502: mov    rdx,r15
    0x2086505: mov    rcx,r12
    0x2086508: call   1f866a0 <GameCore::AI::DiploActions::GetTrustValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x208650d: mov    rdi,r13
    0x2086510: mov    rsi,rbx
    0x2086513: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x2086518: mov    rax,QWORD PTR [r12]
    0x208651c: mov    rbx,QWORD PTR [rax+0x38]
    0x2086520: mov    rdi,r15
    0x2086523: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2086528: mov    rdi,r12
    0x208652b: mov    esi,eax
    0x208652d: call   rbx
    0x208652f: xor    ecx,ecx
    0x2086531: test   al,al
    0x2086533: mov    esi,0x14
    0x2086538: cmove  esi,ecx
    0x208653b: lea    rbx,[rsp+0x10]
    0x2086540: mov    rdi,rbx
    0x2086543: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2086548: mov    rdi,r13
    0x208654b: mov    rsi,rbx
    0x208654e: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x2086553: mov    rdi,r14
    0x2086556: call   1e9f9c0 <GameCore::Player::Instance::GetMilitaryAI() const@plt>
    0x208655b: mov    rbx,rax
    0x208655e: mov    rdi,r15
    0x2086561: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2086566: xor    edx,edx
    0x2086568: xor    ecx,ecx
    0x208656a: mov    r8d,0xffffffff
    0x2086570: mov    rdi,rbx
    0x2086573: mov    esi,eax
    0x2086575: call   1fb8d90 <GameCore::AI::Military::HasOperationAgainst(GameCore::PlayerTypes, bool, int, GameCore::AI::Operation::OPERATION_POINTS) const@plt>
    0x208657a: test   al,al
    0x208657c: je     208659d
    0x208657e: lea    rbx,[rsp+0x10]
    0x2086583: mov    esi,0x1e
    0x2086588: mov    rdi,rbx
    0x208658b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2086590: lea    rdi,[rsp+0x18]
    0x2086595: mov    rsi,rbx
    0x2086598: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x208659d: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20865a2: mov    rdi,rax
    0x20865a5: call   1f67580 <GameCore::Player::Manager::GetAliveMajorIDs() const@plt>
    0x20865aa: mov    rbp,rax
    0x20865ad: mov    rdi,rbp
    0x20865b0: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x20865b5: mov    rbx,rax
    0x20865b8: mov    rdi,rbp
    0x20865bb: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x20865c0: mov    rbp,rax
    0x20865c3: cmp    rbx,rbp
    0x20865c6: je     2086617
    0x20865c8: lea    r15,[rsp+0x10]
    0x20865cd: lea    r12,[rsp+0x18]
    0x20865d2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20865e0: mov    rdi,r14
    0x20865e3: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20865e8: mov    esi,DWORD PTR [rbx]
    0x20865ea: mov    rdi,rax
    0x20865ed: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x20865f2: test   al,al
    0x20865f4: je     208660e
    0x20865f6: mov    esi,0x5
    0x20865fb: mov    rdi,r15
    0x20865fe: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2086603: mov    rdi,r12
    0x2086606: mov    rsi,r15
    0x2086609: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x208660e: add    rbx,0x4
    0x2086612: cmp    rbp,rbx
    0x2086615: jne    20865e0
    0x2086617: lea    rsi,[rsp+0x18]
    0x208661c: mov    rbx,QWORD PTR [rsp+0x20]
    0x2086621: mov    rdi,rbx
    0x2086624: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2086629: mov    rax,rbx
    0x208662c: add    rsp,0x28
    0x2086630: pop    rbx
    0x2086631: pop    r12
    0x2086633: pop    r13
    0x2086635: pop    r14
    0x2086637: pop    r15
    0x2086639: pop    rbp
    0x208663a: ret
    */
    throw "TODO: reconstruct 0x2086450";
}
// XP2 pending 0x2086640
GameCore::FixedPoint GameCore::AI::DeclareFriendEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x2086640: push   rbp
    0x2086641: push   r15
    0x2086643: push   r14
    0x2086645: push   r13
    0x2086647: push   r12
    0x2086649: push   rbx
    0x208664a: sub    rsp,0x28
    0x208664e: mov    r15,rcx
    0x2086651: mov    r12,rdx
    0x2086654: mov    r13,rsi
    0x2086657: mov    rbx,rdi
    0x208665a: mov    rdi,r12
    0x208665d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2086662: mov    rdi,r15
    0x2086665: mov    esi,eax
    0x2086667: call   1ea4cf0 <GameCore::AI::Diplomatic::IsMajorThreat(GameCore::PlayerTypes) const@plt>
    0x208666c: test   al,al
    0x208666e: je     208667f
    0x2086670: xor    esi,esi
    0x2086672: mov    rdi,rbx
    0x2086675: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208667a: jmp    20867b9
    0x208667f: mov    QWORD PTR [rsp+0x20],rbx
    0x2086684: mov    rbx,QWORD PTR [rip+0x1a9500d]        # 3b1b698 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_FRIENDSHIP-0xe52e0>
    0x208668b: mov    r8d,DWORD PTR [rbx]
    0x208668e: lea    r14,[rsp+0x18]
    0x2086693: mov    rdi,r14
    0x2086696: mov    rsi,r13
    0x2086699: mov    rdx,r12
    0x208669c: mov    rcx,r15
    0x208669f: call   1f69890 <GameCore::AI::DiploActions::GetActionWorth(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x20866a4: mov    r8d,DWORD PTR [rbx]
    0x20866a7: mov    DWORD PTR [rsp],0x0
    0x20866ae: lea    rbp,[rsp+0x10]
    0x20866b3: mov    r9d,0x1
    0x20866b9: mov    rdi,rbp
    0x20866bc: mov    rdx,r12
    0x20866bf: mov    rcx,r15
    0x20866c2: call   1f46f80 <GameCore::AI::DiploActions::GetThreatValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x20866c7: mov    rdi,r14
    0x20866ca: mov    rsi,rbp
    0x20866cd: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20866d2: mov    r8d,DWORD PTR [rbx]
    0x20866d5: mov    DWORD PTR [rsp],0x1
    0x20866dc: lea    rbp,[rsp+0x10]
    0x20866e1: mov    r9d,0x1
    0x20866e7: mov    rdi,rbp
    0x20866ea: mov    rdx,r12
    0x20866ed: mov    rcx,r15
    0x20866f0: call   1f866a0 <GameCore::AI::DiploActions::GetTrustValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x20866f5: mov    rdi,r14
    0x20866f8: mov    rsi,rbp
    0x20866fb: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2086700: mov    rax,QWORD PTR [r15]
    0x2086703: mov    rbx,QWORD PTR [rax+0x38]
    0x2086707: mov    rdi,r12
    0x208670a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208670f: mov    rdi,r15
    0x2086712: mov    esi,eax
    0x2086714: call   rbx
    0x2086716: xor    ecx,ecx
    0x2086718: test   al,al
    0x208671a: mov    esi,0x14
    0x208671f: cmove  esi,ecx
    0x2086722: lea    rbp,[rsp+0x10]
    0x2086727: mov    rdi,rbp
    0x208672a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208672f: mov    rdi,r14
    0x2086732: mov    rsi,rbp
    0x2086735: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x208673a: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x208673f: mov    rdi,rax
    0x2086742: call   1f67580 <GameCore::Player::Manager::GetAliveMajorIDs() const@plt>
    0x2086747: mov    rbp,rax
    0x208674a: mov    rdi,rbp
    0x208674d: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2086752: mov    rbx,rax
    0x2086755: mov    rdi,rbp
    0x2086758: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x208675d: mov    rbp,rax
    0x2086760: cmp    rbx,rbp
    0x2086763: je     20867a7
    0x2086765: lea    r15,[rsp+0x10]
    0x208676a: lea    r12,[rsp+0x18]
    0x208676f: nop
    0x2086770: mov    rdi,r13
    0x2086773: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2086778: mov    esi,DWORD PTR [rbx]
    0x208677a: mov    rdi,rax
    0x208677d: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x2086782: test   al,al
    0x2086784: je     208679e
    0x2086786: mov    esi,0x14
    0x208678b: mov    rdi,r15
    0x208678e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2086793: mov    rdi,r12
    0x2086796: mov    rsi,r15
    0x2086799: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x208679e: add    rbx,0x4
    0x20867a2: cmp    rbp,rbx
    0x20867a5: jne    2086770
    0x20867a7: lea    rsi,[rsp+0x18]
    0x20867ac: mov    rbx,QWORD PTR [rsp+0x20]
    0x20867b1: mov    rdi,rbx
    0x20867b4: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20867b9: mov    rax,rbx
    0x20867bc: add    rsp,0x28
    0x20867c0: pop    rbx
    0x20867c1: pop    r12
    0x20867c3: pop    r13
    0x20867c5: pop    r14
    0x20867c7: pop    r15
    0x20867c9: pop    rbp
    0x20867ca: ret
    */
    throw "TODO: reconstruct 0x2086640";
}
// XP2 pending 0x20867d0
bool GameCore::AI::DeclareFriendEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool isPrepped) {
    /* XP2 assembly
    0x20867d0: push   rbp
    0x20867d1: push   r15
    0x20867d3: push   r14
    0x20867d5: push   r12
    0x20867d7: push   rbx
    0x20867d8: mov    r15,rsi
    0x20867db: mov    r14,rdi
    0x20867de: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20867e3: mov    rbx,rax
    0x20867e6: mov    rax,QWORD PTR [rip+0x1a94eab]        # 3b1b698 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_FRIENDSHIP-0xe52e0>
    0x20867ed: mov    ebp,DWORD PTR [rax]
    0x20867ef: mov    rdi,r15
    0x20867f2: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20867f7: xor    r12d,r12d
    0x20867fa: mov    ecx,0x0
    0x20867ff: mov    r8d,0x0
    0x2086805: mov    r9d,0x0
    0x208680b: mov    rdi,rbx
    0x208680e: mov    esi,ebp
    0x2086810: mov    edx,eax
    0x2086812: push   0x1
    0x2086814: push   0x0
    0x2086816: call   1f32520 <GameCore::Player::Diplomacy::IsDiplomaticActionValid(GameCore::AI::DiplomaticActions, GameCore::PlayerTypes, bool, bool, bool, Data::TypedVariantMap*, bool) const@plt>
    0x208681b: add    rsp,0x10
    0x208681f: test   al,al
    0x2086821: je     2086878
    0x2086823: mov    rdi,r15
    0x2086826: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x208682b: test   al,al
    0x208682d: je     2086875
    0x208682f: mov    rdi,r14
    0x2086832: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2086837: mov    rbx,rax
    0x208683a: mov    rdi,r15
    0x208683d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2086842: mov    rdi,rbx
    0x2086845: mov    esi,eax
    0x2086847: call   1f6f310 <GameCore::Player::Diplomacy::GetLastTurnOfferedDeal(GameCore::PlayerTypes) const@plt>
    0x208684c: mov    ebx,eax
    0x208684e: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2086853: mov    rdi,rax
    0x2086856: call   1f4dc70 <GameCore::Game::GlobalParameters::AI_TURNS_BETWEEN_FRIENDSHIP_OFFERS() const@plt>
    0x208685b: mov    ebp,eax
    0x208685d: add    ebp,ebx
    0x208685f: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2086864: mov    rdi,rax
    0x2086867: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x208686c: cmp    ebp,eax
    0x208686e: jle    2086875
    0x2086870: xor    r12d,r12d
    0x2086873: jmp    2086878
    0x2086875: mov    r12b,0x1
    0x2086878: mov    eax,r12d
    0x208687b: pop    rbx
    0x208687c: pop    r12
    0x208687e: pop    r14
    0x2086880: pop    r15
    0x2086882: pop    rbp
    0x2086883: ret
    */
    throw "TODO: reconstruct 0x20867d0";
}
// XP2 pending 0x2092f30
void GameCore::AI::DeclareFriendEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    /* XP2 assembly
    0x2092f30: ret
    */
    throw "TODO: reconstruct 0x2092f30";
}
// XP2 pending 0x2086890
void GameCore::AI::DeclareFriendEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x2086890: push   rbp
    0x2086891: push   r14
    0x2086893: push   rbx
    0x2086894: mov    r14,rsi
    0x2086897: mov    rbx,rdi
    0x208689a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208689f: mov    ebp,eax
    0x20868a1: mov    rdi,r14
    0x20868a4: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20868a9: mov    edx,0x1
    0x20868ae: xor    ecx,ecx
    0x20868b0: mov    edi,ebp
    0x20868b2: mov    esi,eax
    0x20868b4: call   1e50e90 <GameCore::Diplomacy::Action::SetFriend::Create(GameCore::PlayerTypes, GameCore::PlayerTypes, bool, bool)@plt>
    0x20868b9: mov    rdi,rax
    0x20868bc: call   1f3a160 <GameCore::Diplomacy::Manager::SendAction(GameCore::Diplomacy::Action::Instance*)@plt>
    0x20868c1: mov    rdi,rbx
    0x20868c4: call   1e9d610 <GameCore::Player::Instance::EditDiplomacy()@plt>
    0x20868c9: mov    rbx,rax
    0x20868cc: mov    rdi,r14
    0x20868cf: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20868d4: mov    ebp,eax
    0x20868d6: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20868db: mov    rdi,rax
    0x20868de: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x20868e3: mov    rdi,rbx
    0x20868e6: mov    esi,ebp
    0x20868e8: mov    edx,eax
    0x20868ea: pop    rbx
    0x20868eb: pop    r14
    0x20868ed: pop    rbp
    0x20868ee: jmp    1f53ae0 <GameCore::Player::Diplomacy::SetLastTurnOfferedDeal(GameCore::PlayerTypes, int)@plt>
    */
    throw "TODO: reconstruct 0x2086890";
}
// XP2 pending 0x2092f40
GameCore::FixedPoint GameCore::AI::DeclareFriendEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x2092f40: push   rbx
    0x2092f41: mov    rbx,rdi
    0x2092f44: xor    esi,esi
    0x2092f46: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2092f4b: mov    rax,rbx
    0x2092f4e: pop    rbx
    0x2092f4f: ret
    */
    throw "TODO: reconstruct 0x2092f40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::DeclareWarEvaluator
// XP2 pending 0x2092b70
GameCore::FixedPoint GameCore::AI::DeclareWarEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *, GameCore::WarTypes) {
    /* XP2 assembly
    0x2092b70: push   rbx
    0x2092b71: mov    rbx,rdi
    0x2092b74: xor    esi,esi
    0x2092b76: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2092b7b: mov    rax,rbx
    0x2092b7e: pop    rbx
    0x2092b7f: ret
    */
    throw "TODO: reconstruct 0x2092b70";
}
// XP2 pending 0x2086900
GameCore::FixedPoint GameCore::AI::DeclareWarEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo, GameCore::WarTypes warType) {
    /* XP2 assembly
    0x2086900: push   rbp
    0x2086901: push   r15
    0x2086903: push   r14
    0x2086905: push   r13
    0x2086907: push   r12
    0x2086909: push   rbx
    0x208690a: sub    rsp,0x28
    0x208690e: mov    r15d,r8d
    0x2086911: mov    r13,rcx
    0x2086914: mov    r12,rdx
    0x2086917: mov    rbp,rsi
    0x208691a: mov    rbx,rdi
    0x208691d: mov    rax,QWORD PTR [rip+0x1a886c4]        # 3b0efe8 <GameCore::AI::ms_bForceDeclarWarWithHuman-0xf1988>
    0x2086924: cmp    BYTE PTR [rax],0x0
    0x2086927: je     2086953
    0x2086929: mov    rdi,rbp
    0x208692c: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x2086931: test   al,al
    0x2086933: jne    2086953
    0x2086935: mov    rdi,r12
    0x2086938: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x208693d: test   al,al
    0x208693f: je     2086953
    0x2086941: mov    esi,0x14
    0x2086946: mov    rdi,rbx
    0x2086949: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208694e: jmp    2086b89
    0x2086953: mov    QWORD PTR [rsp+0x18],rbx
    0x2086958: mov    ebx,0xffffffff
    0x208695d: cmp    r15d,0x21d37fe7
    0x2086964: jg     20869a2
    0x2086966: cmp    r15d,0xfff75c0d
    0x208696d: jle    20869cf
    0x208696f: cmp    r15d,0xfff75c0e
    0x2086976: je     2086a05
    0x208697c: cmp    r15d,0x9e5f2ae
    0x2086983: je     2086a0e
    0x2086989: cmp    r15d,0x114b1c94
    0x2086990: jne    2086a3b
    0x2086996: mov    rax,QWORD PTR [rip+0x1a92a33]        # 3b193d0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR-0xe7610>
    0x208699d: jmp    2086a39
    0x20869a2: cmp    r15d,0x4599ae3e
    0x20869a9: jle    20869ea
    0x20869ab: cmp    r15d,0x4599ae3f
    0x20869b2: je     2086a17
    0x20869b4: cmp    r15d,0x75729ccc
    0x20869bb: je     2086a20
    0x20869bd: cmp    r15d,0x73b8c966
    0x20869c4: jne    2086a3b
    0x20869c6: mov    rax,QWORD PTR [rip+0x1a8d88b]        # 3b14258 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_FORMAL_WAR-0xec77c>
    0x20869cd: jmp    2086a39
    0x20869cf: cmp    r15d,0xab59e8ec
    0x20869d6: je     2086a29
    0x20869d8: cmp    r15d,0xd75800ed
    0x20869df: jne    2086a3b
    0x20869e1: mov    rax,QWORD PTR [rip+0x1a802b8]        # 3b06ca0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR-0xf9d4c>
    0x20869e8: jmp    2086a39
    0x20869ea: cmp    r15d,0x21d37fe8
    0x20869f1: je     2086a32
    0x20869f3: cmp    r15d,0x38eb3cec
    0x20869fa: jne    2086a3b
    0x20869fc: mov    rax,QWORD PTR [rip+0x1a9a79d]        # 3b211a0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION-0xdf850>
    0x2086a03: jmp    2086a39
    0x2086a05: mov    rax,QWORD PTR [rip+0x1a9b464]        # 3b21e70 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR-0xdeb6c>
    0x2086a0c: jmp    2086a39
    0x2086a0e: mov    rax,QWORD PTR [rip+0x1a890db]        # 3b0faf0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_HOLY_WAR-0xf0ee8>
    0x2086a15: jmp    2086a39
    0x2086a17: mov    rax,QWORD PTR [rip+0x1a8a1da]        # 3b10bf8 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR-0xefdf0>
    0x2086a1e: jmp    2086a39
    0x2086a20: mov    rax,QWORD PTR [rip+0x1a84391]        # 3b0adb8 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR-0xf5c2c>
    0x2086a27: jmp    2086a39
    0x2086a29: mov    rax,QWORD PTR [rip+0x1a95b30]        # 3b1c560 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR-0xe4494>
    0x2086a30: jmp    2086a39
    0x2086a32: mov    rax,QWORD PTR [rip+0x1a8cdd7]        # 3b13810 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR-0xed1c0>
    0x2086a39: mov    ebx,DWORD PTR [rax]
    0x2086a3b: mov    rdi,r13
    0x2086a3e: mov    esi,ebx
    0x2086a40: call   1f26950 <GameCore::AI::Diplomatic::GetActionDesirability(GameCore::AI::DiplomaticActions) const@plt>
    0x2086a45: mov    r14d,eax
    0x2086a48: test   r14d,r14d
    0x2086a4b: je     2086ae6
    0x2086a51: cmp    r14d,0xffffffff
    0x2086a55: je     2086b07
    0x2086a5b: mov    rdi,r13
    0x2086a5e: call   1e08e50 <GameCore::AI::Diplomatic::GetDiploActionEvaluators() const@plt>
    0x2086a63: mov    rbx,rax
    0x2086a66: mov    rdi,r12
    0x2086a69: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2086a6e: mov    rdi,rbx
    0x2086a71: mov    esi,eax
    0x2086a73: call   1e00e80 <GameCore::AI::ActionEvalVector::operator[](int) const@plt>
    0x2086a78: mov    rdi,rsp
    0x2086a7b: mov    rsi,rax
    0x2086a7e: call   1f47f70 <GameCore::AI::DiplomaticActionHandler::GetWarValue() const@plt>
    0x2086a83: mov    rdi,r13
    0x2086a86: call   1e08e50 <GameCore::AI::Diplomatic::GetDiploActionEvaluators() const@plt>
    0x2086a8b: mov    rbx,rax
    0x2086a8e: mov    rdi,r12
    0x2086a91: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2086a96: mov    rdi,rbx
    0x2086a99: mov    esi,eax
    0x2086a9b: call   1e00e80 <GameCore::AI::ActionEvalVector::operator[](int) const@plt>
    0x2086aa0: lea    rbx,[rsp+0x10]
    0x2086aa5: mov    rdi,rbx
    0x2086aa8: mov    rsi,rax
    0x2086aab: call   1e45410 <GameCore::AI::DiplomaticActionHandler::GetWarCost() const@plt>
    0x2086ab0: cmp    r14d,0x1
    0x2086ab4: jne    2086b10
    0x2086ab6: lea    rbp,[rsp+0x8]
    0x2086abb: xor    esi,esi
    0x2086abd: mov    rdi,rbp
    0x2086ac0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2086ac5: mov    rdi,rbx
    0x2086ac8: mov    rsi,rbp
    0x2086acb: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2086ad0: test   al,al
    0x2086ad2: cmove  rbp,rbx
    0x2086ad6: mov    rdi,rbx
    0x2086ad9: mov    rsi,rbp
    0x2086adc: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2086ae1: jmp    2086b6e
    0x2086ae6: mov    rdi,r12
    0x2086ae9: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2086aee: mov    rdi,r13
    0x2086af1: mov    esi,eax
    0x2086af3: mov    edx,ebx
    0x2086af5: call   1e6c880 <GameCore::AI::Diplomatic::GetPartnerActionPreference(GameCore::PlayerTypes, GameCore::AI::DiplomaticActions) const@plt>
    0x2086afa: mov    r14d,eax
    0x2086afd: cmp    r14d,0xffffffff
    0x2086b01: jne    2086a5b
    0x2086b07: mov    rsi,QWORD PTR [rip+0x1a8587a]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x2086b0e: jmp    2086b7c
    0x2086b10: mov    rdi,rsp
    0x2086b13: lea    rsi,[rsp+0x10]
    0x2086b18: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2086b1d: mov    rdi,r12
    0x2086b20: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2086b25: mov    rdi,r13
    0x2086b28: mov    esi,eax
    0x2086b2a: call   1ea4cf0 <GameCore::AI::Diplomatic::IsMajorThreat(GameCore::PlayerTypes) const@plt>
    0x2086b2f: test   al,al
    0x2086b31: jne    2086b79
    0x2086b33: mov    rdi,rbp
    0x2086b36: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x2086b3b: lea    r14,[rsp+0x20]
    0x2086b40: mov    rdi,r14
    0x2086b43: mov    rsi,rax
    0x2086b46: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x2086b4b: mov    rdi,r12
    0x2086b4e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2086b53: lea    rbx,[rsp+0x8]
    0x2086b58: xor    ecx,ecx
    0x2086b5a: mov    rdi,rbx
    0x2086b5d: mov    esi,r15d
    0x2086b60: mov    rdx,r14
    0x2086b63: mov    r8,rbp
    0x2086b66: mov    r9d,eax
    0x2086b69: call   1f221d0 <GameCore::AI::ValueManager::WarmongerCost(GameCore::WarTypes, FixedPointT<8u>, int, GameCore::Player::Instance const&, GameCore::PlayerTypes)@plt>
    0x2086b6e: mov    rdi,rsp
    0x2086b71: mov    rsi,rbx
    0x2086b74: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2086b79: mov    rsi,rsp
    0x2086b7c: mov    rbx,QWORD PTR [rsp+0x18]
    0x2086b81: mov    rdi,rbx
    0x2086b84: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2086b89: mov    rax,rbx
    0x2086b8c: add    rsp,0x28
    0x2086b90: pop    rbx
    0x2086b91: pop    r12
    0x2086b93: pop    r13
    0x2086b95: pop    r14
    0x2086b97: pop    r15
    0x2086b99: pop    rbp
    0x2086b9a: ret
    */
    throw "TODO: reconstruct 0x2086900";
}
// XP2 pending 0x2086ba0
bool GameCore::AI::DeclareWarEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool isPrepped, GameCore::WarTypes warType) {
    /* XP2 assembly
    0x2086ba0: push   rbp
    0x2086ba1: push   r15
    0x2086ba3: push   r14
    0x2086ba5: push   r12
    0x2086ba7: push   rbx
    0x2086ba8: sub    rsp,0x10
    0x2086bac: mov    r12d,ecx
    0x2086baf: mov    r15d,edx
    0x2086bb2: mov    r14,rsi
    0x2086bb5: mov    rbx,rdi
    0x2086bb8: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2086bbd: mov    rbp,rax
    0x2086bc0: mov    rdi,r14
    0x2086bc3: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2086bc8: mov    QWORD PTR [rsp],0x0
    0x2086bd0: xor    ecx,ecx
    0x2086bd2: xor    r8d,r8d
    0x2086bd5: mov    r9d,0xffffffff
    0x2086bdb: mov    rdi,rbp
    0x2086bde: mov    esi,eax
    0x2086be0: mov    edx,r12d
    0x2086be3: call   1eabcc0 <GameCore::Player::Diplomacy::CanDeclareWarOn(GameCore::PlayerTypes, GameCore::WarTypes, bool, bool, int, Data::TypedVariantMap*) const@plt>
    0x2086be8: test   al,al
    0x2086bea: je     2086c27
    0x2086bec: test   r15b,r15b
    0x2086bef: je     2086c27
    0x2086bf1: mov    rdi,rbx
    0x2086bf4: call   1e9f9c0 <GameCore::Player::Instance::GetMilitaryAI() const@plt>
    0x2086bf9: mov    rbx,rax
    0x2086bfc: mov    rdi,r14
    0x2086bff: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2086c04: mov    edx,0x1
    0x2086c09: xor    ecx,ecx
    0x2086c0b: mov    r8d,0xffffffff
    0x2086c11: mov    rdi,rbx
    0x2086c14: mov    esi,eax
    0x2086c16: add    rsp,0x10
    0x2086c1a: pop    rbx
    0x2086c1b: pop    r12
    0x2086c1d: pop    r14
    0x2086c1f: pop    r15
    0x2086c21: pop    rbp
    0x2086c22: jmp    1fb8d90 <GameCore::AI::Military::HasOperationAgainst(GameCore::PlayerTypes, bool, int, GameCore::AI::Operation::OPERATION_POINTS) const@plt>
    0x2086c27: add    rsp,0x10
    0x2086c2b: pop    rbx
    0x2086c2c: pop    r12
    0x2086c2e: pop    r14
    0x2086c30: pop    r15
    0x2086c32: pop    rbp
    0x2086c33: ret
    */
    throw "TODO: reconstruct 0x2086ba0";
}
// XP2 pending 0x2086c40
void GameCore::AI::DeclareWarEvaluator::PrepareAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x2086c40: push   rbp
    0x2086c41: push   r15
    0x2086c43: push   r14
    0x2086c45: push   r13
    0x2086c47: push   r12
    0x2086c49: push   rbx
    0x2086c4a: push   rax
    0x2086c4b: mov    QWORD PTR [rsp],rsi
    0x2086c4f: mov    r12,rdi
    0x2086c52: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2086c57: mov    rdi,rax
    0x2086c5a: call   1fb9790 <GameCore::Player::Manager::GetAliveMajorsCount() const@plt>
    0x2086c5f: mov    r15d,eax
    0x2086c62: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2086c67: mov    rdi,rax
    0x2086c6a: call   1f67580 <GameCore::Player::Manager::GetAliveMajorIDs() const@plt>
    0x2086c6f: mov    rbx,rax
    0x2086c72: mov    rdi,rbx
    0x2086c75: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2086c7a: mov    rbp,rax
    0x2086c7d: mov    rdi,rbx
    0x2086c80: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2086c85: mov    r13,rax
    0x2086c88: xor    r14d,r14d
    0x2086c8b: cmp    rbp,r13
    0x2086c8e: je     2086cd8
    0x2086c90: mov    ebx,DWORD PTR [rbp+0x0]
    0x2086c93: mov    rdi,r12
    0x2086c96: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2086c9b: cmp    ebx,eax
    0x2086c9d: je     2086ccf
    0x2086c9f: mov    rdi,r12
    0x2086ca2: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2086ca7: mov    rdi,rax
    0x2086caa: mov    esi,ebx
    0x2086cac: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x2086cb1: test   al,al
    0x2086cb3: jne    2086ccb
    0x2086cb5: mov    rdi,r12
    0x2086cb8: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x2086cbd: mov    rdi,rax
    0x2086cc0: mov    esi,ebx
    0x2086cc2: call   1e6c090 <GameCore::AI::Military::IsPreparingForWarWith(GameCore::PlayerTypes) const@plt>
    0x2086cc7: test   al,al
    0x2086cc9: je     2086ccf
    0x2086ccb: add    r14d,0x1
    0x2086ccf: add    rbp,0x4
    0x2086cd3: cmp    r13,rbp
    0x2086cd6: jne    2086c90
    0x2086cd8: sar    r15d,1
    0x2086cdb: cmp    r14d,r15d
    0x2086cde: jg     2086d24
    0x2086ce0: mov    rdi,r12
    0x2086ce3: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2086ce8: mov    rbx,rax
    0x2086ceb: mov    rdi,QWORD PTR [rsp]
    0x2086cef: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2086cf4: mov    rdi,rbx
    0x2086cf7: mov    esi,eax
    0x2086cf9: call   1fb96e8 <GameCore::Player::Diplomacy::HasDeclaredFriendship(GameCore::PlayerTypes) const@plt>
    0x2086cfe: test   al,al
    0x2086d00: jne    2086d24
    0x2086d02: mov    rdi,r12
    0x2086d05: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2086d0a: mov    rbx,rax
    0x2086d0d: mov    rdi,QWORD PTR [rsp]
    0x2086d11: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2086d16: mov    rdi,rbx
    0x2086d19: mov    esi,eax
    0x2086d1b: call   1fb9230 <GameCore::Player::Diplomacy::HasAllied(GameCore::PlayerTypes) const@plt>
    0x2086d20: test   al,al
    0x2086d22: je     2086d33
    0x2086d24: add    rsp,0x8
    0x2086d28: pop    rbx
    0x2086d29: pop    r12
    0x2086d2b: pop    r13
    0x2086d2d: pop    r14
    0x2086d2f: pop    r15
    0x2086d31: pop    rbp
    0x2086d32: ret
    0x2086d33: mov    rdi,r12
    0x2086d36: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x2086d3b: mov    rbx,rax
    0x2086d3e: mov    rdi,QWORD PTR [rsp]
    0x2086d42: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2086d47: mov    edx,0x1
    0x2086d4c: mov    rdi,rbx
    0x2086d4f: mov    esi,eax
    0x2086d51: add    rsp,0x8
    0x2086d55: pop    rbx
    0x2086d56: pop    r12
    0x2086d58: pop    r13
    0x2086d5a: pop    r14
    0x2086d5c: pop    r15
    0x2086d5e: pop    rbp
    0x2086d5f: jmp    1fb9560 <GameCore::AI::Military::PrepareForWarWith(GameCore::PlayerTypes, bool)@plt>
    */
    throw "TODO: reconstruct 0x2086c40";
}
// XP2 pending 0x2086d70
void GameCore::AI::DeclareWarEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent, GameCore::WarTypes warType) {
    /* XP2 assembly
    0x2086d70: push   rbp
    0x2086d71: push   r14
    0x2086d73: push   rbx
    0x2086d74: mov    r14d,edx
    0x2086d77: mov    rbx,rsi
    0x2086d7a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2086d7f: mov    ebp,eax
    0x2086d81: mov    rdi,rbx
    0x2086d84: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2086d89: xor    ecx,ecx
    0x2086d8b: mov    edi,ebp
    0x2086d8d: mov    esi,eax
    0x2086d8f: mov    edx,r14d
    0x2086d92: call   1e5d950 <GameCore::Diplomacy::Action::SetWarState::Create(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::WarTypes, bool)@plt>
    0x2086d97: mov    rdi,rax
    0x2086d9a: pop    rbx
    0x2086d9b: pop    r14
    0x2086d9d: pop    rbp
    0x2086d9e: jmp    1f3a160 <GameCore::Diplomacy::Manager::SendAction(GameCore::Diplomacy::Action::Instance*)@plt>
    */
    throw "TODO: reconstruct 0x2086d70";
}
// XP2 pending 0x2092a30
GameCore::FixedPoint GameCore::AI::DeclareWarEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x2092a30: push   rbx
    0x2092a31: mov    rbx,rdi
    0x2092a34: xor    esi,esi
    0x2092a36: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2092a3b: mov    rax,rbx
    0x2092a3e: pop    rbx
    0x2092a3f: ret
    */
    throw "TODO: reconstruct 0x2092a30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::DefaultDiplomaticActionEvaluator
// XP2 pending 0x2092340
GameCore::FixedPoint GameCore::AI::DefaultDiplomaticActionEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    /* XP2 assembly
    0x2092340: push   rbx
    0x2092341: mov    rbx,rdi
    0x2092344: mov    esi,0xa
    0x2092349: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x209234e: mov    rax,rbx
    0x2092351: pop    rbx
    0x2092352: ret
    */
    throw "TODO: reconstruct 0x2092340";
}
// XP2 pending 0x2092360
GameCore::FixedPoint GameCore::AI::DefaultDiplomaticActionEvaluator::Desirability(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    /* XP2 assembly
    0x2092360: push   rbx
    0x2092361: mov    rbx,rdi
    0x2092364: xor    esi,esi
    0x2092366: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x209236b: mov    rax,rbx
    0x209236e: pop    rbx
    0x209236f: ret
    */
    throw "TODO: reconstruct 0x2092360";
}
// XP2 pending 0x2092370
bool GameCore::AI::DefaultDiplomaticActionEvaluator::IsReady(const GameCore::Player::Instance &, const GameCore::Player::Instance &, bool) {
    /* XP2 assembly
    0x2092370: xor    eax,eax
    0x2092372: ret
    */
    throw "TODO: reconstruct 0x2092370";
}
// XP2 pending 0x2092380
void GameCore::AI::DefaultDiplomaticActionEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    /* XP2 assembly
    0x2092380: ret
    */
    throw "TODO: reconstruct 0x2092380";
}
// XP2 pending 0x2092390
void GameCore::AI::DefaultDiplomaticActionEvaluator::TakeAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    /* XP2 assembly
    0x2092390: ret
    */
    throw "TODO: reconstruct 0x2092390";
}
// XP2 pending 0x20923a0
GameCore::FixedPoint GameCore::AI::DefaultDiplomaticActionEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x20923a0: push   rbx
    0x20923a1: mov    rbx,rdi
    0x20923a4: xor    esi,esi
    0x20923a6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20923ab: mov    rax,rbx
    0x20923ae: pop    rbx
    0x20923af: ret
    */
    throw "TODO: reconstruct 0x20923a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::DefensivePactEvaluator
// XP2 pending 0x2087d30
GameCore::FixedPoint GameCore::AI::DefensivePactEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x2087d30: push   r15
    0x2087d32: push   r14
    0x2087d34: push   r13
    0x2087d36: push   r12
    0x2087d38: push   rbx
    0x2087d39: sub    rsp,0x20
    0x2087d3d: mov    r14,rcx
    0x2087d40: mov    r15,rdx
    0x2087d43: mov    rbx,rdi
    0x2087d46: mov    r13,QWORD PTR [rip+0x1a84873]        # 3b0c5c0 <GameCore::AI::INDEX_DIPLOACTION_DEFENSIVE_PACT-0xf43bc>
    0x2087d4d: mov    r8d,DWORD PTR [r13+0x0]
    0x2087d51: call   1ec45b0 <GameCore::AI::DiploActions::GetActionCost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x2087d56: mov    r8d,DWORD PTR [r13+0x0]
    0x2087d5a: mov    DWORD PTR [rsp],0x0
    0x2087d61: lea    r12,[rsp+0x18]
    0x2087d66: mov    r9d,0x2
    0x2087d6c: mov    rdi,r12
    0x2087d6f: mov    rdx,r15
    0x2087d72: mov    rcx,r14
    0x2087d75: call   1f46f80 <GameCore::AI::DiploActions::GetThreatValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x2087d7a: mov    rdi,rbx
    0x2087d7d: mov    rsi,r12
    0x2087d80: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x2087d85: mov    r8d,DWORD PTR [r13+0x0]
    0x2087d89: mov    DWORD PTR [rsp],0x1
    0x2087d90: lea    r12,[rsp+0x10]
    0x2087d95: xor    r9d,r9d
    0x2087d98: mov    rdi,r12
    0x2087d9b: mov    rdx,r15
    0x2087d9e: mov    rcx,r14
    0x2087da1: call   1f866a0 <GameCore::AI::DiploActions::GetTrustValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x2087da6: mov    rdi,rbx
    0x2087da9: mov    rsi,r12
    0x2087dac: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x2087db1: mov    rax,rbx
    0x2087db4: add    rsp,0x20
    0x2087db8: pop    rbx
    0x2087db9: pop    r12
    0x2087dbb: pop    r13
    0x2087dbd: pop    r14
    0x2087dbf: pop    r15
    0x2087dc1: ret
    */
    throw "TODO: reconstruct 0x2087d30";
}
// XP2 pending 0x2087dd0
GameCore::FixedPoint GameCore::AI::DefensivePactEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x2087dd0: push   r15
    0x2087dd2: push   r14
    0x2087dd4: push   r13
    0x2087dd6: push   r12
    0x2087dd8: push   rbx
    0x2087dd9: sub    rsp,0x20
    0x2087ddd: mov    r14,rcx
    0x2087de0: mov    r15,rdx
    0x2087de3: mov    rbx,rdi
    0x2087de6: mov    r13,QWORD PTR [rip+0x1a847d3]        # 3b0c5c0 <GameCore::AI::INDEX_DIPLOACTION_DEFENSIVE_PACT-0xf43bc>
    0x2087ded: mov    r8d,DWORD PTR [r13+0x0]
    0x2087df1: call   1f69890 <GameCore::AI::DiploActions::GetActionWorth(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x2087df6: mov    r8d,DWORD PTR [r13+0x0]
    0x2087dfa: mov    DWORD PTR [rsp],0x0
    0x2087e01: lea    r12,[rsp+0x18]
    0x2087e06: mov    r9d,0x2
    0x2087e0c: mov    rdi,r12
    0x2087e0f: mov    rdx,r15
    0x2087e12: mov    rcx,r14
    0x2087e15: call   1f46f80 <GameCore::AI::DiploActions::GetThreatValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x2087e1a: mov    rdi,rbx
    0x2087e1d: mov    rsi,r12
    0x2087e20: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2087e25: mov    r8d,DWORD PTR [r13+0x0]
    0x2087e29: mov    DWORD PTR [rsp],0x1
    0x2087e30: lea    r12,[rsp+0x10]
    0x2087e35: xor    r9d,r9d
    0x2087e38: mov    rdi,r12
    0x2087e3b: mov    rdx,r15
    0x2087e3e: mov    rcx,r14
    0x2087e41: call   1f866a0 <GameCore::AI::DiploActions::GetTrustValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x2087e46: mov    rdi,rbx
    0x2087e49: mov    rsi,r12
    0x2087e4c: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2087e51: mov    rax,rbx
    0x2087e54: add    rsp,0x20
    0x2087e58: pop    rbx
    0x2087e59: pop    r12
    0x2087e5b: pop    r13
    0x2087e5d: pop    r14
    0x2087e5f: pop    r15
    0x2087e61: ret
    */
    throw "TODO: reconstruct 0x2087dd0";
}
// XP2 pending 0x2087e70
bool GameCore::AI::DefensivePactEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    /* XP2 assembly
    0x2087e70: push   rbp
    0x2087e71: push   r14
    0x2087e73: push   rbx
    0x2087e74: mov    rbx,rsi
    0x2087e77: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2087e7c: mov    r14,rax
    0x2087e7f: mov    rax,QWORD PTR [rip+0x1a8473a]        # 3b0c5c0 <GameCore::AI::INDEX_DIPLOACTION_DEFENSIVE_PACT-0xf43bc>
    0x2087e86: mov    ebp,DWORD PTR [rax]
    0x2087e88: mov    rdi,rbx
    0x2087e8b: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2087e90: mov    ecx,0x0
    0x2087e95: mov    r8d,0x0
    0x2087e9b: mov    r9d,0x0
    0x2087ea1: mov    rdi,r14
    0x2087ea4: mov    esi,ebp
    0x2087ea6: mov    edx,eax
    0x2087ea8: push   0x1
    0x2087eaa: push   0x0
    0x2087eac: call   1f32520 <GameCore::Player::Diplomacy::IsDiplomaticActionValid(GameCore::AI::DiplomaticActions, GameCore::PlayerTypes, bool, bool, bool, Data::TypedVariantMap*, bool) const@plt>
    0x2087eb1: add    rsp,0x10
    0x2087eb5: pop    rbx
    0x2087eb6: pop    r14
    0x2087eb8: pop    rbp
    0x2087eb9: ret
    */
    throw "TODO: reconstruct 0x2087e70";
}
// XP2 pending 0x20922d0
void GameCore::AI::DefensivePactEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    /* XP2 assembly
    0x20922d0: ret
    */
    throw "TODO: reconstruct 0x20922d0";
}
// XP2 pending 0x2087ec0
void GameCore::AI::DefensivePactEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x2087ec0: ret
    */
    throw "TODO: reconstruct 0x2087ec0";
}
// XP2 pending 0x20922e0
GameCore::FixedPoint GameCore::AI::DefensivePactEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x20922e0: push   rbx
    0x20922e1: mov    rbx,rdi
    0x20922e4: xor    esi,esi
    0x20922e6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20922eb: mov    rax,rbx
    0x20922ee: pop    rbx
    0x20922ef: ret
    */
    throw "TODO: reconstruct 0x20922e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::DemandTributeEvaluator
// XP2 pending 0x2087ed0
GameCore::FixedPoint GameCore::AI::DemandTributeEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x2087ed0: push   r15
    0x2087ed2: push   r14
    0x2087ed4: push   r12
    0x2087ed6: push   rbx
    0x2087ed7: sub    rsp,0x18
    0x2087edb: mov    r14,rcx
    0x2087ede: mov    r15,rdx
    0x2087ee1: mov    rbx,rdi
    0x2087ee4: mov    r12,QWORD PTR [rip+0x1a869ad]        # 3b0e898 <GameCore::AI::INDEX_DIPLOACTION_DEMAND_TRIBUTE-0xf20e8>
    0x2087eeb: mov    r8d,DWORD PTR [r12]
    0x2087eef: call   1ec45b0 <GameCore::AI::DiploActions::GetActionCost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x2087ef4: mov    r8d,DWORD PTR [r12]
    0x2087ef8: mov    DWORD PTR [rsp],0x1
    0x2087eff: lea    r12,[rsp+0x10]
    0x2087f04: mov    r9d,0x1
    0x2087f0a: mov    rdi,r12
    0x2087f0d: mov    rdx,r15
    0x2087f10: mov    rcx,r14
    0x2087f13: call   1f46f80 <GameCore::AI::DiploActions::GetThreatValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x2087f18: mov    rdi,rbx
    0x2087f1b: mov    rsi,r12
    0x2087f1e: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x2087f23: mov    rax,rbx
    0x2087f26: add    rsp,0x18
    0x2087f2a: pop    rbx
    0x2087f2b: pop    r12
    0x2087f2d: pop    r14
    0x2087f2f: pop    r15
    0x2087f31: ret
    */
    throw "TODO: reconstruct 0x2087ed0";
}
// XP2 pending 0x2087f40
GameCore::FixedPoint GameCore::AI::DemandTributeEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x2087f40: push   rbp
    0x2087f41: push   r15
    0x2087f43: push   r14
    0x2087f45: push   r13
    0x2087f47: push   r12
    0x2087f49: push   rbx
    0x2087f4a: sub    rsp,0x28
    0x2087f4e: mov    r15,rcx
    0x2087f51: mov    r12,rdx
    0x2087f54: mov    r13,rsi
    0x2087f57: mov    r14,rdi
    0x2087f5a: mov    rbp,QWORD PTR [rip+0x1a86937]        # 3b0e898 <GameCore::AI::INDEX_DIPLOACTION_DEMAND_TRIBUTE-0xf20e8>
    0x2087f61: mov    r8d,DWORD PTR [rbp+0x0]
    0x2087f65: call   1f69890 <GameCore::AI::DiploActions::GetActionWorth(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x2087f6a: mov    rax,QWORD PTR [r15]
    0x2087f6d: mov    rbx,QWORD PTR [rax+0x38]
    0x2087f71: mov    rdi,r12
    0x2087f74: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2087f79: mov    rdi,r15
    0x2087f7c: mov    esi,eax
    0x2087f7e: call   rbx
    0x2087f80: xor    ecx,ecx
    0x2087f82: test   al,al
    0x2087f84: mov    esi,0xfffffff6
    0x2087f89: cmove  esi,ecx
    0x2087f8c: lea    rbx,[rsp+0x10]
    0x2087f91: mov    rdi,rbx
    0x2087f94: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2087f99: mov    rdi,r14
    0x2087f9c: mov    rsi,rbx
    0x2087f9f: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2087fa4: mov    rdi,r13
    0x2087fa7: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x2087fac: mov    esi,0xffffffff
    0x2087fb1: mov    edx,0x1
    0x2087fb6: mov    rdi,rax
    0x2087fb9: call   1ee8610 <GameCore::Player::Stats::GetMilitaryStrength(GameCore::DomainTypes, bool) const@plt>
    0x2087fbe: mov    ebx,eax
    0x2087fc0: mov    rdi,r12
    0x2087fc3: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x2087fc8: mov    esi,0xffffffff
    0x2087fcd: mov    edx,0x1
    0x2087fd2: mov    rdi,rax
    0x2087fd5: call   1ee8610 <GameCore::Player::Stats::GetMilitaryStrength(GameCore::DomainTypes, bool) const@plt>
    0x2087fda: add    eax,eax
    0x2087fdc: cmp    ebx,eax
    0x2087fde: jg     208804a
    0x2087fe0: mov    rdi,r13
    0x2087fe3: call   1e09b80 <GameCore::Player::Instance::GetEra() const@plt>
    0x2087fe8: mov    ebx,eax
    0x2087fea: mov    rdi,r12
    0x2087fed: call   1e09b80 <GameCore::Player::Instance::GetEra() const@plt>
    0x2087ff2: cmp    ebx,eax
    0x2087ff4: je     208809e
    0x2087ffa: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x2087fff: mov    rbx,rax
    0x2088002: mov    rdi,r13
    0x2088005: call   1e09b80 <GameCore::Player::Instance::GetEra() const@plt>
    0x208800a: mov    rdi,rbx
    0x208800d: mov    esi,eax
    0x208800f: call   1e4cae0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::At(unsigned int) const@plt>
    0x2088014: mov    rdi,rax
    0x2088017: call   1e563b0 <GameCore::Definition::Era::GetChronologyIndex() const@plt>
    0x208801c: mov    r13,rbp
    0x208801f: mov    ebp,eax
    0x2088021: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x2088026: mov    rbx,rax
    0x2088029: mov    rdi,r12
    0x208802c: call   1e09b80 <GameCore::Player::Instance::GetEra() const@plt>
    0x2088031: mov    rdi,rbx
    0x2088034: mov    esi,eax
    0x2088036: call   1e4cae0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::At(unsigned int) const@plt>
    0x208803b: mov    rdi,rax
    0x208803e: call   1e563b0 <GameCore::Definition::Era::GetChronologyIndex() const@plt>
    0x2088043: cmp    ebp,eax
    0x2088045: mov    rbp,r13
    0x2088048: jle    208809e
    0x208804a: lea    r13,[rsp+0x20]
    0x208804f: mov    esi,0x14
    0x2088054: mov    rdi,r13
    0x2088057: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208805c: mov    r8d,DWORD PTR [rbp+0x0]
    0x2088060: mov    DWORD PTR [rsp],0x1
    0x2088067: lea    rbp,[rsp+0x18]
    0x208806c: mov    r9d,0x1
    0x2088072: mov    rdi,rbp
    0x2088075: mov    rdx,r12
    0x2088078: mov    rcx,r15
    0x208807b: call   1f46f80 <GameCore::AI::DiploActions::GetThreatValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x2088080: lea    rbx,[rsp+0x10]
    0x2088085: mov    rdi,rbx
    0x2088088: mov    rsi,r13
    0x208808b: mov    rdx,rbp
    0x208808e: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x2088093: mov    rdi,r14
    0x2088096: mov    rsi,rbx
    0x2088099: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x208809e: mov    rax,r14
    0x20880a1: add    rsp,0x28
    0x20880a5: pop    rbx
    0x20880a6: pop    r12
    0x20880a8: pop    r13
    0x20880aa: pop    r14
    0x20880ac: pop    r15
    0x20880ae: pop    rbp
    0x20880af: ret
    */
    throw "TODO: reconstruct 0x2087f40";
}
// XP2 pending 0x20880b0
bool GameCore::AI::DemandTributeEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    /* XP2 assembly
    0x20880b0: push   rbp
    0x20880b1: push   r14
    0x20880b3: push   rbx
    0x20880b4: mov    rbx,rsi
    0x20880b7: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20880bc: mov    r14,rax
    0x20880bf: mov    rax,QWORD PTR [rip+0x1a867d2]        # 3b0e898 <GameCore::AI::INDEX_DIPLOACTION_DEMAND_TRIBUTE-0xf20e8>
    0x20880c6: mov    ebp,DWORD PTR [rax]
    0x20880c8: mov    rdi,rbx
    0x20880cb: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20880d0: mov    ecx,0x0
    0x20880d5: mov    r8d,0x0
    0x20880db: mov    r9d,0x0
    0x20880e1: mov    rdi,r14
    0x20880e4: mov    esi,ebp
    0x20880e6: mov    edx,eax
    0x20880e8: push   0x1
    0x20880ea: push   0x0
    0x20880ec: call   1f32520 <GameCore::Player::Diplomacy::IsDiplomaticActionValid(GameCore::AI::DiplomaticActions, GameCore::PlayerTypes, bool, bool, bool, Data::TypedVariantMap*, bool) const@plt>
    0x20880f1: add    rsp,0x10
    0x20880f5: pop    rbx
    0x20880f6: pop    r14
    0x20880f8: pop    rbp
    0x20880f9: ret
    */
    throw "TODO: reconstruct 0x20880b0";
}
// XP2 pending 0x2092290
void GameCore::AI::DemandTributeEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    /* XP2 assembly
    0x2092290: ret
    */
    throw "TODO: reconstruct 0x2092290";
}
// XP2 pending 0x2088100
void GameCore::AI::DemandTributeEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x2088100: ret
    */
    throw "TODO: reconstruct 0x2088100";
}
// XP2 pending 0x20922a0
GameCore::FixedPoint GameCore::AI::DemandTributeEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x20922a0: push   rbx
    0x20922a1: mov    rbx,rdi
    0x20922a4: xor    esi,esi
    0x20922a6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20922ab: mov    rax,rbx
    0x20922ae: pop    rbx
    0x20922af: ret
    */
    throw "TODO: reconstruct 0x20922a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::DenouncementEvaluator
// XP2 pending 0x2088110
GameCore::FixedPoint GameCore::AI::DenouncementEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x2088110: push   rbx
    0x2088111: mov    rbx,rdi
    0x2088114: xor    esi,esi
    0x2088116: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208811b: mov    rax,rbx
    0x208811e: pop    rbx
    0x208811f: ret
    */
    throw "TODO: reconstruct 0x2088110";
}
// XP2 pending 0x2088120
bool GameCore::AI::DenouncementEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    /* XP2 assembly
    0x2088120: push   r15
    0x2088122: push   r14
    0x2088124: push   rbx
    0x2088125: mov    r15,rsi
    0x2088128: mov    r14,rdi
    0x208812b: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2088130: mov    rbx,rax
    0x2088133: mov    rdi,r15
    0x2088136: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208813b: mov    rdi,rbx
    0x208813e: mov    esi,eax
    0x2088140: call   1ec31a0 <GameCore::Player::Diplomacy::HasDenounced(GameCore::PlayerTypes) const@plt>
    0x2088145: test   al,al
    0x2088147: je     208814d
    0x2088149: xor    eax,eax
    0x208814b: jmp    2088161
    0x208814d: mov    rdi,r15
    0x2088150: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2088155: mov    rdi,r14
    0x2088158: mov    esi,eax
    0x208815a: call   1f09ab0 <GameCore::Player::Instance::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x208815f: xor    al,0x1
    0x2088161: pop    rbx
    0x2088162: pop    r14
    0x2088164: pop    r15
    0x2088166: ret
    */
    throw "TODO: reconstruct 0x2088120";
}
// XP2 pending 0x2088170
void GameCore::AI::DenouncementEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x2088170: push   r15
    0x2088172: push   r14
    0x2088174: push   rbx
    0x2088175: sub    rsp,0x10
    0x2088179: mov    r14,rsi
    0x208817c: mov    rbx,rdi
    0x208817f: mov    r15,rsp
    0x2088182: mov    rdi,r15
    0x2088185: call   1f72dd0 <GameCore::Diplomacy::AI::AiStateInformation::AiStateInformation()@plt>
    0x208818a: mov    DWORD PTR [rsp],0x0
    0x2088191: mov    rdi,rbx
    0x2088194: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2088199: mov    ebx,eax
    0x208819b: mov    rdi,r14
    0x208819e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20881a3: mov    edx,0x1
    0x20881a8: mov    edi,ebx
    0x20881aa: mov    esi,eax
    0x20881ac: mov    rcx,r15
    0x20881af: call   1ef8890 <GameCore::Diplomacy::Action::SetDenounced::Create(GameCore::PlayerTypes, GameCore::PlayerTypes, bool, GameCore::Diplomacy::AI::AiStateInformation const*)@plt>
    0x20881b4: mov    rdi,rax
    0x20881b7: call   1f3a160 <GameCore::Diplomacy::Manager::SendAction(GameCore::Diplomacy::Action::Instance*)@plt>
    0x20881bc: add    rsp,0x10
    0x20881c0: pop    rbx
    0x20881c1: pop    r14
    0x20881c3: pop    r15
    0x20881c5: ret
    */
    throw "TODO: reconstruct 0x2088170";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::DiplomaticActionEvaluators
// XP2 pending 0x2084d70
GameCore::AI::DiplomaticActionEvaluators::DiplomaticActionEvaluators() {
    /* XP2 assembly
    0x2084d70: push   rbp
    0x2084d71: push   r15
    0x2084d73: push   r14
    0x2084d75: push   r13
    0x2084d77: push   r12
    0x2084d79: push   rbx
    0x2084d7a: push   rax
    0x2084d7b: mov    rbx,rdi
    0x2084d7e: mov    BYTE PTR [rbx],0x0
    0x2084d81: lea    rdi,[rbx+0x8]
    0x2084d85: mov    QWORD PTR [rsp],rdi
    0x2084d89: call   1e5f4a0 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::vector()@plt>
    0x2084d8e: lea    r15,[rbx+0x28]
    0x2084d92: mov    rdi,r15
    0x2084d95: call   1e5f4a0 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::vector()@plt>
    0x2084d9a: lea    r12,[rbx+0x48]
    0x2084d9e: mov    rdi,r12
    0x2084da1: call   1f90dd0 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::vector()@plt>
    0x2084da6: lea    rbp,[rbx+0x68]
    0x2084daa: mov    rdi,rbp
    0x2084dad: call   1e04230 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::vector()@plt>
    0x2084db2: lea    r13,[rbx+0x88]
    0x2084db9: mov    rdi,r13
    0x2084dbc: call   1e04230 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::vector()@plt>
    0x2084dc1: lea    r14,[rbx+0xa8]
    0x2084dc8: mov    rdi,r14
    0x2084dcb: call   1ea9380 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::vector()@plt>
    0x2084dd0: add    rbx,0xc8
    0x2084dd7: mov    rdi,rbx
    0x2084dda: call   1fa3ae0 <eastl::vector<bool, eastl::allocator>::vector()@plt>
    0x2084ddf: add    rsp,0x8
    0x2084de3: pop    rbx
    0x2084de4: pop    r12
    0x2084de6: pop    r13
    0x2084de8: pop    r14
    0x2084dea: pop    r15
    0x2084dec: pop    rbp
    0x2084ded: ret
    0x2084dee: mov    rbx,rax
    0x2084df1: mov    rdi,r14
    0x2084df4: call   1e16fe0 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::~vector()@plt>
    0x2084df9: jmp    2084dfe
    0x2084dfb: mov    rbx,rax
    0x2084dfe: mov    rdi,r13
    0x2084e01: call   1ea2850 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::~vector()@plt>
    0x2084e06: jmp    2084e0b
    0x2084e08: mov    rbx,rax
    0x2084e0b: mov    rdi,rbp
    0x2084e0e: call   1ea2850 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::~vector()@plt>
    0x2084e13: jmp    2084e18
    0x2084e15: mov    rbx,rax
    0x2084e18: mov    rdi,r12
    0x2084e1b: call   1f5e600 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::~vector()@plt>
    0x2084e20: jmp    2084e25
    0x2084e22: mov    rbx,rax
    0x2084e25: mov    rdi,r15
    0x2084e28: call   1eb7bd0 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::~vector()@plt>
    0x2084e2d: mov    rdi,QWORD PTR [rsp]
    0x2084e31: call   1eb7bd0 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::~vector()@plt>
    0x2084e36: mov    rdi,rbx
    0x2084e39: call   1f76d40 <_Unwind_Resume@plt>
    0x2084e3e: mov    rbx,rax
    0x2084e41: jmp    2084e2d
    */
    throw "TODO: reconstruct 0x2084d70";
}
// XP2 pending 0x2084e50
GameCore::AI::DiplomaticActionEvaluators::~DiplomaticActionEvaluators() {
    /* XP2 assembly
    0x2084e50: push   rbx
    0x2084e51: mov    rbx,rdi
    0x2084e54: lea    rdi,[rbx+0xc8]
    0x2084e5b: call   1e5fcf0 <eastl::vector<bool, eastl::allocator>::~vector()@plt>
    0x2084e60: lea    rdi,[rbx+0xa8]
    0x2084e67: call   1e16fe0 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::~vector()@plt>
    0x2084e6c: lea    rdi,[rbx+0x88]
    0x2084e73: call   1ea2850 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::~vector()@plt>
    0x2084e78: lea    rdi,[rbx+0x68]
    0x2084e7c: call   1ea2850 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::~vector()@plt>
    0x2084e81: lea    rdi,[rbx+0x48]
    0x2084e85: call   1f5e600 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::~vector()@plt>
    0x2084e8a: lea    rdi,[rbx+0x28]
    0x2084e8e: call   1eb7bd0 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::~vector()@plt>
    0x2084e93: add    rbx,0x8
    0x2084e97: mov    rdi,rbx
    0x2084e9a: pop    rbx
    0x2084e9b: jmp    1eb7bd0 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::~vector()@plt>
    */
    throw "TODO: reconstruct 0x2084e50";
}
// XP2 pending 0x2084ea0
void GameCore::AI::DiplomaticActionEvaluators::Initialize() {
    /* XP2 assembly
    0x2084ea0: push   rbp
    0x2084ea1: push   r15
    0x2084ea3: push   r14
    0x2084ea5: push   rbx
    0x2084ea6: push   rax
    0x2084ea7: mov    rbx,rdi
    0x2084eaa: mov    BYTE PTR [rbx],0x1
    0x2084ead: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x2084eb2: mov    rdi,rax
    0x2084eb5: call   1dff620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::GetCount() const@plt>
    0x2084eba: mov    r14d,eax
    0x2084ebd: lea    r15,[rbx+0x8]
    0x2084ec1: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x2084ec6: mov    rdi,rax
    0x2084ec9: call   1dff620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::GetCount() const@plt>
    0x2084ece: mov    rdi,r15
    0x2084ed1: mov    esi,eax
    0x2084ed3: call   1ee3690 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::resize(unsigned int)@plt>
    0x2084ed8: lea    rbp,[rbx+0x28]
    0x2084edc: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x2084ee1: mov    rdi,rax
    0x2084ee4: call   1dff620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::GetCount() const@plt>
    0x2084ee9: mov    rdi,rbp
    0x2084eec: mov    esi,eax
    0x2084eee: call   1ee3690 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::resize(unsigned int)@plt>
    0x2084ef3: lea    rbp,[rbx+0x48]
    0x2084ef7: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x2084efc: mov    rdi,rax
    0x2084eff: call   1dff620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::GetCount() const@plt>
    0x2084f04: mov    rdi,rbp
    0x2084f07: mov    esi,eax
    0x2084f09: call   1e48150 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::resize(unsigned int)@plt>
    0x2084f0e: lea    rbp,[rbx+0x68]
    0x2084f12: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x2084f17: mov    rdi,rax
    0x2084f1a: call   1dff620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::GetCount() const@plt>
    0x2084f1f: mov    rdi,rbp
    0x2084f22: mov    esi,eax
    0x2084f24: call   1e63210 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::resize(unsigned int)@plt>
    0x2084f29: lea    rbp,[rbx+0x88]
    0x2084f30: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x2084f35: mov    rdi,rax
    0x2084f38: call   1dff620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::GetCount() const@plt>
    0x2084f3d: mov    rdi,rbp
    0x2084f40: mov    esi,eax
    0x2084f42: call   1e63210 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::resize(unsigned int)@plt>
    0x2084f47: lea    rbp,[rbx+0xa8]
    0x2084f4e: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x2084f53: mov    rdi,rax
    0x2084f56: call   1dff620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::GetCount() const@plt>
    0x2084f5b: mov    rdi,rbp
    0x2084f5e: mov    esi,eax
    0x2084f60: call   1e12500 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::resize(unsigned int)@plt>
    0x2084f65: lea    rbp,[rbx+0xc8]
    0x2084f6c: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x2084f71: mov    rdi,rax
    0x2084f74: call   1dff620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::GetCount() const@plt>
    0x2084f79: mov    BYTE PTR [rsp+0x7],0x0
    0x2084f7e: lea    rdx,[rsp+0x7]
    0x2084f83: mov    rdi,rbp
    0x2084f86: mov    esi,eax
    0x2084f88: call   1f4b410 <eastl::vector<bool, eastl::allocator>::assign(unsigned int, bool const&)@plt>
    0x2084f8d: mov    rdi,r15
    0x2084f90: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x2084f95: cmp    eax,r14d
    0x2084f98: jne    2085362
    0x2084f9e: mov    rdi,rbp
    0x2084fa1: call   1f045f0 <eastl::vector<bool, eastl::allocator>::size() const@plt>
    0x2084fa6: cmp    eax,r14d
    0x2084fa9: jne    2085362
    0x2084faf: mov    rax,QWORD PTR [rip+0x1a84c42]        # 3b09bf8 <GameCore::AI::INDEX_DIPLOACTION_RESIDENT_EMBASSY-0xf6dbc>
    0x2084fb6: mov    esi,DWORD PTR [rax]
    0x2084fb8: xor    edx,edx
    0x2084fba: mov    rdi,rbx
    0x2084fbd: call   1e5d790 <void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::DiplomaticEmbassyEvaluator>(GameCore::AI::DiplomaticActions, bool)@plt>
    0x2084fc2: mov    rax,QWORD PTR [rip+0x1a898cf]        # 3b0e898 <GameCore::AI::INDEX_DIPLOACTION_DEMAND_TRIBUTE-0xf20e8>
    0x2084fc9: mov    esi,DWORD PTR [rax]
    0x2084fcb: xor    edx,edx
    0x2084fcd: mov    rdi,rbx
    0x2084fd0: call   1e12900 <void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::DemandTributeEvaluator>(GameCore::AI::DiplomaticActions, bool)@plt>
    0x2084fd5: mov    rax,QWORD PTR [rip+0x1a97db4]        # 3b1cd90 <GameCore::AI::INDEX_DIPLOACTION_OPEN_BORDERS-0xe3c14>
    0x2084fdc: mov    esi,DWORD PTR [rax]
    0x2084fde: xor    edx,edx
    0x2084fe0: mov    rdi,rbx
    0x2084fe3: call   1ed9b20 <void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::OpenBordersEvaluator>(GameCore::AI::DiplomaticActions, bool)@plt>
    0x2084fe8: mov    rax,QWORD PTR [rip+0x1a875d1]        # 3b0c5c0 <GameCore::AI::INDEX_DIPLOACTION_DEFENSIVE_PACT-0xf43bc>
    0x2084fef: mov    esi,DWORD PTR [rax]
    0x2084ff1: xor    edx,edx
    0x2084ff3: mov    rdi,rbx
    0x2084ff6: call   1f41590 <void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::DefensivePactEvaluator>(GameCore::AI::DiplomaticActions, bool)@plt>
    0x2084ffb: mov    rax,QWORD PTR [rip+0x1a8e4be]        # 3b134c0 <GameCore::AI::INDEX_DIPLOACTION_JOINT_WAR-0xed4d4>
    0x2085002: mov    esi,DWORD PTR [rax]
    0x2085004: mov    edx,0x1
    0x2085009: mov    rdi,rbx
    0x208500c: call   1fa9b00 <void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::JointWarEvaluator>(GameCore::AI::DiplomaticActions, bool)@plt>
    0x2085011: mov    rax,QWORD PTR [rip+0x1a85a70]        # 3b0aa88 <GameCore::AI::INDEX_DIPLOACTION_THIRD_PARTY_WAR-0xf5f10>
    0x2085018: mov    esi,DWORD PTR [rax]
    0x208501a: mov    edx,0x1
    0x208501f: mov    rdi,rbx
    0x2085022: call   1ebe390 <void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::ThirdPartyWarEvaluator>(GameCore::AI::DiplomaticActions, bool)@plt>
    0x2085027: mov    rax,QWORD PTR [rip+0x1a8e53a]        # 3b13568 <GameCore::AI::INDEX_DIPLOACTION_RESEARCH_AGREEMENT-0xed448>
    0x208502e: mov    esi,DWORD PTR [rax]
    0x2085030: mov    edx,0x1
    0x2085035: mov    rdi,rbx
    0x2085038: call   1e14090 <void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::ResearchAgreementEvaluator>(GameCore::AI::DiplomaticActions, bool)@plt>
    0x208503d: mov    rax,QWORD PTR [rip+0x1a99b64]        # 3b1eba8 <GameCore::AI::INDEX_DIPLOACTION_REQUEST_ASSISTANCE-0xe1e04>
    0x2085044: mov    esi,DWORD PTR [rax]
    0x2085046: xor    edx,edx
    0x2085048: mov    rdi,rbx
    0x208504b: call   1ee3b50 <void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::RequestAssistanceEvaluator>(GameCore::AI::DiplomaticActions, bool)@plt>
    0x2085050: mov    rax,QWORD PTR [rip+0x1a8c8c1]        # 3b11918 <GameCore::AI::INDEX_DIPLOACTION_DENOUNCE-0xef06c>
    0x2085057: mov    esi,DWORD PTR [rax]
    0x2085059: xor    edx,edx
    0x208505b: mov    rdi,rbx
    0x208505e: call   1fa6bb0 <void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::DefaultDiplomaticActionEvaluator>(GameCore::AI::DiplomaticActions, bool)@plt>
    0x2085063: mov    rax,QWORD PTR [rip+0x1a87276]        # 3b0c2e0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR-0xf46ec>
    0x208506a: mov    esi,DWORD PTR [rax]
    0x208506c: mov    edx,0x4396d725
    0x2085071: xor    ecx,ecx
    0x2085073: mov    rdi,rbx
    0x2085076: call   1f5fb70 <void GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::SurpriseWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)@plt>
    0x208507b: mov    rax,QWORD PTR [rip+0x1a8f1d6]        # 3b14258 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_FORMAL_WAR-0xec77c>
    0x2085082: mov    esi,DWORD PTR [rax]
    0x2085084: mov    edx,0x73b8c966
    0x2085089: xor    ecx,ecx
    0x208508b: mov    rdi,rbx
    0x208508e: call   1e51530 <void GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::DeclareWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)@plt>
    0x2085093: mov    rax,QWORD PTR [rip+0x1a8aa56]        # 3b0faf0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_HOLY_WAR-0xf0ee8>
    0x208509a: mov    esi,DWORD PTR [rax]
    0x208509c: mov    edx,0x9e5f2ae
    0x20850a1: xor    ecx,ecx
    0x20850a3: mov    rdi,rbx
    0x20850a6: call   1e51530 <void GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::DeclareWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)@plt>
    0x20850ab: mov    rax,QWORD PTR [rip+0x1a9cdbe]        # 3b21e70 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR-0xdeb6c>
    0x20850b2: mov    esi,DWORD PTR [rax]
    0x20850b4: mov    edx,0xfff75c0e
    0x20850b9: xor    ecx,ecx
    0x20850bb: mov    rdi,rbx
    0x20850be: call   1e51530 <void GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::DeclareWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)@plt>
    0x20850c3: mov    rax,QWORD PTR [rip+0x1a85cee]        # 3b0adb8 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR-0xf5c2c>
    0x20850ca: mov    esi,DWORD PTR [rax]
    0x20850cc: mov    edx,0x75729ccc
    0x20850d1: xor    ecx,ecx
    0x20850d3: mov    rdi,rbx
    0x20850d6: call   1e51530 <void GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::DeclareWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)@plt>
    0x20850db: mov    rax,QWORD PTR [rip+0x1a942ee]        # 3b193d0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR-0xe7610>
    0x20850e2: mov    esi,DWORD PTR [rax]
    0x20850e4: mov    edx,0x114b1c94
    0x20850e9: xor    ecx,ecx
    0x20850eb: mov    rdi,rbx
    0x20850ee: call   1e51530 <void GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::DeclareWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)@plt>
    0x20850f3: mov    rax,QWORD PTR [rip+0x1a8e716]        # 3b13810 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR-0xed1c0>
    0x20850fa: mov    esi,DWORD PTR [rax]
    0x20850fc: mov    edx,0x21d37fe8
    0x2085101: xor    ecx,ecx
    0x2085103: mov    rdi,rbx
    0x2085106: call   1e51530 <void GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::DeclareWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)@plt>
    0x208510b: mov    rax,QWORD PTR [rip+0x1a8bae6]        # 3b10bf8 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR-0xefdf0>
    0x2085112: mov    esi,DWORD PTR [rax]
    0x2085114: mov    edx,0x4599ae3f
    0x2085119: xor    ecx,ecx
    0x208511b: mov    rdi,rbx
    0x208511e: call   1e51530 <void GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::DeclareWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)@plt>
    0x2085123: mov    rax,QWORD PTR [rip+0x1a81b76]        # 3b06ca0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR-0xf9d4c>
    0x208512a: mov    esi,DWORD PTR [rax]
    0x208512c: mov    edx,0xd75800ed
    0x2085131: xor    ecx,ecx
    0x2085133: mov    rdi,rbx
    0x2085136: call   1e51530 <void GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::DeclareWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)@plt>
    0x208513b: mov    rax,QWORD PTR [rip+0x1a9c05e]        # 3b211a0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION-0xdf850>
    0x2085142: mov    esi,DWORD PTR [rax]
    0x2085144: mov    edx,0x38eb3cec
    0x2085149: xor    ecx,ecx
    0x208514b: mov    rdi,rbx
    0x208514e: call   1e51530 <void GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::DeclareWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)@plt>
    0x2085153: mov    rax,QWORD PTR [rip+0x1a97406]        # 3b1c560 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR-0xe4494>
    0x208515a: mov    esi,DWORD PTR [rax]
    0x208515c: mov    edx,0xab59e8ec
    0x2085161: xor    ecx,ecx
    0x2085163: mov    rdi,rbx
    0x2085166: call   1e51530 <void GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::DeclareWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)@plt>
    0x208516b: mov    rax,QWORD PTR [rip+0x1a896de]        # 3b0e850 <GameCore::AI::INDEX_DIPLOACTION_MAKE_PEACE-0xf214c>
    0x2085172: mov    esi,DWORD PTR [rax]
    0x2085174: xor    edx,edx
    0x2085176: mov    rdi,rbx
    0x2085179: call   1f661f0 <void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::ProposePeaceEvaluator>(GameCore::AI::DiplomaticActions, bool)@plt>
    0x208517e: mov    rax,QWORD PTR [rip+0x1a8ea8b]        # 3b13c10 <GameCore::AI::INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION-0xecd78>
    0x2085185: mov    esi,DWORD PTR [rax]
    0x2085187: xor    edx,edx
    0x2085189: mov    rdi,rbx
    0x208518c: call   1e53370 <void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::DiplomaticDelegationEvaluator>(GameCore::AI::DiplomaticActions, bool)@plt>
    0x2085191: mov    rax,QWORD PTR [rip+0x1a9cd28]        # 3b21ec0 <GameCore::AI::INDEX_DIPLOACTION_ALLIANCE-0xdeab4>
    0x2085198: mov    esi,DWORD PTR [rax]
    0x208519a: xor    edx,edx
    0x208519c: mov    rdi,rbx
    0x208519f: call   1ee4fe0 <void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::MakeAllianceEvaluator>(GameCore::AI::DiplomaticActions, bool)@plt>
    0x20851a4: mov    rax,QWORD PTR [rip+0x1a964ed]        # 3b1b698 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_FRIENDSHIP-0xe52e0>
    0x20851ab: mov    esi,DWORD PTR [rax]
    0x20851ad: xor    edx,edx
    0x20851af: mov    rdi,rbx
    0x20851b2: call   1f7f7c0 <void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::DeclareFriendEvaluator>(GameCore::AI::DiplomaticActions, bool)@plt>
    0x20851b7: mov    rax,QWORD PTR [rip+0x1a84792]        # 3b09950 <GameCore::AI::INDEX_DIPLOACTION_PROPOSE_TRADE-0xf7058>
    0x20851be: mov    esi,DWORD PTR [rax]
    0x20851c0: xor    edx,edx
    0x20851c2: mov    rdi,rbx
    0x20851c5: call   1f2b3a0 <void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::ProposeDealEvaluator>(GameCore::AI::DiplomaticActions, bool)@plt>
    0x20851ca: mov    rax,QWORD PTR [rip+0x1a9791f]        # 3b1caf0 <GameCore::AI::INDEX_DIPLOACTION_ALLIANCE_RESEARCH-0xe3f08>
    0x20851d1: mov    ebp,DWORD PTR [rax]
    0x20851d3: mov    edi,ebp
    0x20851d5: call   2085370 <GameCore::AI::DiplomaticActionEvaluators::Initialize()::$_0::operator()(GameCore::AI::DiplomaticActions) const>
    0x20851da: xor    ecx,ecx
    0x20851dc: mov    rdi,rbx
    0x20851df: mov    esi,ebp
    0x20851e1: mov    edx,eax
    0x20851e3: call   1efaca0 <void GameCore::AI::DiplomaticActionEvaluators::AssociateWithAllianceType<GameCore::AI::ProposeAllianceEvaluator>(GameCore::AI::DiplomaticActions, GameCore::AllianceTypes, bool)@plt>
    0x20851e8: mov    rax,QWORD PTR [rip+0x1a912a9]        # 3b16498 <GameCore::AI::INDEX_DIPLOACTION_ALLIANCE_MILITARY-0xea564>
    0x20851ef: mov    ebp,DWORD PTR [rax]
    0x20851f1: mov    edi,ebp
    0x20851f3: call   2085370 <GameCore::AI::DiplomaticActionEvaluators::Initialize()::$_0::operator()(GameCore::AI::DiplomaticActions) const>
    0x20851f8: xor    ecx,ecx
    0x20851fa: mov    rdi,rbx
    0x20851fd: mov    esi,ebp
    0x20851ff: mov    edx,eax
    0x2085201: call   1efaca0 <void GameCore::AI::DiplomaticActionEvaluators::AssociateWithAllianceType<GameCore::AI::ProposeAllianceEvaluator>(GameCore::AI::DiplomaticActions, GameCore::AllianceTypes, bool)@plt>
    0x2085206: mov    rax,QWORD PTR [rip+0x1a8aadb]        # 3b0fce8 <GameCore::AI::INDEX_DIPLOACTION_ALLIANCE_ECONOMIC-0xf0d18>
    0x208520d: mov    ebp,DWORD PTR [rax]
    0x208520f: mov    edi,ebp
    0x2085211: call   2085370 <GameCore::AI::DiplomaticActionEvaluators::Initialize()::$_0::operator()(GameCore::AI::DiplomaticActions) const>
    0x2085216: xor    ecx,ecx
    0x2085218: mov    rdi,rbx
    0x208521b: mov    esi,ebp
    0x208521d: mov    edx,eax
    0x208521f: call   1efaca0 <void GameCore::AI::DiplomaticActionEvaluators::AssociateWithAllianceType<GameCore::AI::ProposeAllianceEvaluator>(GameCore::AI::DiplomaticActions, GameCore::AllianceTypes, bool)@plt>
    0x2085224: mov    rax,QWORD PTR [rip+0x1a8ee6d]        # 3b14098 <GameCore::AI::INDEX_DIPLOACTION_ALLIANCE_CULTURAL-0xec96c>
    0x208522b: mov    ebp,DWORD PTR [rax]
    0x208522d: mov    edi,ebp
    0x208522f: call   2085370 <GameCore::AI::DiplomaticActionEvaluators::Initialize()::$_0::operator()(GameCore::AI::DiplomaticActions) const>
    0x2085234: xor    ecx,ecx
    0x2085236: mov    rdi,rbx
    0x2085239: mov    esi,ebp
    0x208523b: mov    edx,eax
    0x208523d: call   1efaca0 <void GameCore::AI::DiplomaticActionEvaluators::AssociateWithAllianceType<GameCore::AI::ProposeAllianceEvaluator>(GameCore::AI::DiplomaticActions, GameCore::AllianceTypes, bool)@plt>
    0x2085242: mov    rax,QWORD PTR [rip+0x1a83def]        # 3b09038 <GameCore::AI::INDEX_DIPLOACTION_ALLIANCE_RELIGIOUS-0xf79d0>
    0x2085249: mov    ebp,DWORD PTR [rax]
    0x208524b: mov    edi,ebp
    0x208524d: call   2085370 <GameCore::AI::DiplomaticActionEvaluators::Initialize()::$_0::operator()(GameCore::AI::DiplomaticActions) const>
    0x2085252: xor    ecx,ecx
    0x2085254: mov    rdi,rbx
    0x2085257: mov    esi,ebp
    0x2085259: mov    edx,eax
    0x208525b: call   1efaca0 <void GameCore::AI::DiplomaticActionEvaluators::AssociateWithAllianceType<GameCore::AI::ProposeAllianceEvaluator>(GameCore::AI::DiplomaticActions, GameCore::AllianceTypes, bool)@plt>
    0x2085260: mov    rax,QWORD PTR [rip+0x1a8c8e9]        # 3b11b50 <GameCore::AI::INDEX_DIPLOACTION_ALLIANCE_TEAMUP-0xeeebc>
    0x2085267: mov    ebp,DWORD PTR [rax]
    0x2085269: mov    edi,ebp
    0x208526b: call   2085370 <GameCore::AI::DiplomaticActionEvaluators::Initialize()::$_0::operator()(GameCore::AI::DiplomaticActions) const>
    0x2085270: xor    ecx,ecx
    0x2085272: mov    rdi,rbx
    0x2085275: mov    esi,ebp
    0x2085277: mov    edx,eax
    0x2085279: call   1efaca0 <void GameCore::AI::DiplomaticActionEvaluators::AssociateWithAllianceType<GameCore::AI::ProposeAllianceEvaluator>(GameCore::AI::DiplomaticActions, GameCore::AllianceTypes, bool)@plt>
    0x208527e: mov    rax,QWORD PTR [rip+0x1a95d4b]        # 3b1afd0 <GameCore::AI::INDEX_DIPLOACTION_VIEW_TRADE-0xe59e8>
    0x2085285: mov    esi,DWORD PTR [rax]
    0x2085287: xor    edx,edx
    0x2085289: mov    rdi,rbx
    0x208528c: call   1fa6bb0 <void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::DefaultDiplomaticActionEvaluator>(GameCore::AI::DiplomaticActions, bool)@plt>
    0x2085291: mov    rax,QWORD PTR [rip+0x1a90f60]        # 3b161f8 <GameCore::AI::INDEX_DIPLOACTION_VIEW_DEMAND-0xea7c4>
    0x2085298: mov    esi,DWORD PTR [rax]
    0x208529a: xor    edx,edx
    0x208529c: mov    rdi,rbx
    0x208529f: call   1fa6bb0 <void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::DefaultDiplomaticActionEvaluator>(GameCore::AI::DiplomaticActions, bool)@plt>
    0x20852a4: mov    rax,QWORD PTR [rip+0x1a8540d]        # 3b0a6b8 <GameCore::AI::INDEX_DIPLOACTION_USE_NUCLEAR_WEAPON-0xf6308>
    0x20852ab: mov    esi,DWORD PTR [rax]
    0x20852ad: xor    edx,edx
    0x20852af: mov    rdi,rbx
    0x20852b2: call   1fa6bb0 <void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::DefaultDiplomaticActionEvaluator>(GameCore::AI::DiplomaticActions, bool)@plt>
    0x20852b7: mov    rax,QWORD PTR [rip+0x1a89c72]        # 3b0ef30 <GameCore::AI::INDEX_DIPLOACTION_LIBERATE_CITY-0xf1a94>
    0x20852be: mov    esi,DWORD PTR [rax]
    0x20852c0: xor    edx,edx
    0x20852c2: mov    rdi,rbx
    0x20852c5: call   1fa6bb0 <void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::DefaultDiplomaticActionEvaluator>(GameCore::AI::DiplomaticActions, bool)@plt>
    0x20852ca: mov    rax,QWORD PTR [rip+0x1a874cf]        # 3b0c7a0 <GameCore::AI::INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SPY-0xf4270>
    0x20852d1: mov    esi,DWORD PTR [rax]
    0x20852d3: xor    edx,edx
    0x20852d5: mov    rdi,rbx
    0x20852d8: call   1e5e830 <void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::KeepPromiseDontSpyEvaluator>(GameCore::AI::DiplomaticActions, bool)@plt>
    0x20852dd: mov    rax,QWORD PTR [rip+0x1a86e64]        # 3b0c148 <GameCore::AI::INDEX_DIPLOACTION_KEEP_PROMISE_DONT_CONVERT-0xf48cc>
    0x20852e4: mov    esi,DWORD PTR [rax]
    0x20852e6: xor    edx,edx
    0x20852e8: mov    rdi,rbx
    0x20852eb: call   1e62a80 <void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::KeepPromiseDontConvertEvaluator>(GameCore::AI::DiplomaticActions, bool)@plt>
    0x20852f0: mov    rax,QWORD PTR [rip+0x1a80bf1]        # 3b05ee8 <GameCore::AI::INDEX_DIPLOACTION_KEEP_PROMISE_DONT_DIG_ARTIFACTS-0xfab30>
    0x20852f7: mov    esi,DWORD PTR [rax]
    0x20852f9: xor    edx,edx
    0x20852fb: mov    rdi,rbx
    0x20852fe: call   1f883c0 <void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::KeepPromiseDontDigArtifactsEvaluator>(GameCore::AI::DiplomaticActions, bool)@plt>
    0x2085303: mov    rax,QWORD PTR [rip+0x1a9213e]        # 3b17448 <GameCore::AI::INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SETTLE_TOO_NEAR-0xe95d4>
    0x208530a: mov    esi,DWORD PTR [rax]
    0x208530c: xor    edx,edx
    0x208530e: mov    rdi,rbx
    0x2085311: call   1f669d0 <void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::KeepPromiseDontSettleTooNearEvaluator>(GameCore::AI::DiplomaticActions, bool)@plt>
    0x2085316: mov    rax,QWORD PTR [rip+0x1a986db]        # 3b1d9f8 <GameCore::AI::INDEX_DIPLOACTION_GRANT_INFLUENCE_TOKEN-0xe2f98>
    0x208531d: mov    esi,DWORD PTR [rax]
    0x208531f: xor    edx,edx
    0x2085321: mov    rdi,rbx
    0x2085324: call   1e95a90 <void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::GrantInfluenceEvaluator>(GameCore::AI::DiplomaticActions, bool)@plt>
    0x2085329: mov    rax,QWORD PTR [rip+0x1a80e28]        # 3b06158 <GameCore::AI::INDEX_DIPLOACTION_GIFT_UNIT-0xfa834>
    0x2085330: mov    esi,DWORD PTR [rax]
    0x2085332: xor    edx,edx
    0x2085334: mov    rdi,rbx
    0x2085337: call   1fa6bb0 <void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::DefaultDiplomaticActionEvaluator>(GameCore::AI::DiplomaticActions, bool)@plt>
    0x208533c: mov    rax,QWORD PTR [rip+0x1a85a35]        # 3b0ad78 <GameCore::AI::INDEX_DIPLOACTION_MILITARY_REQUEST-0xf5c28>
    0x2085343: mov    esi,DWORD PTR [rax]
    0x2085345: xor    edx,edx
    0x2085347: mov    rdi,rbx
    0x208534a: call   1fa6bb0 <void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::DefaultDiplomaticActionEvaluator>(GameCore::AI::DiplomaticActions, bool)@plt>
    0x208534f: mov    rax,QWORD PTR [rip+0x1a81532]        # 3b06888 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_WAR_MINOR_CIV-0xfa140>
    0x2085356: mov    esi,DWORD PTR [rax]
    0x2085358: xor    edx,edx
    0x208535a: mov    rdi,rbx
    0x208535d: call   1f473f0 <void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::MinorCivWarEvaluator>(GameCore::AI::DiplomaticActions, bool)@plt>
    0x2085362: add    rsp,0x8
    0x2085366: pop    rbx
    0x2085367: pop    r14
    0x2085369: pop    r15
    0x208536b: pop    rbp
    0x208536c: ret
    */
    throw "TODO: reconstruct 0x2084ea0";
}
// XP2 pending 0x20853e0
void GameCore::AI::DiplomaticActionEvaluators::Uninitialize() {
    /* XP2 assembly
    0x20853e0: push   rbx
    0x20853e1: mov    rbx,rdi
    0x20853e4: mov    BYTE PTR [rbx],0x0
    0x20853e7: lea    rdi,[rbx+0x28]
    0x20853eb: call   1fb4b20 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::clear()@plt>
    0x20853f0: lea    rdi,[rbx+0x48]
    0x20853f4: call   1f1c940 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::clear()@plt>
    0x20853f9: lea    rdi,[rbx+0x68]
    0x20853fd: call   1f39580 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::clear()@plt>
    0x2085402: lea    rdi,[rbx+0x88]
    0x2085409: call   1f39580 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::clear()@plt>
    0x208540e: lea    rdi,[rbx+0xa8]
    0x2085415: call   1e163d0 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::clear()@plt>
    0x208541a: add    rbx,0xc8
    0x2085421: mov    rdi,rbx
    0x2085424: pop    rbx
    0x2085425: jmp    1fa7bd0 <eastl::vector<bool, eastl::allocator>::clear()@plt>
    */
    throw "TODO: reconstruct 0x20853e0";
}
// XP2 pending 0x2085430
GameCore::FixedPoint GameCore::AI::DiplomaticActionEvaluators::Cost(GameCore::AI::DiplomaticActions action, const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, const GameCore::AI::Diplomatic * c) const {
    /* XP2 assembly
    0x2085430: push   rbp
    0x2085431: push   r15
    0x2085433: push   r14
    0x2085435: push   r13
    0x2085437: push   r12
    0x2085439: push   rbx
    0x208543a: sub    rsp,0x58
    0x208543e: mov    r12,r9
    0x2085441: mov    r15,r8
    0x2085444: mov    r13,rcx
    0x2085447: mov    ebp,edx
    0x2085449: mov    rbx,rsi
    0x208544c: mov    r14,rdi
    0x208544f: test   ebp,ebp
    0x2085451: js     20854f8
    0x2085457: add    rbx,0x8
    0x208545b: mov    rdi,rbx
    0x208545e: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x2085463: cmp    eax,ebp
    0x2085465: jle    20854f8
    0x208546b: mov    rdi,rbx
    0x208546e: mov    esi,ebp
    0x2085470: call   1f8ed30 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int) const@plt>
    0x2085475: lea    rdi,[rsp+0x20]
    0x208547a: mov    rsi,rax
    0x208547d: call   1f8d630 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::function(std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)> const&)@plt>
    0x2085482: cmp    QWORD PTR [rsp+0x40],0x0
    0x2085488: je     2085504
    0x208548a: lea    rsi,[rsp+0x20]
    0x208548f: mov    rdi,r14
    0x2085492: mov    rdx,r13
    0x2085495: mov    rcx,r15
    0x2085498: mov    r8,r12
    0x208549b: call   1f80700 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator()(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*) const@plt>
    0x20854a0: mov    rdi,r12
    0x20854a3: mov    esi,ebp
    0x20854a5: call   1f26950 <GameCore::AI::Diplomatic::GetActionDesirability(GameCore::AI::DiplomaticActions) const@plt>
    0x20854aa: cmp    eax,0xffffffff
    0x20854ad: je     2085510
    0x20854af: cmp    eax,0x1
    0x20854b2: jne    2085577
    0x20854b8: lea    rdi,[rsp+0x18]
    0x20854bd: xor    esi,esi
    0x20854bf: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20854c4: lea    rsi,[rsp+0x18]
    0x20854c9: mov    rdi,r14
    0x20854cc: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x20854d1: test   al,al
    0x20854d3: je     2085550
    0x20854d5: lea    rdi,[rsp+0x10]
    0x20854da: mov    esi,0x2
    0x20854df: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20854e4: lea    rdi,[rsp+0x8]
    0x20854e9: lea    rdx,[rsp+0x10]
    0x20854ee: mov    rsi,r14
    0x20854f1: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20854f6: jmp    208556a
    0x20854f8: xor    esi,esi
    0x20854fa: mov    rdi,r14
    0x20854fd: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2085502: jmp    2085581
    0x2085504: xor    esi,esi
    0x2085506: mov    rdi,r14
    0x2085509: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208550e: jmp    2085577
    0x2085510: lea    rdi,[rsp+0x18]
    0x2085515: xor    esi,esi
    0x2085517: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208551c: lea    rsi,[rsp+0x18]
    0x2085521: mov    rdi,r14
    0x2085524: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2085529: test   al,al
    0x208552b: je     208555e
    0x208552d: lea    rdi,[rsp+0x10]
    0x2085532: mov    esi,0x2
    0x2085537: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208553c: lea    rdi,[rsp+0x8]
    0x2085541: lea    rdx,[rsp+0x10]
    0x2085546: mov    rsi,r14
    0x2085549: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x208554e: jmp    208556a
    0x2085550: lea    rdi,[rsp+0x8]
    0x2085555: xor    esi,esi
    0x2085557: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208555c: jmp    208556a
    0x208555e: lea    rdi,[rsp+0x8]
    0x2085563: xor    esi,esi
    0x2085565: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208556a: lea    rsi,[rsp+0x8]
    0x208556f: mov    rdi,r14
    0x2085572: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2085577: lea    rdi,[rsp+0x20]
    0x208557c: call   1f9d350 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::~function()@plt>
    0x2085581: mov    rax,r14
    0x2085584: add    rsp,0x58
    0x2085588: pop    rbx
    0x2085589: pop    r12
    0x208558b: pop    r13
    0x208558d: pop    r14
    0x208558f: pop    r15
    0x2085591: pop    rbp
    0x2085592: ret
    0x2085593: jmp    208559f
    0x2085595: jmp    208559f
    0x2085597: jmp    208559f
    0x2085599: jmp    208559f
    0x208559b: jmp    208559f
    0x208559d: jmp    208559f
    0x208559f: mov    rbx,rax
    0x20855a2: lea    rdi,[rsp+0x20]
    0x20855a7: call   1f9d350 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::~function()@plt>
    0x20855ac: mov    rdi,rbx
    0x20855af: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2085430";
}
// XP2 pending 0x20855c0
GameCore::FixedPoint GameCore::AI::DiplomaticActionEvaluators::Desirability(GameCore::AI::DiplomaticActions action, const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, const GameCore::AI::Diplomatic * c) const {
    /* XP2 assembly
    0x20855c0: push   rbp
    0x20855c1: push   r15
    0x20855c3: push   r14
    0x20855c5: push   r13
    0x20855c7: push   r12
    0x20855c9: push   rbx
    0x20855ca: sub    rsp,0x58
    0x20855ce: mov    r12,r9
    0x20855d1: mov    r15,r8
    0x20855d4: mov    r13,rcx
    0x20855d7: mov    ebp,edx
    0x20855d9: mov    rbx,rsi
    0x20855dc: mov    r14,rdi
    0x20855df: test   ebp,ebp
    0x20855e1: js     2085689
    0x20855e7: lea    rdi,[rbx+0x8]
    0x20855eb: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x20855f0: cmp    eax,ebp
    0x20855f2: jle    2085689
    0x20855f8: add    rbx,0x28
    0x20855fc: mov    rdi,rbx
    0x20855ff: mov    esi,ebp
    0x2085601: call   1f8ed30 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int) const@plt>
    0x2085606: lea    rdi,[rsp+0x20]
    0x208560b: mov    rsi,rax
    0x208560e: call   1f8d630 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::function(std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)> const&)@plt>
    0x2085613: cmp    QWORD PTR [rsp+0x40],0x0
    0x2085619: je     2085695
    0x208561b: lea    rsi,[rsp+0x20]
    0x2085620: mov    rdi,r14
    0x2085623: mov    rdx,r13
    0x2085626: mov    rcx,r15
    0x2085629: mov    r8,r12
    0x208562c: call   1f80700 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator()(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*) const@plt>
    0x2085631: mov    rdi,r12
    0x2085634: mov    esi,ebp
    0x2085636: call   1f26950 <GameCore::AI::Diplomatic::GetActionDesirability(GameCore::AI::DiplomaticActions) const@plt>
    0x208563b: cmp    eax,0xffffffff
    0x208563e: je     20856a1
    0x2085640: cmp    eax,0x1
    0x2085643: jne    2085708
    0x2085649: lea    rdi,[rsp+0x18]
    0x208564e: xor    esi,esi
    0x2085650: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2085655: lea    rsi,[rsp+0x18]
    0x208565a: mov    rdi,r14
    0x208565d: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2085662: test   al,al
    0x2085664: je     20856e1
    0x2085666: lea    rdi,[rsp+0x10]
    0x208566b: mov    esi,0x2
    0x2085670: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2085675: lea    rdi,[rsp+0x8]
    0x208567a: lea    rdx,[rsp+0x10]
    0x208567f: mov    rsi,r14
    0x2085682: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x2085687: jmp    20856fb
    0x2085689: xor    esi,esi
    0x208568b: mov    rdi,r14
    0x208568e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2085693: jmp    2085712
    0x2085695: xor    esi,esi
    0x2085697: mov    rdi,r14
    0x208569a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208569f: jmp    2085708
    0x20856a1: lea    rdi,[rsp+0x18]
    0x20856a6: xor    esi,esi
    0x20856a8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20856ad: lea    rsi,[rsp+0x18]
    0x20856b2: mov    rdi,r14
    0x20856b5: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x20856ba: test   al,al
    0x20856bc: je     20856ef
    0x20856be: lea    rdi,[rsp+0x10]
    0x20856c3: mov    esi,0x2
    0x20856c8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20856cd: lea    rdi,[rsp+0x8]
    0x20856d2: lea    rdx,[rsp+0x10]
    0x20856d7: mov    rsi,r14
    0x20856da: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20856df: jmp    20856fb
    0x20856e1: lea    rdi,[rsp+0x8]
    0x20856e6: xor    esi,esi
    0x20856e8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20856ed: jmp    20856fb
    0x20856ef: lea    rdi,[rsp+0x8]
    0x20856f4: xor    esi,esi
    0x20856f6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20856fb: lea    rsi,[rsp+0x8]
    0x2085700: mov    rdi,r14
    0x2085703: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2085708: lea    rdi,[rsp+0x20]
    0x208570d: call   1f9d350 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::~function()@plt>
    0x2085712: mov    rax,r14
    0x2085715: add    rsp,0x58
    0x2085719: pop    rbx
    0x208571a: pop    r12
    0x208571c: pop    r13
    0x208571e: pop    r14
    0x2085720: pop    r15
    0x2085722: pop    rbp
    0x2085723: ret
    0x2085724: jmp    2085730
    0x2085726: jmp    2085730
    0x2085728: jmp    2085730
    0x208572a: jmp    2085730
    0x208572c: jmp    2085730
    0x208572e: jmp    2085730
    0x2085730: mov    rbx,rax
    0x2085733: lea    rdi,[rsp+0x20]
    0x2085738: call   1f9d350 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::~function()@plt>
    0x208573d: mov    rdi,rbx
    0x2085740: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20855c0";
}
// XP2 pending 0x208e670
bool GameCore::AI::DiplomaticActionEvaluators::IsReady(GameCore::AI::DiplomaticActions action, const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, bool isPrep) const {
    /* XP2 assembly
    0x208e670: push   rbp
    0x208e671: push   r14
    0x208e673: push   rbx
    0x208e674: sub    rsp,0x30
    0x208e678: mov    ebp,r8d
    0x208e67b: mov    r14,rcx
    0x208e67e: mov    rbx,rdx
    0x208e681: cmp    esi,0xffffffff
    0x208e684: je     208e6b8
    0x208e686: add    rdi,0x48
    0x208e68a: call   1fac1b0 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::operator[](unsigned int) const@plt>
    0x208e68f: mov    rdi,rsp
    0x208e692: mov    rsi,rax
    0x208e695: call   1e2be50 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::function(std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)> const&)@plt>
    0x208e69a: cmp    QWORD PTR [rsp+0x20],0x0
    0x208e6a0: je     208e6bc
    0x208e6a2: movzx  ecx,bpl
    0x208e6a6: mov    rdi,rsp
    0x208e6a9: mov    rsi,rbx
    0x208e6ac: mov    rdx,r14
    0x208e6af: call   1eedfa0 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::operator()(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool) const@plt>
    0x208e6b4: mov    ebx,eax
    0x208e6b6: jmp    208e6be
    0x208e6b8: xor    ebx,ebx
    0x208e6ba: jmp    208e6c6
    0x208e6bc: xor    ebx,ebx
    0x208e6be: mov    rdi,rsp
    0x208e6c1: call   1eebe90 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::~function()@plt>
    0x208e6c6: mov    eax,ebx
    0x208e6c8: add    rsp,0x30
    0x208e6cc: pop    rbx
    0x208e6cd: pop    r14
    0x208e6cf: pop    rbp
    0x208e6d0: ret
    0x208e6d1: mov    rbx,rax
    0x208e6d4: mov    rdi,rsp
    0x208e6d7: call   1eebe90 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::~function()@plt>
    0x208e6dc: mov    rdi,rbx
    0x208e6df: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x208e670";
}
// XP2 pending 0x208e6f0
void GameCore::AI::DiplomaticActionEvaluators::PrepareForAction(GameCore::AI::DiplomaticActions action, GameCore::Player::Instance & a, const GameCore::Player::Instance & b) {
    /* XP2 assembly
    0x208e6f0: push   r14
    0x208e6f2: push   rbx
    0x208e6f3: sub    rsp,0x38
    0x208e6f7: mov    r14,rcx
    0x208e6fa: mov    rbx,rdx
    0x208e6fd: cmp    esi,0xffffffff
    0x208e700: je     208e734
    0x208e702: add    rdi,0x68
    0x208e706: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208e70b: mov    rdi,rsp
    0x208e70e: mov    rsi,rax
    0x208e711: call   1f0a160 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::function(std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)> const&)@plt>
    0x208e716: cmp    QWORD PTR [rsp+0x20],0x0
    0x208e71c: je     208e72c
    0x208e71e: mov    rdi,rsp
    0x208e721: mov    rsi,rbx
    0x208e724: mov    rdx,r14
    0x208e727: call   1e3b3b0 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator()(GameCore::Player::Instance&, GameCore::Player::Instance const&) const@plt>
    0x208e72c: mov    rdi,rsp
    0x208e72f: call   1e2a880 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::~function()@plt>
    0x208e734: add    rsp,0x38
    0x208e738: pop    rbx
    0x208e739: pop    r14
    0x208e73b: ret
    0x208e73c: mov    rbx,rax
    0x208e73f: mov    rdi,rsp
    0x208e742: call   1e2a880 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::~function()@plt>
    0x208e747: mov    rdi,rbx
    0x208e74a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x208e6f0";
}
// XP2 pending 0x208e750
void GameCore::AI::DiplomaticActionEvaluators::TakeAction(GameCore::AI::DiplomaticActions action, GameCore::Player::Instance & a, const GameCore::Player::Instance & b) {
    /* XP2 assembly
    0x208e750: push   r14
    0x208e752: push   rbx
    0x208e753: sub    rsp,0x38
    0x208e757: mov    r14,rcx
    0x208e75a: mov    rbx,rdx
    0x208e75d: cmp    esi,0xffffffff
    0x208e760: je     208e797
    0x208e762: add    rdi,0x88
    0x208e769: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208e76e: mov    rdi,rsp
    0x208e771: mov    rsi,rax
    0x208e774: call   1f0a160 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::function(std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)> const&)@plt>
    0x208e779: cmp    QWORD PTR [rsp+0x20],0x0
    0x208e77f: je     208e78f
    0x208e781: mov    rdi,rsp
    0x208e784: mov    rsi,rbx
    0x208e787: mov    rdx,r14
    0x208e78a: call   1e3b3b0 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator()(GameCore::Player::Instance&, GameCore::Player::Instance const&) const@plt>
    0x208e78f: mov    rdi,rsp
    0x208e792: call   1e2a880 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::~function()@plt>
    0x208e797: add    rsp,0x38
    0x208e79b: pop    rbx
    0x208e79c: pop    r14
    0x208e79e: ret
    0x208e79f: mov    rbx,rax
    0x208e7a2: mov    rdi,rsp
    0x208e7a5: call   1e2a880 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::~function()@plt>
    0x208e7aa: mov    rdi,rbx
    0x208e7ad: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x208e750";
}
// XP2 pending 0x208e620
bool GameCore::AI::DiplomaticActionEvaluators::MustReevaluate(GameCore::AI::DiplomaticActions action) const {
    /* XP2 assembly
    0x208e620: push   rbp
    0x208e621: push   rbx
    0x208e622: push   rax
    0x208e623: mov    ebp,esi
    0x208e625: mov    rbx,rdi
    0x208e628: cmp    ebp,0xffffffff
    0x208e62b: je     208e652
    0x208e62d: add    rbx,0xc8
    0x208e634: mov    rdi,rbx
    0x208e637: call   1f045f0 <eastl::vector<bool, eastl::allocator>::size() const@plt>
    0x208e63c: cmp    eax,ebp
    0x208e63e: jle    208e652
    0x208e640: mov    rdi,rbx
    0x208e643: mov    esi,ebp
    0x208e645: call   1ebecd0 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int) const@plt>
    0x208e64a: cmp    BYTE PTR [rax],0x0
    0x208e64d: setne  al
    0x208e650: jmp    208e654
    0x208e652: xor    eax,eax
    0x208e654: add    rsp,0x8
    0x208e658: pop    rbx
    0x208e659: pop    rbp
    0x208e65a: ret
    */
    throw "TODO: reconstruct 0x208e620";
}
// XP2 pending 0x2085750
GameCore::FixedPoint GameCore::AI::DiplomaticActionEvaluators::EvaluateDeal(GameCore::AI::DiplomaticActions action, const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & extra, uint & secondExtra, GameCore::AI::DealDirection direction) const {
    /* XP2 assembly
    0x2085750: push   rbp
    0x2085751: push   r15
    0x2085753: push   r14
    0x2085755: push   r13
    0x2085757: push   r12
    0x2085759: push   rbx
    0x208575a: sub    rsp,0x48
    0x208575e: mov    r14,r9
    0x2085761: mov    r15,r8
    0x2085764: mov    r12,rcx
    0x2085767: mov    ebp,edx
    0x2085769: mov    rbx,rsi
    0x208576c: mov    r13,rdi
    0x208576f: test   ebp,ebp
    0x2085771: js     20857d8
    0x2085773: lea    rdi,[rbx+0x8]
    0x2085777: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x208577c: cmp    eax,ebp
    0x208577e: jle    20857d8
    0x2085780: add    rbx,0xa8
    0x2085787: mov    rdi,rbx
    0x208578a: mov    esi,ebp
    0x208578c: call   1e0e870 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::operator[](unsigned int) const@plt>
    0x2085791: lea    rdi,[rsp+0x10]
    0x2085796: mov    rsi,rax
    0x2085799: call   1e24260 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::function(std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)> const&)@plt>
    0x208579e: cmp    QWORD PTR [rsp+0x30],0x0
    0x20857a4: je     20857e4
    0x20857a6: mov    rdi,rbx
    0x20857a9: mov    esi,ebp
    0x20857ab: call   1e0e870 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::operator[](unsigned int) const@plt>
    0x20857b0: mov    ecx,DWORD PTR [rsp+0x88]
    0x20857b7: mov    DWORD PTR [rsp],ecx
    0x20857ba: mov    rdi,r13
    0x20857bd: mov    rsi,rax
    0x20857c0: mov    rdx,r12
    0x20857c3: mov    rcx,r15
    0x20857c6: mov    r8,r14
    0x20857c9: mov    r9,QWORD PTR [rsp+0x80]
    0x20857d1: call   1edca10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::operator()(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection) const@plt>
    0x20857d6: jmp    20857ee
    0x20857d8: xor    esi,esi
    0x20857da: mov    rdi,r13
    0x20857dd: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20857e2: jmp    20857f8
    0x20857e4: xor    esi,esi
    0x20857e6: mov    rdi,r13
    0x20857e9: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20857ee: lea    rdi,[rsp+0x10]
    0x20857f3: call   1f4a750 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::~function()@plt>
    0x20857f8: mov    rax,r13
    0x20857fb: add    rsp,0x48
    0x20857ff: pop    rbx
    0x2085800: pop    r12
    0x2085802: pop    r13
    0x2085804: pop    r14
    0x2085806: pop    r15
    0x2085808: pop    rbp
    0x2085809: ret
    0x208580a: mov    rbx,rax
    0x208580d: lea    rdi,[rsp+0x10]
    0x2085812: call   1f4a750 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::~function()@plt>
    0x2085817: mov    rdi,rbx
    0x208581a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2085750";
}
// XP2 pending 0x208c880
void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::DiplomaticEmbassyEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals) {
    /* XP2 assembly
    0x208c880: push   rbp
    0x208c881: push   r15
    0x208c883: push   r14
    0x208c885: push   rbx
    0x208c886: push   rax
    0x208c887: mov    r14d,edx
    0x208c88a: mov    ebp,esi
    0x208c88c: mov    rbx,rdi
    0x208c88f: lea    r15,[rbx+0x28]
    0x208c893: mov    rdi,r15
    0x208c896: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x208c89b: test   ebp,ebp
    0x208c89d: js     208c98a
    0x208c8a3: cmp    eax,ebp
    0x208c8a5: jl     208c98a
    0x208c8ab: mov    rax,QWORD PTR [rip+0x1a9093e]        # 3b1d1f0 <GameCore::AI::DiplomaticEmbassyEvaluator::Cost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a94c40>
    0x208c8b2: mov    QWORD PTR [rsp],rax
    0x208c8b6: lea    rdi,[rbx+0x8]
    0x208c8ba: mov    esi,ebp
    0x208c8bc: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208c8c1: mov    rsi,rsp
    0x208c8c4: mov    rdi,rax
    0x208c8c7: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208c8cc: mov    rax,QWORD PTR [rip+0x1a846dd]        # 3b10fb0 <GameCore::AI::DiplomaticEmbassyEvaluator::Desirability(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a889a0>
    0x208c8d3: mov    QWORD PTR [rsp],rax
    0x208c8d7: mov    rdi,r15
    0x208c8da: mov    esi,ebp
    0x208c8dc: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208c8e1: mov    rsi,rsp
    0x208c8e4: mov    rdi,rax
    0x208c8e7: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208c8ec: mov    rax,QWORD PTR [rip+0x1a7d61d]        # 3b09f10 <GameCore::AI::DiplomaticEmbassyEvaluator::IsReady(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)+0x1a817a0>
    0x208c8f3: mov    QWORD PTR [rsp],rax
    0x208c8f7: lea    rdi,[rbx+0x48]
    0x208c8fb: mov    esi,ebp
    0x208c8fd: call   1e77d50 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208c902: mov    rsi,rsp
    0x208c905: mov    rdi,rax
    0x208c908: call   1f4c250 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>& std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::operator=<bool (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool), void>(bool (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool))@plt>
    0x208c90d: mov    rax,QWORD PTR [rip+0x1a94d4c]        # 3b21660 <GameCore::AI::DiplomaticEmbassyEvaluator::PrepareAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a8f930>
    0x208c914: mov    QWORD PTR [rsp],rax
    0x208c918: lea    rdi,[rbx+0x68]
    0x208c91c: mov    esi,ebp
    0x208c91e: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208c923: mov    rsi,rsp
    0x208c926: mov    rdi,rax
    0x208c929: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208c92e: mov    rax,QWORD PTR [rip+0x1a8a203]        # 3b16b38 <GameCore::AI::DiplomaticEmbassyEvaluator::TakeAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a8e278>
    0x208c935: mov    QWORD PTR [rsp],rax
    0x208c939: lea    rdi,[rbx+0x88]
    0x208c940: mov    esi,ebp
    0x208c942: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208c947: mov    rsi,rsp
    0x208c94a: mov    rdi,rax
    0x208c94d: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208c952: mov    rax,QWORD PTR [rip+0x1a8b6ef]        # 3b18048 <GameCore::AI::DiplomaticEmbassyEvaluator::EvaluateDeal(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)+0x1a862c8>
    0x208c959: mov    QWORD PTR [rsp],rax
    0x208c95d: lea    rdi,[rbx+0xa8]
    0x208c964: mov    esi,ebp
    0x208c966: call   1e7b700 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208c96b: mov    rsi,rsp
    0x208c96e: mov    rdi,rax
    0x208c971: call   1f5ecf0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection))@plt>
    0x208c976: add    rbx,0xc8
    0x208c97d: mov    rdi,rbx
    0x208c980: mov    esi,ebp
    0x208c982: call   1f41900 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int)@plt>
    0x208c987: mov    BYTE PTR [rax],r14b
    0x208c98a: add    rsp,0x8
    0x208c98e: pop    rbx
    0x208c98f: pop    r14
    0x208c991: pop    r15
    0x208c993: pop    rbp
    0x208c994: ret
    */
    throw "TODO: reconstruct 0x208c880";
}
// XP2 pending 0x208c9a0
void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::DemandTributeEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals) {
    /* XP2 assembly
    0x208c9a0: push   rbp
    0x208c9a1: push   r15
    0x208c9a3: push   r14
    0x208c9a5: push   rbx
    0x208c9a6: push   rax
    0x208c9a7: mov    r14d,edx
    0x208c9aa: mov    ebp,esi
    0x208c9ac: mov    rbx,rdi
    0x208c9af: lea    r15,[rbx+0x28]
    0x208c9b3: mov    rdi,r15
    0x208c9b6: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x208c9bb: test   ebp,ebp
    0x208c9bd: js     208caaa
    0x208c9c3: cmp    eax,ebp
    0x208c9c5: jl     208caaa
    0x208c9cb: mov    rax,QWORD PTR [rip+0x1a8c636]        # 3b19008 <GameCore::AI::DemandTributeEvaluator::Cost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a91138>
    0x208c9d2: mov    QWORD PTR [rsp],rax
    0x208c9d6: lea    rdi,[rbx+0x8]
    0x208c9da: mov    esi,ebp
    0x208c9dc: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208c9e1: mov    rsi,rsp
    0x208c9e4: mov    rdi,rax
    0x208c9e7: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208c9ec: mov    rax,QWORD PTR [rip+0x1a7de15]        # 3b0a808 <GameCore::AI::DemandTributeEvaluator::Desirability(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a828c8>
    0x208c9f3: mov    QWORD PTR [rsp],rax
    0x208c9f7: mov    rdi,r15
    0x208c9fa: mov    esi,ebp
    0x208c9fc: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208ca01: mov    rsi,rsp
    0x208ca04: mov    rdi,rax
    0x208ca07: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208ca0c: mov    rax,QWORD PTR [rip+0x1a8d5d5]        # 3b19fe8 <GameCore::AI::DemandTributeEvaluator::IsReady(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)+0x1a91f38>
    0x208ca13: mov    QWORD PTR [rsp],rax
    0x208ca17: lea    rdi,[rbx+0x48]
    0x208ca1b: mov    esi,ebp
    0x208ca1d: call   1e77d50 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208ca22: mov    rsi,rsp
    0x208ca25: mov    rdi,rax
    0x208ca28: call   1f4c250 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>& std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::operator=<bool (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool), void>(bool (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool))@plt>
    0x208ca2d: mov    rax,QWORD PTR [rip+0x1a8e16c]        # 3b1aba0 <GameCore::AI::DemandTributeEvaluator::PrepareAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a88910>
    0x208ca34: mov    QWORD PTR [rsp],rax
    0x208ca38: lea    rdi,[rbx+0x68]
    0x208ca3c: mov    esi,ebp
    0x208ca3e: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208ca43: mov    rsi,rsp
    0x208ca46: mov    rdi,rax
    0x208ca49: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208ca4e: mov    rax,QWORD PTR [rip+0x1a8697b]        # 3b133d0 <GameCore::AI::DemandTributeEvaluator::TakeAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a8b2d0>
    0x208ca55: mov    QWORD PTR [rsp],rax
    0x208ca59: lea    rdi,[rbx+0x88]
    0x208ca60: mov    esi,ebp
    0x208ca62: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208ca67: mov    rsi,rsp
    0x208ca6a: mov    rdi,rax
    0x208ca6d: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208ca72: mov    rax,QWORD PTR [rip+0x1a92017]        # 3b1ea90 <GameCore::AI::DemandTributeEvaluator::EvaluateDeal(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)+0x1a8c7f0>
    0x208ca79: mov    QWORD PTR [rsp],rax
    0x208ca7d: lea    rdi,[rbx+0xa8]
    0x208ca84: mov    esi,ebp
    0x208ca86: call   1e7b700 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208ca8b: mov    rsi,rsp
    0x208ca8e: mov    rdi,rax
    0x208ca91: call   1f5ecf0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection))@plt>
    0x208ca96: add    rbx,0xc8
    0x208ca9d: mov    rdi,rbx
    0x208caa0: mov    esi,ebp
    0x208caa2: call   1f41900 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int)@plt>
    0x208caa7: mov    BYTE PTR [rax],r14b
    0x208caaa: add    rsp,0x8
    0x208caae: pop    rbx
    0x208caaf: pop    r14
    0x208cab1: pop    r15
    0x208cab3: pop    rbp
    0x208cab4: ret
    */
    throw "TODO: reconstruct 0x208c9a0";
}
// XP2 pending 0x208cac0
void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::OpenBordersEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals) {
    /* XP2 assembly
    0x208cac0: push   rbp
    0x208cac1: push   r15
    0x208cac3: push   r14
    0x208cac5: push   rbx
    0x208cac6: push   rax
    0x208cac7: mov    r14d,edx
    0x208caca: mov    ebp,esi
    0x208cacc: mov    rbx,rdi
    0x208cacf: lea    r15,[rbx+0x28]
    0x208cad3: mov    rdi,r15
    0x208cad6: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x208cadb: test   ebp,ebp
    0x208cadd: js     208cbca
    0x208cae3: cmp    eax,ebp
    0x208cae5: jl     208cbca
    0x208caeb: mov    rax,QWORD PTR [rip+0x1a9211e]        # 3b1ec10 <GameCore::AI::OpenBordersEvaluator::Cost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a94a10>
    0x208caf2: mov    QWORD PTR [rsp],rax
    0x208caf6: lea    rdi,[rbx+0x8]
    0x208cafa: mov    esi,ebp
    0x208cafc: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cb01: mov    rsi,rsp
    0x208cb04: mov    rdi,rax
    0x208cb07: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208cb0c: mov    rax,QWORD PTR [rip+0x1a79d45]        # 3b06858 <GameCore::AI::OpenBordersEvaluator::Desirability(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a7c5b8>
    0x208cb13: mov    QWORD PTR [rsp],rax
    0x208cb17: mov    rdi,r15
    0x208cb1a: mov    esi,ebp
    0x208cb1c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cb21: mov    rsi,rsp
    0x208cb24: mov    rdi,rax
    0x208cb27: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208cb2c: mov    rax,QWORD PTR [rip+0x1a8594d]        # 3b12480 <GameCore::AI::OpenBordersEvaluator::IsReady(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)+0x1a87f10>
    0x208cb33: mov    QWORD PTR [rsp],rax
    0x208cb37: lea    rdi,[rbx+0x48]
    0x208cb3b: mov    esi,ebp
    0x208cb3d: call   1e77d50 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cb42: mov    rsi,rsp
    0x208cb45: mov    rdi,rax
    0x208cb48: call   1f4c250 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>& std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::operator=<bool (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool), void>(bool (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool))@plt>
    0x208cb4d: mov    rax,QWORD PTR [rip+0x1a8746c]        # 3b13fc0 <GameCore::AI::OpenBordersEvaluator::PrepareAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a81d10>
    0x208cb54: mov    QWORD PTR [rsp],rax
    0x208cb58: lea    rdi,[rbx+0x68]
    0x208cb5c: mov    esi,ebp
    0x208cb5e: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cb63: mov    rsi,rsp
    0x208cb66: mov    rdi,rax
    0x208cb69: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208cb6e: mov    rax,QWORD PTR [rip+0x1a79b6b]        # 3b066e0 <GameCore::AI::OpenBordersEvaluator::TakeAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a7c160>
    0x208cb75: mov    QWORD PTR [rsp],rax
    0x208cb79: lea    rdi,[rbx+0x88]
    0x208cb80: mov    esi,ebp
    0x208cb82: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cb87: mov    rsi,rsp
    0x208cb8a: mov    rdi,rax
    0x208cb8d: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208cb92: mov    rax,QWORD PTR [rip+0x1a9439f]        # 3b20f38 <GameCore::AI::OpenBordersEvaluator::EvaluateDeal(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)+0x1a8ec78>
    0x208cb99: mov    QWORD PTR [rsp],rax
    0x208cb9d: lea    rdi,[rbx+0xa8]
    0x208cba4: mov    esi,ebp
    0x208cba6: call   1e7b700 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cbab: mov    rsi,rsp
    0x208cbae: mov    rdi,rax
    0x208cbb1: call   1f5ecf0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection))@plt>
    0x208cbb6: add    rbx,0xc8
    0x208cbbd: mov    rdi,rbx
    0x208cbc0: mov    esi,ebp
    0x208cbc2: call   1f41900 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cbc7: mov    BYTE PTR [rax],r14b
    0x208cbca: add    rsp,0x8
    0x208cbce: pop    rbx
    0x208cbcf: pop    r14
    0x208cbd1: pop    r15
    0x208cbd3: pop    rbp
    0x208cbd4: ret
    */
    throw "TODO: reconstruct 0x208cac0";
}
// XP2 pending 0x208cbe0
void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::DefensivePactEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals) {
    /* XP2 assembly
    0x208cbe0: push   rbp
    0x208cbe1: push   r15
    0x208cbe3: push   r14
    0x208cbe5: push   rbx
    0x208cbe6: push   rax
    0x208cbe7: mov    r14d,edx
    0x208cbea: mov    ebp,esi
    0x208cbec: mov    rbx,rdi
    0x208cbef: lea    r15,[rbx+0x28]
    0x208cbf3: mov    rdi,r15
    0x208cbf6: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x208cbfb: test   ebp,ebp
    0x208cbfd: js     208ccea
    0x208cc03: cmp    eax,ebp
    0x208cc05: jl     208ccea
    0x208cc0b: mov    rax,QWORD PTR [rip+0x1a8e5ce]        # 3b1b1e0 <GameCore::AI::DefensivePactEvaluator::Cost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a934b0>
    0x208cc12: mov    QWORD PTR [rsp],rax
    0x208cc16: lea    rdi,[rbx+0x8]
    0x208cc1a: mov    esi,ebp
    0x208cc1c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cc21: mov    rsi,rsp
    0x208cc24: mov    rdi,rax
    0x208cc27: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208cc2c: mov    rax,QWORD PTR [rip+0x1a8830d]        # 3b14f40 <GameCore::AI::DefensivePactEvaluator::Desirability(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a8d170>
    0x208cc33: mov    QWORD PTR [rsp],rax
    0x208cc37: mov    rdi,r15
    0x208cc3a: mov    esi,ebp
    0x208cc3c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cc41: mov    rsi,rsp
    0x208cc44: mov    rdi,rax
    0x208cc47: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208cc4c: mov    rax,QWORD PTR [rip+0x1a7fadd]        # 3b0c730 <GameCore::AI::DefensivePactEvaluator::IsReady(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)+0x1a848c0>
    0x208cc53: mov    QWORD PTR [rsp],rax
    0x208cc57: lea    rdi,[rbx+0x48]
    0x208cc5b: mov    esi,ebp
    0x208cc5d: call   1e77d50 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cc62: mov    rsi,rsp
    0x208cc65: mov    rdi,rax
    0x208cc68: call   1f4c250 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>& std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::operator=<bool (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool), void>(bool (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool))@plt>
    0x208cc6d: mov    rax,QWORD PTR [rip+0x1a8e024]        # 3b1ac98 <GameCore::AI::DefensivePactEvaluator::PrepareAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a889c8>
    0x208cc74: mov    QWORD PTR [rsp],rax
    0x208cc78: lea    rdi,[rbx+0x68]
    0x208cc7c: mov    esi,ebp
    0x208cc7e: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cc83: mov    rsi,rsp
    0x208cc86: mov    rdi,rax
    0x208cc89: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208cc8e: mov    rax,QWORD PTR [rip+0x1a7d6c3]        # 3b0a358 <GameCore::AI::DefensivePactEvaluator::TakeAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a82498>
    0x208cc95: mov    QWORD PTR [rsp],rax
    0x208cc99: lea    rdi,[rbx+0x88]
    0x208cca0: mov    esi,ebp
    0x208cca2: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cca7: mov    rsi,rsp
    0x208ccaa: mov    rdi,rax
    0x208ccad: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208ccb2: mov    rax,QWORD PTR [rip+0x1a7e7a7]        # 3b0b460 <GameCore::AI::DefensivePactEvaluator::EvaluateDeal(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)+0x1a79180>
    0x208ccb9: mov    QWORD PTR [rsp],rax
    0x208ccbd: lea    rdi,[rbx+0xa8]
    0x208ccc4: mov    esi,ebp
    0x208ccc6: call   1e7b700 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cccb: mov    rsi,rsp
    0x208ccce: mov    rdi,rax
    0x208ccd1: call   1f5ecf0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection))@plt>
    0x208ccd6: add    rbx,0xc8
    0x208ccdd: mov    rdi,rbx
    0x208cce0: mov    esi,ebp
    0x208cce2: call   1f41900 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cce7: mov    BYTE PTR [rax],r14b
    0x208ccea: add    rsp,0x8
    0x208ccee: pop    rbx
    0x208ccef: pop    r14
    0x208ccf1: pop    r15
    0x208ccf3: pop    rbp
    0x208ccf4: ret
    */
    throw "TODO: reconstruct 0x208cbe0";
}
// XP2 pending 0x208cd00
void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::JointWarEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals) {
    /* XP2 assembly
    0x208cd00: push   rbp
    0x208cd01: push   r15
    0x208cd03: push   r14
    0x208cd05: push   rbx
    0x208cd06: push   rax
    0x208cd07: mov    r14d,edx
    0x208cd0a: mov    ebp,esi
    0x208cd0c: mov    rbx,rdi
    0x208cd0f: lea    r15,[rbx+0x28]
    0x208cd13: mov    rdi,r15
    0x208cd16: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x208cd1b: test   ebp,ebp
    0x208cd1d: js     208ce0a
    0x208cd23: cmp    eax,ebp
    0x208cd25: jl     208ce0a
    0x208cd2b: mov    rax,QWORD PTR [rip+0x1a8013e]        # 3b0ce70 <GameCore::AI::JointWarEvaluator::Cost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a844e0>
    0x208cd32: mov    QWORD PTR [rsp],rax
    0x208cd36: lea    rdi,[rbx+0x8]
    0x208cd3a: mov    esi,ebp
    0x208cd3c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cd41: mov    rsi,rsp
    0x208cd44: mov    rdi,rax
    0x208cd47: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208cd4c: mov    rax,QWORD PTR [rip+0x1a8e2bd]        # 3b1b010 <GameCore::AI::JointWarEvaluator::Desirability(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a92670>
    0x208cd53: mov    QWORD PTR [rsp],rax
    0x208cd57: mov    rdi,r15
    0x208cd5a: mov    esi,ebp
    0x208cd5c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cd61: mov    rsi,rsp
    0x208cd64: mov    rdi,rax
    0x208cd67: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208cd6c: mov    rax,QWORD PTR [rip+0x1a80e7d]        # 3b0dbf0 <GameCore::AI::JointWarEvaluator::IsReady(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)+0x1a85040>
    0x208cd73: mov    QWORD PTR [rsp],rax
    0x208cd77: lea    rdi,[rbx+0x48]
    0x208cd7b: mov    esi,ebp
    0x208cd7d: call   1e77d50 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cd82: mov    rsi,rsp
    0x208cd85: mov    rdi,rax
    0x208cd88: call   1f4c250 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>& std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::operator=<bool (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool), void>(bool (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool))@plt>
    0x208cd8d: mov    rax,QWORD PTR [rip+0x1a7a90c]        # 3b076a0 <GameCore::AI::JointWarEvaluator::PrepareAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a753b0>
    0x208cd94: mov    QWORD PTR [rsp],rax
    0x208cd98: lea    rdi,[rbx+0x68]
    0x208cd9c: mov    esi,ebp
    0x208cd9e: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cda3: mov    rsi,rsp
    0x208cda6: mov    rdi,rax
    0x208cda9: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208cdae: mov    rax,QWORD PTR [rip+0x1a864eb]        # 3b132a0 <GameCore::AI::JointWarEvaluator::TakeAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a8a6e0>
    0x208cdb5: mov    QWORD PTR [rsp],rax
    0x208cdb9: lea    rdi,[rbx+0x88]
    0x208cdc0: mov    esi,ebp
    0x208cdc2: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cdc7: mov    rsi,rsp
    0x208cdca: mov    rdi,rax
    0x208cdcd: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208cdd2: mov    rax,QWORD PTR [rip+0x1a8cb37]        # 3b19910 <GameCore::AI::JointWarEvaluator::EvaluateDeal(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)+0x1a90d40>
    0x208cdd9: mov    QWORD PTR [rsp],rax
    0x208cddd: lea    rdi,[rbx+0xa8]
    0x208cde4: mov    esi,ebp
    0x208cde6: call   1e7b700 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cdeb: mov    rsi,rsp
    0x208cdee: mov    rdi,rax
    0x208cdf1: call   1f5ecf0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection))@plt>
    0x208cdf6: add    rbx,0xc8
    0x208cdfd: mov    rdi,rbx
    0x208ce00: mov    esi,ebp
    0x208ce02: call   1f41900 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int)@plt>
    0x208ce07: mov    BYTE PTR [rax],r14b
    0x208ce0a: add    rsp,0x8
    0x208ce0e: pop    rbx
    0x208ce0f: pop    r14
    0x208ce11: pop    r15
    0x208ce13: pop    rbp
    0x208ce14: ret
    */
    throw "TODO: reconstruct 0x208cd00";
}
// XP2 pending 0x208ce20
void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::ThirdPartyWarEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals) {
    /* XP2 assembly
    0x208ce20: push   rbp
    0x208ce21: push   r15
    0x208ce23: push   r14
    0x208ce25: push   rbx
    0x208ce26: push   rax
    0x208ce27: mov    r14d,edx
    0x208ce2a: mov    ebp,esi
    0x208ce2c: mov    rbx,rdi
    0x208ce2f: lea    r15,[rbx+0x28]
    0x208ce33: mov    rdi,r15
    0x208ce36: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x208ce3b: test   ebp,ebp
    0x208ce3d: js     208cf2a
    0x208ce43: cmp    eax,ebp
    0x208ce45: jl     208cf2a
    0x208ce4b: mov    rax,QWORD PTR [rip+0x1a7a766]        # 3b075b8 <GameCore::AI::ThirdPartyWarEvaluator::Cost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a7e318>
    0x208ce52: mov    QWORD PTR [rsp],rax
    0x208ce56: lea    rdi,[rbx+0x8]
    0x208ce5a: mov    esi,ebp
    0x208ce5c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208ce61: mov    rsi,rsp
    0x208ce64: mov    rdi,rax
    0x208ce67: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208ce6c: mov    rax,QWORD PTR [rip+0x1a78d55]        # 3b05bc8 <GameCore::AI::ThirdPartyWarEvaluator::Desirability(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a7c918>
    0x208ce73: mov    QWORD PTR [rsp],rax
    0x208ce77: mov    rdi,r15
    0x208ce7a: mov    esi,ebp
    0x208ce7c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208ce81: mov    rsi,rsp
    0x208ce84: mov    rdi,rax
    0x208ce87: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208ce8c: mov    rax,QWORD PTR [rip+0x1a8bfd5]        # 3b18e68 <GameCore::AI::ThirdPartyWarEvaluator::IsReady(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)+0x1a8fa88>
    0x208ce93: mov    QWORD PTR [rsp],rax
    0x208ce97: lea    rdi,[rbx+0x48]
    0x208ce9b: mov    esi,ebp
    0x208ce9d: call   1e77d50 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cea2: mov    rsi,rsp
    0x208cea5: mov    rdi,rax
    0x208cea8: call   1f4c250 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>& std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::operator=<bool (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool), void>(bool (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool))@plt>
    0x208cead: mov    rax,QWORD PTR [rip+0x1a8cc94]        # 3b19b48 <GameCore::AI::ThirdPartyWarEvaluator::PrepareAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a87848>
    0x208ceb4: mov    QWORD PTR [rsp],rax
    0x208ceb8: lea    rdi,[rbx+0x68]
    0x208cebc: mov    esi,ebp
    0x208cebe: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cec3: mov    rsi,rsp
    0x208cec6: mov    rdi,rax
    0x208cec9: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208cece: mov    rax,QWORD PTR [rip+0x1a81a7b]        # 3b0e950 <GameCore::AI::ThirdPartyWarEvaluator::TakeAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a85560>
    0x208ced5: mov    QWORD PTR [rsp],rax
    0x208ced9: lea    rdi,[rbx+0x88]
    0x208cee0: mov    esi,ebp
    0x208cee2: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cee7: mov    rsi,rsp
    0x208ceea: mov    rdi,rax
    0x208ceed: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208cef2: mov    rax,QWORD PTR [rip+0x1a8335f]        # 3b10258 <GameCore::AI::ThirdPartyWarEvaluator::EvaluateDeal(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)+0x1a86e58>
    0x208cef9: mov    QWORD PTR [rsp],rax
    0x208cefd: lea    rdi,[rbx+0xa8]
    0x208cf04: mov    esi,ebp
    0x208cf06: call   1e7b700 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cf0b: mov    rsi,rsp
    0x208cf0e: mov    rdi,rax
    0x208cf11: call   1f5ecf0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection))@plt>
    0x208cf16: add    rbx,0xc8
    0x208cf1d: mov    rdi,rbx
    0x208cf20: mov    esi,ebp
    0x208cf22: call   1f41900 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cf27: mov    BYTE PTR [rax],r14b
    0x208cf2a: add    rsp,0x8
    0x208cf2e: pop    rbx
    0x208cf2f: pop    r14
    0x208cf31: pop    r15
    0x208cf33: pop    rbp
    0x208cf34: ret
    */
    throw "TODO: reconstruct 0x208ce20";
}
// XP2 pending 0x208cf40
void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::ResearchAgreementEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals) {
    /* XP2 assembly
    0x208cf40: push   rbp
    0x208cf41: push   r15
    0x208cf43: push   r14
    0x208cf45: push   rbx
    0x208cf46: push   rax
    0x208cf47: mov    r14d,edx
    0x208cf4a: mov    ebp,esi
    0x208cf4c: mov    rbx,rdi
    0x208cf4f: lea    r15,[rbx+0x28]
    0x208cf53: mov    rdi,r15
    0x208cf56: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x208cf5b: test   ebp,ebp
    0x208cf5d: js     208d04a
    0x208cf63: cmp    eax,ebp
    0x208cf65: jl     208d04a
    0x208cf6b: mov    rax,QWORD PTR [rip+0x1a8f45e]        # 3b1c3d0 <GameCore::AI::ResearchAgreementEvaluator::Cost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a91e40>
    0x208cf72: mov    QWORD PTR [rsp],rax
    0x208cf76: lea    rdi,[rbx+0x8]
    0x208cf7a: mov    esi,ebp
    0x208cf7c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cf81: mov    rsi,rsp
    0x208cf84: mov    rdi,rax
    0x208cf87: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208cf8c: mov    rax,QWORD PTR [rip+0x1a87e3d]        # 3b14dd0 <GameCore::AI::ResearchAgreementEvaluator::Desirability(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a8a7a0>
    0x208cf93: mov    QWORD PTR [rsp],rax
    0x208cf97: mov    rdi,r15
    0x208cf9a: mov    esi,ebp
    0x208cf9c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cfa1: mov    rsi,rsp
    0x208cfa4: mov    rdi,rax
    0x208cfa7: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208cfac: mov    rax,QWORD PTR [rip+0x1a89115]        # 3b160c8 <GameCore::AI::ResearchAgreementEvaluator::IsReady(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)+0x1a8b9f8>
    0x208cfb3: mov    QWORD PTR [rsp],rax
    0x208cfb7: lea    rdi,[rbx+0x48]
    0x208cfbb: mov    esi,ebp
    0x208cfbd: call   1e77d50 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cfc2: mov    rsi,rsp
    0x208cfc5: mov    rdi,rax
    0x208cfc8: call   1f4c250 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>& std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::operator=<bool (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool), void>(bool (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool))@plt>
    0x208cfcd: mov    rax,QWORD PTR [rip+0x1a7b54c]        # 3b08520 <GameCore::AI::ResearchAgreementEvaluator::PrepareAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a76210>
    0x208cfd4: mov    QWORD PTR [rsp],rax
    0x208cfd8: lea    rdi,[rbx+0x68]
    0x208cfdc: mov    esi,ebp
    0x208cfde: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cfe3: mov    rsi,rsp
    0x208cfe6: mov    rdi,rax
    0x208cfe9: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208cfee: mov    rax,QWORD PTR [rip+0x1a82d73]        # 3b0fd68 <GameCore::AI::ResearchAgreementEvaluator::TakeAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a85688>
    0x208cff5: mov    QWORD PTR [rsp],rax
    0x208cff9: lea    rdi,[rbx+0x88]
    0x208d000: mov    esi,ebp
    0x208d002: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d007: mov    rsi,rsp
    0x208d00a: mov    rdi,rax
    0x208d00d: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208d012: mov    rax,QWORD PTR [rip+0x1a9315f]        # 3b20178 <GameCore::AI::ResearchAgreementEvaluator::EvaluateDeal(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)+0x1a95a88>
    0x208d019: mov    QWORD PTR [rsp],rax
    0x208d01d: lea    rdi,[rbx+0xa8]
    0x208d024: mov    esi,ebp
    0x208d026: call   1e7b700 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d02b: mov    rsi,rsp
    0x208d02e: mov    rdi,rax
    0x208d031: call   1f5ecf0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection))@plt>
    0x208d036: add    rbx,0xc8
    0x208d03d: mov    rdi,rbx
    0x208d040: mov    esi,ebp
    0x208d042: call   1f41900 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d047: mov    BYTE PTR [rax],r14b
    0x208d04a: add    rsp,0x8
    0x208d04e: pop    rbx
    0x208d04f: pop    r14
    0x208d051: pop    r15
    0x208d053: pop    rbp
    0x208d054: ret
    */
    throw "TODO: reconstruct 0x208cf40";
}
// XP2 pending 0x208d060
void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::RequestAssistanceEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals) {
    /* XP2 assembly
    0x208d060: push   rbp
    0x208d061: push   r15
    0x208d063: push   r14
    0x208d065: push   rbx
    0x208d066: push   rax
    0x208d067: mov    r14d,edx
    0x208d06a: mov    ebp,esi
    0x208d06c: mov    rbx,rdi
    0x208d06f: lea    r15,[rbx+0x28]
    0x208d073: mov    rdi,r15
    0x208d076: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x208d07b: test   ebp,ebp
    0x208d07d: js     208d16a
    0x208d083: cmp    eax,ebp
    0x208d085: jl     208d16a
    0x208d08b: mov    rax,QWORD PTR [rip+0x1a807e6]        # 3b0d878 <GameCore::AI::RequestAssistanceEvaluator::Cost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a826a8>
    0x208d092: mov    QWORD PTR [rsp],rax
    0x208d096: lea    rdi,[rbx+0x8]
    0x208d09a: mov    esi,ebp
    0x208d09c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d0a1: mov    rsi,rsp
    0x208d0a4: mov    rdi,rax
    0x208d0a7: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208d0ac: mov    rax,QWORD PTR [rip+0x1a83be5]        # 3b10c98 <GameCore::AI::RequestAssistanceEvaluator::Desirability(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a859b8>
    0x208d0b3: mov    QWORD PTR [rsp],rax
    0x208d0b7: mov    rdi,r15
    0x208d0ba: mov    esi,ebp
    0x208d0bc: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d0c1: mov    rsi,rsp
    0x208d0c4: mov    rdi,rax
    0x208d0c7: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208d0cc: mov    rax,QWORD PTR [rip+0x1a816d5]        # 3b0e7a8 <GameCore::AI::RequestAssistanceEvaluator::IsReady(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)+0x1a833d8>
    0x208d0d3: mov    QWORD PTR [rsp],rax
    0x208d0d7: lea    rdi,[rbx+0x48]
    0x208d0db: mov    esi,ebp
    0x208d0dd: call   1e77d50 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d0e2: mov    rsi,rsp
    0x208d0e5: mov    rdi,rax
    0x208d0e8: call   1f4c250 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>& std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::operator=<bool (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool), void>(bool (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool))@plt>
    0x208d0ed: mov    rax,QWORD PTR [rip+0x1a88394]        # 3b15488 <GameCore::AI::RequestAssistanceEvaluator::PrepareAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a83168>
    0x208d0f4: mov    QWORD PTR [rsp],rax
    0x208d0f8: lea    rdi,[rbx+0x68]
    0x208d0fc: mov    esi,ebp
    0x208d0fe: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d103: mov    rsi,rsp
    0x208d106: mov    rdi,rax
    0x208d109: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208d10e: mov    rax,QWORD PTR [rip+0x1a917cb]        # 3b1e8e0 <GameCore::AI::RequestAssistanceEvaluator::TakeAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a934c0>
    0x208d115: mov    QWORD PTR [rsp],rax
    0x208d119: lea    rdi,[rbx+0x88]
    0x208d120: mov    esi,ebp
    0x208d122: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d127: mov    rsi,rsp
    0x208d12a: mov    rdi,rax
    0x208d12d: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208d132: mov    rax,QWORD PTR [rip+0x1a9096f]        # 3b1daa8 <GameCore::AI::RequestAssistanceEvaluator::EvaluateDeal(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)+0x1a8b778>
    0x208d139: mov    QWORD PTR [rsp],rax
    0x208d13d: lea    rdi,[rbx+0xa8]
    0x208d144: mov    esi,ebp
    0x208d146: call   1e7b700 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d14b: mov    rsi,rsp
    0x208d14e: mov    rdi,rax
    0x208d151: call   1f5ecf0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection))@plt>
    0x208d156: add    rbx,0xc8
    0x208d15d: mov    rdi,rbx
    0x208d160: mov    esi,ebp
    0x208d162: call   1f41900 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d167: mov    BYTE PTR [rax],r14b
    0x208d16a: add    rsp,0x8
    0x208d16e: pop    rbx
    0x208d16f: pop    r14
    0x208d171: pop    r15
    0x208d173: pop    rbp
    0x208d174: ret
    */
    throw "TODO: reconstruct 0x208d060";
}
// XP2 pending 0x208d180
void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::DefaultDiplomaticActionEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals) {
    /* XP2 assembly
    0x208d180: push   rbp
    0x208d181: push   r15
    0x208d183: push   r14
    0x208d185: push   rbx
    0x208d186: push   rax
    0x208d187: mov    r14d,edx
    0x208d18a: mov    ebp,esi
    0x208d18c: mov    rbx,rdi
    0x208d18f: lea    r15,[rbx+0x28]
    0x208d193: mov    rdi,r15
    0x208d196: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x208d19b: test   ebp,ebp
    0x208d19d: js     208d28a
    0x208d1a3: cmp    eax,ebp
    0x208d1a5: jl     208d28a
    0x208d1ab: mov    rax,QWORD PTR [rip+0x1a8e76e]        # 3b1b920 <GameCore::AI::DefaultDiplomaticActionEvaluator::Cost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a895e0>
    0x208d1b2: mov    QWORD PTR [rsp],rax
    0x208d1b6: lea    rdi,[rbx+0x8]
    0x208d1ba: mov    esi,ebp
    0x208d1bc: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d1c1: mov    rsi,rsp
    0x208d1c4: mov    rdi,rax
    0x208d1c7: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208d1cc: mov    rax,QWORD PTR [rip+0x1a8ea85]        # 3b1bc58 <GameCore::AI::DefaultDiplomaticActionEvaluator::Desirability(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a898f8>
    0x208d1d3: mov    QWORD PTR [rsp],rax
    0x208d1d7: mov    rdi,r15
    0x208d1da: mov    esi,ebp
    0x208d1dc: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d1e1: mov    rsi,rsp
    0x208d1e4: mov    rdi,rax
    0x208d1e7: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208d1ec: mov    rax,QWORD PTR [rip+0x1a8f2fd]        # 3b1c4f0 <GameCore::AI::DefaultDiplomaticActionEvaluator::IsReady(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)+0x1a8a180>
    0x208d1f3: mov    QWORD PTR [rsp],rax
    0x208d1f7: lea    rdi,[rbx+0x48]
    0x208d1fb: mov    esi,ebp
    0x208d1fd: call   1e77d50 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d202: mov    rsi,rsp
    0x208d205: mov    rdi,rax
    0x208d208: call   1f4c250 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>& std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::operator=<bool (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool), void>(bool (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool))@plt>
    0x208d20d: mov    rax,QWORD PTR [rip+0x1a874e4]        # 3b146f8 <GameCore::AI::DefaultDiplomaticActionEvaluator::PrepareAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a82378>
    0x208d214: mov    QWORD PTR [rsp],rax
    0x208d218: lea    rdi,[rbx+0x68]
    0x208d21c: mov    esi,ebp
    0x208d21e: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d223: mov    rsi,rsp
    0x208d226: mov    rdi,rax
    0x208d229: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208d22e: mov    rax,QWORD PTR [rip+0x1a91c1b]        # 3b1ee50 <GameCore::AI::DefaultDiplomaticActionEvaluator::TakeAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a8cac0>
    0x208d235: mov    QWORD PTR [rsp],rax
    0x208d239: lea    rdi,[rbx+0x88]
    0x208d240: mov    esi,ebp
    0x208d242: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d247: mov    rsi,rsp
    0x208d24a: mov    rdi,rax
    0x208d24d: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208d252: mov    rax,QWORD PTR [rip+0x1a8016f]        # 3b0d3c8 <GameCore::AI::DefaultDiplomaticActionEvaluator::EvaluateDeal(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)+0x1a7b028>
    0x208d259: mov    QWORD PTR [rsp],rax
    0x208d25d: lea    rdi,[rbx+0xa8]
    0x208d264: mov    esi,ebp
    0x208d266: call   1e7b700 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d26b: mov    rsi,rsp
    0x208d26e: mov    rdi,rax
    0x208d271: call   1f5ecf0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection))@plt>
    0x208d276: add    rbx,0xc8
    0x208d27d: mov    rdi,rbx
    0x208d280: mov    esi,ebp
    0x208d282: call   1f41900 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d287: mov    BYTE PTR [rax],r14b
    0x208d28a: add    rsp,0x8
    0x208d28e: pop    rbx
    0x208d28f: pop    r14
    0x208d291: pop    r15
    0x208d293: pop    rbp
    0x208d294: ret
    */
    throw "TODO: reconstruct 0x208d180";
}
// XP2 pending 0x208d4e0
void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::ProposePeaceEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals) {
    /* XP2 assembly
    0x208d4e0: push   rbp
    0x208d4e1: push   r15
    0x208d4e3: push   r14
    0x208d4e5: push   rbx
    0x208d4e6: push   rax
    0x208d4e7: mov    r14d,edx
    0x208d4ea: mov    ebp,esi
    0x208d4ec: mov    rbx,rdi
    0x208d4ef: lea    r15,[rbx+0x28]
    0x208d4f3: mov    rdi,r15
    0x208d4f6: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x208d4fb: test   ebp,ebp
    0x208d4fd: js     208d5ea
    0x208d503: cmp    eax,ebp
    0x208d505: jl     208d5ea
    0x208d50b: mov    rax,QWORD PTR [rip+0x1a90b9e]        # 3b1e0b0 <GameCore::AI::ProposePeaceEvaluator::Cost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a96900>
    0x208d512: mov    QWORD PTR [rsp],rax
    0x208d516: lea    rdi,[rbx+0x8]
    0x208d51a: mov    esi,ebp
    0x208d51c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d521: mov    rsi,rsp
    0x208d524: mov    rdi,rax
    0x208d527: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208d52c: mov    rax,QWORD PTR [rip+0x1a846c5]        # 3b11bf8 <GameCore::AI::ProposePeaceEvaluator::Desirability(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a8a3f8>
    0x208d533: mov    QWORD PTR [rsp],rax
    0x208d537: mov    rdi,r15
    0x208d53a: mov    esi,ebp
    0x208d53c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d541: mov    rsi,rsp
    0x208d544: mov    rdi,rax
    0x208d547: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208d54c: mov    rax,QWORD PTR [rip+0x1a863a5]        # 3b138f8 <GameCore::AI::ProposePeaceEvaluator::IsReady(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)+0x1a8c0e8>
    0x208d553: mov    QWORD PTR [rsp],rax
    0x208d557: lea    rdi,[rbx+0x48]
    0x208d55b: mov    esi,ebp
    0x208d55d: call   1e77d50 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d562: mov    rsi,rsp
    0x208d565: mov    rdi,rax
    0x208d568: call   1f4c250 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>& std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::operator=<bool (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool), void>(bool (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool))@plt>
    0x208d56d: mov    rax,QWORD PTR [rip+0x1a7f06c]        # 3b0c5e0 <GameCore::AI::ProposePeaceEvaluator::PrepareAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a79710>
    0x208d574: mov    QWORD PTR [rsp],rax
    0x208d578: lea    rdi,[rbx+0x68]
    0x208d57c: mov    esi,ebp
    0x208d57e: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d583: mov    rsi,rsp
    0x208d586: mov    rdi,rax
    0x208d589: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208d58e: mov    rax,QWORD PTR [rip+0x1a8779b]        # 3b14d30 <GameCore::AI::ProposePeaceEvaluator::TakeAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a8d360>
    0x208d595: mov    QWORD PTR [rsp],rax
    0x208d599: lea    rdi,[rbx+0x88]
    0x208d5a0: mov    esi,ebp
    0x208d5a2: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d5a7: mov    rsi,rsp
    0x208d5aa: mov    rdi,rax
    0x208d5ad: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208d5b2: mov    rax,QWORD PTR [rip+0x1a7b057]        # 3b08610 <GameCore::AI::ProposePeaceEvaluator::EvaluateDeal(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)+0x1a75730>
    0x208d5b9: mov    QWORD PTR [rsp],rax
    0x208d5bd: lea    rdi,[rbx+0xa8]
    0x208d5c4: mov    esi,ebp
    0x208d5c6: call   1e7b700 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d5cb: mov    rsi,rsp
    0x208d5ce: mov    rdi,rax
    0x208d5d1: call   1f5ecf0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection))@plt>
    0x208d5d6: add    rbx,0xc8
    0x208d5dd: mov    rdi,rbx
    0x208d5e0: mov    esi,ebp
    0x208d5e2: call   1f41900 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d5e7: mov    BYTE PTR [rax],r14b
    0x208d5ea: add    rsp,0x8
    0x208d5ee: pop    rbx
    0x208d5ef: pop    r14
    0x208d5f1: pop    r15
    0x208d5f3: pop    rbp
    0x208d5f4: ret
    */
    throw "TODO: reconstruct 0x208d4e0";
}
// XP2 pending 0x208d600
void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::DiplomaticDelegationEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals) {
    /* XP2 assembly
    0x208d600: push   rbp
    0x208d601: push   r15
    0x208d603: push   r14
    0x208d605: push   rbx
    0x208d606: push   rax
    0x208d607: mov    r14d,edx
    0x208d60a: mov    ebp,esi
    0x208d60c: mov    rbx,rdi
    0x208d60f: lea    r15,[rbx+0x28]
    0x208d613: mov    rdi,r15
    0x208d616: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x208d61b: test   ebp,ebp
    0x208d61d: js     208d70a
    0x208d623: cmp    eax,ebp
    0x208d625: jl     208d70a
    0x208d62b: mov    rax,QWORD PTR [rip+0x1a87d16]        # 3b15348 <GameCore::AI::DiplomaticDelegationEvaluator::Cost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a8d178>
    0x208d632: mov    QWORD PTR [rsp],rax
    0x208d636: lea    rdi,[rbx+0x8]
    0x208d63a: mov    esi,ebp
    0x208d63c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d641: mov    rsi,rsp
    0x208d644: mov    rdi,rax
    0x208d647: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208d64c: mov    rax,QWORD PTR [rip+0x1a7d2d5]        # 3b0a928 <GameCore::AI::DiplomaticDelegationEvaluator::Desirability(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a826f8>
    0x208d653: mov    QWORD PTR [rsp],rax
    0x208d657: mov    rdi,r15
    0x208d65a: mov    esi,ebp
    0x208d65c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d661: mov    rsi,rsp
    0x208d664: mov    rdi,rax
    0x208d667: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208d66c: mov    rax,QWORD PTR [rip+0x1a8ba35]        # 3b190a8 <GameCore::AI::DiplomaticDelegationEvaluator::IsReady(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)+0x1a90d18>
    0x208d673: mov    QWORD PTR [rsp],rax
    0x208d677: lea    rdi,[rbx+0x48]
    0x208d67b: mov    esi,ebp
    0x208d67d: call   1e77d50 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d682: mov    rsi,rsp
    0x208d685: mov    rdi,rax
    0x208d688: call   1f4c250 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>& std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::operator=<bool (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool), void>(bool (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool))@plt>
    0x208d68d: mov    rax,QWORD PTR [rip+0x1a7fb54]        # 3b0d1e8 <GameCore::AI::DiplomaticDelegationEvaluator::PrepareAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a7a2f8>
    0x208d694: mov    QWORD PTR [rsp],rax
    0x208d698: lea    rdi,[rbx+0x68]
    0x208d69c: mov    esi,ebp
    0x208d69e: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d6a3: mov    rsi,rsp
    0x208d6a6: mov    rdi,rax
    0x208d6a9: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208d6ae: mov    rax,QWORD PTR [rip+0x1a93a93]        # 3b21148 <GameCore::AI::DiplomaticDelegationEvaluator::TakeAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a98c68>
    0x208d6b5: mov    QWORD PTR [rsp],rax
    0x208d6b9: lea    rdi,[rbx+0x88]
    0x208d6c0: mov    esi,ebp
    0x208d6c2: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d6c7: mov    rsi,rsp
    0x208d6ca: mov    rdi,rax
    0x208d6cd: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208d6d2: mov    rax,QWORD PTR [rip+0x1a90ed7]        # 3b1e5b0 <GameCore::AI::DiplomaticDelegationEvaluator::EvaluateDeal(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)+0x1a8b6b0>
    0x208d6d9: mov    QWORD PTR [rsp],rax
    0x208d6dd: lea    rdi,[rbx+0xa8]
    0x208d6e4: mov    esi,ebp
    0x208d6e6: call   1e7b700 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d6eb: mov    rsi,rsp
    0x208d6ee: mov    rdi,rax
    0x208d6f1: call   1f5ecf0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection))@plt>
    0x208d6f6: add    rbx,0xc8
    0x208d6fd: mov    rdi,rbx
    0x208d700: mov    esi,ebp
    0x208d702: call   1f41900 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d707: mov    BYTE PTR [rax],r14b
    0x208d70a: add    rsp,0x8
    0x208d70e: pop    rbx
    0x208d70f: pop    r14
    0x208d711: pop    r15
    0x208d713: pop    rbp
    0x208d714: ret
    */
    throw "TODO: reconstruct 0x208d600";
}
// XP2 pending 0x208d720
void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::MakeAllianceEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals) {
    /* XP2 assembly
    0x208d720: push   rbp
    0x208d721: push   r15
    0x208d723: push   r14
    0x208d725: push   rbx
    0x208d726: push   rax
    0x208d727: mov    r14d,edx
    0x208d72a: mov    ebp,esi
    0x208d72c: mov    rbx,rdi
    0x208d72f: lea    r15,[rbx+0x28]
    0x208d733: mov    rdi,r15
    0x208d736: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x208d73b: test   ebp,ebp
    0x208d73d: js     208d82a
    0x208d743: cmp    eax,ebp
    0x208d745: jl     208d82a
    0x208d74b: mov    rax,QWORD PTR [rip+0x1a948a6]        # 3b21ff8 <GameCore::AI::MakeAllianceEvaluator::Cost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a988d8>
    0x208d752: mov    QWORD PTR [rsp],rax
    0x208d756: lea    rdi,[rbx+0x8]
    0x208d75a: mov    esi,ebp
    0x208d75c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d761: mov    rsi,rsp
    0x208d764: mov    rdi,rax
    0x208d767: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208d76c: mov    rax,QWORD PTR [rip+0x1a85a05]        # 3b13178 <GameCore::AI::MakeAllianceEvaluator::Desirability(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a89948>
    0x208d773: mov    QWORD PTR [rsp],rax
    0x208d777: mov    rdi,r15
    0x208d77a: mov    esi,ebp
    0x208d77c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d781: mov    rsi,rsp
    0x208d784: mov    rdi,rax
    0x208d787: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208d78c: mov    rax,QWORD PTR [rip+0x1a8f4d5]        # 3b1cc68 <GameCore::AI::MakeAllianceEvaluator::IsReady(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)+0x1a93328>
    0x208d793: mov    QWORD PTR [rsp],rax
    0x208d797: lea    rdi,[rbx+0x48]
    0x208d79b: mov    esi,ebp
    0x208d79d: call   1e77d50 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d7a2: mov    rsi,rsp
    0x208d7a5: mov    rdi,rax
    0x208d7a8: call   1f4c250 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>& std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::operator=<bool (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool), void>(bool (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool))@plt>
    0x208d7ad: mov    rax,QWORD PTR [rip+0x1a7eff4]        # 3b0c7a8 <GameCore::AI::MakeAllianceEvaluator::PrepareAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a79898>
    0x208d7b4: mov    QWORD PTR [rsp],rax
    0x208d7b8: lea    rdi,[rbx+0x68]
    0x208d7bc: mov    esi,ebp
    0x208d7be: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d7c3: mov    rsi,rsp
    0x208d7c6: mov    rdi,rax
    0x208d7c9: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208d7ce: mov    rax,QWORD PTR [rip+0x1a8e65b]        # 3b1be30 <GameCore::AI::MakeAllianceEvaluator::TakeAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a924e0>
    0x208d7d5: mov    QWORD PTR [rsp],rax
    0x208d7d9: lea    rdi,[rbx+0x88]
    0x208d7e0: mov    esi,ebp
    0x208d7e2: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d7e7: mov    rsi,rsp
    0x208d7ea: mov    rdi,rax
    0x208d7ed: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208d7f2: mov    rax,QWORD PTR [rip+0x1a85d9f]        # 3b13598 <GameCore::AI::MakeAllianceEvaluator::EvaluateDeal(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)+0x1a80678>
    0x208d7f9: mov    QWORD PTR [rsp],rax
    0x208d7fd: lea    rdi,[rbx+0xa8]
    0x208d804: mov    esi,ebp
    0x208d806: call   1e7b700 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d80b: mov    rsi,rsp
    0x208d80e: mov    rdi,rax
    0x208d811: call   1f5ecf0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection))@plt>
    0x208d816: add    rbx,0xc8
    0x208d81d: mov    rdi,rbx
    0x208d820: mov    esi,ebp
    0x208d822: call   1f41900 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d827: mov    BYTE PTR [rax],r14b
    0x208d82a: add    rsp,0x8
    0x208d82e: pop    rbx
    0x208d82f: pop    r14
    0x208d831: pop    r15
    0x208d833: pop    rbp
    0x208d834: ret
    */
    throw "TODO: reconstruct 0x208d720";
}
// XP2 pending 0x208d840
void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::DeclareFriendEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals) {
    /* XP2 assembly
    0x208d840: push   rbp
    0x208d841: push   r15
    0x208d843: push   r14
    0x208d845: push   rbx
    0x208d846: push   rax
    0x208d847: mov    r14d,edx
    0x208d84a: mov    ebp,esi
    0x208d84c: mov    rbx,rdi
    0x208d84f: lea    r15,[rbx+0x28]
    0x208d853: mov    rdi,r15
    0x208d856: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x208d85b: test   ebp,ebp
    0x208d85d: js     208d94a
    0x208d863: cmp    eax,ebp
    0x208d865: jl     208d94a
    0x208d86b: mov    rax,QWORD PTR [rip+0x1a7adee]        # 3b08660 <GameCore::AI::DeclareFriendEvaluator::Cost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a82210>
    0x208d872: mov    QWORD PTR [rsp],rax
    0x208d876: lea    rdi,[rbx+0x8]
    0x208d87a: mov    esi,ebp
    0x208d87c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d881: mov    rsi,rsp
    0x208d884: mov    rdi,rax
    0x208d887: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208d88c: mov    rax,QWORD PTR [rip+0x1a80fa5]        # 3b0e838 <GameCore::AI::DeclareFriendEvaluator::Desirability(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a881f8>
    0x208d893: mov    QWORD PTR [rsp],rax
    0x208d897: mov    rdi,r15
    0x208d89a: mov    esi,ebp
    0x208d89c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d8a1: mov    rsi,rsp
    0x208d8a4: mov    rdi,rax
    0x208d8a7: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208d8ac: mov    rax,QWORD PTR [rip+0x1a7f585]        # 3b0ce38 <GameCore::AI::DeclareFriendEvaluator::IsReady(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)+0x1a86668>
    0x208d8b3: mov    QWORD PTR [rsp],rax
    0x208d8b7: lea    rdi,[rbx+0x48]
    0x208d8bb: mov    esi,ebp
    0x208d8bd: call   1e77d50 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d8c2: mov    rsi,rsp
    0x208d8c5: mov    rdi,rax
    0x208d8c8: call   1f4c250 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>& std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::operator=<bool (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool), void>(bool (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool))@plt>
    0x208d8cd: mov    rax,QWORD PTR [rip+0x1a89b84]        # 3b17458 <GameCore::AI::DeclareFriendEvaluator::PrepareAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a84528>
    0x208d8d4: mov    QWORD PTR [rsp],rax
    0x208d8d8: lea    rdi,[rbx+0x68]
    0x208d8dc: mov    esi,ebp
    0x208d8de: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d8e3: mov    rsi,rsp
    0x208d8e6: mov    rdi,rax
    0x208d8e9: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208d8ee: mov    rax,QWORD PTR [rip+0x1a8322b]        # 3b10b20 <GameCore::AI::DeclareFriendEvaluator::TakeAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a8a290>
    0x208d8f5: mov    QWORD PTR [rsp],rax
    0x208d8f9: lea    rdi,[rbx+0x88]
    0x208d900: mov    esi,ebp
    0x208d902: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d907: mov    rsi,rsp
    0x208d90a: mov    rdi,rax
    0x208d90d: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208d912: mov    rax,QWORD PTR [rip+0x1a8405f]        # 3b11978 <GameCore::AI::DeclareFriendEvaluator::EvaluateDeal(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)+0x1a7ea38>
    0x208d919: mov    QWORD PTR [rsp],rax
    0x208d91d: lea    rdi,[rbx+0xa8]
    0x208d924: mov    esi,ebp
    0x208d926: call   1e7b700 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d92b: mov    rsi,rsp
    0x208d92e: mov    rdi,rax
    0x208d931: call   1f5ecf0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection))@plt>
    0x208d936: add    rbx,0xc8
    0x208d93d: mov    rdi,rbx
    0x208d940: mov    esi,ebp
    0x208d942: call   1f41900 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d947: mov    BYTE PTR [rax],r14b
    0x208d94a: add    rsp,0x8
    0x208d94e: pop    rbx
    0x208d94f: pop    r14
    0x208d951: pop    r15
    0x208d953: pop    rbp
    0x208d954: ret
    */
    throw "TODO: reconstruct 0x208d840";
}
// XP2 pending 0x208d960
void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::ProposeDealEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals) {
    /* XP2 assembly
    0x208d960: push   rbp
    0x208d961: push   r15
    0x208d963: push   r14
    0x208d965: push   rbx
    0x208d966: push   rax
    0x208d967: mov    r14d,edx
    0x208d96a: mov    ebp,esi
    0x208d96c: mov    rbx,rdi
    0x208d96f: lea    r15,[rbx+0x28]
    0x208d973: mov    rdi,r15
    0x208d976: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x208d97b: test   ebp,ebp
    0x208d97d: js     208da6a
    0x208d983: cmp    eax,ebp
    0x208d985: jl     208da6a
    0x208d98b: mov    rax,QWORD PTR [rip+0x1a8d0d6]        # 3b1aa68 <GameCore::AI::ProposeDealEvaluator::Cost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a87b18>
    0x208d992: mov    QWORD PTR [rsp],rax
    0x208d996: lea    rdi,[rbx+0x8]
    0x208d99a: mov    esi,ebp
    0x208d99c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d9a1: mov    rsi,rsp
    0x208d9a4: mov    rdi,rax
    0x208d9a7: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208d9ac: mov    rax,QWORD PTR [rip+0x1a85f4d]        # 3b13900 <GameCore::AI::ProposeDealEvaluator::Desirability(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a89050>
    0x208d9b3: mov    QWORD PTR [rsp],rax
    0x208d9b7: mov    rdi,r15
    0x208d9ba: mov    esi,ebp
    0x208d9bc: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d9c1: mov    rsi,rsp
    0x208d9c4: mov    rdi,rax
    0x208d9c7: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208d9cc: mov    rax,QWORD PTR [rip+0x1a87915]        # 3b152e8 <GameCore::AI::ProposeDealEvaluator::IsReady(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)+0x1a8a778>
    0x208d9d3: mov    QWORD PTR [rsp],rax
    0x208d9d7: lea    rdi,[rbx+0x48]
    0x208d9db: mov    esi,ebp
    0x208d9dd: call   1e77d50 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d9e2: mov    rsi,rsp
    0x208d9e5: mov    rdi,rax
    0x208d9e8: call   1f4c250 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>& std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::operator=<bool (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool), void>(bool (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool))@plt>
    0x208d9ed: mov    rax,QWORD PTR [rip+0x1a8b3ec]        # 3b18de0 <GameCore::AI::ProposeDealEvaluator::PrepareAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a85e80>
    0x208d9f4: mov    QWORD PTR [rsp],rax
    0x208d9f8: lea    rdi,[rbx+0x68]
    0x208d9fc: mov    esi,ebp
    0x208d9fe: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208da03: mov    rsi,rsp
    0x208da06: mov    rdi,rax
    0x208da09: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208da0e: mov    rax,QWORD PTR [rip+0x1a8298b]        # 3b103a0 <GameCore::AI::ProposeDealEvaluator::TakeAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a85630>
    0x208da15: mov    QWORD PTR [rsp],rax
    0x208da19: lea    rdi,[rbx+0x88]
    0x208da20: mov    esi,ebp
    0x208da22: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208da27: mov    rsi,rsp
    0x208da2a: mov    rdi,rax
    0x208da2d: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208da32: mov    rax,QWORD PTR [rip+0x1a8e5c7]        # 3b1c000 <GameCore::AI::ProposeDealEvaluator::EvaluateDeal(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)+0x1a89090>
    0x208da39: mov    QWORD PTR [rsp],rax
    0x208da3d: lea    rdi,[rbx+0xa8]
    0x208da44: mov    esi,ebp
    0x208da46: call   1e7b700 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208da4b: mov    rsi,rsp
    0x208da4e: mov    rdi,rax
    0x208da51: call   1f5ecf0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection))@plt>
    0x208da56: add    rbx,0xc8
    0x208da5d: mov    rdi,rbx
    0x208da60: mov    esi,ebp
    0x208da62: call   1f41900 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int)@plt>
    0x208da67: mov    BYTE PTR [rax],r14b
    0x208da6a: add    rsp,0x8
    0x208da6e: pop    rbx
    0x208da6f: pop    r14
    0x208da71: pop    r15
    0x208da73: pop    rbp
    0x208da74: ret
    */
    throw "TODO: reconstruct 0x208d960";
}
// XP2 pending 0x208dbb0
void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::KeepPromiseDontSpyEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals) {
    /* XP2 assembly
    0x208dbb0: push   rbp
    0x208dbb1: push   r15
    0x208dbb3: push   r14
    0x208dbb5: push   rbx
    0x208dbb6: push   rax
    0x208dbb7: mov    r14d,edx
    0x208dbba: mov    ebp,esi
    0x208dbbc: mov    rbx,rdi
    0x208dbbf: lea    r15,[rbx+0x28]
    0x208dbc3: mov    rdi,r15
    0x208dbc6: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x208dbcb: test   ebp,ebp
    0x208dbcd: js     208dcba
    0x208dbd3: cmp    eax,ebp
    0x208dbd5: jl     208dcba
    0x208dbdb: mov    rax,QWORD PTR [rip+0x1a8636e]        # 3b13f50 <GameCore::AI::KeepPromiseDontSpyEvaluator::Cost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a88060>
    0x208dbe2: mov    QWORD PTR [rsp],rax
    0x208dbe6: lea    rdi,[rbx+0x8]
    0x208dbea: mov    esi,ebp
    0x208dbec: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208dbf1: mov    rsi,rsp
    0x208dbf4: mov    rdi,rax
    0x208dbf7: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208dbfc: mov    rax,QWORD PTR [rip+0x1a84845]        # 3b12448 <GameCore::AI::KeepPromiseDontSpyEvaluator::Desirability(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a7ef48>
    0x208dc03: mov    QWORD PTR [rsp],rax
    0x208dc07: mov    rdi,r15
    0x208dc0a: mov    esi,ebp
    0x208dc0c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208dc11: mov    rsi,rsp
    0x208dc14: mov    rdi,rax
    0x208dc17: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208dc1c: mov    rax,QWORD PTR [rip+0x1a88335]        # 3b15f58 <GameCore::AI::KeepPromiseDontSpyEvaluator::IsReady(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)+0x1a89fc8>
    0x208dc23: mov    QWORD PTR [rsp],rax
    0x208dc27: lea    rdi,[rbx+0x48]
    0x208dc2b: mov    esi,ebp
    0x208dc2d: call   1e77d50 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208dc32: mov    rsi,rsp
    0x208dc35: mov    rdi,rax
    0x208dc38: call   1f4c250 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>& std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::operator=<bool (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool), void>(bool (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool))@plt>
    0x208dc3d: mov    rax,QWORD PTR [rip+0x1a83efc]        # 3b11b40 <GameCore::AI::KeepPromiseDontSpyEvaluator::PrepareAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a7e630>
    0x208dc44: mov    QWORD PTR [rsp],rax
    0x208dc48: lea    rdi,[rbx+0x68]
    0x208dc4c: mov    esi,ebp
    0x208dc4e: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208dc53: mov    rsi,rsp
    0x208dc56: mov    rdi,rax
    0x208dc59: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208dc5e: mov    rax,QWORD PTR [rip+0x1a8de0b]        # 3b1ba70 <GameCore::AI::KeepPromiseDontSpyEvaluator::TakeAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a8fa90>
    0x208dc65: mov    QWORD PTR [rsp],rax
    0x208dc69: lea    rdi,[rbx+0x88]
    0x208dc70: mov    esi,ebp
    0x208dc72: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208dc77: mov    rsi,rsp
    0x208dc7a: mov    rdi,rax
    0x208dc7d: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208dc82: mov    rax,QWORD PTR [rip+0x1a8d15f]        # 3b1ade8 <GameCore::AI::KeepPromiseDontSpyEvaluator::EvaluateDeal(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)+0x1a878c8>
    0x208dc89: mov    QWORD PTR [rsp],rax
    0x208dc8d: lea    rdi,[rbx+0xa8]
    0x208dc94: mov    esi,ebp
    0x208dc96: call   1e7b700 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208dc9b: mov    rsi,rsp
    0x208dc9e: mov    rdi,rax
    0x208dca1: call   1f5ecf0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection))@plt>
    0x208dca6: add    rbx,0xc8
    0x208dcad: mov    rdi,rbx
    0x208dcb0: mov    esi,ebp
    0x208dcb2: call   1f41900 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int)@plt>
    0x208dcb7: mov    BYTE PTR [rax],r14b
    0x208dcba: add    rsp,0x8
    0x208dcbe: pop    rbx
    0x208dcbf: pop    r14
    0x208dcc1: pop    r15
    0x208dcc3: pop    rbp
    0x208dcc4: ret
    */
    throw "TODO: reconstruct 0x208dbb0";
}
// XP2 pending 0x208dcd0
void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::KeepPromiseDontConvertEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals) {
    /* XP2 assembly
    0x208dcd0: push   rbp
    0x208dcd1: push   r15
    0x208dcd3: push   r14
    0x208dcd5: push   rbx
    0x208dcd6: push   rax
    0x208dcd7: mov    r14d,edx
    0x208dcda: mov    ebp,esi
    0x208dcdc: mov    rbx,rdi
    0x208dcdf: lea    r15,[rbx+0x28]
    0x208dce3: mov    rdi,r15
    0x208dce6: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x208dceb: test   ebp,ebp
    0x208dced: js     208ddda
    0x208dcf3: cmp    eax,ebp
    0x208dcf5: jl     208ddda
    0x208dcfb: mov    rax,QWORD PTR [rip+0x1a7928e]        # 3b06f90 <GameCore::AI::KeepPromiseDontConvertEvaluator::Cost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a7afa0>
    0x208dd02: mov    QWORD PTR [rsp],rax
    0x208dd06: lea    rdi,[rbx+0x8]
    0x208dd0a: mov    esi,ebp
    0x208dd0c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208dd11: mov    rsi,rsp
    0x208dd14: mov    rdi,rax
    0x208dd17: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208dd1c: mov    rax,QWORD PTR [rip+0x1a936f5]        # 3b21418 <GameCore::AI::KeepPromiseDontConvertEvaluator::Desirability(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a8dee8>
    0x208dd23: mov    QWORD PTR [rsp],rax
    0x208dd27: mov    rdi,r15
    0x208dd2a: mov    esi,ebp
    0x208dd2c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208dd31: mov    rsi,rsp
    0x208dd34: mov    rdi,rax
    0x208dd37: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208dd3c: mov    rax,QWORD PTR [rip+0x1a81c55]        # 3b0f998 <GameCore::AI::KeepPromiseDontConvertEvaluator::IsReady(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)+0x1a83908>
    0x208dd43: mov    QWORD PTR [rsp],rax
    0x208dd47: lea    rdi,[rbx+0x48]
    0x208dd4b: mov    esi,ebp
    0x208dd4d: call   1e77d50 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208dd52: mov    rsi,rsp
    0x208dd55: mov    rdi,rax
    0x208dd58: call   1f4c250 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>& std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::operator=<bool (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool), void>(bool (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool))@plt>
    0x208dd5d: mov    rax,QWORD PTR [rip+0x1a91a7c]        # 3b1f7e0 <GameCore::AI::KeepPromiseDontConvertEvaluator::PrepareAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a8c2a0>
    0x208dd64: mov    QWORD PTR [rsp],rax
    0x208dd68: lea    rdi,[rbx+0x68]
    0x208dd6c: mov    esi,ebp
    0x208dd6e: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208dd73: mov    rsi,rsp
    0x208dd76: mov    rdi,rax
    0x208dd79: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208dd7e: mov    rax,QWORD PTR [rip+0x1a7a81b]        # 3b085a0 <GameCore::AI::KeepPromiseDontConvertEvaluator::TakeAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a7c4c0>
    0x208dd85: mov    QWORD PTR [rsp],rax
    0x208dd89: lea    rdi,[rbx+0x88]
    0x208dd90: mov    esi,ebp
    0x208dd92: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208dd97: mov    rsi,rsp
    0x208dd9a: mov    rdi,rax
    0x208dd9d: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208dda2: mov    rax,QWORD PTR [rip+0x1a8cbd7]        # 3b1a980 <GameCore::AI::KeepPromiseDontConvertEvaluator::EvaluateDeal(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)+0x1a87430>
    0x208dda9: mov    QWORD PTR [rsp],rax
    0x208ddad: lea    rdi,[rbx+0xa8]
    0x208ddb4: mov    esi,ebp
    0x208ddb6: call   1e7b700 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208ddbb: mov    rsi,rsp
    0x208ddbe: mov    rdi,rax
    0x208ddc1: call   1f5ecf0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection))@plt>
    0x208ddc6: add    rbx,0xc8
    0x208ddcd: mov    rdi,rbx
    0x208ddd0: mov    esi,ebp
    0x208ddd2: call   1f41900 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int)@plt>
    0x208ddd7: mov    BYTE PTR [rax],r14b
    0x208ddda: add    rsp,0x8
    0x208ddde: pop    rbx
    0x208dddf: pop    r14
    0x208dde1: pop    r15
    0x208dde3: pop    rbp
    0x208dde4: ret
    */
    throw "TODO: reconstruct 0x208dcd0";
}
// XP2 pending 0x208ddf0
void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::KeepPromiseDontDigArtifactsEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals) {
    /* XP2 assembly
    0x208ddf0: push   rbp
    0x208ddf1: push   r15
    0x208ddf3: push   r14
    0x208ddf5: push   rbx
    0x208ddf6: push   rax
    0x208ddf7: mov    r14d,edx
    0x208ddfa: mov    ebp,esi
    0x208ddfc: mov    rbx,rdi
    0x208ddff: lea    r15,[rbx+0x28]
    0x208de03: mov    rdi,r15
    0x208de06: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x208de0b: test   ebp,ebp
    0x208de0d: js     208defa
    0x208de13: cmp    eax,ebp
    0x208de15: jl     208defa
    0x208de1b: mov    rax,QWORD PTR [rip+0x1a7b93e]        # 3b09760 <GameCore::AI::KeepPromiseDontDigArtifactsEvaluator::Cost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a7d670>
    0x208de22: mov    QWORD PTR [rsp],rax
    0x208de26: lea    rdi,[rbx+0x8]
    0x208de2a: mov    esi,ebp
    0x208de2c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208de31: mov    rsi,rsp
    0x208de34: mov    rdi,rax
    0x208de37: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208de3c: mov    rax,QWORD PTR [rip+0x1a7bf05]        # 3b09d48 <GameCore::AI::KeepPromiseDontDigArtifactsEvaluator::Desirability(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a767e8>
    0x208de43: mov    QWORD PTR [rsp],rax
    0x208de47: mov    rdi,r15
    0x208de4a: mov    esi,ebp
    0x208de4c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208de51: mov    rsi,rsp
    0x208de54: mov    rdi,rax
    0x208de57: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208de5c: mov    rax,QWORD PTR [rip+0x1a8f3d5]        # 3b1d238 <GameCore::AI::KeepPromiseDontDigArtifactsEvaluator::IsReady(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)+0x1a910a8>
    0x208de63: mov    QWORD PTR [rsp],rax
    0x208de67: lea    rdi,[rbx+0x48]
    0x208de6b: mov    esi,ebp
    0x208de6d: call   1e77d50 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208de72: mov    rsi,rsp
    0x208de75: mov    rdi,rax
    0x208de78: call   1f4c250 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>& std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::operator=<bool (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool), void>(bool (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool))@plt>
    0x208de7d: mov    rax,QWORD PTR [rip+0x1a8e134]        # 3b1bfb8 <GameCore::AI::KeepPromiseDontDigArtifactsEvaluator::PrepareAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a88a48>
    0x208de84: mov    QWORD PTR [rsp],rax
    0x208de88: lea    rdi,[rbx+0x68]
    0x208de8c: mov    esi,ebp
    0x208de8e: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208de93: mov    rsi,rsp
    0x208de96: mov    rdi,rax
    0x208de99: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208de9e: mov    rax,QWORD PTR [rip+0x1a90353]        # 3b1e1f8 <GameCore::AI::KeepPromiseDontDigArtifactsEvaluator::TakeAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a92018>
    0x208dea5: mov    QWORD PTR [rsp],rax
    0x208dea9: lea    rdi,[rbx+0x88]
    0x208deb0: mov    esi,ebp
    0x208deb2: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208deb7: mov    rsi,rsp
    0x208deba: mov    rdi,rax
    0x208debd: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208dec2: mov    rax,QWORD PTR [rip+0x1a7db97]        # 3b0ba60 <GameCore::AI::KeepPromiseDontDigArtifactsEvaluator::EvaluateDeal(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)+0x1a784e0>
    0x208dec9: mov    QWORD PTR [rsp],rax
    0x208decd: lea    rdi,[rbx+0xa8]
    0x208ded4: mov    esi,ebp
    0x208ded6: call   1e7b700 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208dedb: mov    rsi,rsp
    0x208dede: mov    rdi,rax
    0x208dee1: call   1f5ecf0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection))@plt>
    0x208dee6: add    rbx,0xc8
    0x208deed: mov    rdi,rbx
    0x208def0: mov    esi,ebp
    0x208def2: call   1f41900 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int)@plt>
    0x208def7: mov    BYTE PTR [rax],r14b
    0x208defa: add    rsp,0x8
    0x208defe: pop    rbx
    0x208deff: pop    r14
    0x208df01: pop    r15
    0x208df03: pop    rbp
    0x208df04: ret
    */
    throw "TODO: reconstruct 0x208ddf0";
}
// XP2 pending 0x208df10
void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::KeepPromiseDontSettleTooNearEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals) {
    /* XP2 assembly
    0x208df10: push   rbp
    0x208df11: push   r15
    0x208df13: push   r14
    0x208df15: push   rbx
    0x208df16: push   rax
    0x208df17: mov    r14d,edx
    0x208df1a: mov    ebp,esi
    0x208df1c: mov    rbx,rdi
    0x208df1f: lea    r15,[rbx+0x28]
    0x208df23: mov    rdi,r15
    0x208df26: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x208df2b: test   ebp,ebp
    0x208df2d: js     208e01a
    0x208df33: cmp    eax,ebp
    0x208df35: jl     208e01a
    0x208df3b: mov    rax,QWORD PTR [rip+0x1a7a966]        # 3b088a8 <GameCore::AI::KeepPromiseDontSettleTooNearEvaluator::Cost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a7c6b8>
    0x208df42: mov    QWORD PTR [rsp],rax
    0x208df46: lea    rdi,[rbx+0x8]
    0x208df4a: mov    esi,ebp
    0x208df4c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208df51: mov    rsi,rsp
    0x208df54: mov    rdi,rax
    0x208df57: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208df5c: mov    rax,QWORD PTR [rip+0x1a7fe15]        # 3b0dd78 <GameCore::AI::KeepPromiseDontSettleTooNearEvaluator::Desirability(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a7a7e8>
    0x208df63: mov    QWORD PTR [rsp],rax
    0x208df67: mov    rdi,r15
    0x208df6a: mov    esi,ebp
    0x208df6c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208df71: mov    rsi,rsp
    0x208df74: mov    rdi,rax
    0x208df77: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208df7c: mov    rax,QWORD PTR [rip+0x1a793ad]        # 3b07330 <GameCore::AI::KeepPromiseDontSettleTooNearEvaluator::IsReady(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)+0x1a7b0a0>
    0x208df83: mov    QWORD PTR [rsp],rax
    0x208df87: lea    rdi,[rbx+0x48]
    0x208df8b: mov    esi,ebp
    0x208df8d: call   1e77d50 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208df92: mov    rsi,rsp
    0x208df95: mov    rdi,rax
    0x208df98: call   1f4c250 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>& std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::operator=<bool (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool), void>(bool (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool))@plt>
    0x208df9d: mov    rax,QWORD PTR [rip+0x1a81e5c]        # 3b0fe00 <GameCore::AI::KeepPromiseDontSettleTooNearEvaluator::PrepareAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a7c860>
    0x208dfa4: mov    QWORD PTR [rsp],rax
    0x208dfa8: lea    rdi,[rbx+0x68]
    0x208dfac: mov    esi,ebp
    0x208dfae: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208dfb3: mov    rsi,rsp
    0x208dfb6: mov    rdi,rax
    0x208dfb9: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208dfbe: mov    rax,QWORD PTR [rip+0x1a8e9eb]        # 3b1c9b0 <GameCore::AI::KeepPromiseDontSettleTooNearEvaluator::TakeAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a906d0>
    0x208dfc5: mov    QWORD PTR [rsp],rax
    0x208dfc9: lea    rdi,[rbx+0x88]
    0x208dfd0: mov    esi,ebp
    0x208dfd2: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208dfd7: mov    rsi,rsp
    0x208dfda: mov    rdi,rax
    0x208dfdd: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208dfe2: mov    rax,QWORD PTR [rip+0x1a82027]        # 3b10010 <GameCore::AI::KeepPromiseDontSettleTooNearEvaluator::EvaluateDeal(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)+0x1a7ca60>
    0x208dfe9: mov    QWORD PTR [rsp],rax
    0x208dfed: lea    rdi,[rbx+0xa8]
    0x208dff4: mov    esi,ebp
    0x208dff6: call   1e7b700 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208dffb: mov    rsi,rsp
    0x208dffe: mov    rdi,rax
    0x208e001: call   1f5ecf0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection))@plt>
    0x208e006: add    rbx,0xc8
    0x208e00d: mov    rdi,rbx
    0x208e010: mov    esi,ebp
    0x208e012: call   1f41900 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int)@plt>
    0x208e017: mov    BYTE PTR [rax],r14b
    0x208e01a: add    rsp,0x8
    0x208e01e: pop    rbx
    0x208e01f: pop    r14
    0x208e021: pop    r15
    0x208e023: pop    rbp
    0x208e024: ret
    */
    throw "TODO: reconstruct 0x208df10";
}
// XP2 pending 0x208e030
void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::GrantInfluenceEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals) {
    /* XP2 assembly
    0x208e030: push   rbp
    0x208e031: push   r15
    0x208e033: push   r14
    0x208e035: push   rbx
    0x208e036: push   rax
    0x208e037: mov    r14d,edx
    0x208e03a: mov    ebp,esi
    0x208e03c: mov    rbx,rdi
    0x208e03f: lea    r15,[rbx+0x28]
    0x208e043: mov    rdi,r15
    0x208e046: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x208e04b: test   ebp,ebp
    0x208e04d: js     208e13a
    0x208e053: cmp    eax,ebp
    0x208e055: jl     208e13a
    0x208e05b: mov    rax,QWORD PTR [rip+0x1a7b296]        # 3b092f8 <GameCore::AI::GrantInfluenceEvaluator::Cost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a75d38>
    0x208e062: mov    QWORD PTR [rsp],rax
    0x208e066: lea    rdi,[rbx+0x8]
    0x208e06a: mov    esi,ebp
    0x208e06c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208e071: mov    rsi,rsp
    0x208e074: mov    rdi,rax
    0x208e077: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208e07c: mov    rax,QWORD PTR [rip+0x1a7f5bd]        # 3b0d640 <GameCore::AI::GrantInfluenceEvaluator::Desirability(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a81a80>
    0x208e083: mov    QWORD PTR [rsp],rax
    0x208e087: mov    rdi,r15
    0x208e08a: mov    esi,ebp
    0x208e08c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208e091: mov    rsi,rsp
    0x208e094: mov    rdi,rax
    0x208e097: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208e09c: mov    rax,QWORD PTR [rip+0x1a83b2d]        # 3b11bd0 <GameCore::AI::GrantInfluenceEvaluator::IsReady(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)+0x1a85db0>
    0x208e0a3: mov    QWORD PTR [rsp],rax
    0x208e0a7: lea    rdi,[rbx+0x48]
    0x208e0ab: mov    esi,ebp
    0x208e0ad: call   1e77d50 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208e0b2: mov    rsi,rsp
    0x208e0b5: mov    rdi,rax
    0x208e0b8: call   1f4c250 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>& std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::operator=<bool (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool), void>(bool (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool))@plt>
    0x208e0bd: mov    rax,QWORD PTR [rip+0x1a79ddc]        # 3b07ea0 <GameCore::AI::GrantInfluenceEvaluator::PrepareAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a7c030>
    0x208e0c4: mov    QWORD PTR [rsp],rax
    0x208e0c8: lea    rdi,[rbx+0x68]
    0x208e0cc: mov    esi,ebp
    0x208e0ce: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208e0d3: mov    rsi,rsp
    0x208e0d6: mov    rdi,rax
    0x208e0d9: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208e0de: mov    rax,QWORD PTR [rip+0x1a7898b]        # 3b06a70 <GameCore::AI::GrantInfluenceEvaluator::TakeAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a7abf0>
    0x208e0e5: mov    QWORD PTR [rsp],rax
    0x208e0e9: lea    rdi,[rbx+0x88]
    0x208e0f0: mov    esi,ebp
    0x208e0f2: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208e0f7: mov    rsi,rsp
    0x208e0fa: mov    rdi,rax
    0x208e0fd: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208e102: mov    rax,QWORD PTR [rip+0x1a86cd7]        # 3b14de0 <GameCore::AI::GrantInfluenceEvaluator::EvaluateDeal(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)+0x1a81810>
    0x208e109: mov    QWORD PTR [rsp],rax
    0x208e10d: lea    rdi,[rbx+0xa8]
    0x208e114: mov    esi,ebp
    0x208e116: call   1e7b700 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208e11b: mov    rsi,rsp
    0x208e11e: mov    rdi,rax
    0x208e121: call   1f5ecf0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection))@plt>
    0x208e126: add    rbx,0xc8
    0x208e12d: mov    rdi,rbx
    0x208e130: mov    esi,ebp
    0x208e132: call   1f41900 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int)@plt>
    0x208e137: mov    BYTE PTR [rax],r14b
    0x208e13a: add    rsp,0x8
    0x208e13e: pop    rbx
    0x208e13f: pop    r14
    0x208e141: pop    r15
    0x208e143: pop    rbp
    0x208e144: ret
    */
    throw "TODO: reconstruct 0x208e030";
}
// XP2 pending 0x208e150
void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::MinorCivWarEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals) {
    /* XP2 assembly
    0x208e150: push   rbp
    0x208e151: push   r15
    0x208e153: push   r14
    0x208e155: push   rbx
    0x208e156: push   rax
    0x208e157: mov    r14d,edx
    0x208e15a: mov    ebp,esi
    0x208e15c: mov    rbx,rdi
    0x208e15f: lea    r15,[rbx+0x28]
    0x208e163: mov    rdi,r15
    0x208e166: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x208e16b: test   ebp,ebp
    0x208e16d: js     208e25a
    0x208e173: cmp    eax,ebp
    0x208e175: jl     208e25a
    0x208e17b: mov    rax,QWORD PTR [rip+0x1a828ce]        # 3b10a50 <GameCore::AI::MinorCivWarEvaluator::Cost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a7d470>
    0x208e182: mov    QWORD PTR [rsp],rax
    0x208e186: lea    rdi,[rbx+0x8]
    0x208e18a: mov    esi,ebp
    0x208e18c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208e191: mov    rsi,rsp
    0x208e194: mov    rdi,rax
    0x208e197: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208e19c: mov    rax,QWORD PTR [rip+0x1a83755]        # 3b118f8 <GameCore::AI::MinorCivWarEvaluator::Desirability(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a864c8>
    0x208e1a3: mov    QWORD PTR [rsp],rax
    0x208e1a7: mov    rdi,r15
    0x208e1aa: mov    esi,ebp
    0x208e1ac: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208e1b1: mov    rsi,rsp
    0x208e1b4: mov    rdi,rax
    0x208e1b7: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208e1bc: mov    rax,QWORD PTR [rip+0x1a7f96d]        # 3b0db30 <GameCore::AI::MinorCivWarEvaluator::IsReady(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)+0x1a823f0>
    0x208e1c3: mov    QWORD PTR [rsp],rax
    0x208e1c7: lea    rdi,[rbx+0x48]
    0x208e1cb: mov    esi,ebp
    0x208e1cd: call   1e77d50 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208e1d2: mov    rsi,rsp
    0x208e1d5: mov    rdi,rax
    0x208e1d8: call   1f4c250 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>& std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::operator=<bool (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool), void>(bool (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool))@plt>
    0x208e1dd: mov    rax,QWORD PTR [rip+0x1a7a374]        # 3b08558 <GameCore::AI::MinorCivWarEvaluator::PrepareAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a7cd88>
    0x208e1e4: mov    QWORD PTR [rsp],rax
    0x208e1e8: lea    rdi,[rbx+0x68]
    0x208e1ec: mov    esi,ebp
    0x208e1ee: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208e1f3: mov    rsi,rsp
    0x208e1f6: mov    rdi,rax
    0x208e1f9: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208e1fe: mov    rax,QWORD PTR [rip+0x1a92373]        # 3b20578 <GameCore::AI::MinorCivWarEvaluator::TakeAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a94d78>
    0x208e205: mov    QWORD PTR [rsp],rax
    0x208e209: lea    rdi,[rbx+0x88]
    0x208e210: mov    esi,ebp
    0x208e212: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208e217: mov    rsi,rsp
    0x208e21a: mov    rdi,rax
    0x208e21d: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208e222: mov    rax,QWORD PTR [rip+0x1a86fd7]        # 3b15200 <GameCore::AI::MinorCivWarEvaluator::EvaluateDeal(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)+0x1a81c10>
    0x208e229: mov    QWORD PTR [rsp],rax
    0x208e22d: lea    rdi,[rbx+0xa8]
    0x208e234: mov    esi,ebp
    0x208e236: call   1e7b700 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208e23b: mov    rsi,rsp
    0x208e23e: mov    rdi,rax
    0x208e241: call   1f5ecf0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection))@plt>
    0x208e246: add    rbx,0xc8
    0x208e24d: mov    rdi,rbx
    0x208e250: mov    esi,ebp
    0x208e252: call   1f41900 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int)@plt>
    0x208e257: mov    BYTE PTR [rax],r14b
    0x208e25a: add    rsp,0x8
    0x208e25e: pop    rbx
    0x208e25f: pop    r14
    0x208e261: pop    r15
    0x208e263: pop    rbp
    0x208e264: ret
    */
    throw "TODO: reconstruct 0x208e150";
}
// XP2 pending 0x208d2a0
void GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::SurpriseWarEvaluator>(GameCore::AI::DiplomaticActions ACTION, GameCore::WarTypes warType, bool reevaluateForDeals) {
    /* XP2 assembly
    0x208d2a0: push   rbp
    0x208d2a1: push   r15
    0x208d2a3: push   r14
    0x208d2a5: push   r12
    0x208d2a7: push   rbx
    0x208d2a8: sub    rsp,0x10
    0x208d2ac: mov    r14d,ecx
    0x208d2af: mov    r15d,edx
    0x208d2b2: mov    ebp,esi
    0x208d2b4: mov    rbx,rdi
    0x208d2b7: lea    r12,[rbx+0x28]
    0x208d2bb: mov    rdi,r12
    0x208d2be: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x208d2c3: test   ebp,ebp
    0x208d2c5: js     208d3a8
    0x208d2cb: cmp    eax,ebp
    0x208d2cd: jl     208d3a8
    0x208d2d3: mov    DWORD PTR [rsp+0x8],r15d
    0x208d2d8: lea    rdi,[rbx+0x8]
    0x208d2dc: mov    esi,ebp
    0x208d2de: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d2e3: lea    rsi,[rsp+0x8]
    0x208d2e8: mov    rdi,rax
    0x208d2eb: call   1e6a5f0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::SurpriseWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)::{lambda(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)#1}, void>(GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::SurpriseWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)::{lambda(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)#1}&&)@plt>
    0x208d2f0: mov    DWORD PTR [rsp+0x8],r15d
    0x208d2f5: mov    rdi,r12
    0x208d2f8: mov    esi,ebp
    0x208d2fa: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d2ff: lea    rsi,[rsp+0x8]
    0x208d304: mov    rdi,rax
    0x208d307: call   1eb57b0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::SurpriseWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)::{lambda(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)#2}, void>(GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::SurpriseWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)::{lambda(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)#2}&&)@plt>
    0x208d30c: mov    DWORD PTR [rsp+0x8],r15d
    0x208d311: lea    rdi,[rbx+0x48]
    0x208d315: mov    esi,ebp
    0x208d317: call   1e77d50 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d31c: lea    rsi,[rsp+0x8]
    0x208d321: mov    rdi,rax
    0x208d324: call   1f734d0 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>& std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::operator=<GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::SurpriseWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)::{lambda(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)#1}, void>(GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::SurpriseWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)::{lambda(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)#1}&&)@plt>
    0x208d329: mov    rax,QWORD PTR [rip+0x1a82ab8]        # 3b0fde8 <GameCore::AI::SurpriseWarEvaluator::PrepareAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a84398>
    0x208d330: mov    QWORD PTR [rsp+0x8],rax
    0x208d335: lea    rdi,[rbx+0x68]
    0x208d339: mov    esi,ebp
    0x208d33b: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d340: lea    rsi,[rsp+0x8]
    0x208d345: mov    rdi,rax
    0x208d348: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208d34d: mov    DWORD PTR [rsp+0x8],r15d
    0x208d352: lea    rdi,[rbx+0x88]
    0x208d359: mov    esi,ebp
    0x208d35b: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d360: lea    rsi,[rsp+0x8]
    0x208d365: mov    rdi,rax
    0x208d368: call   1e4e360 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::SurpriseWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)::{lambda(GameCore::Player::Instance&, GameCore::Player::Instance const&)#1}, void>(GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::SurpriseWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)::{lambda(GameCore::Player::Instance&, GameCore::Player::Instance const&)#1}&&)@plt>
    0x208d36d: mov    rax,QWORD PTR [rip+0x1a79a3c]        # 3b06db0 <GameCore::AI::SurpriseWarEvaluator::EvaluateDeal(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)+0x1a74900>
    0x208d374: mov    QWORD PTR [rsp+0x8],rax
    0x208d379: lea    rdi,[rbx+0xa8]
    0x208d380: mov    esi,ebp
    0x208d382: call   1e7b700 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d387: lea    rsi,[rsp+0x8]
    0x208d38c: mov    rdi,rax
    0x208d38f: call   1f5ecf0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection))@plt>
    0x208d394: add    rbx,0xc8
    0x208d39b: mov    rdi,rbx
    0x208d39e: mov    esi,ebp
    0x208d3a0: call   1f41900 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d3a5: mov    BYTE PTR [rax],r14b
    0x208d3a8: add    rsp,0x10
    0x208d3ac: pop    rbx
    0x208d3ad: pop    r12
    0x208d3af: pop    r14
    0x208d3b1: pop    r15
    0x208d3b3: pop    rbp
    0x208d3b4: ret
    */
    throw "TODO: reconstruct 0x208d2a0";
}
// XP2 pending 0x208d3c0
void GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::DeclareWarEvaluator>(GameCore::AI::DiplomaticActions ACTION, GameCore::WarTypes warType, bool reevaluateForDeals) {
    /* XP2 assembly
    0x208d3c0: push   rbp
    0x208d3c1: push   r15
    0x208d3c3: push   r14
    0x208d3c5: push   r12
    0x208d3c7: push   rbx
    0x208d3c8: sub    rsp,0x10
    0x208d3cc: mov    r14d,ecx
    0x208d3cf: mov    r15d,edx
    0x208d3d2: mov    ebp,esi
    0x208d3d4: mov    rbx,rdi
    0x208d3d7: lea    r12,[rbx+0x28]
    0x208d3db: mov    rdi,r12
    0x208d3de: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x208d3e3: test   ebp,ebp
    0x208d3e5: js     208d4c8
    0x208d3eb: cmp    eax,ebp
    0x208d3ed: jl     208d4c8
    0x208d3f3: mov    DWORD PTR [rsp+0x8],r15d
    0x208d3f8: lea    rdi,[rbx+0x8]
    0x208d3fc: mov    esi,ebp
    0x208d3fe: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d403: lea    rsi,[rsp+0x8]
    0x208d408: mov    rdi,rax
    0x208d40b: call   1f21350 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::DeclareWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)::{lambda(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)#1}, void>(GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::DeclareWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)::{lambda(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)#1}&&)@plt>
    0x208d410: mov    DWORD PTR [rsp+0x8],r15d
    0x208d415: mov    rdi,r12
    0x208d418: mov    esi,ebp
    0x208d41a: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d41f: lea    rsi,[rsp+0x8]
    0x208d424: mov    rdi,rax
    0x208d427: call   1e511d0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::DeclareWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)::{lambda(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)#2}, void>(GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::DeclareWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)::{lambda(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)#2}&&)@plt>
    0x208d42c: mov    DWORD PTR [rsp+0x8],r15d
    0x208d431: lea    rdi,[rbx+0x48]
    0x208d435: mov    esi,ebp
    0x208d437: call   1e77d50 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d43c: lea    rsi,[rsp+0x8]
    0x208d441: mov    rdi,rax
    0x208d444: call   1e94e60 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>& std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::operator=<GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::DeclareWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)::{lambda(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)#1}, void>(GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::DeclareWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)::{lambda(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)#1}&&)@plt>
    0x208d449: mov    rax,QWORD PTR [rip+0x1a7abc8]        # 3b08018 <GameCore::AI::DeclareWarEvaluator::PrepareAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a813d8>
    0x208d450: mov    QWORD PTR [rsp+0x8],rax
    0x208d455: lea    rdi,[rbx+0x68]
    0x208d459: mov    esi,ebp
    0x208d45b: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d460: lea    rsi,[rsp+0x8]
    0x208d465: mov    rdi,rax
    0x208d468: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208d46d: mov    DWORD PTR [rsp+0x8],r15d
    0x208d472: lea    rdi,[rbx+0x88]
    0x208d479: mov    esi,ebp
    0x208d47b: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d480: lea    rsi,[rsp+0x8]
    0x208d485: mov    rdi,rax
    0x208d488: call   1ee66a0 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::DeclareWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)::{lambda(GameCore::Player::Instance&, GameCore::Player::Instance const&)#1}, void>(GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::DeclareWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)::{lambda(GameCore::Player::Instance&, GameCore::Player::Instance const&)#1}&&)@plt>
    0x208d48d: mov    rax,QWORD PTR [rip+0x1a83f5c]        # 3b113f0 <GameCore::AI::DeclareWarEvaluator::EvaluateDeal(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)+0x1a7e9c0>
    0x208d494: mov    QWORD PTR [rsp+0x8],rax
    0x208d499: lea    rdi,[rbx+0xa8]
    0x208d4a0: mov    esi,ebp
    0x208d4a2: call   1e7b700 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d4a7: lea    rsi,[rsp+0x8]
    0x208d4ac: mov    rdi,rax
    0x208d4af: call   1f5ecf0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection))@plt>
    0x208d4b4: add    rbx,0xc8
    0x208d4bb: mov    rdi,rbx
    0x208d4be: mov    esi,ebp
    0x208d4c0: call   1f41900 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d4c5: mov    BYTE PTR [rax],r14b
    0x208d4c8: add    rsp,0x10
    0x208d4cc: pop    rbx
    0x208d4cd: pop    r12
    0x208d4cf: pop    r14
    0x208d4d1: pop    r15
    0x208d4d3: pop    rbp
    0x208d4d4: ret
    */
    throw "TODO: reconstruct 0x208d3c0";
}
// XP2 pending 0x208da80
void GameCore::AI::DiplomaticActionEvaluators::AssociateWithAllianceType<GameCore::AI::ProposeAllianceEvaluator>(GameCore::AI::DiplomaticActions ACTION, GameCore::AllianceTypes allianceType, bool reevaluateForDeals) {
    /* XP2 assembly
    0x208da80: push   rbp
    0x208da81: push   r15
    0x208da83: push   r14
    0x208da85: push   r12
    0x208da87: push   rbx
    0x208da88: sub    rsp,0x10
    0x208da8c: mov    r14d,ecx
    0x208da8f: mov    r15d,edx
    0x208da92: mov    ebp,esi
    0x208da94: mov    r12,rdi
    0x208da97: lea    rbx,[r12+0x28]
    0x208da9c: mov    rdi,rbx
    0x208da9f: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x208daa4: cmp    eax,ebp
    0x208daa6: jl     208db98
    0x208daac: test   ebp,ebp
    0x208daae: js     208db98
    0x208dab4: cmp    r15d,0xffffffff
    0x208dab8: je     208db98
    0x208dabe: mov    DWORD PTR [rsp+0x8],r15d
    0x208dac3: lea    rdi,[r12+0x8]
    0x208dac8: mov    esi,ebp
    0x208daca: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208dacf: lea    rsi,[rsp+0x8]
    0x208dad4: mov    rdi,rax
    0x208dad7: call   1f0f700 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<GameCore::AI::DiplomaticActionEvaluators::AssociateWithAllianceType<GameCore::AI::ProposeAllianceEvaluator>(GameCore::AI::DiplomaticActions, GameCore::AllianceTypes, bool)::{lambda(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)#1}, void>(GameCore::AI::DiplomaticActionEvaluators::AssociateWithAllianceType<GameCore::AI::ProposeAllianceEvaluator>(GameCore::AI::DiplomaticActions, GameCore::AllianceTypes, bool)::{lambda(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)#1}&&)@plt>
    0x208dadc: mov    DWORD PTR [rsp+0x8],r15d
    0x208dae1: mov    rdi,rbx
    0x208dae4: mov    esi,ebp
    0x208dae6: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208daeb: lea    rsi,[rsp+0x8]
    0x208daf0: mov    rdi,rax
    0x208daf3: call   1eda5b0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<GameCore::AI::DiplomaticActionEvaluators::AssociateWithAllianceType<GameCore::AI::ProposeAllianceEvaluator>(GameCore::AI::DiplomaticActions, GameCore::AllianceTypes, bool)::{lambda(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)#2}, void>(GameCore::AI::DiplomaticActionEvaluators::AssociateWithAllianceType<GameCore::AI::ProposeAllianceEvaluator>(GameCore::AI::DiplomaticActions, GameCore::AllianceTypes, bool)::{lambda(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)#2}&&)@plt>
    0x208daf8: mov    DWORD PTR [rsp+0x8],r15d
    0x208dafd: lea    rdi,[r12+0x48]
    0x208db02: mov    esi,ebp
    0x208db04: call   1e77d50 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208db09: lea    rsi,[rsp+0x8]
    0x208db0e: mov    rdi,rax
    0x208db11: call   1f9e990 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>& std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::operator=<GameCore::AI::DiplomaticActionEvaluators::AssociateWithAllianceType<GameCore::AI::ProposeAllianceEvaluator>(GameCore::AI::DiplomaticActions, GameCore::AllianceTypes, bool)::{lambda(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)#1}, void>(GameCore::AI::DiplomaticActionEvaluators::AssociateWithAllianceType<GameCore::AI::ProposeAllianceEvaluator>(GameCore::AI::DiplomaticActions, GameCore::AllianceTypes, bool)::{lambda(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)#1}&&)@plt>
    0x208db16: mov    rax,QWORD PTR [rip+0x1a7bcd3]        # 3b097f0 <GameCore::AI::ProposeAllianceEvaluator::PrepareAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a767b0>
    0x208db1d: mov    QWORD PTR [rsp+0x8],rax
    0x208db22: lea    rdi,[r12+0x68]
    0x208db27: mov    esi,ebp
    0x208db29: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208db2e: lea    rsi,[rsp+0x8]
    0x208db33: mov    rdi,rax
    0x208db36: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208db3b: mov    DWORD PTR [rsp+0x8],r15d
    0x208db40: lea    rdi,[r12+0x88]
    0x208db48: mov    esi,ebp
    0x208db4a: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208db4f: lea    rsi,[rsp+0x8]
    0x208db54: mov    rdi,rax
    0x208db57: call   1e6fb70 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<GameCore::AI::DiplomaticActionEvaluators::AssociateWithAllianceType<GameCore::AI::ProposeAllianceEvaluator>(GameCore::AI::DiplomaticActions, GameCore::AllianceTypes, bool)::{lambda(GameCore::Player::Instance&, GameCore::Player::Instance const&)#1}, void>(GameCore::AI::DiplomaticActionEvaluators::AssociateWithAllianceType<GameCore::AI::ProposeAllianceEvaluator>(GameCore::AI::DiplomaticActions, GameCore::AllianceTypes, bool)::{lambda(GameCore::Player::Instance&, GameCore::Player::Instance const&)#1}&&)@plt>
    0x208db5c: mov    rax,QWORD PTR [rip+0x1a909a5]        # 3b1e508 <GameCore::AI::ProposeAllianceEvaluator::EvaluateDeal(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)+0x1a8b478>
    0x208db63: mov    QWORD PTR [rsp+0x8],rax
    0x208db68: lea    rdi,[r12+0xa8]
    0x208db70: mov    esi,ebp
    0x208db72: call   1e7b700 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208db77: lea    rsi,[rsp+0x8]
    0x208db7c: mov    rdi,rax
    0x208db7f: call   1f5ecf0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection))@plt>
    0x208db84: add    r12,0xc8
    0x208db8b: mov    rdi,r12
    0x208db8e: mov    esi,ebp
    0x208db90: call   1f41900 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int)@plt>
    0x208db95: mov    BYTE PTR [rax],r14b
    0x208db98: add    rsp,0x10
    0x208db9c: pop    rbx
    0x208db9d: pop    r12
    0x208db9f: pop    r14
    0x208dba1: pop    r15
    0x208dba3: pop    rbp
    0x208dba4: ret
    */
    throw "TODO: reconstruct 0x208da80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::DiplomaticActionHandler
// XP2 pending 0x2085820
GameCore::AI::DiplomaticActionHandler::DiplomaticActionHandler() {
    /* XP2 assembly
    0x2085820: push   r15
    0x2085822: push   r14
    0x2085824: push   rbx
    0x2085825: mov    rbx,rdi
    0x2085828: mov    BYTE PTR [rbx],0x0
    0x208582b: mov    QWORD PTR [rbx+0x8],0x0
    0x2085833: mov    QWORD PTR [rbx+0x10],0xffffffffffffffff
    0x208583b: lea    rdi,[rbx+0x18]
    0x208583f: xor    esi,esi
    0x2085841: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2085846: lea    rdi,[rbx+0x1c]
    0x208584a: xor    esi,esi
    0x208584c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2085851: lea    rdi,[rbx+0x20]
    0x2085855: xor    esi,esi
    0x2085857: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208585c: lea    r14,[rbx+0x28]
    0x2085860: mov    rdi,r14
    0x2085863: call   1f4b340 <eastl::vector<GameCore::AI::DiplomaticActionHandler::DesirabilityEvaluator, eastl::allocator>::vector()@plt>
    0x2085868: lea    r15,[rbx+0x48]
    0x208586c: mov    rdi,r15
    0x208586f: call   1fa7c10 <eastl::vector<FixedPointT<8u>, eastl::allocator>::vector()@plt>
    0x2085874: add    rbx,0x68
    0x2085878: mov    rdi,rbx
    0x208587b: call   1fa7c10 <eastl::vector<FixedPointT<8u>, eastl::allocator>::vector()@plt>
    0x2085880: pop    rbx
    0x2085881: pop    r14
    0x2085883: pop    r15
    0x2085885: ret
    0x2085886: mov    rbx,rax
    0x2085889: mov    rdi,r15
    0x208588c: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x2085891: jmp    2085896
    0x2085893: mov    rbx,rax
    0x2085896: mov    rdi,r14
    0x2085899: call   1f95940 <eastl::vector<GameCore::AI::DiplomaticActionHandler::DesirabilityEvaluator, eastl::allocator>::~vector()@plt>
    0x208589e: mov    rdi,rbx
    0x20858a1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2085820";
}
// XP2 pending 0x20858b0
GameCore::AI::DiplomaticActionHandler::~DiplomaticActionHandler() {
    /* XP2 assembly
    0x20858b0: push   rbx
    0x20858b1: mov    rbx,rdi
    0x20858b4: lea    rdi,[rbx+0x68]
    0x20858b8: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x20858bd: lea    rdi,[rbx+0x48]
    0x20858c1: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x20858c6: add    rbx,0x28
    0x20858ca: mov    rdi,rbx
    0x20858cd: pop    rbx
    0x20858ce: jmp    1f95940 <eastl::vector<GameCore::AI::DiplomaticActionHandler::DesirabilityEvaluator, eastl::allocator>::~vector()@plt>
    */
    throw "TODO: reconstruct 0x20858b0";
}
// XP2 pending 0x20858e0
GameCore::AI::DiplomaticActionHandler::DiplomaticActionHandler(GameCore::AI::DiplomaticActionHandler && rhs) {
    /* XP2 assembly
    0x20858e0: push   r15
    0x20858e2: push   r14
    0x20858e4: push   r13
    0x20858e6: push   r12
    0x20858e8: push   rbx
    0x20858e9: mov    rbx,rdi
    0x20858ec: mov    BYTE PTR [rbx],0x0
    0x20858ef: mov    r15,rsi
    0x20858f2: mov    QWORD PTR [rbx+0x8],0x0
    0x20858fa: mov    QWORD PTR [rbx+0x10],0xffffffffffffffff
    0x2085902: lea    rdi,[rbx+0x18]
    0x2085906: xor    esi,esi
    0x2085908: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208590d: lea    rdi,[rbx+0x1c]
    0x2085911: xor    esi,esi
    0x2085913: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2085918: lea    rdi,[rbx+0x20]
    0x208591c: xor    esi,esi
    0x208591e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2085923: lea    r14,[rbx+0x28]
    0x2085927: mov    rdi,r14
    0x208592a: call   1f4b340 <eastl::vector<GameCore::AI::DiplomaticActionHandler::DesirabilityEvaluator, eastl::allocator>::vector()@plt>
    0x208592f: lea    r12,[rbx+0x48]
    0x2085933: mov    rdi,r12
    0x2085936: call   1fa7c10 <eastl::vector<FixedPointT<8u>, eastl::allocator>::vector()@plt>
    0x208593b: lea    r13,[rbx+0x68]
    0x208593f: mov    rdi,r13
    0x2085942: call   1fa7c10 <eastl::vector<FixedPointT<8u>, eastl::allocator>::vector()@plt>
    0x2085947: mov    rdi,rbx
    0x208594a: mov    rsi,r15
    0x208594d: call   1e36dc0 <GameCore::AI::DiplomaticActionHandler::operator=(GameCore::AI::DiplomaticActionHandler&&)@plt>
    0x2085952: pop    rbx
    0x2085953: pop    r12
    0x2085955: pop    r13
    0x2085957: pop    r14
    0x2085959: pop    r15
    0x208595b: ret
    0x208595c: mov    rbx,rax
    0x208595f: mov    rdi,r13
    0x2085962: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x2085967: jmp    208596c
    0x2085969: mov    rbx,rax
    0x208596c: mov    rdi,r12
    0x208596f: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x2085974: jmp    2085979
    0x2085976: mov    rbx,rax
    0x2085979: mov    rdi,r14
    0x208597c: call   1f95940 <eastl::vector<GameCore::AI::DiplomaticActionHandler::DesirabilityEvaluator, eastl::allocator>::~vector()@plt>
    0x2085981: mov    rdi,rbx
    0x2085984: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20858e0";
}
// XP2 pending 0x2085990
GameCore::AI::DiplomaticActionHandler & GameCore::AI::DiplomaticActionHandler::operator=(GameCore::AI::DiplomaticActionHandler && rhs) {
    /* XP2 assembly
    0x2085990: push   r15
    0x2085992: push   r14
    0x2085994: push   r13
    0x2085996: push   r12
    0x2085998: push   rbx
    0x2085999: sub    rsp,0x20
    0x208599d: mov    rbx,rsi
    0x20859a0: mov    r14,rdi
    0x20859a3: mov    al,BYTE PTR [r14]
    0x20859a6: mov    cl,BYTE PTR [rbx]
    0x20859a8: mov    BYTE PTR [r14],cl
    0x20859ab: mov    BYTE PTR [rbx],al
    0x20859ad: mov    rax,QWORD PTR [r14+0x8]
    0x20859b1: mov    rcx,QWORD PTR [rbx+0x8]
    0x20859b5: mov    QWORD PTR [r14+0x8],rcx
    0x20859b9: mov    QWORD PTR [rbx+0x8],rax
    0x20859bd: mov    eax,DWORD PTR [r14+0x10]
    0x20859c1: mov    ecx,DWORD PTR [rbx+0x10]
    0x20859c4: mov    DWORD PTR [r14+0x10],ecx
    0x20859c8: mov    DWORD PTR [rbx+0x10],eax
    0x20859cb: mov    eax,DWORD PTR [r14+0x14]
    0x20859cf: mov    ecx,DWORD PTR [rbx+0x14]
    0x20859d2: mov    DWORD PTR [r14+0x14],ecx
    0x20859d6: mov    DWORD PTR [rbx+0x14],eax
    0x20859d9: lea    r15,[r14+0x18]
    0x20859dd: lea    r12,[rbx+0x18]
    0x20859e1: lea    r13,[rsp+0x10]
    0x20859e6: mov    rdi,r13
    0x20859e9: mov    rsi,r15
    0x20859ec: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20859f1: mov    rdi,r15
    0x20859f4: mov    rsi,r12
    0x20859f7: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20859fc: mov    rdi,r12
    0x20859ff: mov    rsi,r13
    0x2085a02: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2085a07: lea    r15,[r14+0x1c]
    0x2085a0b: lea    r12,[rbx+0x1c]
    0x2085a0f: lea    r13,[rsp+0x18]
    0x2085a14: mov    rdi,r13
    0x2085a17: mov    rsi,r15
    0x2085a1a: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2085a1f: mov    rdi,r15
    0x2085a22: mov    rsi,r12
    0x2085a25: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2085a2a: mov    rdi,r12
    0x2085a2d: mov    rsi,r13
    0x2085a30: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2085a35: lea    r15,[r14+0x20]
    0x2085a39: lea    r12,[rbx+0x20]
    0x2085a3d: lea    r13,[rsp+0x8]
    0x2085a42: mov    rdi,r13
    0x2085a45: mov    rsi,r15
    0x2085a48: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2085a4d: mov    rdi,r15
    0x2085a50: mov    rsi,r12
    0x2085a53: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2085a58: mov    rdi,r12
    0x2085a5b: mov    rsi,r13
    0x2085a5e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2085a63: lea    rdi,[r14+0x28]
    0x2085a67: lea    rsi,[rbx+0x28]
    0x2085a6b: call   1e86c50 <void eastl::swap<GameCore::AI::DiplomaticActionHandler::DesirabilityEvaluator, eastl::allocator>(eastl::vector<GameCore::AI::DiplomaticActionHandler::DesirabilityEvaluator, eastl::allocator>&, eastl::vector<GameCore::AI::DiplomaticActionHandler::DesirabilityEvaluator, eastl::allocator>&)@plt>
    0x2085a70: lea    rdi,[r14+0x48]
    0x2085a74: lea    rsi,[rbx+0x48]
    0x2085a78: call   1fb7e60 <void eastl::swap<FixedPointT<8u>, eastl::allocator>(eastl::vector<FixedPointT<8u>, eastl::allocator>&, eastl::vector<FixedPointT<8u>, eastl::allocator>&)@plt>
    0x2085a7d: lea    rdi,[r14+0x68]
    0x2085a81: add    rbx,0x68
    0x2085a85: mov    rsi,rbx
    0x2085a88: call   1fb7e60 <void eastl::swap<FixedPointT<8u>, eastl::allocator>(eastl::vector<FixedPointT<8u>, eastl::allocator>&, eastl::vector<FixedPointT<8u>, eastl::allocator>&)@plt>
    0x2085a8d: mov    rax,r14
    0x2085a90: add    rsp,0x20
    0x2085a94: pop    rbx
    0x2085a95: pop    r12
    0x2085a97: pop    r13
    0x2085a99: pop    r14
    0x2085a9b: pop    r15
    0x2085a9d: ret
    */
    throw "TODO: reconstruct 0x2085990";
}
// XP2 pending 0x20840e0
void GameCore::AI::DiplomaticActionHandler::Initialize(GameCore::PlayerTypes owner, GameCore::PlayerTypes opponent) {
    /* XP2 assembly
    0x20840e0: push   rbp
    0x20840e1: push   r15
    0x20840e3: push   r14
    0x20840e5: push   rbx
    0x20840e6: sub    rsp,0x18
    0x20840ea: mov    ebx,edx
    0x20840ec: mov    ebp,esi
    0x20840ee: mov    r14,rdi
    0x20840f1: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20840f6: mov    rdi,rax
    0x20840f9: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x20840fe: mov    rdi,rax
    0x2084101: call   1e46600 <GameCore::AI::GlobalAi::GetDiplomaticActionEvaluators()@plt>
    0x2084106: mov    QWORD PTR [r14+0x8],rax
    0x208410a: mov    DWORD PTR [r14+0x10],ebp
    0x208410e: mov    DWORD PTR [r14+0x14],ebx
    0x2084112: cmp    BYTE PTR [r14],0x0
    0x2084116: jne    2084179
    0x2084118: lea    rbx,[r14+0x48]
    0x208411c: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x2084121: mov    rdi,rax
    0x2084124: call   1dff620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::GetCount() const@plt>
    0x2084129: mov    ebp,eax
    0x208412b: lea    r15,[rsp+0x10]
    0x2084130: xor    esi,esi
    0x2084132: mov    rdi,r15
    0x2084135: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208413a: mov    rdi,rbx
    0x208413d: mov    esi,ebp
    0x208413f: mov    rdx,r15
    0x2084142: call   1f1e530 <eastl::vector<FixedPointT<8u>, eastl::allocator>::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x2084147: lea    rbx,[r14+0x68]
    0x208414b: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x2084150: mov    rdi,rax
    0x2084153: call   1dff620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::GetCount() const@plt>
    0x2084158: mov    ebp,eax
    0x208415a: lea    r15,[rsp+0x8]
    0x208415f: mov    esi,0x3e8
    0x2084164: mov    rdi,r15
    0x2084167: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208416c: mov    rdi,rbx
    0x208416f: mov    esi,ebp
    0x2084171: mov    rdx,r15
    0x2084174: call   1f1e530 <eastl::vector<FixedPointT<8u>, eastl::allocator>::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x2084179: lea    rbx,[r14+0x28]
    0x208417d: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x2084182: mov    rdi,rax
    0x2084185: call   1dff620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::GetCount() const@plt>
    0x208418a: mov    rdi,rbx
    0x208418d: mov    esi,eax
    0x208418f: call   1e18570 <eastl::vector<GameCore::AI::DiplomaticActionHandler::DesirabilityEvaluator, eastl::allocator>::resize(unsigned int)@plt>
    0x2084194: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x2084199: mov    rdi,rax
    0x208419c: call   1dff620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::GetCount() const@plt>
    0x20841a1: test   eax,eax
    0x20841a3: je     20841db
    0x20841a5: xor    ebp,ebp
    0x20841a7: nop    WORD PTR [rax+rax*1+0x0]
    0x20841b0: mov    rdi,rbx
    0x20841b3: mov    esi,ebp
    0x20841b5: call   1f05e20 <eastl::vector<GameCore::AI::DiplomaticActionHandler::DesirabilityEvaluator, eastl::allocator>::operator[](unsigned int)@plt>
    0x20841ba: mov    rdi,rax
    0x20841bd: mov    rsi,r14
    0x20841c0: mov    edx,ebp
    0x20841c2: call   1e3c6c0 <GameCore::AI::DiplomaticActionHandler::DesirabilityEvaluator::Initialize(GameCore::AI::DiplomaticActionHandler*, GameCore::AI::DiplomaticActions)@plt>
    0x20841c7: add    ebp,0x1
    0x20841ca: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x20841cf: mov    rdi,rax
    0x20841d2: call   1dff620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::GetCount() const@plt>
    0x20841d7: cmp    ebp,eax
    0x20841d9: jb     20841b0
    0x20841db: mov    BYTE PTR [r14],0x1
    0x20841df: add    rsp,0x18
    0x20841e3: pop    rbx
    0x20841e4: pop    r14
    0x20841e6: pop    r15
    0x20841e8: pop    rbp
    0x20841e9: ret
    */
    throw "TODO: reconstruct 0x20840e0";
}
// XP2 pending 0x206d990
bool GameCore::AI::DiplomaticActionHandler::IsInitialized() const {
    /* XP2 assembly
    0x206d990: cmp    DWORD PTR [rdi+0x10],0xffffffff
    0x206d994: je     206d99e
    0x206d996: cmp    DWORD PTR [rdi+0x14],0xffffffff
    0x206d99a: setne  al
    0x206d99d: ret
    0x206d99e: xor    eax,eax
    0x206d9a0: ret
    */
    throw "TODO: reconstruct 0x206d990";
}
// XP2 pending 0x206de30
GameCore::PlayerTypes GameCore::AI::DiplomaticActionHandler::GetOpponent() const {
    /* XP2 assembly
    0x206de30: mov    eax,DWORD PTR [rdi+0x14]
    0x206de33: ret
    */
    throw "TODO: reconstruct 0x206de30";
}
// XP2 pending 0x2085ab0
void GameCore::AI::DiplomaticActionHandler::Uninitialize() {
    /* XP2 assembly
    0x2085ab0: mov    BYTE PTR [rdi],0x0
    0x2085ab3: mov    QWORD PTR [rdi+0x8],0x0
    0x2085abb: mov    QWORD PTR [rdi+0x10],0xffffffffffffffff
    0x2085ac3: add    rdi,0x28
    0x2085ac7: jmp    1f19eb0 <eastl::vector<GameCore::AI::DiplomaticActionHandler::DesirabilityEvaluator, eastl::allocator>::clear()@plt>
    */
    throw "TODO: reconstruct 0x2085ab0";
}
// XP2 pending 0x2085ad0
void GameCore::AI::DiplomaticActionHandler::Execute(const uint32 nThreadID) {
    /* XP2 assembly
    0x2085ad0: push   r15
    0x2085ad2: push   r14
    0x2085ad4: push   r12
    0x2085ad6: push   rbx
    0x2085ad7: sub    rsp,0x28
    0x2085adb: mov    r15,rdi
    0x2085ade: mov    edi,DWORD PTR [r15+0x10]
    0x2085ae2: cmp    edi,0xffffffff
    0x2085ae5: je     2085bf1
    0x2085aeb: cmp    DWORD PTR [r15+0x14],0xffffffff
    0x2085af0: je     2085bf1
    0x2085af6: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2085afb: mov    r14,rax
    0x2085afe: mov    rdi,r14
    0x2085b01: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x2085b06: lea    rbx,[rsp+0x20]
    0x2085b0b: mov    rdi,rbx
    0x2085b0e: mov    rsi,rax
    0x2085b11: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x2085b16: mov    r8d,DWORD PTR [r15+0x14]
    0x2085b1a: lea    r12,[rsp+0x8]
    0x2085b1f: xor    edx,edx
    0x2085b21: mov    rdi,r12
    0x2085b24: mov    rsi,rbx
    0x2085b27: mov    rcx,r14
    0x2085b2a: call   1ebee00 <GameCore::AI::ValueManager::AllianceValue(FixedPointT<8u>, int, GameCore::Player::Instance const&, GameCore::PlayerTypes)@plt>
    0x2085b2f: lea    rdi,[r15+0x18]
    0x2085b33: mov    rsi,r12
    0x2085b36: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2085b3b: mov    rdi,r14
    0x2085b3e: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x2085b43: lea    rbx,[rsp+0x18]
    0x2085b48: mov    rdi,rbx
    0x2085b4b: mov    rsi,rax
    0x2085b4e: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x2085b53: mov    r8d,DWORD PTR [r15+0x14]
    0x2085b57: lea    r12,[rsp+0x8]
    0x2085b5c: xor    edx,edx
    0x2085b5e: mov    rdi,r12
    0x2085b61: mov    rsi,rbx
    0x2085b64: mov    rcx,r14
    0x2085b67: call   1e7f670 <GameCore::AI::ValueManager::WarValue(FixedPointT<8u>, int, GameCore::Player::Instance const&, GameCore::PlayerTypes)@plt>
    0x2085b6c: lea    rdi,[r15+0x1c]
    0x2085b70: mov    rsi,r12
    0x2085b73: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2085b78: mov    rdi,r14
    0x2085b7b: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x2085b80: lea    rbx,[rsp+0x10]
    0x2085b85: mov    rdi,rbx
    0x2085b88: mov    rsi,rax
    0x2085b8b: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x2085b90: mov    r8d,DWORD PTR [r15+0x14]
    0x2085b94: lea    r12,[rsp+0x8]
    0x2085b99: xor    edx,edx
    0x2085b9b: mov    rdi,r12
    0x2085b9e: mov    rsi,rbx
    0x2085ba1: mov    rcx,r14
    0x2085ba4: call   1fa0ef0 <GameCore::AI::ValueManager::WarCost(FixedPointT<8u>, int, GameCore::Player::Instance const&, GameCore::PlayerTypes)@plt>
    0x2085ba9: lea    rdi,[r15+0x20]
    0x2085bad: mov    rsi,r12
    0x2085bb0: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2085bb5: add    r15,0x28
    0x2085bb9: mov    rdi,r15
    0x2085bbc: call   1e45cb0 <eastl::vector<GameCore::AI::DiplomaticActionHandler::DesirabilityEvaluator, eastl::allocator>::begin()@plt>
    0x2085bc1: mov    rbx,rax
    0x2085bc4: mov    rdi,r15
    0x2085bc7: call   1f92880 <eastl::vector<GameCore::AI::DiplomaticActionHandler::DesirabilityEvaluator, eastl::allocator>::end()@plt>
    0x2085bcc: mov    r14,rax
    0x2085bcf: cmp    rbx,r14
    0x2085bd2: je     2085bf1
    0x2085bd4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2085be0: mov    rdi,rbx
    0x2085be3: call   1e7fa40 <GameCore::AI::DiplomaticActionHandler::DesirabilityEvaluator::Evaluate()@plt>
    0x2085be8: add    rbx,0x10
    0x2085bec: cmp    r14,rbx
    0x2085bef: jne    2085be0
    0x2085bf1: add    rsp,0x28
    0x2085bf5: pop    rbx
    0x2085bf6: pop    r12
    0x2085bf8: pop    r14
    0x2085bfa: pop    r15
    0x2085bfc: ret
    */
    throw "TODO: reconstruct 0x2085ad0";
}
// XP2 pending 0x2085cc0
void GameCore::AI::DiplomaticActionHandler::ChangeDesirability(GameCore::AI::DiplomaticActions action, GameCore::FixedPoint value) {
    /* XP2 assembly
    0x2085cc0: push   rbp
    0x2085cc1: push   r15
    0x2085cc3: push   r14
    0x2085cc5: push   rbx
    0x2085cc6: sub    rsp,0x58
    0x2085cca: mov    r14,rdx
    0x2085ccd: mov    ebp,esi
    0x2085ccf: mov    r15,rdi
    0x2085cd2: lea    rbx,[r15+0x48]
    0x2085cd6: mov    rdi,rbx
    0x2085cd9: call   1f9c750 <eastl::vector<FixedPointT<8u>, eastl::allocator>::size() const@plt>
    0x2085cde: test   ebp,ebp
    0x2085ce0: js     2085cfb
    0x2085ce2: cmp    eax,ebp
    0x2085ce4: jle    2085cfb
    0x2085ce6: mov    rdi,rbx
    0x2085ce9: mov    esi,ebp
    0x2085ceb: call   1ef5f30 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator[](unsigned int)@plt>
    0x2085cf0: mov    rdi,rax
    0x2085cf3: mov    rsi,r14
    0x2085cf6: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2085cfb: mov    rax,QWORD PTR [rip+0x1a865de]        # 3b0c2e0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR-0xf46ec>
    0x2085d02: cmp    DWORD PTR [rax],ebp
    0x2085d04: jne    2085eaa
    0x2085d0a: mov    rax,QWORD PTR [rip+0x1a8daff]        # 3b13810 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR-0xed1c0>
    0x2085d11: mov    ebx,DWORD PTR [rax]
    0x2085d13: lea    rbp,[rsp+0x50]
    0x2085d18: mov    rdi,rbp
    0x2085d1b: mov    rsi,r14
    0x2085d1e: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2085d23: mov    rdi,r15
    0x2085d26: mov    esi,ebx
    0x2085d28: mov    rdx,rbp
    0x2085d2b: call   1eaa820 <GameCore::AI::DiplomaticActionHandler::ChangeDesirability(GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x2085d30: mov    rax,QWORD PTR [rip+0x1a8e521]        # 3b14258 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_FORMAL_WAR-0xec77c>
    0x2085d37: mov    ebx,DWORD PTR [rax]
    0x2085d39: lea    rbp,[rsp+0x48]
    0x2085d3e: mov    rdi,rbp
    0x2085d41: mov    rsi,r14
    0x2085d44: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2085d49: mov    rdi,r15
    0x2085d4c: mov    esi,ebx
    0x2085d4e: mov    rdx,rbp
    0x2085d51: call   1eaa820 <GameCore::AI::DiplomaticActionHandler::ChangeDesirability(GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x2085d56: mov    rax,QWORD PTR [rip+0x1a89d93]        # 3b0faf0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_HOLY_WAR-0xf0ee8>
    0x2085d5d: mov    ebx,DWORD PTR [rax]
    0x2085d5f: lea    rbp,[rsp+0x40]
    0x2085d64: mov    rdi,rbp
    0x2085d67: mov    rsi,r14
    0x2085d6a: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2085d6f: mov    rdi,r15
    0x2085d72: mov    esi,ebx
    0x2085d74: mov    rdx,rbp
    0x2085d77: call   1eaa820 <GameCore::AI::DiplomaticActionHandler::ChangeDesirability(GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x2085d7c: mov    rax,QWORD PTR [rip+0x1a9c0ed]        # 3b21e70 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR-0xdeb6c>
    0x2085d83: mov    ebx,DWORD PTR [rax]
    0x2085d85: lea    rbp,[rsp+0x38]
    0x2085d8a: mov    rdi,rbp
    0x2085d8d: mov    rsi,r14
    0x2085d90: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2085d95: mov    rdi,r15
    0x2085d98: mov    esi,ebx
    0x2085d9a: mov    rdx,rbp
    0x2085d9d: call   1eaa820 <GameCore::AI::DiplomaticActionHandler::ChangeDesirability(GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x2085da2: mov    rax,QWORD PTR [rip+0x1a93627]        # 3b193d0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR-0xe7610>
    0x2085da9: mov    ebx,DWORD PTR [rax]
    0x2085dab: lea    rbp,[rsp+0x30]
    0x2085db0: mov    rdi,rbp
    0x2085db3: mov    rsi,r14
    0x2085db6: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2085dbb: mov    rdi,r15
    0x2085dbe: mov    esi,ebx
    0x2085dc0: mov    rdx,rbp
    0x2085dc3: call   1eaa820 <GameCore::AI::DiplomaticActionHandler::ChangeDesirability(GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x2085dc8: mov    rax,QWORD PTR [rip+0x1a84fe9]        # 3b0adb8 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR-0xf5c2c>
    0x2085dcf: mov    ebx,DWORD PTR [rax]
    0x2085dd1: lea    rbp,[rsp+0x28]
    0x2085dd6: mov    rdi,rbp
    0x2085dd9: mov    rsi,r14
    0x2085ddc: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2085de1: mov    rdi,r15
    0x2085de4: mov    esi,ebx
    0x2085de6: mov    rdx,rbp
    0x2085de9: call   1eaa820 <GameCore::AI::DiplomaticActionHandler::ChangeDesirability(GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x2085dee: mov    rax,QWORD PTR [rip+0x1a8ae03]        # 3b10bf8 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR-0xefdf0>
    0x2085df5: mov    ebx,DWORD PTR [rax]
    0x2085df7: lea    rbp,[rsp+0x20]
    0x2085dfc: mov    rdi,rbp
    0x2085dff: mov    rsi,r14
    0x2085e02: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2085e07: mov    rdi,r15
    0x2085e0a: mov    esi,ebx
    0x2085e0c: mov    rdx,rbp
    0x2085e0f: call   1eaa820 <GameCore::AI::DiplomaticActionHandler::ChangeDesirability(GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x2085e14: mov    rax,QWORD PTR [rip+0x1a80a6d]        # 3b06888 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_WAR_MINOR_CIV-0xfa140>
    0x2085e1b: mov    ebx,DWORD PTR [rax]
    0x2085e1d: lea    rbp,[rsp+0x18]
    0x2085e22: mov    rdi,rbp
    0x2085e25: mov    rsi,r14
    0x2085e28: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2085e2d: mov    rdi,r15
    0x2085e30: mov    esi,ebx
    0x2085e32: mov    rdx,rbp
    0x2085e35: call   1eaa820 <GameCore::AI::DiplomaticActionHandler::ChangeDesirability(GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x2085e3a: mov    rax,QWORD PTR [rip+0x1a80e5f]        # 3b06ca0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR-0xf9d4c>
    0x2085e41: mov    ebx,DWORD PTR [rax]
    0x2085e43: lea    rbp,[rsp+0x10]
    0x2085e48: mov    rdi,rbp
    0x2085e4b: mov    rsi,r14
    0x2085e4e: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2085e53: mov    rdi,r15
    0x2085e56: mov    esi,ebx
    0x2085e58: mov    rdx,rbp
    0x2085e5b: call   1eaa820 <GameCore::AI::DiplomaticActionHandler::ChangeDesirability(GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x2085e60: mov    rax,QWORD PTR [rip+0x1a9b339]        # 3b211a0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION-0xdf850>
    0x2085e67: mov    ebx,DWORD PTR [rax]
    0x2085e69: lea    rbp,[rsp+0x8]
    0x2085e6e: mov    rdi,rbp
    0x2085e71: mov    rsi,r14
    0x2085e74: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2085e79: mov    rdi,r15
    0x2085e7c: mov    esi,ebx
    0x2085e7e: mov    rdx,rbp
    0x2085e81: call   1eaa820 <GameCore::AI::DiplomaticActionHandler::ChangeDesirability(GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x2085e86: mov    rax,QWORD PTR [rip+0x1a966d3]        # 3b1c560 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR-0xe4494>
    0x2085e8d: mov    ebx,DWORD PTR [rax]
    0x2085e8f: mov    rbp,rsp
    0x2085e92: mov    rdi,rbp
    0x2085e95: mov    rsi,r14
    0x2085e98: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2085e9d: mov    rdi,r15
    0x2085ea0: mov    esi,ebx
    0x2085ea2: mov    rdx,rbp
    0x2085ea5: call   1eaa820 <GameCore::AI::DiplomaticActionHandler::ChangeDesirability(GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x2085eaa: add    rsp,0x58
    0x2085eae: pop    rbx
    0x2085eaf: pop    r14
    0x2085eb1: pop    r15
    0x2085eb3: pop    rbp
    0x2085eb4: ret
    */
    throw "TODO: reconstruct 0x2085cc0";
}
// XP2 pending 0x2085ec0
void GameCore::AI::DiplomaticActionHandler::ChangeCost(GameCore::AI::DiplomaticActions action, GameCore::FixedPoint value) {
    /* XP2 assembly
    0x2085ec0: push   rbp
    0x2085ec1: push   r15
    0x2085ec3: push   r14
    0x2085ec5: push   rbx
    0x2085ec6: sub    rsp,0x58
    0x2085eca: mov    r14,rdx
    0x2085ecd: mov    ebp,esi
    0x2085ecf: mov    r15,rdi
    0x2085ed2: lea    rbx,[r15+0x68]
    0x2085ed6: mov    rdi,rbx
    0x2085ed9: call   1f9c750 <eastl::vector<FixedPointT<8u>, eastl::allocator>::size() const@plt>
    0x2085ede: test   ebp,ebp
    0x2085ee0: js     2085efb
    0x2085ee2: cmp    eax,ebp
    0x2085ee4: jle    2085efb
    0x2085ee6: mov    rdi,rbx
    0x2085ee9: mov    esi,ebp
    0x2085eeb: call   1ef5f30 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator[](unsigned int)@plt>
    0x2085ef0: mov    rdi,rax
    0x2085ef3: mov    rsi,r14
    0x2085ef6: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2085efb: mov    rax,QWORD PTR [rip+0x1a863de]        # 3b0c2e0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR-0xf46ec>
    0x2085f02: cmp    DWORD PTR [rax],ebp
    0x2085f04: jne    20860aa
    0x2085f0a: mov    rax,QWORD PTR [rip+0x1a8d8ff]        # 3b13810 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR-0xed1c0>
    0x2085f11: mov    ebx,DWORD PTR [rax]
    0x2085f13: lea    rbp,[rsp+0x50]
    0x2085f18: mov    rdi,rbp
    0x2085f1b: mov    rsi,r14
    0x2085f1e: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2085f23: mov    rdi,r15
    0x2085f26: mov    esi,ebx
    0x2085f28: mov    rdx,rbp
    0x2085f2b: call   1f582b0 <GameCore::AI::DiplomaticActionHandler::ChangeCost(GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x2085f30: mov    rax,QWORD PTR [rip+0x1a8e321]        # 3b14258 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_FORMAL_WAR-0xec77c>
    0x2085f37: mov    ebx,DWORD PTR [rax]
    0x2085f39: lea    rbp,[rsp+0x48]
    0x2085f3e: mov    rdi,rbp
    0x2085f41: mov    rsi,r14
    0x2085f44: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2085f49: mov    rdi,r15
    0x2085f4c: mov    esi,ebx
    0x2085f4e: mov    rdx,rbp
    0x2085f51: call   1f582b0 <GameCore::AI::DiplomaticActionHandler::ChangeCost(GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x2085f56: mov    rax,QWORD PTR [rip+0x1a89b93]        # 3b0faf0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_HOLY_WAR-0xf0ee8>
    0x2085f5d: mov    ebx,DWORD PTR [rax]
    0x2085f5f: lea    rbp,[rsp+0x40]
    0x2085f64: mov    rdi,rbp
    0x2085f67: mov    rsi,r14
    0x2085f6a: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2085f6f: mov    rdi,r15
    0x2085f72: mov    esi,ebx
    0x2085f74: mov    rdx,rbp
    0x2085f77: call   1f582b0 <GameCore::AI::DiplomaticActionHandler::ChangeCost(GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x2085f7c: mov    rax,QWORD PTR [rip+0x1a9beed]        # 3b21e70 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR-0xdeb6c>
    0x2085f83: mov    ebx,DWORD PTR [rax]
    0x2085f85: lea    rbp,[rsp+0x38]
    0x2085f8a: mov    rdi,rbp
    0x2085f8d: mov    rsi,r14
    0x2085f90: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2085f95: mov    rdi,r15
    0x2085f98: mov    esi,ebx
    0x2085f9a: mov    rdx,rbp
    0x2085f9d: call   1f582b0 <GameCore::AI::DiplomaticActionHandler::ChangeCost(GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x2085fa2: mov    rax,QWORD PTR [rip+0x1a93427]        # 3b193d0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR-0xe7610>
    0x2085fa9: mov    ebx,DWORD PTR [rax]
    0x2085fab: lea    rbp,[rsp+0x30]
    0x2085fb0: mov    rdi,rbp
    0x2085fb3: mov    rsi,r14
    0x2085fb6: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2085fbb: mov    rdi,r15
    0x2085fbe: mov    esi,ebx
    0x2085fc0: mov    rdx,rbp
    0x2085fc3: call   1f582b0 <GameCore::AI::DiplomaticActionHandler::ChangeCost(GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x2085fc8: mov    rax,QWORD PTR [rip+0x1a84de9]        # 3b0adb8 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR-0xf5c2c>
    0x2085fcf: mov    ebx,DWORD PTR [rax]
    0x2085fd1: lea    rbp,[rsp+0x28]
    0x2085fd6: mov    rdi,rbp
    0x2085fd9: mov    rsi,r14
    0x2085fdc: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2085fe1: mov    rdi,r15
    0x2085fe4: mov    esi,ebx
    0x2085fe6: mov    rdx,rbp
    0x2085fe9: call   1f582b0 <GameCore::AI::DiplomaticActionHandler::ChangeCost(GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x2085fee: mov    rax,QWORD PTR [rip+0x1a8ac03]        # 3b10bf8 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR-0xefdf0>
    0x2085ff5: mov    ebx,DWORD PTR [rax]
    0x2085ff7: lea    rbp,[rsp+0x20]
    0x2085ffc: mov    rdi,rbp
    0x2085fff: mov    rsi,r14
    0x2086002: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2086007: mov    rdi,r15
    0x208600a: mov    esi,ebx
    0x208600c: mov    rdx,rbp
    0x208600f: call   1f582b0 <GameCore::AI::DiplomaticActionHandler::ChangeCost(GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x2086014: mov    rax,QWORD PTR [rip+0x1a8086d]        # 3b06888 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_WAR_MINOR_CIV-0xfa140>
    0x208601b: mov    ebx,DWORD PTR [rax]
    0x208601d: lea    rbp,[rsp+0x18]
    0x2086022: mov    rdi,rbp
    0x2086025: mov    rsi,r14
    0x2086028: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x208602d: mov    rdi,r15
    0x2086030: mov    esi,ebx
    0x2086032: mov    rdx,rbp
    0x2086035: call   1f582b0 <GameCore::AI::DiplomaticActionHandler::ChangeCost(GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x208603a: mov    rax,QWORD PTR [rip+0x1a80c5f]        # 3b06ca0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR-0xf9d4c>
    0x2086041: mov    ebx,DWORD PTR [rax]
    0x2086043: lea    rbp,[rsp+0x10]
    0x2086048: mov    rdi,rbp
    0x208604b: mov    rsi,r14
    0x208604e: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2086053: mov    rdi,r15
    0x2086056: mov    esi,ebx
    0x2086058: mov    rdx,rbp
    0x208605b: call   1f582b0 <GameCore::AI::DiplomaticActionHandler::ChangeCost(GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x2086060: mov    rax,QWORD PTR [rip+0x1a9b139]        # 3b211a0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION-0xdf850>
    0x2086067: mov    ebx,DWORD PTR [rax]
    0x2086069: lea    rbp,[rsp+0x8]
    0x208606e: mov    rdi,rbp
    0x2086071: mov    rsi,r14
    0x2086074: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2086079: mov    rdi,r15
    0x208607c: mov    esi,ebx
    0x208607e: mov    rdx,rbp
    0x2086081: call   1f582b0 <GameCore::AI::DiplomaticActionHandler::ChangeCost(GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x2086086: mov    rax,QWORD PTR [rip+0x1a964d3]        # 3b1c560 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR-0xe4494>
    0x208608d: mov    ebx,DWORD PTR [rax]
    0x208608f: mov    rbp,rsp
    0x2086092: mov    rdi,rbp
    0x2086095: mov    rsi,r14
    0x2086098: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x208609d: mov    rdi,r15
    0x20860a0: mov    esi,ebx
    0x20860a2: mov    rdx,rbp
    0x20860a5: call   1f582b0 <GameCore::AI::DiplomaticActionHandler::ChangeCost(GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x20860aa: add    rsp,0x58
    0x20860ae: pop    rbx
    0x20860af: pop    r14
    0x20860b1: pop    r15
    0x20860b3: pop    rbp
    0x20860b4: ret
    */
    throw "TODO: reconstruct 0x2085ec0";
}
// XP2 pending 0x20860c0
GameCore::FixedPoint GameCore::AI::DiplomaticActionHandler::Desirability(GameCore::AI::DiplomaticActions action, int * dealInfo, uint * secondParam, GameCore::AI::DealDirection direction) const {
    /* XP2 assembly
    0x20860c0: push   rbp
    0x20860c1: push   r15
    0x20860c3: push   r14
    0x20860c5: push   r13
    0x20860c7: push   r12
    0x20860c9: push   rbx
    0x20860ca: sub    rsp,0x18
    0x20860ce: mov    r14d,r9d
    0x20860d1: mov    r12,r8
    0x20860d4: mov    r13,rcx
    0x20860d7: mov    ebp,edx
    0x20860d9: mov    rbx,rsi
    0x20860dc: mov    r15,rdi
    0x20860df: mov    rdi,rbx
    0x20860e2: call   1f38210 <GameCore::AI::DiplomaticActionHandler::IsInitialized() const@plt>
    0x20860e7: test   al,al
    0x20860e9: je     208611a
    0x20860eb: mov    rdi,QWORD PTR [rbx+0x8]
    0x20860ef: mov    esi,ebp
    0x20860f1: call   1e924d0 <GameCore::AI::DiplomaticActionEvaluators::MustReevaluate(GameCore::AI::DiplomaticActions) const@plt>
    0x20860f6: cmp    ebp,0xffffffff
    0x20860f9: je     2086126
    0x20860fb: test   al,al
    0x20860fd: jne    2086126
    0x20860ff: add    rbx,0x48
    0x2086103: mov    rdi,rbx
    0x2086106: mov    esi,ebp
    0x2086108: call   1f2c560 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator[](unsigned int) const@plt>
    0x208610d: mov    rdi,r15
    0x2086110: mov    rsi,rax
    0x2086113: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2086118: jmp    2086181
    0x208611a: xor    esi,esi
    0x208611c: mov    rdi,r15
    0x208611f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2086124: jmp    2086181
    0x2086126: mov    edi,DWORD PTR [rbx+0x10]
    0x2086129: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x208612e: mov    QWORD PTR [rsp+0x10],rax
    0x2086133: mov    edi,DWORD PTR [rbx+0x14]
    0x2086136: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x208613b: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x2086143: test   r13,r13
    0x2086146: lea    r9,[rsp+0xc]
    0x208614b: cmovne r9,r13
    0x208614f: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x2086157: test   r12,r12
    0x208615a: lea    r10,[rsp+0x8]
    0x208615f: cmovne r10,r12
    0x2086163: mov    rsi,QWORD PTR [rbx+0x8]
    0x2086167: mov    rdi,r15
    0x208616a: mov    edx,ebp
    0x208616c: mov    rcx,QWORD PTR [rsp+0x10]
    0x2086171: mov    r8,rax
    0x2086174: push   r14
    0x2086176: push   r10
    0x2086178: call   1f79190 <GameCore::AI::DiplomaticActionEvaluators::EvaluateDeal(GameCore::AI::DiplomaticActions, GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection) const@plt>
    0x208617d: add    rsp,0x10
    0x2086181: mov    rax,r15
    0x2086184: add    rsp,0x18
    0x2086188: pop    rbx
    0x2086189: pop    r12
    0x208618b: pop    r13
    0x208618d: pop    r14
    0x208618f: pop    r15
    0x2086191: pop    rbp
    0x2086192: ret
    */
    throw "TODO: reconstruct 0x20860c0";
}
// XP2 pending 0x20861a0
GameCore::FixedPoint GameCore::AI::DiplomaticActionHandler::Cost(GameCore::AI::DiplomaticActions action, int * dealInfo, uint * secondParam, GameCore::AI::DealDirection direction) const {
    /* XP2 assembly
    0x20861a0: push   rbp
    0x20861a1: push   r15
    0x20861a3: push   r14
    0x20861a5: push   r13
    0x20861a7: push   r12
    0x20861a9: push   rbx
    0x20861aa: sub    rsp,0x18
    0x20861ae: mov    r14d,r9d
    0x20861b1: mov    r12,r8
    0x20861b4: mov    r13,rcx
    0x20861b7: mov    ebp,edx
    0x20861b9: mov    rbx,rsi
    0x20861bc: mov    r15,rdi
    0x20861bf: mov    rdi,rbx
    0x20861c2: call   1f38210 <GameCore::AI::DiplomaticActionHandler::IsInitialized() const@plt>
    0x20861c7: test   al,al
    0x20861c9: je     20861fa
    0x20861cb: mov    rdi,QWORD PTR [rbx+0x8]
    0x20861cf: mov    esi,ebp
    0x20861d1: call   1e924d0 <GameCore::AI::DiplomaticActionEvaluators::MustReevaluate(GameCore::AI::DiplomaticActions) const@plt>
    0x20861d6: cmp    ebp,0xffffffff
    0x20861d9: je     2086206
    0x20861db: test   al,al
    0x20861dd: jne    2086206
    0x20861df: add    rbx,0x68
    0x20861e3: mov    rdi,rbx
    0x20861e6: mov    esi,ebp
    0x20861e8: call   1f2c560 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator[](unsigned int) const@plt>
    0x20861ed: mov    rdi,r15
    0x20861f0: mov    rsi,rax
    0x20861f3: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20861f8: jmp    2086261
    0x20861fa: xor    esi,esi
    0x20861fc: mov    rdi,r15
    0x20861ff: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2086204: jmp    2086261
    0x2086206: mov    edi,DWORD PTR [rbx+0x10]
    0x2086209: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x208620e: mov    QWORD PTR [rsp+0x10],rax
    0x2086213: mov    edi,DWORD PTR [rbx+0x14]
    0x2086216: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x208621b: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x2086223: test   r13,r13
    0x2086226: lea    r9,[rsp+0xc]
    0x208622b: cmovne r9,r13
    0x208622f: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x2086237: test   r12,r12
    0x208623a: lea    r10,[rsp+0x8]
    0x208623f: cmovne r10,r12
    0x2086243: mov    rsi,QWORD PTR [rbx+0x8]
    0x2086247: mov    rdi,r15
    0x208624a: mov    edx,ebp
    0x208624c: mov    rcx,QWORD PTR [rsp+0x10]
    0x2086251: mov    r8,rax
    0x2086254: push   r14
    0x2086256: push   r10
    0x2086258: call   1f79190 <GameCore::AI::DiplomaticActionEvaluators::EvaluateDeal(GameCore::AI::DiplomaticActions, GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection) const@plt>
    0x208625d: add    rsp,0x10
    0x2086261: mov    rax,r15
    0x2086264: add    rsp,0x18
    0x2086268: pop    rbx
    0x2086269: pop    r12
    0x208626b: pop    r13
    0x208626d: pop    r14
    0x208626f: pop    r15
    0x2086271: pop    rbp
    0x2086272: ret
    */
    throw "TODO: reconstruct 0x20861a0";
}
// XP2 pending 0x206f960
void GameCore::AI::DiplomaticActionHandler::ClearAction(GameCore::AI::DiplomaticActions action) {
    /* XP2 assembly
    0x206f960: push   rbp
    0x206f961: push   rbx
    0x206f962: push   rax
    0x206f963: mov    ebp,esi
    0x206f965: mov    rbx,rdi
    0x206f968: lea    rdi,[rbx+0x48]
    0x206f96c: call   1ef5f30 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator[](unsigned int)@plt>
    0x206f971: xor    esi,esi
    0x206f973: mov    rdi,rax
    0x206f976: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x206f97b: add    rbx,0x68
    0x206f97f: mov    rdi,rbx
    0x206f982: mov    esi,ebp
    0x206f984: call   1ef5f30 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator[](unsigned int)@plt>
    0x206f989: xor    esi,esi
    0x206f98b: mov    rdi,rax
    0x206f98e: add    rsp,0x8
    0x206f992: pop    rbx
    0x206f993: pop    rbp
    0x206f994: jmp    1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    */
    throw "TODO: reconstruct 0x206f960";
}
// XP2 pending 0x2086280
bool GameCore::AI::DiplomaticActionHandler::IsReady(GameCore::AI::DiplomaticActions action, bool isPrepped) const {
    /* XP2 assembly
    0x2086280: push   rbp
    0x2086281: push   r15
    0x2086283: push   r14
    0x2086285: push   r12
    0x2086287: push   rbx
    0x2086288: mov    r14d,edx
    0x208628b: mov    ebx,esi
    0x208628d: mov    rbp,rdi
    0x2086290: call   1f38210 <GameCore::AI::DiplomaticActionHandler::IsInitialized() const@plt>
    0x2086295: test   al,al
    0x2086297: je     20862c8
    0x2086299: mov    edi,DWORD PTR [rbp+0x10]
    0x208629c: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20862a1: mov    r15,rax
    0x20862a4: mov    edi,DWORD PTR [rbp+0x14]
    0x20862a7: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20862ac: mov    r12,rax
    0x20862af: mov    rdi,r15
    0x20862b2: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x20862b7: mov    esi,DWORD PTR [rbp+0x14]
    0x20862ba: mov    rdi,rax
    0x20862bd: mov    edx,ebx
    0x20862bf: call   1e20400 <GameCore::AI::Diplomatic::GetPartnerActionClosed(GameCore::PlayerTypes, GameCore::AI::DiplomaticActions) const@plt>
    0x20862c4: test   al,al
    0x20862c6: je     20862d3
    0x20862c8: xor    eax,eax
    0x20862ca: pop    rbx
    0x20862cb: pop    r12
    0x20862cd: pop    r14
    0x20862cf: pop    r15
    0x20862d1: pop    rbp
    0x20862d2: ret
    0x20862d3: mov    rdi,QWORD PTR [rbp+0x8]
    0x20862d7: movzx  r8d,r14b
    0x20862db: mov    esi,ebx
    0x20862dd: mov    rdx,r15
    0x20862e0: mov    rcx,r12
    0x20862e3: pop    rbx
    0x20862e4: pop    r12
    0x20862e6: pop    r14
    0x20862e8: pop    r15
    0x20862ea: pop    rbp
    0x20862eb: jmp    1f24100 <GameCore::AI::DiplomaticActionEvaluators::IsReady(GameCore::AI::DiplomaticActions, GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool) const@plt>
    */
    throw "TODO: reconstruct 0x2086280";
}
// XP2 pending 0x20862f0
void GameCore::AI::DiplomaticActionHandler::PrepareForAction(GameCore::AI::DiplomaticActions action) {
    /* XP2 assembly
    0x20862f0: push   rbp
    0x20862f1: push   r14
    0x20862f3: push   rbx
    0x20862f4: mov    ebp,esi
    0x20862f6: mov    rbx,rdi
    0x20862f9: call   1f38210 <GameCore::AI::DiplomaticActionHandler::IsInitialized() const@plt>
    0x20862fe: test   al,al
    0x2086300: je     208632a
    0x2086302: mov    edi,DWORD PTR [rbx+0x10]
    0x2086305: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x208630a: mov    r14,rax
    0x208630d: mov    edi,DWORD PTR [rbx+0x14]
    0x2086310: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2086315: mov    rdi,QWORD PTR [rbx+0x8]
    0x2086319: mov    esi,ebp
    0x208631b: mov    rdx,r14
    0x208631e: mov    rcx,rax
    0x2086321: pop    rbx
    0x2086322: pop    r14
    0x2086324: pop    rbp
    0x2086325: jmp    1e74b60 <GameCore::AI::DiplomaticActionEvaluators::PrepareForAction(GameCore::AI::DiplomaticActions, GameCore::Player::Instance&, GameCore::Player::Instance const&)@plt>
    0x208632a: pop    rbx
    0x208632b: pop    r14
    0x208632d: pop    rbp
    0x208632e: ret
    */
    throw "TODO: reconstruct 0x20862f0";
}
// XP2 pending 0x2086330
void GameCore::AI::DiplomaticActionHandler::TakeAction(GameCore::AI::DiplomaticActions action) {
    /* XP2 assembly
    0x2086330: push   rbp
    0x2086331: push   r14
    0x2086333: push   rbx
    0x2086334: mov    ebp,esi
    0x2086336: mov    rbx,rdi
    0x2086339: call   1f38210 <GameCore::AI::DiplomaticActionHandler::IsInitialized() const@plt>
    0x208633e: test   al,al
    0x2086340: je     208636a
    0x2086342: mov    edi,DWORD PTR [rbx+0x10]
    0x2086345: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x208634a: mov    r14,rax
    0x208634d: mov    edi,DWORD PTR [rbx+0x14]
    0x2086350: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2086355: mov    rdi,QWORD PTR [rbx+0x8]
    0x2086359: mov    esi,ebp
    0x208635b: mov    rdx,r14
    0x208635e: mov    rcx,rax
    0x2086361: pop    rbx
    0x2086362: pop    r14
    0x2086364: pop    rbp
    0x2086365: jmp    1e5cc20 <GameCore::AI::DiplomaticActionEvaluators::TakeAction(GameCore::AI::DiplomaticActions, GameCore::Player::Instance&, GameCore::Player::Instance const&)@plt>
    0x208636a: pop    rbx
    0x208636b: pop    r14
    0x208636d: pop    rbp
    0x208636e: ret
    */
    throw "TODO: reconstruct 0x2086330";
}
// XP2 pending 0x208eb90
GameCore::FixedPoint GameCore::AI::DiplomaticActionHandler::GetAllianceValue() const {
    /* XP2 assembly
    0x208eb90: push   rbx
    0x208eb91: mov    rbx,rdi
    0x208eb94: add    rsi,0x18
    0x208eb98: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x208eb9d: mov    rax,rbx
    0x208eba0: pop    rbx
    0x208eba1: ret
    */
    throw "TODO: reconstruct 0x208eb90";
}
// XP2 pending 0x208e8f0
GameCore::FixedPoint GameCore::AI::DiplomaticActionHandler::GetWarValue() const {
    /* XP2 assembly
    0x208e8f0: push   rbx
    0x208e8f1: mov    rbx,rdi
    0x208e8f4: add    rsi,0x1c
    0x208e8f8: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x208e8fd: mov    rax,rbx
    0x208e900: pop    rbx
    0x208e901: ret
    */
    throw "TODO: reconstruct 0x208e8f0";
}
// XP2 pending 0x208e910
GameCore::FixedPoint GameCore::AI::DiplomaticActionHandler::GetWarCost() const {
    /* XP2 assembly
    0x208e910: push   rbx
    0x208e911: mov    rbx,rdi
    0x208e914: add    rsi,0x20
    0x208e918: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x208e91d: mov    rax,rbx
    0x208e920: pop    rbx
    0x208e921: ret
    */
    throw "TODO: reconstruct 0x208e910";
}
// XP2 pending 0x2084330
AutoVariableString GameCore::AI::DiplomaticActionHandler::toString() const {
    /* XP2 assembly
    0x2084330: push   rbp
    0x2084331: push   r15
    0x2084333: push   r14
    0x2084335: push   r12
    0x2084337: push   rbx
    0x2084338: sub    rsp,0x10
    0x208433c: mov    rbx,rsi
    0x208433f: mov    r14,rdi
    0x2084342: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2084347: mov    esi,0x80
    0x208434c: mov    rdi,r14
    0x208434f: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2084354: mov    r15d,DWORD PTR [rbx+0x10]
    0x2084358: mov    r12d,DWORD PTR [rbx+0x14]
    0x208435c: movzx  ebp,BYTE PTR [rbx]
    0x208435f: lea    rdi,[rbx+0x18]
    0x2084363: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2084368: cvtss2sd xmm0,xmm0
    0x208436c: movsd  QWORD PTR [rsp+0x8],xmm0
    0x2084372: lea    rdi,[rbx+0x1c]
    0x2084376: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x208437b: cvtss2sd xmm0,xmm0
    0x208437f: movsd  QWORD PTR [rsp],xmm0
    0x2084384: lea    rdi,[rbx+0x20]
    0x2084388: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x208438d: cvtss2sd xmm2,xmm0
    0x2084391: lea    rsi,[rip+0xd81fd3]        # 2e0636b <typeinfo name for GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::PlayerTypes, int, int>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::PlayerTypes, int, int))::{lambda(GameCore::PlayerTypes, int, int)#1}+0x7b>
    0x2084398: mov    al,0x3
    0x208439a: mov    rdi,r14
    0x208439d: mov    edx,r15d
    0x20843a0: mov    ecx,r12d
    0x20843a3: mov    r8d,ebp
    0x20843a6: movsd  xmm0,QWORD PTR [rsp+0x8]
    0x20843ac: movsd  xmm1,QWORD PTR [rsp]
    0x20843b1: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x20843b6: lea    rsi,[rbx+0x48]
    0x20843ba: mov    rdi,r14
    0x20843bd: call   1fad7e0 <AutoVariableString& operator<< <FixedPointT<8u>, eastl::allocator>(AutoVariableString&, eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x20843c2: lea    rsi,[rip+0xd81ffa]        # 2e063c3 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::PlayerTypes, int, int>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::PlayerTypes, int, int))::{lambda(GameCore::PlayerTypes, int, int)#1}+0xd3>
    0x20843c9: mov    rdi,r14
    0x20843cc: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x20843d1: add    rbx,0x68
    0x20843d5: mov    rdi,r14
    0x20843d8: mov    rsi,rbx
    0x20843db: call   1fad7e0 <AutoVariableString& operator<< <FixedPointT<8u>, eastl::allocator>(AutoVariableString&, eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x20843e0: mov    rax,r14
    0x20843e3: add    rsp,0x10
    0x20843e7: pop    rbx
    0x20843e8: pop    r12
    0x20843ea: pop    r14
    0x20843ec: pop    r15
    0x20843ee: pop    rbp
    0x20843ef: ret
    0x20843f0: mov    rbx,rax
    0x20843f3: mov    rdi,r14
    0x20843f6: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20843fb: mov    rdi,rbx
    0x20843fe: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2084330";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::DiplomaticActionHandler::DesirabilityEvaluator
// XP2 pending 0x2086370
GameCore::AI::DiplomaticActionHandler::DesirabilityEvaluator::DesirabilityEvaluator() {
    /* XP2 assembly
    0x2086370: mov    QWORD PTR [rdi],0x0
    0x2086377: mov    DWORD PTR [rdi+0x8],0xffffffff
    0x208637e: ret
    */
    throw "TODO: reconstruct 0x2086370";
}
// XP2 pending 0x2085aa0
void GameCore::AI::DiplomaticActionHandler::DesirabilityEvaluator::Initialize(GameCore::AI::DiplomaticActionHandler * parent, GameCore::AI::DiplomaticActions action) {
    /* XP2 assembly
    0x2085aa0: mov    QWORD PTR [rdi],rsi
    0x2085aa3: mov    DWORD PTR [rdi+0x8],edx
    0x2085aa6: ret
    */
    throw "TODO: reconstruct 0x2085aa0";
}
// XP2 pending 0x2085c00
void GameCore::AI::DiplomaticActionHandler::DesirabilityEvaluator::Evaluate() {
    /* XP2 assembly
    0x2085c00: push   r15
    0x2085c02: push   r14
    0x2085c04: push   r13
    0x2085c06: push   r12
    0x2085c08: push   rbx
    0x2085c09: sub    rsp,0x10
    0x2085c0d: mov    rbx,rdi
    0x2085c10: mov    rax,QWORD PTR [rbx]
    0x2085c13: mov    edi,DWORD PTR [rax+0x10]
    0x2085c16: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2085c1b: mov    r14,rax
    0x2085c1e: mov    rax,QWORD PTR [rbx]
    0x2085c21: mov    edi,DWORD PTR [rax+0x14]
    0x2085c24: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2085c29: mov    r15,rax
    0x2085c2c: mov    rdi,r14
    0x2085c2f: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x2085c34: mov    r12,rax
    0x2085c37: mov    rax,QWORD PTR [rbx]
    0x2085c3a: mov    rsi,QWORD PTR [rax+0x8]
    0x2085c3e: mov    edx,DWORD PTR [rbx+0x8]
    0x2085c41: lea    r13,[rsp+0x8]
    0x2085c46: mov    rdi,r13
    0x2085c49: mov    rcx,r14
    0x2085c4c: mov    r8,r15
    0x2085c4f: mov    r9,r12
    0x2085c52: call   1fac4f0 <GameCore::AI::DiplomaticActionEvaluators::Cost(GameCore::AI::DiplomaticActions, GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*) const@plt>
    0x2085c57: mov    rdi,QWORD PTR [rbx]
    0x2085c5a: add    rdi,0x68
    0x2085c5e: mov    esi,DWORD PTR [rbx+0x8]
    0x2085c61: call   1ef5f30 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator[](unsigned int)@plt>
    0x2085c66: mov    rdi,rax
    0x2085c69: mov    rsi,r13
    0x2085c6c: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2085c71: mov    rax,QWORD PTR [rbx]
    0x2085c74: mov    rsi,QWORD PTR [rax+0x8]
    0x2085c78: mov    edx,DWORD PTR [rbx+0x8]
    0x2085c7b: mov    r13,rsp
    0x2085c7e: mov    rdi,r13
    0x2085c81: mov    rcx,r14
    0x2085c84: mov    r8,r15
    0x2085c87: mov    r9,r12
    0x2085c8a: call   1e74dd0 <GameCore::AI::DiplomaticActionEvaluators::Desirability(GameCore::AI::DiplomaticActions, GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*) const@plt>
    0x2085c8f: mov    rdi,QWORD PTR [rbx]
    0x2085c92: add    rdi,0x48
    0x2085c96: mov    esi,DWORD PTR [rbx+0x8]
    0x2085c99: call   1ef5f30 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator[](unsigned int)@plt>
    0x2085c9e: mov    rdi,rax
    0x2085ca1: mov    rsi,r13
    0x2085ca4: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2085ca9: add    rsp,0x10
    0x2085cad: pop    rbx
    0x2085cae: pop    r12
    0x2085cb0: pop    r13
    0x2085cb2: pop    r14
    0x2085cb4: pop    r15
    0x2085cb6: ret
    */
    throw "TODO: reconstruct 0x2085c00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::DiplomaticDelegationEvaluator
// XP2 pending 0x20881d0
GameCore::FixedPoint GameCore::AI::DiplomaticDelegationEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x20881d0: push   r15
    0x20881d2: push   r14
    0x20881d4: push   r12
    0x20881d6: push   rbx
    0x20881d7: sub    rsp,0x18
    0x20881db: mov    r14,rcx
    0x20881de: mov    r15,rdx
    0x20881e1: mov    rbx,rdi
    0x20881e4: mov    r12,QWORD PTR [rip+0x1a8ba25]        # 3b13c10 <GameCore::AI::INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION-0xecd78>
    0x20881eb: mov    r8d,DWORD PTR [r12]
    0x20881ef: call   1ec45b0 <GameCore::AI::DiploActions::GetActionCost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x20881f4: mov    r8d,DWORD PTR [r12]
    0x20881f8: mov    DWORD PTR [rsp],0x1
    0x20881ff: lea    r12,[rsp+0x10]
    0x2088204: xor    r9d,r9d
    0x2088207: mov    rdi,r12
    0x208820a: mov    rdx,r15
    0x208820d: mov    rcx,r14
    0x2088210: call   1f46f80 <GameCore::AI::DiploActions::GetThreatValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x2088215: mov    rdi,rbx
    0x2088218: mov    rsi,r12
    0x208821b: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x2088220: mov    rax,rbx
    0x2088223: add    rsp,0x18
    0x2088227: pop    rbx
    0x2088228: pop    r12
    0x208822a: pop    r14
    0x208822c: pop    r15
    0x208822e: ret
    */
    throw "TODO: reconstruct 0x20881d0";
}
// XP2 pending 0x2088230
GameCore::FixedPoint GameCore::AI::DiplomaticDelegationEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x2088230: push   rbp
    0x2088231: push   r15
    0x2088233: push   r14
    0x2088235: push   r13
    0x2088237: push   r12
    0x2088239: push   rbx
    0x208823a: sub    rsp,0x38
    0x208823e: mov    r12,rcx
    0x2088241: mov    rbx,rdx
    0x2088244: mov    r13,rsi
    0x2088247: mov    QWORD PTR [rsp+0x18],rdi
    0x208824c: mov    rbp,QWORD PTR [rip+0x1a8b9bd]        # 3b13c10 <GameCore::AI::INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION-0xecd78>
    0x2088253: mov    r8d,DWORD PTR [rbp+0x0]
    0x2088257: lea    r14,[rsp+0x10]
    0x208825c: mov    rdi,r14
    0x208825f: call   1f69890 <GameCore::AI::DiploActions::GetActionWorth(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x2088264: mov    r8d,DWORD PTR [rbp+0x0]
    0x2088268: mov    DWORD PTR [rsp],0x1
    0x208826f: lea    r15,[rsp+0x30]
    0x2088274: xor    r9d,r9d
    0x2088277: mov    rdi,r15
    0x208827a: mov    rdx,rbx
    0x208827d: mov    rcx,r12
    0x2088280: call   1f46f80 <GameCore::AI::DiploActions::GetThreatValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x2088285: mov    rdi,r14
    0x2088288: mov    rsi,r15
    0x208828b: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2088290: mov    rax,QWORD PTR [rip+0x1a92371]        # 3b1a608 <GameCore::AI::ms_bForceDelegationWithHuman-0xe6369>
    0x2088297: cmp    BYTE PTR [rax],0x0
    0x208829a: je     20882b4
    0x208829c: mov    rdi,r13
    0x208829f: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x20882a4: test   al,al
    0x20882a6: jne    20882b4
    0x20882a8: mov    rdi,rbx
    0x20882ab: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x20882b0: test   al,al
    0x20882b2: jne    2088325
    0x20882b4: mov    rax,QWORD PTR [rip+0x1a86ffd]        # 3b0f2b8 <GameCore::AI::ms_bForceDelegationWithAI-0xf16ba>
    0x20882bb: cmp    BYTE PTR [rax],0x0
    0x20882be: je     20882d8
    0x20882c0: mov    rdi,r13
    0x20882c3: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x20882c8: test   al,al
    0x20882ca: jne    20882d8
    0x20882cc: mov    rdi,rbx
    0x20882cf: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x20882d4: test   al,al
    0x20882d6: je     2088325
    0x20882d8: mov    rax,QWORD PTR [r12]
    0x20882dc: mov    rbp,QWORD PTR [rax+0x38]
    0x20882e0: mov    rdi,rbx
    0x20882e3: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20882e8: mov    rdi,r12
    0x20882eb: mov    esi,eax
    0x20882ed: call   rbp
    0x20882ef: xor    ecx,ecx
    0x20882f1: test   al,al
    0x20882f3: mov    esi,0x14
    0x20882f8: cmove  esi,ecx
    0x20882fb: lea    rbx,[rsp+0x30]
    0x2088300: mov    rdi,rbx
    0x2088303: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2088308: lea    rbp,[rsp+0x10]
    0x208830d: mov    rdi,rbp
    0x2088310: mov    rsi,rbx
    0x2088313: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2088318: mov    rbx,QWORD PTR [rsp+0x18]
    0x208831d: mov    rdi,rbx
    0x2088320: mov    rsi,rbp
    0x2088323: jmp    2088375
    0x2088325: mov    esi,0x14
    0x208832a: mov    rdi,r15
    0x208832d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2088332: lea    rbx,[rsp+0x20]
    0x2088337: mov    esi,0x14
    0x208833c: mov    rdi,rbx
    0x208833f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2088344: lea    rbp,[rsp+0x28]
    0x2088349: lea    rsi,[rsp+0x10]
    0x208834e: mov    rdi,rbp
    0x2088351: mov    rdx,rbx
    0x2088354: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x2088359: mov    rdi,r15
    0x208835c: mov    rsi,rbp
    0x208835f: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2088364: test   al,al
    0x2088366: cmovne r15,rbp
    0x208836a: mov    rbx,QWORD PTR [rsp+0x18]
    0x208836f: mov    rdi,rbx
    0x2088372: mov    rsi,r15
    0x2088375: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x208837a: mov    rax,rbx
    0x208837d: add    rsp,0x38
    0x2088381: pop    rbx
    0x2088382: pop    r12
    0x2088384: pop    r13
    0x2088386: pop    r14
    0x2088388: pop    r15
    0x208838a: pop    rbp
    0x208838b: ret
    */
    throw "TODO: reconstruct 0x2088230";
}
// XP2 pending 0x2088390
bool GameCore::AI::DiplomaticDelegationEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    /* XP2 assembly
    0x2088390: push   rbp
    0x2088391: push   r15
    0x2088393: push   r14
    0x2088395: push   r13
    0x2088397: push   r12
    0x2088399: push   rbx
    0x208839a: sub    rsp,0x18
    0x208839e: mov    r14,rsi
    0x20883a1: mov    r15,rdi
    0x20883a4: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x20883a9: mov    rbp,QWORD PTR [rip+0x1a8b860]        # 3b13c10 <GameCore::AI::INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION-0xecd78>
    0x20883b0: mov    esi,DWORD PTR [rbp+0x0]
    0x20883b3: mov    rdi,rax
    0x20883b6: call   1e088e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::At(unsigned int) const@plt>
    0x20883bb: mov    r12,rax
    0x20883be: mov    rdi,r15
    0x20883c1: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20883c6: mov    rbx,rax
    0x20883c9: mov    rdi,r14
    0x20883cc: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20883d1: mov    rdi,rbx
    0x20883d4: mov    esi,eax
    0x20883d6: call   1fb8800 <GameCore::Player::Diplomacy::HasDelegationAt(GameCore::PlayerTypes) const@plt>
    0x20883db: test   al,al
    0x20883dd: jne    20884cc
    0x20883e3: mov    rdi,r15
    0x20883e6: call   1ee1290 <GameCore::Player::Instance::GetEconomicAI() const@plt>
    0x20883eb: mov    r13,rax
    0x20883ee: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x20883f3: mov    rbx,rax
    0x20883f6: mov    rdi,r12
    0x20883f9: call   1f57d50 <GameCore::Definition::DiplomaticAction::GetDiplomaticActionTypeHash() const@plt>
    0x20883fe: mov    rdi,rbx
    0x2088401: mov    esi,eax
    0x2088403: call   1f25ba0 <GameCore::Rules::Economic::Instance::GetDiplomaticActionCost(unsigned int)@plt>
    0x2088408: lea    r12,[rsp+0x10]
    0x208840d: mov    rdi,r12
    0x2088410: mov    esi,eax
    0x2088412: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2088417: lea    rbx,[rsp+0x8]
    0x208841c: movss  xmm0,DWORD PTR [rip+0xd73f30]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x2088424: mov    rdi,rbx
    0x2088427: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x208842c: mov    edx,0x2
    0x2088431: mov    rdi,r13
    0x2088434: mov    rsi,r12
    0x2088437: mov    rcx,rbx
    0x208843a: call   1fa7f40 <GameCore::AI::Economic::CanAfford(FixedPointT<8u>, GameCore::AI::Economic::SAVINGS_TYPE, FixedPointT<8u>) const@plt>
    0x208843f: test   al,al
    0x2088441: je     20884cc
    0x2088447: mov    rdi,r15
    0x208844a: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x208844f: mov    r12,rax
    0x2088452: mov    ebp,DWORD PTR [rbp+0x0]
    0x2088455: mov    rdi,r14
    0x2088458: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208845d: xor    ebx,ebx
    0x208845f: mov    ecx,0x0
    0x2088464: mov    r8d,0x0
    0x208846a: mov    r9d,0x0
    0x2088470: mov    rdi,r12
    0x2088473: mov    esi,ebp
    0x2088475: mov    edx,eax
    0x2088477: push   0x1
    0x2088479: push   0x0
    0x208847b: call   1f32520 <GameCore::Player::Diplomacy::IsDiplomaticActionValid(GameCore::AI::DiplomaticActions, GameCore::PlayerTypes, bool, bool, bool, Data::TypedVariantMap*, bool) const@plt>
    0x2088480: add    rsp,0x10
    0x2088484: test   al,al
    0x2088486: je     20884ce
    0x2088488: mov    rdi,r15
    0x208848b: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2088490: mov    rbx,rax
    0x2088493: mov    rdi,r14
    0x2088496: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208849b: mov    rdi,rbx
    0x208849e: mov    esi,eax
    0x20884a0: call   1f6f310 <GameCore::Player::Diplomacy::GetLastTurnOfferedDeal(GameCore::PlayerTypes) const@plt>
    0x20884a5: mov    ebx,eax
    0x20884a7: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x20884ac: mov    rdi,rax
    0x20884af: call   1f56200 <GameCore::Game::GlobalParameters::AI_TURNS_BETWEEN_PEACE_OFFERS() const@plt>
    0x20884b4: mov    ebp,eax
    0x20884b6: add    ebp,ebx
    0x20884b8: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20884bd: mov    rdi,rax
    0x20884c0: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x20884c5: cmp    ebp,eax
    0x20884c7: setl   bl
    0x20884ca: jmp    20884ce
    0x20884cc: xor    ebx,ebx
    0x20884ce: mov    eax,ebx
    0x20884d0: add    rsp,0x18
    0x20884d4: pop    rbx
    0x20884d5: pop    r12
    0x20884d7: pop    r13
    0x20884d9: pop    r14
    0x20884db: pop    r15
    0x20884dd: pop    rbp
    0x20884de: ret
    */
    throw "TODO: reconstruct 0x2088390";
}
// XP2 pending 0x2092ef0
void GameCore::AI::DiplomaticDelegationEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    /* XP2 assembly
    0x2092ef0: ret
    */
    throw "TODO: reconstruct 0x2092ef0";
}
// XP2 pending 0x20884e0
void GameCore::AI::DiplomaticDelegationEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x20884e0: push   rbp
    0x20884e1: push   r14
    0x20884e3: push   rbx
    0x20884e4: sub    rsp,0x10
    0x20884e8: mov    rbx,rsi
    0x20884eb: mov    r14,rdi
    0x20884ee: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20884f3: mov    ebp,eax
    0x20884f5: mov    rdi,rbx
    0x20884f8: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20884fd: mov    edx,0x1
    0x2088502: mov    edi,ebp
    0x2088504: mov    esi,eax
    0x2088506: call   1f7e2b0 <GameCore::Diplomacy::Action::SetDelegation::Create(GameCore::PlayerTypes, GameCore::PlayerTypes, bool)@plt>
    0x208850b: mov    rdi,rax
    0x208850e: call   1f3a160 <GameCore::Diplomacy::Manager::SendAction(GameCore::Diplomacy::Action::Instance*)@plt>
    0x2088513: mov    rdi,r14
    0x2088516: call   1e9d610 <GameCore::Player::Instance::EditDiplomacy()@plt>
    0x208851b: mov    rbp,rax
    0x208851e: mov    rdi,rbx
    0x2088521: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2088526: mov    ebx,eax
    0x2088528: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x208852d: mov    rdi,rax
    0x2088530: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2088535: mov    rdi,rbp
    0x2088538: mov    esi,ebx
    0x208853a: mov    edx,eax
    0x208853c: call   1f53ae0 <GameCore::Player::Diplomacy::SetLastTurnOfferedDeal(GameCore::PlayerTypes, int)@plt>
    0x2088541: mov    rdi,r14
    0x2088544: call   1f3b350 <GameCore::Player::Instance::GetEconomicAI()@plt>
    0x2088549: mov    rbx,rax
    0x208854c: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x2088551: mov    rbp,rax
    0x2088554: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x2088559: mov    rcx,QWORD PTR [rip+0x1a8b6b0]        # 3b13c10 <GameCore::AI::INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION-0xecd78>
    0x2088560: mov    esi,DWORD PTR [rcx]
    0x2088562: mov    rdi,rax
    0x2088565: call   1e088e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::At(unsigned int) const@plt>
    0x208856a: mov    rdi,rax
    0x208856d: call   1f57d50 <GameCore::Definition::DiplomaticAction::GetDiplomaticActionTypeHash() const@plt>
    0x2088572: mov    rdi,rbp
    0x2088575: mov    esi,eax
    0x2088577: call   1f25ba0 <GameCore::Rules::Economic::Instance::GetDiplomaticActionCost(unsigned int)@plt>
    0x208857c: lea    rbp,[rsp+0x8]
    0x2088581: mov    rdi,rbp
    0x2088584: mov    esi,eax
    0x2088586: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208858b: mov    edx,0x1
    0x2088590: mov    rdi,rbx
    0x2088593: mov    rsi,rbp
    0x2088596: call   1ec2450 <GameCore::AI::Economic::Spend(FixedPointT<8u>, GameCore::AI::Economic::SAVINGS_TYPE)@plt>
    0x208859b: add    rsp,0x10
    0x208859f: pop    rbx
    0x20885a0: pop    r14
    0x20885a2: pop    rbp
    0x20885a3: ret
    */
    throw "TODO: reconstruct 0x20884e0";
}
// XP2 pending 0x2092f00
GameCore::FixedPoint GameCore::AI::DiplomaticDelegationEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x2092f00: push   rbx
    0x2092f01: mov    rbx,rdi
    0x2092f04: xor    esi,esi
    0x2092f06: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2092f0b: mov    rax,rbx
    0x2092f0e: pop    rbx
    0x2092f0f: ret
    */
    throw "TODO: reconstruct 0x2092f00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::DiplomaticEmbassyEvaluator
// XP2 pending 0x20885b0
GameCore::FixedPoint GameCore::AI::DiplomaticEmbassyEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x20885b0: push   r15
    0x20885b2: push   r14
    0x20885b4: push   r12
    0x20885b6: push   rbx
    0x20885b7: sub    rsp,0x18
    0x20885bb: mov    r14,rcx
    0x20885be: mov    r15,rdx
    0x20885c1: mov    rbx,rdi
    0x20885c4: mov    r12,QWORD PTR [rip+0x1a8162d]        # 3b09bf8 <GameCore::AI::INDEX_DIPLOACTION_RESIDENT_EMBASSY-0xf6dbc>
    0x20885cb: mov    r8d,DWORD PTR [r12]
    0x20885cf: call   1ec45b0 <GameCore::AI::DiploActions::GetActionCost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x20885d4: mov    r8d,DWORD PTR [r12]
    0x20885d8: mov    DWORD PTR [rsp],0x1
    0x20885df: lea    r12,[rsp+0x10]
    0x20885e4: xor    r9d,r9d
    0x20885e7: mov    rdi,r12
    0x20885ea: mov    rdx,r15
    0x20885ed: mov    rcx,r14
    0x20885f0: call   1f46f80 <GameCore::AI::DiploActions::GetThreatValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x20885f5: mov    rdi,rbx
    0x20885f8: mov    rsi,r12
    0x20885fb: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x2088600: mov    rax,rbx
    0x2088603: add    rsp,0x18
    0x2088607: pop    rbx
    0x2088608: pop    r12
    0x208860a: pop    r14
    0x208860c: pop    r15
    0x208860e: ret
    */
    throw "TODO: reconstruct 0x20885b0";
}
// XP2 pending 0x2088610
GameCore::FixedPoint GameCore::AI::DiplomaticEmbassyEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x2088610: push   rbp
    0x2088611: push   r15
    0x2088613: push   r14
    0x2088615: push   r13
    0x2088617: push   r12
    0x2088619: push   rbx
    0x208861a: sub    rsp,0x38
    0x208861e: mov    r12,rcx
    0x2088621: mov    rbx,rdx
    0x2088624: mov    r13,rsi
    0x2088627: mov    QWORD PTR [rsp+0x18],rdi
    0x208862c: mov    rbp,QWORD PTR [rip+0x1a815c5]        # 3b09bf8 <GameCore::AI::INDEX_DIPLOACTION_RESIDENT_EMBASSY-0xf6dbc>
    0x2088633: mov    r8d,DWORD PTR [rbp+0x0]
    0x2088637: lea    r14,[rsp+0x10]
    0x208863c: mov    rdi,r14
    0x208863f: call   1f69890 <GameCore::AI::DiploActions::GetActionWorth(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x2088644: mov    r8d,DWORD PTR [rbp+0x0]
    0x2088648: mov    DWORD PTR [rsp],0x1
    0x208864f: lea    r15,[rsp+0x30]
    0x2088654: xor    r9d,r9d
    0x2088657: mov    rdi,r15
    0x208865a: mov    rdx,rbx
    0x208865d: mov    rcx,r12
    0x2088660: call   1f46f80 <GameCore::AI::DiploActions::GetThreatValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x2088665: mov    rdi,r14
    0x2088668: mov    rsi,r15
    0x208866b: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2088670: mov    rax,QWORD PTR [rip+0x1a91f91]        # 3b1a608 <GameCore::AI::ms_bForceDelegationWithHuman-0xe6369>
    0x2088677: cmp    BYTE PTR [rax],0x0
    0x208867a: je     2088694
    0x208867c: mov    rdi,r13
    0x208867f: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x2088684: test   al,al
    0x2088686: jne    2088694
    0x2088688: mov    rdi,rbx
    0x208868b: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x2088690: test   al,al
    0x2088692: jne    2088705
    0x2088694: mov    rax,QWORD PTR [rip+0x1a86c1d]        # 3b0f2b8 <GameCore::AI::ms_bForceDelegationWithAI-0xf16ba>
    0x208869b: cmp    BYTE PTR [rax],0x0
    0x208869e: je     20886b8
    0x20886a0: mov    rdi,r13
    0x20886a3: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x20886a8: test   al,al
    0x20886aa: jne    20886b8
    0x20886ac: mov    rdi,rbx
    0x20886af: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x20886b4: test   al,al
    0x20886b6: je     2088705
    0x20886b8: mov    rax,QWORD PTR [r12]
    0x20886bc: mov    rbp,QWORD PTR [rax+0x38]
    0x20886c0: mov    rdi,rbx
    0x20886c3: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20886c8: mov    rdi,r12
    0x20886cb: mov    esi,eax
    0x20886cd: call   rbp
    0x20886cf: xor    ecx,ecx
    0x20886d1: test   al,al
    0x20886d3: mov    esi,0x14
    0x20886d8: cmove  esi,ecx
    0x20886db: lea    rbx,[rsp+0x30]
    0x20886e0: mov    rdi,rbx
    0x20886e3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20886e8: lea    rbp,[rsp+0x10]
    0x20886ed: mov    rdi,rbp
    0x20886f0: mov    rsi,rbx
    0x20886f3: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20886f8: mov    rbx,QWORD PTR [rsp+0x18]
    0x20886fd: mov    rdi,rbx
    0x2088700: mov    rsi,rbp
    0x2088703: jmp    2088755
    0x2088705: mov    esi,0x14
    0x208870a: mov    rdi,r15
    0x208870d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2088712: lea    rbx,[rsp+0x20]
    0x2088717: mov    esi,0x14
    0x208871c: mov    rdi,rbx
    0x208871f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2088724: lea    rbp,[rsp+0x28]
    0x2088729: lea    rsi,[rsp+0x10]
    0x208872e: mov    rdi,rbp
    0x2088731: mov    rdx,rbx
    0x2088734: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x2088739: mov    rdi,r15
    0x208873c: mov    rsi,rbp
    0x208873f: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2088744: test   al,al
    0x2088746: cmovne r15,rbp
    0x208874a: mov    rbx,QWORD PTR [rsp+0x18]
    0x208874f: mov    rdi,rbx
    0x2088752: mov    rsi,r15
    0x2088755: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x208875a: mov    rax,rbx
    0x208875d: add    rsp,0x38
    0x2088761: pop    rbx
    0x2088762: pop    r12
    0x2088764: pop    r13
    0x2088766: pop    r14
    0x2088768: pop    r15
    0x208876a: pop    rbp
    0x208876b: ret
    */
    throw "TODO: reconstruct 0x2088610";
}
// XP2 pending 0x2088770
bool GameCore::AI::DiplomaticEmbassyEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    /* XP2 assembly
    0x2088770: push   rbp
    0x2088771: push   r15
    0x2088773: push   r14
    0x2088775: push   r13
    0x2088777: push   r12
    0x2088779: push   rbx
    0x208877a: sub    rsp,0x18
    0x208877e: mov    r14,rsi
    0x2088781: mov    r15,rdi
    0x2088784: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x2088789: mov    rbp,QWORD PTR [rip+0x1a81468]        # 3b09bf8 <GameCore::AI::INDEX_DIPLOACTION_RESIDENT_EMBASSY-0xf6dbc>
    0x2088790: mov    esi,DWORD PTR [rbp+0x0]
    0x2088793: mov    rdi,rax
    0x2088796: call   1e088e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::At(unsigned int) const@plt>
    0x208879b: mov    r12,rax
    0x208879e: mov    rdi,r15
    0x20887a1: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20887a6: mov    rbx,rax
    0x20887a9: mov    rdi,r14
    0x20887ac: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20887b1: mov    rdi,rbx
    0x20887b4: mov    esi,eax
    0x20887b6: call   1fb9180 <GameCore::Player::Diplomacy::HasEmbassyAt(GameCore::PlayerTypes) const@plt>
    0x20887bb: test   al,al
    0x20887bd: jne    20888ac
    0x20887c3: mov    rdi,r15
    0x20887c6: call   1ee1290 <GameCore::Player::Instance::GetEconomicAI() const@plt>
    0x20887cb: mov    r13,rax
    0x20887ce: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x20887d3: mov    rbx,rax
    0x20887d6: mov    rdi,r12
    0x20887d9: call   1f57d50 <GameCore::Definition::DiplomaticAction::GetDiplomaticActionTypeHash() const@plt>
    0x20887de: mov    rdi,rbx
    0x20887e1: mov    esi,eax
    0x20887e3: call   1f25ba0 <GameCore::Rules::Economic::Instance::GetDiplomaticActionCost(unsigned int)@plt>
    0x20887e8: lea    r12,[rsp+0x10]
    0x20887ed: mov    rdi,r12
    0x20887f0: mov    esi,eax
    0x20887f2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20887f7: lea    rbx,[rsp+0x8]
    0x20887fc: movss  xmm0,DWORD PTR [rip+0xd73b50]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x2088804: mov    rdi,rbx
    0x2088807: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x208880c: mov    edx,0x2
    0x2088811: mov    rdi,r13
    0x2088814: mov    rsi,r12
    0x2088817: mov    rcx,rbx
    0x208881a: call   1fa7f40 <GameCore::AI::Economic::CanAfford(FixedPointT<8u>, GameCore::AI::Economic::SAVINGS_TYPE, FixedPointT<8u>) const@plt>
    0x208881f: test   al,al
    0x2088821: je     20888ac
    0x2088827: mov    rdi,r15
    0x208882a: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x208882f: mov    r12,rax
    0x2088832: mov    ebp,DWORD PTR [rbp+0x0]
    0x2088835: mov    rdi,r14
    0x2088838: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208883d: xor    ebx,ebx
    0x208883f: mov    ecx,0x0
    0x2088844: mov    r8d,0x0
    0x208884a: mov    r9d,0x0
    0x2088850: mov    rdi,r12
    0x2088853: mov    esi,ebp
    0x2088855: mov    edx,eax
    0x2088857: push   0x1
    0x2088859: push   0x0
    0x208885b: call   1f32520 <GameCore::Player::Diplomacy::IsDiplomaticActionValid(GameCore::AI::DiplomaticActions, GameCore::PlayerTypes, bool, bool, bool, Data::TypedVariantMap*, bool) const@plt>
    0x2088860: add    rsp,0x10
    0x2088864: test   al,al
    0x2088866: je     20888ae
    0x2088868: mov    rdi,r15
    0x208886b: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2088870: mov    rbx,rax
    0x2088873: mov    rdi,r14
    0x2088876: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208887b: mov    rdi,rbx
    0x208887e: mov    esi,eax
    0x2088880: call   1f6f310 <GameCore::Player::Diplomacy::GetLastTurnOfferedDeal(GameCore::PlayerTypes) const@plt>
    0x2088885: mov    ebx,eax
    0x2088887: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x208888c: mov    rdi,rax
    0x208888f: call   1f56200 <GameCore::Game::GlobalParameters::AI_TURNS_BETWEEN_PEACE_OFFERS() const@plt>
    0x2088894: mov    ebp,eax
    0x2088896: add    ebp,ebx
    0x2088898: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x208889d: mov    rdi,rax
    0x20888a0: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x20888a5: cmp    ebp,eax
    0x20888a7: setl   bl
    0x20888aa: jmp    20888ae
    0x20888ac: xor    ebx,ebx
    0x20888ae: mov    eax,ebx
    0x20888b0: add    rsp,0x18
    0x20888b4: pop    rbx
    0x20888b5: pop    r12
    0x20888b7: pop    r13
    0x20888b9: pop    r14
    0x20888bb: pop    r15
    0x20888bd: pop    rbp
    0x20888be: ret
    */
    throw "TODO: reconstruct 0x2088770";
}
// XP2 pending 0x2091d30
void GameCore::AI::DiplomaticEmbassyEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    /* XP2 assembly
    0x2091d30: ret
    */
    throw "TODO: reconstruct 0x2091d30";
}
// XP2 pending 0x20888c0
void GameCore::AI::DiplomaticEmbassyEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x20888c0: push   rbp
    0x20888c1: push   r14
    0x20888c3: push   rbx
    0x20888c4: sub    rsp,0x10
    0x20888c8: mov    rbx,rsi
    0x20888cb: mov    r14,rdi
    0x20888ce: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20888d3: mov    ebp,eax
    0x20888d5: mov    rdi,rbx
    0x20888d8: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20888dd: mov    edx,0x1
    0x20888e2: mov    edi,ebp
    0x20888e4: mov    esi,eax
    0x20888e6: call   1f13730 <GameCore::Diplomacy::Action::SetEmbassy::Create(GameCore::PlayerTypes, GameCore::PlayerTypes, bool)@plt>
    0x20888eb: mov    rdi,rax
    0x20888ee: call   1f3a160 <GameCore::Diplomacy::Manager::SendAction(GameCore::Diplomacy::Action::Instance*)@plt>
    0x20888f3: mov    rdi,r14
    0x20888f6: call   1e9d610 <GameCore::Player::Instance::EditDiplomacy()@plt>
    0x20888fb: mov    rbp,rax
    0x20888fe: mov    rdi,rbx
    0x2088901: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2088906: mov    ebx,eax
    0x2088908: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x208890d: mov    rdi,rax
    0x2088910: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2088915: mov    rdi,rbp
    0x2088918: mov    esi,ebx
    0x208891a: mov    edx,eax
    0x208891c: call   1f53ae0 <GameCore::Player::Diplomacy::SetLastTurnOfferedDeal(GameCore::PlayerTypes, int)@plt>
    0x2088921: mov    rdi,r14
    0x2088924: call   1f3b350 <GameCore::Player::Instance::GetEconomicAI()@plt>
    0x2088929: mov    rbx,rax
    0x208892c: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x2088931: mov    rbp,rax
    0x2088934: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x2088939: mov    rcx,QWORD PTR [rip+0x1a812b8]        # 3b09bf8 <GameCore::AI::INDEX_DIPLOACTION_RESIDENT_EMBASSY-0xf6dbc>
    0x2088940: mov    esi,DWORD PTR [rcx]
    0x2088942: mov    rdi,rax
    0x2088945: call   1e088e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::At(unsigned int) const@plt>
    0x208894a: mov    rdi,rax
    0x208894d: call   1f57d50 <GameCore::Definition::DiplomaticAction::GetDiplomaticActionTypeHash() const@plt>
    0x2088952: mov    rdi,rbp
    0x2088955: mov    esi,eax
    0x2088957: call   1f25ba0 <GameCore::Rules::Economic::Instance::GetDiplomaticActionCost(unsigned int)@plt>
    0x208895c: lea    rbp,[rsp+0x8]
    0x2088961: mov    rdi,rbp
    0x2088964: mov    esi,eax
    0x2088966: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208896b: mov    edx,0x1
    0x2088970: mov    rdi,rbx
    0x2088973: mov    rsi,rbp
    0x2088976: call   1ec2450 <GameCore::AI::Economic::Spend(FixedPointT<8u>, GameCore::AI::Economic::SAVINGS_TYPE)@plt>
    0x208897b: add    rsp,0x10
    0x208897f: pop    rbx
    0x2088980: pop    r14
    0x2088982: pop    rbp
    0x2088983: ret
    */
    throw "TODO: reconstruct 0x20888c0";
}
// XP2 pending 0x2091d80
GameCore::FixedPoint GameCore::AI::DiplomaticEmbassyEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x2091d80: push   rbx
    0x2091d81: mov    rbx,rdi
    0x2091d84: xor    esi,esi
    0x2091d86: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2091d8b: mov    rax,rbx
    0x2091d8e: pop    rbx
    0x2091d8f: ret
    */
    throw "TODO: reconstruct 0x2091d80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GrantInfluenceEvaluator
// XP2 pending 0x20935c0
GameCore::FixedPoint GameCore::AI::GrantInfluenceEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    /* XP2 assembly
    0x20935c0: push   rbx
    0x20935c1: mov    rbx,rdi
    0x20935c4: xor    esi,esi
    0x20935c6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20935cb: mov    rax,rbx
    0x20935ce: pop    rbx
    0x20935cf: ret
    */
    throw "TODO: reconstruct 0x20935c0";
}
// XP2 pending 0x208bbc0
GameCore::FixedPoint GameCore::AI::GrantInfluenceEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x208bbc0: push   rbp
    0x208bbc1: push   r15
    0x208bbc3: push   r14
    0x208bbc5: push   r13
    0x208bbc7: push   r12
    0x208bbc9: push   rbx
    0x208bbca: sub    rsp,0x28
    0x208bbce: mov    r13,rdx
    0x208bbd1: mov    r15,rsi
    0x208bbd4: mov    r14,rdi
    0x208bbd7: mov    rdi,r13
    0x208bbda: call   1f68370 <GameCore::Player::Instance::IsMinor() const@plt>
    0x208bbdf: test   al,al
    0x208bbe1: je     208bcee
    0x208bbe7: mov    rdi,r13
    0x208bbea: call   1fb6350 <GameCore::Player::Instance::IsAlive() const@plt>
    0x208bbef: test   al,al
    0x208bbf1: je     208bcee
    0x208bbf7: mov    rdi,r15
    0x208bbfa: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x208bbff: mov    rbp,rax
    0x208bc02: mov    rdi,rbp
    0x208bc05: call   1fb9628 <GameCore::Player::Influence::GetTokensToGive() const@plt>
    0x208bc0a: mov    ebx,eax
    0x208bc0c: mov    rdi,rbp
    0x208bc0f: call   1fb94e0 <GameCore::Player::Influence::GetTokensPerThreshold() const@plt>
    0x208bc14: mov    r12d,eax
    0x208bc17: add    r12d,ebx
    0x208bc1a: mov    rdi,r15
    0x208bc1d: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x208bc22: lea    rbp,[rsp+0x20]
    0x208bc27: mov    rdi,rbp
    0x208bc2a: mov    rsi,rax
    0x208bc2d: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x208bc32: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x208bc37: mov    rdi,rax
    0x208bc3a: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x208bc3f: mov    esi,0x1
    0x208bc44: mov    rdi,rax
    0x208bc47: call   1fa8750 <GameCore::AI::GlobalAi::GetHorizon(GameCore::AI::ValueHorizon) const@plt>
    0x208bc4c: mov    ebx,eax
    0x208bc4e: mov    rdi,r13
    0x208bc51: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x208bc56: mov    rdi,rax
    0x208bc59: call   1e949b0 <GameCore::AI::Diplomatic::GetInfluenceModifiers() const@plt>
    0x208bc5e: mov    rdi,rsp
    0x208bc61: xor    esi,esi
    0x208bc63: xor    ecx,ecx
    0x208bc65: mov    rdx,rbp
    0x208bc68: mov    r8d,ebx
    0x208bc6b: mov    r9,r15
    0x208bc6e: push   rax
    0x208bc6f: push   r13
    0x208bc71: call   1e1eb80 <GameCore::AI::ValueManager::InfluenceValue(int, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::Player::Instance const&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x208bc76: add    rsp,0x10
    0x208bc7a: mov    rdi,r13
    0x208bc7d: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x208bc82: mov    rdi,rax
    0x208bc85: call   1fac0a0 <GameCore::Player::Influence::HasSuzerain() const@plt>
    0x208bc8a: test   al,al
    0x208bc8c: je     208bcfd
    0x208bc8e: mov    rdi,r13
    0x208bc91: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x208bc96: mov    rdi,rax
    0x208bc99: call   1fb8c08 <GameCore::Player::Influence::GetSuzerain() const@plt>
    0x208bc9e: mov    ebx,eax
    0x208bca0: mov    rdi,r15
    0x208bca3: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208bca8: cmp    ebx,eax
    0x208bcaa: je     208bd1a
    0x208bcac: mov    rdi,r13
    0x208bcaf: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x208bcb4: mov    rdi,rax
    0x208bcb7: call   1fb95b0 <GameCore::Player::Influence::GetMostTokensReceived() const@plt>
    0x208bcbc: mov    ebx,eax
    0x208bcbe: mov    rdi,r13
    0x208bcc1: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x208bcc6: mov    rbp,rax
    0x208bcc9: mov    rdi,r15
    0x208bccc: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208bcd1: mov    rdi,rbp
    0x208bcd4: mov    esi,eax
    0x208bcd6: call   1fb9078 <GameCore::Player::Influence::GetTokensReceived(GameCore::PlayerTypes) const@plt>
    0x208bcdb: sub    ebx,eax
    0x208bcdd: cmp    ebx,r12d
    0x208bce0: jge    208bd1a
    0x208bce2: lea    rbx,[rsp+0x10]
    0x208bce7: mov    esi,0x4b
    0x208bcec: jmp    208bd07
    0x208bcee: xor    esi,esi
    0x208bcf0: mov    rdi,r14
    0x208bcf3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208bcf8: jmp    208be0d
    0x208bcfd: lea    rbx,[rsp+0x10]
    0x208bd02: mov    esi,0x32
    0x208bd07: mov    rdi,rbx
    0x208bd0a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208bd0f: mov    rdi,rsp
    0x208bd12: mov    rsi,rbx
    0x208bd15: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x208bd1a: mov    rdi,r15
    0x208bd1d: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x208bd22: mov    rdi,rax
    0x208bd25: call   1e069e0 <GameCore::Player::Influence::GetDuplicateTokensWhenSameReligion() const@plt>
    0x208bd2a: test   eax,eax
    0x208bd2c: jle    208bd95
    0x208bd2e: mov    rdi,r15
    0x208bd31: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x208bd36: mov    rdi,rax
    0x208bd39: call   1fb8ea0 <GameCore::Player::Religion::GetReligionTypeCreated() const@plt>
    0x208bd3e: cmp    eax,0xffffffff
    0x208bd41: je     208bd95
    0x208bd43: mov    rdi,r13
    0x208bd46: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x208bd4b: mov    rdi,rax
    0x208bd4e: call   1f5f950 <GameCore::Player::Cities::GetOriginalCapitalCity() const@plt>
    0x208bd53: test   rax,rax
    0x208bd56: je     208bd95
    0x208bd58: mov    rdi,rax
    0x208bd5b: call   1f105c0 <GameCore::City::Instance::GetReligion() const@plt>
    0x208bd60: mov    rdi,rax
    0x208bd63: call   1fb8f20 <GameCore::City::Religion::GetMajorityReligion() const@plt>
    0x208bd68: mov    ebx,eax
    0x208bd6a: mov    rdi,r15
    0x208bd6d: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x208bd72: mov    rdi,rax
    0x208bd75: call   1fb8ea0 <GameCore::Player::Religion::GetReligionTypeCreated() const@plt>
    0x208bd7a: cmp    ebx,eax
    0x208bd7c: jne    208bd95
    0x208bd7e: mov    rdi,r15
    0x208bd81: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x208bd86: mov    rdi,rax
    0x208bd89: call   1e069e0 <GameCore::Player::Influence::GetDuplicateTokensWhenSameReligion() const@plt>
    0x208bd8e: add    eax,0x1
    0x208bd91: imul   r12d,eax
    0x208bd95: mov    ebp,r12d
    0x208bd98: mov    rdi,r15
    0x208bd9b: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x208bda0: lea    rdi,[rsp+0x8]
    0x208bda5: mov    rsi,rax
    0x208bda8: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x208bdad: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x208bdb2: mov    rdi,rax
    0x208bdb5: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x208bdba: mov    esi,0x1
    0x208bdbf: mov    rdi,rax
    0x208bdc2: call   1fa8750 <GameCore::AI::GlobalAi::GetHorizon(GameCore::AI::ValueHorizon) const@plt>
    0x208bdc7: mov    ebx,eax
    0x208bdc9: mov    rdi,r13
    0x208bdcc: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x208bdd1: mov    rdi,rax
    0x208bdd4: call   1e949b0 <GameCore::AI::Diplomatic::GetInfluenceModifiers() const@plt>
    0x208bdd9: lea    r12,[rsp+0x18]
    0x208bdde: mov    ecx,0x0
    0x208bde3: mov    rdi,r12
    0x208bde6: mov    esi,ebp
    0x208bde8: lea    rdx,[rsp+0x8]
    0x208bded: mov    r8d,ebx
    0x208bdf0: mov    r9,r15
    0x208bdf3: push   rax
    0x208bdf4: push   r13
    0x208bdf6: call   1e1eb80 <GameCore::AI::ValueManager::InfluenceValue(int, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::Player::Instance const&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x208bdfb: add    rsp,0x10
    0x208bdff: mov    rdx,rsp
    0x208be02: mov    rdi,r14
    0x208be05: mov    rsi,r12
    0x208be08: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x208be0d: mov    rax,r14
    0x208be10: add    rsp,0x28
    0x208be14: pop    rbx
    0x208be15: pop    r12
    0x208be17: pop    r13
    0x208be19: pop    r14
    0x208be1b: pop    r15
    0x208be1d: pop    rbp
    0x208be1e: ret
    */
    throw "TODO: reconstruct 0x208bbc0";
}
// XP2 pending 0x208be20
bool GameCore::AI::GrantInfluenceEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    /* XP2 assembly
    0x208be20: push   r14
    0x208be22: push   rbx
    0x208be23: push   rax
    0x208be24: mov    r14,rsi
    0x208be27: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x208be2c: mov    rbx,rax
    0x208be2f: mov    rdi,rbx
    0x208be32: call   1fb93d8 <GameCore::Player::Influence::CanGiveInfluence() const@plt>
    0x208be37: test   al,al
    0x208be39: je     208be60
    0x208be3b: mov    rdi,rbx
    0x208be3e: call   1fb9628 <GameCore::Player::Influence::GetTokensToGive() const@plt>
    0x208be43: test   eax,eax
    0x208be45: jle    208be60
    0x208be47: mov    rdi,r14
    0x208be4a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208be4f: mov    rdi,rbx
    0x208be52: mov    esi,eax
    0x208be54: add    rsp,0x8
    0x208be58: pop    rbx
    0x208be59: pop    r14
    0x208be5b: jmp    1e52220 <GameCore::Player::Influence::CanGiveTokensToPlayer(GameCore::PlayerTypes) const@plt>
    0x208be60: xor    eax,eax
    0x208be62: add    rsp,0x8
    0x208be66: pop    rbx
    0x208be67: pop    r14
    0x208be69: ret
    */
    throw "TODO: reconstruct 0x208be20";
}
// XP2 pending 0x208be70
void GameCore::AI::GrantInfluenceEvaluator::PrepareAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x208be70: ret
    */
    throw "TODO: reconstruct 0x208be70";
}
// XP2 pending 0x208be80
void GameCore::AI::GrantInfluenceEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x208be80: push   rbp
    0x208be81: push   r15
    0x208be83: push   r14
    0x208be85: push   r12
    0x208be87: push   rbx
    0x208be88: mov    r14,rsi
    0x208be8b: call   1fb6a90 <GameCore::Player::Instance::EditInfluence()@plt>
    0x208be90: mov    r12,rax
    0x208be93: mov    rdi,r12
    0x208be96: call   1fb9628 <GameCore::Player::Influence::GetTokensToGive() const@plt>
    0x208be9b: mov    r15d,eax
    0x208be9e: mov    rdi,r14
    0x208bea1: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x208bea6: mov    rdi,rax
    0x208bea9: call   1fb95b0 <GameCore::Player::Influence::GetMostTokensReceived() const@plt>
    0x208beae: mov    ebp,eax
    0x208beb0: add    ebp,0x1
    0x208beb3: cmp    ebp,r15d
    0x208beb6: cmovg  ebp,r15d
    0x208beba: test   ebp,ebp
    0x208bebc: jle    208bed9
    0x208bebe: xor    ebx,ebx
    0x208bec0: mov    rdi,r14
    0x208bec3: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208bec8: mov    rdi,r12
    0x208becb: mov    esi,eax
    0x208becd: call   1efccd0 <GameCore::Player::Influence::GiveTokenToPlayer(GameCore::PlayerTypes)@plt>
    0x208bed2: add    ebx,0x1
    0x208bed5: cmp    ebx,ebp
    0x208bed7: jl     208bec0
    0x208bed9: pop    rbx
    0x208beda: pop    r12
    0x208bedc: pop    r14
    0x208bede: pop    r15
    0x208bee0: pop    rbp
    0x208bee1: ret
    */
    throw "TODO: reconstruct 0x208be80";
}
// XP2 pending 0x20935d0
GameCore::FixedPoint GameCore::AI::GrantInfluenceEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x20935d0: push   rbx
    0x20935d1: mov    rbx,rdi
    0x20935d4: xor    esi,esi
    0x20935d6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20935db: mov    rax,rbx
    0x20935de: pop    rbx
    0x20935df: ret
    */
    throw "TODO: reconstruct 0x20935d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::JointWarEvaluator
// XP2 pending 0x2088990
GameCore::FixedPoint GameCore::AI::JointWarEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic *) {
    /* XP2 assembly
    0x2088990: push   rbx
    0x2088991: mov    rbx,rdi
    0x2088994: xor    esi,esi
    0x2088996: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208899b: mov    rax,rbx
    0x208899e: pop    rbx
    0x208899f: ret
    */
    throw "TODO: reconstruct 0x2088990";
}
// XP2 pending 0x20889a0
GameCore::FixedPoint GameCore::AI::JointWarEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x20889a0: push   rbp
    0x20889a1: push   r15
    0x20889a3: push   r14
    0x20889a5: push   r13
    0x20889a7: push   r12
    0x20889a9: push   rbx
    0x20889aa: sub    rsp,0x28
    0x20889ae: mov    r13,rcx
    0x20889b1: mov    QWORD PTR [rsp+0x18],rdx
    0x20889b6: mov    QWORD PTR [rsp+0x8],rdi
    0x20889bb: mov    QWORD PTR [rsp+0x10],rsi
    0x20889c0: mov    rdi,rsi
    0x20889c3: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20889c8: mov    rbp,rax
    0x20889cb: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20889d0: mov    rdi,rax
    0x20889d3: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x20889d8: add    eax,0xfffffffb
    0x20889db: mov    DWORD PTR [rsp+0x4],eax
    0x20889df: mov    r12d,0x1
    0x20889e5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20889f0: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20889f5: mov    rdi,rax
    0x20889f8: call   1fb9790 <GameCore::Player::Manager::GetAliveMajorsCount() const@plt>
    0x20889fd: cmp    r12d,eax
    0x2088a00: jg     2088b60
    0x2088a06: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2088a0b: mov    rdi,rax
    0x2088a0e: call   1f67580 <GameCore::Player::Manager::GetAliveMajorIDs() const@plt>
    0x2088a13: mov    rbx,rax
    0x2088a16: mov    rdi,rbx
    0x2088a19: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2088a1e: mov    r14,rax
    0x2088a21: mov    rdi,rbx
    0x2088a24: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2088a29: mov    r15,rax
    0x2088a2c: mov    ebx,0xffffffff
    0x2088a31: cmp    r14,r15
    0x2088a34: je     2088a83
    0x2088a36: cs nop WORD PTR [rax+rax*1+0x0]
    0x2088a40: mov    esi,DWORD PTR [r14]
    0x2088a43: mov    rdi,r13
    0x2088a46: call   1f1b670 <GameCore::AI::Diplomatic::GetThreatRanking(GameCore::PlayerTypes) const@plt>
    0x2088a4b: cmp    eax,r12d
    0x2088a4e: jne    2088a70
    0x2088a50: mov    esi,DWORD PTR [r14]
    0x2088a53: mov    rdi,rbp
    0x2088a56: call   1e083b0 <GameCore::Player::Diplomacy::HasBeenDenouncedBy(GameCore::PlayerTypes) const@plt>
    0x2088a5b: test   al,al
    0x2088a5d: jne    2088a80
    0x2088a5f: mov    esi,DWORD PTR [r14]
    0x2088a62: mov    rdi,rbp
    0x2088a65: call   1faee20 <GameCore::Player::Diplomacy::GetDenouncedTurn(GameCore::PlayerTypes) const@plt>
    0x2088a6a: cmp    eax,DWORD PTR [rsp+0x4]
    0x2088a6e: jl     2088a80
    0x2088a70: add    r14,0x4
    0x2088a74: cmp    r15,r14
    0x2088a77: jne    2088a40
    0x2088a79: jmp    2088a83
    0x2088a7b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2088a80: mov    ebx,DWORD PTR [r14]
    0x2088a83: add    r12d,0x1
    0x2088a87: cmp    ebx,0xffffffff
    0x2088a8a: je     20889f0
    0x2088a90: call   1f58e90 <GameCore::Game::DiplomaticRelations::Get()@plt>
    0x2088a95: mov    rdi,QWORD PTR [rsp+0x18]
    0x2088a9a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2088a9f: cmp    ebx,eax
    0x2088aa1: je     2088b65
    0x2088aa7: mov    rdi,r13
    0x2088aaa: call   1e08e50 <GameCore::AI::Diplomatic::GetDiploActionEvaluators() const@plt>
    0x2088aaf: mov    rdi,rax
    0x2088ab2: mov    esi,ebx
    0x2088ab4: call   1e00e80 <GameCore::AI::ActionEvalVector::operator[](int) const@plt>
    0x2088ab9: mov    r12,QWORD PTR [rsp+0x8]
    0x2088abe: mov    rdi,r12
    0x2088ac1: mov    rsi,rax
    0x2088ac4: call   1f47f70 <GameCore::AI::DiplomaticActionHandler::GetWarValue() const@plt>
    0x2088ac9: mov    rdi,r13
    0x2088acc: call   1e08e50 <GameCore::AI::Diplomatic::GetDiploActionEvaluators() const@plt>
    0x2088ad1: mov    rdi,rax
    0x2088ad4: mov    esi,ebx
    0x2088ad6: call   1e00e80 <GameCore::AI::ActionEvalVector::operator[](int) const@plt>
    0x2088adb: mov    r14,rsp
    0x2088ade: mov    rdi,r14
    0x2088ae1: mov    rsi,rax
    0x2088ae4: call   1e45410 <GameCore::AI::DiplomaticActionHandler::GetWarCost() const@plt>
    0x2088ae9: mov    rdi,r12
    0x2088aec: mov    rsi,r14
    0x2088aef: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2088af4: mov    rbp,QWORD PTR [rsp+0x10]
    0x2088af9: mov    rdi,rbp
    0x2088afc: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x2088b01: lea    r15,[rsp+0x20]
    0x2088b06: mov    rdi,r15
    0x2088b09: mov    rsi,rax
    0x2088b0c: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x2088b11: mov    r14,rsp
    0x2088b14: mov    esi,0x1d3fe969
    0x2088b19: xor    ecx,ecx
    0x2088b1b: mov    rdi,r14
    0x2088b1e: mov    rdx,r15
    0x2088b21: mov    r8,rbp
    0x2088b24: mov    r9d,ebx
    0x2088b27: call   1f221d0 <GameCore::AI::ValueManager::WarmongerCost(GameCore::WarTypes, FixedPointT<8u>, int, GameCore::Player::Instance const&, GameCore::PlayerTypes)@plt>
    0x2088b2c: mov    rdi,r12
    0x2088b2f: mov    rsi,r14
    0x2088b32: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2088b37: mov    rbx,rsp
    0x2088b3a: xor    esi,esi
    0x2088b3c: mov    rdi,rbx
    0x2088b3f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2088b44: mov    rdi,r12
    0x2088b47: mov    rsi,rbx
    0x2088b4a: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2088b4f: mov    rbx,rsp
    0x2088b52: test   al,al
    0x2088b54: je     2088b79
    0x2088b56: movss  xmm0,DWORD PTR [rip+0xd737f6]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x2088b5e: jmp    2088b81
    0x2088b60: call   1f58e90 <GameCore::Game::DiplomaticRelations::Get()@plt>
    0x2088b65: xor    esi,esi
    0x2088b67: mov    rbx,QWORD PTR [rsp+0x8]
    0x2088b6c: mov    rdi,rbx
    0x2088b6f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2088b74: mov    rax,rbx
    0x2088b77: jmp    2088b97
    0x2088b79: movss  xmm0,DWORD PTR [rip+0xd737c7]        # 2dfc348 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x98>
    0x2088b81: mov    rdi,rbx
    0x2088b84: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x2088b89: mov    rdi,r12
    0x2088b8c: mov    rsi,rbx
    0x2088b8f: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x2088b94: mov    rax,r12
    0x2088b97: add    rsp,0x28
    0x2088b9b: pop    rbx
    0x2088b9c: pop    r12
    0x2088b9e: pop    r13
    0x2088ba0: pop    r14
    0x2088ba2: pop    r15
    0x2088ba4: pop    rbp
    0x2088ba5: ret
    */
    throw "TODO: reconstruct 0x20889a0";
}
// XP2 pending 0x2088bb0
bool GameCore::AI::JointWarEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    /* XP2 assembly
    0x2088bb0: xor    eax,eax
    0x2088bb2: ret
    */
    throw "TODO: reconstruct 0x2088bb0";
}
// XP2 pending 0x20922f0
void GameCore::AI::JointWarEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    /* XP2 assembly
    0x20922f0: ret
    */
    throw "TODO: reconstruct 0x20922f0";
}
// XP2 pending 0x2088bc0
void GameCore::AI::JointWarEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x2088bc0: ret
    */
    throw "TODO: reconstruct 0x2088bc0";
}
// XP2 pending 0x2088bd0
GameCore::FixedPoint GameCore::AI::JointWarEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x2088bd0: push   rbp
    0x2088bd1: push   r15
    0x2088bd3: push   r14
    0x2088bd5: push   r13
    0x2088bd7: push   r12
    0x2088bd9: push   rbx
    0x2088bda: sub    rsp,0x78
    0x2088bde: mov    r14d,r9d
    0x2088be1: mov    r12,r8
    0x2088be4: mov    r15,rsi
    0x2088be7: mov    rbp,rdi
    0x2088bea: mov    ebx,DWORD PTR [rcx]
    0x2088bec: cmp    ebx,0xffffffff
    0x2088bef: je     2088cbe
    0x2088bf5: mov    rdi,r15
    0x2088bf8: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2088bfd: mov    rdi,rax
    0x2088c00: mov    r13d,ebx
    0x2088c03: mov    esi,ebx
    0x2088c05: call   1fb9448 <GameCore::Player::Diplomacy::HasMet(GameCore::PlayerTypes) const@plt>
    0x2088c0a: test   al,al
    0x2088c0c: je     2088cc4
    0x2088c12: mov    QWORD PTR [rsp+0x10],rbp
    0x2088c17: mov    DWORD PTR [rsp+0x1c],r14d
    0x2088c1c: mov    QWORD PTR [rsp+0x20],r15
    0x2088c21: mov    rdi,r15
    0x2088c24: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2088c29: mov    rdi,rax
    0x2088c2c: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x2088c31: mov    rdi,rax
    0x2088c34: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x2088c39: mov    rbp,rax
    0x2088c3c: mov    rdi,rbp
    0x2088c3f: call   1f70f00 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2088c44: mov    rbx,rax
    0x2088c47: mov    rdi,rbp
    0x2088c4a: call   1e71510 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2088c4f: mov    r14,rax
    0x2088c52: cmp    rbx,r14
    0x2088c55: je     2088c8d
    0x2088c57: add    r14,0xffffffffffffff20
    0x2088c5e: xor    ebp,ebp
    0x2088c60: mov    rdi,rbx
    0x2088c63: call   1ecc860 <GameCore::AI::CityKnowledge::GetOwner() const@plt>
    0x2088c68: lea    rdx,[rbx+0xe0]
    0x2088c6f: mov    cl,0x1
    0x2088c71: cmp    eax,r13d
    0x2088c74: je     2088c78
    0x2088c76: mov    ecx,ebp
    0x2088c78: je     2088c84
    0x2088c7a: cmp    r14,rbx
    0x2088c7d: mov    rbx,rdx
    0x2088c80: mov    ebp,ecx
    0x2088c82: jne    2088c60
    0x2088c84: test   cl,0x1
    0x2088c87: jne    2088e59
    0x2088c8d: cmp    DWORD PTR [rsp+0x1c],0x1
    0x2088c92: jne    2088e3d
    0x2088c98: lea    rbx,[rsp+0x38]
    0x2088c9d: mov    esi,0xffffffff
    0x2088ca2: mov    rdi,rbx
    0x2088ca5: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2088caa: mov    rsi,QWORD PTR [rip+0x1a836d7]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x2088cb1: mov    rbp,QWORD PTR [rsp+0x10]
    0x2088cb6: mov    rdi,rbp
    0x2088cb9: jmp    2088f7a
    0x2088cbe: cmp    r14d,0x1
    0x2088cc2: jne    2088cd8
    0x2088cc4: mov    rsi,QWORD PTR [rip+0x1a836bd]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x2088ccb: mov    rdi,rbp
    0x2088cce: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2088cd3: jmp    2088f82
    0x2088cd8: mov    QWORD PTR [rsp+0x28],rdx
    0x2088cdd: mov    QWORD PTR [rsp+0x50],rcx
    0x2088ce2: mov    DWORD PTR [rsp+0x1c],r14d
    0x2088ce7: mov    QWORD PTR [rsp+0x58],r12
    0x2088cec: mov    QWORD PTR [rsp+0x10],rbp
    0x2088cf1: mov    rdi,r15
    0x2088cf4: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2088cf9: mov    r14,rax
    0x2088cfc: mov    QWORD PTR [rsp+0x20],r15
    0x2088d01: mov    rdi,r15
    0x2088d04: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x2088d09: mov    r15,rax
    0x2088d0c: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2088d11: mov    rdi,rax
    0x2088d14: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2088d19: mov    r12d,eax
    0x2088d1c: add    r12d,0xfffffffb
    0x2088d20: mov    ebp,0x1
    0x2088d25: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2088d30: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2088d35: mov    rdi,rax
    0x2088d38: call   1fb9790 <GameCore::Player::Manager::GetAliveMajorsCount() const@plt>
    0x2088d3d: cmp    ebp,eax
    0x2088d3f: jg     2088e3d
    0x2088d45: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2088d4a: mov    rdi,rax
    0x2088d4d: call   1f67580 <GameCore::Player::Manager::GetAliveMajorIDs() const@plt>
    0x2088d52: mov    rbx,rax
    0x2088d55: mov    rdi,rbx
    0x2088d58: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2088d5d: mov    r13,rax
    0x2088d60: mov    rdi,rbx
    0x2088d63: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2088d68: mov    rbx,rax
    0x2088d6b: mov    eax,0xffffffff
    0x2088d70: cmp    r13,rbx
    0x2088d73: je     2088de4
    0x2088d75: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2088d80: mov    esi,DWORD PTR [r13+0x0]
    0x2088d84: mov    rdi,r15
    0x2088d87: call   1f1b670 <GameCore::AI::Diplomatic::GetThreatRanking(GameCore::PlayerTypes) const@plt>
    0x2088d8c: cmp    eax,ebp
    0x2088d8e: jne    2088dc1
    0x2088d90: mov    esi,DWORD PTR [r13+0x0]
    0x2088d94: mov    rdi,r14
    0x2088d97: call   1e083b0 <GameCore::Player::Diplomacy::HasBeenDenouncedBy(GameCore::PlayerTypes) const@plt>
    0x2088d9c: test   al,al
    0x2088d9e: jne    2088de0
    0x2088da0: mov    esi,DWORD PTR [r13+0x0]
    0x2088da4: mov    rdi,r14
    0x2088da7: call   1ec31a0 <GameCore::Player::Diplomacy::HasDenounced(GameCore::PlayerTypes) const@plt>
    0x2088dac: test   al,al
    0x2088dae: je     2088dc1
    0x2088db0: mov    esi,DWORD PTR [r13+0x0]
    0x2088db4: mov    rdi,r14
    0x2088db7: call   1faee20 <GameCore::Player::Diplomacy::GetDenouncedTurn(GameCore::PlayerTypes) const@plt>
    0x2088dbc: cmp    eax,r12d
    0x2088dbf: jl     2088de0
    0x2088dc1: add    r13,0x4
    0x2088dc5: cmp    rbx,r13
    0x2088dc8: jne    2088d80
    0x2088dca: mov    eax,0xffffffff
    0x2088dcf: jmp    2088de4
    0x2088dd1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2088de0: mov    eax,DWORD PTR [r13+0x0]
    0x2088de4: add    ebp,0x1
    0x2088de7: cmp    eax,0xffffffff
    0x2088dea: je     2088d30
    0x2088df0: mov    r14d,eax
    0x2088df3: call   1f58e90 <GameCore::Game::DiplomaticRelations::Get()@plt>
    0x2088df8: mov    rbx,rax
    0x2088dfb: mov    rdi,QWORD PTR [rsp+0x20]
    0x2088e00: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2088e05: mov    rdi,rbx
    0x2088e08: mov    esi,r14d
    0x2088e0b: mov    edx,eax
    0x2088e0d: call   1e886d0 <GameCore::Game::DiplomaticRelations::IsAtWar(GameCore::PlayerTypes, GameCore::PlayerTypes) const@plt>
    0x2088e12: test   al,al
    0x2088e14: jne    2088e3d
    0x2088e16: call   1f58e90 <GameCore::Game::DiplomaticRelations::Get()@plt>
    0x2088e1b: mov    rbx,rax
    0x2088e1e: mov    rdi,QWORD PTR [rsp+0x28]
    0x2088e23: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2088e28: mov    rdi,rbx
    0x2088e2b: mov    esi,r14d
    0x2088e2e: mov    edx,eax
    0x2088e30: call   1e886d0 <GameCore::Game::DiplomaticRelations::IsAtWar(GameCore::PlayerTypes, GameCore::PlayerTypes) const@plt>
    0x2088e35: test   al,al
    0x2088e37: je     2088f94
    0x2088e3d: mov    rsi,QWORD PTR [rip+0x1a83544]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x2088e44: mov    rbx,QWORD PTR [rsp+0x10]
    0x2088e49: mov    rdi,rbx
    0x2088e4c: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2088e51: mov    rax,rbx
    0x2088e54: jmp    2088f85
    0x2088e59: cmp    DWORD PTR [rsp+0x1c],0x0
    0x2088e5e: je     2088ee6
    0x2088e64: cmp    DWORD PTR [r12],0xffffffff
    0x2088e69: mov    rbp,QWORD PTR [rsp+0x20]
    0x2088e6e: je     20890cd
    0x2088e74: mov    rdi,rbp
    0x2088e77: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x2088e7c: lea    r14,[rsp+0x60]
    0x2088e81: mov    rdi,r14
    0x2088e84: mov    rsi,rax
    0x2088e87: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x2088e8c: mov    DWORD PTR [rsp],0x0
    0x2088e93: lea    rbx,[rsp+0x38]
    0x2088e98: mov    esi,0x1d3fe969
    0x2088e9d: mov    ecx,0x5
    0x2088ea2: mov    rdi,rbx
    0x2088ea5: mov    rdx,r14
    0x2088ea8: mov    r8,rbp
    0x2088eab: mov    r9d,r13d
    0x2088eae: call   1ef0190 <GameCore::AI::ValueManager::Value(GameCore::WarTypes, FixedPointT<8u>, int, GameCore::Player::Instance const&, GameCore::PlayerTypes, bool)@plt>
    0x2088eb3: lea    rbp,[rsp+0x30]
    0x2088eb8: mov    esi,0x64
    0x2088ebd: mov    rdi,rbp
    0x2088ec0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2088ec5: mov    rdi,rbp
    0x2088ec8: mov    rsi,rbx
    0x2088ecb: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2088ed0: test   al,al
    0x2088ed2: cmovne rbx,rbp
    0x2088ed6: mov    rbp,QWORD PTR [rsp+0x10]
    0x2088edb: mov    rdi,rbp
    0x2088ede: mov    rsi,rbx
    0x2088ee1: jmp    2088cce
    0x2088ee6: mov    rbx,QWORD PTR [rsp+0x20]
    0x2088eeb: mov    rdi,rbx
    0x2088eee: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x2088ef3: lea    r14,[rsp+0x70]
    0x2088ef8: mov    rdi,r14
    0x2088efb: mov    rsi,rax
    0x2088efe: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x2088f03: mov    DWORD PTR [rsp],0x0
    0x2088f0a: lea    rbp,[rsp+0x30]
    0x2088f0f: mov    esi,0x1d3fe969
    0x2088f14: mov    ecx,0x5
    0x2088f19: mov    rdi,rbp
    0x2088f1c: mov    rdx,r14
    0x2088f1f: mov    r8,rbx
    0x2088f22: mov    r9d,r13d
    0x2088f25: call   1ef0190 <GameCore::AI::ValueManager::Value(GameCore::WarTypes, FixedPointT<8u>, int, GameCore::Player::Instance const&, GameCore::PlayerTypes, bool)@plt>
    0x2088f2a: lea    rbx,[rsp+0x68]
    0x2088f2f: mov    esi,0x64
    0x2088f34: mov    rdi,rbx
    0x2088f37: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2088f3c: mov    rdi,rbx
    0x2088f3f: mov    rsi,rbp
    0x2088f42: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2088f47: test   al,al
    0x2088f49: cmovne rbp,rbx
    0x2088f4d: lea    r14,[rsp+0x38]
    0x2088f52: mov    rdi,r14
    0x2088f55: mov    rsi,rbp
    0x2088f58: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2088f5d: lea    rbx,[rsp+0x30]
    0x2088f62: mov    esi,0xffffffff
    0x2088f67: mov    rdi,rbx
    0x2088f6a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2088f6f: mov    rbp,QWORD PTR [rsp+0x10]
    0x2088f74: mov    rdi,rbp
    0x2088f77: mov    rsi,r14
    0x2088f7a: mov    rdx,rbx
    0x2088f7d: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x2088f82: mov    rax,rbp
    0x2088f85: add    rsp,0x78
    0x2088f89: pop    rbx
    0x2088f8a: pop    r12
    0x2088f8c: pop    r13
    0x2088f8e: pop    r14
    0x2088f90: pop    r15
    0x2088f92: pop    rbp
    0x2088f93: ret
    0x2088f94: mov    r15,QWORD PTR [rsp+0x20]
    0x2088f99: mov    rdi,r15
    0x2088f9c: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2088fa1: mov    QWORD PTR [rsp],0x0
    0x2088fa9: mov    edx,0x1d3fe969
    0x2088fae: mov    ecx,0x1
    0x2088fb3: xor    r8d,r8d
    0x2088fb6: mov    r9d,0xffffffff
    0x2088fbc: mov    rdi,rax
    0x2088fbf: mov    esi,r14d
    0x2088fc2: call   1eabcc0 <GameCore::Player::Diplomacy::CanDeclareWarOn(GameCore::PlayerTypes, GameCore::WarTypes, bool, bool, int, Data::TypedVariantMap*) const@plt>
    0x2088fc7: test   al,al
    0x2088fc9: je     2088fff
    0x2088fcb: mov    rdi,QWORD PTR [rsp+0x28]
    0x2088fd0: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2088fd5: mov    QWORD PTR [rsp],0x0
    0x2088fdd: mov    edx,0x1d3fe969
    0x2088fe2: mov    ecx,0x1
    0x2088fe7: xor    r8d,r8d
    0x2088fea: mov    r9d,0xffffffff
    0x2088ff0: mov    rdi,rax
    0x2088ff3: mov    esi,r14d
    0x2088ff6: call   1eabcc0 <GameCore::Player::Diplomacy::CanDeclareWarOn(GameCore::PlayerTypes, GameCore::WarTypes, bool, bool, int, Data::TypedVariantMap*) const@plt>
    0x2088ffb: test   al,al
    0x2088ffd: jne    2089063
    0x2088fff: mov    rdi,r15
    0x2089002: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2089007: mov    QWORD PTR [rsp],0x0
    0x208900f: mov    edx,0x1d3fe969
    0x2089014: xor    ecx,ecx
    0x2089016: xor    r8d,r8d
    0x2089019: mov    r9d,0xffffffff
    0x208901f: mov    rdi,rax
    0x2089022: mov    esi,r14d
    0x2089025: call   1eabcc0 <GameCore::Player::Diplomacy::CanDeclareWarOn(GameCore::PlayerTypes, GameCore::WarTypes, bool, bool, int, Data::TypedVariantMap*) const@plt>
    0x208902a: test   al,al
    0x208902c: jne    2089063
    0x208902e: mov    rdi,QWORD PTR [rsp+0x28]
    0x2089033: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2089038: mov    QWORD PTR [rsp],0x0
    0x2089040: mov    edx,0x1d3fe969
    0x2089045: xor    ecx,ecx
    0x2089047: xor    r8d,r8d
    0x208904a: mov    r9d,0xffffffff
    0x2089050: mov    rdi,rax
    0x2089053: mov    esi,r14d
    0x2089056: call   1eabcc0 <GameCore::Player::Diplomacy::CanDeclareWarOn(GameCore::PlayerTypes, GameCore::WarTypes, bool, bool, int, Data::TypedVariantMap*) const@plt>
    0x208905b: test   al,al
    0x208905d: je     2088e3d
    0x2089063: call   1f58e90 <GameCore::Game::DiplomaticRelations::Get()@plt>
    0x2089068: mov    rbx,rax
    0x208906b: mov    rdi,QWORD PTR [rsp+0x28]
    0x2089070: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2089075: mov    rdi,rbx
    0x2089078: mov    esi,r14d
    0x208907b: mov    edx,eax
    0x208907d: call   1f495d0 <GameCore::Game::DiplomaticRelations::IsAllied(GameCore::PlayerTypes, GameCore::PlayerTypes) const@plt>
    0x2089082: test   al,al
    0x2089084: mov    rbp,QWORD PTR [rsp+0x10]
    0x2089089: jne    2088cc4
    0x208908f: mov    rdi,r15
    0x2089092: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2089097: cmp    r14d,eax
    0x208909a: je     2088cc4
    0x20890a0: mov    rdi,QWORD PTR [rsp+0x28]
    0x20890a5: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20890aa: cmp    r14d,eax
    0x20890ad: je     2088cc4
    0x20890b3: mov    rax,QWORD PTR [rsp+0x50]
    0x20890b8: mov    DWORD PTR [rax],r14d
    0x20890bb: mov    r12,QWORD PTR [rsp+0x58]
    0x20890c0: mov    ebx,r14d
    0x20890c3: mov    r14d,DWORD PTR [rsp+0x1c]
    0x20890c8: jmp    2088bf5
    0x20890cd: mov    rbp,QWORD PTR [rsp+0x10]
    0x20890d2: lea    rbx,[rsp+0x38]
    0x20890d7: mov    rdi,rbx
    0x20890da: call   1e146e0 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20890df: mov    esi,0x14
    0x20890e4: mov    rdi,rbx
    0x20890e7: call   1e44ee0 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x20890ec: mov    rsi,QWORD PTR [rip+0x1a8b165]        # 3b14258 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_FORMAL_WAR-0xec77c>
    0x20890f3: lea    rdi,[rsp+0x38]
    0x20890f8: call   1ea9240 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::DiplomaticActions const&)@plt>
    0x20890fd: mov    rsi,QWORD PTR [rip+0x1a869ec]        # 3b0faf0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_HOLY_WAR-0xf0ee8>
    0x2089104: lea    rdi,[rsp+0x38]
    0x2089109: call   1ea9240 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::DiplomaticActions const&)@plt>
    0x208910e: mov    rsi,QWORD PTR [rip+0x1a98d5b]        # 3b21e70 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR-0xdeb6c>
    0x2089115: lea    rdi,[rsp+0x38]
    0x208911a: call   1ea9240 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::DiplomaticActions const&)@plt>
    0x208911f: mov    rsi,QWORD PTR [rip+0x1a81c92]        # 3b0adb8 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR-0xf5c2c>
    0x2089126: lea    rdi,[rsp+0x38]
    0x208912b: call   1ea9240 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::DiplomaticActions const&)@plt>
    0x2089130: mov    rsi,QWORD PTR [rip+0x1a90299]        # 3b193d0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR-0xe7610>
    0x2089137: lea    rdi,[rsp+0x38]
    0x208913c: call   1ea9240 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::DiplomaticActions const&)@plt>
    0x2089141: mov    rsi,QWORD PTR [rip+0x1a8a6c8]        # 3b13810 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR-0xed1c0>
    0x2089148: lea    rdi,[rsp+0x38]
    0x208914d: call   1ea9240 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::DiplomaticActions const&)@plt>
    0x2089152: mov    rsi,QWORD PTR [rip+0x1a87a9f]        # 3b10bf8 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR-0xefdf0>
    0x2089159: lea    rdi,[rsp+0x38]
    0x208915e: call   1ea9240 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::DiplomaticActions const&)@plt>
    0x2089163: mov    r14,QWORD PTR [rip+0x1a7db36]        # 3b06ca0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR-0xf9d4c>
    0x208916a: lea    rdi,[rsp+0x38]
    0x208916f: mov    rsi,r14
    0x2089172: call   1ea9240 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::DiplomaticActions const&)@plt>
    0x2089177: mov    rbx,QWORD PTR [rip+0x1a98022]        # 3b211a0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION-0xdf850>
    0x208917e: lea    rdi,[rsp+0x38]
    0x2089183: mov    rsi,rbx
    0x2089186: call   1ea9240 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::DiplomaticActions const&)@plt>
    0x208918b: mov    r15,QWORD PTR [rip+0x1a933ce]        # 3b1c560 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR-0xe4494>
    0x2089192: lea    rdi,[rsp+0x38]
    0x2089197: mov    rsi,r15
    0x208919a: call   1ea9240 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::DiplomaticActions const&)@plt>
    0x208919f: xor    esi,esi
    0x20891a1: mov    rdi,rbp
    0x20891a4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20891a9: mov    rdi,QWORD PTR [rsp+0x20]
    0x20891ae: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x20891b3: lea    rsi,[rsp+0x38]
    0x20891b8: mov    ecx,0x1
    0x20891bd: xor    r8d,r8d
    0x20891c0: mov    rdi,rax
    0x20891c3: mov    edx,r13d
    0x20891c6: mov    r9,rbp
    0x20891c9: call   1f60510 <GameCore::AI::Diplomatic::GetBestAction(Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::PlayerTypes, bool, bool, FixedPointT<8u>*) const@plt>
    0x20891ce: mov    rdx,QWORD PTR [rip+0x1a8310b]        # 3b0c2e0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR-0xf46ec>
    0x20891d5: mov    ecx,0x4396d725
    0x20891da: cmp    eax,DWORD PTR [rdx]
    0x20891dc: je     208926f
    0x20891e2: mov    ecx,0x73b8c966
    0x20891e7: mov    rdx,QWORD PTR [rip+0x1a8b06a]        # 3b14258 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_FORMAL_WAR-0xec77c>
    0x20891ee: cmp    eax,DWORD PTR [rdx]
    0x20891f0: je     208926f
    0x20891f2: mov    ecx,0x9e5f2ae
    0x20891f7: mov    rdx,QWORD PTR [rip+0x1a868f2]        # 3b0faf0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_HOLY_WAR-0xf0ee8>
    0x20891fe: cmp    eax,DWORD PTR [rdx]
    0x2089200: je     208926f
    0x2089202: mov    ecx,0xfff75c0e
    0x2089207: mov    rdx,QWORD PTR [rip+0x1a98c62]        # 3b21e70 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR-0xdeb6c>
    0x208920e: cmp    eax,DWORD PTR [rdx]
    0x2089210: je     208926f
    0x2089212: mov    ecx,0x75729ccc
    0x2089217: mov    rdx,QWORD PTR [rip+0x1a81b9a]        # 3b0adb8 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR-0xf5c2c>
    0x208921e: cmp    eax,DWORD PTR [rdx]
    0x2089220: je     208926f
    0x2089222: mov    ecx,0x114b1c94
    0x2089227: mov    rdx,QWORD PTR [rip+0x1a901a2]        # 3b193d0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR-0xe7610>
    0x208922e: cmp    eax,DWORD PTR [rdx]
    0x2089230: je     208926f
    0x2089232: mov    ecx,0x21d37fe8
    0x2089237: mov    rdx,QWORD PTR [rip+0x1a8a5d2]        # 3b13810 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR-0xed1c0>
    0x208923e: cmp    eax,DWORD PTR [rdx]
    0x2089240: je     208926f
    0x2089242: mov    ecx,0x4599ae3f
    0x2089247: mov    rdx,QWORD PTR [rip+0x1a879aa]        # 3b10bf8 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR-0xefdf0>
    0x208924e: cmp    eax,DWORD PTR [rdx]
    0x2089250: je     208926f
    0x2089252: mov    ecx,0xd75800ed
    0x2089257: cmp    eax,DWORD PTR [r14]
    0x208925a: je     208926f
    0x208925c: mov    ecx,0x38eb3cec
    0x2089261: cmp    eax,DWORD PTR [rbx]
    0x2089263: je     208926f
    0x2089265: mov    ecx,0xab59e8ec
    0x208926a: cmp    eax,DWORD PTR [r15]
    0x208926d: jne    2089273
    0x208926f: mov    DWORD PTR [r12],ecx
    0x2089273: lea    rdi,[rsp+0x38]
    0x2089278: call   1f82b10 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x208927d: jmp    2088f82
    0x2089282: jmp    2089284
    0x2089284: mov    rbx,rax
    0x2089287: lea    rdi,[rsp+0x38]
    0x208928c: call   1f82b10 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2089291: mov    rdi,rbx
    0x2089294: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2088bd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::KeepPromiseDontConvertEvaluator
// XP2 pending 0x208bff0
GameCore::FixedPoint GameCore::AI::KeepPromiseDontConvertEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x208bff0: push   r15
    0x208bff2: push   r14
    0x208bff4: push   r13
    0x208bff6: push   r12
    0x208bff8: push   rbx
    0x208bff9: sub    rsp,0x20
    0x208bffd: mov    r14,rcx
    0x208c000: mov    r15,rdx
    0x208c003: mov    rbx,rdi
    0x208c006: mov    r13,QWORD PTR [rip+0x1a8013b]        # 3b0c148 <GameCore::AI::INDEX_DIPLOACTION_KEEP_PROMISE_DONT_CONVERT-0xf48cc>
    0x208c00d: mov    r8d,DWORD PTR [r13+0x0]
    0x208c011: call   1ec45b0 <GameCore::AI::DiploActions::GetActionCost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x208c016: mov    r8d,DWORD PTR [r13+0x0]
    0x208c01a: mov    DWORD PTR [rsp],0x0
    0x208c021: lea    r12,[rsp+0x18]
    0x208c026: xor    r9d,r9d
    0x208c029: mov    rdi,r12
    0x208c02c: mov    rdx,r15
    0x208c02f: mov    rcx,r14
    0x208c032: call   1f46f80 <GameCore::AI::DiploActions::GetThreatValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x208c037: mov    rdi,rbx
    0x208c03a: mov    rsi,r12
    0x208c03d: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x208c042: mov    r8d,DWORD PTR [r13+0x0]
    0x208c046: mov    DWORD PTR [rsp],0x1
    0x208c04d: lea    r12,[rsp+0x10]
    0x208c052: mov    r9d,0x2
    0x208c058: mov    rdi,r12
    0x208c05b: mov    rdx,r15
    0x208c05e: mov    rcx,r14
    0x208c061: call   1f866a0 <GameCore::AI::DiploActions::GetTrustValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x208c066: mov    rdi,rbx
    0x208c069: mov    rsi,r12
    0x208c06c: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x208c071: mov    rax,rbx
    0x208c074: add    rsp,0x20
    0x208c078: pop    rbx
    0x208c079: pop    r12
    0x208c07b: pop    r13
    0x208c07d: pop    r14
    0x208c07f: pop    r15
    0x208c081: ret
    */
    throw "TODO: reconstruct 0x208bff0";
}
// XP2 pending 0x2093530
GameCore::FixedPoint GameCore::AI::KeepPromiseDontConvertEvaluator::Desirability(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    /* XP2 assembly
    0x2093530: push   rbx
    0x2093531: mov    rbx,rdi
    0x2093534: xor    esi,esi
    0x2093536: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x209353b: mov    rax,rbx
    0x209353e: pop    rbx
    0x209353f: ret
    */
    throw "TODO: reconstruct 0x2093530";
}
// XP2 pending 0x208c090
bool GameCore::AI::KeepPromiseDontConvertEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    /* XP2 assembly
    0x208c090: push   r14
    0x208c092: push   rbx
    0x208c093: push   rax
    0x208c094: mov    rbx,rdi
    0x208c097: mov    DWORD PTR [rsp+0x4],0xffffffff
    0x208c09f: mov    rdi,rsi
    0x208c0a2: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x208c0a7: mov    r14,rax
    0x208c0aa: mov    rdi,rbx
    0x208c0ad: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208c0b2: lea    rcx,[rsp+0x4]
    0x208c0b7: mov    edx,0xef5ea8c1
    0x208c0bc: xor    r8d,r8d
    0x208c0bf: xor    r9d,r9d
    0x208c0c2: mov    rdi,r14
    0x208c0c5: mov    esi,eax
    0x208c0c7: call   1eef7c0 <GameCore::Player::Diplomacy::IsPromiseMade(GameCore::PlayerTypes, GameCore::PromiseTypes, int*, bool*, bool*) const@plt>
    0x208c0cc: xor    al,0x1
    0x208c0ce: add    rsp,0x8
    0x208c0d2: pop    rbx
    0x208c0d3: pop    r14
    0x208c0d5: ret
    */
    throw "TODO: reconstruct 0x208c090";
}
// XP2 pending 0x2093540
void GameCore::AI::KeepPromiseDontConvertEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    /* XP2 assembly
    0x2093540: ret
    */
    throw "TODO: reconstruct 0x2093540";
}
// XP2 pending 0x208c0e0
void GameCore::AI::KeepPromiseDontConvertEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x208c0e0: ret
    */
    throw "TODO: reconstruct 0x208c0e0";
}
// XP2 pending 0x2093550
GameCore::FixedPoint GameCore::AI::KeepPromiseDontConvertEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x2093550: push   rbx
    0x2093551: mov    rbx,rdi
    0x2093554: xor    esi,esi
    0x2093556: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x209355b: mov    rax,rbx
    0x209355e: pop    rbx
    0x209355f: ret
    */
    throw "TODO: reconstruct 0x2093550";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::KeepPromiseDontDigArtifactsEvaluator
// XP2 pending 0x208c0f0
GameCore::FixedPoint GameCore::AI::KeepPromiseDontDigArtifactsEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x208c0f0: push   r15
    0x208c0f2: push   r14
    0x208c0f4: push   r13
    0x208c0f6: push   r12
    0x208c0f8: push   rbx
    0x208c0f9: sub    rsp,0x20
    0x208c0fd: mov    r14,rcx
    0x208c100: mov    r15,rdx
    0x208c103: mov    rbx,rdi
    0x208c106: mov    r13,QWORD PTR [rip+0x1a79ddb]        # 3b05ee8 <GameCore::AI::INDEX_DIPLOACTION_KEEP_PROMISE_DONT_DIG_ARTIFACTS-0xfab30>
    0x208c10d: mov    r8d,DWORD PTR [r13+0x0]
    0x208c111: call   1ec45b0 <GameCore::AI::DiploActions::GetActionCost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x208c116: mov    r8d,DWORD PTR [r13+0x0]
    0x208c11a: mov    DWORD PTR [rsp],0x0
    0x208c121: lea    r12,[rsp+0x18]
    0x208c126: xor    r9d,r9d
    0x208c129: mov    rdi,r12
    0x208c12c: mov    rdx,r15
    0x208c12f: mov    rcx,r14
    0x208c132: call   1f46f80 <GameCore::AI::DiploActions::GetThreatValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x208c137: mov    rdi,rbx
    0x208c13a: mov    rsi,r12
    0x208c13d: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x208c142: mov    r8d,DWORD PTR [r13+0x0]
    0x208c146: mov    DWORD PTR [rsp],0x1
    0x208c14d: lea    r12,[rsp+0x10]
    0x208c152: mov    r9d,0x2
    0x208c158: mov    rdi,r12
    0x208c15b: mov    rdx,r15
    0x208c15e: mov    rcx,r14
    0x208c161: call   1f866a0 <GameCore::AI::DiploActions::GetTrustValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x208c166: mov    rdi,rbx
    0x208c169: mov    rsi,r12
    0x208c16c: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x208c171: mov    rax,rbx
    0x208c174: add    rsp,0x20
    0x208c178: pop    rbx
    0x208c179: pop    r12
    0x208c17b: pop    r13
    0x208c17d: pop    r14
    0x208c17f: pop    r15
    0x208c181: ret
    */
    throw "TODO: reconstruct 0x208c0f0";
}
// XP2 pending 0x2093560
GameCore::FixedPoint GameCore::AI::KeepPromiseDontDigArtifactsEvaluator::Desirability(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    /* XP2 assembly
    0x2093560: push   rbx
    0x2093561: mov    rbx,rdi
    0x2093564: xor    esi,esi
    0x2093566: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x209356b: mov    rax,rbx
    0x209356e: pop    rbx
    0x209356f: ret
    */
    throw "TODO: reconstruct 0x2093560";
}
// XP2 pending 0x208c190
bool GameCore::AI::KeepPromiseDontDigArtifactsEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    /* XP2 assembly
    0x208c190: push   r14
    0x208c192: push   rbx
    0x208c193: push   rax
    0x208c194: mov    rbx,rdi
    0x208c197: mov    DWORD PTR [rsp+0x4],0xffffffff
    0x208c19f: mov    rdi,rsi
    0x208c1a2: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x208c1a7: mov    r14,rax
    0x208c1aa: mov    rdi,rbx
    0x208c1ad: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208c1b2: lea    rcx,[rsp+0x4]
    0x208c1b7: mov    edx,0x1347b09f
    0x208c1bc: xor    r8d,r8d
    0x208c1bf: xor    r9d,r9d
    0x208c1c2: mov    rdi,r14
    0x208c1c5: mov    esi,eax
    0x208c1c7: call   1eef7c0 <GameCore::Player::Diplomacy::IsPromiseMade(GameCore::PlayerTypes, GameCore::PromiseTypes, int*, bool*, bool*) const@plt>
    0x208c1cc: xor    al,0x1
    0x208c1ce: add    rsp,0x8
    0x208c1d2: pop    rbx
    0x208c1d3: pop    r14
    0x208c1d5: ret
    */
    throw "TODO: reconstruct 0x208c190";
}
// XP2 pending 0x2093570
void GameCore::AI::KeepPromiseDontDigArtifactsEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    /* XP2 assembly
    0x2093570: ret
    */
    throw "TODO: reconstruct 0x2093570";
}
// XP2 pending 0x208c1e0
void GameCore::AI::KeepPromiseDontDigArtifactsEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x208c1e0: ret
    */
    throw "TODO: reconstruct 0x208c1e0";
}
// XP2 pending 0x2093580
GameCore::FixedPoint GameCore::AI::KeepPromiseDontDigArtifactsEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x2093580: push   rbx
    0x2093581: mov    rbx,rdi
    0x2093584: xor    esi,esi
    0x2093586: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x209358b: mov    rax,rbx
    0x209358e: pop    rbx
    0x209358f: ret
    */
    throw "TODO: reconstruct 0x2093580";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::KeepPromiseDontSettleTooNearEvaluator
// XP2 pending 0x208c1f0
GameCore::FixedPoint GameCore::AI::KeepPromiseDontSettleTooNearEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x208c1f0: push   r15
    0x208c1f2: push   r14
    0x208c1f4: push   r13
    0x208c1f6: push   r12
    0x208c1f8: push   rbx
    0x208c1f9: sub    rsp,0x20
    0x208c1fd: mov    r14,rcx
    0x208c200: mov    r15,rdx
    0x208c203: mov    rbx,rdi
    0x208c206: mov    r13,QWORD PTR [rip+0x1a8b23b]        # 3b17448 <GameCore::AI::INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SETTLE_TOO_NEAR-0xe95d4>
    0x208c20d: mov    r8d,DWORD PTR [r13+0x0]
    0x208c211: call   1ec45b0 <GameCore::AI::DiploActions::GetActionCost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x208c216: mov    r8d,DWORD PTR [r13+0x0]
    0x208c21a: mov    DWORD PTR [rsp],0x0
    0x208c221: lea    r12,[rsp+0x18]
    0x208c226: xor    r9d,r9d
    0x208c229: mov    rdi,r12
    0x208c22c: mov    rdx,r15
    0x208c22f: mov    rcx,r14
    0x208c232: call   1f46f80 <GameCore::AI::DiploActions::GetThreatValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x208c237: mov    rdi,rbx
    0x208c23a: mov    rsi,r12
    0x208c23d: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x208c242: mov    r8d,DWORD PTR [r13+0x0]
    0x208c246: mov    DWORD PTR [rsp],0x1
    0x208c24d: lea    r12,[rsp+0x10]
    0x208c252: mov    r9d,0x2
    0x208c258: mov    rdi,r12
    0x208c25b: mov    rdx,r15
    0x208c25e: mov    rcx,r14
    0x208c261: call   1f866a0 <GameCore::AI::DiploActions::GetTrustValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x208c266: mov    rdi,rbx
    0x208c269: mov    rsi,r12
    0x208c26c: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x208c271: mov    rax,rbx
    0x208c274: add    rsp,0x20
    0x208c278: pop    rbx
    0x208c279: pop    r12
    0x208c27b: pop    r13
    0x208c27d: pop    r14
    0x208c27f: pop    r15
    0x208c281: ret
    */
    throw "TODO: reconstruct 0x208c1f0";
}
// XP2 pending 0x2093590
GameCore::FixedPoint GameCore::AI::KeepPromiseDontSettleTooNearEvaluator::Desirability(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    /* XP2 assembly
    0x2093590: push   rbx
    0x2093591: mov    rbx,rdi
    0x2093594: xor    esi,esi
    0x2093596: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x209359b: mov    rax,rbx
    0x209359e: pop    rbx
    0x209359f: ret
    */
    throw "TODO: reconstruct 0x2093590";
}
// XP2 pending 0x208c290
bool GameCore::AI::KeepPromiseDontSettleTooNearEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    /* XP2 assembly
    0x208c290: push   r14
    0x208c292: push   rbx
    0x208c293: push   rax
    0x208c294: mov    rbx,rdi
    0x208c297: mov    DWORD PTR [rsp+0x4],0xffffffff
    0x208c29f: mov    rdi,rsi
    0x208c2a2: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x208c2a7: mov    r14,rax
    0x208c2aa: mov    rdi,rbx
    0x208c2ad: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208c2b2: lea    rcx,[rsp+0x4]
    0x208c2b7: mov    edx,0xfadf5055
    0x208c2bc: xor    r8d,r8d
    0x208c2bf: xor    r9d,r9d
    0x208c2c2: mov    rdi,r14
    0x208c2c5: mov    esi,eax
    0x208c2c7: call   1eef7c0 <GameCore::Player::Diplomacy::IsPromiseMade(GameCore::PlayerTypes, GameCore::PromiseTypes, int*, bool*, bool*) const@plt>
    0x208c2cc: xor    al,0x1
    0x208c2ce: add    rsp,0x8
    0x208c2d2: pop    rbx
    0x208c2d3: pop    r14
    0x208c2d5: ret
    */
    throw "TODO: reconstruct 0x208c290";
}
// XP2 pending 0x20935a0
void GameCore::AI::KeepPromiseDontSettleTooNearEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    /* XP2 assembly
    0x20935a0: ret
    */
    throw "TODO: reconstruct 0x20935a0";
}
// XP2 pending 0x208c2e0
void GameCore::AI::KeepPromiseDontSettleTooNearEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x208c2e0: ret
    */
    throw "TODO: reconstruct 0x208c2e0";
}
// XP2 pending 0x20935b0
GameCore::FixedPoint GameCore::AI::KeepPromiseDontSettleTooNearEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x20935b0: push   rbx
    0x20935b1: mov    rbx,rdi
    0x20935b4: xor    esi,esi
    0x20935b6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20935bb: mov    rax,rbx
    0x20935be: pop    rbx
    0x20935bf: ret
    */
    throw "TODO: reconstruct 0x20935b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::KeepPromiseDontSpyEvaluator
// XP2 pending 0x208bef0
GameCore::FixedPoint GameCore::AI::KeepPromiseDontSpyEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x208bef0: push   r15
    0x208bef2: push   r14
    0x208bef4: push   r13
    0x208bef6: push   r12
    0x208bef8: push   rbx
    0x208bef9: sub    rsp,0x20
    0x208befd: mov    r14,rcx
    0x208bf00: mov    r15,rdx
    0x208bf03: mov    rbx,rdi
    0x208bf06: mov    r13,QWORD PTR [rip+0x1a80893]        # 3b0c7a0 <GameCore::AI::INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SPY-0xf4270>
    0x208bf0d: mov    r8d,DWORD PTR [r13+0x0]
    0x208bf11: call   1ec45b0 <GameCore::AI::DiploActions::GetActionCost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x208bf16: mov    r8d,DWORD PTR [r13+0x0]
    0x208bf1a: mov    DWORD PTR [rsp],0x0
    0x208bf21: lea    r12,[rsp+0x18]
    0x208bf26: xor    r9d,r9d
    0x208bf29: mov    rdi,r12
    0x208bf2c: mov    rdx,r15
    0x208bf2f: mov    rcx,r14
    0x208bf32: call   1f46f80 <GameCore::AI::DiploActions::GetThreatValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x208bf37: mov    rdi,rbx
    0x208bf3a: mov    rsi,r12
    0x208bf3d: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x208bf42: mov    r8d,DWORD PTR [r13+0x0]
    0x208bf46: mov    DWORD PTR [rsp],0x1
    0x208bf4d: lea    r12,[rsp+0x10]
    0x208bf52: mov    r9d,0x2
    0x208bf58: mov    rdi,r12
    0x208bf5b: mov    rdx,r15
    0x208bf5e: mov    rcx,r14
    0x208bf61: call   1f866a0 <GameCore::AI::DiploActions::GetTrustValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x208bf66: mov    rdi,rbx
    0x208bf69: mov    rsi,r12
    0x208bf6c: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x208bf71: mov    rax,rbx
    0x208bf74: add    rsp,0x20
    0x208bf78: pop    rbx
    0x208bf79: pop    r12
    0x208bf7b: pop    r13
    0x208bf7d: pop    r14
    0x208bf7f: pop    r15
    0x208bf81: ret
    */
    throw "TODO: reconstruct 0x208bef0";
}
// XP2 pending 0x2093500
GameCore::FixedPoint GameCore::AI::KeepPromiseDontSpyEvaluator::Desirability(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    /* XP2 assembly
    0x2093500: push   rbx
    0x2093501: mov    rbx,rdi
    0x2093504: xor    esi,esi
    0x2093506: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x209350b: mov    rax,rbx
    0x209350e: pop    rbx
    0x209350f: ret
    */
    throw "TODO: reconstruct 0x2093500";
}
// XP2 pending 0x208bf90
bool GameCore::AI::KeepPromiseDontSpyEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    /* XP2 assembly
    0x208bf90: push   r14
    0x208bf92: push   rbx
    0x208bf93: push   rax
    0x208bf94: mov    rbx,rdi
    0x208bf97: mov    DWORD PTR [rsp+0x4],0xffffffff
    0x208bf9f: mov    rdi,rsi
    0x208bfa2: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x208bfa7: mov    r14,rax
    0x208bfaa: mov    rdi,rbx
    0x208bfad: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208bfb2: lea    rcx,[rsp+0x4]
    0x208bfb7: mov    edx,0xc298a89c
    0x208bfbc: xor    r8d,r8d
    0x208bfbf: xor    r9d,r9d
    0x208bfc2: mov    rdi,r14
    0x208bfc5: mov    esi,eax
    0x208bfc7: call   1eef7c0 <GameCore::Player::Diplomacy::IsPromiseMade(GameCore::PlayerTypes, GameCore::PromiseTypes, int*, bool*, bool*) const@plt>
    0x208bfcc: add    rsp,0x8
    0x208bfd0: pop    rbx
    0x208bfd1: pop    r14
    0x208bfd3: ret
    */
    throw "TODO: reconstruct 0x208bf90";
}
// XP2 pending 0x2093510
void GameCore::AI::KeepPromiseDontSpyEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    /* XP2 assembly
    0x2093510: ret
    */
    throw "TODO: reconstruct 0x2093510";
}
// XP2 pending 0x208bfe0
void GameCore::AI::KeepPromiseDontSpyEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x208bfe0: ret
    */
    throw "TODO: reconstruct 0x208bfe0";
}
// XP2 pending 0x2093520
GameCore::FixedPoint GameCore::AI::KeepPromiseDontSpyEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x2093520: push   rbx
    0x2093521: mov    rbx,rdi
    0x2093524: xor    esi,esi
    0x2093526: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x209352b: mov    rax,rbx
    0x209352e: pop    rbx
    0x209352f: ret
    */
    throw "TODO: reconstruct 0x2093520";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::MakeAllianceEvaluator
// XP2 pending 0x2089720
GameCore::FixedPoint GameCore::AI::MakeAllianceEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x2089720: push   rbp
    0x2089721: push   r15
    0x2089723: push   r14
    0x2089725: push   r13
    0x2089727: push   r12
    0x2089729: push   rbx
    0x208972a: sub    rsp,0x28
    0x208972e: mov    rbx,rcx
    0x2089731: mov    r12,rdx
    0x2089734: mov    r13,rsi
    0x2089737: mov    r15,rdi
    0x208973a: mov    rdi,r12
    0x208973d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2089742: mov    rdi,rbx
    0x2089745: mov    esi,eax
    0x2089747: call   1ea4cf0 <GameCore::AI::Diplomatic::IsMajorThreat(GameCore::PlayerTypes) const@plt>
    0x208974c: test   al,al
    0x208974e: je     2089764
    0x2089750: mov    rsi,QWORD PTR [rip+0x1a82c31]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x2089757: mov    rdi,r15
    0x208975a: call   1e27920 <FixedPointT<8u>::operator-() const@plt>
    0x208975f: jmp    2089815
    0x2089764: mov    rbp,QWORD PTR [rip+0x1a98755]        # 3b21ec0 <GameCore::AI::INDEX_DIPLOACTION_ALLIANCE-0xdeab4>
    0x208976b: mov    r8d,DWORD PTR [rbp+0x0]
    0x208976f: lea    r14,[rsp+0x20]
    0x2089774: mov    rdi,r14
    0x2089777: mov    rsi,r13
    0x208977a: mov    rdx,r12
    0x208977d: mov    rcx,rbx
    0x2089780: call   1ec45b0 <GameCore::AI::DiploActions::GetActionCost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x2089785: mov    r8d,DWORD PTR [rbp+0x0]
    0x2089789: mov    DWORD PTR [rsp],0x1
    0x2089790: lea    rbp,[rsp+0x18]
    0x2089795: mov    r9d,0x1
    0x208979b: mov    rdi,rbp
    0x208979e: mov    rdx,r12
    0x20897a1: mov    rcx,rbx
    0x20897a4: call   1f866a0 <GameCore::AI::DiploActions::GetTrustValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x20897a9: mov    rdi,r14
    0x20897ac: mov    rsi,rbp
    0x20897af: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x20897b4: mov    rdi,r13
    0x20897b7: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20897bc: mov    rdi,rbx
    0x20897bf: mov    esi,eax
    0x20897c1: call   1f1b670 <GameCore::AI::Diplomatic::GetThreatRanking(GameCore::PlayerTypes) const@plt>
    0x20897c6: mov    ebp,eax
    0x20897c8: mov    rdi,r12
    0x20897cb: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20897d0: mov    rdi,rbx
    0x20897d3: mov    esi,eax
    0x20897d5: call   1f1b670 <GameCore::AI::Diplomatic::GetThreatRanking(GameCore::PlayerTypes) const@plt>
    0x20897da: cmp    eax,ebp
    0x20897dc: cmovle ebp,eax
    0x20897df: mov    rdi,rbx
    0x20897e2: call   1f11850 <GameCore::AI::Diplomatic::GetNumMajorsMet() const@plt>
    0x20897e7: neg    ebp
    0x20897e9: lea    eax,[rax+rbp*1]
    0x20897ec: add    eax,0x1
    0x20897ef: lea    esi,[rax+rax*4]
    0x20897f2: lea    rbx,[rsp+0x10]
    0x20897f7: mov    rdi,rbx
    0x20897fa: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20897ff: mov    rdi,r14
    0x2089802: mov    rsi,rbx
    0x2089805: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x208980a: mov    rdi,r15
    0x208980d: mov    rsi,r14
    0x2089810: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2089815: mov    rax,r15
    0x2089818: add    rsp,0x28
    0x208981c: pop    rbx
    0x208981d: pop    r12
    0x208981f: pop    r13
    0x2089821: pop    r14
    0x2089823: pop    r15
    0x2089825: pop    rbp
    0x2089826: ret
    */
    throw "TODO: reconstruct 0x2089720";
}
// XP2 pending 0x2089830
GameCore::FixedPoint GameCore::AI::MakeAllianceEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x2089830: push   rbp
    0x2089831: push   r15
    0x2089833: push   r14
    0x2089835: push   r13
    0x2089837: push   r12
    0x2089839: push   rbx
    0x208983a: sub    rsp,0x28
    0x208983e: mov    rbx,rcx
    0x2089841: mov    r12,rdx
    0x2089844: mov    r13,rsi
    0x2089847: mov    r15,rdi
    0x208984a: mov    rdi,r12
    0x208984d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2089852: mov    rdi,rbx
    0x2089855: mov    esi,eax
    0x2089857: call   1ea4cf0 <GameCore::AI::Diplomatic::IsMajorThreat(GameCore::PlayerTypes) const@plt>
    0x208985c: test   al,al
    0x208985e: je     208986f
    0x2089860: xor    esi,esi
    0x2089862: mov    rdi,r15
    0x2089865: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208986a: jmp    2089920
    0x208986f: mov    rbp,QWORD PTR [rip+0x1a9864a]        # 3b21ec0 <GameCore::AI::INDEX_DIPLOACTION_ALLIANCE-0xdeab4>
    0x2089876: mov    r8d,DWORD PTR [rbp+0x0]
    0x208987a: lea    r14,[rsp+0x20]
    0x208987f: mov    rdi,r14
    0x2089882: mov    rsi,r13
    0x2089885: mov    rdx,r12
    0x2089888: mov    rcx,rbx
    0x208988b: call   1f69890 <GameCore::AI::DiploActions::GetActionWorth(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x2089890: mov    r8d,DWORD PTR [rbp+0x0]
    0x2089894: mov    DWORD PTR [rsp],0x1
    0x208989b: lea    rbp,[rsp+0x18]
    0x20898a0: mov    r9d,0x1
    0x20898a6: mov    rdi,rbp
    0x20898a9: mov    rdx,r12
    0x20898ac: mov    rcx,rbx
    0x20898af: call   1f866a0 <GameCore::AI::DiploActions::GetTrustValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x20898b4: mov    rdi,r14
    0x20898b7: mov    rsi,rbp
    0x20898ba: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20898bf: mov    rdi,r13
    0x20898c2: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20898c7: mov    rdi,rbx
    0x20898ca: mov    esi,eax
    0x20898cc: call   1f1b670 <GameCore::AI::Diplomatic::GetThreatRanking(GameCore::PlayerTypes) const@plt>
    0x20898d1: mov    ebp,eax
    0x20898d3: mov    rdi,r12
    0x20898d6: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20898db: mov    rdi,rbx
    0x20898de: mov    esi,eax
    0x20898e0: call   1f1b670 <GameCore::AI::Diplomatic::GetThreatRanking(GameCore::PlayerTypes) const@plt>
    0x20898e5: cmp    eax,ebp
    0x20898e7: cmovle ebp,eax
    0x20898ea: mov    rdi,rbx
    0x20898ed: call   1f11850 <GameCore::AI::Diplomatic::GetNumMajorsMet() const@plt>
    0x20898f2: neg    ebp
    0x20898f4: lea    eax,[rax+rbp*1]
    0x20898f7: add    eax,0x1
    0x20898fa: lea    esi,[rax+rax*4]
    0x20898fd: lea    rbx,[rsp+0x10]
    0x2089902: mov    rdi,rbx
    0x2089905: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208990a: mov    rdi,r14
    0x208990d: mov    rsi,rbx
    0x2089910: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2089915: mov    rdi,r15
    0x2089918: mov    rsi,r14
    0x208991b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2089920: mov    rax,r15
    0x2089923: add    rsp,0x28
    0x2089927: pop    rbx
    0x2089928: pop    r12
    0x208992a: pop    r13
    0x208992c: pop    r14
    0x208992e: pop    r15
    0x2089930: pop    rbp
    0x2089931: ret
    */
    throw "TODO: reconstruct 0x2089830";
}
// XP2 pending 0x2089940
bool GameCore::AI::MakeAllianceEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent, bool) {
    /* XP2 assembly
    0x2089940: xor    eax,eax
    0x2089942: ret
    */
    throw "TODO: reconstruct 0x2089940";
}
// XP2 pending 0x2092f10
void GameCore::AI::MakeAllianceEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    /* XP2 assembly
    0x2092f10: ret
    */
    throw "TODO: reconstruct 0x2092f10";
}
// XP2 pending 0x2089950
void GameCore::AI::MakeAllianceEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x2089950: ret
    */
    throw "TODO: reconstruct 0x2089950";
}
// XP2 pending 0x2092f20
GameCore::FixedPoint GameCore::AI::MakeAllianceEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x2092f20: push   rbx
    0x2092f21: mov    rbx,rdi
    0x2092f24: xor    esi,esi
    0x2092f26: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2092f2b: mov    rax,rbx
    0x2092f2e: pop    rbx
    0x2092f2f: ret
    */
    throw "TODO: reconstruct 0x2092f20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::MinorCivWarEvaluator
// XP2 pending 0x20935e0
GameCore::FixedPoint GameCore::AI::MinorCivWarEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    /* XP2 assembly
    0x20935e0: push   rbx
    0x20935e1: mov    rbx,rdi
    0x20935e4: xor    esi,esi
    0x20935e6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20935eb: mov    rax,rbx
    0x20935ee: pop    rbx
    0x20935ef: ret
    */
    throw "TODO: reconstruct 0x20935e0";
}
// XP2 pending 0x208b430
GameCore::FixedPoint GameCore::AI::MinorCivWarEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x208b430: push   rbp
    0x208b431: push   r15
    0x208b433: push   r14
    0x208b435: push   r13
    0x208b437: push   r12
    0x208b439: push   rbx
    0x208b43a: sub    rsp,0x38
    0x208b43e: mov    rbp,rcx
    0x208b441: mov    r12,rdx
    0x208b444: mov    r14,rsi
    0x208b447: mov    r13,rdi
    0x208b44a: mov    rbx,QWORD PTR [rip+0x1a7b437]        # 3b06888 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_WAR_MINOR_CIV-0xfa140>
    0x208b451: mov    esi,DWORD PTR [rbx]
    0x208b453: mov    rdi,rbp
    0x208b456: call   1f26950 <GameCore::AI::Diplomatic::GetActionDesirability(GameCore::AI::DiplomaticActions) const@plt>
    0x208b45b: mov    r15d,eax
    0x208b45e: test   r15d,r15d
    0x208b461: je     208b48d
    0x208b463: cmp    r15d,0xffffffff
    0x208b467: je     208b4aa
    0x208b469: mov    rdi,r12
    0x208b46c: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x208b471: test   al,al
    0x208b473: jne    208b481
    0x208b475: mov    rdi,r12
    0x208b478: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x208b47d: test   al,al
    0x208b47f: je     208b4cb
    0x208b481: xor    esi,esi
    0x208b483: mov    rdi,r13
    0x208b486: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208b48b: jmp    208b4b9
    0x208b48d: mov    rdi,r12
    0x208b490: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b495: mov    edx,DWORD PTR [rbx]
    0x208b497: mov    rdi,rbp
    0x208b49a: mov    esi,eax
    0x208b49c: call   1e6c880 <GameCore::AI::Diplomatic::GetPartnerActionPreference(GameCore::PlayerTypes, GameCore::AI::DiplomaticActions) const@plt>
    0x208b4a1: mov    r15d,eax
    0x208b4a4: cmp    r15d,0xffffffff
    0x208b4a8: jne    208b469
    0x208b4aa: mov    rsi,QWORD PTR [rip+0x1a80ed7]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x208b4b1: mov    rdi,r13
    0x208b4b4: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x208b4b9: mov    rax,r13
    0x208b4bc: add    rsp,0x38
    0x208b4c0: pop    rbx
    0x208b4c1: pop    r12
    0x208b4c3: pop    r13
    0x208b4c5: pop    r14
    0x208b4c7: pop    r15
    0x208b4c9: pop    rbp
    0x208b4ca: ret
    0x208b4cb: mov    rdi,r12
    0x208b4ce: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x208b4d3: mov    rbx,rax
    0x208b4d6: mov    rdi,r14
    0x208b4d9: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b4de: mov    QWORD PTR [rsp+0x28],rbx
    0x208b4e3: mov    rdi,rbx
    0x208b4e6: mov    esi,eax
    0x208b4e8: call   1fb9078 <GameCore::Player::Influence::GetTokensReceived(GameCore::PlayerTypes) const@plt>
    0x208b4ed: mov    QWORD PTR [rsp+0x20],rax
    0x208b4f2: mov    rdi,r14
    0x208b4f5: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x208b4fa: lea    rbp,[rsp+0x30]
    0x208b4ff: mov    rdi,rbp
    0x208b502: mov    rsi,rax
    0x208b505: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x208b50a: mov    rdi,r12
    0x208b50d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b512: xor    ebx,ebx
    0x208b514: cmp    r15d,0x1
    0x208b518: sete   bl
    0x208b51b: sub    rsp,0x8
    0x208b51f: lea    rdi,[rsp+0x10]
    0x208b524: mov    esi,0x4396d725
    0x208b529: mov    ecx,0x5
    0x208b52e: mov    rdx,rbp
    0x208b531: mov    r8,r14
    0x208b534: mov    r9d,eax
    0x208b537: push   rbx
    0x208b538: call   1ef0190 <GameCore::AI::ValueManager::Value(GameCore::WarTypes, FixedPointT<8u>, int, GameCore::Player::Instance const&, GameCore::PlayerTypes, bool)@plt>
    0x208b53d: add    rsp,0x10
    0x208b541: mov    rdi,rsp
    0x208b544: xor    esi,esi
    0x208b546: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208b54b: cmp    r15d,0x1
    0x208b54f: je     208b642
    0x208b555: mov    rdi,r14
    0x208b558: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x208b55d: lea    rdi,[rsp+0x18]
    0x208b562: mov    rsi,rax
    0x208b565: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x208b56a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x208b56f: mov    rdi,rax
    0x208b572: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x208b577: mov    esi,0x1
    0x208b57c: mov    rdi,rax
    0x208b57f: call   1fa8750 <GameCore::AI::GlobalAi::GetHorizon(GameCore::AI::ValueHorizon) const@plt>
    0x208b584: mov    ebp,eax
    0x208b586: mov    rdi,r12
    0x208b589: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x208b58e: mov    rdi,rax
    0x208b591: call   1e949b0 <GameCore::AI::Diplomatic::GetInfluenceModifiers() const@plt>
    0x208b596: lea    rbx,[rsp+0x10]
    0x208b59b: mov    ecx,0x5
    0x208b5a0: mov    rdi,rbx
    0x208b5a3: mov    rsi,QWORD PTR [rsp+0x20]
    0x208b5a8: lea    rdx,[rsp+0x18]
    0x208b5ad: mov    r8d,ebp
    0x208b5b0: mov    r9,r14
    0x208b5b3: push   rax
    0x208b5b4: push   r12
    0x208b5b6: call   1e1eb80 <GameCore::AI::ValueManager::InfluenceValue(int, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::Player::Instance const&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x208b5bb: add    rsp,0x10
    0x208b5bf: mov    rdi,rsp
    0x208b5c2: mov    rsi,rbx
    0x208b5c5: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x208b5ca: mov    rdi,r12
    0x208b5cd: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x208b5d2: mov    rdi,rax
    0x208b5d5: call   1fb8c08 <GameCore::Player::Influence::GetSuzerain() const@plt>
    0x208b5da: mov    ebx,eax
    0x208b5dc: cmp    ebx,0xffffffff
    0x208b5df: je     208b642
    0x208b5e1: mov    rdi,r14
    0x208b5e4: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x208b5e9: mov    rdi,rax
    0x208b5ec: mov    esi,ebx
    0x208b5ee: call   1fb9230 <GameCore::Player::Diplomacy::HasAllied(GameCore::PlayerTypes) const@plt>
    0x208b5f3: test   al,al
    0x208b5f5: je     208b60f
    0x208b5f7: lea    rdi,[rsp+0x8]
    0x208b5fc: xor    esi,esi
    0x208b5fe: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x208b603: lea    rbx,[rsp+0x10]
    0x208b608: mov    esi,0x320
    0x208b60d: jmp    208b62f
    0x208b60f: mov    rdi,r14
    0x208b612: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x208b617: mov    rdi,rax
    0x208b61a: mov    esi,ebx
    0x208b61c: call   1fb96e8 <GameCore::Player::Diplomacy::HasDeclaredFriendship(GameCore::PlayerTypes) const@plt>
    0x208b621: test   al,al
    0x208b623: je     208b642
    0x208b625: lea    rbx,[rsp+0x10]
    0x208b62a: mov    esi,0xc8
    0x208b62f: mov    rdi,rbx
    0x208b632: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208b637: mov    rdi,rsp
    0x208b63a: mov    rsi,rbx
    0x208b63d: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x208b642: mov    rax,QWORD PTR [rsp+0x20]
    0x208b647: cmp    eax,0x2
    0x208b64a: mov    rbp,rax
    0x208b64d: jl     208b67e
    0x208b64f: xor    ebx,ebx
    0x208b651: cmp    r15d,0x1
    0x208b655: setne  bl
    0x208b658: mov    rdi,QWORD PTR [rsp+0x28]
    0x208b65d: call   1fb95b0 <GameCore::Player::Influence::GetMostTokensReceived() const@plt>
    0x208b662: lea    ecx,[rbp+rbx*2+0x0]
    0x208b666: cmp    eax,ecx
    0x208b668: jle    208b481
    0x208b66e: cmp    r15d,0x1
    0x208b672: jne    208b693
    0x208b674: lea    rsi,[rsp+0x8]
    0x208b679: jmp    208b4b1
    0x208b67e: lea    rsi,[rsp+0x8]
    0x208b683: mov    rdx,rsp
    0x208b686: mov    rdi,r13
    0x208b689: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x208b68e: jmp    208b4b9
    0x208b693: mov    rdi,r14
    0x208b696: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x208b69b: mov    r12,rax
    0x208b69e: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x208b6a3: mov    rdi,rax
    0x208b6a6: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x208b6ab: mov    rbx,rax
    0x208b6ae: mov    rdi,rbx
    0x208b6b1: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x208b6b6: mov    rbp,rax
    0x208b6b9: mov    rdi,rbx
    0x208b6bc: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x208b6c1: mov    r15,rax
    0x208b6c4: cmp    rbp,r15
    0x208b6c7: je     208b481
    0x208b6cd: nop    DWORD PTR [rax]
    0x208b6d0: mov    rdi,QWORD PTR [rsp+0x28]
    0x208b6d5: call   1fb8c08 <GameCore::Player::Influence::GetSuzerain() const@plt>
    0x208b6da: mov    ebx,eax
    0x208b6dc: mov    rdi,QWORD PTR [rbp+0x0]
    0x208b6e0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b6e5: cmp    ebx,eax
    0x208b6e7: jne    208b730
    0x208b6e9: mov    rax,QWORD PTR [r12]
    0x208b6ed: mov    rbx,QWORD PTR [rax+0x58]
    0x208b6f1: mov    rdi,QWORD PTR [rbp+0x0]
    0x208b6f5: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b6fa: mov    rdi,r12
    0x208b6fd: mov    esi,eax
    0x208b6ff: call   rbx
    0x208b701: cmp    eax,0xfffffffb
    0x208b704: jl     208b674
    0x208b70a: mov    rdi,r14
    0x208b70d: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x208b712: mov    rbx,rax
    0x208b715: mov    rdi,QWORD PTR [rbp+0x0]
    0x208b719: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b71e: mov    rdi,rbx
    0x208b721: mov    esi,eax
    0x208b723: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x208b728: test   al,al
    0x208b72a: jne    208b674
    0x208b730: add    rbp,0x8
    0x208b734: cmp    r15,rbp
    0x208b737: jne    208b6d0
    0x208b739: jmp    208b481
    */
    throw "TODO: reconstruct 0x208b430";
}
// XP2 pending 0x208b740
bool GameCore::AI::MinorCivWarEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    /* XP2 assembly
    0x208b740: push   r15
    0x208b742: push   r14
    0x208b744: push   rbx
    0x208b745: sub    rsp,0x10
    0x208b749: mov    r14,rsi
    0x208b74c: mov    r15,rdi
    0x208b74f: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x208b754: mov    rbx,rax
    0x208b757: mov    rdi,r14
    0x208b75a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b75f: mov    QWORD PTR [rsp],0x0
    0x208b767: mov    edx,0x4396d725
    0x208b76c: xor    ecx,ecx
    0x208b76e: xor    r8d,r8d
    0x208b771: mov    r9d,0xffffffff
    0x208b777: mov    rdi,rbx
    0x208b77a: mov    esi,eax
    0x208b77c: call   1eabcc0 <GameCore::Player::Diplomacy::CanDeclareWarOn(GameCore::PlayerTypes, GameCore::WarTypes, bool, bool, int, Data::TypedVariantMap*) const@plt>
    0x208b781: test   al,al
    0x208b783: je     208b7bb
    0x208b785: mov    rdi,r15
    0x208b788: call   1e9f9c0 <GameCore::Player::Instance::GetMilitaryAI() const@plt>
    0x208b78d: mov    rbx,rax
    0x208b790: mov    rdi,r14
    0x208b793: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b798: mov    edx,0x1
    0x208b79d: mov    ecx,0x2
    0x208b7a2: mov    r8d,0x5
    0x208b7a8: mov    rdi,rbx
    0x208b7ab: mov    esi,eax
    0x208b7ad: add    rsp,0x10
    0x208b7b1: pop    rbx
    0x208b7b2: pop    r14
    0x208b7b4: pop    r15
    0x208b7b6: jmp    1fb8d90 <GameCore::AI::Military::HasOperationAgainst(GameCore::PlayerTypes, bool, int, GameCore::AI::Operation::OPERATION_POINTS) const@plt>
    0x208b7bb: xor    eax,eax
    0x208b7bd: add    rsp,0x10
    0x208b7c1: pop    rbx
    0x208b7c2: pop    r14
    0x208b7c4: pop    r15
    0x208b7c6: ret
    */
    throw "TODO: reconstruct 0x208b740";
}
// XP2 pending 0x208b7d0
void GameCore::AI::MinorCivWarEvaluator::PrepareAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x208b7d0: push   r14
    0x208b7d2: push   rbx
    0x208b7d3: push   rax
    0x208b7d4: mov    rbx,rsi
    0x208b7d7: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x208b7dc: mov    r14,rax
    0x208b7df: mov    rdi,rbx
    0x208b7e2: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b7e7: mov    edx,0x1
    0x208b7ec: mov    rdi,r14
    0x208b7ef: mov    esi,eax
    0x208b7f1: add    rsp,0x8
    0x208b7f5: pop    rbx
    0x208b7f6: pop    r14
    0x208b7f8: jmp    1fb9560 <GameCore::AI::Military::PrepareForWarWith(GameCore::PlayerTypes, bool)@plt>
    */
    throw "TODO: reconstruct 0x208b7d0";
}
// XP2 pending 0x208b800
void GameCore::AI::MinorCivWarEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x208b800: push   rbp
    0x208b801: push   rbx
    0x208b802: push   rax
    0x208b803: mov    rbx,rsi
    0x208b806: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b80b: mov    ebp,eax
    0x208b80d: mov    rdi,rbx
    0x208b810: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b815: mov    edx,0x4396d725
    0x208b81a: xor    ecx,ecx
    0x208b81c: mov    edi,ebp
    0x208b81e: mov    esi,eax
    0x208b820: call   1e5d950 <GameCore::Diplomacy::Action::SetWarState::Create(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::WarTypes, bool)@plt>
    0x208b825: mov    rdi,rax
    0x208b828: add    rsp,0x8
    0x208b82c: pop    rbx
    0x208b82d: pop    rbp
    0x208b82e: jmp    1f3a160 <GameCore::Diplomacy::Manager::SendAction(GameCore::Diplomacy::Action::Instance*)@plt>
    */
    throw "TODO: reconstruct 0x208b800";
}
// XP2 pending 0x20935f0
GameCore::FixedPoint GameCore::AI::MinorCivWarEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x20935f0: push   rbx
    0x20935f1: mov    rbx,rdi
    0x20935f4: xor    esi,esi
    0x20935f6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20935fb: mov    rax,rbx
    0x20935fe: pop    rbx
    0x20935ff: ret
    */
    throw "TODO: reconstruct 0x20935f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::OpenBordersEvaluator
// XP2 pending 0x208a200
GameCore::FixedPoint GameCore::AI::OpenBordersEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x208a200: push   r15
    0x208a202: push   r14
    0x208a204: push   r13
    0x208a206: push   r12
    0x208a208: push   rbx
    0x208a209: sub    rsp,0x20
    0x208a20d: mov    r14,rcx
    0x208a210: mov    r15,rdx
    0x208a213: mov    rbx,rdi
    0x208a216: mov    r13,QWORD PTR [rip+0x1a92b73]        # 3b1cd90 <GameCore::AI::INDEX_DIPLOACTION_OPEN_BORDERS-0xe3c14>
    0x208a21d: mov    r8d,DWORD PTR [r13+0x0]
    0x208a221: call   1ec45b0 <GameCore::AI::DiploActions::GetActionCost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x208a226: mov    r8d,DWORD PTR [r13+0x0]
    0x208a22a: mov    DWORD PTR [rsp],0x0
    0x208a231: lea    r12,[rsp+0x18]
    0x208a236: mov    r9d,0x1
    0x208a23c: mov    rdi,r12
    0x208a23f: mov    rdx,r15
    0x208a242: mov    rcx,r14
    0x208a245: call   1f46f80 <GameCore::AI::DiploActions::GetThreatValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x208a24a: mov    rdi,rbx
    0x208a24d: mov    rsi,r12
    0x208a250: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x208a255: mov    r8d,DWORD PTR [r13+0x0]
    0x208a259: mov    DWORD PTR [rsp],0x1
    0x208a260: lea    r12,[rsp+0x10]
    0x208a265: xor    r9d,r9d
    0x208a268: mov    rdi,r12
    0x208a26b: mov    rdx,r15
    0x208a26e: mov    rcx,r14
    0x208a271: call   1f866a0 <GameCore::AI::DiploActions::GetTrustValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x208a276: mov    rdi,rbx
    0x208a279: mov    rsi,r12
    0x208a27c: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x208a281: mov    rax,rbx
    0x208a284: add    rsp,0x20
    0x208a288: pop    rbx
    0x208a289: pop    r12
    0x208a28b: pop    r13
    0x208a28d: pop    r14
    0x208a28f: pop    r15
    0x208a291: ret
    */
    throw "TODO: reconstruct 0x208a200";
}
// XP2 pending 0x208a2a0
GameCore::FixedPoint GameCore::AI::OpenBordersEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x208a2a0: push   rbp
    0x208a2a1: push   r15
    0x208a2a3: push   r14
    0x208a2a5: push   r13
    0x208a2a7: push   r12
    0x208a2a9: push   rbx
    0x208a2aa: sub    rsp,0x68
    0x208a2ae: mov    rbp,rcx
    0x208a2b1: mov    r12,rdx
    0x208a2b4: mov    r13,rsi
    0x208a2b7: mov    r15,rdi
    0x208a2ba: mov    rbx,QWORD PTR [rip+0x1a92acf]        # 3b1cd90 <GameCore::AI::INDEX_DIPLOACTION_OPEN_BORDERS-0xe3c14>
    0x208a2c1: mov    r8d,DWORD PTR [rbx]
    0x208a2c4: lea    r14,[rsp+0x10]
    0x208a2c9: mov    rdi,r14
    0x208a2cc: call   1f69890 <GameCore::AI::DiploActions::GetActionWorth(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x208a2d1: mov    r8d,DWORD PTR [rbx]
    0x208a2d4: mov    DWORD PTR [rsp],0x0
    0x208a2db: lea    rbx,[rsp+0x18]
    0x208a2e0: mov    r9d,0x1
    0x208a2e6: mov    rdi,rbx
    0x208a2e9: mov    rdx,r12
    0x208a2ec: mov    rcx,rbp
    0x208a2ef: call   1f46f80 <GameCore::AI::DiploActions::GetThreatValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x208a2f4: mov    rdi,r14
    0x208a2f7: mov    rsi,rbx
    0x208a2fa: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x208a2ff: mov    rax,QWORD PTR [rip+0x1a933c2]        # 3b1d6c8 <GameCore::AI::ms_bForceOpenBordersWithHuman-0xe32ab>
    0x208a306: cmp    BYTE PTR [rax],0x0
    0x208a309: je     208a373
    0x208a30b: mov    rdi,r13
    0x208a30e: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x208a313: test   al,al
    0x208a315: jne    208a373
    0x208a317: mov    rdi,r12
    0x208a31a: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x208a31f: test   al,al
    0x208a321: je     208a373
    0x208a323: lea    rbp,[rsp+0x28]
    0x208a328: mov    esi,0x14
    0x208a32d: mov    rdi,rbp
    0x208a330: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208a335: lea    rsi,[rsp+0x10]
    0x208a33a: mov    rdi,rbx
    0x208a33d: mov    rdx,rbp
    0x208a340: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x208a345: lea    rbp,[rsp+0x60]
    0x208a34a: mov    esi,0x14
    0x208a34f: mov    rdi,rbp
    0x208a352: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208a357: mov    rdi,rbx
    0x208a35a: mov    rsi,rbp
    0x208a35d: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x208a362: test   al,al
    0x208a364: cmovne rbx,rbp
    0x208a368: mov    rdi,r15
    0x208a36b: mov    rsi,rbx
    0x208a36e: jmp    208a551
    0x208a373: mov    QWORD PTR [rsp+0x38],rbp
    0x208a378: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x208a37d: mov    QWORD PTR [rsp+0x40],rax
    0x208a382: mov    rdi,r13
    0x208a385: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x208a38a: mov    rdi,rax
    0x208a38d: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x208a392: mov    rdi,rax
    0x208a395: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x208a39a: mov    r14,rax
    0x208a39d: mov    rdi,r14
    0x208a3a0: call   1f70f00 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x208a3a5: mov    rbx,rax
    0x208a3a8: mov    rdi,r14
    0x208a3ab: call   1e71510 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x208a3b0: mov    r14,rax
    0x208a3b3: cmp    rbx,r14
    0x208a3b6: je     208a50a
    0x208a3bc: mov    QWORD PTR [rsp+0x50],r13
    0x208a3c1: mov    QWORD PTR [rsp+0x30],r15
    0x208a3c6: mov    r13d,0xffffffff
    0x208a3cc: lea    r15,[rsp+0x18]
    0x208a3d1: lea    rbp,[rsp+0x28]
    0x208a3d6: mov    QWORD PTR [rsp+0x20],r12
    0x208a3db: mov    QWORD PTR [rsp+0x48],r14
    0x208a3e0: mov    r12,rbp
    0x208a3e3: mov    rdi,rbx
    0x208a3e6: call   1ecc860 <GameCore::AI::CityKnowledge::GetOwner() const@plt>
    0x208a3eb: mov    ebp,eax
    0x208a3ed: mov    rdi,QWORD PTR [rsp+0x20]
    0x208a3f2: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208a3f7: cmp    ebp,eax
    0x208a3f9: jne    208a4c0
    0x208a3ff: mov    QWORD PTR [rsp+0x58],rbx
    0x208a404: mov    rdi,rbx
    0x208a407: call   1edc700 <GameCore::AI::CityKnowledge::GetLocation() const@plt>
    0x208a40c: mov    r14,rax
    0x208a40f: mov    rdi,QWORD PTR [rsp+0x50]
    0x208a414: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x208a419: mov    rbp,rax
    0x208a41c: mov    rdi,rbp
    0x208a41f: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x208a424: mov    QWORD PTR [rsp+0x18],rax
    0x208a429: mov    rdi,rbp
    0x208a42c: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x208a431: mov    QWORD PTR [rsp+0x28],rax
    0x208a436: mov    rdi,r15
    0x208a439: mov    rbp,r12
    0x208a43c: mov    rsi,rbp
    0x208a43f: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x208a444: test   al,al
    0x208a446: je     208a4ab
    0x208a448: mov    rbx,QWORD PTR [rsp+0x40]
    0x208a44d: nop    DWORD PTR [rax]
    0x208a450: mov    rdi,r15
    0x208a453: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x208a458: mov    r12,rax
    0x208a45b: test   r13d,r13d
    0x208a45e: js     208a47b
    0x208a460: mov    rdi,r12
    0x208a463: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x208a468: mov    rdi,rbx
    0x208a46b: mov    rsi,r14
    0x208a46e: mov    rdx,rax
    0x208a471: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x208a476: cmp    eax,r13d
    0x208a479: jge    208a494
    0x208a47b: mov    rdi,r12
    0x208a47e: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x208a483: mov    rdi,rbx
    0x208a486: mov    rsi,r14
    0x208a489: mov    rdx,rax
    0x208a48c: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x208a491: mov    r13d,eax
    0x208a494: mov    rdi,r15
    0x208a497: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x208a49c: mov    rdi,r15
    0x208a49f: mov    rsi,rbp
    0x208a4a2: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x208a4a7: test   al,al
    0x208a4a9: jne    208a450
    0x208a4ab: mov    rbx,QWORD PTR [rsp+0x58]
    0x208a4b0: mov    r14,QWORD PTR [rsp+0x48]
    0x208a4b5: jmp    208a4c3
    0x208a4b7: nop    WORD PTR [rax+rax*1+0x0]
    0x208a4c0: mov    rbp,r12
    0x208a4c3: add    rbx,0xe0
    0x208a4ca: cmp    rbx,r14
    0x208a4cd: jne    208a3e0
    0x208a4d3: lea    eax,[r13-0x1]
    0x208a4d7: cmp    eax,0x27
    0x208a4da: mov    r15,QWORD PTR [rsp+0x30]
    0x208a4df: mov    r12,QWORD PTR [rsp+0x20]
    0x208a4e4: jae    208a50a
    0x208a4e6: mov    esi,0x28
    0x208a4eb: sub    esi,r13d
    0x208a4ee: sar    esi,1
    0x208a4f0: lea    rbx,[rsp+0x18]
    0x208a4f5: mov    rdi,rbx
    0x208a4f8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208a4fd: lea    rdi,[rsp+0x10]
    0x208a502: mov    rsi,rbx
    0x208a505: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x208a50a: mov    rbp,QWORD PTR [rsp+0x38]
    0x208a50f: mov    rax,QWORD PTR [rbp+0x0]
    0x208a513: mov    rbx,QWORD PTR [rax+0x38]
    0x208a517: mov    rdi,r12
    0x208a51a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208a51f: mov    rdi,rbp
    0x208a522: mov    esi,eax
    0x208a524: call   rbx
    0x208a526: test   al,al
    0x208a528: je     208a549
    0x208a52a: lea    rbx,[rsp+0x18]
    0x208a52f: mov    esi,0xa
    0x208a534: mov    rdi,rbx
    0x208a537: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208a53c: lea    rdi,[rsp+0x10]
    0x208a541: mov    rsi,rbx
    0x208a544: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x208a549: lea    rsi,[rsp+0x10]
    0x208a54e: mov    rdi,r15
    0x208a551: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x208a556: mov    rax,r15
    0x208a559: add    rsp,0x68
    0x208a55d: pop    rbx
    0x208a55e: pop    r12
    0x208a560: pop    r13
    0x208a562: pop    r14
    0x208a564: pop    r15
    0x208a566: pop    rbp
    0x208a567: ret
    */
    throw "TODO: reconstruct 0x208a2a0";
}
// XP2 pending 0x208a570
bool GameCore::AI::OpenBordersEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    /* XP2 assembly
    0x208a570: xor    eax,eax
    0x208a572: ret
    */
    throw "TODO: reconstruct 0x208a570";
}
// XP2 pending 0x20922b0
void GameCore::AI::OpenBordersEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    /* XP2 assembly
    0x20922b0: ret
    */
    throw "TODO: reconstruct 0x20922b0";
}
// XP2 pending 0x208a580
void GameCore::AI::OpenBordersEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x208a580: ret
    */
    throw "TODO: reconstruct 0x208a580";
}
// XP2 pending 0x20922c0
GameCore::FixedPoint GameCore::AI::OpenBordersEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x20922c0: push   rbx
    0x20922c1: mov    rbx,rdi
    0x20922c4: xor    esi,esi
    0x20922c6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20922cb: mov    rax,rbx
    0x20922ce: pop    rbx
    0x20922cf: ret
    */
    throw "TODO: reconstruct 0x20922c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::ProposeAllianceEvaluator
// XP2 pending 0x2089960
GameCore::FixedPoint GameCore::AI::ProposeAllianceEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo, GameCore::AllianceTypes allianceType) {
    /* XP2 assembly
    0x2089960: push   rbp
    0x2089961: push   r15
    0x2089963: push   r14
    0x2089965: push   r13
    0x2089967: push   r12
    0x2089969: push   rbx
    0x208996a: sub    rsp,0x38
    0x208996e: mov    r13d,r8d
    0x2089971: mov    r15,rcx
    0x2089974: mov    rbp,rdx
    0x2089977: mov    rbx,rsi
    0x208997a: mov    r12,rdi
    0x208997d: lea    rdi,[rsp+0x10]
    0x2089982: xor    esi,esi
    0x2089984: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2089989: mov    rdi,r15
    0x208998c: mov    esi,r13d
    0x208998f: call   1ef8730 <GameCore::AI::Diplomatic::GetAllianceDesirability(GameCore::AllianceTypes) const@plt>
    0x2089994: cmp    eax,0x1
    0x2089997: jne    20899a8
    0x2089999: xor    esi,esi
    0x208999b: mov    rdi,r12
    0x208999e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20899a3: jmp    2089b78
    0x20899a8: mov    QWORD PTR [rsp+0x30],rbp
    0x20899ad: cmp    r13d,0xffffffff
    0x20899b1: je     2089b6b
    0x20899b7: call   1e39020 <GameCore::Definitions::GetAllianceDefinitions()@plt>
    0x20899bc: mov    rdi,rax
    0x20899bf: mov    esi,r13d
    0x20899c2: call   1fa2080 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::At(unsigned int) const@plt>
    0x20899c7: test   rax,rax
    0x20899ca: je     2089b6b
    0x20899d0: mov    rdi,rax
    0x20899d3: call   1f88cc0 <GameCore::Definition::Alliance::GetActionCollection() const@plt>
    0x20899d8: mov    r14,rax
    0x20899db: mov    rdi,r14
    0x20899de: call   1e87450 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticAction>::begin() const@plt>
    0x20899e3: mov    rbp,rax
    0x20899e6: mov    rdi,r14
    0x20899e9: call   1ea8c50 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticAction>::end() const@plt>
    0x20899ee: cmp    rbp,rax
    0x20899f1: je     2089b6b
    0x20899f7: mov    rdi,QWORD PTR [rbp+0x0]
    0x20899fb: call   1f55530 <GameCore::Definition::DiplomaticAction::GetCollectionIndex() const@plt>
    0x2089a00: cmp    eax,0xffffffff
    0x2089a03: je     2089b6b
    0x2089a09: lea    rbp,[rsp+0x18]
    0x2089a0e: mov    rdi,rbp
    0x2089a11: mov    rsi,rbx
    0x2089a14: mov    r14,QWORD PTR [rsp+0x30]
    0x2089a19: mov    rdx,r14
    0x2089a1c: mov    rcx,r15
    0x2089a1f: mov    r8d,eax
    0x2089a22: call   1ec45b0 <GameCore::AI::DiploActions::GetActionCost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x2089a27: lea    rdi,[rsp+0x10]
    0x2089a2c: mov    rsi,rbp
    0x2089a2f: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2089a34: mov    rdi,r15
    0x2089a37: mov    r15,rbx
    0x2089a3a: call   1e08e50 <GameCore::AI::Diplomatic::GetDiploActionEvaluators() const@plt>
    0x2089a3f: mov    rbx,rax
    0x2089a42: mov    rdi,r14
    0x2089a45: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2089a4a: mov    rdi,rbx
    0x2089a4d: mov    esi,eax
    0x2089a4f: call   1e00e80 <GameCore::AI::ActionEvalVector::operator[](int) const@plt>
    0x2089a54: lea    rbx,[rsp+0x18]
    0x2089a59: mov    rdi,rbx
    0x2089a5c: mov    rsi,rax
    0x2089a5f: call   1fad500 <GameCore::AI::DiplomaticActionHandler::GetAllianceValue() const@plt>
    0x2089a64: lea    rdi,[rsp+0x10]
    0x2089a69: mov    rsi,rbx
    0x2089a6c: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x2089a71: mov    rdi,r15
    0x2089a74: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2089a79: mov    rbx,rax
    0x2089a7c: mov    rdi,r14
    0x2089a7f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2089a84: lea    esi,[rax-0x1]
    0x2089a87: mov    rdi,rbx
    0x2089a8a: call   1e1cb80 <GameCore::Player::Diplomacy::GetAllianceLevelWithPlayer(GameCore::PlayerTypes) const@plt>
    0x2089a8f: mov    ebx,eax
    0x2089a91: test   ebx,ebx
    0x2089a93: js     2089b8a
    0x2089a99: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2089a9e: mov    rdi,rax
    0x2089aa1: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2089aa6: add    ebx,0xffffffff
    0x2089aa9: mov    rdi,rax
    0x2089aac: mov    esi,ebx
    0x2089aae: call   1e6e180 <GameCore::AI::GlobalAi::GetAllianceModifierAnalyzers(int) const@plt>
    0x2089ab3: mov    rbx,rax
    0x2089ab6: mov    rdi,r15
    0x2089ab9: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x2089abe: lea    rbp,[rsp+0x18]
    0x2089ac3: mov    rdi,rbp
    0x2089ac6: mov    rsi,rax
    0x2089ac9: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x2089ace: lea    rdi,[rsp+0x20]
    0x2089ad3: mov    rsi,rbp
    0x2089ad6: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2089adb: mov    rdi,r14
    0x2089ade: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2089ae3: mov    ebp,eax
    0x2089ae5: movsxd rsi,r13d
    0x2089ae8: mov    rdi,rbx
    0x2089aeb: call   1f72c80 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x2089af0: mov    QWORD PTR [rsp],rax
    0x2089af4: lea    rbx,[rsp+0x28]
    0x2089af9: xor    ecx,ecx
    0x2089afb: mov    rdi,rbx
    0x2089afe: mov    esi,r13d
    0x2089b01: lea    rdx,[rsp+0x20]
    0x2089b06: mov    r8,r15
    0x2089b09: mov    r9d,ebp
    0x2089b0c: call   1e14710 <GameCore::AI::ValueManager::AllianceBenefits(GameCore::AllianceTypes, FixedPointT<8u>, int, GameCore::Player::Instance const&, GameCore::PlayerTypes, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x2089b11: lea    rdi,[rsp+0x10]
    0x2089b16: mov    rsi,rbx
    0x2089b19: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x2089b1e: call   1e8ff20 <GameCore::Game::SecretSocietyManager::Get()@plt>
    0x2089b23: mov    rbx,rax
    0x2089b26: mov    rdi,r15
    0x2089b29: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2089b2e: mov    ebp,eax
    0x2089b30: mov    rdi,r14
    0x2089b33: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2089b38: mov    rdi,rbx
    0x2089b3b: mov    esi,ebp
    0x2089b3d: mov    edx,eax
    0x2089b3f: call   1eb1d60 <GameCore::Game::SecretSocietyManager::AreMembersOfSameSociety(GameCore::PlayerTypes, GameCore::PlayerTypes) const@plt>
    0x2089b44: cmp    eax,0xffffffff
    0x2089b47: je     2089b6b
    0x2089b49: lea    rbx,[rsp+0x28]
    0x2089b4e: movss  xmm0,DWORD PTR [rip+0xd727fe]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x2089b56: mov    rdi,rbx
    0x2089b59: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x2089b5e: lea    rdi,[rsp+0x10]
    0x2089b63: mov    rsi,rbx
    0x2089b66: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x2089b6b: lea    rsi,[rsp+0x10]
    0x2089b70: mov    rdi,r12
    0x2089b73: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2089b78: mov    rax,r12
    0x2089b7b: add    rsp,0x38
    0x2089b7f: pop    rbx
    0x2089b80: pop    r12
    0x2089b82: pop    r13
    0x2089b84: pop    r14
    0x2089b86: pop    r15
    0x2089b88: pop    rbp
    0x2089b89: ret
    0x2089b8a: mov    rsi,QWORD PTR [rip+0x1a827f7]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x2089b91: mov    rdi,r12
    0x2089b94: call   1e27920 <FixedPointT<8u>::operator-() const@plt>
    0x2089b99: jmp    2089b78
    */
    throw "TODO: reconstruct 0x2089960";
}
// XP2 pending 0x2089ba0
GameCore::FixedPoint GameCore::AI::ProposeAllianceEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo, GameCore::AllianceTypes allianceType) {
    /* XP2 assembly
    0x2089ba0: push   rbp
    0x2089ba1: push   r15
    0x2089ba3: push   r14
    0x2089ba5: push   r13
    0x2089ba7: push   r12
    0x2089ba9: push   rbx
    0x2089baa: sub    rsp,0x38
    0x2089bae: mov    r13d,r8d
    0x2089bb1: mov    r14,rcx
    0x2089bb4: mov    rbx,rdx
    0x2089bb7: mov    rbp,rsi
    0x2089bba: mov    r12,rdi
    0x2089bbd: lea    rdi,[rsp+0x10]
    0x2089bc2: xor    esi,esi
    0x2089bc4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2089bc9: mov    rdi,r14
    0x2089bcc: mov    esi,r13d
    0x2089bcf: call   1ef8730 <GameCore::AI::Diplomatic::GetAllianceDesirability(GameCore::AllianceTypes) const@plt>
    0x2089bd4: cmp    eax,0xffffffff
    0x2089bd7: je     2089daa
    0x2089bdd: mov    QWORD PTR [rsp+0x30],rbx
    0x2089be2: mov    rbx,rbp
    0x2089be5: cmp    r13d,0xffffffff
    0x2089be9: je     2089da3
    0x2089bef: call   1e39020 <GameCore::Definitions::GetAllianceDefinitions()@plt>
    0x2089bf4: mov    rdi,rax
    0x2089bf7: mov    esi,r13d
    0x2089bfa: call   1fa2080 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::At(unsigned int) const@plt>
    0x2089bff: test   rax,rax
    0x2089c02: je     2089da3
    0x2089c08: mov    rdi,rax
    0x2089c0b: call   1f88cc0 <GameCore::Definition::Alliance::GetActionCollection() const@plt>
    0x2089c10: mov    r15,rax
    0x2089c13: mov    rdi,r15
    0x2089c16: call   1e87450 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticAction>::begin() const@plt>
    0x2089c1b: mov    rbp,rax
    0x2089c1e: mov    rdi,r15
    0x2089c21: call   1ea8c50 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticAction>::end() const@plt>
    0x2089c26: cmp    rbp,rax
    0x2089c29: je     2089da3
    0x2089c2f: mov    rdi,QWORD PTR [rbp+0x0]
    0x2089c33: call   1f55530 <GameCore::Definition::DiplomaticAction::GetCollectionIndex() const@plt>
    0x2089c38: cmp    eax,0xffffffff
    0x2089c3b: je     2089da3
    0x2089c41: lea    rbp,[rsp+0x18]
    0x2089c46: mov    rdi,rbp
    0x2089c49: mov    r15,rbx
    0x2089c4c: mov    rsi,r15
    0x2089c4f: mov    rbx,QWORD PTR [rsp+0x30]
    0x2089c54: mov    rdx,rbx
    0x2089c57: mov    rcx,r14
    0x2089c5a: mov    r8d,eax
    0x2089c5d: call   1f69890 <GameCore::AI::DiploActions::GetActionWorth(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x2089c62: lea    rdi,[rsp+0x10]
    0x2089c67: mov    rsi,rbp
    0x2089c6a: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2089c6f: mov    rdi,r14
    0x2089c72: mov    r14,rbx
    0x2089c75: call   1e08e50 <GameCore::AI::Diplomatic::GetDiploActionEvaluators() const@plt>
    0x2089c7a: mov    rbx,rax
    0x2089c7d: mov    rdi,r14
    0x2089c80: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2089c85: mov    rdi,rbx
    0x2089c88: mov    esi,eax
    0x2089c8a: call   1e00e80 <GameCore::AI::ActionEvalVector::operator[](int) const@plt>
    0x2089c8f: lea    rbx,[rsp+0x18]
    0x2089c94: mov    rdi,rbx
    0x2089c97: mov    rsi,rax
    0x2089c9a: call   1fad500 <GameCore::AI::DiplomaticActionHandler::GetAllianceValue() const@plt>
    0x2089c9f: lea    rdi,[rsp+0x10]
    0x2089ca4: mov    rsi,rbx
    0x2089ca7: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2089cac: mov    rdi,r15
    0x2089caf: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2089cb4: mov    rbx,rax
    0x2089cb7: mov    rdi,r14
    0x2089cba: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2089cbf: lea    esi,[rax-0x1]
    0x2089cc2: mov    rdi,rbx
    0x2089cc5: call   1e1cb80 <GameCore::Player::Diplomacy::GetAllianceLevelWithPlayer(GameCore::PlayerTypes) const@plt>
    0x2089cca: mov    ebx,eax
    0x2089ccc: test   ebx,ebx
    0x2089cce: js     2089dcb
    0x2089cd4: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2089cd9: mov    rdi,rax
    0x2089cdc: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2089ce1: add    ebx,0xffffffff
    0x2089ce4: mov    rdi,rax
    0x2089ce7: mov    esi,ebx
    0x2089ce9: call   1e6e180 <GameCore::AI::GlobalAi::GetAllianceModifierAnalyzers(int) const@plt>
    0x2089cee: mov    rbx,rax
    0x2089cf1: mov    rdi,r15
    0x2089cf4: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x2089cf9: lea    rbp,[rsp+0x18]
    0x2089cfe: mov    rdi,rbp
    0x2089d01: mov    rsi,rax
    0x2089d04: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x2089d09: lea    rdi,[rsp+0x20]
    0x2089d0e: mov    rsi,rbp
    0x2089d11: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2089d16: mov    rdi,r14
    0x2089d19: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2089d1e: mov    ebp,eax
    0x2089d20: movsxd rsi,r13d
    0x2089d23: mov    rdi,rbx
    0x2089d26: call   1f72c80 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x2089d2b: mov    QWORD PTR [rsp],rax
    0x2089d2f: lea    rbx,[rsp+0x28]
    0x2089d34: xor    ecx,ecx
    0x2089d36: mov    rdi,rbx
    0x2089d39: mov    esi,r13d
    0x2089d3c: lea    rdx,[rsp+0x20]
    0x2089d41: mov    r8,r15
    0x2089d44: mov    r9d,ebp
    0x2089d47: call   1e14710 <GameCore::AI::ValueManager::AllianceBenefits(GameCore::AllianceTypes, FixedPointT<8u>, int, GameCore::Player::Instance const&, GameCore::PlayerTypes, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x2089d4c: lea    rdi,[rsp+0x10]
    0x2089d51: mov    rsi,rbx
    0x2089d54: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2089d59: call   1e8ff20 <GameCore::Game::SecretSocietyManager::Get()@plt>
    0x2089d5e: mov    rbx,rax
    0x2089d61: mov    rdi,r15
    0x2089d64: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2089d69: mov    ebp,eax
    0x2089d6b: mov    rdi,r14
    0x2089d6e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2089d73: mov    rdi,rbx
    0x2089d76: mov    esi,ebp
    0x2089d78: mov    edx,eax
    0x2089d7a: call   1eb1d60 <GameCore::Game::SecretSocietyManager::AreMembersOfSameSociety(GameCore::PlayerTypes, GameCore::PlayerTypes) const@plt>
    0x2089d7f: cmp    eax,0xffffffff
    0x2089d82: je     2089da3
    0x2089d84: lea    rbx,[rsp+0x28]
    0x2089d89: mov    esi,0x2
    0x2089d8e: mov    rdi,rbx
    0x2089d91: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2089d96: lea    rdi,[rsp+0x10]
    0x2089d9b: mov    rsi,rbx
    0x2089d9e: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x2089da3: lea    rsi,[rsp+0x10]
    0x2089da8: jmp    2089db1
    0x2089daa: mov    rsi,QWORD PTR [rip+0x1a825d7]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x2089db1: mov    rdi,r12
    0x2089db4: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2089db9: mov    rax,r12
    0x2089dbc: add    rsp,0x38
    0x2089dc0: pop    rbx
    0x2089dc1: pop    r12
    0x2089dc3: pop    r13
    0x2089dc5: pop    r14
    0x2089dc7: pop    r15
    0x2089dc9: pop    rbp
    0x2089dca: ret
    0x2089dcb: xor    esi,esi
    0x2089dcd: mov    rdi,r12
    0x2089dd0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2089dd5: jmp    2089db9
    */
    throw "TODO: reconstruct 0x2089ba0";
}
// XP2 pending 0x2089de0
bool GameCore::AI::ProposeAllianceEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent, bool, GameCore::AllianceTypes allianceType) {
    /* XP2 assembly
    0x2089de0: xor    eax,eax
    0x2089de2: ret
    */
    throw "TODO: reconstruct 0x2089de0";
}
// XP2 pending 0x2093040
void GameCore::AI::ProposeAllianceEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    /* XP2 assembly
    0x2093040: ret
    */
    throw "TODO: reconstruct 0x2093040";
}
// XP2 pending 0x2089df0
void GameCore::AI::ProposeAllianceEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent, GameCore::AllianceTypes allianceType) {
    /* XP2 assembly
    0x2089df0: push   rbp
    0x2089df1: push   r15
    0x2089df3: push   r14
    0x2089df5: push   r13
    0x2089df7: push   r12
    0x2089df9: push   rbx
    0x2089dfa: sub    rsp,0x68
    0x2089dfe: mov    r13d,edx
    0x2089e01: mov    r15,rsi
    0x2089e04: mov    rbp,rdi
    0x2089e07: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2089e0c: mov    ebx,eax
    0x2089e0e: mov    rdi,r15
    0x2089e11: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2089e16: xor    edi,edi
    0x2089e18: mov    esi,ebx
    0x2089e1a: mov    edx,eax
    0x2089e1c: call   1f3a520 <GameCore::Diplomacy::Deal::Manager::GetWorkingDeal(GameCore::Diplomacy::Deal::Direction, GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    0x2089e21: mov    r12,rax
    0x2089e24: test   r12,r12
    0x2089e27: je     208a19f
    0x2089e2d: mov    rdi,r12
    0x2089e30: call   1e57eb0 <GameCore::Diplomacy::Deal::Instance::ClearItems()@plt>
    0x2089e35: lea    rdi,[rsp+0x48]
    0x2089e3a: call   1ea9d00 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::vector()@plt>
    0x2089e3f: mov    rdi,rbp
    0x2089e42: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2089e47: mov    ebx,eax
    0x2089e49: mov    rdi,r15
    0x2089e4c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2089e51: lea    r9,[rsp+0x48]
    0x2089e56: mov    ecx,0x8bbf84cc
    0x2089e5b: mov    r8d,0x6932036b
    0x2089e61: mov    rdi,r12
    0x2089e64: mov    esi,ebx
    0x2089e66: mov    edx,eax
    0x2089e68: call   1e93470 <GameCore::Diplomacy::Deal::Manager::GetPossibleDealItems(GameCore::Diplomacy::Deal::Instance const*, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Types, unsigned int, eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>&)@plt>
    0x2089e6d: call   1e39020 <GameCore::Definitions::GetAllianceDefinitions()@plt>
    0x2089e72: mov    rdi,rax
    0x2089e75: mov    esi,r13d
    0x2089e78: call   1fa2080 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::At(unsigned int) const@plt>
    0x2089e7d: test   rax,rax
    0x2089e80: mov    QWORD PTR [rsp+0x8],rbp
    0x2089e85: je     2089ea3
    0x2089e87: call   1e39020 <GameCore::Definitions::GetAllianceDefinitions()@plt>
    0x2089e8c: mov    rdi,rax
    0x2089e8f: mov    esi,r13d
    0x2089e92: call   1fa2080 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::At(unsigned int) const@plt>
    0x2089e97: mov    rdi,rax
    0x2089e9a: call   1f03ca0 <GameCore::Definition::Alliance::GetAllianceTypeHash() const@plt>
    0x2089e9f: mov    ebx,eax
    0x2089ea1: jmp    2089ea8
    0x2089ea3: mov    ebx,0xffffffff
    0x2089ea8: lea    r14,[rsp+0x48]
    0x2089ead: mov    rdi,r14
    0x2089eb0: call   1e8bc90 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::begin()@plt>
    0x2089eb5: mov    rbp,rax
    0x2089eb8: mov    rdi,r14
    0x2089ebb: call   1ed13a0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::end()@plt>
    0x2089ec0: mov    r14,rax
    0x2089ec3: cmp    rbp,r14
    0x2089ec6: je     208a195
    0x2089ecc: nop    DWORD PTR [rax+0x0]
    0x2089ed0: mov    rdi,QWORD PTR [rbp+0x0]
    0x2089ed4: mov    rax,QWORD PTR [rdi]
    0x2089ed7: call   QWORD PTR [rax+0x58]
    0x2089eda: mov    rdi,rax
    0x2089edd: call   1ed79b0 <Data::TypedVariant::operator unsigned int() const@plt>
    0x2089ee2: cmp    eax,ebx
    0x2089ee4: je     2089ef4
    0x2089ee6: add    rbp,0x8
    0x2089eea: cmp    r14,rbp
    0x2089eed: jne    2089ed0
    0x2089eef: jmp    208a195
    0x2089ef4: mov    rdi,r12
    0x2089ef7: mov    rsi,rbp
    0x2089efa: call   1f564a0 <GameCore::Diplomacy::Deal::Instance::AddItem(std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >&)@plt>
    0x2089eff: mov    rbx,rax
    0x2089f02: mov    r14,QWORD PTR [rsp+0x8]
    0x2089f07: mov    rax,QWORD PTR [rbx]
    0x2089f0a: mov    rbp,QWORD PTR [rax+0x60]
    0x2089f0e: lea    rdi,[rsp+0x28]
    0x2089f13: mov    esi,r13d
    0x2089f16: call   1f7a610 <Data::TypedVariant::TypedVariant(int)@plt>
    0x2089f1b: lea    rsi,[rsp+0x28]
    0x2089f20: mov    rdi,rbx
    0x2089f23: call   rbp
    0x2089f25: lea    rdi,[rsp+0x28]
    0x2089f2a: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x2089f2f: mov    rax,QWORD PTR [rbx]
    0x2089f32: mov    esi,0x1
    0x2089f37: mov    rdi,rbx
    0x2089f3a: call   QWORD PTR [rax+0xc8]
    0x2089f40: mov    rdi,r12
    0x2089f43: call   1fae940 <GameCore::Diplomacy::Deal::Instance::Validate()@plt>
    0x2089f48: mov    rdi,r15
    0x2089f4b: call   1f5f8e0 <GameCore::Player::Instance::IsAI() const@plt>
    0x2089f50: test   al,al
    0x2089f52: je     208a0fb
    0x2089f58: call   1e39020 <GameCore::Definitions::GetAllianceDefinitions()@plt>
    0x2089f5d: mov    rdi,rax
    0x2089f60: mov    esi,r13d
    0x2089f63: call   1fa2080 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::At(unsigned int) const@plt>
    0x2089f68: mov    rdi,rax
    0x2089f6b: call   1f88cc0 <GameCore::Definition::Alliance::GetActionCollection() const@plt>
    0x2089f70: mov    rbp,rax
    0x2089f73: mov    rdi,rbp
    0x2089f76: call   1e87450 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticAction>::begin() const@plt>
    0x2089f7b: mov    rbx,rax
    0x2089f7e: mov    rdi,rbp
    0x2089f81: call   1ea8c50 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticAction>::end() const@plt>
    0x2089f86: cmp    rbx,rax
    0x2089f89: je     208a0fb
    0x2089f8f: mov    rdi,QWORD PTR [rbx]
    0x2089f92: call   1f55530 <GameCore::Definition::DiplomaticAction::GetCollectionIndex() const@plt>
    0x2089f97: mov    ebx,eax
    0x2089f99: cmp    ebx,0xffffffff
    0x2089f9c: je     208a0fb
    0x2089fa2: mov    rdi,r15
    0x2089fa5: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x2089faa: mov    rdi,rax
    0x2089fad: call   1e08e50 <GameCore::AI::Diplomatic::GetDiploActionEvaluators() const@plt>
    0x2089fb2: mov    rbp,rax
    0x2089fb5: mov    rdi,r14
    0x2089fb8: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2089fbd: mov    rdi,rbp
    0x2089fc0: mov    esi,eax
    0x2089fc2: call   1e00e80 <GameCore::AI::ActionEvalVector::operator[](int) const@plt>
    0x2089fc7: lea    rdi,[rsp+0x20]
    0x2089fcc: xor    ecx,ecx
    0x2089fce: xor    r8d,r8d
    0x2089fd1: mov    r9d,0x1
    0x2089fd7: mov    rsi,rax
    0x2089fda: mov    edx,ebx
    0x2089fdc: call   1f073d0 <GameCore::AI::DiplomaticActionHandler::Cost(GameCore::AI::DiplomaticActions, int*, unsigned int*, GameCore::AI::DealDirection) const@plt>
    0x2089fe1: lea    rdi,[rsp+0x10]
    0x2089fe6: mov    esi,0x1
    0x2089feb: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2089ff0: mov    rax,QWORD PTR [rip+0x1a82a09]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x2089ff7: mov    edx,DWORD PTR [rax]
    0x2089ff9: lea    rdi,[rsp+0x18]
    0x2089ffe: lea    rsi,[rsp+0x10]
    0x208a003: xor    ecx,ecx
    0x208a005: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x208a00a: mov    rdi,rsp
    0x208a00d: lea    rsi,[rsp+0x20]
    0x208a012: lea    rdx,[rsp+0x18]
    0x208a017: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x208a01c: lea    rdi,[rsp+0x28]
    0x208a021: xor    esi,esi
    0x208a023: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208a028: mov    rdi,rsp
    0x208a02b: lea    rsi,[rsp+0x28]
    0x208a030: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x208a035: test   al,al
    0x208a037: je     208a0fb
    0x208a03d: lea    rdi,[rsp+0x28]
    0x208a042: call   1ea9d00 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::vector()@plt>
    0x208a047: mov    rdi,r14
    0x208a04a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208a04f: mov    ebx,eax
    0x208a051: mov    rdi,r15
    0x208a054: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208a059: lea    r8,[rsp+0x28]
    0x208a05e: mov    ecx,0x5eb0df7
    0x208a063: mov    rdi,r12
    0x208a066: mov    esi,ebx
    0x208a068: mov    edx,eax
    0x208a06a: call   1f290e0 <GameCore::Diplomacy::Deal::Manager::GetPossibleDealItems(GameCore::Diplomacy::Deal::Instance const*, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Types, eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>&)@plt>
    0x208a06f: lea    rbp,[rsp+0x28]
    0x208a074: mov    rdi,rbp
    0x208a077: call   1e8bc90 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::begin()@plt>
    0x208a07c: mov    rbx,rax
    0x208a07f: mov    rdi,rbp
    0x208a082: call   1ed13a0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::end()@plt>
    0x208a087: mov    r14,rax
    0x208a08a: cmp    rbx,r14
    0x208a08d: je     208a0ec
    0x208a08f: mov    r13,rsp
    0x208a092: mov    rdi,QWORD PTR [rbx]
    0x208a095: call   1fb87f0 <GameCore::Diplomacy::Deal::Item::Instance::GetDuration() const@plt>
    0x208a09a: test   eax,eax
    0x208a09c: jne    208a0b5
    0x208a09e: mov    rdi,QWORD PTR [rbx]
    0x208a0a1: mov    rax,QWORD PTR [rdi]
    0x208a0a4: call   QWORD PTR [rax+0x38]
    0x208a0a7: mov    ebp,eax
    0x208a0a9: mov    rdi,r13
    0x208a0ac: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x208a0b1: cmp    ebp,eax
    0x208a0b3: jge    208a0c0
    0x208a0b5: add    rbx,0x8
    0x208a0b9: cmp    r14,rbx
    0x208a0bc: jne    208a092
    0x208a0be: jmp    208a0ec
    0x208a0c0: mov    rdi,r12
    0x208a0c3: mov    rsi,rbx
    0x208a0c6: call   1f564a0 <GameCore::Diplomacy::Deal::Instance::AddItem(std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >&)@plt>
    0x208a0cb: mov    rbx,rax
    0x208a0ce: mov    rax,QWORD PTR [rbx]
    0x208a0d1: mov    rbp,QWORD PTR [rax+0x40]
    0x208a0d5: mov    rdi,rsp
    0x208a0d8: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x208a0dd: mov    rdi,rbx
    0x208a0e0: mov    esi,eax
    0x208a0e2: call   rbp
    0x208a0e4: mov    rdi,r12
    0x208a0e7: call   1fae940 <GameCore::Diplomacy::Deal::Instance::Validate()@plt>
    0x208a0ec: lea    rdi,[rsp+0x28]
    0x208a0f1: call   1f1abf0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::~vector()@plt>
    0x208a0f6: mov    r14,QWORD PTR [rsp+0x8]
    0x208a0fb: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x208a100: mov    rdi,rax
    0x208a103: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x208a108: lea    rdi,[rax+0x588]
    0x208a10f: mov    ecx,0x4
    0x208a114: mov    rsi,r14
    0x208a117: mov    rdx,r15
    0x208a11a: mov    r8,r12
    0x208a11d: call   1ec7940 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Diplomacy::Deal::ProposalAction, GameCore::Diplomacy::Deal::Instance const&), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Diplomacy::Deal::ProposalAction, GameCore::Diplomacy::Deal::Instance const&)@plt>
    0x208a122: mov    rdi,r14
    0x208a125: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208a12a: mov    ebx,eax
    0x208a12c: mov    rdi,r15
    0x208a12f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208a134: mov    edi,0x4
    0x208a139: xor    ecx,ecx
    0x208a13b: xor    r8d,r8d
    0x208a13e: mov    esi,ebx
    0x208a140: mov    edx,eax
    0x208a142: call   1f87c10 <GameCore::Diplomacy::Deal::Manager::SendWorkingDeal(GameCore::Diplomacy::Deal::ProposalAction, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::ProposalAction, Data::TypedVariantMap*)@plt>
    0x208a147: mov    rdi,r14
    0x208a14a: call   1e9d610 <GameCore::Player::Instance::EditDiplomacy()@plt>
    0x208a14f: mov    rbx,rax
    0x208a152: mov    rdi,r15
    0x208a155: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208a15a: mov    ebp,eax
    0x208a15c: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x208a161: mov    rdi,rax
    0x208a164: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x208a169: mov    rdi,rbx
    0x208a16c: mov    esi,ebp
    0x208a16e: mov    edx,eax
    0x208a170: call   1f53ae0 <GameCore::Player::Diplomacy::SetLastTurnOfferedDeal(GameCore::PlayerTypes, int)@plt>
    0x208a175: mov    rdi,r15
    0x208a178: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x208a17d: test   al,al
    0x208a17f: je     208a195
    0x208a181: mov    rdi,QWORD PTR [rsp+0x8]
    0x208a186: call   1e2c620 <GameCore::Player::Instance::GetDiplomaticAI()@plt>
    0x208a18b: xor    esi,esi
    0x208a18d: mov    rdi,rax
    0x208a190: call   1fb87e8 <GameCore::AI::Diplomatic::SetTradeWithHuman(bool)@plt>
    0x208a195: lea    rdi,[rsp+0x48]
    0x208a19a: call   1f1abf0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::~vector()@plt>
    0x208a19f: add    rsp,0x68
    0x208a1a3: pop    rbx
    0x208a1a4: pop    r12
    0x208a1a6: pop    r13
    0x208a1a8: pop    r14
    0x208a1aa: pop    r15
    0x208a1ac: pop    rbp
    0x208a1ad: ret
    0x208a1ae: jmp    208a1d5
    0x208a1b0: jmp    208a1e4
    0x208a1b2: jmp    208a1e4
    0x208a1b4: jmp    208a1e4
    0x208a1b6: jmp    208a1d5
    0x208a1b8: jmp    208a1e4
    0x208a1ba: jmp    208a1e4
    0x208a1bc: jmp    208a1e4
    0x208a1be: mov    rbx,rax
    0x208a1c1: lea    rdi,[rsp+0x28]
    0x208a1c6: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x208a1cb: jmp    208a1e7
    0x208a1cd: jmp    208a1e4
    0x208a1cf: jmp    208a1e4
    0x208a1d1: jmp    208a1e4
    0x208a1d3: jmp    208a1e4
    0x208a1d5: mov    rbx,rax
    0x208a1d8: lea    rdi,[rsp+0x28]
    0x208a1dd: call   1f1abf0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::~vector()@plt>
    0x208a1e2: jmp    208a1e7
    0x208a1e4: mov    rbx,rax
    0x208a1e7: lea    rdi,[rsp+0x48]
    0x208a1ec: call   1f1abf0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::~vector()@plt>
    0x208a1f1: mov    rdi,rbx
    0x208a1f4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2089df0";
}
// XP2 pending 0x2093090
GameCore::FixedPoint GameCore::AI::ProposeAllianceEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x2093090: push   rbx
    0x2093091: mov    rbx,rdi
    0x2093094: xor    esi,esi
    0x2093096: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x209309b: mov    rax,rbx
    0x209309e: pop    rbx
    0x209309f: ret
    */
    throw "TODO: reconstruct 0x2093090";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::ProposeDealEvaluator
// XP2 pending 0x2092f50
GameCore::FixedPoint GameCore::AI::ProposeDealEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    /* XP2 assembly
    0x2092f50: push   rbx
    0x2092f51: mov    rbx,rdi
    0x2092f54: xor    esi,esi
    0x2092f56: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2092f5b: mov    rax,rbx
    0x2092f5e: pop    rbx
    0x2092f5f: ret
    */
    throw "TODO: reconstruct 0x2092f50";
}
// XP2 pending 0x208a8b0
GameCore::FixedPoint GameCore::AI::ProposeDealEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x208a8b0: push   rbp
    0x208a8b1: push   r15
    0x208a8b3: push   r14
    0x208a8b5: push   r13
    0x208a8b7: push   r12
    0x208a8b9: push   rbx
    0x208a8ba: sub    rsp,0x68
    0x208a8be: mov    QWORD PTR [rsp+0x20],rcx
    0x208a8c3: mov    r15,rdx
    0x208a8c6: mov    r12,rsi
    0x208a8c9: mov    r14,rdi
    0x208a8cc: lea    rdi,[rsp+0x48]
    0x208a8d1: call   1ea9d00 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::vector()@plt>
    0x208a8d6: mov    rdi,r12
    0x208a8d9: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208a8de: mov    ebx,eax
    0x208a8e0: mov    rdi,r15
    0x208a8e3: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208a8e8: xor    edi,edi
    0x208a8ea: mov    esi,ebx
    0x208a8ec: mov    edx,eax
    0x208a8ee: call   1f3a520 <GameCore::Diplomacy::Deal::Manager::GetWorkingDeal(GameCore::Diplomacy::Deal::Direction, GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    0x208a8f3: mov    rbx,rax
    0x208a8f6: mov    rdi,r15
    0x208a8f9: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208a8fe: mov    ebp,eax
    0x208a900: mov    rdi,r12
    0x208a903: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208a908: lea    r8,[rsp+0x48]
    0x208a90d: mov    ecx,0xc4facbf2
    0x208a912: mov    rdi,rbx
    0x208a915: mov    esi,ebp
    0x208a917: mov    edx,eax
    0x208a919: call   1f290e0 <GameCore::Diplomacy::Deal::Manager::GetPossibleDealItems(GameCore::Diplomacy::Deal::Instance const*, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Types, eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>&)@plt>
    0x208a91e: mov    rdi,r15
    0x208a921: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x208a926: test   al,al
    0x208a928: je     208a952
    0x208a92a: mov    rdi,r12
    0x208a92d: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x208a932: mov    rdi,rax
    0x208a935: call   1fb8b40 <GameCore::AI::Diplomatic::GetTradeWithHuman() const@plt>
    0x208a93a: test   al,al
    0x208a93c: je     208a952
    0x208a93e: mov    rsi,QWORD PTR [rip+0x1a81a43]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x208a945: mov    rdi,r14
    0x208a948: call   1e27920 <FixedPointT<8u>::operator-() const@plt>
    0x208a94d: jmp    208ab23
    0x208a952: mov    QWORD PTR [rsp+0x30],r12
    0x208a957: mov    QWORD PTR [rsp+0x28],r15
    0x208a95c: mov    QWORD PTR [rsp+0x38],r14
    0x208a961: lea    r13,[rsp+0x18]
    0x208a966: xor    esi,esi
    0x208a968: mov    rdi,r13
    0x208a96b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208a970: lea    rbx,[rsp+0x48]
    0x208a975: mov    rdi,rbx
    0x208a978: call   1e8bc90 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::begin()@plt>
    0x208a97d: mov    rbp,rax
    0x208a980: mov    rdi,rbx
    0x208a983: call   1ed13a0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::end()@plt>
    0x208a988: mov    r14,rax
    0x208a98b: cmp    rbp,r14
    0x208a98e: je     208aaac
    0x208a994: lea    r12,[rsp+0x10]
    0x208a999: lea    r15,[rsp+0x40]
    0x208a99e: xchg   ax,ax
    0x208a9a0: mov    rbx,r15
    0x208a9a3: xor    esi,esi
    0x208a9a5: mov    rdi,r12
    0x208a9a8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208a9ad: mov    rdi,QWORD PTR [rbp+0x0]
    0x208a9b1: test   rdi,rdi
    0x208a9b4: je     208aa60
    0x208a9ba: mov    rax,QWORD PTR [rdi]
    0x208a9bd: call   QWORD PTR [rax+0x10]
    0x208a9c0: cmp    eax,0x5eb0df7
    0x208a9c5: mov    r15,rbx
    0x208a9c8: je     208aa83
    0x208a9ce: cmp    eax,0xd384eeb7
    0x208a9d3: je     208aa83
    0x208a9d9: cmp    eax,0xc03f9783
    0x208a9de: jne    208aa65
    0x208a9e4: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x208a9e9: mov    r15,rax
    0x208a9ec: mov    rdi,QWORD PTR [rsp+0x28]
    0x208a9f1: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208a9f6: mov    rdi,r15
    0x208a9f9: mov    esi,eax
    0x208a9fb: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x208aa00: mov    rdi,rax
    0x208aa03: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x208aa08: mov    r15,rax
    0x208aa0b: mov    rdi,QWORD PTR [rbp+0x0]
    0x208aa0f: mov    rax,QWORD PTR [rdi]
    0x208aa12: call   QWORD PTR [rax+0x58]
    0x208aa15: mov    rdi,rax
    0x208aa18: call   1ed79b0 <Data::TypedVariant::operator unsigned int() const@plt>
    0x208aa1d: xor    edx,edx
    0x208aa1f: mov    ecx,0x1
    0x208aa24: mov    rdi,r15
    0x208aa27: mov    esi,eax
    0x208aa29: call   1f5c170 <GameCore::Player::Resources::GetResourceAmount(GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, bool) const@plt>
    0x208aa2e: cmp    eax,0x2
    0x208aa31: mov    r15,rbx
    0x208aa34: jl     208aa83
    0x208aa36: mov    rdi,QWORD PTR [rbp+0x0]
    0x208aa3a: mov    rax,QWORD PTR [rdi]
    0x208aa3d: mov    esi,0x1
    0x208aa42: call   QWORD PTR [rax+0x40]
    0x208aa45: mov    rdx,QWORD PTR [rbp+0x0]
    0x208aa49: xor    ecx,ecx
    0x208aa4b: mov    rdi,r15
    0x208aa4e: mov    rsi,QWORD PTR [rsp+0x20]
    0x208aa53: call   1e63c00 <GameCore::AI::Diplomatic::EvaluateDealItem(GameCore::Diplomacy::Deal::Item::Instance&, bool) const@plt>
    0x208aa58: jmp    208aa78
    0x208aa5a: nop    WORD PTR [rax+rax*1+0x0]
    0x208aa60: mov    r15,rbx
    0x208aa63: jmp    208aa9f
    0x208aa65: mov    rdx,QWORD PTR [rbp+0x0]
    0x208aa69: xor    ecx,ecx
    0x208aa6b: mov    rdi,r15
    0x208aa6e: mov    rsi,QWORD PTR [rsp+0x20]
    0x208aa73: call   1e63c00 <GameCore::AI::Diplomatic::EvaluateDealItem(GameCore::Diplomacy::Deal::Item::Instance&, bool) const@plt>
    0x208aa78: mov    rdi,r12
    0x208aa7b: mov    rsi,r15
    0x208aa7e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x208aa83: mov    rdi,r13
    0x208aa86: mov    rsi,r12
    0x208aa89: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x208aa8e: test   al,al
    0x208aa90: mov    rsi,r13
    0x208aa93: cmovne rsi,r12
    0x208aa97: mov    rdi,r13
    0x208aa9a: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x208aa9f: add    rbp,0x8
    0x208aaa3: cmp    r14,rbp
    0x208aaa6: jne    208a9a0
    0x208aaac: mov    r14,QWORD PTR [rip+0x1a7ee9d]        # 3b09950 <GameCore::AI::INDEX_DIPLOACTION_PROPOSE_TRADE-0xf7058>
    0x208aab3: mov    r8d,DWORD PTR [r14]
    0x208aab6: mov    DWORD PTR [rsp],0x1
    0x208aabd: lea    rdi,[rsp+0x10]
    0x208aac2: mov    r9d,0x1
    0x208aac8: mov    rbp,QWORD PTR [rsp+0x28]
    0x208aacd: mov    rdx,rbp
    0x208aad0: mov    rcx,QWORD PTR [rsp+0x20]
    0x208aad5: call   1f46f80 <GameCore::AI::DiploActions::GetThreatValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x208aada: lea    rdi,[rsp+0x18]
    0x208aadf: lea    rsi,[rsp+0x10]
    0x208aae4: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x208aae9: mov    rbx,QWORD PTR [rsp+0x30]
    0x208aaee: mov    rdi,rbx
    0x208aaf1: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x208aaf6: mov    r8d,DWORD PTR [r14]
    0x208aaf9: lea    rdi,[rsp+0x10]
    0x208aafe: mov    rsi,rbx
    0x208ab01: mov    rdx,rbp
    0x208ab04: mov    rcx,rax
    0x208ab07: call   1f69890 <GameCore::AI::DiploActions::GetActionWorth(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x208ab0c: mov    r14,QWORD PTR [rsp+0x38]
    0x208ab11: lea    rsi,[rsp+0x18]
    0x208ab16: lea    rdx,[rsp+0x10]
    0x208ab1b: mov    rdi,r14
    0x208ab1e: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x208ab23: lea    rdi,[rsp+0x48]
    0x208ab28: call   1f1abf0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::~vector()@plt>
    0x208ab2d: mov    rax,r14
    0x208ab30: add    rsp,0x68
    0x208ab34: pop    rbx
    0x208ab35: pop    r12
    0x208ab37: pop    r13
    0x208ab39: pop    r14
    0x208ab3b: pop    r15
    0x208ab3d: pop    rbp
    0x208ab3e: ret
    0x208ab3f: jmp    208ab4d
    0x208ab41: jmp    208ab4d
    0x208ab43: jmp    208ab4d
    0x208ab45: jmp    208ab4d
    0x208ab47: jmp    208ab4d
    0x208ab49: jmp    208ab4d
    0x208ab4b: jmp    208ab4d
    0x208ab4d: mov    rbx,rax
    0x208ab50: lea    rdi,[rsp+0x48]
    0x208ab55: call   1f1abf0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::~vector()@plt>
    0x208ab5a: mov    rdi,rbx
    0x208ab5d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x208a8b0";
}
// XP2 pending 0x208ab70
bool GameCore::AI::ProposeDealEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    /* XP2 assembly
    0x208ab70: push   rbp
    0x208ab71: push   r15
    0x208ab73: push   r14
    0x208ab75: push   r13
    0x208ab77: push   r12
    0x208ab79: push   rbx
    0x208ab7a: sub    rsp,0x38
    0x208ab7e: mov    r13,rsi
    0x208ab81: mov    r14,rdi
    0x208ab84: mov    rdi,r13
    0x208ab87: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x208ab8c: test   al,al
    0x208ab8e: je     208abab
    0x208ab90: mov    rdi,r14
    0x208ab93: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x208ab98: mov    rdi,rax
    0x208ab9b: call   1fb8b40 <GameCore::AI::Diplomatic::GetTradeWithHuman() const@plt>
    0x208aba0: mov    bpl,0x1
    0x208aba3: test   al,al
    0x208aba5: jne    208ad48
    0x208abab: mov    rdi,r14
    0x208abae: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x208abb3: mov    rcx,QWORD PTR [rip+0x1a7ed96]        # 3b09950 <GameCore::AI::INDEX_DIPLOACTION_PROPOSE_TRADE-0xf7058>
    0x208abba: mov    r8d,DWORD PTR [rcx]
    0x208abbd: lea    r15,[rsp+0x18]
    0x208abc2: mov    rdi,r15
    0x208abc5: mov    rsi,r14
    0x208abc8: mov    rdx,r13
    0x208abcb: mov    rcx,rax
    0x208abce: call   1f69890 <GameCore::AI::DiploActions::GetActionWorth(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x208abd3: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x208abd8: mov    rdi,rax
    0x208abdb: call   1f440c0 <GameCore::Game::GlobalParameters::AI_TURNS_BETWEEN_TRADES() const@plt>
    0x208abe0: mov    r12d,eax
    0x208abe3: lea    rbx,[rsp+0x20]
    0x208abe8: xor    ebp,ebp
    0x208abea: xor    esi,esi
    0x208abec: mov    rdi,rbx
    0x208abef: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208abf4: mov    rdi,r15
    0x208abf7: mov    rsi,rbx
    0x208abfa: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x208abff: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x208ac04: mov    rdi,rax
    0x208ac07: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x208ac0c: mov    r15d,eax
    0x208ac0f: mov    rdi,r14
    0x208ac12: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x208ac17: mov    rbx,rax
    0x208ac1a: mov    rdi,r13
    0x208ac1d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208ac22: mov    rdi,rbx
    0x208ac25: mov    esi,eax
    0x208ac27: call   1f6f310 <GameCore::Player::Diplomacy::GetLastTurnOfferedDeal(GameCore::PlayerTypes) const@plt>
    0x208ac2c: add    eax,r12d
    0x208ac2f: cmp    eax,r15d
    0x208ac32: jge    208ad48
    0x208ac38: mov    rdi,r13
    0x208ac3b: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x208ac40: test   al,al
    0x208ac42: je     208ac6a
    0x208ac44: call   1f58e90 <GameCore::Game::DiplomaticRelations::Get()@plt>
    0x208ac49: mov    rbx,rax
    0x208ac4c: mov    rdi,r13
    0x208ac4f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208ac54: mov    rdi,rbx
    0x208ac57: mov    esi,eax
    0x208ac59: call   1f450b0 <GameCore::Game::DiplomaticRelations::GetLastTurnPlayerWasOfferedDeal(GameCore::PlayerTypes) const@plt>
    0x208ac5e: add    eax,0x2
    0x208ac61: cmp    eax,r15d
    0x208ac64: jge    208ad46
    0x208ac6a: mov    rdi,r14
    0x208ac6d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208ac72: mov    ebx,eax
    0x208ac74: mov    rdi,r13
    0x208ac77: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208ac7c: xor    ebp,ebp
    0x208ac7e: xor    edi,edi
    0x208ac80: mov    esi,ebx
    0x208ac82: mov    edx,eax
    0x208ac84: call   1f3a520 <GameCore::Diplomacy::Deal::Manager::GetWorkingDeal(GameCore::Diplomacy::Deal::Direction, GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    0x208ac89: mov    r15,rax
    0x208ac8c: test   r15,r15
    0x208ac8f: je     208ad48
    0x208ac95: mov    rdi,r15
    0x208ac98: call   1e57eb0 <GameCore::Diplomacy::Deal::Instance::ClearItems()@plt>
    0x208ac9d: mov    rdi,rsp
    0x208aca0: mov    esi,0x14
    0x208aca5: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208acaa: mov    rdi,r13
    0x208acad: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x208acb2: test   al,al
    0x208acb4: je     208acd7
    0x208acb6: mov    rdi,r14
    0x208acb9: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x208acbe: mov    rdi,rax
    0x208acc1: call   1fb8b40 <GameCore::AI::Diplomatic::GetTradeWithHuman() const@plt>
    0x208acc6: test   al,al
    0x208acc8: je     208acd7
    0x208acca: mov    rdi,rsp
    0x208accd: mov    esi,0x1388
    0x208acd2: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x208acd7: lea    rdi,[rsp+0x20]
    0x208acdc: call   1f1b230 <Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x208ace1: mov    rdi,r14
    0x208ace4: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x208ace9: mov    rbx,rax
    0x208acec: lea    rdi,[rsp+0x10]
    0x208acf1: mov    rsi,rsp
    0x208acf4: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x208acf9: lea    rdi,[rsp+0x8]
    0x208acfe: lea    rsi,[rsp+0x18]
    0x208ad03: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x208ad08: lea    rdx,[rsp+0x10]
    0x208ad0d: lea    rcx,[rsp+0x20]
    0x208ad12: lea    r8,[rsp+0x8]
    0x208ad17: mov    r9d,0x0
    0x208ad1d: mov    rdi,rbx
    0x208ad20: mov    rsi,r15
    0x208ad23: push   0x0
    0x208ad25: push   0xffffffffffffffff
    0x208ad27: call   1e06d70 <GameCore::AI::Diplomatic::CanBuildDeal(GameCore::Diplomacy::Deal::Instance&, FixedPointT<8u>, Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >&, FixedPointT<8u>, bool, GameCore::PlayerTypes, bool) const@plt>
    0x208ad2c: add    rsp,0x10
    0x208ad30: mov    ebp,eax
    0x208ad32: mov    rdi,r15
    0x208ad35: call   1e57eb0 <GameCore::Diplomacy::Deal::Instance::ClearItems()@plt>
    0x208ad3a: lea    rdi,[rsp+0x20]
    0x208ad3f: call   1e95eb0 <Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x208ad44: jmp    208ad48
    0x208ad46: xor    ebp,ebp
    0x208ad48: mov    eax,ebp
    0x208ad4a: add    rsp,0x38
    0x208ad4e: pop    rbx
    0x208ad4f: pop    r12
    0x208ad51: pop    r13
    0x208ad53: pop    r14
    0x208ad55: pop    r15
    0x208ad57: pop    rbp
    0x208ad58: ret
    0x208ad59: mov    rbx,rax
    0x208ad5c: lea    rdi,[rsp+0x20]
    0x208ad61: call   1e95eb0 <Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x208ad66: mov    rdi,rbx
    0x208ad69: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x208ab70";
}
// XP2 pending 0x2092f60
void GameCore::AI::ProposeDealEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    /* XP2 assembly
    0x2092f60: ret
    */
    throw "TODO: reconstruct 0x2092f60";
}
// XP2 pending 0x208ad70
void GameCore::AI::ProposeDealEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x208ad70: push   rbp
    0x208ad71: push   r15
    0x208ad73: push   r14
    0x208ad75: push   r13
    0x208ad77: push   r12
    0x208ad79: push   rbx
    0x208ad7a: sub    rsp,0x48
    0x208ad7e: mov    rbp,rsi
    0x208ad81: mov    r12,rdi
    0x208ad84: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208ad89: mov    ebx,eax
    0x208ad8b: mov    rdi,rbp
    0x208ad8e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208ad93: xor    edi,edi
    0x208ad95: mov    esi,ebx
    0x208ad97: mov    edx,eax
    0x208ad99: call   1f3a520 <GameCore::Diplomacy::Deal::Manager::GetWorkingDeal(GameCore::Diplomacy::Deal::Direction, GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    0x208ad9e: test   rax,rax
    0x208ada1: je     208b1be
    0x208ada7: mov    QWORD PTR [rsp+0x18],rax
    0x208adac: mov    rdi,rax
    0x208adaf: call   1e57eb0 <GameCore::Diplomacy::Deal::Instance::ClearItems()@plt>
    0x208adb4: mov    rdi,r12
    0x208adb7: call   1e2c620 <GameCore::Player::Instance::GetDiplomaticAI()@plt>
    0x208adbc: mov    rcx,QWORD PTR [rip+0x1a7eb8d]        # 3b09950 <GameCore::AI::INDEX_DIPLOACTION_PROPOSE_TRADE-0xf7058>
    0x208adc3: mov    r8d,DWORD PTR [rcx]
    0x208adc6: lea    rdi,[rsp+0x10]
    0x208adcb: mov    rsi,r12
    0x208adce: mov    rdx,rbp
    0x208add1: mov    rcx,rax
    0x208add4: call   1f69890 <GameCore::AI::DiploActions::GetActionWorth(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x208add9: lea    rdi,[rsp+0x20]
    0x208adde: mov    esi,0x14
    0x208ade3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208ade8: mov    QWORD PTR [rsp+0x28],rbp
    0x208aded: mov    rdi,rbp
    0x208adf0: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x208adf5: test   al,al
    0x208adf7: je     208ae2c
    0x208adf9: mov    rdi,r12
    0x208adfc: call   1e2c620 <GameCore::Player::Instance::GetDiplomaticAI()@plt>
    0x208ae01: mov    rdi,rax
    0x208ae04: call   1fb8b40 <GameCore::AI::Diplomatic::GetTradeWithHuman() const@plt>
    0x208ae09: test   al,al
    0x208ae0b: je     208ae2c
    0x208ae0d: lea    rdi,[rsp+0x20]
    0x208ae12: mov    esi,0x1388
    0x208ae17: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x208ae1c: mov    rdi,r12
    0x208ae1f: call   1e2c620 <GameCore::Player::Instance::GetDiplomaticAI()@plt>
    0x208ae24: mov    rdi,rax
    0x208ae27: call   1e42200 <GameCore::AI::Diplomatic::ClearRequestedItems()@plt>
    0x208ae2c: mov    rdi,r12
    0x208ae2f: call   1e2c620 <GameCore::Player::Instance::GetDiplomaticAI()@plt>
    0x208ae34: mov    rbx,rax
    0x208ae37: lea    r13,[rsp+0x40]
    0x208ae3c: lea    rsi,[rsp+0x20]
    0x208ae41: mov    rdi,r13
    0x208ae44: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x208ae49: lea    rbp,[rsp+0x38]
    0x208ae4e: lea    r14,[rsp+0x10]
    0x208ae53: mov    rdi,rbp
    0x208ae56: mov    rsi,r14
    0x208ae59: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x208ae5e: lea    r15,[rsp+0x8]
    0x208ae63: xor    esi,esi
    0x208ae65: mov    rdi,r15
    0x208ae68: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208ae6d: mov    rdi,r14
    0x208ae70: mov    rsi,r15
    0x208ae73: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x208ae78: movzx  eax,al
    0x208ae7b: mov    DWORD PTR [rsp],eax
    0x208ae7e: xor    r8d,r8d
    0x208ae81: mov    r9d,0xffffffff
    0x208ae87: mov    rdi,rbx
    0x208ae8a: mov    rbx,QWORD PTR [rsp+0x18]
    0x208ae8f: mov    rsi,rbx
    0x208ae92: mov    rdx,r13
    0x208ae95: mov    rcx,rbp
    0x208ae98: call   1e7ab40 <GameCore::AI::Diplomatic::TryBuildDeal(GameCore::Diplomacy::Deal::Instance&, FixedPointT<8u>, FixedPointT<8u>, bool, GameCore::PlayerTypes, bool)@plt>
    0x208ae9d: test   al,al
    0x208ae9f: je     208b1be
    0x208aea5: mov    rdi,rbx
    0x208aea8: call   1fae940 <GameCore::Diplomacy::Deal::Instance::Validate()@plt>
    0x208aead: lea    rbp,[rsp+0x8]
    0x208aeb2: xor    esi,esi
    0x208aeb4: mov    rdi,rbp
    0x208aeb7: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208aebc: lea    rdi,[rsp+0x10]
    0x208aec1: mov    rsi,rbp
    0x208aec4: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x208aec9: test   al,al
    0x208aecb: je     208afa4
    0x208aed1: mov    rdi,rbx
    0x208aed4: call   1f27850 <GameCore::Diplomacy::Deal::Instance::GetItems() const@plt>
    0x208aed9: mov    rbp,rax
    0x208aedc: mov    rdi,rbp
    0x208aedf: call   1ea5750 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::begin() const@plt>
    0x208aee4: mov    rbx,rax
    0x208aee7: mov    rdi,rbp
    0x208aeea: call   1eabcd0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::end() const@plt>
    0x208aeef: mov    r13,rax
    0x208aef2: cmp    rbx,r13
    0x208aef5: je     208af3b
    0x208aef7: mov    r14d,0x5
    0x208aefd: mov    r15d,0x4
    0x208af03: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x208af10: mov    rdi,QWORD PTR [rbx]
    0x208af13: call   1ea6a30 <GameCore::Diplomacy::Deal::Item::Instance::GetFromPlayer() const@plt>
    0x208af18: mov    ebp,eax
    0x208af1a: mov    rdi,r12
    0x208af1d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208af22: cmp    ebp,eax
    0x208af24: cmove  r14d,r15d
    0x208af28: add    rbx,0x8
    0x208af2c: cmp    r13,rbx
    0x208af2f: jne    208af10
    0x208af31: cmp    r14d,0x5
    0x208af35: jne    208b110
    0x208af3b: mov    rdi,r12
    0x208af3e: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x208af43: mov    rdi,rax
    0x208af46: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x208af4b: mov    rbx,rax
    0x208af4e: mov    r14,QWORD PTR [rsp+0x28]
    0x208af53: mov    rdi,r14
    0x208af56: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208af5b: mov    rdi,rbx
    0x208af5e: mov    esi,eax
    0x208af60: call   1e3b1d0 <GameCore::AI::CivKnowledge::GetWarKnowledge(GameCore::PlayerTypes) const@plt>
    0x208af65: lea    rbx,[rsp+0x30]
    0x208af6a: mov    rdi,rbx
    0x208af6d: mov    rsi,rax
    0x208af70: call   1eb00a0 <GameCore::AI::WarKnowledge::CurrentWarScore() const@plt>
    0x208af75: lea    rbp,[rsp+0x8]
    0x208af7a: mov    esi,0xffffffce
    0x208af7f: mov    rdi,rbp
    0x208af82: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208af87: mov    rdi,rbx
    0x208af8a: mov    rsi,rbp
    0x208af8d: call   1f09140 <FixedPointT<8u>::operator<=(FixedPointT<8u> const&) const@plt>
    0x208af92: test   al,al
    0x208af94: je     208b036
    0x208af9a: mov    rdi,QWORD PTR [rsp+0x18]
    0x208af9f: jmp    208b075
    0x208afa4: lea    rbx,[rsp+0x8]
    0x208afa9: xor    esi,esi
    0x208afab: mov    rdi,rbx
    0x208afae: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208afb3: lea    rdi,[rsp+0x10]
    0x208afb8: mov    rsi,rbx
    0x208afbb: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x208afc0: mov    r14d,0x4
    0x208afc6: test   al,al
    0x208afc8: je     208b110
    0x208afce: mov    rdi,QWORD PTR [rsp+0x18]
    0x208afd3: call   1f27850 <GameCore::Diplomacy::Deal::Instance::GetItems() const@plt>
    0x208afd8: mov    rbp,rax
    0x208afdb: mov    rdi,rbp
    0x208afde: call   1ea5750 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::begin() const@plt>
    0x208afe3: mov    rbx,rax
    0x208afe6: mov    rdi,rbp
    0x208afe9: call   1eabcd0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::end() const@plt>
    0x208afee: mov    r13,rax
    0x208aff1: mov    r14d,0xb
    0x208aff7: cmp    rbx,r13
    0x208affa: je     208b110
    0x208b000: mov    r15d,0x4
    0x208b006: cs nop WORD PTR [rax+rax*1+0x0]
    0x208b010: mov    rdi,QWORD PTR [rbx]
    0x208b013: call   1ea6a30 <GameCore::Diplomacy::Deal::Item::Instance::GetFromPlayer() const@plt>
    0x208b018: mov    ebp,eax
    0x208b01a: mov    rdi,r12
    0x208b01d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b022: cmp    ebp,eax
    0x208b024: cmovne r14d,r15d
    0x208b028: add    rbx,0x8
    0x208b02c: cmp    r13,rbx
    0x208b02f: jne    208b010
    0x208b031: jmp    208b110
    0x208b036: mov    rdi,r12
    0x208b039: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x208b03e: mov    esi,0xffffffff
    0x208b043: xor    edx,edx
    0x208b045: mov    rdi,rax
    0x208b048: call   1ee8610 <GameCore::Player::Stats::GetMilitaryStrength(GameCore::DomainTypes, bool) const@plt>
    0x208b04d: mov    ebx,eax
    0x208b04f: mov    rdi,r14
    0x208b052: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x208b057: mov    esi,0xffffffff
    0x208b05c: xor    edx,edx
    0x208b05e: mov    rdi,rax
    0x208b061: call   1ee8610 <GameCore::Player::Stats::GetMilitaryStrength(GameCore::DomainTypes, bool) const@plt>
    0x208b066: sub    ebx,eax
    0x208b068: cmp    ebx,0xffffffec
    0x208b06b: mov    rbp,QWORD PTR [rsp+0x18]
    0x208b070: jg     208b085
    0x208b072: mov    rdi,rbp
    0x208b075: call   1e57eb0 <GameCore::Diplomacy::Deal::Instance::ClearItems()@plt>
    0x208b07a: mov    r14d,0x5
    0x208b080: jmp    208b110
    0x208b085: mov    rdi,rbp
    0x208b088: call   1f27850 <GameCore::Diplomacy::Deal::Instance::GetItems() const@plt>
    0x208b08d: mov    rdi,rax
    0x208b090: call   1ea5750 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::begin() const@plt>
    0x208b095: mov    rbx,rax
    0x208b098: mov    rdi,rbp
    0x208b09b: call   1f27850 <GameCore::Diplomacy::Deal::Instance::GetItems() const@plt>
    0x208b0a0: mov    rdi,rax
    0x208b0a3: call   1eabcd0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::end() const@plt>
    0x208b0a8: mov    r14d,0x5
    0x208b0ae: cmp    rbx,rax
    0x208b0b1: jne    208b0d5
    0x208b0b3: jmp    208b110
    0x208b0b5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x208b0c0: mov    rdi,rbp
    0x208b0c3: call   1f27850 <GameCore::Diplomacy::Deal::Instance::GetItems() const@plt>
    0x208b0c8: mov    rdi,rax
    0x208b0cb: call   1eabcd0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::end() const@plt>
    0x208b0d0: cmp    rbx,rax
    0x208b0d3: je     208b110
    0x208b0d5: mov    rdi,QWORD PTR [rbx]
    0x208b0d8: call   1fb87f0 <GameCore::Diplomacy::Deal::Item::Instance::GetDuration() const@plt>
    0x208b0dd: test   eax,eax
    0x208b0df: je     208b0f0
    0x208b0e1: add    rbx,0x8
    0x208b0e5: jmp    208b0c0
    0x208b0e7: nop    WORD PTR [rax+rax*1+0x0]
    0x208b0f0: mov    rsi,QWORD PTR [rbx]
    0x208b0f3: mov    rdi,rbp
    0x208b0f6: call   1f47f60 <GameCore::Diplomacy::Deal::Instance::RemoveItem(GameCore::Diplomacy::Deal::Item::Instance*)@plt>
    0x208b0fb: mov    rdi,rbp
    0x208b0fe: call   1f27850 <GameCore::Diplomacy::Deal::Instance::GetItems() const@plt>
    0x208b103: mov    rdi,rax
    0x208b106: call   1ea5750 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::begin() const@plt>
    0x208b10b: mov    rbx,rax
    0x208b10e: jmp    208b0c0
    0x208b110: mov    rbp,QWORD PTR [rsp+0x18]
    0x208b115: mov    rdi,rbp
    0x208b118: call   1f44de0 <GameCore::Diplomacy::Deal::Instance::GetItemCount() const@plt>
    0x208b11d: test   eax,eax
    0x208b11f: je     208b1be
    0x208b125: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x208b12a: mov    rdi,rax
    0x208b12d: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x208b132: lea    rdi,[rax+0x588]
    0x208b139: mov    rsi,r12
    0x208b13c: mov    rbx,QWORD PTR [rsp+0x28]
    0x208b141: mov    rdx,rbx
    0x208b144: mov    ecx,r14d
    0x208b147: mov    r8,rbp
    0x208b14a: call   1ec7940 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Diplomacy::Deal::ProposalAction, GameCore::Diplomacy::Deal::Instance const&), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Diplomacy::Deal::ProposalAction, GameCore::Diplomacy::Deal::Instance const&)@plt>
    0x208b14f: mov    rdi,r12
    0x208b152: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b157: mov    ebp,eax
    0x208b159: mov    rdi,rbx
    0x208b15c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b161: xor    ecx,ecx
    0x208b163: xor    r8d,r8d
    0x208b166: mov    edi,r14d
    0x208b169: mov    esi,ebp
    0x208b16b: mov    edx,eax
    0x208b16d: call   1f87c10 <GameCore::Diplomacy::Deal::Manager::SendWorkingDeal(GameCore::Diplomacy::Deal::ProposalAction, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::ProposalAction, Data::TypedVariantMap*)@plt>
    0x208b172: mov    rdi,r12
    0x208b175: call   1e9d610 <GameCore::Player::Instance::EditDiplomacy()@plt>
    0x208b17a: mov    r14,rax
    0x208b17d: mov    rdi,rbx
    0x208b180: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b185: mov    ebp,eax
    0x208b187: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x208b18c: mov    rdi,rax
    0x208b18f: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x208b194: mov    rdi,r14
    0x208b197: mov    esi,ebp
    0x208b199: mov    edx,eax
    0x208b19b: call   1f53ae0 <GameCore::Player::Diplomacy::SetLastTurnOfferedDeal(GameCore::PlayerTypes, int)@plt>
    0x208b1a0: mov    rdi,rbx
    0x208b1a3: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x208b1a8: test   al,al
    0x208b1aa: je     208b1be
    0x208b1ac: mov    rdi,r12
    0x208b1af: call   1e2c620 <GameCore::Player::Instance::GetDiplomaticAI()@plt>
    0x208b1b4: xor    esi,esi
    0x208b1b6: mov    rdi,rax
    0x208b1b9: call   1fb87e8 <GameCore::AI::Diplomatic::SetTradeWithHuman(bool)@plt>
    0x208b1be: add    rsp,0x48
    0x208b1c2: pop    rbx
    0x208b1c3: pop    r12
    0x208b1c5: pop    r13
    0x208b1c7: pop    r14
    0x208b1c9: pop    r15
    0x208b1cb: pop    rbp
    0x208b1cc: ret
    */
    throw "TODO: reconstruct 0x208ad70";
}
// XP2 pending 0x2092f70
GameCore::FixedPoint GameCore::AI::ProposeDealEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x2092f70: push   rbx
    0x2092f71: mov    rbx,rdi
    0x2092f74: xor    esi,esi
    0x2092f76: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2092f7b: mov    rax,rbx
    0x2092f7e: pop    rbx
    0x2092f7f: ret
    */
    throw "TODO: reconstruct 0x2092f70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::ProposePeaceEvaluator
// XP2 pending 0x20877b0
GameCore::FixedPoint GameCore::AI::ProposePeaceEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic *) {
    /* XP2 assembly
    0x20877b0: push   r15
    0x20877b2: push   r14
    0x20877b4: push   rbx
    0x20877b5: sub    rsp,0x10
    0x20877b9: mov    rbx,rdi
    0x20877bc: lea    r14,[rsp+0x8]
    0x20877c1: mov    rdi,r14
    0x20877c4: call   1f244d0 <GameCore::AI::PeaceDealValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)@plt>
    0x20877c9: mov    r15,rsp
    0x20877cc: mov    esi,0xffffffff
    0x20877d1: mov    rdi,r15
    0x20877d4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20877d9: mov    rdi,rbx
    0x20877dc: mov    rsi,r14
    0x20877df: mov    rdx,r15
    0x20877e2: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20877e7: mov    rax,rbx
    0x20877ea: add    rsp,0x10
    0x20877ee: pop    rbx
    0x20877ef: pop    r14
    0x20877f1: pop    r15
    0x20877f3: ret
    */
    throw "TODO: reconstruct 0x20877b0";
}
// XP2 pending 0x2087800
GameCore::FixedPoint GameCore::AI::ProposePeaceEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x2087800: push   rbx
    0x2087801: mov    rbx,rdi
    0x2087804: call   1f244d0 <GameCore::AI::PeaceDealValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)@plt>
    0x2087809: mov    rax,rbx
    0x208780c: pop    rbx
    0x208780d: ret
    */
    throw "TODO: reconstruct 0x2087800";
}
// XP2 pending 0x2087810
bool GameCore::AI::ProposePeaceEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    /* XP2 assembly
    0x2087810: push   rbp
    0x2087811: push   r15
    0x2087813: push   r14
    0x2087815: push   r13
    0x2087817: push   r12
    0x2087819: push   rbx
    0x208781a: push   rax
    0x208781b: mov    r15,rsi
    0x208781e: mov    r14,rdi
    0x2087821: mov    rdi,r15
    0x2087824: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x2087829: test   al,al
    0x208782b: je     208794b
    0x2087831: mov    rdi,r14
    0x2087834: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2087839: mov    rbx,rax
    0x208783c: mov    rdi,r15
    0x208783f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2087844: mov    rdi,rbx
    0x2087847: mov    esi,eax
    0x2087849: call   1f6f310 <GameCore::Player::Diplomacy::GetLastTurnOfferedDeal(GameCore::PlayerTypes) const@plt>
    0x208784e: mov    ebx,eax
    0x2087850: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2087855: mov    rdi,rax
    0x2087858: call   1f56200 <GameCore::Game::GlobalParameters::AI_TURNS_BETWEEN_PEACE_OFFERS() const@plt>
    0x208785d: mov    ebp,eax
    0x208785f: add    ebp,ebx
    0x2087861: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2087866: mov    rdi,rax
    0x2087869: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x208786e: cmp    ebp,eax
    0x2087870: jg     2087990
    0x2087876: mov    rdi,r14
    0x2087879: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x208787e: mov    rbx,rax
    0x2087881: mov    rdi,r15
    0x2087884: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2087889: mov    edx,0x8bbf84cc
    0x208788e: mov    ecx,0x209afa81
    0x2087893: mov    rdi,rbx
    0x2087896: mov    esi,eax
    0x2087898: call   1f5b0c0 <GameCore::AI::Diplomatic::IsItemExcluded(GameCore::PlayerTypes, unsigned int, unsigned int) const@plt>
    0x208789d: test   al,al
    0x208789f: jne    2087990
    0x20878a5: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20878aa: mov    rdi,rax
    0x20878ad: call   1f67580 <GameCore::Player::Manager::GetAliveMajorIDs() const@plt>
    0x20878b2: mov    rbp,rax
    0x20878b5: mov    rdi,rbp
    0x20878b8: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x20878bd: mov    rbx,rax
    0x20878c0: mov    rdi,rbp
    0x20878c3: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x20878c8: mov    r12,rax
    0x20878cb: cmp    rbx,r12
    0x20878ce: je     20879a1
    0x20878d4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20878e0: mov    ebp,DWORD PTR [rbx]
    0x20878e2: mov    rdi,r14
    0x20878e5: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20878ea: cmp    ebp,eax
    0x20878ec: je     2087940
    0x20878ee: mov    rdi,r15
    0x20878f1: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20878f6: cmp    ebp,eax
    0x20878f8: je     2087940
    0x20878fa: mov    rdi,r14
    0x20878fd: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2087902: mov    edi,eax
    0x2087904: mov    esi,ebp
    0x2087906: call   1f43da0 <GameCore::Diplomacy::Deal::Manager::HasPendingDeal(GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    0x208790b: test   al,al
    0x208790d: je     2087940
    0x208790f: mov    rdi,r15
    0x2087912: call   1eb03c0 <GameCore::Player::Instance::GetTeam() const@plt>
    0x2087917: mov    r13d,eax
    0x208791a: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x208791f: mov    rdi,rax
    0x2087922: mov    esi,ebp
    0x2087924: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2087929: mov    rdi,rax
    0x208792c: call   1eb03c0 <GameCore::Player::Instance::GetTeam() const@plt>
    0x2087931: cmp    r13d,eax
    0x2087934: je     2087990
    0x2087936: cs nop WORD PTR [rax+rax*1+0x0]
    0x2087940: add    rbx,0x4
    0x2087944: cmp    r12,rbx
    0x2087947: jne    20878e0
    0x2087949: jmp    20879a1
    0x208794b: mov    rdi,r15
    0x208794e: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x2087953: test   al,al
    0x2087955: jne    20879a1
    0x2087957: mov    rdi,r15
    0x208795a: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x208795f: test   al,al
    0x2087961: jne    20879a1
    0x2087963: call   1f58e90 <GameCore::Game::DiplomaticRelations::Get()@plt>
    0x2087968: mov    rbx,rax
    0x208796b: mov    rdi,r14
    0x208796e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2087973: mov    ebp,eax
    0x2087975: mov    rdi,r15
    0x2087978: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208797d: mov    rdi,rbx
    0x2087980: mov    esi,ebp
    0x2087982: mov    edx,eax
    0x2087984: call   1e251a0 <GameCore::Game::DiplomaticRelations::GetWarType(GameCore::PlayerTypes, GameCore::PlayerTypes) const@plt>
    0x2087989: cmp    eax,0x5064ce64
    0x208798e: jne    20879a1
    0x2087990: xor    eax,eax
    0x2087992: add    rsp,0x8
    0x2087996: pop    rbx
    0x2087997: pop    r12
    0x2087999: pop    r13
    0x208799b: pop    r14
    0x208799d: pop    r15
    0x208799f: pop    rbp
    0x20879a0: ret
    0x20879a1: mov    rdi,r14
    0x20879a4: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20879a9: mov    rbx,rax
    0x20879ac: mov    rdi,r15
    0x20879af: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20879b4: xor    edx,edx
    0x20879b6: xor    ecx,ecx
    0x20879b8: mov    rdi,rbx
    0x20879bb: mov    esi,eax
    0x20879bd: add    rsp,0x8
    0x20879c1: pop    rbx
    0x20879c2: pop    r12
    0x20879c4: pop    r13
    0x20879c6: pop    r14
    0x20879c8: pop    r15
    0x20879ca: pop    rbp
    0x20879cb: jmp    1fab360 <GameCore::Player::Diplomacy::CanMakePeaceWith(GameCore::PlayerTypes, bool, Data::TypedVariantMap*) const@plt>
    */
    throw "TODO: reconstruct 0x2087810";
}
// XP2 pending 0x2092ed0
void GameCore::AI::ProposePeaceEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    /* XP2 assembly
    0x2092ed0: ret
    */
    throw "TODO: reconstruct 0x2092ed0";
}
// XP2 pending 0x20879d0
void GameCore::AI::ProposePeaceEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x20879d0: push   rbp
    0x20879d1: push   r15
    0x20879d3: push   r14
    0x20879d5: push   r13
    0x20879d7: push   r12
    0x20879d9: push   rbx
    0x20879da: sub    rsp,0x78
    0x20879de: mov    r13,rsi
    0x20879e1: mov    r14,rdi
    0x20879e4: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x20879e9: mov    rbx,rax
    0x20879ec: mov    rdi,r13
    0x20879ef: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20879f4: mov    rdi,rbx
    0x20879f7: mov    esi,eax
    0x20879f9: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x20879fe: mov    rdi,rax
    0x2087a01: call   1fb9160 <GameCore::Configuration::Player::Instance::GetCivilizationLevelTypeID() const@plt>
    0x2087a06: mov    ebp,eax
    0x2087a08: mov    rdi,r14
    0x2087a0b: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2087a10: mov    ebx,eax
    0x2087a12: mov    rdi,r13
    0x2087a15: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2087a1a: cmp    ebp,0xc2577075
    0x2087a20: jne    2087a3f
    0x2087a22: mov    edx,0xffffffff
    0x2087a27: xor    ecx,ecx
    0x2087a29: mov    edi,ebx
    0x2087a2b: mov    esi,eax
    0x2087a2d: call   1e5d950 <GameCore::Diplomacy::Action::SetWarState::Create(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::WarTypes, bool)@plt>
    0x2087a32: mov    rdi,rax
    0x2087a35: call   1f3a160 <GameCore::Diplomacy::Manager::SendAction(GameCore::Diplomacy::Action::Instance*)@plt>
    0x2087a3a: jmp    2087cf3
    0x2087a3f: xor    edi,edi
    0x2087a41: mov    esi,ebx
    0x2087a43: mov    edx,eax
    0x2087a45: call   1f3a520 <GameCore::Diplomacy::Deal::Manager::GetWorkingDeal(GameCore::Diplomacy::Deal::Direction, GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    0x2087a4a: mov    r15,rax
    0x2087a4d: test   r15,r15
    0x2087a50: je     2087cf3
    0x2087a56: mov    rdi,r15
    0x2087a59: call   1e57eb0 <GameCore::Diplomacy::Deal::Instance::ClearItems()@plt>
    0x2087a5e: lea    rdi,[rsp+0x58]
    0x2087a63: call   1ea9d00 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::vector()@plt>
    0x2087a68: mov    rdi,r14
    0x2087a6b: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2087a70: mov    ebx,eax
    0x2087a72: mov    rdi,r13
    0x2087a75: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2087a7a: lea    r8,[rsp+0x58]
    0x2087a7f: mov    ecx,0x8bbf84cc
    0x2087a84: mov    rdi,r15
    0x2087a87: mov    esi,ebx
    0x2087a89: mov    edx,eax
    0x2087a8b: call   1f290e0 <GameCore::Diplomacy::Deal::Manager::GetPossibleDealItems(GameCore::Diplomacy::Deal::Instance const*, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Types, eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>&)@plt>
    0x2087a90: lea    rbx,[rsp+0x58]
    0x2087a95: mov    rdi,rbx
    0x2087a98: call   1e8bc90 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::begin()@plt>
    0x2087a9d: mov    rbp,rax
    0x2087aa0: mov    rdi,rbx
    0x2087aa3: call   1ed13a0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::end()@plt>
    0x2087aa8: mov    rbx,rax
    0x2087aab: cmp    rbp,rbx
    0x2087aae: je     2087aef
    0x2087ab0: mov    rdi,QWORD PTR [rbp+0x0]
    0x2087ab4: call   1eecb90 <GameCore::Diplomacy::Deal::Item::Agreements::GetAgreementType() const@plt>
    0x2087ab9: cmp    eax,0x209afa81
    0x2087abe: je     2087acb
    0x2087ac0: add    rbp,0x8
    0x2087ac4: cmp    rbx,rbp
    0x2087ac7: jne    2087ab0
    0x2087ac9: jmp    2087aef
    0x2087acb: mov    rdi,r15
    0x2087ace: mov    rsi,rbp
    0x2087ad1: call   1f564a0 <GameCore::Diplomacy::Deal::Instance::AddItem(std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >&)@plt>
    0x2087ad6: mov    rcx,QWORD PTR [rax]
    0x2087ad9: mov    esi,0x1
    0x2087ade: mov    rdi,rax
    0x2087ae1: call   QWORD PTR [rcx+0xc8]
    0x2087ae7: mov    rdi,r15
    0x2087aea: call   1fae940 <GameCore::Diplomacy::Deal::Instance::Validate()@plt>
    0x2087aef: mov    rdi,r15
    0x2087af2: call   1f44de0 <GameCore::Diplomacy::Deal::Instance::GetItemCount() const@plt>
    0x2087af7: test   eax,eax
    0x2087af9: je     2087ce9
    0x2087aff: mov    rdi,r14
    0x2087b02: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2087b07: mov    rdi,rax
    0x2087b0a: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x2087b0f: mov    rbx,rax
    0x2087b12: mov    rdi,r13
    0x2087b15: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2087b1a: mov    rdi,rbx
    0x2087b1d: mov    esi,eax
    0x2087b1f: call   1e3b1d0 <GameCore::AI::CivKnowledge::GetWarKnowledge(GameCore::PlayerTypes) const@plt>
    0x2087b24: lea    rdi,[rsp+0x20]
    0x2087b29: mov    rsi,rax
    0x2087b2c: call   1eb00a0 <GameCore::AI::WarKnowledge::CurrentWarScore() const@plt>
    0x2087b31: lea    rdi,[rsp+0x18]
    0x2087b36: xor    esi,esi
    0x2087b38: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2087b3d: lea    rdi,[rsp+0x20]
    0x2087b42: lea    rsi,[rsp+0x18]
    0x2087b47: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2087b4c: test   al,al
    0x2087b4e: je     2087ba6
    0x2087b50: lea    rdi,[rsp+0x50]
    0x2087b55: lea    rsi,[rsp+0x20]
    0x2087b5a: call   1e461b0 <FixedPointT<8u>::Abs() const@plt>
    0x2087b5f: lea    rdi,[rsp+0x48]
    0x2087b64: mov    rsi,r14
    0x2087b67: mov    rdx,r13
    0x2087b6a: call   1fb8e68 <GameCore::AI::ProposePeaceEvaluator::Desirability(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)@plt>
    0x2087b6f: lea    rdi,[rsp+0x40]
    0x2087b74: mov    esi,0x2
    0x2087b79: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2087b7e: lea    rdi,[rsp+0x10]
    0x2087b83: lea    rsi,[rsp+0x48]
    0x2087b88: lea    rdx,[rsp+0x40]
    0x2087b8d: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x2087b92: lea    rdi,[rsp+0x50]
    0x2087b97: lea    rsi,[rsp+0x10]
    0x2087b9c: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2087ba1: mov    r12d,eax
    0x2087ba4: jmp    2087ba9
    0x2087ba6: xor    r12d,r12d
    0x2087ba9: mov    rdi,r14
    0x2087bac: call   1e2c620 <GameCore::Player::Instance::GetDiplomaticAI()@plt>
    0x2087bb1: mov    rcx,QWORD PTR [rip+0x1a86c98]        # 3b0e850 <GameCore::AI::INDEX_DIPLOACTION_MAKE_PEACE-0xf214c>
    0x2087bb8: mov    r8d,DWORD PTR [rcx]
    0x2087bbb: lea    rdi,[rsp+0x18]
    0x2087bc0: mov    rsi,r14
    0x2087bc3: mov    rdx,r13
    0x2087bc6: mov    rcx,rax
    0x2087bc9: call   1f69890 <GameCore::AI::DiploActions::GetActionWorth(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x2087bce: mov    rdi,r14
    0x2087bd1: call   1e2c620 <GameCore::Player::Instance::GetDiplomaticAI()@plt>
    0x2087bd6: mov    rbp,rax
    0x2087bd9: lea    rdi,[rsp+0x30]
    0x2087bde: mov    rsi,r14
    0x2087be1: mov    rdx,r13
    0x2087be4: call   1fb8e68 <GameCore::AI::ProposePeaceEvaluator::Desirability(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)@plt>
    0x2087be9: lea    rdi,[rsp+0x10]
    0x2087bee: mov    esi,0x2
    0x2087bf3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2087bf8: lea    rdi,[rsp+0x38]
    0x2087bfd: lea    rsi,[rsp+0x30]
    0x2087c02: lea    rdx,[rsp+0x10]
    0x2087c07: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x2087c0c: lea    rdi,[rsp+0x28]
    0x2087c11: lea    rsi,[rsp+0x18]
    0x2087c16: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2087c1b: mov    DWORD PTR [rsp],0x0
    0x2087c22: movzx  r8d,r12b
    0x2087c26: lea    rdx,[rsp+0x38]
    0x2087c2b: lea    rcx,[rsp+0x28]
    0x2087c30: mov    r9d,0xffffffff
    0x2087c36: mov    rdi,rbp
    0x2087c39: mov    rsi,r15
    0x2087c3c: call   1e7ab40 <GameCore::AI::Diplomatic::TryBuildDeal(GameCore::Diplomacy::Deal::Instance&, FixedPointT<8u>, FixedPointT<8u>, bool, GameCore::PlayerTypes, bool)@plt>
    0x2087c41: test   al,al
    0x2087c43: je     2087ce9
    0x2087c49: mov    rdi,r15
    0x2087c4c: call   1fae940 <GameCore::Diplomacy::Deal::Instance::Validate()@plt>
    0x2087c51: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2087c56: mov    rdi,rax
    0x2087c59: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2087c5e: lea    rdi,[rax+0x588]
    0x2087c65: mov    ecx,0x4
    0x2087c6a: mov    rsi,r14
    0x2087c6d: mov    rdx,r13
    0x2087c70: mov    r8,r15
    0x2087c73: call   1ec7940 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Diplomacy::Deal::ProposalAction, GameCore::Diplomacy::Deal::Instance const&), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Diplomacy::Deal::ProposalAction, GameCore::Diplomacy::Deal::Instance const&)@plt>
    0x2087c78: mov    rdi,r14
    0x2087c7b: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2087c80: mov    ebx,eax
    0x2087c82: mov    rdi,r13
    0x2087c85: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2087c8a: mov    edi,0x4
    0x2087c8f: xor    ecx,ecx
    0x2087c91: xor    r8d,r8d
    0x2087c94: mov    esi,ebx
    0x2087c96: mov    edx,eax
    0x2087c98: call   1f87c10 <GameCore::Diplomacy::Deal::Manager::SendWorkingDeal(GameCore::Diplomacy::Deal::ProposalAction, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::ProposalAction, Data::TypedVariantMap*)@plt>
    0x2087c9d: mov    rdi,r14
    0x2087ca0: call   1e9d610 <GameCore::Player::Instance::EditDiplomacy()@plt>
    0x2087ca5: mov    rbp,rax
    0x2087ca8: mov    rdi,r13
    0x2087cab: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2087cb0: mov    ebx,eax
    0x2087cb2: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2087cb7: mov    rdi,rax
    0x2087cba: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2087cbf: mov    rdi,rbp
    0x2087cc2: mov    esi,ebx
    0x2087cc4: mov    edx,eax
    0x2087cc6: call   1f53ae0 <GameCore::Player::Diplomacy::SetLastTurnOfferedDeal(GameCore::PlayerTypes, int)@plt>
    0x2087ccb: mov    rdi,r13
    0x2087cce: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x2087cd3: test   al,al
    0x2087cd5: je     2087ce9
    0x2087cd7: mov    rdi,r14
    0x2087cda: call   1e2c620 <GameCore::Player::Instance::GetDiplomaticAI()@plt>
    0x2087cdf: xor    esi,esi
    0x2087ce1: mov    rdi,rax
    0x2087ce4: call   1fb87e8 <GameCore::AI::Diplomatic::SetTradeWithHuman(bool)@plt>
    0x2087ce9: lea    rdi,[rsp+0x58]
    0x2087cee: call   1f1abf0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::~vector()@plt>
    0x2087cf3: add    rsp,0x78
    0x2087cf7: pop    rbx
    0x2087cf8: pop    r12
    0x2087cfa: pop    r13
    0x2087cfc: pop    r14
    0x2087cfe: pop    r15
    0x2087d00: pop    rbp
    0x2087d01: ret
    0x2087d02: jmp    2087d10
    0x2087d04: jmp    2087d10
    0x2087d06: jmp    2087d10
    0x2087d08: jmp    2087d10
    0x2087d0a: jmp    2087d10
    0x2087d0c: jmp    2087d10
    0x2087d0e: jmp    2087d10
    0x2087d10: mov    rbx,rax
    0x2087d13: lea    rdi,[rsp+0x58]
    0x2087d18: call   1f1abf0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::~vector()@plt>
    0x2087d1d: mov    rdi,rbx
    0x2087d20: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20879d0";
}
// XP2 pending 0x2092ee0
GameCore::FixedPoint GameCore::AI::ProposePeaceEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x2092ee0: push   rbx
    0x2092ee1: mov    rbx,rdi
    0x2092ee4: xor    esi,esi
    0x2092ee6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2092eeb: mov    rax,rbx
    0x2092eee: pop    rbx
    0x2092eef: ret
    */
    throw "TODO: reconstruct 0x2092ee0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::RequestAssistanceEvaluator
// XP2 pending 0x208b1d0
GameCore::FixedPoint GameCore::AI::RequestAssistanceEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x208b1d0: push   rbp
    0x208b1d1: push   r15
    0x208b1d3: push   r14
    0x208b1d5: push   r13
    0x208b1d7: push   r12
    0x208b1d9: push   rbx
    0x208b1da: sub    rsp,0x18
    0x208b1de: mov    r14,rcx
    0x208b1e1: mov    r13,rsi
    0x208b1e4: mov    r12,rdi
    0x208b1e7: mov    rax,QWORD PTR [rip+0x1a939ba]        # 3b1eba8 <GameCore::AI::INDEX_DIPLOACTION_REQUEST_ASSISTANCE-0xe1e04>
    0x208b1ee: mov    r8d,DWORD PTR [rax]
    0x208b1f1: mov    QWORD PTR [rsp],rdx
    0x208b1f5: call   1ec45b0 <GameCore::AI::DiploActions::GetActionCost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x208b1fa: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x208b1ff: mov    rdi,rax
    0x208b202: call   1f67580 <GameCore::Player::Manager::GetAliveMajorIDs() const@plt>
    0x208b207: mov    rbp,rax
    0x208b20a: mov    rdi,rbp
    0x208b20d: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x208b212: mov    rbx,rax
    0x208b215: mov    rdi,rbp
    0x208b218: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x208b21d: mov    r15,rax
    0x208b220: cmp    rbx,r15
    0x208b223: je     208b255
    0x208b225: xor    ebp,ebp
    0x208b227: nop    WORD PTR [rax+rax*1+0x0]
    0x208b230: mov    rdi,r13
    0x208b233: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x208b238: mov    esi,DWORD PTR [rbx]
    0x208b23a: mov    rdi,rax
    0x208b23d: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x208b242: movzx  eax,al
    0x208b245: add    ebp,eax
    0x208b247: add    rbx,0x4
    0x208b24b: cmp    r15,rbx
    0x208b24e: jne    208b230
    0x208b250: add    ebp,0x1
    0x208b253: jmp    208b25a
    0x208b255: mov    ebp,0x1
    0x208b25a: lea    rbx,[rsp+0x10]
    0x208b25f: mov    rdi,rbx
    0x208b262: mov    esi,ebp
    0x208b264: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208b269: mov    rdi,r12
    0x208b26c: mov    rsi,rbx
    0x208b26f: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x208b274: mov    rdi,r13
    0x208b277: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b27c: mov    rdi,r14
    0x208b27f: mov    esi,eax
    0x208b281: call   1f1b670 <GameCore::AI::Diplomatic::GetThreatRanking(GameCore::PlayerTypes) const@plt>
    0x208b286: mov    ebx,eax
    0x208b288: mov    rdi,QWORD PTR [rsp]
    0x208b28c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b291: mov    rdi,r14
    0x208b294: mov    esi,eax
    0x208b296: call   1f1b670 <GameCore::AI::Diplomatic::GetThreatRanking(GameCore::PlayerTypes) const@plt>
    0x208b29b: cmp    eax,ebx
    0x208b29d: cmovle ebx,eax
    0x208b2a0: lea    eax,[rbx+rbx*4]
    0x208b2a3: lea    esi,[rax+rax*1]
    0x208b2a6: add    esi,0xfffffff6
    0x208b2a9: lea    rbx,[rsp+0x8]
    0x208b2ae: mov    rdi,rbx
    0x208b2b1: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208b2b6: mov    rdi,r12
    0x208b2b9: mov    rsi,rbx
    0x208b2bc: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x208b2c1: mov    rax,r12
    0x208b2c4: add    rsp,0x18
    0x208b2c8: pop    rbx
    0x208b2c9: pop    r12
    0x208b2cb: pop    r13
    0x208b2cd: pop    r14
    0x208b2cf: pop    r15
    0x208b2d1: pop    rbp
    0x208b2d2: ret
    */
    throw "TODO: reconstruct 0x208b1d0";
}
// XP2 pending 0x208b2e0
GameCore::FixedPoint GameCore::AI::RequestAssistanceEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x208b2e0: push   rbp
    0x208b2e1: push   r15
    0x208b2e3: push   r14
    0x208b2e5: push   r13
    0x208b2e7: push   r12
    0x208b2e9: push   rbx
    0x208b2ea: sub    rsp,0x18
    0x208b2ee: mov    r14,rcx
    0x208b2f1: mov    r15,rdx
    0x208b2f4: mov    rbx,rsi
    0x208b2f7: mov    r12,rdi
    0x208b2fa: mov    rax,QWORD PTR [rip+0x1a938a7]        # 3b1eba8 <GameCore::AI::INDEX_DIPLOACTION_REQUEST_ASSISTANCE-0xe1e04>
    0x208b301: mov    r8d,DWORD PTR [rax]
    0x208b304: call   1f69890 <GameCore::AI::DiploActions::GetActionWorth(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x208b309: mov    rdi,rbx
    0x208b30c: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x208b311: mov    rdi,rax
    0x208b314: call   1e4d620 <GameCore::Player::Diplomacy::NumMajorCivWars() const@plt>
    0x208b319: mov    rdi,rsp
    0x208b31c: mov    esi,eax
    0x208b31e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208b323: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x208b328: mov    rdi,rax
    0x208b32b: call   1fb9790 <GameCore::Player::Manager::GetAliveMajorsCount() const@plt>
    0x208b330: test   eax,eax
    0x208b332: mov    esi,0x1
    0x208b337: cmovg  esi,eax
    0x208b33a: lea    rbp,[rsp+0x10]
    0x208b33f: mov    rdi,rbp
    0x208b342: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208b347: lea    r13,[rsp+0x8]
    0x208b34c: mov    rdi,r13
    0x208b34f: mov    rsi,rsp
    0x208b352: mov    rdx,rbp
    0x208b355: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x208b35a: mov    rdi,r12
    0x208b35d: mov    rsi,r13
    0x208b360: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x208b365: mov    rdi,rbx
    0x208b368: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b36d: mov    rdi,r14
    0x208b370: mov    esi,eax
    0x208b372: call   1f1b670 <GameCore::AI::Diplomatic::GetThreatRanking(GameCore::PlayerTypes) const@plt>
    0x208b377: mov    ebx,eax
    0x208b379: mov    rdi,r15
    0x208b37c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b381: mov    rdi,r14
    0x208b384: mov    esi,eax
    0x208b386: call   1f1b670 <GameCore::AI::Diplomatic::GetThreatRanking(GameCore::PlayerTypes) const@plt>
    0x208b38b: cmp    eax,ebx
    0x208b38d: cmovle ebx,eax
    0x208b390: lea    eax,[rbx+rbx*4]
    0x208b393: lea    esi,[rax+rax*1]
    0x208b396: add    esi,0xfffffff6
    0x208b399: lea    rbx,[rsp+0x8]
    0x208b39e: mov    rdi,rbx
    0x208b3a1: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208b3a6: mov    rdi,r12
    0x208b3a9: mov    rsi,rbx
    0x208b3ac: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x208b3b1: mov    rax,r12
    0x208b3b4: add    rsp,0x18
    0x208b3b8: pop    rbx
    0x208b3b9: pop    r12
    0x208b3bb: pop    r13
    0x208b3bd: pop    r14
    0x208b3bf: pop    r15
    0x208b3c1: pop    rbp
    0x208b3c2: ret
    */
    throw "TODO: reconstruct 0x208b2e0";
}
// XP2 pending 0x208b3d0
bool GameCore::AI::RequestAssistanceEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    /* XP2 assembly
    0x208b3d0: push   rbp
    0x208b3d1: push   r14
    0x208b3d3: push   rbx
    0x208b3d4: mov    rbx,rsi
    0x208b3d7: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x208b3dc: mov    r14,rax
    0x208b3df: mov    rax,QWORD PTR [rip+0x1a937c2]        # 3b1eba8 <GameCore::AI::INDEX_DIPLOACTION_REQUEST_ASSISTANCE-0xe1e04>
    0x208b3e6: mov    ebp,DWORD PTR [rax]
    0x208b3e8: mov    rdi,rbx
    0x208b3eb: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b3f0: mov    ecx,0x0
    0x208b3f5: mov    r8d,0x0
    0x208b3fb: mov    r9d,0x0
    0x208b401: mov    rdi,r14
    0x208b404: mov    esi,ebp
    0x208b406: mov    edx,eax
    0x208b408: push   0x1
    0x208b40a: push   0x0
    0x208b40c: call   1f32520 <GameCore::Player::Diplomacy::IsDiplomaticActionValid(GameCore::AI::DiplomaticActions, GameCore::PlayerTypes, bool, bool, bool, Data::TypedVariantMap*, bool) const@plt>
    0x208b411: add    rsp,0x10
    0x208b415: pop    rbx
    0x208b416: pop    r14
    0x208b418: pop    rbp
    0x208b419: ret
    */
    throw "TODO: reconstruct 0x208b3d0";
}
// XP2 pending 0x2092320
void GameCore::AI::RequestAssistanceEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    /* XP2 assembly
    0x2092320: ret
    */
    throw "TODO: reconstruct 0x2092320";
}
// XP2 pending 0x208b420
void GameCore::AI::RequestAssistanceEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x208b420: ret
    */
    throw "TODO: reconstruct 0x208b420";
}
// XP2 pending 0x2092330
GameCore::FixedPoint GameCore::AI::RequestAssistanceEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x2092330: push   rbx
    0x2092331: mov    rbx,rdi
    0x2092334: xor    esi,esi
    0x2092336: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x209233b: mov    rax,rbx
    0x209233e: pop    rbx
    0x209233f: ret
    */
    throw "TODO: reconstruct 0x2092330";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::ResearchAgreementEvaluator
// XP2 pending 0x208a590
GameCore::FixedPoint GameCore::AI::ResearchAgreementEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x208a590: push   r15
    0x208a592: push   r14
    0x208a594: push   r13
    0x208a596: push   r12
    0x208a598: push   rbx
    0x208a599: sub    rsp,0x20
    0x208a59d: mov    r14,rcx
    0x208a5a0: mov    r15,rdx
    0x208a5a3: mov    rbx,rdi
    0x208a5a6: mov    r13,QWORD PTR [rip+0x1a88fbb]        # 3b13568 <GameCore::AI::INDEX_DIPLOACTION_RESEARCH_AGREEMENT-0xed448>
    0x208a5ad: mov    r8d,DWORD PTR [r13+0x0]
    0x208a5b1: call   1ec45b0 <GameCore::AI::DiploActions::GetActionCost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x208a5b6: mov    r8d,DWORD PTR [r13+0x0]
    0x208a5ba: mov    DWORD PTR [rsp],0x0
    0x208a5c1: lea    r12,[rsp+0x18]
    0x208a5c6: mov    r9d,0x2
    0x208a5cc: mov    rdi,r12
    0x208a5cf: mov    rdx,r15
    0x208a5d2: mov    rcx,r14
    0x208a5d5: call   1f46f80 <GameCore::AI::DiploActions::GetThreatValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x208a5da: mov    rdi,rbx
    0x208a5dd: mov    rsi,r12
    0x208a5e0: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x208a5e5: mov    r8d,DWORD PTR [r13+0x0]
    0x208a5e9: mov    DWORD PTR [rsp],0x1
    0x208a5f0: lea    r12,[rsp+0x10]
    0x208a5f5: mov    r9d,0x1
    0x208a5fb: mov    rdi,r12
    0x208a5fe: mov    rdx,r15
    0x208a601: mov    rcx,r14
    0x208a604: call   1f866a0 <GameCore::AI::DiploActions::GetTrustValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x208a609: mov    rdi,rbx
    0x208a60c: mov    rsi,r12
    0x208a60f: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x208a614: mov    rax,rbx
    0x208a617: add    rsp,0x20
    0x208a61b: pop    rbx
    0x208a61c: pop    r12
    0x208a61e: pop    r13
    0x208a620: pop    r14
    0x208a622: pop    r15
    0x208a624: ret
    */
    throw "TODO: reconstruct 0x208a590";
}
// XP2 pending 0x208a630
GameCore::FixedPoint GameCore::AI::ResearchAgreementEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x208a630: push   r15
    0x208a632: push   r14
    0x208a634: push   r13
    0x208a636: push   r12
    0x208a638: push   rbx
    0x208a639: sub    rsp,0x20
    0x208a63d: mov    r14,rcx
    0x208a640: mov    r15,rdx
    0x208a643: mov    rbx,rdi
    0x208a646: mov    r13,QWORD PTR [rip+0x1a88f1b]        # 3b13568 <GameCore::AI::INDEX_DIPLOACTION_RESEARCH_AGREEMENT-0xed448>
    0x208a64d: mov    r8d,DWORD PTR [r13+0x0]
    0x208a651: call   1f69890 <GameCore::AI::DiploActions::GetActionWorth(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x208a656: mov    r8d,DWORD PTR [r13+0x0]
    0x208a65a: mov    DWORD PTR [rsp],0x0
    0x208a661: lea    r12,[rsp+0x18]
    0x208a666: mov    r9d,0x2
    0x208a66c: mov    rdi,r12
    0x208a66f: mov    rdx,r15
    0x208a672: mov    rcx,r14
    0x208a675: call   1f46f80 <GameCore::AI::DiploActions::GetThreatValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x208a67a: mov    rdi,rbx
    0x208a67d: mov    rsi,r12
    0x208a680: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x208a685: mov    r8d,DWORD PTR [r13+0x0]
    0x208a689: mov    DWORD PTR [rsp],0x1
    0x208a690: lea    r12,[rsp+0x10]
    0x208a695: mov    r9d,0x1
    0x208a69b: mov    rdi,r12
    0x208a69e: mov    rdx,r15
    0x208a6a1: mov    rcx,r14
    0x208a6a4: call   1f866a0 <GameCore::AI::DiploActions::GetTrustValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x208a6a9: mov    rdi,rbx
    0x208a6ac: mov    rsi,r12
    0x208a6af: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x208a6b4: mov    rax,rbx
    0x208a6b7: add    rsp,0x20
    0x208a6bb: pop    rbx
    0x208a6bc: pop    r12
    0x208a6be: pop    r13
    0x208a6c0: pop    r14
    0x208a6c2: pop    r15
    0x208a6c4: ret
    */
    throw "TODO: reconstruct 0x208a630";
}
// XP2 pending 0x208a6d0
bool GameCore::AI::ResearchAgreementEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    /* XP2 assembly
    0x208a6d0: xor    eax,eax
    0x208a6d2: ret
    */
    throw "TODO: reconstruct 0x208a6d0";
}
// XP2 pending 0x2092310
void GameCore::AI::ResearchAgreementEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    /* XP2 assembly
    0x2092310: ret
    */
    throw "TODO: reconstruct 0x2092310";
}
// XP2 pending 0x208a6e0
void GameCore::AI::ResearchAgreementEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x208a6e0: ret
    */
    throw "TODO: reconstruct 0x208a6e0";
}
// XP2 pending 0x208a6f0
GameCore::FixedPoint GameCore::AI::ResearchAgreementEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x208a6f0: push   rbp
    0x208a6f1: push   r15
    0x208a6f3: push   r14
    0x208a6f5: push   r13
    0x208a6f7: push   r12
    0x208a6f9: push   rbx
    0x208a6fa: sub    rsp,0x18
    0x208a6fe: mov    r13d,r9d
    0x208a701: mov    r15,rcx
    0x208a704: mov    r12,rdx
    0x208a707: mov    rbx,rsi
    0x208a70a: mov    r14,rdi
    0x208a70d: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x208a712: mov    esi,DWORD PTR [r15]
    0x208a715: mov    rdi,rax
    0x208a718: call   1f4e920 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::Find(unsigned int) const@plt>
    0x208a71d: test   rax,rax
    0x208a720: je     208a73e
    0x208a722: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x208a727: mov    esi,DWORD PTR [r15]
    0x208a72a: mov    rdi,rax
    0x208a72d: call   1f4e920 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::Find(unsigned int) const@plt>
    0x208a732: mov    rdi,rax
    0x208a735: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x208a73a: mov    ebp,eax
    0x208a73c: jmp    208a743
    0x208a73e: mov    ebp,0xffffffff
    0x208a743: mov    rdi,rbx
    0x208a746: cmp    r13d,0x1
    0x208a74a: jne    208a7a7
    0x208a74c: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x208a751: mov    rdi,r14
    0x208a754: mov    rsi,rbx
    0x208a757: mov    rdx,r12
    0x208a75a: mov    rcx,rax
    0x208a75d: call   1fb94a8 <GameCore::AI::ResearchAgreementEvaluator::Cost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)@plt>
    0x208a762: cmp    ebp,0xffffffff
    0x208a765: je     208a802
    0x208a76b: mov    rdi,rbx
    0x208a76e: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x208a773: mov    rdi,rax
    0x208a776: mov    esi,ebp
    0x208a778: call   1fb8ef0 <GameCore::Player::Techs::CanResearch(GameCore::TechTypes) const@plt>
    0x208a77d: test   al,al
    0x208a77f: jne    208a894
    0x208a785: lea    rbx,[rsp+0x8]
    0x208a78a: mov    esi,0x32
    0x208a78f: mov    rdi,rbx
    0x208a792: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208a797: mov    rdi,r14
    0x208a79a: mov    rsi,rbx
    0x208a79d: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x208a7a2: jmp    208a894
    0x208a7a7: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x208a7ac: lea    rdi,[rsp+0x8]
    0x208a7b1: mov    rsi,rbx
    0x208a7b4: mov    rdx,r12
    0x208a7b7: mov    rcx,rax
    0x208a7ba: call   1fb9058 <GameCore::AI::ResearchAgreementEvaluator::Desirability(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)@plt>
    0x208a7bf: cmp    ebp,0xffffffff
    0x208a7c2: je     208a823
    0x208a7c4: mov    rdi,rbx
    0x208a7c7: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x208a7cc: mov    rdi,rax
    0x208a7cf: mov    esi,ebp
    0x208a7d1: call   1fb8ef0 <GameCore::Player::Techs::CanResearch(GameCore::TechTypes) const@plt>
    0x208a7d6: test   al,al
    0x208a7d8: jne    208a887
    0x208a7de: lea    rbx,[rsp+0x10]
    0x208a7e3: mov    esi,0x32
    0x208a7e8: mov    rdi,rbx
    0x208a7eb: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208a7f0: lea    rdi,[rsp+0x8]
    0x208a7f5: mov    rsi,rbx
    0x208a7f8: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x208a7fd: jmp    208a887
    0x208a802: mov    rsi,QWORD PTR [rip+0x1a81b7f]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x208a809: lea    rbx,[rsp+0x8]
    0x208a80e: mov    rdi,rbx
    0x208a811: call   1e27920 <FixedPointT<8u>::operator-() const@plt>
    0x208a816: mov    rdi,r14
    0x208a819: mov    rsi,rbx
    0x208a81c: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x208a821: jmp    208a894
    0x208a823: mov    rdi,rbx
    0x208a826: call   1efb6e0 <GameCore::Player::Instance::GetResearchAI() const@plt>
    0x208a82b: mov    rbp,rax
    0x208a82e: mov    rdi,r12
    0x208a831: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208a836: mov    rdi,rbp
    0x208a839: mov    esi,eax
    0x208a83b: call   1e09370 <GameCore::AI::Research::GetBestResearchAgreementTech(GameCore::PlayerTypes) const@plt>
    0x208a840: mov    ebp,eax
    0x208a842: cmp    ebp,0xffffffff
    0x208a845: je     208a887
    0x208a847: mov    DWORD PTR [r15],ebp
    0x208a84a: mov    rdi,rbx
    0x208a84d: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x208a852: mov    rdi,rax
    0x208a855: mov    esi,ebp
    0x208a857: call   1fb8ef0 <GameCore::Player::Techs::CanResearch(GameCore::TechTypes) const@plt>
    0x208a85c: xor    ecx,ecx
    0x208a85e: test   al,al
    0x208a860: mov    esi,0x32
    0x208a865: cmove  esi,ecx
    0x208a868: lea    rbx,[rsp+0x10]
    0x208a86d: mov    rdi,rbx
    0x208a870: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208a875: lea    rsi,[rsp+0x8]
    0x208a87a: mov    rdi,r14
    0x208a87d: mov    rdx,rbx
    0x208a880: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x208a885: jmp    208a894
    0x208a887: lea    rsi,[rsp+0x8]
    0x208a88c: mov    rdi,r14
    0x208a88f: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x208a894: mov    rax,r14
    0x208a897: add    rsp,0x18
    0x208a89b: pop    rbx
    0x208a89c: pop    r12
    0x208a89e: pop    r13
    0x208a8a0: pop    r14
    0x208a8a2: pop    r15
    0x208a8a4: pop    rbp
    0x208a8a5: ret
    */
    throw "TODO: reconstruct 0x208a6f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::SurpriseWarEvaluator
// XP2 pending 0x20925f0
GameCore::FixedPoint GameCore::AI::SurpriseWarEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *, GameCore::WarTypes warType) {
    /* XP2 assembly
    0x20925f0: push   rbx
    0x20925f1: mov    rbx,rdi
    0x20925f4: xor    esi,esi
    0x20925f6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20925fb: mov    rax,rbx
    0x20925fe: pop    rbx
    0x20925ff: ret
    */
    throw "TODO: reconstruct 0x20925f0";
}
// XP2 pending 0x208b840
GameCore::FixedPoint GameCore::AI::SurpriseWarEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo, GameCore::WarTypes warType) {
    /* XP2 assembly
    0x208b840: push   rbp
    0x208b841: push   r15
    0x208b843: push   r14
    0x208b845: push   r13
    0x208b847: push   r12
    0x208b849: push   rbx
    0x208b84a: sub    rsp,0x28
    0x208b84e: mov    r15,rcx
    0x208b851: mov    rbx,rdx
    0x208b854: mov    r12,rsi
    0x208b857: mov    r14,rdi
    0x208b85a: mov    rdi,rbx
    0x208b85d: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x208b862: test   al,al
    0x208b864: je     208b88d
    0x208b866: mov    rdi,r12
    0x208b869: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x208b86e: mov    rdi,rax
    0x208b871: call   1e4d620 <GameCore::Player::Diplomacy::NumMajorCivWars() const@plt>
    0x208b876: cmp    eax,0x2
    0x208b879: jl     208b88d
    0x208b87b: mov    esi,0xffffffff
    0x208b880: mov    rdi,r14
    0x208b883: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208b888: jmp    208b9a2
    0x208b88d: mov    r13,QWORD PTR [rip+0x1a80a4c]        # 3b0c2e0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR-0xf46ec>
    0x208b894: mov    esi,DWORD PTR [r13+0x0]
    0x208b898: mov    rdi,r15
    0x208b89b: call   1f26950 <GameCore::AI::Diplomatic::GetActionDesirability(GameCore::AI::DiplomaticActions) const@plt>
    0x208b8a0: mov    ebp,eax
    0x208b8a2: test   ebp,ebp
    0x208b8a4: je     208b972
    0x208b8aa: cmp    ebp,0xffffffff
    0x208b8ad: je     208b993
    0x208b8b3: mov    rdi,r12
    0x208b8b6: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x208b8bb: lea    r13,[rsp+0x20]
    0x208b8c0: mov    rdi,r13
    0x208b8c3: mov    rsi,rax
    0x208b8c6: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x208b8cb: mov    rdi,rbx
    0x208b8ce: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b8d3: xor    ecx,ecx
    0x208b8d5: cmp    ebp,0x1
    0x208b8d8: sete   cl
    0x208b8db: mov    DWORD PTR [rsp],ecx
    0x208b8de: lea    rbp,[rsp+0x10]
    0x208b8e3: mov    esi,0x4396d725
    0x208b8e8: mov    ecx,0x5
    0x208b8ed: mov    rdi,rbp
    0x208b8f0: mov    rdx,r13
    0x208b8f3: mov    r8,r12
    0x208b8f6: mov    r9d,eax
    0x208b8f9: call   1ef0190 <GameCore::AI::ValueManager::Value(GameCore::WarTypes, FixedPointT<8u>, int, GameCore::Player::Instance const&, GameCore::PlayerTypes, bool)@plt>
    0x208b8fe: mov    rdi,rbx
    0x208b901: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b906: mov    rdi,r15
    0x208b909: mov    esi,eax
    0x208b90b: call   1f1b670 <GameCore::AI::Diplomatic::GetThreatRanking(GameCore::PlayerTypes) const@plt>
    0x208b910: cmp    eax,0x1
    0x208b913: je     208b93d
    0x208b915: cvtsi2ss xmm0,eax
    0x208b919: movss  DWORD PTR [rsp+0x14],xmm0
    0x208b91f: mov    rdi,r15
    0x208b922: call   1f11850 <GameCore::AI::Diplomatic::GetNumMajorsMet() const@plt>
    0x208b927: xorps  xmm0,xmm0
    0x208b92a: cvtsi2ss xmm0,eax
    0x208b92e: mulss  xmm0,DWORD PTR [rip+0xd6f32e]        # 2dfac64 <_fini+0xc90>
    0x208b936: ucomiss xmm0,DWORD PTR [rsp+0x14]
    0x208b93b: jb     208b96b
    0x208b93d: lea    rbx,[rsp+0x18]
    0x208b942: mov    esi,0x5
    0x208b947: mov    rdi,rbx
    0x208b94a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208b94f: mov    rdi,rbp
    0x208b952: mov    rsi,rbx
    0x208b955: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x208b95a: test   al,al
    0x208b95c: cmove  rbx,rbp
    0x208b960: mov    rdi,rbp
    0x208b963: mov    rsi,rbx
    0x208b966: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x208b96b: lea    rsi,[rsp+0x10]
    0x208b970: jmp    208b99a
    0x208b972: mov    rdi,rbx
    0x208b975: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b97a: mov    edx,DWORD PTR [r13+0x0]
    0x208b97e: mov    rdi,r15
    0x208b981: mov    esi,eax
    0x208b983: call   1e6c880 <GameCore::AI::Diplomatic::GetPartnerActionPreference(GameCore::PlayerTypes, GameCore::AI::DiplomaticActions) const@plt>
    0x208b988: mov    ebp,eax
    0x208b98a: cmp    ebp,0xffffffff
    0x208b98d: jne    208b8b3
    0x208b993: mov    rsi,QWORD PTR [rip+0x1a809ee]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x208b99a: mov    rdi,r14
    0x208b99d: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x208b9a2: mov    rax,r14
    0x208b9a5: add    rsp,0x28
    0x208b9a9: pop    rbx
    0x208b9aa: pop    r12
    0x208b9ac: pop    r13
    0x208b9ae: pop    r14
    0x208b9b0: pop    r15
    0x208b9b2: pop    rbp
    0x208b9b3: ret
    */
    throw "TODO: reconstruct 0x208b840";
}
// XP2 pending 0x208b9c0
bool GameCore::AI::SurpriseWarEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool isPrepped, GameCore::WarTypes warType) {
    /* XP2 assembly
    0x208b9c0: push   rbp
    0x208b9c1: push   r15
    0x208b9c3: push   r14
    0x208b9c5: push   rbx
    0x208b9c6: push   rax
    0x208b9c7: mov    r15d,edx
    0x208b9ca: mov    r14,rsi
    0x208b9cd: mov    rbx,rdi
    0x208b9d0: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x208b9d5: mov    rbp,rax
    0x208b9d8: mov    rdi,r14
    0x208b9db: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b9e0: mov    QWORD PTR [rsp],0x0
    0x208b9e8: mov    edx,0x4396d725
    0x208b9ed: xor    ecx,ecx
    0x208b9ef: xor    r8d,r8d
    0x208b9f2: mov    r9d,0xffffffff
    0x208b9f8: mov    rdi,rbp
    0x208b9fb: mov    esi,eax
    0x208b9fd: call   1eabcc0 <GameCore::Player::Diplomacy::CanDeclareWarOn(GameCore::PlayerTypes, GameCore::WarTypes, bool, bool, int, Data::TypedVariantMap*) const@plt>
    0x208ba02: test   al,al
    0x208ba04: je     208ba3f
    0x208ba06: mov    bpl,0x1
    0x208ba09: test   r15b,r15b
    0x208ba0c: je     208ba41
    0x208ba0e: mov    rdi,rbx
    0x208ba11: call   1e9f9c0 <GameCore::Player::Instance::GetMilitaryAI() const@plt>
    0x208ba16: mov    rbx,rax
    0x208ba19: mov    rdi,r14
    0x208ba1c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208ba21: mov    edx,0x1
    0x208ba26: mov    ecx,0x2
    0x208ba2b: mov    r8d,0x5
    0x208ba31: mov    rdi,rbx
    0x208ba34: mov    esi,eax
    0x208ba36: call   1fb8d90 <GameCore::AI::Military::HasOperationAgainst(GameCore::PlayerTypes, bool, int, GameCore::AI::Operation::OPERATION_POINTS) const@plt>
    0x208ba3b: test   al,al
    0x208ba3d: jne    208ba41
    0x208ba3f: xor    ebp,ebp
    0x208ba41: mov    eax,ebp
    0x208ba43: add    rsp,0x8
    0x208ba47: pop    rbx
    0x208ba48: pop    r14
    0x208ba4a: pop    r15
    0x208ba4c: pop    rbp
    0x208ba4d: ret
    */
    throw "TODO: reconstruct 0x208b9c0";
}
// XP2 pending 0x208ba50
void GameCore::AI::SurpriseWarEvaluator::PrepareAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x208ba50: push   rbp
    0x208ba51: push   r15
    0x208ba53: push   r14
    0x208ba55: push   r13
    0x208ba57: push   r12
    0x208ba59: push   rbx
    0x208ba5a: push   rax
    0x208ba5b: mov    QWORD PTR [rsp],rsi
    0x208ba5f: mov    r12,rdi
    0x208ba62: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x208ba67: mov    rdi,rax
    0x208ba6a: call   1fb9790 <GameCore::Player::Manager::GetAliveMajorsCount() const@plt>
    0x208ba6f: mov    r15d,eax
    0x208ba72: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x208ba77: mov    rdi,rax
    0x208ba7a: call   1f67580 <GameCore::Player::Manager::GetAliveMajorIDs() const@plt>
    0x208ba7f: mov    rbx,rax
    0x208ba82: mov    rdi,rbx
    0x208ba85: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x208ba8a: mov    rbp,rax
    0x208ba8d: mov    rdi,rbx
    0x208ba90: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x208ba95: mov    r13,rax
    0x208ba98: xor    r14d,r14d
    0x208ba9b: cmp    rbp,r13
    0x208ba9e: je     208bae8
    0x208baa0: mov    ebx,DWORD PTR [rbp+0x0]
    0x208baa3: mov    rdi,r12
    0x208baa6: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208baab: cmp    ebx,eax
    0x208baad: je     208badf
    0x208baaf: mov    rdi,r12
    0x208bab2: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x208bab7: mov    rdi,rax
    0x208baba: mov    esi,ebx
    0x208babc: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x208bac1: test   al,al
    0x208bac3: jne    208badb
    0x208bac5: mov    rdi,r12
    0x208bac8: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x208bacd: mov    rdi,rax
    0x208bad0: mov    esi,ebx
    0x208bad2: call   1e6c090 <GameCore::AI::Military::IsPreparingForWarWith(GameCore::PlayerTypes) const@plt>
    0x208bad7: test   al,al
    0x208bad9: je     208badf
    0x208badb: add    r14d,0x1
    0x208badf: add    rbp,0x4
    0x208bae3: cmp    r13,rbp
    0x208bae6: jne    208baa0
    0x208bae8: sar    r15d,1
    0x208baeb: cmp    r14d,r15d
    0x208baee: jg     208bb34
    0x208baf0: mov    rdi,r12
    0x208baf3: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x208baf8: mov    rbx,rax
    0x208bafb: mov    rdi,QWORD PTR [rsp]
    0x208baff: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208bb04: mov    rdi,rbx
    0x208bb07: mov    esi,eax
    0x208bb09: call   1fb96e8 <GameCore::Player::Diplomacy::HasDeclaredFriendship(GameCore::PlayerTypes) const@plt>
    0x208bb0e: test   al,al
    0x208bb10: jne    208bb34
    0x208bb12: mov    rdi,r12
    0x208bb15: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x208bb1a: mov    rbx,rax
    0x208bb1d: mov    rdi,QWORD PTR [rsp]
    0x208bb21: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208bb26: mov    rdi,rbx
    0x208bb29: mov    esi,eax
    0x208bb2b: call   1fb9230 <GameCore::Player::Diplomacy::HasAllied(GameCore::PlayerTypes) const@plt>
    0x208bb30: test   al,al
    0x208bb32: je     208bb43
    0x208bb34: add    rsp,0x8
    0x208bb38: pop    rbx
    0x208bb39: pop    r12
    0x208bb3b: pop    r13
    0x208bb3d: pop    r14
    0x208bb3f: pop    r15
    0x208bb41: pop    rbp
    0x208bb42: ret
    0x208bb43: mov    rdi,r12
    0x208bb46: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x208bb4b: mov    rbx,rax
    0x208bb4e: mov    rdi,QWORD PTR [rsp]
    0x208bb52: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208bb57: mov    edx,0x1
    0x208bb5c: mov    rdi,rbx
    0x208bb5f: mov    esi,eax
    0x208bb61: add    rsp,0x8
    0x208bb65: pop    rbx
    0x208bb66: pop    r12
    0x208bb68: pop    r13
    0x208bb6a: pop    r14
    0x208bb6c: pop    r15
    0x208bb6e: pop    rbp
    0x208bb6f: jmp    1fb9560 <GameCore::AI::Military::PrepareForWarWith(GameCore::PlayerTypes, bool)@plt>
    */
    throw "TODO: reconstruct 0x208ba50";
}
// XP2 pending 0x208bb80
void GameCore::AI::SurpriseWarEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent, GameCore::WarTypes warType) {
    /* XP2 assembly
    0x208bb80: push   rbp
    0x208bb81: push   rbx
    0x208bb82: push   rax
    0x208bb83: mov    rbx,rsi
    0x208bb86: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208bb8b: mov    ebp,eax
    0x208bb8d: mov    rdi,rbx
    0x208bb90: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208bb95: mov    edx,0x4396d725
    0x208bb9a: xor    ecx,ecx
    0x208bb9c: mov    edi,ebp
    0x208bb9e: mov    esi,eax
    0x208bba0: call   1e5d950 <GameCore::Diplomacy::Action::SetWarState::Create(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::WarTypes, bool)@plt>
    0x208bba5: mov    rdi,rax
    0x208bba8: add    rsp,0x8
    0x208bbac: pop    rbx
    0x208bbad: pop    rbp
    0x208bbae: jmp    1f3a160 <GameCore::Diplomacy::Manager::SendAction(GameCore::Diplomacy::Action::Instance*)@plt>
    */
    throw "TODO: reconstruct 0x208bb80";
}
// XP2 pending 0x20924b0
GameCore::FixedPoint GameCore::AI::SurpriseWarEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x20924b0: push   rbx
    0x20924b1: mov    rbx,rdi
    0x20924b4: xor    esi,esi
    0x20924b6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20924bb: mov    rax,rbx
    0x20924be: pop    rbx
    0x20924bf: ret
    */
    throw "TODO: reconstruct 0x20924b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::ThirdPartyWarEvaluator
// XP2 pending 0x20892a0
GameCore::FixedPoint GameCore::AI::ThirdPartyWarEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic *) {
    /* XP2 assembly
    0x20892a0: push   rbx
    0x20892a1: mov    rbx,rdi
    0x20892a4: xor    esi,esi
    0x20892a6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20892ab: mov    rax,rbx
    0x20892ae: pop    rbx
    0x20892af: ret
    */
    throw "TODO: reconstruct 0x20892a0";
}
// XP2 pending 0x20892b0
GameCore::FixedPoint GameCore::AI::ThirdPartyWarEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x20892b0: push   rbp
    0x20892b1: push   r15
    0x20892b3: push   r14
    0x20892b5: push   r13
    0x20892b7: push   r12
    0x20892b9: push   rbx
    0x20892ba: sub    rsp,0x18
    0x20892be: mov    r14,rcx
    0x20892c1: mov    r15,rdx
    0x20892c4: mov    rbx,rsi
    0x20892c7: mov    r13,rdi
    0x20892ca: mov    rdi,rbx
    0x20892cd: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20892d2: mov    rdi,rax
    0x20892d5: call   1e4d620 <GameCore::Player::Diplomacy::NumMajorCivWars() const@plt>
    0x20892da: test   eax,eax
    0x20892dc: je     20892ff
    0x20892de: mov    rdi,rbx
    0x20892e1: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20892e6: mov    r12,rax
    0x20892e9: mov    rdi,r15
    0x20892ec: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20892f1: mov    rdi,r12
    0x20892f4: mov    esi,eax
    0x20892f6: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x20892fb: test   al,al
    0x20892fd: je     208930e
    0x20892ff: mov    rsi,QWORD PTR [rip+0x1a83082]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x2089306: mov    rdi,r13
    0x2089309: jmp    20893be
    0x208930e: mov    rbp,QWORD PTR [rip+0x1a81773]        # 3b0aa88 <GameCore::AI::INDEX_DIPLOACTION_THIRD_PARTY_WAR-0xf5f10>
    0x2089315: mov    r8d,DWORD PTR [rbp+0x0]
    0x2089319: lea    r12,[rsp+0x10]
    0x208931e: mov    rdi,r12
    0x2089321: mov    rsi,rbx
    0x2089324: mov    rdx,r15
    0x2089327: mov    rcx,r14
    0x208932a: call   1f69890 <GameCore::AI::DiploActions::GetActionWorth(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x208932f: mov    rdi,rbx
    0x2089332: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2089337: mov    rdi,rax
    0x208933a: call   1e4d620 <GameCore::Player::Diplomacy::NumMajorCivWars() const@plt>
    0x208933f: imul   esi,eax,0x32
    0x2089342: lea    rbx,[rsp+0x8]
    0x2089347: mov    rdi,rbx
    0x208934a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208934f: mov    rdi,r12
    0x2089352: mov    rsi,rbx
    0x2089355: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x208935a: mov    r8d,DWORD PTR [rbp+0x0]
    0x208935e: mov    DWORD PTR [rsp],0x1
    0x2089365: lea    rbx,[rsp+0x8]
    0x208936a: mov    r9d,0x2
    0x2089370: mov    rdi,rbx
    0x2089373: mov    rdx,r15
    0x2089376: mov    rcx,r14
    0x2089379: call   1f46f80 <GameCore::AI::DiploActions::GetThreatValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x208937e: mov    rdi,r12
    0x2089381: mov    rsi,rbx
    0x2089384: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2089389: mov    r8d,DWORD PTR [rbp+0x0]
    0x208938d: mov    DWORD PTR [rsp],0x1
    0x2089394: lea    rbx,[rsp+0x8]
    0x2089399: mov    r9d,0x1
    0x208939f: mov    rdi,rbx
    0x20893a2: mov    rdx,r15
    0x20893a5: mov    rcx,r14
    0x20893a8: call   1f866a0 <GameCore::AI::DiploActions::GetTrustValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x20893ad: mov    rdi,r12
    0x20893b0: mov    rsi,rbx
    0x20893b3: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20893b8: mov    rdi,r13
    0x20893bb: mov    rsi,r12
    0x20893be: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20893c3: mov    rax,r13
    0x20893c6: add    rsp,0x18
    0x20893ca: pop    rbx
    0x20893cb: pop    r12
    0x20893cd: pop    r13
    0x20893cf: pop    r14
    0x20893d1: pop    r15
    0x20893d3: pop    rbp
    0x20893d4: ret
    */
    throw "TODO: reconstruct 0x20892b0";
}
// XP2 pending 0x20893e0
bool GameCore::AI::ThirdPartyWarEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    /* XP2 assembly
    0x20893e0: xor    eax,eax
    0x20893e2: ret
    */
    throw "TODO: reconstruct 0x20893e0";
}
// XP2 pending 0x2092300
void GameCore::AI::ThirdPartyWarEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    /* XP2 assembly
    0x2092300: ret
    */
    throw "TODO: reconstruct 0x2092300";
}
// XP2 pending 0x20893f0
void GameCore::AI::ThirdPartyWarEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x20893f0: ret
    */
    throw "TODO: reconstruct 0x20893f0";
}
// XP2 pending 0x2089400
GameCore::FixedPoint GameCore::AI::ThirdPartyWarEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x2089400: push   rbp
    0x2089401: push   r15
    0x2089403: push   r14
    0x2089405: push   r13
    0x2089407: push   r12
    0x2089409: push   rbx
    0x208940a: sub    rsp,0x78
    0x208940e: mov    r12d,r9d
    0x2089411: mov    r13,rsi
    0x2089414: mov    r15,rdi
    0x2089417: mov    ebp,DWORD PTR [rcx]
    0x2089419: cmp    ebp,0xffffffff
    0x208941c: je     20895bb
    0x2089422: mov    eax,DWORD PTR [r8]
    0x2089425: cmp    eax,0xffffffff
    0x2089428: je     20895bb
    0x208942e: mov    DWORD PTR [rsp+0x1c],eax
    0x2089432: mov    rdi,r13
    0x2089435: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x208943a: mov    rdi,rax
    0x208943d: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x2089442: mov    rdi,rax
    0x2089445: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x208944a: mov    r14,rax
    0x208944d: mov    rdi,r14
    0x2089450: call   1f70f00 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2089455: mov    rbx,rax
    0x2089458: mov    rdi,r14
    0x208945b: call   1e71510 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2089460: mov    r14,rax
    0x2089463: cmp    rbx,r14
    0x2089466: je     20894af
    0x2089468: mov    QWORD PTR [rsp+0x30],r15
    0x208946d: add    r14,0xffffffffffffff20
    0x2089474: xor    r15d,r15d
    0x2089477: nop    WORD PTR [rax+rax*1+0x0]
    0x2089480: mov    rdi,rbx
    0x2089483: call   1ecc860 <GameCore::AI::CityKnowledge::GetOwner() const@plt>
    0x2089488: lea    rdx,[rbx+0xe0]
    0x208948f: mov    cl,0x1
    0x2089491: cmp    eax,ebp
    0x2089493: je     2089498
    0x2089495: mov    ecx,r15d
    0x2089498: je     20894a5
    0x208949a: mov    r15d,ecx
    0x208949d: cmp    r14,rbx
    0x20894a0: mov    rbx,rdx
    0x20894a3: jne    2089480
    0x20894a5: test   cl,0x1
    0x20894a8: mov    r15,QWORD PTR [rsp+0x30]
    0x20894ad: jne    20894c9
    0x20894af: mov    rdi,r13
    0x20894b2: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20894b7: mov    rdi,rax
    0x20894ba: mov    esi,ebp
    0x20894bc: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x20894c1: test   al,al
    0x20894c3: je     20895bb
    0x20894c9: mov    rdi,r13
    0x20894cc: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x20894d1: lea    rbx,[rsp+0x70]
    0x20894d6: mov    rdi,rbx
    0x20894d9: mov    rsi,rax
    0x20894dc: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x20894e1: mov    DWORD PTR [rsp],0x0
    0x20894e8: lea    rdi,[rsp+0x10]
    0x20894ed: mov    esi,0x73b8c966
    0x20894f2: mov    ecx,0x5
    0x20894f7: mov    rdx,rbx
    0x20894fa: mov    r8,r13
    0x20894fd: mov    r9d,ebp
    0x2089500: call   1ef0190 <GameCore::AI::ValueManager::Value(GameCore::WarTypes, FixedPointT<8u>, int, GameCore::Player::Instance const&, GameCore::PlayerTypes, bool)@plt>
    0x2089505: mov    rdi,r13
    0x2089508: test   r12d,r12d
    0x208950b: je     20895fb
    0x2089511: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x2089516: lea    rbx,[rsp+0x40]
    0x208951b: mov    rdi,rbx
    0x208951e: mov    rsi,rax
    0x2089521: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x2089526: mov    DWORD PTR [rsp],0x0
    0x208952d: lea    r12,[rsp+0x18]
    0x2089532: mov    ecx,0x5
    0x2089537: mov    esi,DWORD PTR [rsp+0x1c]
    0x208953b: mov    rdi,r12
    0x208953e: mov    rdx,rbx
    0x2089541: mov    r8,r13
    0x2089544: mov    r9d,ebp
    0x2089547: call   1ef0190 <GameCore::AI::ValueManager::Value(GameCore::WarTypes, FixedPointT<8u>, int, GameCore::Player::Instance const&, GameCore::PlayerTypes, bool)@plt>
    0x208954c: lea    rbx,[rsp+0x28]
    0x2089551: xor    esi,esi
    0x2089553: mov    rdi,rbx
    0x2089556: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208955b: lea    rdi,[rsp+0x10]
    0x2089560: mov    rsi,rbx
    0x2089563: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2089568: test   al,al
    0x208956a: je     2089662
    0x2089570: lea    r14,[rsp+0x38]
    0x2089575: mov    esi,0x64
    0x208957a: mov    rdi,r14
    0x208957d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2089582: lea    rbp,[rsp+0x20]
    0x2089587: mov    esi,0xffffffff
    0x208958c: mov    rdi,rbp
    0x208958f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2089594: mov    rdi,rbx
    0x2089597: mov    rsi,r14
    0x208959a: mov    rdx,rbp
    0x208959d: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20895a2: mov    rdi,r12
    0x20895a5: mov    rsi,rbx
    0x20895a8: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x20895ad: test   al,al
    0x20895af: cmovne r12,rbx
    0x20895b3: mov    rdi,r15
    0x20895b6: mov    rsi,r12
    0x20895b9: jmp    20895cb
    0x20895bb: cmp    r12d,0x1
    0x20895bf: jne    20895d5
    0x20895c1: mov    rsi,QWORD PTR [rip+0x1a82dc0]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x20895c8: mov    rdi,r15
    0x20895cb: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20895d0: jmp    2089674
    0x20895d5: lea    rbx,[rsp+0x10]
    0x20895da: mov    esi,0xffffffff
    0x20895df: mov    rdi,rbx
    0x20895e2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20895e7: mov    rsi,QWORD PTR [rip+0x1a82d9a]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x20895ee: mov    rdi,r15
    0x20895f1: mov    rdx,rbx
    0x20895f4: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20895f9: jmp    2089674
    0x20895fb: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x2089600: lea    rbx,[rsp+0x68]
    0x2089605: mov    rdi,rbx
    0x2089608: mov    rsi,rax
    0x208960b: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x2089610: mov    DWORD PTR [rsp],0x0
    0x2089617: lea    rdi,[rsp+0x18]
    0x208961c: mov    ecx,0x5
    0x2089621: mov    esi,DWORD PTR [rsp+0x1c]
    0x2089625: mov    rdx,rbx
    0x2089628: mov    r8,r13
    0x208962b: mov    r9d,ebp
    0x208962e: call   1ef0190 <GameCore::AI::ValueManager::Value(GameCore::WarTypes, FixedPointT<8u>, int, GameCore::Player::Instance const&, GameCore::PlayerTypes, bool)@plt>
    0x2089633: lea    rbx,[rsp+0x28]
    0x2089638: xor    esi,esi
    0x208963a: mov    rdi,rbx
    0x208963d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2089642: lea    rdi,[rsp+0x10]
    0x2089647: mov    rsi,rbx
    0x208964a: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x208964f: test   al,al
    0x2089651: je     2089686
    0x2089653: lea    rsi,[rsp+0x18]
    0x2089658: mov    rdi,r15
    0x208965b: call   1e27920 <FixedPointT<8u>::operator-() const@plt>
    0x2089660: jmp    2089674
    0x2089662: lea    rsi,[rsp+0x18]
    0x2089667: lea    rdx,[rsp+0x10]
    0x208966c: mov    rdi,r15
    0x208966f: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x2089674: mov    rax,r15
    0x2089677: add    rsp,0x78
    0x208967b: pop    rbx
    0x208967c: pop    r12
    0x208967e: pop    r13
    0x2089680: pop    r14
    0x2089682: pop    r15
    0x2089684: pop    rbp
    0x2089685: ret
    0x2089686: lea    r14,[rsp+0x20]
    0x208968b: movss  xmm0,DWORD PTR [rip+0xd72cc1]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x2089693: mov    rdi,r14
    0x2089696: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x208969b: lea    rbp,[rsp+0x60]
    0x20896a0: lea    rsi,[rsp+0x10]
    0x20896a5: mov    rdi,rbp
    0x20896a8: mov    rdx,r14
    0x20896ab: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20896b0: lea    rdx,[rsp+0x18]
    0x20896b5: mov    rdi,rbx
    0x20896b8: mov    rsi,rbp
    0x20896bb: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20896c0: lea    r14,[rsp+0x50]
    0x20896c5: mov    esi,0x64
    0x20896ca: mov    rdi,r14
    0x20896cd: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20896d2: mov    rbp,r15
    0x20896d5: lea    r15,[rsp+0x48]
    0x20896da: mov    esi,0xffffffff
    0x20896df: mov    rdi,r15
    0x20896e2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20896e7: lea    r12,[rsp+0x58]
    0x20896ec: mov    rdi,r12
    0x20896ef: mov    rsi,r14
    0x20896f2: mov    rdx,r15
    0x20896f5: mov    r15,rbp
    0x20896f8: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20896fd: mov    rdi,rbx
    0x2089700: mov    rsi,r12
    0x2089703: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2089708: test   al,al
    0x208970a: cmovne rbx,r12
    0x208970e: mov    rdi,r15
    0x2089711: mov    rsi,rbx
    0x2089714: jmp    20895cb
    */
    throw "TODO: reconstruct 0x2089400";
}
#endif // XP2 scaffold
