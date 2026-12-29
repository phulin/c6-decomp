#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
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
