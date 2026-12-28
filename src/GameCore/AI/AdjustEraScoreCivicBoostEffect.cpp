#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustEraScoreCivicBoostEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustEraScoreCivicBoostEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d3d30
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustEraScoreCivicBoostEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    EraScoreData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            1395, 0x33, 0) EraScoreData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20d3e20
bool AdjustEraScoreCivicBoostEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges &) const {
    const EraScoreData *const data = static_cast<const EraScoreData *>(baseData);
    if (data == nullptr) return false;

    if (analysis.Player && analysis.DiscountRate == 0.0f) {
        int numAvailable = 0;
        const GameCore::Player::Culture & playerCivics = analysis.Player->GetCulture();
        int curEraIndex = GameCore::Definitions::GetEraDefinitions().At(
            static_cast<unsigned int>(GameCore::Game::Eras::Get().GetCurrentEra()))->GetChronologyIndex();

        for (const auto & civic : GameCore::Definitions::GetCivicDefinitions()) {
            GameCore::CivicTypes civ = static_cast<GameCore::CivicTypes>(civic->GetCollectionIndex());
            if (playerCivics.HasCivic(civ)) continue;
            if (playerCivics.HasBoostBeenTriggered(civ)) continue;
            if (civic->GetEraReference()->GetChronologyIndex() <= curEraIndex) ++numAvailable;
        }

        analysis.ExpectedBonusValue += numAvailable;
    }
    return true;
}

} // namespace GameCore::AI
