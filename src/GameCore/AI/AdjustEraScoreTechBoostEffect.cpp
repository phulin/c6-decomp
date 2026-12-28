#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustEraScoreTechBoostEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustEraScoreTechBoostEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d3f30
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustEraScoreTechBoostEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    EraScoreData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            3924, 0x33, 0) EraScoreData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20d4020
bool AdjustEraScoreTechBoostEffect::Analyze(
    GameModifierAnalysis& analysis,
    const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    const EraScoreData* const data = static_cast<const EraScoreData*>(baseData);
    if (!data) return false;

    if (analysis.Player && analysis.DiscountRate == 0.0f) {
        int numAvailable = 0;
        const GameCore::Player::Techs& playerTechs = analysis.Player->GetTechs();
        const int curEraIndex = GameCore::Definitions::GetEraDefinitions()
            .At(static_cast<uint32_t>(GameCore::Game::Eras::Get().GetCurrentEra()))
            ->GetChronologyIndex();
        for (auto* const& techDef :
             GameCore::Definitions::GetTechnologyDefinitions()) {
            GameCore::TechTypes tech =
                static_cast<GameCore::TechTypes>(techDef->GetCollectionIndex());
            if (playerTechs.HasTech(tech)) continue;
            if (playerTechs.HasBoostBeenTriggered(tech)) continue;
            if (techDef->GetEraReference()->GetChronologyIndex() <= curEraIndex) {
                ++numAvailable;
            }
        }
        analysis.ExpectedBonusValue += numAvailable;
    }
    return true;
}

} // namespace GameCore::AI
