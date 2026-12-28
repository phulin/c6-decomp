#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustCityAttacksEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/CityKnowledge.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/CivKnowledge.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustCityAttacksEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bfc60
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustCityAttacksEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    CityAttacksData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            8371, 0x33, 0) CityAttacksData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20bfd50
bool AdjustCityAttacksEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.Player) return false;
    if (!analysis.City) return true;

    const auto* cityKnowledge = analysis.Player->GetTargets().GetKnowledgeBase().GetKnownCity(
        analysis.City->GetComponentID());
    if (!cityKnowledge) return true;

    auto value = ValueManager::CityValue(*cityKnowledge, analysis.Player) * FixedPoint{0.01f};
    if (analysis.City->GetCityBuildAI().IsUnderThreat()) {
        value *= FixedPoint{20};
    } else {
        int nearestEnemyCityDistance = -1;
        const auto& playerDiplomacy = analysis.Player->GetDiplomacy();
        const auto* map = GameCore::Context::Globals::GetMap();
        for (const auto& enemyCityKnowledge :
             analysis.Player->GetTargets().GetKnowledgeBase().GetKnownCities()) {
            if (!playerDiplomacy.IsAtWarWith(enemyCityKnowledge.GetOwner())) continue;
            const int distance = map->GetPlotDistance(
                analysis.City->GetLocation(), enemyCityKnowledge.GetLocation());
            if (nearestEnemyCityDistance < 0 || distance < nearestEnemyCityDistance)
                nearestEnemyCityDistance = distance;
        }
        if (nearestEnemyCityDistance > 0 && nearestEnemyCityDistance < 20)
            value *= FixedPoint{20 - nearestEnemyCityDistance};
    }
    analysis.ExpectedBonusValue += value.AsInt();
    return true;
}

} // namespace GameCore::AI
