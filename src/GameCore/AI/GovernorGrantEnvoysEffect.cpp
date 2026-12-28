#include "Platform/Memory.hpp"
#include "GameCore/AI/GovernorGrantEnvoysEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/GovernorGrantEnvoysEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d2610
GameCore::AI::GameEffectAnalysis::AnalysisData * GovernorGrantEnvoysEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    EnvoysData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            6072, 0x33, 0) EnvoysData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20d2700
bool GovernorGrantEnvoysEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const EnvoysData*>(baseData);
    if (!data) return false;
    if (!analysis.City || !analysis.Player) return true;

    const auto& otherPlayer = GameCore::Player::Manager::GetInstance().GetPlayer(
        analysis.City->GetOwner());
    const int tokens = data->m_amount;
    analysis.ExpectedBonusValue += ValueManager::InfluenceValue(
        tokens, FixedPoint(analysis.DiscountRate), analysis.StartTurn, analysis.TimeHorizon,
        *analysis.Player, otherPlayer, &otherPlayer.GetDiplomaticAI().GetInfluenceModifiers()).AsInt();
    return true;
}

} // namespace GameCore::AI
