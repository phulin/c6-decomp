#include "GameCore/AI/PlotAdjacentToImprovementRequirement.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "Simulation/PlotRequirements.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ede00
GameRequirementAnalysis::DataPtr PlotAdjacentToImprovementRequirement::InitializeData(const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    const auto found = arguments.find("ImprovementType");
    if (found == arguments.end()) return nullptr;
    for (const auto& row : Definitions::GetImprovementDefinitions()) {
        if (found->second != row->GetImprovementType()) continue;
        auto data = std::make_unique<AdjacentImprovementData>();
        data->m_improvement = ImprovementTypes(row->GetCollectionIndex());
        return data.release();
    }
    return nullptr;
}

// Linux XP2 RVA 0x20edf40
bool PlotAdjacentToImprovementRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr baseData, AiMapChanges& changes) const {
    const auto* data = static_cast<const AdjacentImprovementData*>(baseData);
    if (!data) return false;
    return Simulation::PlotRequirements::Adjacent(analysis.Plot, changes,
        [&](const auto& plot, const AiMapChange* proposal) {
            return (proposal && proposal->AddedImprovement == data->m_improvement) ||
                   plot.GetImprovementType() == data->m_improvement;
        });
}

// Linux XP2 RVA 0x20ee060
GameRequirementAnalysis::DataPtr PlotAdjacentToImprovementRequirement::clone(DataPtr data) const {
    auto copy = std::make_unique<AdjacentImprovementData>();
    copy->m_improvement = static_cast<const AdjacentImprovementData*>(data)->m_improvement;
    return copy.release();
}

// Linux XP2 RVA 0x20f31d0
PlotAdjacentToImprovementRequirement::AdjacentImprovementData::AdjacentImprovementData() = default;

// Linux XP2 RVA 0x20f3920
PlotAdjacentToImprovementRequirement::AdjacentImprovementData::~AdjacentImprovementData() = default;

} // namespace GameCore::AI
