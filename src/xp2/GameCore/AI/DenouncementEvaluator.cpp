#include "xp2/GameCore/AI/DenouncementEvaluator.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x2088110
GameCore::FixedPoint DenouncementEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x2088110: push   rbx
    0x2088111: mov    rbx,rdi
    0x2088114: xor    esi,esi
    0x2088116: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208811b: mov    rax,rbx
    0x208811e: pop    rbx
    0x208811f: ret
    */
    xp2::unimplemented(0x2088110);
}

// XP2 pending 0x2088120
bool DenouncementEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    /* XP2 assembly
    0x2088120: push   r15
    0x2088122: push   r14
    0x2088124: push   rbx
    0x2088125: mov    r15,rsi
    0x2088128: mov    r14,rdi
    0x208812b: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2088130: mov    rbx,rax
    0x2088133: mov    rdi,r15
    0x2088136: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208813b: mov    rdi,rbx
    0x208813e: mov    esi,eax
    0x2088140: call   1ec31a0 <GameCore::Player::Diplomacy::HasDenounced(GameCore::PlayerTypes) const@plt>
    0x2088145: test   al,al
    0x2088147: je     208814d
    0x2088149: xor    eax,eax
    0x208814b: jmp    2088161
    0x208814d: mov    rdi,r15
    0x2088150: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2088155: mov    rdi,r14
    0x2088158: mov    esi,eax
    0x208815a: call   1f09ab0 <GameCore::Player::Instance::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x208815f: xor    al,0x1
    0x2088161: pop    rbx
    0x2088162: pop    r14
    0x2088164: pop    r15
    0x2088166: ret
    */
    xp2::unimplemented(0x2088120);
}

// XP2 pending 0x2088170
void DenouncementEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x2088170: push   r15
    0x2088172: push   r14
    0x2088174: push   rbx
    0x2088175: sub    rsp,0x10
    0x2088179: mov    r14,rsi
    0x208817c: mov    rbx,rdi
    0x208817f: mov    r15,rsp
    0x2088182: mov    rdi,r15
    0x2088185: call   1f72dd0 <GameCore::Diplomacy::AI::AiStateInformation::AiStateInformation()@plt>
    0x208818a: mov    DWORD PTR [rsp],0x0
    0x2088191: mov    rdi,rbx
    0x2088194: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2088199: mov    ebx,eax
    0x208819b: mov    rdi,r14
    0x208819e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20881a3: mov    edx,0x1
    0x20881a8: mov    edi,ebx
    0x20881aa: mov    esi,eax
    0x20881ac: mov    rcx,r15
    0x20881af: call   1ef8890 <GameCore::Diplomacy::Action::SetDenounced::Create(GameCore::PlayerTypes, GameCore::PlayerTypes, bool, GameCore::Diplomacy::AI::AiStateInformation const*)@plt>
    0x20881b4: mov    rdi,rax
    0x20881b7: call   1f3a160 <GameCore::Diplomacy::Manager::SendAction(GameCore::Diplomacy::Action::Instance*)@plt>
    0x20881bc: add    rsp,0x10
    0x20881c0: pop    rbx
    0x20881c1: pop    r14
    0x20881c3: pop    r15
    0x20881c5: ret
    */
    xp2::unimplemented(0x2088170);
}

} // namespace xp2::GameCore::AI
