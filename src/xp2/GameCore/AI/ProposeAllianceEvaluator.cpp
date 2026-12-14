#include "xp2/GameCore/AI/ProposeAllianceEvaluator.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x2089960
GameCore::FixedPoint ProposeAllianceEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo, GameCore::AllianceTypes allianceType) {
    /* XP2 assembly
    0x2089960: push   rbp
    0x2089961: push   r15
    0x2089963: push   r14
    0x2089965: push   r13
    0x2089967: push   r12
    0x2089969: push   rbx
    0x208996a: sub    rsp,0x38
    0x208996e: mov    r13d,r8d
    0x2089971: mov    r15,rcx
    0x2089974: mov    rbp,rdx
    0x2089977: mov    rbx,rsi
    0x208997a: mov    r12,rdi
    0x208997d: lea    rdi,[rsp+0x10]
    0x2089982: xor    esi,esi
    0x2089984: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2089989: mov    rdi,r15
    0x208998c: mov    esi,r13d
    0x208998f: call   1ef8730 <GameCore::AI::Diplomatic::GetAllianceDesirability(GameCore::AllianceTypes) const@plt>
    0x2089994: cmp    eax,0x1
    0x2089997: jne    20899a8
    0x2089999: xor    esi,esi
    0x208999b: mov    rdi,r12
    0x208999e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20899a3: jmp    2089b78
    0x20899a8: mov    QWORD PTR [rsp+0x30],rbp
    0x20899ad: cmp    r13d,0xffffffff
    0x20899b1: je     2089b6b
    0x20899b7: call   1e39020 <GameCore::Definitions::GetAllianceDefinitions()@plt>
    0x20899bc: mov    rdi,rax
    0x20899bf: mov    esi,r13d
    0x20899c2: call   1fa2080 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::At(unsigned int) const@plt>
    0x20899c7: test   rax,rax
    0x20899ca: je     2089b6b
    0x20899d0: mov    rdi,rax
    0x20899d3: call   1f88cc0 <GameCore::Definition::Alliance::GetActionCollection() const@plt>
    0x20899d8: mov    r14,rax
    0x20899db: mov    rdi,r14
    0x20899de: call   1e87450 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticAction>::begin() const@plt>
    0x20899e3: mov    rbp,rax
    0x20899e6: mov    rdi,r14
    0x20899e9: call   1ea8c50 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticAction>::end() const@plt>
    0x20899ee: cmp    rbp,rax
    0x20899f1: je     2089b6b
    0x20899f7: mov    rdi,QWORD PTR [rbp+0x0]
    0x20899fb: call   1f55530 <GameCore::Definition::DiplomaticAction::GetCollectionIndex() const@plt>
    0x2089a00: cmp    eax,0xffffffff
    0x2089a03: je     2089b6b
    0x2089a09: lea    rbp,[rsp+0x18]
    0x2089a0e: mov    rdi,rbp
    0x2089a11: mov    rsi,rbx
    0x2089a14: mov    r14,QWORD PTR [rsp+0x30]
    0x2089a19: mov    rdx,r14
    0x2089a1c: mov    rcx,r15
    0x2089a1f: mov    r8d,eax
    0x2089a22: call   1ec45b0 <GameCore::AI::DiploActions::GetActionCost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x2089a27: lea    rdi,[rsp+0x10]
    0x2089a2c: mov    rsi,rbp
    0x2089a2f: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2089a34: mov    rdi,r15
    0x2089a37: mov    r15,rbx
    0x2089a3a: call   1e08e50 <GameCore::AI::Diplomatic::GetDiploActionEvaluators() const@plt>
    0x2089a3f: mov    rbx,rax
    0x2089a42: mov    rdi,r14
    0x2089a45: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2089a4a: mov    rdi,rbx
    0x2089a4d: mov    esi,eax
    0x2089a4f: call   1e00e80 <GameCore::AI::ActionEvalVector::operator[](int) const@plt>
    0x2089a54: lea    rbx,[rsp+0x18]
    0x2089a59: mov    rdi,rbx
    0x2089a5c: mov    rsi,rax
    0x2089a5f: call   1fad500 <GameCore::AI::DiplomaticActionHandler::GetAllianceValue() const@plt>
    0x2089a64: lea    rdi,[rsp+0x10]
    0x2089a69: mov    rsi,rbx
    0x2089a6c: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x2089a71: mov    rdi,r15
    0x2089a74: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2089a79: mov    rbx,rax
    0x2089a7c: mov    rdi,r14
    0x2089a7f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2089a84: lea    esi,[rax-0x1]
    0x2089a87: mov    rdi,rbx
    0x2089a8a: call   1e1cb80 <GameCore::Player::Diplomacy::GetAllianceLevelWithPlayer(GameCore::PlayerTypes) const@plt>
    0x2089a8f: mov    ebx,eax
    0x2089a91: test   ebx,ebx
    0x2089a93: js     2089b8a
    0x2089a99: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2089a9e: mov    rdi,rax
    0x2089aa1: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2089aa6: add    ebx,0xffffffff
    0x2089aa9: mov    rdi,rax
    0x2089aac: mov    esi,ebx
    0x2089aae: call   1e6e180 <GameCore::AI::GlobalAi::GetAllianceModifierAnalyzers(int) const@plt>
    0x2089ab3: mov    rbx,rax
    0x2089ab6: mov    rdi,r15
    0x2089ab9: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x2089abe: lea    rbp,[rsp+0x18]
    0x2089ac3: mov    rdi,rbp
    0x2089ac6: mov    rsi,rax
    0x2089ac9: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x2089ace: lea    rdi,[rsp+0x20]
    0x2089ad3: mov    rsi,rbp
    0x2089ad6: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2089adb: mov    rdi,r14
    0x2089ade: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2089ae3: mov    ebp,eax
    0x2089ae5: movsxd rsi,r13d
    0x2089ae8: mov    rdi,rbx
    0x2089aeb: call   1f72c80 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x2089af0: mov    QWORD PTR [rsp],rax
    0x2089af4: lea    rbx,[rsp+0x28]
    0x2089af9: xor    ecx,ecx
    0x2089afb: mov    rdi,rbx
    0x2089afe: mov    esi,r13d
    0x2089b01: lea    rdx,[rsp+0x20]
    0x2089b06: mov    r8,r15
    0x2089b09: mov    r9d,ebp
    0x2089b0c: call   1e14710 <GameCore::AI::ValueManager::AllianceBenefits(GameCore::AllianceTypes, FixedPointT<8u>, int, GameCore::Player::Instance const&, GameCore::PlayerTypes, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x2089b11: lea    rdi,[rsp+0x10]
    0x2089b16: mov    rsi,rbx
    0x2089b19: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x2089b1e: call   1e8ff20 <GameCore::Game::SecretSocietyManager::Get()@plt>
    0x2089b23: mov    rbx,rax
    0x2089b26: mov    rdi,r15
    0x2089b29: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2089b2e: mov    ebp,eax
    0x2089b30: mov    rdi,r14
    0x2089b33: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2089b38: mov    rdi,rbx
    0x2089b3b: mov    esi,ebp
    0x2089b3d: mov    edx,eax
    0x2089b3f: call   1eb1d60 <GameCore::Game::SecretSocietyManager::AreMembersOfSameSociety(GameCore::PlayerTypes, GameCore::PlayerTypes) const@plt>
    0x2089b44: cmp    eax,0xffffffff
    0x2089b47: je     2089b6b
    0x2089b49: lea    rbx,[rsp+0x28]
    0x2089b4e: movss  xmm0,DWORD PTR [rip+0xd727fe]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x2089b56: mov    rdi,rbx
    0x2089b59: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x2089b5e: lea    rdi,[rsp+0x10]
    0x2089b63: mov    rsi,rbx
    0x2089b66: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x2089b6b: lea    rsi,[rsp+0x10]
    0x2089b70: mov    rdi,r12
    0x2089b73: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2089b78: mov    rax,r12
    0x2089b7b: add    rsp,0x38
    0x2089b7f: pop    rbx
    0x2089b80: pop    r12
    0x2089b82: pop    r13
    0x2089b84: pop    r14
    0x2089b86: pop    r15
    0x2089b88: pop    rbp
    0x2089b89: ret
    0x2089b8a: mov    rsi,QWORD PTR [rip+0x1a827f7]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x2089b91: mov    rdi,r12
    0x2089b94: call   1e27920 <FixedPointT<8u>::operator-() const@plt>
    0x2089b99: jmp    2089b78
    */
    xp2::unimplemented(0x2089960);
}

