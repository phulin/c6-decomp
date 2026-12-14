#include "xp2/GameCore/AI/BehaviorTree/IsAtWarNode.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26d6350
GameCore::AI::BehaviorTree::ACTION_STATE IsAtWarNode::Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26d6350: push   rbp
    0x26d6351: push   r15
    0x26d6353: push   r14
    0x26d6355: push   r13
    0x26d6357: push   r12
    0x26d6359: push   rbx
    0x26d635a: sub    rsp,0x18
    0x26d635e: mov    r12,r8
    0x26d6361: mov    r13,rcx
    0x26d6364: mov    r14,rdi
    0x26d6367: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x26d636c: test   rax,rax
    0x26d636f: je     26d6381
    0x26d6371: mov    rdi,r14
    0x26d6374: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x26d6379: mov    eax,DWORD PTR [rax]
    0x26d637b: mov    DWORD PTR [rsp+0xc],eax
    0x26d637f: jmp    26d6389
    0x26d6381: mov    DWORD PTR [rsp+0xc],0x1
    0x26d6389: lea    rbx,[r14+0x10]
    0x26d638d: mov    rdi,rbx
    0x26d6390: call   1e58590 <GameCore::AI::BehaviorTree::SharedData<bool>::Get()@plt>
    0x26d6395: test   rax,rax
    0x26d6398: je     26d63ae
    0x26d639a: mov    rdi,rbx
    0x26d639d: call   1e58590 <GameCore::AI::BehaviorTree::SharedData<bool>::Get()@plt>
    0x26d63a2: cmp    BYTE PTR [rax],0x0
    0x26d63a5: setne  al
    0x26d63a8: mov    DWORD PTR [rsp+0x14],eax
    0x26d63ac: jmp    26d63b6
    0x26d63ae: mov    DWORD PTR [rsp+0x14],0x0
    0x26d63b6: lea    rbx,[r14+0x20]
    0x26d63ba: mov    rdi,rbx
    0x26d63bd: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26d63c2: test   rax,rax
    0x26d63c5: je     26d63d8
    0x26d63c7: mov    rdi,rbx
    0x26d63ca: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26d63cf: cmp    BYTE PTR [rax],0x0
    0x26d63d2: setne  bpl
    0x26d63d6: jmp    26d63da
    0x26d63d8: xor    ebp,ebp
    0x26d63da: lea    rdi,[r14+0x30]
    0x26d63de: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26d63e3: test   rax,rax
    0x26d63e6: je     26d63f9
    0x26d63e8: mov    rdi,rbx
    0x26d63eb: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26d63f0: cmp    BYTE PTR [rax],0x0
    0x26d63f3: setne  r15b
    0x26d63f7: jmp    26d63fc
    0x26d63f9: xor    r15d,r15d
    0x26d63fc: mov    rdi,r12
    0x26d63ff: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26d6404: mov    rbx,rax
    0x26d6407: mov    DWORD PTR [rsp+0x8],ebp
    0x26d640b: test   bpl,bpl
    0x26d640e: je     26d641f
    0x26d6410: mov    r12d,0x4
    0x26d6416: test   rbx,rbx
    0x26d6419: je     26d6529
    0x26d641f: mov    DWORD PTR [rsp+0x10],0xffffffff
    0x26d6427: cmp    BYTE PTR [rsp+0x8],0x0
    0x26d642c: je     26d643a
    0x26d642e: mov    rdi,rbx
    0x26d6431: call   1ec51a0 <GameCore::AI::Operation::Operation::GetEnemyPlayer() const@plt>
    0x26d6436: mov    DWORD PTR [rsp+0x10],eax
    0x26d643a: mov    DWORD PTR [r14+0x40],0x0
    0x26d6442: test   rbx,rbx
    0x26d6445: setne  al
    0x26d6448: and    r15b,al
    0x26d644b: cmp    r15b,0x1
    0x26d644f: jne    26d6479
    0x26d6451: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x26d6456: mov    rbp,rax
    0x26d6459: mov    rdi,rbx
    0x26d645c: call   1ec51a0 <GameCore::AI::Operation::Operation::GetEnemyPlayer() const@plt>
    0x26d6461: mov    rdi,rbp
    0x26d6464: mov    esi,eax
    0x26d6466: call   1f01190 <GameCore::Player::Manager::IsMajor(GameCore::PlayerTypes) const@plt>
    0x26d646b: mov    r12d,0x1
    0x26d6471: test   al,al
    0x26d6473: je     26d6529
    0x26d6479: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x26d647e: mov    rdi,rax
    0x26d6481: call   1e9b910 <GameCore::Player::Manager::GetAliveIDs() const@plt>
    0x26d6486: mov    rbx,rax
    0x26d6489: mov    rdi,rbx
    0x26d648c: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x26d6491: mov    rbp,rax
    0x26d6494: mov    rdi,rbx
    0x26d6497: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x26d649c: mov    rbx,rax
    0x26d649f: mov    r12d,0x3
    0x26d64a5: cmp    rbp,rbx
    0x26d64a8: je     26d6529
    0x26d64ae: xchg   ax,ax
    0x26d64b0: mov    r15d,DWORD PTR [rbp+0x0]
    0x26d64b4: mov    rdi,r13
    0x26d64b7: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26d64bc: cmp    r15d,eax
    0x26d64bf: je     26d6520
    0x26d64c1: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x26d64c6: mov    rdi,rax
    0x26d64c9: mov    esi,r15d
    0x26d64cc: call   1f78b70 <GameCore::Player::Manager::IsBarbarian(GameCore::PlayerTypes) const@plt>
    0x26d64d1: xor    al,0x1
    0x26d64d3: or     al,BYTE PTR [rsp+0x14]
    0x26d64d7: cmp    al,0x1
    0x26d64d9: jne    26d6520
    0x26d64db: mov    rdi,r13
    0x26d64de: mov    esi,r15d
    0x26d64e1: call   1f09ab0 <GameCore::Player::Instance::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x26d64e6: test   al,al
    0x26d64e8: je     26d6520
    0x26d64ea: cmp    r15d,DWORD PTR [rsp+0x10]
    0x26d64ef: je     26d64f7
    0x26d64f1: mov    eax,DWORD PTR [rsp+0x8]
    0x26d64f5: jmp    26d64f9
    0x26d64f7: xor    eax,eax
    0x26d64f9: mov    DWORD PTR [rsp+0x8],eax
    0x26d64fd: test   al,0x1
    0x26d64ff: jne    26d6520
    0x26d6501: mov    eax,DWORD PTR [r14+0x40]
    0x26d6505: add    eax,0x1
    0x26d6508: mov    DWORD PTR [r14+0x40],eax
    0x26d650c: cmp    eax,DWORD PTR [rsp+0xc]
    0x26d6510: jge    26d653b
    0x26d6512: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26d6520: add    rbp,0x4
    0x26d6524: cmp    rbx,rbp
    0x26d6527: jne    26d64b0
    0x26d6529: mov    eax,r12d
    0x26d652c: add    rsp,0x18
    0x26d6530: pop    rbx
    0x26d6531: pop    r12
    0x26d6533: pop    r13
    0x26d6535: pop    r14
    0x26d6537: pop    r15
    0x26d6539: pop    rbp
    0x26d653a: ret
    0x26d653b: mov    r12d,0x1
    0x26d6541: jmp    26d6529
    */
    xp2::unimplemented(0x26d6350);
}

// XP2 pending 0x26d6550
const char * IsAtWarNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26d6550: push   rbx
    0x26d6551: mov    rbx,rcx
    0x26d6554: mov    edx,DWORD PTR [rdi+0x40]
    0x26d6557: lea    rsi,[rip+0x82e724]        # 2f04c82 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x742>
    0x26d655e: xor    eax,eax
    0x26d6560: mov    rdi,rbx
    0x26d6563: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26d6568: mov    rdi,rbx
    0x26d656b: pop    rbx
    0x26d656c: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26d6550);
}

} // namespace xp2::GameCore::AI::BehaviorTree
