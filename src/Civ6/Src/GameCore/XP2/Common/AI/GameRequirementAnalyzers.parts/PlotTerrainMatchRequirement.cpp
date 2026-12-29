#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/AI/PlotTerrainMatchRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f1b80
GameRequirementAnalysis::DataPtr PlotTerrainMatchRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    TerrainTypeData* data = nullptr;
    const auto terrainIt = arguments.find("TerrainType");
    if (terrainIt != arguments.end()) {

        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
            1665, 0x33, 0) TerrainTypeData;
        const auto* terrain = Definitions::GetTerrainDefinitions().Find(
            Utilities::MakeHash(terrainIt->second.c_str()));
        data->m_terrain = terrain ? TerrainTypes(terrain->GetCollectionIndex()) : TerrainTypes(-1);
    }
    return data;
}

// Linux XP2 RVA 0x20f1cc0
GameRequirementAnalysis::DataPtr PlotTerrainMatchRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1691, 0x33, 0) TerrainTypeData;
    copy->m_terrain = static_cast<const TerrainTypeData*>(data)->m_terrain;
    return copy;
}

// Linux XP2 RVA 0x20f1c90
bool PlotTerrainMatchRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr data, AiMapChanges&) const {
    if (analysis.Plot != nullptr && data != nullptr) {
        const auto* classData = static_cast<const TerrainTypeData*>(data);
        return analysis.Plot->GetTerrainType() == classData->m_terrain;
    }
    return false;
}

} // namespace GameCore::AI
