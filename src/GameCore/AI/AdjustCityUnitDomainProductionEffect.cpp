#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustCityUnitDomainProductionEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustCityUnitDomainProductionEffect.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_PRODUCTION;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20bf690
GameEffectAnalysis::AnalysisData* AdjustCityUnitDomainProductionEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto domain = processor.GetStringValue("UnitDomain", "NO_DOMAIN");
    if (amount) {
        auto* data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            932, 0x33, 0) CityUnitsDomainData;
        data->m_amount = amount;
        data->m_domain = static_cast<DomainTypes>(Definition::Utility::NameToDomainType(Utilities::MakeHash(domain.c_str())));
        return data;
    }
    return nullptr;
}

// Linux XP2 RVA 0x20bf7e0
bool AdjustCityUnitDomainProductionEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const CityUnitsDomainData*>(baseData);
    if (!data || !analysis.City) return false;

    if (!analysis.Player) {
        Player::Manager::GetInstance().GetPlayer(analysis.DistrictInstance->GetOwner());
    }
    if (data->m_domain != DomainTypes::NO_DOMAIN) {
        const FixedPoint expectedBonus = ValueManager::NormalizeYields(
            analysis.City->GetYield(YIELD_PRODUCTION) * FixedPoint{data->m_amount},
            YIELD_PRODUCTION, analysis.Player);
        const FixedPoint value = ValueManager::DiscountTimedIncomeStream(
            expectedBonus,
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
        analysis.ExpectedBonusValue += value.AsInt() >> 1;
        return true;
    }
    return true;
}

} // namespace GameCore::AI
