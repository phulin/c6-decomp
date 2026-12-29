#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
namespace GameCore::AI {
inline GameEffectAnalysis::AnalysisData* GrantHeroEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    HeroData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto heroType = processor.GetDefinitionIndex(
        "HeroClassType", Definitions::GetHeroClassDefinitions(), UINT32_MAX);
    const auto building = processor.GetDefinitionIndex(
        "LocationBuildingType", Definitions::GetBuildingDefinitions(), UINT32_MAX);
    if (heroType == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        0x16bd, 0x33, 0) HeroData;
    data->m_heroType = HeroClassTypes(int(heroType));
    data->m_building = BuildingTypes(int(building));
    return data;
}
}
namespace GameCore::AI {
inline bool GrantHeroEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData) return false;
    analysis.ExpectedBonusValue += 1000;
    return true;
}
}
