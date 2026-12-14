#include "GameCore/AI/DefaultDiplomaticActionEvaluator.hpp"

#include "FixedPointT.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x2092340
GameCore::FixedPoint DefaultDiplomaticActionEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    return FixedPoint{10};
}

// Linux XP2 RVA 0x2092360
GameCore::FixedPoint DefaultDiplomaticActionEvaluator::Desirability(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    return FixedPoint{0};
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

// Linux XP2 RVA 0x20923a0
GameCore::FixedPoint DefaultDiplomaticActionEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, unsigned int & secondData, GameCore::AI::DealDirection direction) {
    return FixedPoint{0};
}

} // namespace GameCore::AI
