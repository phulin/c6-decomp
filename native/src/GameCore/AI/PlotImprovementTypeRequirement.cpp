#include "Platform/Memory.hpp"
#include "GameCore/AI/PlotImprovementTypeRequirement.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Map/Plot/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f0ee0
bool PlotImprovementTypeRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr baseData, AiMapChanges&) const {
    const auto* data = static_cast<const ImprovementTypeData*>(baseData);
    return data && analysis.Plot && analysis.Plot->GetImprovementType() != static_cast<ImprovementTypes>(-1) &&
           analysis.Plot->GetImprovementType() == data->m_improvement;
}

// Linux XP2 RVA 0x20f0f30
GameRequirementAnalysis::DataPtr PlotImprovementTypeRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1440, 0x33, 0) ImprovementTypeData;
    copy->m_improvement = static_cast<const ImprovementTypeData*>(data)->m_improvement;
    return copy;
}

} // namespace GameCore::AI
