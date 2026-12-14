#include "xp2/GameCore/AI/AllCitiesAnalyzer.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20bb910
void AllCitiesAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bb910: mov    QWORD PTR [rsi+0x70],0x0
    0x20bb918: mov    BYTE PTR [rsi+0xcc],0x0
    0x20bb91f: cmp    QWORD PTR [rsi+0x80],0x0
    0x20bb927: je     20bb933
    0x20bb929: mov    DWORD PTR [rsi+0xd0],0x0
    0x20bb933: ret
    */
    xp2::unimplemented(0x20bb910);
}

// XP2 pending 0x20bb940
bool AllCitiesAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bb940: push   rbp
    0x20bb941: push   r15
    0x20bb943: push   r14
    0x20bb945: push   rbx
    0x20bb946: push   rax
    0x20bb947: mov    rbx,rsi
    0x20bb94a: mov    rdi,QWORD PTR [rbx+0x80]
    0x20bb951: test   rdi,rdi
    0x20bb954: je     20bb9e6
    0x20bb95a: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20bb95f: mov    rdi,rax
    0x20bb962: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x20bb967: mov    r14,rax
    0x20bb96a: mov    ebp,DWORD PTR [rbx+0xd0]
    0x20bb970: mov    rdi,r14
    0x20bb973: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x20bb978: mov    rdi,rax
    0x20bb97b: call   1f93a60 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20bb980: cmp    ebp,eax
    0x20bb982: jge    20bb9e6
    0x20bb984: mov    r15,rsp
    0x20bb987: nop    WORD PTR [rax+rax*1+0x0]
    0x20bb990: mov    rdi,r14
    0x20bb993: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x20bb998: movsxd rsi,DWORD PTR [rbx+0xd0]
    0x20bb99f: lea    ecx,[rsi+0x1]
    0x20bb9a2: mov    DWORD PTR [rbx+0xd0],ecx
    0x20bb9a8: mov    rdi,rax
    0x20bb9ab: call   1f725a0 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x20bb9b0: mov    rdi,r15
    0x20bb9b3: mov    rsi,rax
    0x20bb9b6: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x20bb9bb: mov    rdi,r15
    0x20bb9be: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x20bb9c3: mov    QWORD PTR [rbx+0x70],rax
    0x20bb9c7: test   rax,rax
    0x20bb9ca: jne    20bb9f3
    0x20bb9cc: mov    ebp,DWORD PTR [rbx+0xd0]
    0x20bb9d2: mov    rdi,r14
    0x20bb9d5: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x20bb9da: mov    rdi,rax
    0x20bb9dd: call   1f93a60 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20bb9e2: cmp    ebp,eax
    0x20bb9e4: jl     20bb990
    0x20bb9e6: xor    eax,eax
    0x20bb9e8: add    rsp,0x8
    0x20bb9ec: pop    rbx
    0x20bb9ed: pop    r14
    0x20bb9ef: pop    r15
    0x20bb9f1: pop    rbp
    0x20bb9f2: ret
    0x20bb9f3: mov    al,0x1
    0x20bb9f5: jmp    20bb9e8
    */
    xp2::unimplemented(0x20bb940);
}

// XP2 pending 0x20bba00
void AllCitiesAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bba00: mov    QWORD PTR [rsi+0x70],0x0
    0x20bba08: ret
    */
    xp2::unimplemented(0x20bba00);
}

} // namespace xp2::GameCore::AI
