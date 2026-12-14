#include "xp2/GameCore/AI/MajorPlayersAnalyzer.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20bc5f0
void MajorPlayersAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc5f0: mov    DWORD PTR [rsi+0xd0],0x0
    0x20bc5fa: ret
    */
    xp2::unimplemented(0x20bc5f0);
}

// XP2 pending 0x20bc600
bool MajorPlayersAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc600: push   r15
    0x20bc602: push   r14
    0x20bc604: push   rbx
    0x20bc605: mov    r15,rsi
    0x20bc608: mov    rdi,QWORD PTR [r15+0x80]
    0x20bc60f: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20bc614: mov    rdi,rax
    0x20bc617: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x20bc61c: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20bc621: mov    rbx,rax
    0x20bc624: mov    rdi,rbx
    0x20bc627: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x20bc62c: mov    r14,rax
    0x20bc62f: mov    rdi,rbx
    0x20bc632: call   1f089d0 <GameCore::Player::Manager::GetAliveMinors() const@plt>
    0x20bc637: mov    ebx,DWORD PTR [r15+0xd0]
    0x20bc63e: jmp    20bc651
    0x20bc640: mov    ebx,DWORD PTR [r15+0xd0]
    0x20bc647: add    ebx,0x1
    0x20bc64a: mov    DWORD PTR [r15+0xd0],ebx
    0x20bc651: mov    rdi,r14
    0x20bc654: call   1ec37e0 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x20bc659: cmp    ebx,eax
    0x20bc65b: jae    20bc693
    0x20bc65d: mov    esi,DWORD PTR [r15+0xd0]
    0x20bc664: mov    rdi,r14
    0x20bc667: call   1f220a0 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::operator[](unsigned int) const@plt>
    0x20bc66c: mov    rbx,QWORD PTR [rax]
    0x20bc66f: mov    rdi,rbx
    0x20bc672: call   1fb6350 <GameCore::Player::Instance::IsAlive() const@plt>
    0x20bc677: test   al,al
    0x20bc679: je     20bc640
    0x20bc67b: mov    rdi,rbx
    0x20bc67e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20bc683: mov    DWORD PTR [r15+0x40],eax
    0x20bc687: add    DWORD PTR [r15+0xd0],0x1
    0x20bc68f: mov    al,0x1
    0x20bc691: jmp    20bc695
    0x20bc693: xor    eax,eax
    0x20bc695: pop    rbx
    0x20bc696: pop    r14
    0x20bc698: pop    r15
    0x20bc69a: ret
    */
    xp2::unimplemented(0x20bc600);
}

// XP2 pending 0x20bc6a0
void MajorPlayersAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc6a0: mov    DWORD PTR [rsi+0x40],0xffffffff
    0x20bc6a7: ret
    */
    xp2::unimplemented(0x20bc6a0);
}

} // namespace xp2::GameCore::AI
