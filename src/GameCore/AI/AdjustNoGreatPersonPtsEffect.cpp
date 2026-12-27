#include "GameCore/AI/AdjustNoGreatPersonPtsEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/GreatPeoplePoints.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "au/GameCore/AI/AdjustNoGreatPersonPtsEffect.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_GOLD;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c9cf0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustNoGreatPersonPtsEffect::InitializeData(const GameEffects::ArgumentList &) const {
    return nullptr;
}

// Linux XP2 RVA 0x20c9d00
bool AdjustNoGreatPersonPtsEffect::Analyze(GameModifierAnalysis & analysis,
                                           const GameEffectAnalysis::AnalysisData *,
                                           AiMapChanges &) const {
    const GameCore::GreatPersonClassTypes gpClass = analysis.GreatPersonClass;
    FixedPoint income{0};
    if (analysis.Player->GetID() == analysis.Opponent) {
        for (GameCore::Player::Instance * const & major :
             GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            if (major == analysis.Player) {
                income -= major->GetGreatPeoplePoints().GetPointsEarnedThisTurn(gpClass) *
                    FixedPoint{2};
            } else if (!analysis.Player->GetDiplomacy().HasAllied(major->GetID())) {
                income += major->GetGreatPeoplePoints().GetPointsEarnedThisTurn(gpClass);
            }
        }

        const FixedPoint netIncome =
            ValueManager::NormalizeYields(income, GameCore::YIELD_GOLD, analysis.Player);
        analysis.ExpectedBonusValue +=
            ValueManager::DiscountTimedIncomeStream(
                netIncome, FixedPoint{analysis.DiscountRate}, analysis.StartTurn,
                analysis.TimeHorizon).AsInt();
    }
    return true;
}

} // namespace GameCore::AI
