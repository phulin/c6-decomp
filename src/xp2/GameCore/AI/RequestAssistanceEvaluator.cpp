#include "xp2/GameCore/AI/RequestAssistanceEvaluator.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x208b1d0
GameCore::FixedPoint RequestAssistanceEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x208b1d0: push   rbp
    0x208b1d1: push   r15
    0x208b1d3: push   r14
    0x208b1d5: push   r13
    0x208b1d7: push   r12
    0x208b1d9: push   rbx
    0x208b1da: sub    rsp,0x18
    0x208b1de: mov    r14,rcx
    0x208b1e1: mov    r13,rsi
    0x208b1e4: mov    r12,rdi
    0x208b1e7: mov    rax,QWORD PTR [rip+0x1a939ba]        # 3b1eba8 <GameCore::AI::INDEX_DIPLOACTION_REQUEST_ASSISTANCE-0xe1e04>
    0x208b1ee: mov    r8d,DWORD PTR [rax]
    0x208b1f1: mov    QWORD PTR [rsp],rdx
    0x208b1f5: call   1ec45b0 <GameCore::AI::DiploActions::GetActionCost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x208b1fa: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x208b1ff: mov    rdi,rax
    0x208b202: call   1f67580 <GameCore::Player::Manager::GetAliveMajorIDs() const@plt>
    0x208b207: mov    rbp,rax
    0x208b20a: mov    rdi,rbp
    0x208b20d: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x208b212: mov    rbx,rax
    0x208b215: mov    rdi,rbp
    0x208b218: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x208b21d: mov    r15,rax
    0x208b220: cmp    rbx,r15
    0x208b223: je     208b255
    0x208b225: xor    ebp,ebp
    0x208b227: nop    WORD PTR [rax+rax*1+0x0]
    0x208b230: mov    rdi,r13
    0x208b233: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x208b238: mov    esi,DWORD PTR [rbx]
    0x208b23a: mov    rdi,rax
    0x208b23d: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x208b242: movzx  eax,al
    0x208b245: add    ebp,eax
    0x208b247: add    rbx,0x4
    0x208b24b: cmp    r15,rbx
    0x208b24e: jne    208b230
    0x208b250: add    ebp,0x1
    0x208b253: jmp    208b25a
    0x208b255: mov    ebp,0x1
    0x208b25a: lea    rbx,[rsp+0x10]
    0x208b25f: mov    rdi,rbx
    0x208b262: mov    esi,ebp
    0x208b264: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208b269: mov    rdi,r12
    0x208b26c: mov    rsi,rbx
    0x208b26f: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x208b274: mov    rdi,r13
    0x208b277: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b27c: mov    rdi,r14
    0x208b27f: mov    esi,eax
    0x208b281: call   1f1b670 <GameCore::AI::Diplomatic::GetThreatRanking(GameCore::PlayerTypes) const@plt>
    0x208b286: mov    ebx,eax
    0x208b288: mov    rdi,QWORD PTR [rsp]
    0x208b28c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b291: mov    rdi,r14
    0x208b294: mov    esi,eax
    0x208b296: call   1f1b670 <GameCore::AI::Diplomatic::GetThreatRanking(GameCore::PlayerTypes) const@plt>
    0x208b29b: cmp    eax,ebx
    0x208b29d: cmovle ebx,eax
    0x208b2a0: lea    eax,[rbx+rbx*4]
    0x208b2a3: lea    esi,[rax+rax*1]
    0x208b2a6: add    esi,0xfffffff6
    0x208b2a9: lea    rbx,[rsp+0x8]
    0x208b2ae: mov    rdi,rbx
    0x208b2b1: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208b2b6: mov    rdi,r12
    0x208b2b9: mov    rsi,rbx
    0x208b2bc: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x208b2c1: mov    rax,r12
    0x208b2c4: add    rsp,0x18
    0x208b2c8: pop    rbx
    0x208b2c9: pop    r12
    0x208b2cb: pop    r13
    0x208b2cd: pop    r14
    0x208b2cf: pop    r15
    0x208b2d1: pop    rbp
    0x208b2d2: ret
    */
    xp2::unimplemented(0x208b1d0);
}

