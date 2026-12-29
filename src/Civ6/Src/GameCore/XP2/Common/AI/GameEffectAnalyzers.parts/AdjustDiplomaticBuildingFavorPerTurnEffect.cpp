#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustDiplomaticBuildingFavorPerTurnEffect.cpp.h"

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_DIPLOMATIC_FAVOR;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c71b0
GameEffectAnalysis::AnalysisData* AdjustDiplomaticBuildingFavorPerTurnEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto building = processor.GetDefinitionIndex("BuildingType", Definitions::GetBuildingDefinitions(), UINT32_MAX);
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (building == UINT32_MAX || !amount) return nullptr;
    BuildingFavorPerTurnData* data = nullptr;
    new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        3207, 0x33, 0) BuildingFavorPerTurnData;
    // XP2 stores through null at 0x20c728a and 0x20c7291. Stock data supplies Favor instead.
    data->m_building = static_cast<BuildingTypes>(int(building));
    data->m_amount = amount;
    return data;
}

// Linux XP2 RVA 0x20c72e0
bool AdjustDiplomaticBuildingFavorPerTurnEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const BuildingFavorPerTurnData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    for (const auto& city : analysis.Player->GetCities()) {
        if (data->m_building == static_cast<BuildingTypes>(-1) || !city.GetBuildings().HasBuilding(data->m_building)) continue;
        const auto income = ValueManager::NormalizePseudoYields(
            FixedPoint{data->m_amount}, GameCore::PSEUDOYIELD_DIPLOMATIC_FAVOR, analysis.Player, static_cast<PlayerTypes>(-1));
        const auto value = ValueManager::DiscountIncomeStream(
                               income, FixedPoint{analysis.DiscountRate}, analysis.TimeHorizon) -
                           ValueManager::DiscountIncomeStream(
                               income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
        analysis.ExpectedBonusValue += value.AsInt();
    }
    return true;
}

} // namespace GameCore::AI
