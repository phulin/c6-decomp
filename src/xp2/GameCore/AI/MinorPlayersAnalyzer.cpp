#include "xp2/GameCore/AI/MinorPlayersAnalyzer.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20bc6b0
void MinorPlayersAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc6b0: mov    DWORD PTR [rsi+0xd0],0x0
    0x20bc6ba: ret
    */
    xp2::unimplemented(0x20bc6b0);
}

// XP2 pending 0x20bc6c0
bool MinorPlayersAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc6c0: push   r15
    0x20bc6c2: push   r14
    0x20bc6c4: push   rbx
    0x20bc6c5: mov    r15,rsi
    0x20bc6c8: mov    rdi,QWORD PTR [r15+0x80]
    0x20bc6cf: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20bc6d4: mov    rdi,rax
    0x20bc6d7: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x20bc6dc: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20bc6e1: mov    rdi,rax
    0x20bc6e4: call   1f089d0 <GameCore::Player::Manager::GetAliveMinors() const@plt>
    0x20bc6e9: mov    r14,rax
    0x20bc6ec: mov    ebx,DWORD PTR [r15+0xd0]
    0x20bc6f3: jmp    20bc711
    0x20bc6f5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20bc700: mov    ebx,DWORD PTR [r15+0xd0]
    0x20bc707: add    ebx,0x1
    0x20bc70a: mov    DWORD PTR [r15+0xd0],ebx
    0x20bc711: mov    rdi,r14
    0x20bc714: call   1ec37e0 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x20bc719: cmp    ebx,eax
    0x20bc71b: jae    20bc74b
    0x20bc71d: mov    esi,DWORD PTR [r15+0xd0]
    0x20bc724: mov    rdi,r14
    0x20bc727: call   1f220a0 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::operator[](unsigned int) const@plt>
    0x20bc72c: mov    rbx,QWORD PTR [rax]
    0x20bc72f: mov    rdi,rbx
    0x20bc732: call   1fb6350 <GameCore::Player::Instance::IsAlive() const@plt>
    0x20bc737: test   al,al
    0x20bc739: je     20bc700
    0x20bc73b: mov    rdi,rbx
    0x20bc73e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20bc743: mov    DWORD PTR [r15+0x40],eax
    0x20bc747: mov    al,0x1
    0x20bc749: jmp    20bc74d
    0x20bc74b: xor    eax,eax
    0x20bc74d: pop    rbx
    0x20bc74e: pop    r14
    0x20bc750: pop    r15
    0x20bc752: ret
    */
    xp2::unimplemented(0x20bc6c0);
}

// XP2 pending 0x20bc760
void MinorPlayersAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc760: mov    DWORD PTR [rsi+0x40],0xffffffff
    0x20bc767: ret
    */
    xp2::unimplemented(0x20bc760);
}

} // namespace xp2::GameCore::AI
