#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustGreatPersonPatronageEffect.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "FixedPointT.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/Yield.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustGreatPersonPatronageEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d3610
GameEffectAnalysis::AnalysisData* AdjustGreatPersonPatronageEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        6349, 0x33, 0) PatronageData;
    data->yieldType = YieldTypes(int(processor.GetDefinitionIndex(
        "YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX)));
    data->m_amount = amount;
    return data;
}

// Linux XP2 RVA 0x20d3740
bool AdjustGreatPersonPatronageEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;

    const PatronageData* const data = static_cast<const PatronageData*>(baseData);
    YieldTypes yieldType = data->yieldType;
    if (yieldType == static_cast<YieldTypes>(-1)) yieldType = analysis.Yield;
    if (yieldType == static_cast<YieldTypes>(-1)) return false;

    const Definition::DefinitionCollectionWithTypeIndex<Definition::GreatPersonClass>& greatPeople =
        Definitions::GetGreatPersonClassDefinitions();
    const Game::GreatPeople& timeline = Game::GreatPeople::Get();
    FixedPoint bestCostPerson{-1};
    for (Definition::GreatPersonClass* const& greatPersonClass : greatPeople) {
        const GreatPersonClassTypes gpClass =
            static_cast<GreatPersonClassTypes>(greatPersonClass->GetCollectionIndex());
        const GreatPersonIndividualTypes gpIndividual = timeline.GetAvailablePersonByClass(gpClass);
        if (gpIndividual == static_cast<GreatPersonIndividualTypes>(-1)) continue;

        const FixedPoint patronCost{timeline.GetPatronizeCost(
            analysis.Player->GetID(), gpIndividual, yieldType)};
        bestCostPerson = bestCostPerson < patronCost ? patronCost : bestCostPerson;
    }

    const FixedPoint bonus = bestCostPerson.ScaleByPercentage(
        FixedPoint{data->m_amount}, nullptr);
    analysis.ExpectedBonusValue += ValueManager::DiscountFixedAmount(
        bonus * FixedPoint{0.5f}, FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
    return true;
}

} // namespace GameCore::AI
