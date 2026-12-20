#include "GameCore/AI/MakeAllianceEvaluator.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/DiploActions/Functions.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/AI/GlobalAi.hpp"

#include <algorithm>

namespace GameCore::AI {

// Linux XP2 RVA 0x2089720
GameCore::FixedPoint MakeAllianceEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    const auto opponent = PlayerTypes{other.GetID()};
    if (diplo->IsMajorThreat(opponent)) return FixedPoint::FromRaw(-Simulation::AICities::invalid_value);
    const auto action = GlobalAi::Get().indices.diplomacy.DIPLOACTION_ALLIANCE;
    auto value = DiploActions::GetActionCost(owner, other, diplo, action);
    value -= DiploActions::GetTrustValue(owner, other, diplo, action, DiploActions::ActionScaling::MODERATE, true);
    const int ownRank = diplo->GetThreatRanking(PlayerTypes{owner.GetID()});
    const int rank = std::min(ownRank, diplo->GetThreatRanking(PlayerTypes{other.GetID()}));
    value -= FixedPoint{5 * (diplo->GetNumMajorsMet() - rank + 1)};
    return value;
}

// Linux XP2 RVA 0x2089830
GameCore::FixedPoint MakeAllianceEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    const auto opponent = PlayerTypes{other.GetID()};
    if (diplo->IsMajorThreat(opponent)) return FixedPoint{};
    const auto action = GlobalAi::Get().indices.diplomacy.DIPLOACTION_ALLIANCE;
    auto value = DiploActions::GetActionWorth(owner, other, diplo, action);
    value += DiploActions::GetTrustValue(owner, other, diplo, action, DiploActions::ActionScaling::MODERATE, true);
    const int ownRank = diplo->GetThreatRanking(PlayerTypes{owner.GetID()});
    const int rank = std::min(ownRank, diplo->GetThreatRanking(PlayerTypes{other.GetID()}));
    value += FixedPoint{5 * (diplo->GetNumMajorsMet() - rank + 1)};
    return value;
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

} // namespace GameCore::AI
