#include "xp2/GameCore/AI/AllCapitalCitiesAnalyzer.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20bb640
void AllCapitalCitiesAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bb640: mov    QWORD PTR [rsi+0x70],0x0
    0x20bb648: mov    BYTE PTR [rsi+0xcc],0x0
    0x20bb64f: cmp    QWORD PTR [rsi+0x80],0x0
    0x20bb657: je     20bb663
    0x20bb659: mov    DWORD PTR [rsi+0xd0],0x0
    0x20bb663: ret
    */
    xp2::unimplemented(0x20bb640);
}

// XP2 pending 0x20bb670
bool AllCapitalCitiesAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bb670: push   r15
    0x20bb672: push   r14
    0x20bb674: push   r12
    0x20bb676: push   rbx
    0x20bb677: push   rax
    0x20bb678: mov    r12,rsi
    0x20bb67b: mov    rdi,QWORD PTR [r12+0x80]
    0x20bb683: test   rdi,rdi
    0x20bb686: je     20bb726
    0x20bb68c: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20bb691: mov    rdi,rax
    0x20bb694: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x20bb699: mov    r14,rax
    0x20bb69c: mov    ebx,DWORD PTR [r12+0xd0]
    0x20bb6a4: mov    rdi,r14
    0x20bb6a7: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x20bb6ac: mov    rdi,rax
    0x20bb6af: call   1f93a60 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20bb6b4: cmp    ebx,eax
    0x20bb6b6: jge    20bb726
    0x20bb6b8: mov    r15,rsp
    0x20bb6bb: nop    DWORD PTR [rax+rax*1+0x0]
    0x20bb6c0: mov    rdi,r14
    0x20bb6c3: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x20bb6c8: movsxd rsi,DWORD PTR [r12+0xd0]
    0x20bb6d0: lea    ecx,[rsi+0x1]
    0x20bb6d3: mov    DWORD PTR [r12+0xd0],ecx
    0x20bb6db: mov    rdi,rax
    0x20bb6de: call   1f725a0 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x20bb6e3: mov    rdi,r15
    0x20bb6e6: mov    rsi,rax
    0x20bb6e9: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x20bb6ee: mov    rdi,r15
    0x20bb6f1: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x20bb6f6: mov    rbx,rax
    0x20bb6f9: test   rbx,rbx
    0x20bb6fc: je     20bb70a
    0x20bb6fe: mov    rdi,rbx
    0x20bb701: call   1ef4ec0 <GameCore::City::Instance::IsCapital() const@plt>
    0x20bb706: test   al,al
    0x20bb708: jne    20bb734
    0x20bb70a: mov    ebx,DWORD PTR [r12+0xd0]
    0x20bb712: mov    rdi,r14
    0x20bb715: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x20bb71a: mov    rdi,rax
    0x20bb71d: call   1f93a60 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20bb722: cmp    ebx,eax
    0x20bb724: jl     20bb6c0
    0x20bb726: xor    eax,eax
    0x20bb728: add    rsp,0x8
    0x20bb72c: pop    rbx
    0x20bb72d: pop    r12
    0x20bb72f: pop    r14
    0x20bb731: pop    r15
    0x20bb733: ret
    0x20bb734: mov    QWORD PTR [r12+0x70],rbx
    0x20bb739: mov    al,0x1
    0x20bb73b: jmp    20bb728
    */
    xp2::unimplemented(0x20bb670);
}

// XP2 pending 0x20bb740
void AllCapitalCitiesAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bb740: mov    QWORD PTR [rsi+0x70],0x0
    0x20bb748: ret
    */
    xp2::unimplemented(0x20bb740);
}

} // namespace xp2::GameCore::AI
