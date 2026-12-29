#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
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

#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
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
