#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustCitySpyDefenseEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/CivKnowledge.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustCitySpyDefenseEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c2670
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustCitySpyDefenseEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    CitySpyData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const bool amount = processor.GetBooleanValue("Protected", false);
    if (!amount) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        1828, 0x33, 0) CitySpyData;
    data->m_amount = float(amount) * 0.01f;
    return data;
}

// Linux XP2 RVA 0x20c2780
bool AdjustCitySpyDefenseEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.City) return true;
    const auto& knowledge = analysis.Player->GetTargets().GetKnowledgeBase();
    const auto* known = knowledge.GetKnownCity(analysis.City->GetComponentID());
    if (!known) return true;
    const int count = analysis.City->GetDistricts().GetNumDistricts(true, true, false, true, false);
    // The native 0.001f coefficient quantizes to zero in Q8.
    const auto value = ValueManager::CityValue(*known, analysis.Player) *
                       FixedPoint{count} * FixedPoint{0.001f};
    analysis.ExpectedBonusValue += unsigned(value.AsInt());
    return true;
}

} // namespace GameCore::AI