// XP2 pending 0x2089ba0
GameCore::FixedPoint ProposeAllianceEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo, GameCore::AllianceTypes allianceType) {
    /* XP2 assembly
    0x2089ba0: push   rbp
    0x2089ba1: push   r15
    0x2089ba3: push   r14
    0x2089ba5: push   r13
    0x2089ba7: push   r12
    0x2089ba9: push   rbx
    0x2089baa: sub    rsp,0x38
    0x2089bae: mov    r13d,r8d
    0x2089bb1: mov    r14,rcx
    0x2089bb4: mov    rbx,rdx
    0x2089bb7: mov    rbp,rsi
    0x2089bba: mov    r12,rdi
    0x2089bbd: lea    rdi,[rsp+0x10]
    0x2089bc2: xor    esi,esi
    0x2089bc4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2089bc9: mov    rdi,r14
    0x2089bcc: mov    esi,r13d
    0x2089bcf: call   1ef8730 <GameCore::AI::Diplomatic::GetAllianceDesirability(GameCore::AllianceTypes) const@plt>
    0x2089bd4: cmp    eax,0xffffffff
    0x2089bd7: je     2089daa
    0x2089bdd: mov    QWORD PTR [rsp+0x30],rbx
    0x2089be2: mov    rbx,rbp
    0x2089be5: cmp    r13d,0xffffffff
    0x2089be9: je     2089da3
    0x2089bef: call   1e39020 <GameCore::Definitions::GetAllianceDefinitions()@plt>
    0x2089bf4: mov    rdi,rax
    0x2089bf7: mov    esi,r13d
    0x2089bfa: call   1fa2080 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::At(unsigned int) const@plt>
    0x2089bff: test   rax,rax
    0x2089c02: je     2089da3
    0x2089c08: mov    rdi,rax
    0x2089c0b: call   1f88cc0 <GameCore::Definition::Alliance::GetActionCollection() const@plt>
    0x2089c10: mov    r15,rax
    0x2089c13: mov    rdi,r15
    0x2089c16: call   1e87450 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticAction>::begin() const@plt>
    0x2089c1b: mov    rbp,rax
    0x2089c1e: mov    rdi,r15
    0x2089c21: call   1ea8c50 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticAction>::end() const@plt>
    0x2089c26: cmp    rbp,rax
    0x2089c29: je     2089da3
    0x2089c2f: mov    rdi,QWORD PTR [rbp+0x0]
    0x2089c33: call   1f55530 <GameCore::Definition::DiplomaticAction::GetCollectionIndex() const@plt>
    0x2089c38: cmp    eax,0xffffffff
    0x2089c3b: je     2089da3
    0x2089c41: lea    rbp,[rsp+0x18]
    0x2089c46: mov    rdi,rbp
    0x2089c49: mov    r15,rbx
    0x2089c4c: mov    rsi,r15
    0x2089c4f: mov    rbx,QWORD PTR [rsp+0x30]
    0x2089c54: mov    rdx,rbx
    0x2089c57: mov    rcx,r14
    0x2089c5a: mov    r8d,eax
    0x2089c5d: call   1f69890 <GameCore::AI::DiploActions::GetActionWorth(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x2089c62: lea    rdi,[rsp+0x10]
    0x2089c67: mov    rsi,rbp
    0x2089c6a: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2089c6f: mov    rdi,r14
    0x2089c72: mov    r14,rbx
    0x2089c75: call   1e08e50 <GameCore::AI::Diplomatic::GetDiploActionEvaluators() const@plt>
    0x2089c7a: mov    rbx,rax
    0x2089c7d: mov    rdi,r14
    0x2089c80: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2089c85: mov    rdi,rbx
    0x2089c88: mov    esi,eax
    0x2089c8a: call   1e00e80 <GameCore::AI::ActionEvalVector::operator[](int) const@plt>
    0x2089c8f: lea    rbx,[rsp+0x18]
    0x2089c94: mov    rdi,rbx
    0x2089c97: mov    rsi,rax
    0x2089c9a: call   1fad500 <GameCore::AI::DiplomaticActionHandler::GetAllianceValue() const@plt>
    0x2089c9f: lea    rdi,[rsp+0x10]
    0x2089ca4: mov    rsi,rbx
    0x2089ca7: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2089cac: mov    rdi,r15
    0x2089caf: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2089cb4: mov    rbx,rax
    0x2089cb7: mov    rdi,r14
    0x2089cba: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2089cbf: lea    esi,[rax-0x1]
    0x2089cc2: mov    rdi,rbx
    0x2089cc5: call   1e1cb80 <GameCore::Player::Diplomacy::GetAllianceLevelWithPlayer(GameCore::PlayerTypes) const@plt>
    0x2089cca: mov    ebx,eax
    0x2089ccc: test   ebx,ebx
    0x2089cce: js     2089dcb
    0x2089cd4: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2089cd9: mov    rdi,rax
    0x2089cdc: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2089ce1: add    ebx,0xffffffff
    0x2089ce4: mov    rdi,rax
    0x2089ce7: mov    esi,ebx
    0x2089ce9: call   1e6e180 <GameCore::AI::GlobalAi::GetAllianceModifierAnalyzers(int) const@plt>
    0x2089cee: mov    rbx,rax
    0x2089cf1: mov    rdi,r15
    0x2089cf4: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x2089cf9: lea    rbp,[rsp+0x18]
    0x2089cfe: mov    rdi,rbp
    0x2089d01: mov    rsi,rax
    0x2089d04: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x2089d09: lea    rdi,[rsp+0x20]
    0x2089d0e: mov    rsi,rbp
    0x2089d11: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2089d16: mov    rdi,r14
    0x2089d19: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2089d1e: mov    ebp,eax
    0x2089d20: movsxd rsi,r13d
    0x2089d23: mov    rdi,rbx
    0x2089d26: call   1f72c80 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x2089d2b: mov    QWORD PTR [rsp],rax
    0x2089d2f: lea    rbx,[rsp+0x28]
    0x2089d34: xor    ecx,ecx
    0x2089d36: mov    rdi,rbx
    0x2089d39: mov    esi,r13d
    0x2089d3c: lea    rdx,[rsp+0x20]
    0x2089d41: mov    r8,r15
    0x2089d44: mov    r9d,ebp
    0x2089d47: call   1e14710 <GameCore::AI::ValueManager::AllianceBenefits(GameCore::AllianceTypes, FixedPointT<8u>, int, GameCore::Player::Instance const&, GameCore::PlayerTypes, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x2089d4c: lea    rdi,[rsp+0x10]
    0x2089d51: mov    rsi,rbx
    0x2089d54: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2089d59: call   1e8ff20 <GameCore::Game::SecretSocietyManager::Get()@plt>
    0x2089d5e: mov    rbx,rax
    0x2089d61: mov    rdi,r15
    0x2089d64: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2089d69: mov    ebp,eax
    0x2089d6b: mov    rdi,r14
    0x2089d6e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2089d73: mov    rdi,rbx
    0x2089d76: mov    esi,ebp
    0x2089d78: mov    edx,eax
    0x2089d7a: call   1eb1d60 <GameCore::Game::SecretSocietyManager::AreMembersOfSameSociety(GameCore::PlayerTypes, GameCore::PlayerTypes) const@plt>
    0x2089d7f: cmp    eax,0xffffffff
    0x2089d82: je     2089da3
    0x2089d84: lea    rbx,[rsp+0x28]
    0x2089d89: mov    esi,0x2
    0x2089d8e: mov    rdi,rbx
    0x2089d91: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2089d96: lea    rdi,[rsp+0x10]
    0x2089d9b: mov    rsi,rbx
    0x2089d9e: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x2089da3: lea    rsi,[rsp+0x10]
    0x2089da8: jmp    2089db1
    0x2089daa: mov    rsi,QWORD PTR [rip+0x1a825d7]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x2089db1: mov    rdi,r12
    0x2089db4: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2089db9: mov    rax,r12
    0x2089dbc: add    rsp,0x38
    0x2089dc0: pop    rbx
    0x2089dc1: pop    r12
    0x2089dc3: pop    r13
    0x2089dc5: pop    r14
    0x2089dc7: pop    r15
    0x2089dc9: pop    rbp
    0x2089dca: ret
    0x2089dcb: xor    esi,esi
    0x2089dcd: mov    rdi,r12
    0x2089dd0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2089dd5: jmp    2089db9
    */
    xp2::unimplemented(0x2089ba0);
}

