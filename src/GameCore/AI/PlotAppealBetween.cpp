#include "Platform/Memory.hpp"
#include "GameCore/AI/PlotAppealBetween.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/PlotAppealBetween.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f0f80
GameRequirementAnalysis::DataPtr PlotAppealBetween::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList& newArguments) const {
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1448, 0x33, 0) AppealData;
    const GameEffects::ArgumentProcessor processor(newArguments, {});
    data->m_minAppeal = processor.GetNumericValue("MinimumAppeal", -10).AsInt();
    data->m_maxAppeal = processor.GetNumericValue("MaximumAppeal", 100).AsInt();
    return data;
}

// Linux XP2 RVA 0x20f10c0
bool PlotAppealBetween::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr baseData, AiMapChanges&) const {
    const auto* appealData = static_cast<const AppealData*>(baseData);
    if (!appealData || !analysis.Plot) return false;
    return analysis.Plot->GetAppeal() >= appealData->m_minAppeal &&
           analysis.Plot->GetAppeal() <= appealData->m_maxAppeal;
}

// Linux XP2 RVA 0x20f1110
GameRequirementAnalysis::DataPtr PlotAppealBetween::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1467, 0x33, 0) AppealData;
    copy->m_minAppeal = static_cast<const AppealData*>(data)->m_minAppeal;
    copy->m_maxAppeal = static_cast<const AppealData*>(data)->m_maxAppeal;
    return copy;
}

} // namespace GameCore::AI
