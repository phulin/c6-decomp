#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.parts/UnitPromotionClass.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustUnitAttackWallWholeGamePromotionClassEffect.cpp.h"

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_UNIT_COMBAT;
}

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

// Linux XP2 RVA 0x20cdc70
bool AdjustUnitAttackWallWholeGamePromotionClassEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.Player) return true;

    const auto* data = static_cast<const AttackPromotionClassData*>(baseData);
    if (!data->m_enable) return true;
    if (data->m_ClassTag == static_cast<UnitPromotionClassTypes>(-1)) return true;

    const int numUnits = analysis.Player->GetStats().GetNumUnitsOfPromotionClass(data->m_ClassTag);
    FixedPointT<8> modifierBonus = ValueManager::NormalizePseudoYields(
        FixedPoint{numUnits}, GameCore::PSEUDOYIELD_UNIT_COMBAT,
        analysis.Player, static_cast<PlayerTypes>(-1));
    analysis.ExpectedBonusValue += ValueManager::DiscountTimedIncomeStream(
        modifierBonus, FixedPoint{analysis.DiscountRate},
        analysis.StartTurn, analysis.TimeHorizon).AsInt();
    return true;
}

} // namespace GameCore::AI