// XP2 pending 0x2089de0
bool ProposeAllianceEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent, bool, GameCore::AllianceTypes allianceType) {
    /* XP2 assembly
    0x2089de0: xor    eax,eax
    0x2089de2: ret
    */
    xp2::unimplemented(0x2089de0);
}

// XP2 pending 0x2089df0
void ProposeAllianceEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent, GameCore::AllianceTypes allianceType) {
    /* XP2 assembly
    0x2089df0: push   rbp
    0x2089df1: push   r15
    0x2089df3: push   r14
    0x2089df5: push   r13
    0x2089df7: push   r12
    0x2089df9: push   rbx
    0x2089dfa: sub    rsp,0x68
    0x2089dfe: mov    r13d,edx
    0x2089e01: mov    r15,rsi
    0x2089e04: mov    rbp,rdi
    0x2089e07: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2089e0c: mov    ebx,eax
    0x2089e0e: mov    rdi,r15
    0x2089e11: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2089e16: xor    edi,edi
    0x2089e18: mov    esi,ebx
    0x2089e1a: mov    edx,eax
    0x2089e1c: call   1f3a520 <GameCore::Diplomacy::Deal::Manager::GetWorkingDeal(GameCore::Diplomacy::Deal::Direction, GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    0x2089e21: mov    r12,rax
    0x2089e24: test   r12,r12
    0x2089e27: je     208a19f
    0x2089e2d: mov    rdi,r12
    0x2089e30: call   1e57eb0 <GameCore::Diplomacy::Deal::Instance::ClearItems()@plt>
    0x2089e35: lea    rdi,[rsp+0x48]
    0x2089e3a: call   1ea9d00 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::vector()@plt>
    0x2089e3f: mov    rdi,rbp
    0x2089e42: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2089e47: mov    ebx,eax
    0x2089e49: mov    rdi,r15
    0x2089e4c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2089e51: lea    r9,[rsp+0x48]
    0x2089e56: mov    ecx,0x8bbf84cc
    0x2089e5b: mov    r8d,0x6932036b
    0x2089e61: mov    rdi,r12
    0x2089e64: mov    esi,ebx
    0x2089e66: mov    edx,eax
    0x2089e68: call   1e93470 <GameCore::Diplomacy::Deal::Manager::GetPossibleDealItems(GameCore::Diplomacy::Deal::Instance const*, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Types, unsigned int, eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>&)@plt>
    0x2089e6d: call   1e39020 <GameCore::Definitions::GetAllianceDefinitions()@plt>
    0x2089e72: mov    rdi,rax
    0x2089e75: mov    esi,r13d
    0x2089e78: call   1fa2080 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::At(unsigned int) const@plt>
    0x2089e7d: test   rax,rax
    0x2089e80: mov    QWORD PTR [rsp+0x8],rbp
    0x2089e85: je     2089ea3
    0x2089e87: call   1e39020 <GameCore::Definitions::GetAllianceDefinitions()@plt>
    0x2089e8c: mov    rdi,rax
    0x2089e8f: mov    esi,r13d
    0x2089e92: call   1fa2080 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::At(unsigned int) const@plt>
    0x2089e97: mov    rdi,rax
    0x2089e9a: call   1f03ca0 <GameCore::Definition::Alliance::GetAllianceTypeHash() const@plt>
    0x2089e9f: mov    ebx,eax
    0x2089ea1: jmp    2089ea8
    0x2089ea3: mov    ebx,0xffffffff
    0x2089ea8: lea    r14,[rsp+0x48]
    0x2089ead: mov    rdi,r14
    0x2089eb0: call   1e8bc90 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::begin()@plt>
    0x2089eb5: mov    rbp,rax
    0x2089eb8: mov    rdi,r14
    0x2089ebb: call   1ed13a0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::end()@plt>
    0x2089ec0: mov    r14,rax
    0x2089ec3: cmp    rbp,r14
    0x2089ec6: je     208a195
    0x2089ecc: nop    DWORD PTR [rax+0x0]
    0x2089ed0: mov    rdi,QWORD PTR [rbp+0x0]
    0x2089ed4: mov    rax,QWORD PTR [rdi]
    0x2089ed7: call   QWORD PTR [rax+0x58]
    0x2089eda: mov    rdi,rax
    0x2089edd: call   1ed79b0 <Data::TypedVariant::operator unsigned int() const@plt>
    0x2089ee2: cmp    eax,ebx
    0x2089ee4: je     2089ef4
    0x2089ee6: add    rbp,0x8
    0x2089eea: cmp    r14,rbp
    0x2089eed: jne    2089ed0
    0x2089eef: jmp    208a195
    0x2089ef4: mov    rdi,r12
    0x2089ef7: mov    rsi,rbp
    0x2089efa: call   1f564a0 <GameCore::Diplomacy::Deal::Instance::AddItem(std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >&)@plt>
    0x2089eff: mov    rbx,rax
    0x2089f02: mov    r14,QWORD PTR [rsp+0x8]
    0x2089f07: mov    rax,QWORD PTR [rbx]
    0x2089f0a: mov    rbp,QWORD PTR [rax+0x60]
    0x2089f0e: lea    rdi,[rsp+0x28]
    0x2089f13: mov    esi,r13d
    0x2089f16: call   1f7a610 <Data::TypedVariant::TypedVariant(int)@plt>
    0x2089f1b: lea    rsi,[rsp+0x28]
    0x2089f20: mov    rdi,rbx
    0x2089f23: call   rbp
    0x2089f25: lea    rdi,[rsp+0x28]
    0x2089f2a: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x2089f2f: mov    rax,QWORD PTR [rbx]
    0x2089f32: mov    esi,0x1
    0x2089f37: mov    rdi,rbx
    0x2089f3a: call   QWORD PTR [rax+0xc8]
    0x2089f40: mov    rdi,r12
    0x2089f43: call   1fae940 <GameCore::Diplomacy::Deal::Instance::Validate()@plt>
    0x2089f48: mov    rdi,r15
    0x2089f4b: call   1f5f8e0 <GameCore::Player::Instance::IsAI() const@plt>
    0x2089f50: test   al,al
    0x2089f52: je     208a0fb
    0x2089f58: call   1e39020 <GameCore::Definitions::GetAllianceDefinitions()@plt>
    0x2089f5d: mov    rdi,rax
    0x2089f60: mov    esi,r13d
    0x2089f63: call   1fa2080 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::At(unsigned int) const@plt>
    0x2089f68: mov    rdi,rax
    0x2089f6b: call   1f88cc0 <GameCore::Definition::Alliance::GetActionCollection() const@plt>
    0x2089f70: mov    rbp,rax
    0x2089f73: mov    rdi,rbp
    0x2089f76: call   1e87450 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticAction>::begin() const@plt>
    0x2089f7b: mov    rbx,rax
    0x2089f7e: mov    rdi,rbp
    0x2089f81: call   1ea8c50 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticAction>::end() const@plt>
    0x2089f86: cmp    rbx,rax
    0x2089f89: je     208a0fb
    0x2089f8f: mov    rdi,QWORD PTR [rbx]
    0x2089f92: call   1f55530 <GameCore::Definition::DiplomaticAction::GetCollectionIndex() const@plt>
    0x2089f97: mov    ebx,eax
    0x2089f99: cmp    ebx,0xffffffff
    0x2089f9c: je     208a0fb
    0x2089fa2: mov    rdi,r15
    0x2089fa5: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x2089faa: mov    rdi,rax
    0x2089fad: call   1e08e50 <GameCore::AI::Diplomatic::GetDiploActionEvaluators() const@plt>
    0x2089fb2: mov    rbp,rax
    0x2089fb5: mov    rdi,r14
    0x2089fb8: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2089fbd: mov    rdi,rbp
    0x2089fc0: mov    esi,eax
    0x2089fc2: call   1e00e80 <GameCore::AI::ActionEvalVector::operator[](int) const@plt>
    0x2089fc7: lea    rdi,[rsp+0x20]
    0x2089fcc: xor    ecx,ecx
    0x2089fce: xor    r8d,r8d
    0x2089fd1: mov    r9d,0x1
    0x2089fd7: mov    rsi,rax
    0x2089fda: mov    edx,ebx
    0x2089fdc: call   1f073d0 <GameCore::AI::DiplomaticActionHandler::Cost(GameCore::AI::DiplomaticActions, int*, unsigned int*, GameCore::AI::DealDirection) const@plt>
    0x2089fe1: lea    rdi,[rsp+0x10]
    0x2089fe6: mov    esi,0x1
    0x2089feb: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2089ff0: mov    rax,QWORD PTR [rip+0x1a82a09]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x2089ff7: mov    edx,DWORD PTR [rax]
    0x2089ff9: lea    rdi,[rsp+0x18]
    0x2089ffe: lea    rsi,[rsp+0x10]
    0x208a003: xor    ecx,ecx
    0x208a005: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x208a00a: mov    rdi,rsp
    0x208a00d: lea    rsi,[rsp+0x20]
    0x208a012: lea    rdx,[rsp+0x18]
    0x208a017: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x208a01c: lea    rdi,[rsp+0x28]
    0x208a021: xor    esi,esi
    0x208a023: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208a028: mov    rdi,rsp
    0x208a02b: lea    rsi,[rsp+0x28]
    0x208a030: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x208a035: test   al,al
    0x208a037: je     208a0fb
    0x208a03d: lea    rdi,[rsp+0x28]
    0x208a042: call   1ea9d00 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::vector()@plt>
    0x208a047: mov    rdi,r14
    0x208a04a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208a04f: mov    ebx,eax
    0x208a051: mov    rdi,r15
    0x208a054: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208a059: lea    r8,[rsp+0x28]
    0x208a05e: mov    ecx,0x5eb0df7
    0x208a063: mov    rdi,r12
    0x208a066: mov    esi,ebx
    0x208a068: mov    edx,eax
    0x208a06a: call   1f290e0 <GameCore::Diplomacy::Deal::Manager::GetPossibleDealItems(GameCore::Diplomacy::Deal::Instance const*, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Types, eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>&)@plt>
    0x208a06f: lea    rbp,[rsp+0x28]
    0x208a074: mov    rdi,rbp
    0x208a077: call   1e8bc90 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::begin()@plt>
    0x208a07c: mov    rbx,rax
    0x208a07f: mov    rdi,rbp
    0x208a082: call   1ed13a0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::end()@plt>
    0x208a087: mov    r14,rax
    0x208a08a: cmp    rbx,r14
    0x208a08d: je     208a0ec
    0x208a08f: mov    r13,rsp
    0x208a092: mov    rdi,QWORD PTR [rbx]
    0x208a095: call   1fb87f0 <GameCore::Diplomacy::Deal::Item::Instance::GetDuration() const@plt>
    0x208a09a: test   eax,eax
    0x208a09c: jne    208a0b5
    0x208a09e: mov    rdi,QWORD PTR [rbx]
    0x208a0a1: mov    rax,QWORD PTR [rdi]
    0x208a0a4: call   QWORD PTR [rax+0x38]
    0x208a0a7: mov    ebp,eax
    0x208a0a9: mov    rdi,r13
    0x208a0ac: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x208a0b1: cmp    ebp,eax
    0x208a0b3: jge    208a0c0
    0x208a0b5: add    rbx,0x8
    0x208a0b9: cmp    r14,rbx
    0x208a0bc: jne    208a092
    0x208a0be: jmp    208a0ec
    0x208a0c0: mov    rdi,r12
    0x208a0c3: mov    rsi,rbx
    0x208a0c6: call   1f564a0 <GameCore::Diplomacy::Deal::Instance::AddItem(std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >&)@plt>
    0x208a0cb: mov    rbx,rax
    0x208a0ce: mov    rax,QWORD PTR [rbx]
    0x208a0d1: mov    rbp,QWORD PTR [rax+0x40]
    0x208a0d5: mov    rdi,rsp
    0x208a0d8: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x208a0dd: mov    rdi,rbx
    0x208a0e0: mov    esi,eax
    0x208a0e2: call   rbp
    0x208a0e4: mov    rdi,r12
    0x208a0e7: call   1fae940 <GameCore::Diplomacy::Deal::Instance::Validate()@plt>
    0x208a0ec: lea    rdi,[rsp+0x28]
    0x208a0f1: call   1f1abf0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::~vector()@plt>
    0x208a0f6: mov    r14,QWORD PTR [rsp+0x8]
    0x208a0fb: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x208a100: mov    rdi,rax
    0x208a103: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x208a108: lea    rdi,[rax+0x588]
    0x208a10f: mov    ecx,0x4
    0x208a114: mov    rsi,r14
    0x208a117: mov    rdx,r15
    0x208a11a: mov    r8,r12
    0x208a11d: call   1ec7940 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Diplomacy::Deal::ProposalAction, GameCore::Diplomacy::Deal::Instance const&), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Diplomacy::Deal::ProposalAction, GameCore::Diplomacy::Deal::Instance const&)@plt>
    0x208a122: mov    rdi,r14
    0x208a125: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208a12a: mov    ebx,eax
    0x208a12c: mov    rdi,r15
    0x208a12f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208a134: mov    edi,0x4
    0x208a139: xor    ecx,ecx
    0x208a13b: xor    r8d,r8d
    0x208a13e: mov    esi,ebx
    0x208a140: mov    edx,eax
    0x208a142: call   1f87c10 <GameCore::Diplomacy::Deal::Manager::SendWorkingDeal(GameCore::Diplomacy::Deal::ProposalAction, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::ProposalAction, Data::TypedVariantMap*)@plt>
    0x208a147: mov    rdi,r14
    0x208a14a: call   1e9d610 <GameCore::Player::Instance::EditDiplomacy()@plt>
    0x208a14f: mov    rbx,rax
    0x208a152: mov    rdi,r15
    0x208a155: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208a15a: mov    ebp,eax
    0x208a15c: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x208a161: mov    rdi,rax
    0x208a164: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x208a169: mov    rdi,rbx
    0x208a16c: mov    esi,ebp
    0x208a16e: mov    edx,eax
    0x208a170: call   1f53ae0 <GameCore::Player::Diplomacy::SetLastTurnOfferedDeal(GameCore::PlayerTypes, int)@plt>
    0x208a175: mov    rdi,r15
    0x208a178: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x208a17d: test   al,al
    0x208a17f: je     208a195
    0x208a181: mov    rdi,QWORD PTR [rsp+0x8]
    0x208a186: call   1e2c620 <GameCore::Player::Instance::GetDiplomaticAI()@plt>
    0x208a18b: xor    esi,esi
    0x208a18d: mov    rdi,rax
    0x208a190: call   1fb87e8 <GameCore::AI::Diplomatic::SetTradeWithHuman(bool)@plt>
    0x208a195: lea    rdi,[rsp+0x48]
    0x208a19a: call   1f1abf0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::~vector()@plt>
    0x208a19f: add    rsp,0x68
    0x208a1a3: pop    rbx
    0x208a1a4: pop    r12
    0x208a1a6: pop    r13
    0x208a1a8: pop    r14
    0x208a1aa: pop    r15
    0x208a1ac: pop    rbp
    0x208a1ad: ret
    0x208a1ae: jmp    208a1d5
    0x208a1b0: jmp    208a1e4
    0x208a1b2: jmp    208a1e4
    0x208a1b4: jmp    208a1e4
    0x208a1b6: jmp    208a1d5
    0x208a1b8: jmp    208a1e4
    0x208a1ba: jmp    208a1e4
    0x208a1bc: jmp    208a1e4
    0x208a1be: mov    rbx,rax
    0x208a1c1: lea    rdi,[rsp+0x28]
    0x208a1c6: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x208a1cb: jmp    208a1e7
    0x208a1cd: jmp    208a1e4
    0x208a1cf: jmp    208a1e4
    0x208a1d1: jmp    208a1e4
    0x208a1d3: jmp    208a1e4
    0x208a1d5: mov    rbx,rax
    0x208a1d8: lea    rdi,[rsp+0x28]
    0x208a1dd: call   1f1abf0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::~vector()@plt>
    0x208a1e2: jmp    208a1e7
    0x208a1e4: mov    rbx,rax
    0x208a1e7: lea    rdi,[rsp+0x48]
    0x208a1ec: call   1f1abf0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::~vector()@plt>
    0x208a1f1: mov    rdi,rbx
    0x208a1f4: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2089df0);
}

// XP2 pending 0x2093040
void ProposeAllianceEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    /* XP2 assembly
    0x2093040: ret
    */
    xp2::unimplemented(0x2093040);
}

// XP2 pending 0x2093090
GameCore::FixedPoint ProposeAllianceEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, unsigned int & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x2093090: push   rbx
    0x2093091: mov    rbx,rdi
    0x2093094: xor    esi,esi
    0x2093096: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x209309b: mov    rax,rbx
    0x209309e: pop    rbx
    0x209309f: ret
    */
    xp2::unimplemented(0x2093090);
}

} // namespace xp2::GameCore::AI
