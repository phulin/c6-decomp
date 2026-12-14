
#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::NavalChooseTargetDecorator
// XP2 pending 0x26e9230
unsigned int GameCore::AI::BehaviorTree::NavalChooseTargetDecorator::Next(unsigned int current, const GameCore::AI::BehaviorTree::DecisionState & decision) {
    /* XP2 assembly
    0x26e9230: mov    eax,DWORD PTR [rsi+0x10]
    0x26e9233: ret
    */
    throw "TODO: reconstruct 0x26e9230";
}
// XP2 pending 0x26e9240
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::NavalChooseTargetDecorator::Update(GameCore::AI::BehaviorTree::DecisionState & decision, GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26e9240: push   rbp
    0x26e9241: push   r15
    0x26e9243: push   r14
    0x26e9245: push   r13
    0x26e9247: push   r12
    0x26e9249: push   rbx
    0x26e924a: sub    rsp,0xc8
    0x26e9251: mov    r13,rdx
    0x26e9254: mov    r14,rsi
    0x26e9257: mov    r12,rdi
    0x26e925a: mov    rdi,rcx
    0x26e925d: call   1ef66e0 <GameCore::AI::BehaviorTree::BehaviorTree::EditOperation()@plt>
    0x26e9262: mov    QWORD PTR [rsp+0x48],rax
    0x26e9267: test   rax,rax
    0x26e926a: je     26e9297
    0x26e926c: lea    rbx,[r14+0x10]
    0x26e9270: mov    rdi,rbx
    0x26e9273: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26e9278: test   rax,rax
    0x26e927b: je     26e92a1
    0x26e927d: mov    rdi,rbx
    0x26e9280: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26e9285: movzx  eax,BYTE PTR [rax]
    0x26e9288: lea    ebx,[rax+rax*1]
    0x26e928b: add    ebx,0x1
    0x26e928e: cmp    DWORD PTR [r14+0x20],0x0
    0x26e9293: jne    26e92e4
    0x26e9295: jmp    26e92ad
    0x26e9297: mov    ebx,0x4
    0x26e929c: jmp    26e9464
    0x26e92a1: mov    ebx,0x3
    0x26e92a6: cmp    DWORD PTR [r14+0x20],0x0
    0x26e92ab: jne    26e92e4
    0x26e92ad: mov    rdi,r14
    0x26e92b0: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26e92b5: test   rax,rax
    0x26e92b8: je     26e92db
    0x26e92ba: mov    rdi,r14
    0x26e92bd: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26e92c2: mov    rdi,rax
    0x26e92c5: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26e92ca: mov    rdi,rax
    0x26e92cd: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26e92d2: mov    edi,eax
    0x26e92d4: call   1f7d110 <GameCore::Definition::Utility::NameToDomainType(int)@plt>
    0x26e92d9: jmp    26e92e0
    0x26e92db: mov    eax,0x2
    0x26e92e0: mov    DWORD PTR [r14+0x20],eax
    0x26e92e4: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26e92e9: mov    r15,rax
    0x26e92ec: mov    rax,QWORD PTR [r14+0x20]
    0x26e92f0: mov    QWORD PTR [rsp+0x90],rax
    0x26e92f8: movups xmm0,XMMWORD PTR [r14]
    0x26e92fc: movups xmm1,XMMWORD PTR [r14+0x10]
    0x26e9301: movaps XMMWORD PTR [rsp+0x80],xmm1
    0x26e9309: movaps XMMWORD PTR [rsp+0x70],xmm0
    0x26e930e: mov    rdi,r13
    0x26e9311: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x26e9316: mov    rdi,rax
    0x26e9319: call   1f7cf30 <GameCore::AI::Targets::GetTargetList() const@plt>
    0x26e931e: mov    QWORD PTR [rsp+0x98],r15
    0x26e9326: movaps xmm0,XMMWORD PTR [rsp+0x70]
    0x26e932b: movaps xmm1,XMMWORD PTR [rsp+0x80]
    0x26e9333: movups XMMWORD PTR [rsp+0xa0],xmm0
    0x26e933b: movups XMMWORD PTR [rsp+0xb0],xmm1
    0x26e9343: mov    rcx,QWORD PTR [rsp+0x90]
    0x26e934b: mov    QWORD PTR [rsp+0xc0],rcx
    0x26e9353: movups xmm0,XMMWORD PTR [rsp+0x98]
    0x26e935b: movups xmm1,XMMWORD PTR [rsp+0xa8]
    0x26e9363: movups xmm2,XMMWORD PTR [rsp+0xb8]
    0x26e936b: movups XMMWORD PTR [rsp+0x20],xmm2
    0x26e9370: movups XMMWORD PTR [rsp+0x10],xmm1
    0x26e9375: movups XMMWORD PTR [rsp],xmm0
    0x26e9379: lea    rdi,[rsp+0x50]
    0x26e937e: mov    rsi,rax
    0x26e9381: call   26e94a0 <GameCore::AI::TargetList GameCore::AI::TargetList::Filter<GameCore::AI::BehaviorTree::NavalChooseTargetDecorator::Update(GameCore::AI::BehaviorTree::DecisionState&, GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_0>(GameCore::AI::BehaviorTree::NavalChooseTargetDecorator::Update(GameCore::AI::BehaviorTree::DecisionState&, GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_0) const>
    0x26e9386: lea    rdi,[rsp+0x30]
    0x26e938b: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x26e9390: mov    DWORD PTR [rsp+0x3c],ebx
    0x26e9394: mov    BYTE PTR [r14+0x24],0x0
    0x26e9399: lea    rdi,[rsp+0x50]
    0x26e939e: call   1f71bf0 <GameCore::AI::TargetList::begin()@plt>
    0x26e93a3: mov    rbp,rax
    0x26e93a6: mov    QWORD PTR [rsp+0x40],r12
    0x26e93ab: lea    rdi,[rsp+0x50]
    0x26e93b0: call   1f72130 <GameCore::AI::TargetList::end()@plt>
    0x26e93b5: mov    rbx,rax
    0x26e93b8: cmp    rbp,rbx
    0x26e93bb: je     26e9419
    0x26e93bd: sub    rbx,rbp
    0x26e93c0: add    rbp,0x4
    0x26e93c4: xor    r13d,r13d
    0x26e93c7: nop    WORD PTR [rax+rax*1+0x0]
    0x26e93d0: mov    rdi,QWORD PTR [rsp+0x48]
    0x26e93d5: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x26e93da: mov    rdi,r15
    0x26e93dd: mov    rsi,rax
    0x26e93e0: mov    rdx,rbp
    0x26e93e3: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26e93e8: mov    r12d,eax
    0x26e93eb: lea    rdi,[rsp+0x30]
    0x26e93f0: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26e93f5: cmp    r12d,r13d
    0x26e93f8: jl     26e93fe
    0x26e93fa: test   al,al
    0x26e93fc: jne    26e940f
    0x26e93fe: mov    rax,QWORD PTR [rbp+0x0]
    0x26e9402: mov    QWORD PTR [rsp+0x30],rax
    0x26e9407: mov    BYTE PTR [r14+0x24],0x1
    0x26e940c: mov    r13d,r12d
    0x26e940f: add    rbp,0x28
    0x26e9413: add    rbx,0xffffffffffffffd8
    0x26e9417: jne    26e93d0
    0x26e9419: lea    rdi,[rsp+0x30]
    0x26e941e: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26e9423: test   al,al
    0x26e9425: je     26e944b
    0x26e9427: mov    rcx,QWORD PTR [rsp+0x40]
    0x26e942c: mov    eax,DWORD PTR [rcx+0x8]
    0x26e942f: mov    DWORD PTR [rcx+0x10],eax
    0x26e9432: mov    ebx,0x1
    0x26e9437: lea    rsi,[rsp+0x30]
    0x26e943c: mov    rdi,QWORD PTR [rsp+0x48]
    0x26e9441: mov    rdx,rsi
    0x26e9444: call   1efebb0 <GameCore::AI::Operation::Operation::SetTargetAndRallyPoints(GameCore::PlotCoord const&, GameCore::PlotCoord const&)@plt>
    0x26e9449: jmp    26e945a
    0x26e944b: mov    rcx,QWORD PTR [rsp+0x40]
    0x26e9450: mov    eax,DWORD PTR [rcx+0x4]
    0x26e9453: mov    DWORD PTR [rcx+0x10],eax
    0x26e9456: mov    ebx,DWORD PTR [rsp+0x3c]
    0x26e945a: lea    rdi,[rsp+0x50]
    0x26e945f: call   1f8df90 <GameCore::AI::TargetList::~TargetList()@plt>
    0x26e9464: mov    eax,ebx
    0x26e9466: add    rsp,0xc8
    0x26e946d: pop    rbx
    0x26e946e: pop    r12
    0x26e9470: pop    r13
    0x26e9472: pop    r14
    0x26e9474: pop    r15
    0x26e9476: pop    rbp
    0x26e9477: ret
    0x26e9478: jmp    26e9480
    0x26e947a: jmp    26e9480
    0x26e947c: jmp    26e9480
    0x26e947e: jmp    26e9480
    0x26e9480: mov    rbx,rax
    0x26e9483: lea    rdi,[rsp+0x50]
    0x26e9488: call   1f8df90 <GameCore::AI::TargetList::~TargetList()@plt>
    0x26e948d: mov    rdi,rbx
    0x26e9490: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26e9240";
}
// XP2 pending 0x26e9560
unsigned int GameCore::AI::BehaviorTree::NavalChooseTargetDecorator::ParentUpdate(GameCore::AI::BehaviorTree::ACTION_STATE & currentState, GameCore::AI::BehaviorTree::ACTION_STATE childState, unsigned int childIndex, GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::DecisionState & decision) {
    /* XP2 assembly
    0x26e9560: test   esi,esi
    0x26e9562: je     26e956b
    0x26e9564: mov    DWORD PTR [rdi],esi
    0x26e9566: mov    eax,DWORD PTR [r8+0x4]
    0x26e956a: ret
    0x26e956b: xor    eax,eax
    0x26e956d: ret
    */
    throw "TODO: reconstruct 0x26e9560";
}
// XP2 pending 0x26e9570
const char * GameCore::AI::BehaviorTree::NavalChooseTargetDecorator::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26e9570: mov    rdi,rcx
    0x26e9573: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x26e9570";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::NavalPatrolNode
// XP2 pending 0x26e9580
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::NavalPatrolNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26e9580: push   rbp
    0x26e9581: push   r15
    0x26e9583: push   r14
    0x26e9585: push   rbx
    0x26e9586: sub    rsp,0x18
    0x26e958a: mov    r15,rdx
    0x26e958d: mov    rbx,rsi
    0x26e9590: mov    rdi,rsp
    0x26e9593: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26e9598: mov    rdi,rbx
    0x26e959b: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26e95a0: mov    r14,rax
    0x26e95a3: mov    rdi,r15
    0x26e95a6: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26e95ab: mov    rdx,rsp
    0x26e95ae: mov    rdi,r14
    0x26e95b1: mov    esi,eax
    0x26e95b3: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26e95b8: mov    rbx,rsp
    0x26e95bb: mov    rdi,rbx
    0x26e95be: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26e95c3: xor    ebp,ebp
    0x26e95c5: test   eax,eax
    0x26e95c7: sete   bpl
    0x26e95cb: or     ebp,0x2
    0x26e95ce: mov    rdi,rbx
    0x26e95d1: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26e95d6: mov    eax,ebp
    0x26e95d8: add    rsp,0x18
    0x26e95dc: pop    rbx
    0x26e95dd: pop    r14
    0x26e95df: pop    r15
    0x26e95e1: pop    rbp
    0x26e95e2: ret
    0x26e95e3: mov    rbx,rax
    0x26e95e6: mov    rdi,rsp
    0x26e95e9: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26e95ee: mov    rdi,rbx
    0x26e95f1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26e9580";
}
// XP2 pending 0x26e9600
const char * GameCore::AI::BehaviorTree::NavalPatrolNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26e9600: mov    rdi,rcx
    0x26e9603: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x26e9600";
}
// XP2 pending 0x26e9610
void GameCore::AI::BehaviorTree::NavalPatrolNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26e9610: push   rbp
    0x26e9611: push   r15
    0x26e9613: push   r14
    0x26e9615: push   r13
    0x26e9617: push   r12
    0x26e9619: push   rbx
    0x26e961a: sub    rsp,0x78
    0x26e961e: mov    r14,rcx
    0x26e9621: mov    rbp,rsi
    0x26e9624: lea    rdi,[rsp+0x28]
    0x26e9629: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26e962e: mov    rdi,r14
    0x26e9631: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x26e9636: mov    rbx,rax
    0x26e9639: mov    rdi,rbp
    0x26e963c: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26e9641: lea    rdx,[rsp+0x28]
    0x26e9646: mov    rdi,rbx
    0x26e9649: mov    esi,eax
    0x26e964b: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26e9650: lea    rbp,[rsp+0x28]
    0x26e9655: mov    rdi,rbp
    0x26e9658: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26e965d: mov    rbx,rax
    0x26e9660: mov    rdi,rbp
    0x26e9663: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26e9668: mov    r15,rax
    0x26e966b: cmp    rbx,r15
    0x26e966e: je     26e97a5
    0x26e9674: lea    r12,[rsp+0x60]
    0x26e9679: nop    DWORD PTR [rax+0x0]
    0x26e9680: mov    rdi,r14
    0x26e9683: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26e9688: mov    esi,DWORD PTR [rbx]
    0x26e968a: mov    rdi,rax
    0x26e968d: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26e9692: mov    r13,rax
    0x26e9695: mov    rdi,r12
    0x26e9698: call   1f42af0 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26e969d: test   r13,r13
    0x26e96a0: je     26e9790
    0x26e96a6: mov    rdi,r13
    0x26e96a9: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26e96ae: test   al,al
    0x26e96b0: jne    26e9790
    0x26e96b6: mov    rdi,r13
    0x26e96b9: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26e96be: mov    rdi,rax
    0x26e96c1: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26e96c6: test   al,al
    0x26e96c8: je     26e9790
    0x26e96ce: lea    rdi,[rsp+0x18]
    0x26e96d3: mov    rsi,r13
    0x26e96d6: call   1e750e0 <GameCore::Unit::Instance::GetMovesRemaining() const@plt>
    0x26e96db: xor    esi,esi
    0x26e96dd: lea    rbp,[rsp+0x40]
    0x26e96e2: mov    rdi,rbp
    0x26e96e5: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26e96ea: lea    rdi,[rsp+0x18]
    0x26e96ef: mov    rsi,rbp
    0x26e96f2: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x26e96f7: test   al,al
    0x26e96f9: je     26e9790
    0x26e96ff: mov    QWORD PTR [rsp],0x0
    0x26e9707: xor    edx,edx
    0x26e9709: mov    r9d,0x1
    0x26e970f: lea    rdi,[rsp+0x10]
    0x26e9714: mov    rsi,r13
    0x26e9717: mov    rcx,r14
    0x26e971a: mov    r8,r12
    0x26e971d: call   1faaa10 <GameCore::AI::Homeland::FindExplorationPoint(GameCore::Unit::Instance const*, unsigned int, GameCore::Player::Instance const&, Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >&, bool, GameCore::Interfaces::ILogFile1*)@plt>
    0x26e9722: mov    esi,0x1
    0x26e9727: mov    rdi,r13
    0x26e972a: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26e972f: lea    rdi,[rsp+0x10]
    0x26e9734: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26e9739: test   al,al
    0x26e973b: je     26e9790
    0x26e973d: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26e9742: mov    rbp,rax
    0x26e9745: mov    rax,QWORD PTR [rbp+0x0]
    0x26e9749: mov    rax,QWORD PTR [rax+0x68]
    0x26e974d: mov    QWORD PTR [rsp+0x20],rax
    0x26e9752: mov    esi,DWORD PTR [rsp+0x10]
    0x26e9756: mov    edx,DWORD PTR [rsp+0x14]
    0x26e975a: xor    ecx,ecx
    0x26e975c: lea    rax,[rsp+0x40]
    0x26e9761: mov    rdi,rax
    0x26e9764: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x26e9769: xor    ecx,ecx
    0x26e976b: mov    rdi,rbp
    0x26e976e: mov    rsi,r13
    0x26e9771: lea    rbp,[rsp+0x40]
    0x26e9776: mov    rdx,rbp
    0x26e9779: call   QWORD PTR [rsp+0x20]
    0x26e977d: mov    rdi,rbp
    0x26e9780: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26e9785: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26e9790: mov    rdi,r12
    0x26e9793: call   1f47f30 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26e9798: add    rbx,0x4
    0x26e979c: cmp    r15,rbx
    0x26e979f: jne    26e9680
    0x26e97a5: lea    rdi,[rsp+0x28]
    0x26e97aa: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26e97af: add    rsp,0x78
    0x26e97b3: pop    rbx
    0x26e97b4: pop    r12
    0x26e97b6: pop    r13
    0x26e97b8: pop    r14
    0x26e97ba: pop    r15
    0x26e97bc: pop    rbp
    0x26e97bd: ret
    0x26e97be: mov    rbx,rax
    0x26e97c1: jmp    26e97ef
    0x26e97c3: mov    rbx,rax
    0x26e97c6: lea    rdi,[rsp+0x40]
    0x26e97cb: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26e97d0: jmp    26e97e5
    0x26e97d2: jmp    26e97e2
    0x26e97d4: jmp    26e97e2
    0x26e97d6: jmp    26e97e2
    0x26e97d8: mov    rbx,rax
    0x26e97db: jmp    26e97ef
    0x26e97dd: mov    rbx,rax
    0x26e97e0: jmp    26e97ef
    0x26e97e2: mov    rbx,rax
    0x26e97e5: lea    rdi,[rsp+0x60]
    0x26e97ea: call   1f47f30 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26e97ef: lea    rdi,[rsp+0x28]
    0x26e97f4: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26e97f9: mov    rdi,rbx
    0x26e97fc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26e9610";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::NavalPillageNode
