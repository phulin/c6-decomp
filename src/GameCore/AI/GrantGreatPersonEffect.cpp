#include "Platform/Memory.hpp"
#include "GameCore/AI/GrantGreatPersonEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/GreatPersonClass.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/GrantGreatPersonEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d4fd0
GameCore::AI::GameEffectAnalysis::AnalysisData * GrantGreatPersonEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    GrantGreatPersonData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto type = processor.GetDefinitionIndex(
        "GreatPersonClassType", Definitions::GetGreatPersonClassDefinitions(), UINT32_MAX);
    if (type != UINT32_MAX) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            6836, 0x33, 0) GrantGreatPersonData;
        data->m_gpClass = GreatPersonClassTypes(int(type));
        return data;
    }
    return nullptr;
}

// Linux XP2 RVA 0x20d50a0
bool GrantGreatPersonEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData) return false;
    const auto* const data = static_cast<const GrantGreatPersonData*>(baseData);
    FixedPoint pointCost{0};
    const auto gpPointsUsed = static_cast<PseudoYieldTypes>(
        Definitions::GetGreatPersonClassDefinitions()
            .At(static_cast<unsigned int>(data->m_gpClass))->GetCollectionIndex());

    if (analysis.Player) {
        const Game::GreatPeople& timeline = Game::GreatPeople::Get();
        const GreatPersonIndividualTypes gpAvailable =
            timeline.GetAvailablePersonByClass(data->m_gpClass);
        if (gpAvailable != static_cast<GreatPersonIndividualTypes>(-1) &&
            timeline.CanEverEarnIndividual(analysis.Player->GetID(), gpAvailable, nullptr)) {
            pointCost = timeline.GetRecruitCost(analysis.Player->GetID(), gpAvailable);
        }
    }

    analysis.ExpectedBonusValue += ValueManager::DiscountFixedAmount(
        ValueManager::NormalizePseudoYields(
            pointCost, gpPointsUsed, analysis.Player, static_cast<PlayerTypes>(-1)),
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
    return true;
}

} // namespace GameCore::AI
