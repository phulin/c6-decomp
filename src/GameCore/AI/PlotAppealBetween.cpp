#include "GameCore/AI/PlotAppealBetween.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

#include <memory>

namespace GameCore::AI {

// Linux XP2 RVA 0x20f0f80
GameRequirementAnalysis::DataPtr PlotAppealBetween::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList& newArguments) const {
    auto data = std::make_unique<AppealData>();
    const GameEffects::ArgumentProcessor processor(newArguments, {});
    data->m_minAppeal = FixedPoint::FromRaw(processor.GetNumericValue("MinimumAppeal", -10 * 256)).AsInt();
    data->m_maxAppeal = FixedPoint::FromRaw(processor.GetNumericValue("MaximumAppeal", 100 * 256)).AsInt();
    return data.release();
}

// Linux XP2 RVA 0x20f10c0
bool PlotAppealBetween::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr baseData, AiMapChanges&) const {
    const auto* data = static_cast<const AppealData*>(baseData);
    if (!data || !analysis.Plot) return false;
    const auto& yields = analysis.Plot->terrain.world.build.yields;
    return yields.GetAppeal(analysis.Plot->plot) >= data->m_minAppeal &&
           yields.GetAppeal(analysis.Plot->plot) <= data->m_maxAppeal;
}

// Linux XP2 RVA 0x20f1110
GameRequirementAnalysis::DataPtr PlotAppealBetween::clone(DataPtr data) const {
    auto copy = std::make_unique<AppealData>();
    copy->m_minAppeal = static_cast<const AppealData*>(data)->m_minAppeal;
    copy->m_maxAppeal = static_cast<const AppealData*>(data)->m_maxAppeal;
    return copy.release();
}

// Linux XP2 RVA 0x20f35a0
PlotAppealBetween::AppealData::AppealData() = default;

// Linux XP2 RVA 0x20f3c50
PlotAppealBetween::AppealData::~AppealData() = default;

} // namespace GameCore::AI
