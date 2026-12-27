#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustCityUnitProductionEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Era.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/IInstance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustCityUnitProductionEffect.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_PRODUCTION;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20bf380
GameEffectAnalysis::AnalysisData* AdjustCityUnitProductionEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    CityUnitsData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const float multiplier = float(processor.GetNumericValue("Amount", 0).AsInt()) * 0.01f;
    const auto start = processor.GetDefinitionIndex("StartEra", Definitions::GetEraDefinitions(), UINT32_MAX);
    const auto end = processor.GetDefinitionIndex("EndEra", Definitions::GetEraDefinitions(), UINT32_MAX);
    if (!multiplier) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        891, 0x33, 0) CityUnitsData;
    data->m_amount = multiplier;
    data->m_startEra = EraTypes(int(start));
    data->m_endEra = EraTypes(int(end));
    return data;
}

// Linux XP2 RVA 0x20bf540
bool AdjustCityUnitProductionEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData || !analysis.City) return false;

    const auto* data = static_cast<const CityUnitsData*>(baseData);
    const GameCore::Player::Instance* player = analysis.Player;
    if (!player) {
        player = &GameCore::Player::Manager::GetInstance().GetPlayer(analysis.City->GetOwner());
    }

    if (player->GetEra() < data->m_startEra && data->m_startEra != EraTypes::NO_ERA) return true;
    if (player->GetEra() > data->m_endEra && data->m_endEra != EraTypes::NO_ERA) return true;

    const auto normalized = ValueManager::NormalizeYields(
        analysis.City->GetYield(YIELD_PRODUCTION) * data->m_amount,
        YIELD_PRODUCTION, analysis.Player);
    const auto value = ValueManager::DiscountTimedIncomeStream(
        normalized,
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += value.AsInt() >> 1;
    return true;
}

} // namespace GameCore::AI
