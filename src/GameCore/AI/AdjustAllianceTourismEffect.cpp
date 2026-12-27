#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustAllianceTourismEffect.hpp"
#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Stats.hpp"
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
