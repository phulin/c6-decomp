#include "xp2/GameCore/AI/GovernorAnalyzer.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x2116ad0
GovernorAnalyzer::GovernorAnalyzer() {
    /* XP2 assembly
    0x2116ad0: push   rbx
    0x2116ad1: mov    rbx,rdi
    0x2116ad4: call   1f4b010 <Platform::Job::Job()@plt>
    0x2116ad9: mov    rax,QWORD PTR [rip+0x1a00ff8]        # 3b17ad8 <vtable for GameCore::AI::GovernorAnalyzer+0xfc3f8>
    0x2116ae0: add    rax,0x10
    0x2116ae4: mov    QWORD PTR [rbx],rax
    0x2116ae7: mov    QWORD PTR [rbx+0x28],0x0
    0x2116aef: mov    WORD PTR [rbx+0x38],0x1
    0x2116af5: pop    rbx
    0x2116af6: ret
    */
    xp2::unimplemented(0x2116ad0);
}

// XP2 pending 0x2116b00
void GovernorAnalyzer::Initialize(xp2::Type<"GameCore::GovernorIndexList<GameCore::AI::GovernorAnalysis>"> & analyzers, xp2::Type<"GameCore::GovernorPromotionIndexList<GameCore::AI::GovernorPromotionAnalysis>"> & promotionAnalyzers, bool canUseGovs) {
    /* XP2 assembly
    0x2116b00: mov    QWORD PTR [rdi+0x28],rsi
    0x2116b04: mov    QWORD PTR [rdi+0x30],rdx
    0x2116b08: mov    BYTE PTR [rdi+0x38],cl
    0x2116b0b: ret
    */
    xp2::unimplemented(0x2116b00);
}

// XP2 pending 0x2116b10
void GovernorAnalyzer::Execute(const uint32_t nThreadID) {
    /* XP2 assembly
    0x2116b10: push   r15
    0x2116b12: push   r14
    0x2116b14: push   rbx
    0x2116b15: mov    r14,rdi
    0x2116b18: mov    rdi,QWORD PTR [r14+0x28]
    0x2116b1c: test   rdi,rdi
    0x2116b1f: je     2116ba1
    0x2116b25: cmp    BYTE PTR [r14+0x38],0x0
    0x2116b2a: je     2116ba1
    0x2116b2c: call   1e2e7a0 <GameCore::IndexList<GameCore::AI::GovernorAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>, &GameCore::Definitions::GetGovernorDefinitions, void>::edit()@plt>
    0x2116b31: mov    r15,rax
    0x2116b34: mov    rdi,r15
    0x2116b37: call   1eb5000 <Types::Vector<GameCore::AI::GovernorAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2116b3c: mov    rbx,rax
    0x2116b3f: mov    rdi,r15
    0x2116b42: call   1eca9f0 <Types::Vector<GameCore::AI::GovernorAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2116b47: mov    r15,rax
    0x2116b4a: cmp    rbx,r15
    0x2116b4d: je     2116b61
    0x2116b4f: nop
    0x2116b50: mov    rdi,rbx
    0x2116b53: call   1ee9690 <GameCore::AI::GovernorAnalysis::Evaluate()@plt>
    0x2116b58: add    rbx,0x40
    0x2116b5c: cmp    r15,rbx
    0x2116b5f: jne    2116b50
    0x2116b61: mov    rdi,QWORD PTR [r14+0x30]
    0x2116b65: call   1f1d410 <GameCore::IndexList<GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void>::edit()@plt>
    0x2116b6a: mov    r15,rax
    0x2116b6d: mov    rdi,r15
    0x2116b70: call   1e0dd20 <Types::Vector<GameCore::AI::GovernorPromotionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2116b75: mov    rbx,rax
    0x2116b78: mov    rdi,r15
    0x2116b7b: call   1f28120 <Types::Vector<GameCore::AI::GovernorPromotionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2116b80: mov    r15,rax
    0x2116b83: cmp    rbx,r15
    0x2116b86: je     2116ba1
    0x2116b88: nop    DWORD PTR [rax+rax*1+0x0]
    0x2116b90: mov    rdi,rbx
    0x2116b93: call   1f15060 <GameCore::AI::GovernorPromotionAnalysis::Evaluate()@plt>
    0x2116b98: add    rbx,0x38
    0x2116b9c: cmp    r15,rbx
    0x2116b9f: jne    2116b90
    0x2116ba1: mov    BYTE PTR [r14+0x39],0x1
    0x2116ba6: pop    rbx
    0x2116ba7: pop    r14
    0x2116ba9: pop    r15
    0x2116bab: ret
    */
    xp2::unimplemented(0x2116b10);
}

// XP2 pending 0x2119530
GovernorAnalyzer::~GovernorAnalyzer() {
    /* XP2 assembly
    0x2119530: push   rbx
    0x2119531: mov    rbx,rdi
    0x2119534: call   1e147b0 <Platform::Job::~Job()@plt>
    0x2119539: mov    rdi,rbx
    0x211953c: pop    rbx
    0x211953d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2119530);
}

// XP2 pending 0x211dd70
void GovernorAnalyzer::ResetTurn() {
    /* XP2 assembly
    0x211dd70: mov    BYTE PTR [rdi+0x39],0x0
    0x211dd74: ret
    */
    xp2::unimplemented(0x211dd70);
}

} // namespace xp2::GameCore::AI
