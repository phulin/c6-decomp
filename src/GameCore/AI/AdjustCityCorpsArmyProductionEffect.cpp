#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustCityCorpsArmyProductionEffect.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Rules/Units/Functions.hpp"
#include "GameCore/Rules/Units/Instance.hpp"
#include "FixedPointT.inl"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustCityCorpsArmyProductionEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c0130
GameEffectAnalysis::AnalysisData* AdjustCityCorpsArmyProductionEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    CorpsDiscountData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            1139, 0x33, 0) CorpsDiscountData;
        data->m_amount = float(amount) * 0.01f;
        const auto domain = processor.GetStringValue("UnitDomain", "NO_DOMAIN");
        data->m_domain = DomainTypes(Definition::Utility::NameToDomainType(Utilities::MakeHash(domain.c_str())));
    }
    return data;
}

// Linux XP2 RVA 0x20c02d0
bool AdjustCityCorpsArmyProductionEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* const data = static_cast<const CorpsDiscountData*>(baseData);
    if (!data || !analysis.Player || !analysis.City) return false;

    const CityBuild& cityAi = analysis.City->GetCityBuildAI();
    const FixedPoint value = data->m_amount * cityAi.PresentValueOf(
        cityAi.GetBestUnitToBuild(data->m_domain));

    bool canFormCorps = false;
    if (Rules::Units::Get().CanFormMilitaryFormation(
            analysis.Player->GetID(), data->m_domain,
            static_cast<MilitaryFormationTypes>(1), nullptr)) {
        analysis.ExpectedBonusValue += value.AsInt();
        canFormCorps = true;
    }

    if (Rules::Units::Get().CanFormMilitaryFormation(
            analysis.Player->GetID(), data->m_domain,
            static_cast<MilitaryFormationTypes>(2), nullptr)) {
        analysis.ExpectedBonusValue += value.AsInt();
    } else if (!canFormCorps) {
        analysis.ExpectedBonusValue += (value * FixedPoint{0.5f}).AsInt();
    }
    return true;
}

} // namespace GameCore::AI
