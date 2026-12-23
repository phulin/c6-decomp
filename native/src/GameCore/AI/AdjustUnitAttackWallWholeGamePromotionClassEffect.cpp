#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustUnitAttackWallWholeGamePromotionClassEffect.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/UnitPromotionClass.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20cdb70
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustUnitAttackWallWholeGamePromotionClassEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        4900, 0x33, 0) AttackPromotionClassData;
    const bool enable = processor.GetBooleanValue("Enable", true);
    data->m_enable = enable;
    data->m_ClassTag = UnitPromotionClassTypes(processor.GetDefinitionIndex(
        "PromotionClass", Definitions::GetUnitPromotionClassDefinitions(), UINT32_MAX));
    return data;
}

} // namespace GameCore::AI
