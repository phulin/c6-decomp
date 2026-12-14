#include "xp2/GameCore/AI/ResearchAgreementEvaluator.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x208a590
GameCore::FixedPoint ResearchAgreementEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x208a590: push   r15
    0x208a592: push   r14
    0x208a594: push   r13
    0x208a596: push   r12
    0x208a598: push   rbx
    0x208a599: sub    rsp,0x20
    0x208a59d: mov    r14,rcx
    0x208a5a0: mov    r15,rdx
    0x208a5a3: mov    rbx,rdi
    0x208a5a6: mov    r13,QWORD PTR [rip+0x1a88fbb]        # 3b13568 <GameCore::AI::INDEX_DIPLOACTION_RESEARCH_AGREEMENT-0xed448>
    0x208a5ad: mov    r8d,DWORD PTR [r13+0x0]
    0x208a5b1: call   1ec45b0 <GameCore::AI::DiploActions::GetActionCost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x208a5b6: mov    r8d,DWORD PTR [r13+0x0]
    0x208a5ba: mov    DWORD PTR [rsp],0x0
    0x208a5c1: lea    r12,[rsp+0x18]
    0x208a5c6: mov    r9d,0x2
    0x208a5cc: mov    rdi,r12
    0x208a5cf: mov    rdx,r15
    0x208a5d2: mov    rcx,r14
    0x208a5d5: call   1f46f80 <GameCore::AI::DiploActions::GetThreatValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x208a5da: mov    rdi,rbx
    0x208a5dd: mov    rsi,r12
    0x208a5e0: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x208a5e5: mov    r8d,DWORD PTR [r13+0x0]
    0x208a5e9: mov    DWORD PTR [rsp],0x1
    0x208a5f0: lea    r12,[rsp+0x10]
    0x208a5f5: mov    r9d,0x1
    0x208a5fb: mov    rdi,r12
    0x208a5fe: mov    rdx,r15
    0x208a601: mov    rcx,r14
    0x208a604: call   1f866a0 <GameCore::AI::DiploActions::GetTrustValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x208a609: mov    rdi,rbx
    0x208a60c: mov    rsi,r12
    0x208a60f: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x208a614: mov    rax,rbx
    0x208a617: add    rsp,0x20
    0x208a61b: pop    rbx
    0x208a61c: pop    r12
    0x208a61e: pop    r13
    0x208a620: pop    r14
    0x208a622: pop    r15
    0x208a624: ret
    */
    xp2::unimplemented(0x208a590);
}

// XP2 pending 0x208a630
GameCore::FixedPoint ResearchAgreementEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x208a630: push   r15
    0x208a632: push   r14
    0x208a634: push   r13
    0x208a636: push   r12
    0x208a638: push   rbx
    0x208a639: sub    rsp,0x20
    0x208a63d: mov    r14,rcx
    0x208a640: mov    r15,rdx
    0x208a643: mov    rbx,rdi
    0x208a646: mov    r13,QWORD PTR [rip+0x1a88f1b]        # 3b13568 <GameCore::AI::INDEX_DIPLOACTION_RESEARCH_AGREEMENT-0xed448>
    0x208a64d: mov    r8d,DWORD PTR [r13+0x0]
    0x208a651: call   1f69890 <GameCore::AI::DiploActions::GetActionWorth(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x208a656: mov    r8d,DWORD PTR [r13+0x0]
    0x208a65a: mov    DWORD PTR [rsp],0x0
    0x208a661: lea    r12,[rsp+0x18]
    0x208a666: mov    r9d,0x2
    0x208a66c: mov    rdi,r12
    0x208a66f: mov    rdx,r15
    0x208a672: mov    rcx,r14
    0x208a675: call   1f46f80 <GameCore::AI::DiploActions::GetThreatValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x208a67a: mov    rdi,rbx
    0x208a67d: mov    rsi,r12
    0x208a680: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x208a685: mov    r8d,DWORD PTR [r13+0x0]
    0x208a689: mov    DWORD PTR [rsp],0x1
    0x208a690: lea    r12,[rsp+0x10]
    0x208a695: mov    r9d,0x1
    0x208a69b: mov    rdi,r12
    0x208a69e: mov    rdx,r15
    0x208a6a1: mov    rcx,r14
    0x208a6a4: call   1f866a0 <GameCore::AI::DiploActions::GetTrustValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x208a6a9: mov    rdi,rbx
    0x208a6ac: mov    rsi,r12
    0x208a6af: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x208a6b4: mov    rax,rbx
    0x208a6b7: add    rsp,0x20
    0x208a6bb: pop    rbx
    0x208a6bc: pop    r12
    0x208a6be: pop    r13
    0x208a6c0: pop    r14
    0x208a6c2: pop    r15
    0x208a6c4: ret
    */
    xp2::unimplemented(0x208a630);
}

// XP2 pending 0x208a6d0
bool ResearchAgreementEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    /* XP2 assembly
    0x208a6d0: xor    eax,eax
    0x208a6d2: ret
    */
    xp2::unimplemented(0x208a6d0);
}

// XP2 pending 0x208a6e0
void ResearchAgreementEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x208a6e0: ret
    */
    xp2::unimplemented(0x208a6e0);
}

