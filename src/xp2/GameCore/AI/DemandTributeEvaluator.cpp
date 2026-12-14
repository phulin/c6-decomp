#include "xp2/GameCore/AI/DemandTributeEvaluator.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x2087ed0
GameCore::FixedPoint DemandTributeEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x2087ed0: push   r15
    0x2087ed2: push   r14
    0x2087ed4: push   r12
    0x2087ed6: push   rbx
    0x2087ed7: sub    rsp,0x18
    0x2087edb: mov    r14,rcx
    0x2087ede: mov    r15,rdx
    0x2087ee1: mov    rbx,rdi
    0x2087ee4: mov    r12,QWORD PTR [rip+0x1a869ad]        # 3b0e898 <GameCore::AI::INDEX_DIPLOACTION_DEMAND_TRIBUTE-0xf20e8>
    0x2087eeb: mov    r8d,DWORD PTR [r12]
    0x2087eef: call   1ec45b0 <GameCore::AI::DiploActions::GetActionCost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x2087ef4: mov    r8d,DWORD PTR [r12]
    0x2087ef8: mov    DWORD PTR [rsp],0x1
    0x2087eff: lea    r12,[rsp+0x10]
    0x2087f04: mov    r9d,0x1
    0x2087f0a: mov    rdi,r12
    0x2087f0d: mov    rdx,r15
    0x2087f10: mov    rcx,r14
    0x2087f13: call   1f46f80 <GameCore::AI::DiploActions::GetThreatValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x2087f18: mov    rdi,rbx
    0x2087f1b: mov    rsi,r12
    0x2087f1e: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x2087f23: mov    rax,rbx
    0x2087f26: add    rsp,0x18
    0x2087f2a: pop    rbx
    0x2087f2b: pop    r12
    0x2087f2d: pop    r14
    0x2087f2f: pop    r15
    0x2087f31: ret
    */
    xp2::unimplemented(0x2087ed0);
}

// XP2 pending 0x2087f40
GameCore::FixedPoint DemandTributeEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x2087f40: push   rbp
    0x2087f41: push   r15
    0x2087f43: push   r14
    0x2087f45: push   r13
    0x2087f47: push   r12
    0x2087f49: push   rbx
    0x2087f4a: sub    rsp,0x28
    0x2087f4e: mov    r15,rcx
    0x2087f51: mov    r12,rdx
    0x2087f54: mov    r13,rsi
    0x2087f57: mov    r14,rdi
    0x2087f5a: mov    rbp,QWORD PTR [rip+0x1a86937]        # 3b0e898 <GameCore::AI::INDEX_DIPLOACTION_DEMAND_TRIBUTE-0xf20e8>
    0x2087f61: mov    r8d,DWORD PTR [rbp+0x0]
    0x2087f65: call   1f69890 <GameCore::AI::DiploActions::GetActionWorth(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x2087f6a: mov    rax,QWORD PTR [r15]
    0x2087f6d: mov    rbx,QWORD PTR [rax+0x38]
    0x2087f71: mov    rdi,r12
    0x2087f74: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2087f79: mov    rdi,r15
    0x2087f7c: mov    esi,eax
    0x2087f7e: call   rbx
    0x2087f80: xor    ecx,ecx
    0x2087f82: test   al,al
    0x2087f84: mov    esi,0xfffffff6
    0x2087f89: cmove  esi,ecx
    0x2087f8c: lea    rbx,[rsp+0x10]
    0x2087f91: mov    rdi,rbx
    0x2087f94: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2087f99: mov    rdi,r14
    0x2087f9c: mov    rsi,rbx
    0x2087f9f: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2087fa4: mov    rdi,r13
    0x2087fa7: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x2087fac: mov    esi,0xffffffff
    0x2087fb1: mov    edx,0x1
    0x2087fb6: mov    rdi,rax
    0x2087fb9: call   1ee8610 <GameCore::Player::Stats::GetMilitaryStrength(GameCore::DomainTypes, bool) const@plt>
    0x2087fbe: mov    ebx,eax
    0x2087fc0: mov    rdi,r12
    0x2087fc3: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x2087fc8: mov    esi,0xffffffff
    0x2087fcd: mov    edx,0x1
    0x2087fd2: mov    rdi,rax
    0x2087fd5: call   1ee8610 <GameCore::Player::Stats::GetMilitaryStrength(GameCore::DomainTypes, bool) const@plt>
    0x2087fda: add    eax,eax
    0x2087fdc: cmp    ebx,eax
    0x2087fde: jg     208804a
    0x2087fe0: mov    rdi,r13
    0x2087fe3: call   1e09b80 <GameCore::Player::Instance::GetEra() const@plt>
    0x2087fe8: mov    ebx,eax
    0x2087fea: mov    rdi,r12
    0x2087fed: call   1e09b80 <GameCore::Player::Instance::GetEra() const@plt>
    0x2087ff2: cmp    ebx,eax
    0x2087ff4: je     208809e
    0x2087ffa: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x2087fff: mov    rbx,rax
    0x2088002: mov    rdi,r13
    0x2088005: call   1e09b80 <GameCore::Player::Instance::GetEra() const@plt>
    0x208800a: mov    rdi,rbx
    0x208800d: mov    esi,eax
    0x208800f: call   1e4cae0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::At(unsigned int) const@plt>
    0x2088014: mov    rdi,rax
    0x2088017: call   1e563b0 <GameCore::Definition::Era::GetChronologyIndex() const@plt>
    0x208801c: mov    r13,rbp
    0x208801f: mov    ebp,eax
    0x2088021: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x2088026: mov    rbx,rax
    0x2088029: mov    rdi,r12
    0x208802c: call   1e09b80 <GameCore::Player::Instance::GetEra() const@plt>
    0x2088031: mov    rdi,rbx
    0x2088034: mov    esi,eax
    0x2088036: call   1e4cae0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::At(unsigned int) const@plt>
    0x208803b: mov    rdi,rax
    0x208803e: call   1e563b0 <GameCore::Definition::Era::GetChronologyIndex() const@plt>
    0x2088043: cmp    ebp,eax
    0x2088045: mov    rbp,r13
    0x2088048: jle    208809e
    0x208804a: lea    r13,[rsp+0x20]
    0x208804f: mov    esi,0x14
    0x2088054: mov    rdi,r13
    0x2088057: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208805c: mov    r8d,DWORD PTR [rbp+0x0]
    0x2088060: mov    DWORD PTR [rsp],0x1
    0x2088067: lea    rbp,[rsp+0x18]
    0x208806c: mov    r9d,0x1
    0x2088072: mov    rdi,rbp
    0x2088075: mov    rdx,r12
    0x2088078: mov    rcx,r15
    0x208807b: call   1f46f80 <GameCore::AI::DiploActions::GetThreatValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x2088080: lea    rbx,[rsp+0x10]
    0x2088085: mov    rdi,rbx
    0x2088088: mov    rsi,r13
    0x208808b: mov    rdx,rbp
    0x208808e: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x2088093: mov    rdi,r14
    0x2088096: mov    rsi,rbx
    0x2088099: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x208809e: mov    rax,r14
    0x20880a1: add    rsp,0x28
    0x20880a5: pop    rbx
    0x20880a6: pop    r12
    0x20880a8: pop    r13
    0x20880aa: pop    r14
    0x20880ac: pop    r15
    0x20880ae: pop    rbp
    0x20880af: ret
    */
    xp2::unimplemented(0x2087f40);
}

