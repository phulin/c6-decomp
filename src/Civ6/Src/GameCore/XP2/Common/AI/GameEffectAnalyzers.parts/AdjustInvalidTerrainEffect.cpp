#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/Terrain.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustInvalidTerrainEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20cf2c0
GameEffectAnalysis::AnalysisData* AdjustInvalidTerrainEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    TerrainData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto terrain = processor.GetDefinitionIndex(
        "TerrainType", Definitions::GetTerrainDefinitions(), UINT32_MAX);
    if (terrain != UINT32_MAX) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            5250, 0x33, 0) TerrainData;
        data->m_terrain = TerrainTypes(int(terrain));
    }
    return data;
}

// Linux XP2 RVA 0x20cf390
bool AdjustInvalidTerrainEffect::Analyze(GameModifierAnalysis&,
    const GameEffectAnalysis::AnalysisData* baseData, AiMapChanges&) const {
    return baseData != nullptr;
}

} // namespace GameCore::AI
