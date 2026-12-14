#include "xp2/GameCore/AI/MakeAllianceEvaluator.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x2089720
GameCore::FixedPoint MakeAllianceEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x2089720: push   rbp
    0x2089721: push   r15
    0x2089723: push   r14
    0x2089725: push   r13
    0x2089727: push   r12
    0x2089729: push   rbx
    0x208972a: sub    rsp,0x28
    0x208972e: mov    rbx,rcx
    0x2089731: mov    r12,rdx
    0x2089734: mov    r13,rsi
    0x2089737: mov    r15,rdi
    0x208973a: mov    rdi,r12
    0x208973d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2089742: mov    rdi,rbx
    0x2089745: mov    esi,eax
    0x2089747: call   1ea4cf0 <GameCore::AI::Diplomatic::IsMajorThreat(GameCore::PlayerTypes) const@plt>
    0x208974c: test   al,al
    0x208974e: je     2089764
    0x2089750: mov    rsi,QWORD PTR [rip+0x1a82c31]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x2089757: mov    rdi,r15
    0x208975a: call   1e27920 <FixedPointT<8u>::operator-() const@plt>
    0x208975f: jmp    2089815
    0x2089764: mov    rbp,QWORD PTR [rip+0x1a98755]        # 3b21ec0 <GameCore::AI::INDEX_DIPLOACTION_ALLIANCE-0xdeab4>
    0x208976b: mov    r8d,DWORD PTR [rbp+0x0]
    0x208976f: lea    r14,[rsp+0x20]
    0x2089774: mov    rdi,r14
    0x2089777: mov    rsi,r13
    0x208977a: mov    rdx,r12
    0x208977d: mov    rcx,rbx
    0x2089780: call   1ec45b0 <GameCore::AI::DiploActions::GetActionCost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x2089785: mov    r8d,DWORD PTR [rbp+0x0]
    0x2089789: mov    DWORD PTR [rsp],0x1
    0x2089790: lea    rbp,[rsp+0x18]
    0x2089795: mov    r9d,0x1
    0x208979b: mov    rdi,rbp
    0x208979e: mov    rdx,r12
    0x20897a1: mov    rcx,rbx
    0x20897a4: call   1f866a0 <GameCore::AI::DiploActions::GetTrustValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x20897a9: mov    rdi,r14
    0x20897ac: mov    rsi,rbp
    0x20897af: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x20897b4: mov    rdi,r13
    0x20897b7: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20897bc: mov    rdi,rbx
    0x20897bf: mov    esi,eax
    0x20897c1: call   1f1b670 <GameCore::AI::Diplomatic::GetThreatRanking(GameCore::PlayerTypes) const@plt>
    0x20897c6: mov    ebp,eax
    0x20897c8: mov    rdi,r12
    0x20897cb: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20897d0: mov    rdi,rbx
    0x20897d3: mov    esi,eax
    0x20897d5: call   1f1b670 <GameCore::AI::Diplomatic::GetThreatRanking(GameCore::PlayerTypes) const@plt>
    0x20897da: cmp    eax,ebp
    0x20897dc: cmovle ebp,eax
    0x20897df: mov    rdi,rbx
    0x20897e2: call   1f11850 <GameCore::AI::Diplomatic::GetNumMajorsMet() const@plt>
    0x20897e7: neg    ebp
    0x20897e9: lea    eax,[rax+rbp*1]
    0x20897ec: add    eax,0x1
    0x20897ef: lea    esi,[rax+rax*4]
    0x20897f2: lea    rbx,[rsp+0x10]
    0x20897f7: mov    rdi,rbx
    0x20897fa: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20897ff: mov    rdi,r14
    0x2089802: mov    rsi,rbx
    0x2089805: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x208980a: mov    rdi,r15
    0x208980d: mov    rsi,r14
    0x2089810: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2089815: mov    rax,r15
    0x2089818: add    rsp,0x28
    0x208981c: pop    rbx
    0x208981d: pop    r12
    0x208981f: pop    r13
    0x2089821: pop    r14
    0x2089823: pop    r15
    0x2089825: pop    rbp
    0x2089826: ret
    */
    xp2::unimplemented(0x2089720);
}