// XP2 pending 0x208b2e0
GameCore::FixedPoint RequestAssistanceEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x208b2e0: push   rbp
    0x208b2e1: push   r15
    0x208b2e3: push   r14
    0x208b2e5: push   r13
    0x208b2e7: push   r12
    0x208b2e9: push   rbx
    0x208b2ea: sub    rsp,0x18
    0x208b2ee: mov    r14,rcx
    0x208b2f1: mov    r15,rdx
    0x208b2f4: mov    rbx,rsi
    0x208b2f7: mov    r12,rdi
    0x208b2fa: mov    rax,QWORD PTR [rip+0x1a938a7]        # 3b1eba8 <GameCore::AI::INDEX_DIPLOACTION_REQUEST_ASSISTANCE-0xe1e04>
    0x208b301: mov    r8d,DWORD PTR [rax]
    0x208b304: call   1f69890 <GameCore::AI::DiploActions::GetActionWorth(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x208b309: mov    rdi,rbx
    0x208b30c: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x208b311: mov    rdi,rax
    0x208b314: call   1e4d620 <GameCore::Player::Diplomacy::NumMajorCivWars() const@plt>
    0x208b319: mov    rdi,rsp
    0x208b31c: mov    esi,eax
    0x208b31e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208b323: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x208b328: mov    rdi,rax
    0x208b32b: call   1fb9790 <GameCore::Player::Manager::GetAliveMajorsCount() const@plt>
    0x208b330: test   eax,eax
    0x208b332: mov    esi,0x1
    0x208b337: cmovg  esi,eax
    0x208b33a: lea    rbp,[rsp+0x10]
    0x208b33f: mov    rdi,rbp
    0x208b342: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208b347: lea    r13,[rsp+0x8]
    0x208b34c: mov    rdi,r13
    0x208b34f: mov    rsi,rsp
    0x208b352: mov    rdx,rbp
    0x208b355: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x208b35a: mov    rdi,r12
    0x208b35d: mov    rsi,r13
    0x208b360: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x208b365: mov    rdi,rbx
    0x208b368: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b36d: mov    rdi,r14
    0x208b370: mov    esi,eax
    0x208b372: call   1f1b670 <GameCore::AI::Diplomatic::GetThreatRanking(GameCore::PlayerTypes) const@plt>
    0x208b377: mov    ebx,eax
    0x208b379: mov    rdi,r15
    0x208b37c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b381: mov    rdi,r14
    0x208b384: mov    esi,eax
    0x208b386: call   1f1b670 <GameCore::AI::Diplomatic::GetThreatRanking(GameCore::PlayerTypes) const@plt>
    0x208b38b: cmp    eax,ebx
    0x208b38d: cmovle ebx,eax
    0x208b390: lea    eax,[rbx+rbx*4]
    0x208b393: lea    esi,[rax+rax*1]
    0x208b396: add    esi,0xfffffff6
    0x208b399: lea    rbx,[rsp+0x8]
    0x208b39e: mov    rdi,rbx
    0x208b3a1: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208b3a6: mov    rdi,r12
    0x208b3a9: mov    rsi,rbx
    0x208b3ac: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x208b3b1: mov    rax,r12
    0x208b3b4: add    rsp,0x18
    0x208b3b8: pop    rbx
    0x208b3b9: pop    r12
    0x208b3bb: pop    r13
    0x208b3bd: pop    r14
    0x208b3bf: pop    r15
    0x208b3c1: pop    rbp
    0x208b3c2: ret
    */
    xp2::unimplemented(0x208b2e0);
}

// XP2 pending 0x208b3d0
bool RequestAssistanceEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    /* XP2 assembly
    0x208b3d0: push   rbp
    0x208b3d1: push   r14
    0x208b3d3: push   rbx
    0x208b3d4: mov    rbx,rsi
    0x208b3d7: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x208b3dc: mov    r14,rax
    0x208b3df: mov    rax,QWORD PTR [rip+0x1a937c2]        # 3b1eba8 <GameCore::AI::INDEX_DIPLOACTION_REQUEST_ASSISTANCE-0xe1e04>
    0x208b3e6: mov    ebp,DWORD PTR [rax]
    0x208b3e8: mov    rdi,rbx
    0x208b3eb: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b3f0: mov    ecx,0x0
    0x208b3f5: mov    r8d,0x0
    0x208b3fb: mov    r9d,0x0
    0x208b401: mov    rdi,r14
    0x208b404: mov    esi,ebp
    0x208b406: mov    edx,eax
    0x208b408: push   0x1
    0x208b40a: push   0x0
    0x208b40c: call   1f32520 <GameCore::Player::Diplomacy::IsDiplomaticActionValid(GameCore::AI::DiplomaticActions, GameCore::PlayerTypes, bool, bool, bool, Data::TypedVariantMap*, bool) const@plt>
    0x208b411: add    rsp,0x10
    0x208b415: pop    rbx
    0x208b416: pop    r14
    0x208b418: pop    rbp
    0x208b419: ret
    */
    xp2::unimplemented(0x208b3d0);
}

// XP2 pending 0x208b420
void RequestAssistanceEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x208b420: ret
    */
    xp2::unimplemented(0x208b420);
}

// XP2 pending 0x2092320
void RequestAssistanceEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    /* XP2 assembly
    0x2092320: ret
    */
    xp2::unimplemented(0x2092320);
}

// XP2 pending 0x2092330
GameCore::FixedPoint RequestAssistanceEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, unsigned int & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x2092330: push   rbx
    0x2092331: mov    rbx,rdi
    0x2092334: xor    esi,esi
    0x2092336: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x209233b: mov    rax,rbx
    0x209233e: pop    rbx
    0x209233f: ret
    */
    xp2::unimplemented(0x2092330);
}

} // namespace xp2::GameCore::AI
