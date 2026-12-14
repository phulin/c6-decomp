#include "xp2/GameCore/AI/BehaviorTree/NavalChooseTargetDecorator.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26e9230
unsigned int NavalChooseTargetDecorator::Next(unsigned int current, const GameCore::AI::BehaviorTree::DecisionState & decision) {
    /* XP2 assembly
    0x26e9230: mov    eax,DWORD PTR [rsi+0x10]
    0x26e9233: ret
    */
    xp2::unimplemented(0x26e9230);
}

// XP2 pending 0x26e9240
GameCore::AI::BehaviorTree::ACTION_STATE NavalChooseTargetDecorator::Update(GameCore::AI::BehaviorTree::DecisionState & decision, GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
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
    xp2::unimplemented(0x26e9240);
}

// XP2 pending 0x26e9560
unsigned int NavalChooseTargetDecorator::ParentUpdate(GameCore::AI::BehaviorTree::ACTION_STATE & currentState, GameCore::AI::BehaviorTree::ACTION_STATE childState, unsigned int childIndex, GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::DecisionState & decision) {
    /* XP2 assembly
    0x26e9560: test   esi,esi
    0x26e9562: je     26e956b
    0x26e9564: mov    DWORD PTR [rdi],esi
    0x26e9566: mov    eax,DWORD PTR [r8+0x4]
    0x26e956a: ret
    0x26e956b: xor    eax,eax
    0x26e956d: ret
    */
    xp2::unimplemented(0x26e9560);
}

// XP2 pending 0x26e9570
const char * NavalChooseTargetDecorator::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26e9570: mov    rdi,rcx
    0x26e9573: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26e9570);
}

} // namespace xp2::GameCore::AI::BehaviorTree
