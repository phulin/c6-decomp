#include "xp2/GameCore/AI/MajorMinorPlayersAnalyzer.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20bc4e0
void MajorMinorPlayersAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc4e0: mov    DWORD PTR [rsi+0xd0],0x0
    0x20bc4ea: ret
    */
    xp2::unimplemented(0x20bc4e0);
}

// XP2 pending 0x20bc4f0
bool MajorMinorPlayersAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc4f0: push   rbp
    0x20bc4f1: push   r15
    0x20bc4f3: push   r14
    0x20bc4f5: push   r13
    0x20bc4f7: push   r12
    0x20bc4f9: push   rbx
    0x20bc4fa: push   rax
    0x20bc4fb: mov    r13,rsi
    0x20bc4fe: mov    rdi,QWORD PTR [r13+0x80]
    0x20bc505: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20bc50a: mov    rdi,rax
    0x20bc50d: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x20bc512: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20bc517: mov    rbp,rax
    0x20bc51a: mov    rdi,rbp
    0x20bc51d: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x20bc522: mov    r14,rax
    0x20bc525: mov    rdi,rbp
    0x20bc528: call   1f089d0 <GameCore::Player::Manager::GetAliveMinors() const@plt>
    0x20bc52d: mov    r15,rax
    0x20bc530: mov    r12d,DWORD PTR [r13+0xd0]
    0x20bc537: mov    rdi,r14
    0x20bc53a: call   1ec37e0 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x20bc53f: mov    ebp,eax
    0x20bc541: mov    rdi,r15
    0x20bc544: call   1ec37e0 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x20bc549: add    eax,ebp
    0x20bc54b: cmp    r12d,eax
    0x20bc54e: jae    20bc5b6
    0x20bc550: mov    ebx,DWORD PTR [r13+0xd0]
    0x20bc557: mov    rdi,r14
    0x20bc55a: call   1ec37e0 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x20bc55f: mov    ebp,DWORD PTR [r13+0xd0]
    0x20bc566: mov    rdi,r14
    0x20bc569: cmp    ebx,eax
    0x20bc56b: jb     20bc577
    0x20bc56d: call   1ec37e0 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x20bc572: sub    ebp,eax
    0x20bc574: mov    rdi,r15
    0x20bc577: mov    esi,ebp
    0x20bc579: call   1f220a0 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::operator[](unsigned int) const@plt>
    0x20bc57e: mov    rbp,QWORD PTR [rax]
    0x20bc581: mov    rdi,rbp
    0x20bc584: call   1fb6350 <GameCore::Player::Instance::IsAlive() const@plt>
    0x20bc589: test   al,al
    0x20bc58b: jne    20bc5ba
    0x20bc58d: mov    ebx,DWORD PTR [r13+0xd0]
    0x20bc594: add    ebx,0x1
    0x20bc597: mov    DWORD PTR [r13+0xd0],ebx
    0x20bc59e: mov    rdi,r14
    0x20bc5a1: call   1ec37e0 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x20bc5a6: mov    ebp,eax
    0x20bc5a8: mov    rdi,r15
    0x20bc5ab: call   1ec37e0 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x20bc5b0: add    eax,ebp
    0x20bc5b2: cmp    ebx,eax
    0x20bc5b4: jb     20bc550
    0x20bc5b6: xor    eax,eax
    0x20bc5b8: jmp    20bc5c3
    0x20bc5ba: mov    QWORD PTR [r13+0x80],rbp
    0x20bc5c1: mov    al,0x1
    0x20bc5c3: add    rsp,0x8
    0x20bc5c7: pop    rbx
    0x20bc5c8: pop    r12
    0x20bc5ca: pop    r13
    0x20bc5cc: pop    r14
    0x20bc5ce: pop    r15
    0x20bc5d0: pop    rbp
    0x20bc5d1: ret
    */
    xp2::unimplemented(0x20bc4f0);
}

// XP2 pending 0x20bc5e0
void MajorMinorPlayersAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc5e0: mov    QWORD PTR [rsi+0x80],0x0
    0x20bc5eb: ret
    */
    xp2::unimplemented(0x20bc5e0);
}

} // namespace xp2::GameCore::AI