// XP2 pending 0x208a6f0
GameCore::FixedPoint ResearchAgreementEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, unsigned int & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x208a6f0: push   rbp
    0x208a6f1: push   r15
    0x208a6f3: push   r14
    0x208a6f5: push   r13
    0x208a6f7: push   r12
    0x208a6f9: push   rbx
    0x208a6fa: sub    rsp,0x18
    0x208a6fe: mov    r13d,r9d
    0x208a701: mov    r15,rcx
    0x208a704: mov    r12,rdx
    0x208a707: mov    rbx,rsi
    0x208a70a: mov    r14,rdi
    0x208a70d: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x208a712: mov    esi,DWORD PTR [r15]
    0x208a715: mov    rdi,rax
    0x208a718: call   1f4e920 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::Find(unsigned int) const@plt>
    0x208a71d: test   rax,rax
    0x208a720: je     208a73e
    0x208a722: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x208a727: mov    esi,DWORD PTR [r15]
    0x208a72a: mov    rdi,rax
    0x208a72d: call   1f4e920 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::Find(unsigned int) const@plt>
    0x208a732: mov    rdi,rax
    0x208a735: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x208a73a: mov    ebp,eax
    0x208a73c: jmp    208a743
    0x208a73e: mov    ebp,0xffffffff
    0x208a743: mov    rdi,rbx
    0x208a746: cmp    r13d,0x1
    0x208a74a: jne    208a7a7
    0x208a74c: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x208a751: mov    rdi,r14
    0x208a754: mov    rsi,rbx
    0x208a757: mov    rdx,r12
    0x208a75a: mov    rcx,rax
    0x208a75d: call   1fb94a8 <GameCore::AI::ResearchAgreementEvaluator::Cost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)@plt>
    0x208a762: cmp    ebp,0xffffffff
    0x208a765: je     208a802
    0x208a76b: mov    rdi,rbx
    0x208a76e: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x208a773: mov    rdi,rax
    0x208a776: mov    esi,ebp
    0x208a778: call   1fb8ef0 <GameCore::Player::Techs::CanResearch(GameCore::TechTypes) const@plt>
    0x208a77d: test   al,al
    0x208a77f: jne    208a894
    0x208a785: lea    rbx,[rsp+0x8]
    0x208a78a: mov    esi,0x32
    0x208a78f: mov    rdi,rbx
    0x208a792: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208a797: mov    rdi,r14
    0x208a79a: mov    rsi,rbx
    0x208a79d: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x208a7a2: jmp    208a894
    0x208a7a7: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x208a7ac: lea    rdi,[rsp+0x8]
    0x208a7b1: mov    rsi,rbx
    0x208a7b4: mov    rdx,r12
    0x208a7b7: mov    rcx,rax
    0x208a7ba: call   1fb9058 <GameCore::AI::ResearchAgreementEvaluator::Desirability(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)@plt>
    0x208a7bf: cmp    ebp,0xffffffff
    0x208a7c2: je     208a823
    0x208a7c4: mov    rdi,rbx
    0x208a7c7: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x208a7cc: mov    rdi,rax
    0x208a7cf: mov    esi,ebp
    0x208a7d1: call   1fb8ef0 <GameCore::Player::Techs::CanResearch(GameCore::TechTypes) const@plt>
    0x208a7d6: test   al,al
    0x208a7d8: jne    208a887
    0x208a7de: lea    rbx,[rsp+0x10]
    0x208a7e3: mov    esi,0x32
    0x208a7e8: mov    rdi,rbx
    0x208a7eb: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208a7f0: lea    rdi,[rsp+0x8]
    0x208a7f5: mov    rsi,rbx
    0x208a7f8: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x208a7fd: jmp    208a887
    0x208a802: mov    rsi,QWORD PTR [rip+0x1a81b7f]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x208a809: lea    rbx,[rsp+0x8]
    0x208a80e: mov    rdi,rbx
    0x208a811: call   1e27920 <FixedPointT<8u>::operator-() const@plt>
    0x208a816: mov    rdi,r14
    0x208a819: mov    rsi,rbx
    0x208a81c: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x208a821: jmp    208a894
    0x208a823: mov    rdi,rbx
    0x208a826: call   1efb6e0 <GameCore::Player::Instance::GetResearchAI() const@plt>
    0x208a82b: mov    rbp,rax
    0x208a82e: mov    rdi,r12
    0x208a831: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208a836: mov    rdi,rbp
    0x208a839: mov    esi,eax
    0x208a83b: call   1e09370 <GameCore::AI::Research::GetBestResearchAgreementTech(GameCore::PlayerTypes) const@plt>
    0x208a840: mov    ebp,eax
    0x208a842: cmp    ebp,0xffffffff
    0x208a845: je     208a887
    0x208a847: mov    DWORD PTR [r15],ebp
    0x208a84a: mov    rdi,rbx
    0x208a84d: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x208a852: mov    rdi,rax
    0x208a855: mov    esi,ebp
    0x208a857: call   1fb8ef0 <GameCore::Player::Techs::CanResearch(GameCore::TechTypes) const@plt>
    0x208a85c: xor    ecx,ecx
    0x208a85e: test   al,al
    0x208a860: mov    esi,0x32
    0x208a865: cmove  esi,ecx
    0x208a868: lea    rbx,[rsp+0x10]
    0x208a86d: mov    rdi,rbx
    0x208a870: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208a875: lea    rsi,[rsp+0x8]
    0x208a87a: mov    rdi,r14
    0x208a87d: mov    rdx,rbx
    0x208a880: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x208a885: jmp    208a894
    0x208a887: lea    rsi,[rsp+0x8]
    0x208a88c: mov    rdi,r14
    0x208a88f: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x208a894: mov    rax,r14
    0x208a897: add    rsp,0x18
    0x208a89b: pop    rbx
    0x208a89c: pop    r12
    0x208a89e: pop    r13
    0x208a8a0: pop    r14
    0x208a8a2: pop    r15
    0x208a8a4: pop    rbp
    0x208a8a5: ret
    */
    xp2::unimplemented(0x208a6f0);
}

// XP2 pending 0x2092310
void ResearchAgreementEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    /* XP2 assembly
    0x2092310: ret
    */
    xp2::unimplemented(0x2092310);
}

} // namespace xp2::GameCore::AI
