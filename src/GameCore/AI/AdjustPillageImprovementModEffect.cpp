#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustPillageImprovementModEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/CityKnowledge.hpp"
#include "GameCore/AI/CivKnowledge.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Improvement.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Improvements.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameEffects/ArgumentProcessor.inl"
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
