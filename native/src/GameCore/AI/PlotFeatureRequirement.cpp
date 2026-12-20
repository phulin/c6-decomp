#include "GameCore/AI/PlotFeatureRequirement.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Map/Feature/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f06d0
GameRequirementAnalysis::DataPtr PlotFeatureRequirement::clone(DataPtr data) const {
    auto copy = std::make_unique<FeatureData>();
    copy->m_feature = static_cast<const FeatureData*>(data)->m_feature;
    return copy.release();
}

// Linux XP2 RVA 0x20f0690
bool PlotFeatureRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr baseData, AiMapChanges&) const {
    const auto* data = static_cast<const FeatureData*>(baseData);
    return data && analysis.Plot && analysis.Plot->GetFeature().GetType() == data->m_feature;
}

} // namespace GameCore::AI
