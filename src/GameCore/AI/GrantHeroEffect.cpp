#include "Platform/Memory.hpp"
#include "GameCore/AI/GrantHeroEffect.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Building.inl"
#include "GameCore/Definition/HeroClass.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/GrantHeroEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d1590
GameEffectAnalysis::AnalysisData* GrantHeroEffect::InitializeData(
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

// Linux XP2 RVA 0x20d16a0
bool GrantHeroEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData) return false;
    analysis.ExpectedBonusValue += 1000;
    return true;
}

} // namespace GameCore::AI
