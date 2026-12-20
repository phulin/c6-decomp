#include "GameCore/AI/PlotAppealBetween.hpp"
#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f0f80
GameRequirementAnalysis::DataPtr PlotAppealBetween::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList& newArguments) const {
    auto data = std::make_unique<AppealData>();
    const GameEffects::ArgumentProcessor processor(newArguments, {});
    data->m_minAppeal = processor.GetNumericValue("MinimumAppeal", -10 * 256).AsInt();
    data->m_maxAppeal = processor.GetNumericValue("MaximumAppeal", 100 * 256).AsInt();
    return data.release();
}

// Linux XP2 RVA 0x20f1110
GameRequirementAnalysis::DataPtr PlotAppealBetween::clone(DataPtr data) const {
    auto copy = std::make_unique<AppealData>();
    copy->m_minAppeal = static_cast<const AppealData*>(data)->m_minAppeal;
    copy->m_maxAppeal = static_cast<const AppealData*>(data)->m_maxAppeal;
    return copy.release();
}

} // namespace GameCore::AI
