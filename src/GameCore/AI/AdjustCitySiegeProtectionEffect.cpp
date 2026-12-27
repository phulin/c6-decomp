#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustCitySiegeProtectionEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/CivKnowledge.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustCitySiegeProtectionEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c2490
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustCitySiegeProtectionEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    CitySiegeData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const bool amount = processor.GetBooleanValue("Protected", false);
    if (!amount) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        1784, 0x33, 0) CitySiegeData;
    data->m_protect = amount;
    return data;
}

// Linux XP2 RVA 0x20c2560
bool AdjustCitySiegeProtectionEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (analysis.City) {
        const auto* const cityKnowledge = analysis.Player->GetTargets().GetKnowledgeBase()
            .GetKnownCity(analysis.City->GetComponentID());
        if (cityKnowledge) {
            if (analysis.City->GetCityBuildAI().IsUnderThreat()) {
                analysis.ExpectedBonusValue += unsigned(
                    (ValueManager::CityValue(*cityKnowledge, analysis.Player) * FixedPoint{0.2f}).AsInt());
            } else {
                analysis.ExpectedBonusValue += unsigned(
                    (ValueManager::CityValue(*cityKnowledge, analysis.Player) * FixedPoint{0.01f}).AsInt());
            }
        }
    }
    return true;
}

} // namespace GameCore::AI
