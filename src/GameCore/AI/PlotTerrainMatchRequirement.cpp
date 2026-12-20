#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/AI/PlotTerrainMatchRequirement.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f1b80
GameRequirementAnalysis::DataPtr PlotTerrainMatchRequirement::InitializeData(const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    const auto found = arguments.find("TerrainType");
    if (found == arguments.end()) return nullptr;
    auto data = std::make_unique<TerrainTypeData>();
    const auto* terrain = Definitions::GetTerrainDefinitions().Find(Utilities::MakeHash(found->second.c_str()));
    data->m_terrain = terrain ? TerrainTypes(int(terrain->GetCollectionIndex())) : TerrainTypes{-1};
    return data.release();
}

// Linux XP2 RVA 0x20f1c90
bool PlotTerrainMatchRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr baseData, AiMapChanges&) const {
    const auto* data = static_cast<const TerrainTypeData*>(baseData);
    return data && analysis.Plot && analysis.Plot->tile().GetTerrainType() == int(data->m_terrain);
}

// Linux XP2 RVA 0x20f1cc0
GameRequirementAnalysis::DataPtr PlotTerrainMatchRequirement::clone(DataPtr data) const {
    auto copy = std::make_unique<TerrainTypeData>();
    copy->m_terrain = static_cast<const TerrainTypeData*>(data)->m_terrain;
    return copy.release();
}

// Linux XP2 RVA 0x20f36b0
PlotTerrainMatchRequirement::TerrainTypeData::TerrainTypeData() = default;

// Linux XP2 RVA 0x20f3d80
PlotTerrainMatchRequirement::TerrainTypeData::~TerrainTypeData() = default;

} // namespace GameCore::AI
