#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustCityCombatBonusEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bff30
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustCityCombatBonusEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    CityCombatData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            6655, 0x33, 0) CityCombatData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c0020
bool AdjustCityCombatBonusEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.Player) return false;
    if (!analysis.City) return true;
    const auto* known = analysis.Player->GetTargets().GetKnowledgeBase().GetKnownCity(analysis.City->GetComponentID());
    if (!known) return true;
    auto value = ValueManager::CityValue(*known, analysis.Player) * FixedPoint{0.01f};
    value *= FixedPoint{static_cast<const CityCombatData*>(baseData)->m_amount / 10};
    analysis.ExpectedBonusValue += unsigned(value.AsInt());
    return true;
}

} // namespace GameCore::AI

#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/inc/GameCore/Rules/Units/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Units.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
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
