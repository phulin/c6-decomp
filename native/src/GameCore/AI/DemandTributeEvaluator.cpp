#include "FixedPointT.inl"
#include "GameCore/AI/DemandTributeEvaluator.hpp"
#include "GameCore/AI/DiploActions/Functions.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"

namespace GameCore::AI {

extern DiplomaticActions INDEX_DIPLOACTION_DEMAND_TRIBUTE;

// Linux XP2 RVA 0x2087ed0
GameCore::FixedPoint DemandTributeEvaluator::Cost(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    const auto & action = INDEX_DIPLOACTION_DEMAND_TRIBUTE;
    GameCore::FixedPoint cost = DiploActions::GetActionCost(
        owner, other, diplo, action);
    cost -= DiploActions::GetThreatValue(
        owner, other, diplo, action,
        DiploActions::ActionScaling::MODERATE, true);
    return cost;
}

// Linux XP2 RVA 0x2087f40
GameCore::FixedPoint DemandTributeEvaluator::Desirability(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    const auto & action = INDEX_DIPLOACTION_DEMAND_TRIBUTE;
    GameCore::FixedPoint worth = DiploActions::GetActionWorth(
        owner, other, diplo, action);
    worth += GameCore::FixedPoint{
        diplo->WantsToBefriend(GameCore::PlayerTypes{other.GetID()}) ? -10 : 0};

    const int ownerStrength = owner.GetStats().GetMilitaryStrength(
        static_cast<GameCore::DomainTypes>(-1), true);
    const int otherStrength = other.GetStats().GetMilitaryStrength(
        static_cast<GameCore::DomainTypes>(-1), true);
    if (ownerStrength <= 2 * otherStrength) {
        if (owner.GetEra() == other.GetEra()) return worth;
        if (GameCore::Definitions::GetEraDefinitions()
                .At(static_cast<unsigned int>(owner.GetEra()))
                ->GetChronologyIndex() <=
            GameCore::Definitions::GetEraDefinitions()
                .At(static_cast<unsigned int>(other.GetEra()))
                ->GetChronologyIndex())
            return worth;
    }
    worth += GameCore::FixedPoint{20} - DiploActions::GetThreatValue(
        owner, other, diplo, action,
        DiploActions::ActionScaling::MODERATE, true);
    return worth;
}

} // namespace GameCore::AI