// XP2 pending 0x20880b0
bool DemandTributeEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    /* XP2 assembly
    0x20880b0: push   rbp
    0x20880b1: push   r14
    0x20880b3: push   rbx
    0x20880b4: mov    rbx,rsi
    0x20880b7: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20880bc: mov    r14,rax
    0x20880bf: mov    rax,QWORD PTR [rip+0x1a867d2]        # 3b0e898 <GameCore::AI::INDEX_DIPLOACTION_DEMAND_TRIBUTE-0xf20e8>
    0x20880c6: mov    ebp,DWORD PTR [rax]
    0x20880c8: mov    rdi,rbx
    0x20880cb: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20880d0: mov    ecx,0x0
    0x20880d5: mov    r8d,0x0
    0x20880db: mov    r9d,0x0
    0x20880e1: mov    rdi,r14
    0x20880e4: mov    esi,ebp
    0x20880e6: mov    edx,eax
    0x20880e8: push   0x1
    0x20880ea: push   0x0
    0x20880ec: call   1f32520 <GameCore::Player::Diplomacy::IsDiplomaticActionValid(GameCore::AI::DiplomaticActions, GameCore::PlayerTypes, bool, bool, bool, Data::TypedVariantMap*, bool) const@plt>
    0x20880f1: add    rsp,0x10
    0x20880f5: pop    rbx
    0x20880f6: pop    r14
    0x20880f8: pop    rbp
    0x20880f9: ret
    */
    xp2::unimplemented(0x20880b0);
}

// XP2 pending 0x2088100
void DemandTributeEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x2088100: ret
    */
    xp2::unimplemented(0x2088100);
}

// XP2 pending 0x2092290
void DemandTributeEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    /* XP2 assembly
    0x2092290: ret
    */
    xp2::unimplemented(0x2092290);
}

// XP2 pending 0x20922a0
GameCore::FixedPoint DemandTributeEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, unsigned int & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x20922a0: push   rbx
    0x20922a1: mov    rbx,rdi
    0x20922a4: xor    esi,esi
    0x20922a6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20922ab: mov    rax,rbx
    0x20922ae: pop    rbx
    0x20922af: ret
    */
    xp2::unimplemented(0x20922a0);
}

} // namespace xp2::GameCore::AI
