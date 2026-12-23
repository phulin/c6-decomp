#include "Platform/Memory.hpp"
#include "GameCore/AI/PlotTerrainMatchRequirement.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Map/Plot/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f1cc0
GameRequirementAnalysis::DataPtr PlotTerrainMatchRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1691, 0x33, 0) TerrainTypeData;
    copy->m_terrain = static_cast<const TerrainTypeData*>(data)->m_terrain;
    return copy;
}

// Linux XP2 RVA 0x20f1c90
bool PlotTerrainMatchRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr baseData, AiMapChanges&) const {
    const auto* data = static_cast<const TerrainTypeData*>(baseData);
    return data && analysis.Plot && analysis.Plot->GetTerrainType() == data->m_terrain;
}

} // namespace GameCore::AI
