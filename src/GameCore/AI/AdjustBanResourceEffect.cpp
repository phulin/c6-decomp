#include "GameCore/AI/AdjustBanResourceEffect.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Resources.hpp"
#include "au/GameCore/AI/AdjustBanResourceEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20e0c10
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustBanResourceEffect::InitializeData(const GameEffects::ArgumentList &) const {
    return nullptr;
}

// Linux XP2 RVA 0x20c3af0
bool AdjustBanResourceEffect::Analyze(GameModifierAnalysis & analysis,
                                      const GameEffectAnalysis::AnalysisData *,
                                      AiMapChanges &) const {
    if (!analysis.Player || analysis.Resource == static_cast<ResourceTypes>(-1)) return false;
    if (!analysis.Player->GetResources().GetAvailableResourceAmount(analysis.Resource, true)) {
        for (GameCore::Player::Instance * const & aliveMajor : GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            if (aliveMajor == analysis.Player || analysis.Player->GetDiplomacy().HasAllied(aliveMajor->GetID())) continue;

            int multiplier = 100;
            if (!analysis.Player->IsAtWarWith(aliveMajor->GetID())) {
                multiplier = 25;
                if (analysis.Player->GetDiplomacy().HasDenounced(aliveMajor->GetID())) multiplier = 60;
            }

            const int numResources = aliveMajor->GetResources().GetAvailableResourceAmount(analysis.Resource, true);
            analysis.ExpectedBonusValue += numResources * multiplier;
        }
        return true;
    }
    return true;
}

} // namespace GameCore::AI
