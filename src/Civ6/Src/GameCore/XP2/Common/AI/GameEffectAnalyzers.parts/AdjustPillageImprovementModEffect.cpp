#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustPillageImprovementModEffect.cpp.h"

namespace GameCore { extern YieldTypes YIELD_GOLD; }

namespace GameCore::AI {

// Linux XP2 RVA 0x20dacf0
GameEffectAnalysis::AnalysisData* AdjustPillageImprovementModEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    PillageModData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            8491, 0x33, 0) PillageModData;
        data->m_Amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20dade0
bool AdjustPillageImprovementModEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const PillageModData*>(baseData);
    if (!data) return false;

    if (!analysis.Player) return true;

    const auto& playerKnowledge = analysis.Player->GetTargets().GetKnowledgeBase();
    int plunderValue = 0;
    for (const CityKnowledge& knownCity : playerKnowledge.GetKnownCities()) {
        if (!analysis.Player->GetDiplomacy().IsAtWarWith(knownCity.GetOwner())) continue;

        const auto* enemyCity = City::CManager::GetCity(knownCity.GetId());
        if (!enemyCity) continue;

        const auto& enemyPlayer = Player::Manager::GetInstance().GetPlayer(enemyCity->GetOwner());
        const auto& improvementPlots = enemyPlayer.GetImprovements().GetImprovementPlots();
        for (const int plotID : improvementPlots) {
            const auto* plot = Context::Globals::GetMap()->GetPlot(plotID);
            if (plot) {
                const auto improvement = plot->GetImprovementType();
                (void)improvement;
                plunderValue += Definitions::GetImprovementDefinitions()
                    .At(static_cast<unsigned int>(plot->GetImprovementType()))->GetPlunderAmount();
            }
        }
    }

    FixedPoint expectedValue{
        static_cast<float>(plunderValue) * 0.2f * data->m_Amount * 0.01f};
    expectedValue = ValueManager::NormalizeYields(expectedValue, YIELD_GOLD, analysis.Player);
    analysis.ExpectedBonusValue += ValueManager::DiscountFixedAmount(
        expectedValue, FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
    return true;
}

} // namespace GameCore::AI
