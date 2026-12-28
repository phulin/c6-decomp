#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustAllianceYieldFromReligionEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameEffects/ArgumentProcessor.inl"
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
