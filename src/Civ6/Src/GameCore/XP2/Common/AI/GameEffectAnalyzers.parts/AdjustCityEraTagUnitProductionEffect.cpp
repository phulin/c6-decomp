#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.parts/UnitPromotionClass.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "au/GameCore/AI/AdjustCityEraTagUnitProductionEffect.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_PRODUCTION;
extern PseudoYieldTypes PSEUDOYIELD_UNIT_COMBAT;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20db4e0
GameEffectAnalysis::AnalysisData* AdjustCityEraTagUnitProductionEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto promotion = processor.GetDefinitionIndex("UnitPromotionClass",
        Definitions::GetUnitPromotionClassDefinitions(), UINT32_MAX);
    const auto era = processor.GetDefinitionIndex("EraType", Definitions::GetEraDefinitions(), UINT32_MAX);
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (era == UINT32_MAX || !amount) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        8631, 0x33, 0) EraTagData;
    data->m_Amount = amount;
    data->m_ClassTag = UnitPromotionClassTypes(promotion);
    data->m_EraType = EraTypes(era);
    return data;
}

// Linux XP2 RVA 0x20db650
bool AdjustCityEraTagUnitProductionEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const EraTagData*>(baseData);
    if (!data) return false;
    if (!analysis.City) return true;
    if (data->m_EraType == EraTypes(-1)) return true;

    auto* const owningPlayer = &Player::Manager::GetInstance().GetPlayer(analysis.City->GetOwner());
    if (owningPlayer->GetEra() != data->m_EraType) return false;

    const auto* unitDef = Definitions::GetUnitDefinitions().Find(static_cast<unsigned int>(
        owningPlayer->GetStats().GetBestUnitOfPromotionClass(data->m_ClassTag)));
    if (!unitDef) return false;

    const EraTypes unitEra = Unit::Manager::Get().GetEra(unitDef);
    if (Definitions::GetEraDefinitions().At(static_cast<unsigned int>(unitEra))->GetChronologyIndex() <
        Definitions::GetEraDefinitions().At(static_cast<unsigned int>(data->m_EraType))->GetChronologyIndex()) return false;

    FixedPoint multiplier =
        FixedPoint{unitDef->GetCombat()} /
        FixedPoint{std::max(owningPlayer->GetStats().GetMaxMeleeStrengthTrained(), 1)};
    FixedPoint unitsperturn =
        analysis.City->GetCityBuildAI().GetCityYield(YIELD_PRODUCTION) /
        FixedPoint{(unitDef->GetCost() < 1 ? 1 : unitDef->GetCost())};
    FixedPoint perTurnValue = ValueManager::NormalizePseudoYields(
        (multiplier * unitsperturn).ScaleByPercentage(FixedPoint{data->m_Amount}, nullptr),
        PSEUDOYIELD_UNIT_COMBAT,
        &Player::Manager::GetInstance().GetPlayer(analysis.City->GetOwner()), PlayerTypes(-1));
    analysis.ExpectedBonusValue += ValueManager::DiscountTimedIncomeStream(
        perTurnValue, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon).AsInt();
    return true;
}

} // namespace GameCore::AI
