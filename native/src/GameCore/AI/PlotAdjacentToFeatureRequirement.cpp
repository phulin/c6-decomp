#include "Platform/Memory.hpp"
#include "GameCore/AI/PlotAdjacentToFeatureRequirement.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20eddb0
GameRequirementAnalysis::DataPtr PlotAdjacentToFeatureRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        268, 0x33, 0) AdjacentFeatureData;
    copy->m_feature = static_cast<const AdjacentFeatureData*>(data)->m_feature;
    return copy;
}

} // namespace GameCore::AI
