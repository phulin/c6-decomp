#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AddReligiousBuildingMultEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bd8c0
GameCore::AI::GameEffectAnalysis::AnalysisData * AddReligiousBuildingMultEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    BuildingData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto type = processor.GetDefinitionIndex(
        "YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (type != UINT32_MAX) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            8455, 0x33, 0) BuildingData;
        data->m_yield = YieldTypes(int(type));
        return data;
    }
    return nullptr;
}

// Linux XP2 RVA 0x20bd990
bool AddReligiousBuildingMultEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    return baseData && analysis.Player;
}

} // namespace GameCore::AI
