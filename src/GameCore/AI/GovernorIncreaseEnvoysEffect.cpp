#include "Platform/Memory.hpp"
#include "GameCore/AI/GovernorIncreaseEnvoysEffect.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/GovernorIncreaseEnvoysEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d27e0
GameEffectAnalysis::AnalysisData* GovernorIncreaseEnvoysEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    EnvoysData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        6104, 0x33, 0) EnvoysData;
    data->m_amount = float(amount) * 0.01f;
    return data;
}

// Linux XP2 RVA 0x20d2920
bool GovernorIncreaseEnvoysEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const EnvoysData*>(baseData);
    if (!data) return false;
    if (!analysis.City || !analysis.Player) return true;

    const auto& otherPlayer = GameCore::Player::Manager::GetInstance().GetPlayer(
        analysis.City->GetOwner());
    const int currentInfluence =
        otherPlayer.GetInfluence().GetTokensReceived(analysis.Player->GetID());
    const int extraTokens =
        (data->m_amount * FixedPoint(currentInfluence)).AsInt();
    const auto value = ValueManager::InfluenceValue(
        extraTokens, FixedPoint(analysis.DiscountRate), analysis.StartTurn, analysis.TimeHorizon,
        *analysis.Player, otherPlayer, &otherPlayer.GetDiplomaticAI().GetInfluenceModifiers());
    analysis.ExpectedBonusValue += value.AsInt();
    return true;
}

} // namespace GameCore::AI
