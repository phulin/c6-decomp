#include "xp2/GameCore/AI/BehaviorTree/RunBehaviorTreeNode.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26db330
GameCore::AI::BehaviorTree::ACTION_STATE RunBehaviorTreeNode::Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26db330: push   rbp
    0x26db331: push   r15
    0x26db333: push   r14
    0x26db335: push   r13
    0x26db337: push   r12
    0x26db339: push   rbx
    0x26db33a: push   rax
    0x26db33b: mov    r14,r8
    0x26db33e: mov    r15d,edx
    0x26db341: mov    rbp,rdi
    0x26db344: mov    ebx,0x5
    0x26db349: test   r15d,r15d
    0x26db34c: jne    26db3ec
    0x26db352: mov    rdi,rbp
    0x26db355: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26db35a: mov    ebx,0x4
    0x26db35f: test   rax,rax
    0x26db362: je     26db3ec
    0x26db368: mov    rdi,rbp
    0x26db36b: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26db370: mov    r12,rax
    0x26db373: cmp    DWORD PTR [rbp+0x20],0x0
    0x26db377: jne    26db3b9
    0x26db379: cmp    BYTE PTR [rbp+0x24],0x0
    0x26db37d: jne    26db3b9
    0x26db37f: lea    r13,[rbp+0x10]
    0x26db383: mov    rdi,r13
    0x26db386: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26db38b: test   rax,rax
    0x26db38e: je     26db3a5
    0x26db390: mov    rdi,r13
    0x26db393: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26db398: mov    rdi,rax
    0x26db39b: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26db3a0: mov    rdx,rax
    0x26db3a3: jmp    26db3a7
    0x26db3a5: xor    edx,edx
    0x26db3a7: mov    rdi,r14
    0x26db3aa: mov    rsi,r12
    0x26db3ad: call   1f3c770 <GameCore::AI::BehaviorTree::BehaviorTree::CreateChildTree(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, char const*)@plt>
    0x26db3b2: mov    DWORD PTR [rbp+0x20],eax
    0x26db3b5: mov    BYTE PTR [rbp+0x24],0x1
    0x26db3b9: mov    esi,DWORD PTR [rbp+0x20]
    0x26db3bc: mov    rdi,r14
    0x26db3bf: call   1e4b360 <GameCore::AI::BehaviorTree::BehaviorTree::GetChildTree(int)@plt>
    0x26db3c4: mov    rbp,rax
    0x26db3c7: test   rbp,rbp
    0x26db3ca: je     26db3ec
    0x26db3cc: mov    rdi,rbp
    0x26db3cf: call   1efcea0 <GameCore::AI::BehaviorTree::BehaviorTree::GetActionState() const@plt>
    0x26db3d4: mov    ebx,eax
    0x26db3d6: test   ebx,ebx
    0x26db3d8: jne    26db3ec
    0x26db3da: test   r15b,r15b
    0x26db3dd: jne    26db3ec
    0x26db3df: mov    rdi,rbp
    0x26db3e2: call   1e1f1f0 <GameCore::AI::BehaviorTree::BehaviorTree::Activate()@plt>
    0x26db3e7: mov    ebx,0x5
    0x26db3ec: mov    eax,ebx
    0x26db3ee: add    rsp,0x8
    0x26db3f2: pop    rbx
    0x26db3f3: pop    r12
    0x26db3f5: pop    r13
    0x26db3f7: pop    r14
    0x26db3f9: pop    r15
    0x26db3fb: pop    rbp
    0x26db3fc: ret
    */
    xp2::unimplemented(0x26db330);
}

// XP2 pending 0x26db400
const char * RunBehaviorTreeNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26db400: push   rbp
    0x26db401: push   r15
    0x26db403: push   r14
    0x26db405: push   rbx
    0x26db406: push   rax
    0x26db407: mov    r15,rcx
    0x26db40a: mov    r14d,esi
    0x26db40d: mov    rbp,rdi
    0x26db410: call   1e8d5f0 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get() const@plt>
    0x26db415: mov    rdi,rax
    0x26db418: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26db41d: mov    rbx,rax
    0x26db420: lea    rdi,[rbp+0x10]
    0x26db424: call   1e8d5f0 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get() const@plt>
    0x26db429: mov    rdi,rax
    0x26db42c: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26db431: mov    rcx,rax
    0x26db434: lea    rsi,[rip+0x829b89]        # 2f04fc4 <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x104>
    0x26db43b: xor    eax,eax
    0x26db43d: mov    rdi,r15
    0x26db440: mov    rdx,rbx
    0x26db443: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26db448: cmp    BYTE PTR [rbp+0x24],0x0
    0x26db44c: je     26db462
    0x26db44e: cmp    r14d,0x5
    0x26db452: je     26db459
    0x26db454: test   r14d,r14d
    0x26db457: jne    26db471
    0x26db459: lea    rsi,[rip+0x829b7c]        # 2f04fdc <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x11c>
    0x26db460: jmp    26db469
    0x26db462: lea    rsi,[rip+0x829b62]        # 2f04fcb <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x10b>
    0x26db469: mov    rdi,r15
    0x26db46c: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x26db471: mov    rdi,r15
    0x26db474: add    rsp,0x8
    0x26db478: pop    rbx
    0x26db479: pop    r14
    0x26db47b: pop    r15
    0x26db47d: pop    rbp
    0x26db47e: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26db400);
}

} // namespace xp2::GameCore::AI::BehaviorTree
