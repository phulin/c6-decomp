#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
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

#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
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
    analysis.ExpectedBonusValue += ValueManager::InfluenceValue(
        extraTokens, FixedPoint(analysis.DiscountRate), analysis.StartTurn, analysis.TimeHorizon,
        *analysis.Player, otherPlayer, &otherPlayer.GetDiplomaticAI().GetInfluenceModifiers()).AsInt();
    return true;
}

} // namespace GameCore::AI
