#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustAllianceEnvoysEffect.cpp.h"

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_INFLUENCE;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20dbbc0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustAllianceEnvoysEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    AllianceEnvoysData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            8738, 0x33, 0) AllianceEnvoysData;
        data->m_Amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20dbcb0
bool AdjustAllianceEnvoysEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const AllianceEnvoysData*>(baseData);
    if (!data) return false;
    if (!analysis.Player || analysis.Opponent == static_cast<PlayerTypes>(-1)) return true;
    const int numTributaries =
        Player::Manager::GetInstance().GetPlayer(analysis.Opponent).GetInfluence().CountTributaries();
    const auto value = ValueManager::NormalizePseudoYields(
        FixedPoint{numTributaries * data->m_Amount}, PSEUDOYIELD_INFLUENCE,
        analysis.Player, static_cast<PlayerTypes>(-1));
    const auto discounted = ValueManager::DiscountTimedIncomeStream(
        value, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    return discounted.AsInt() != 0;
}

} // namespace GameCore::AI

#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustAlliancePlayerStrengthEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20dbdb0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustAlliancePlayerStrengthEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    AllianceStrengthData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            8773, 0x33, 0) AllianceStrengthData;
        data->m_Amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20dbea0
bool AdjustAlliancePlayerStrengthEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;

    const auto* data = static_cast<const AllianceStrengthData*>(baseData);
    if (!analysis.Unit) return true;
    if (analysis.Unit1 == UnitTypes::NO_UNIT) return true;
    if (analysis.Count <= 0) return true;

    const auto& opposingUnit = Definitions::GetUnitDefinitions().At(unsigned(analysis.Unit1));
    if (opposingUnit->GetCombat() <= 0) return true;

    const float strength = analysis.Unit->GetCombat(false) +
        Context::Globals::GetParameters()->COMBAT_POWER_SCALING() * data->m_Amount -
        opposingUnit->GetCombat();
    analysis.ExpectedBonusValue += static_cast<int>((0.0f > strength ? 0.0f :
        analysis.Unit->GetCombat(false) +
            Context::Globals::GetParameters()->COMBAT_POWER_SCALING() * data->m_Amount -
            opposingUnit->GetCombat()) * static_cast<float>(analysis.Count));
    return true;
}

} // namespace GameCore::AI

#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustAllianceResearchAgreementEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20dbfe0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustAllianceResearchAgreementEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    AllianceResearchData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            8812, 0x33, 0) AllianceResearchData;
        data->m_Amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20dc0d0
bool AdjustAllianceResearchAgreementEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const AllianceResearchData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    if (analysis.Opponent == static_cast<PlayerTypes>(-1)) return true;
    const TechTypes stolenTech =
        analysis.Player->GetTechs().FindBestTechtoStealFromPlayer(analysis.Opponent);
    if (stolenTech != static_cast<TechTypes>(-1)) {
        const FixedPoint fullTechValue = ValueManager::Value(
            stolenTech, FixedPoint{analysis.DiscountRate},
            analysis.StartTurn + data->m_Amount, analysis.TimeHorizon,
            *analysis.Player, nullptr);
        analysis.ExpectedBonusValue +=
            (fullTechValue * FixedPoint{0.5f}).AsInt();
        return true;
    }
    return true;
}

} // namespace GameCore::AI

#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustAllianceScienceEffect.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_SCIENCE;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20dc1c0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustAllianceScienceEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    AllianceScienceData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            8850, 0x33, 0) AllianceScienceData;
        data->m_Amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20dc2b0
bool AdjustAllianceScienceEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const AllianceScienceData*>(baseData);
    if (!data) return false;
    if (!analysis.Player || analysis.Opponent == static_cast<PlayerTypes>(-1)) return true;
    const auto income = ValueManager::NormalizeYields(
        FixedPoint{data->m_Amount}, YIELD_SCIENCE, analysis.Player) * FixedPoint{0.5f};
    const auto value = ValueManager::DiscountTimedIncomeStream(income,
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += unsigned(value.AsInt());
    return true;
}

} // namespace GameCore::AI

#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "au/GameCore/AI/AdjustAllianceTourismEffect.cpp.h"

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_TOURISM;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20dc3a0
GameEffectAnalysis::AnalysisData* AdjustAllianceTourismEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    AllianceTourismData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const float amount = processor.GetNumericValue("Amount", 0).AsFloat();
    if (amount != 0.0f) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            8885, 0x33, 0) AllianceTourismData;
        data->m_Amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20dc4d0
bool AdjustAllianceTourismEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const AllianceTourismData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    if (analysis.Opponent == static_cast<PlayerTypes>(-1)) return true;

    const FixedPoint partnerTourism = Player::Manager::GetInstance()
        .GetPlayer(analysis.Opponent).GetStats().GetTourism();
    const auto income = ValueManager::NormalizePseudoYields(
        partnerTourism * data->m_Amount, GameCore::PSEUDOYIELD_TOURISM,
        analysis.Player, static_cast<PlayerTypes>(-1));
    const auto bonusValue = ValueManager::DiscountTimedIncomeStream(
        income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += bonusValue.AsInt();
    return true;
}

} // namespace GameCore::AI

#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustAllianceYieldFromReligionEffect.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_FAITH;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20dc5e0
GameEffectAnalysis::AnalysisData* AdjustAllianceYieldFromReligionEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    AllianceYieldData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const float amount = processor.GetNumericValue("Amount", 0).AsFloat();
    if (amount != 0.0f) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            8920, 0x33, 0) AllianceYieldData;
        data->m_Amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20dc710
bool AdjustAllianceYieldFromReligionEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const AllianceYieldData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    if (analysis.Opponent == static_cast<PlayerTypes>(-1)) return true;

    const auto* partnerReligion =
        Player::Manager::GetInstance().GetPlayer(analysis.Opponent).GetReligion().GetReligionCreated();
    if (partnerReligion) {
        FixedPoint bonusValue{0};
        for (const auto& city : analysis.Player->GetCities()) {
            bonusValue += ValueManager::NormalizeYields(
                data->m_Amount * FixedPoint{city.GetReligion().GetNumFollowers(partnerReligion->m_eReligion)},
                YIELD_FAITH, analysis.Player);
        }

        const auto value = ValueManager::DiscountTimedIncomeStream(
            bonusValue, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
        analysis.ExpectedBonusValue += value.AsInt();
        return true;
    }
    return true;
}

} // namespace GameCore::AI
