#include "xp2/GameCore/AI/DefaultDiplomaticActionEvaluator.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x2092340
GameCore::FixedPoint DefaultDiplomaticActionEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    /* XP2 assembly
    0x2092340: push   rbx
    0x2092341: mov    rbx,rdi
    0x2092344: mov    esi,0xa
    0x2092349: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x209234e: mov    rax,rbx
    0x2092351: pop    rbx
    0x2092352: ret
    */
    xp2::unimplemented(0x2092340);
}

// XP2 pending 0x2092360
GameCore::FixedPoint DefaultDiplomaticActionEvaluator::Desirability(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    /* XP2 assembly
    0x2092360: push   rbx
    0x2092361: mov    rbx,rdi
    0x2092364: xor    esi,esi
    0x2092366: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x209236b: mov    rax,rbx
    0x209236e: pop    rbx
    0x209236f: ret
    */
    xp2::unimplemented(0x2092360);
}

// XP2 pending 0x2092370
bool DefaultDiplomaticActionEvaluator::IsReady(const GameCore::Player::Instance &, const GameCore::Player::Instance &, bool) {
    /* XP2 assembly
    0x2092370: xor    eax,eax
    0x2092372: ret
    */
    xp2::unimplemented(0x2092370);
}

// XP2 pending 0x2092380
void DefaultDiplomaticActionEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    /* XP2 assembly
    0x2092380: ret
    */
    xp2::unimplemented(0x2092380);
}

// XP2 pending 0x2092390
void DefaultDiplomaticActionEvaluator::TakeAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    /* XP2 assembly
    0x2092390: ret
    */
    xp2::unimplemented(0x2092390);
}

// XP2 pending 0x20923a0
GameCore::FixedPoint DefaultDiplomaticActionEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, unsigned int & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x20923a0: push   rbx
    0x20923a1: mov    rbx,rdi
    0x20923a4: xor    esi,esi
    0x20923a6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20923ab: mov    rax,rbx
    0x20923ae: pop    rbx
    0x20923af: ret
    */
    xp2::unimplemented(0x20923a0);
}

} // namespace xp2::GameCore::AI