// XP2 pending 0x2089830
GameCore::FixedPoint MakeAllianceEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x2089830: push   rbp
    0x2089831: push   r15
    0x2089833: push   r14
    0x2089835: push   r13
    0x2089837: push   r12
    0x2089839: push   rbx
    0x208983a: sub    rsp,0x28
    0x208983e: mov    rbx,rcx
    0x2089841: mov    r12,rdx
    0x2089844: mov    r13,rsi
    0x2089847: mov    r15,rdi
    0x208984a: mov    rdi,r12
    0x208984d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2089852: mov    rdi,rbx
    0x2089855: mov    esi,eax
    0x2089857: call   1ea4cf0 <GameCore::AI::Diplomatic::IsMajorThreat(GameCore::PlayerTypes) const@plt>
    0x208985c: test   al,al
    0x208985e: je     208986f
    0x2089860: xor    esi,esi
    0x2089862: mov    rdi,r15
    0x2089865: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208986a: jmp    2089920
    0x208986f: mov    rbp,QWORD PTR [rip+0x1a9864a]        # 3b21ec0 <GameCore::AI::INDEX_DIPLOACTION_ALLIANCE-0xdeab4>
    0x2089876: mov    r8d,DWORD PTR [rbp+0x0]
    0x208987a: lea    r14,[rsp+0x20]
    0x208987f: mov    rdi,r14
    0x2089882: mov    rsi,r13
    0x2089885: mov    rdx,r12
    0x2089888: mov    rcx,rbx
    0x208988b: call   1f69890 <GameCore::AI::DiploActions::GetActionWorth(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x2089890: mov    r8d,DWORD PTR [rbp+0x0]
    0x2089894: mov    DWORD PTR [rsp],0x1
    0x208989b: lea    rbp,[rsp+0x18]
    0x20898a0: mov    r9d,0x1
    0x20898a6: mov    rdi,rbp
    0x20898a9: mov    rdx,r12
    0x20898ac: mov    rcx,rbx
    0x20898af: call   1f866a0 <GameCore::AI::DiploActions::GetTrustValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x20898b4: mov    rdi,r14
    0x20898b7: mov    rsi,rbp
    0x20898ba: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20898bf: mov    rdi,r13
    0x20898c2: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20898c7: mov    rdi,rbx
    0x20898ca: mov    esi,eax
    0x20898cc: call   1f1b670 <GameCore::AI::Diplomatic::GetThreatRanking(GameCore::PlayerTypes) const@plt>
    0x20898d1: mov    ebp,eax
    0x20898d3: mov    rdi,r12
    0x20898d6: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20898db: mov    rdi,rbx
    0x20898de: mov    esi,eax
    0x20898e0: call   1f1b670 <GameCore::AI::Diplomatic::GetThreatRanking(GameCore::PlayerTypes) const@plt>
    0x20898e5: cmp    eax,ebp
    0x20898e7: cmovle ebp,eax
    0x20898ea: mov    rdi,rbx
    0x20898ed: call   1f11850 <GameCore::AI::Diplomatic::GetNumMajorsMet() const@plt>
    0x20898f2: neg    ebp
    0x20898f4: lea    eax,[rax+rbp*1]
    0x20898f7: add    eax,0x1
    0x20898fa: lea    esi,[rax+rax*4]
    0x20898fd: lea    rbx,[rsp+0x10]
    0x2089902: mov    rdi,rbx
    0x2089905: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208990a: mov    rdi,r14
    0x208990d: mov    rsi,rbx
    0x2089910: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2089915: mov    rdi,r15
    0x2089918: mov    rsi,r14
    0x208991b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2089920: mov    rax,r15
    0x2089923: add    rsp,0x28
    0x2089927: pop    rbx
    0x2089928: pop    r12
    0x208992a: pop    r13
    0x208992c: pop    r14
    0x208992e: pop    r15
    0x2089930: pop    rbp
    0x2089931: ret
    */
    xp2::unimplemented(0x2089830);
}

// XP2 pending 0x2089940
bool MakeAllianceEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent, bool) {
    /* XP2 assembly
    0x2089940: xor    eax,eax
    0x2089942: ret
    */
    xp2::unimplemented(0x2089940);
}

// XP2 pending 0x2089950
void MakeAllianceEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x2089950: ret
    */
    xp2::unimplemented(0x2089950);
}

// XP2 pending 0x2092f10
void MakeAllianceEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    /* XP2 assembly
    0x2092f10: ret
    */
    xp2::unimplemented(0x2092f10);
}

// XP2 pending 0x2092f20
GameCore::FixedPoint MakeAllianceEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, unsigned int & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x2092f20: push   rbx
    0x2092f21: mov    rbx,rdi
    0x2092f24: xor    esi,esi
    0x2092f26: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2092f2b: mov    rax,rbx
    0x2092f2e: pop    rbx
    0x2092f2f: ret
    */
    xp2::unimplemented(0x2092f20);
}

} // namespace xp2::GameCore::AI
