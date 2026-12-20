#include "GameCore/AI/GrantFreeResourceExtractionEffect.hpp"

#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Resources.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d51c0
GameEffectAnalysis::AnalysisData* GrantFreeResourceExtractionEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    const auto resource = processor.GetDefinitionIndex("ResourceType", Definitions::GetResourceDefinitions(), UINT32_MAX);
    if (!amount || resource == UINT32_MAX) return nullptr;
    auto data = std::make_unique<FreeResourceExtractionData>();
    data->m_amount = amount;
    data->m_resource = ResourceTypes(resource);
    return data.release();
}

// Linux XP2 RVA 0x20d52f0
bool GrantFreeResourceExtractionEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const FreeResourceExtractionData*>(baseData);
    if (!data) return false;
    if (!analysis.City || !analysis.Player) return false;
    const auto& area = analysis.City->GetResources().area;
    if (!area) return false;
    const int type = int(data->m_resource);
    if (area->CountLocalResourceTypes(type, true) <= 0) return true;
    const int count = area->CountLocalResourceTypes(type, true);
    const int gain = int(unsigned(count) * unsigned(data->m_amount));
    if (!analysis.Player->GetResources()) return false;
    const auto value = ValueManager::GainResourceValue(*analysis.Player, data->m_resource, gain,
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20e0050
GrantFreeResourceExtractionEffect::FreeResourceExtractionData::FreeResourceExtractionData() = default;

// Linux XP2 RVA 0x20e2120
GrantFreeResourceExtractionEffect::FreeResourceExtractionData::~FreeResourceExtractionData() = default;

} // namespace GameCore::AI
