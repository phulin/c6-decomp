#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustAllianceEnvoysEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameEffects/ArgumentProcessor.inl"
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
