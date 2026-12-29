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
#include "au/GameCore/AI/AdjustCivicBoostEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c4b20
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustCivicBoostEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    ExtraBoostData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            3446, 0x33, 0) ExtraBoostData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c4c10
bool AdjustCivicBoostEffect::Analyze(GameModifierAnalysis & analysis, const AnalysisData * baseData, AiMapChanges &) const {
    const ExtraBoostData * data = static_cast<const ExtraBoostData *>(baseData);
    if (!data) return false;
    if (analysis.Player && analysis.DiscountRate == 0.0f) {
        int numAvailable = 0;
        const GameCore::Player::Culture & playerCivics = analysis.Player->GetCulture();
        int curEraIndex = GameCore::Definitions::GetEraDefinitions()
            .At(static_cast<unsigned int>(GameCore::Game::Eras::Get().GetCurrentEra()))
            ->GetChronologyIndex();
        for (GameCore::Definition::Civic * const & civic : GameCore::Definitions::GetCivicDefinitions()) {
            GameCore::CivicTypes civ = static_cast<GameCore::CivicTypes>(civic->GetCollectionIndex());
            if (!playerCivics.HasCivic(civ) && !playerCivics.HasBoostBeenTriggered(civ) &&
                civic->GetEraReference()->GetChronologyIndex() <= curEraIndex) {
                ++numAvailable;
            }
        }
        analysis.ExpectedBonusValue += numAvailable;
    }
    return true;
}

} // namespace GameCore::AI