// XP2 pending 0x26e9810
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::NavalPillageNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26e9810: push   rbp
    0x26e9811: push   r15
    0x26e9813: push   r14
    0x26e9815: push   rbx
    0x26e9816: sub    rsp,0x18
    0x26e981a: mov    r15,rdx
    0x26e981d: mov    rbx,rsi
    0x26e9820: mov    rdi,rsp
    0x26e9823: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26e9828: mov    rdi,rbx
    0x26e982b: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26e9830: mov    r14,rax
    0x26e9833: mov    rdi,r15
    0x26e9836: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26e983b: mov    rdx,rsp
    0x26e983e: mov    rdi,r14
    0x26e9841: mov    esi,eax
    0x26e9843: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26e9848: mov    rbx,rsp
    0x26e984b: mov    rdi,rbx
    0x26e984e: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26e9853: xor    ebp,ebp
    0x26e9855: test   eax,eax
    0x26e9857: sete   bpl
    0x26e985b: or     ebp,0x2
    0x26e985e: mov    rdi,rbx
    0x26e9861: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26e9866: mov    eax,ebp
    0x26e9868: add    rsp,0x18
    0x26e986c: pop    rbx
    0x26e986d: pop    r14
    0x26e986f: pop    r15
    0x26e9871: pop    rbp
    0x26e9872: ret
    0x26e9873: mov    rbx,rax
    0x26e9876: mov    rdi,rsp
    0x26e9879: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26e987e: mov    rdi,rbx
    0x26e9881: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26e9810";
}
// XP2 pending 0x26e9890
const char * GameCore::AI::BehaviorTree::NavalPillageNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26e9890: mov    rdi,rcx
    0x26e9893: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x26e9890";
}
// XP2 pending 0x26e98a0
void GameCore::AI::BehaviorTree::NavalPillageNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26e98a0: push   rbp
    0x26e98a1: push   r15
    0x26e98a3: push   r14
    0x26e98a5: push   r13
    0x26e98a7: push   r12
    0x26e98a9: push   rbx
    0x26e98aa: sub    rsp,0x228
    0x26e98b1: mov    r14,rcx
    0x26e98b4: mov    rbp,rsi
    0x26e98b7: lea    rdi,[rsp+0x30]
    0x26e98bc: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26e98c1: mov    rdi,r14
    0x26e98c4: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x26e98c9: mov    rbx,rax
    0x26e98cc: mov    rdi,rbp
    0x26e98cf: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26e98d4: lea    rdx,[rsp+0x30]
    0x26e98d9: mov    rdi,rbx
    0x26e98dc: mov    esi,eax
    0x26e98de: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26e98e3: mov    rdi,rsp
    0x26e98e6: call   1f691f0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26e98eb: lea    rbp,[rsp+0x30]
    0x26e98f0: mov    rdi,rbp
    0x26e98f3: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26e98f8: mov    rbx,rax
    0x26e98fb: mov    rdi,rbp
    0x26e98fe: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26e9903: mov    r13,rax
    0x26e9906: cmp    rbx,r13
    0x26e9909: je     26e9979
    0x26e990b: mov    r15,rsp
    0x26e990e: lea    r12,[rsp+0x68]
    0x26e9913: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26e9920: mov    rdi,r14
    0x26e9923: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26e9928: mov    esi,DWORD PTR [rbx]
    0x26e992a: mov    rdi,rax
    0x26e992d: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26e9932: mov    rbp,rax
    0x26e9935: test   rbp,rbp
    0x26e9938: je     26e9970
    0x26e993a: mov    rdi,rbp
    0x26e993d: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26e9942: test   al,al
    0x26e9944: jne    26e9970
    0x26e9946: mov    rdi,rbp
    0x26e9949: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x26e994e: test   al,al
    0x26e9950: je     26e9970
    0x26e9952: mov    QWORD PTR [rsp+0x68],rbp
    0x26e9957: mov    rdi,r15
    0x26e995a: mov    rsi,r12
    0x26e995d: call   1f25cc0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance const*&&)@plt>
    0x26e9962: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26e9970: add    rbx,0x4
    0x26e9974: cmp    r13,rbx
    0x26e9977: jne    26e9920
    0x26e9979: lea    rdi,[rsp+0x18]
    0x26e997e: call   1ea6d30 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26e9983: mov    rbp,rsp
    0x26e9986: mov    rdi,rbp
    0x26e9989: call   1f0a7a0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26e998e: mov    rbx,rax
    0x26e9991: mov    rdi,rbp
    0x26e9994: call   1e5ea00 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26e9999: mov    r15,rax
    0x26e999c: cmp    rbx,r15
    0x26e999f: je     26e9bfd
    0x26e99a5: lea    r12,[rsp+0x68]
    0x26e99aa: nop    WORD PTR [rax+rax*1+0x0]
    0x26e99b0: mov    rdi,QWORD PTR [rbx]
    0x26e99b3: test   rdi,rdi
    0x26e99b6: je     26e9bf0
    0x26e99bc: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26e99c1: test   al,al
    0x26e99c3: jne    26e9bf0
    0x26e99c9: mov    rdi,QWORD PTR [rbx]
    0x26e99cc: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x26e99d1: test   al,al
    0x26e99d3: je     26e9bf0
    0x26e99d9: mov    rdi,QWORD PTR [rbx]
    0x26e99dc: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26e99e1: test   rax,rax
    0x26e99e4: je     26e9bf0
    0x26e99ea: mov    rdi,QWORD PTR [rbx]
    0x26e99ed: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26e99f2: mov    rdi,rax
    0x26e99f5: call   1e9f320 <GameCore::AI::Planning::Instance::GetPotentialTargets() const@plt>
    0x26e99fa: mov    r13,rax
    0x26e99fd: mov    rdi,r13
    0x26e9a00: call   1e06d60 <Types::Vector<GameCore::AI::Planning::Instance::TargetInformation, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26e9a05: mov    rbp,rax
    0x26e9a08: mov    rdi,r13
    0x26e9a0b: call   1e0aba0 <Types::Vector<GameCore::AI::Planning::Instance::TargetInformation, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26e9a10: cmp    rbp,rax
    0x26e9a13: je     26e9a3b
    0x26e9a15: mov    rcx,QWORD PTR [rip+0x142a6fc]        # 3b14118 <GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT-0xec784>
    0x26e9a1c: mov    ecx,DWORD PTR [rcx]
    0x26e9a1e: xchg   ax,ax
    0x26e9a20: cmp    DWORD PTR [rbp+0x0],ecx
    0x26e9a23: jne    26e9a2f
    0x26e9a25: cmp    DWORD PTR [rbp+0x18],0x0
    0x26e9a29: jg     26e9ab1
    0x26e9a2f: add    rbp,0xd0
    0x26e9a36: cmp    rax,rbp
    0x26e9a39: jne    26e9a20
    0x26e9a3b: mov    rdi,QWORD PTR [rbx]
    0x26e9a3e: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x26e9a43: test   eax,eax
    0x26e9a45: jle    26e9bf0
    0x26e9a4b: mov    rdi,QWORD PTR [rbx]
    0x26e9a4e: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26e9a53: mov    rdi,rax
    0x26e9a56: call   1e9f320 <GameCore::AI::Planning::Instance::GetPotentialTargets() const@plt>
    0x26e9a5b: mov    rbp,rax
    0x26e9a5e: mov    rdi,rbp
    0x26e9a61: call   1e06d60 <Types::Vector<GameCore::AI::Planning::Instance::TargetInformation, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26e9a66: mov    r13,rax
    0x26e9a69: mov    rdi,rbp
    0x26e9a6c: call   1e0aba0 <Types::Vector<GameCore::AI::Planning::Instance::TargetInformation, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26e9a71: cmp    r13,rax
    0x26e9a74: je     26e9bf0
    0x26e9a7a: mov    rcx,QWORD PTR [rip+0x14365f7]        # 3b20078 <GameCore::AI::TARGET_LOW_PRIORITY_UNIT-0xe0844>
    0x26e9a81: mov    ecx,DWORD PTR [rcx]
    0x26e9a83: mov    rdx,QWORD PTR [rip+0x141c8be]        # 3b06348 <GameCore::AI::TARGET_HIGH_PRIORITY_UNIT-0xfa57c>
    0x26e9a8a: mov    edx,DWORD PTR [rdx]
    0x26e9a8c: nop    DWORD PTR [rax+0x0]
    0x26e9a90: mov    esi,DWORD PTR [r13+0x0]
    0x26e9a94: cmp    esi,ecx
    0x26e9a96: jl     26e9aa0
    0x26e9a98: cmp    esi,edx
    0x26e9a9a: jle    26e9b48
    0x26e9aa0: add    r13,0xd0
    0x26e9aa7: cmp    rax,r13
    0x26e9aaa: jne    26e9a90
    0x26e9aac: jmp    26e9bf0
    0x26e9ab1: mov    rdi,r12
    0x26e9ab4: call   1e92b80 <GameCore::AI::TargetList::TargetList()@plt>
    0x26e9ab9: mov    rdi,r14
    0x26e9abc: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x26e9ac1: mov    rdi,rax
    0x26e9ac4: call   1f7cf30 <GameCore::AI::Targets::GetTargetList() const@plt>
    0x26e9ac9: mov    r13,rax
    0x26e9acc: lea    rdi,[rsp+0x158]
    0x26e9ad4: mov    rsi,rbp
    0x26e9ad7: call   1e39e40 <GameCore::AI::Planning::Instance::TargetInformation::TargetInformation(GameCore::AI::Planning::Instance::TargetInformation const&)@plt>
    0x26e9adc: lea    rdi,[rsp+0x48]
    0x26e9ae1: mov    rsi,r13
    0x26e9ae4: lea    rdx,[rsp+0x158]
    0x26e9aec: call   26e9ca0 <GameCore::AI::TargetList GameCore::AI::TargetList::Filter<GameCore::AI::BehaviorTree::NavalPillageNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_1>(GameCore::AI::BehaviorTree::NavalPillageNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_1) const>
    0x26e9af1: mov    rdi,r12
    0x26e9af4: lea    rbp,[rsp+0x48]
    0x26e9af9: mov    rsi,rbp
    0x26e9afc: call   1f2bb00 <GameCore::AI::TargetList::operator=(GameCore::AI::TargetList&&)@plt>
    0x26e9b01: mov    rdi,rbp
    0x26e9b04: call   1f8df90 <GameCore::AI::TargetList::~TargetList()@plt>
    0x26e9b09: mov    rdi,r14
    0x26e9b0c: call   1e2fed0 <GameCore::Player::Instance::GetTacticalAI()@plt>
    0x26e9b11: xor    r8d,r8d
    0x26e9b14: mov    r9d,0x1
    0x26e9b1a: mov    rdi,rax
    0x26e9b1d: mov    rsi,rsp
    0x26e9b20: mov    rdx,r12
    0x26e9b23: lea    rbp,[rsp+0x18]
    0x26e9b28: mov    rcx,rbp
    0x26e9b2b: call   1e06a70 <GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)@plt>
    0x26e9b30: mov    rdi,r14
    0x26e9b33: call   1e2fed0 <GameCore::Player::Instance::GetTacticalAI()@plt>
    0x26e9b38: mov    rdi,rax
    0x26e9b3b: mov    rsi,rbp
    0x26e9b3e: call   1e8d030 <GameCore::AI::Tactical::ExecuteAttack(Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e9b43: jmp    26e9bda
    0x26e9b48: mov    rdi,r12
    0x26e9b4b: call   1e92b80 <GameCore::AI::TargetList::TargetList()@plt>
    0x26e9b50: mov    rdi,r14
    0x26e9b53: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x26e9b58: mov    rdi,rax
    0x26e9b5b: call   1f7cf30 <GameCore::AI::Targets::GetTargetList() const@plt>
    0x26e9b60: mov    rbp,rax
    0x26e9b63: lea    rdi,[rsp+0x88]
    0x26e9b6b: mov    rsi,r13
    0x26e9b6e: call   1e39e40 <GameCore::AI::Planning::Instance::TargetInformation::TargetInformation(GameCore::AI::Planning::Instance::TargetInformation const&)@plt>
    0x26e9b73: lea    rdi,[rsp+0x48]
    0x26e9b78: mov    rsi,rbp
    0x26e9b7b: lea    rdx,[rsp+0x88]
    0x26e9b83: call   26e9d50 <GameCore::AI::TargetList GameCore::AI::TargetList::Filter<GameCore::AI::BehaviorTree::NavalPillageNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_2>(GameCore::AI::BehaviorTree::NavalPillageNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_2) const>
    0x26e9b88: mov    rdi,r12
    0x26e9b8b: lea    rbp,[rsp+0x48]
    0x26e9b90: mov    rsi,rbp
    0x26e9b93: call   1f2bb00 <GameCore::AI::TargetList::operator=(GameCore::AI::TargetList&&)@plt>
    0x26e9b98: mov    rdi,rbp
    0x26e9b9b: call   1f8df90 <GameCore::AI::TargetList::~TargetList()@plt>
    0x26e9ba0: mov    rdi,r14
    0x26e9ba3: call   1e2fed0 <GameCore::Player::Instance::GetTacticalAI()@plt>
    0x26e9ba8: xor    r8d,r8d
    0x26e9bab: mov    r9d,0x1
    0x26e9bb1: mov    rdi,rax
    0x26e9bb4: mov    rsi,rsp
    0x26e9bb7: mov    rdx,r12
    0x26e9bba: lea    rbp,[rsp+0x18]
    0x26e9bbf: mov    rcx,rbp
    0x26e9bc2: call   1e06a70 <GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)@plt>
    0x26e9bc7: mov    rdi,r14
    0x26e9bca: call   1e2fed0 <GameCore::Player::Instance::GetTacticalAI()@plt>
    0x26e9bcf: mov    rdi,rax
    0x26e9bd2: mov    rsi,rbp
    0x26e9bd5: call   1e8d030 <GameCore::AI::Tactical::ExecuteAttack(Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e9bda: mov    rdi,r12
    0x26e9bdd: call   1f8df90 <GameCore::AI::TargetList::~TargetList()@plt>
    0x26e9be2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26e9bf0: add    rbx,0x8
    0x26e9bf4: cmp    rbx,r15
    0x26e9bf7: jne    26e99b0
    0x26e9bfd: lea    rdi,[rsp+0x18]
    0x26e9c02: call   1ee3350 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26e9c07: mov    rdi,rsp
    0x26e9c0a: call   1e76280 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26e9c0f: lea    rdi,[rsp+0x30]
    0x26e9c14: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26e9c19: add    rsp,0x228
    0x26e9c20: pop    rbx
    0x26e9c21: pop    r12
    0x26e9c23: pop    r13
    0x26e9c25: pop    r14
    0x26e9c27: pop    r15
    0x26e9c29: pop    rbp
    0x26e9c2a: ret
    0x26e9c2b: jmp    26e9c78
    0x26e9c2d: mov    rbx,rax
    0x26e9c30: jmp    26e9c83
    0x26e9c32: mov    rbx,rax
    0x26e9c35: jmp    26e9c83
    0x26e9c37: jmp    26e9c3b
    0x26e9c39: jmp    26e9c69
    0x26e9c3b: mov    rbx,rax
    0x26e9c3e: lea    rdi,[rsp+0x48]
    0x26e9c43: call   1f8df90 <GameCore::AI::TargetList::~TargetList()@plt>
    0x26e9c48: jmp    26e9c57
    0x26e9c4a: jmp    26e9c69
    0x26e9c4c: jmp    26e9c54
    0x26e9c4e: jmp    26e9c54
    0x26e9c50: jmp    26e9c54
    0x26e9c52: jmp    26e9c69
    0x26e9c54: mov    rbx,rax
    0x26e9c57: lea    rdi,[rsp+0x68]
    0x26e9c5c: call   1f8df90 <GameCore::AI::TargetList::~TargetList()@plt>
    0x26e9c61: jmp    26e9c6c
    0x26e9c63: jmp    26e9c69
    0x26e9c65: jmp    26e9c69
    0x26e9c67: jmp    26e9c78
    0x26e9c69: mov    rbx,rax
    0x26e9c6c: lea    rdi,[rsp+0x18]
    0x26e9c71: call   1ee3350 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26e9c76: jmp    26e9c7b
    0x26e9c78: mov    rbx,rax
    0x26e9c7b: mov    rdi,rsp
    0x26e9c7e: call   1e76280 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26e9c83: lea    rdi,[rsp+0x30]
    0x26e9c88: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26e9c8d: mov    rdi,rbx
    0x26e9c90: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26e98a0";
}
#endif // XP2 scaffold
