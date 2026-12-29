#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustDuplicateFirstInfluenceTokenEffect.cpp.h"

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_INFLUENCE;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20d8810
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustDuplicateFirstInfluenceTokenEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    TokenData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            7839, 0x33, 0) TokenData;
        data->m_Amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20d8900
bool AdjustDuplicateFirstInfluenceTokenEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData) return false;

    const auto* data = static_cast<const TokenData*>(baseData);
    if (!analysis.Player) return true;
    if (!analysis.Player->GetInfluence().CanGiveInfluence()) return true;

    int estimatedTokenValueAsGold;
    if (analysis.Player) {
        const int threshold = analysis.Player->GetInfluence().GetPointsThreshold();
        const int minorCount = Context::Globals::GetGame()->GetPlayerManager().GetAliveMinorsCount();
        estimatedTokenValueAsGold = static_cast<int>(static_cast<unsigned int>(threshold) *
                                                     static_cast<unsigned int>(minorCount));
    } else {
        estimatedTokenValueAsGold = 30;
    }

    estimatedTokenValueAsGold = static_cast<int>(
        static_cast<unsigned int>(estimatedTokenValueAsGold) *
        static_cast<unsigned int>(data->m_Amount));
    analysis.ExpectedBonusValue += ValueManager::DiscountFixedAmount(
        ValueManager::NormalizePseudoYields(FixedPoint{estimatedTokenValueAsGold},
                                            PSEUDOYIELD_INFLUENCE, analysis.Player,
                                            static_cast<PlayerTypes>(-1)),
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
    return true;
}

} // namespace GameCore::AI

#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustDuplicateInfluenceTokenRivalEffect.cpp.h"

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_INFLUENCE;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20d8a10
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustDuplicateInfluenceTokenRivalEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    TokenData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            7878, 0x33, 0) TokenData;
        data->m_Amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20d8b00
bool AdjustDuplicateInfluenceTokenRivalEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;

    const auto* data = static_cast<const TokenData*>(baseData);
    if (!analysis.Player) return true;
    if (!analysis.Player->GetInfluence().CanGiveInfluence()) return true;

    int pointsThreshold = 30;
    if (analysis.Player) pointsThreshold = analysis.Player->GetInfluence().GetPointsThreshold();

    for (GameCore::Player::Instance* MinorCiv :
         GameCore::Context::Globals::GetGame()->GetPlayerManager().GetAliveMinors()) {
        if (MinorCiv->GetInfluence().GetSuzerain() == static_cast<GameCore::PlayerTypes>(-1)) continue;

        const GameCore::Player::Instance& suz = GameCore::Context::Globals::GetPlayer(
            MinorCiv->GetInfluence().GetSuzerain());
        if (analysis.Player->GetCulture().GetCurrentGovernment() ==
            suz.GetCulture().GetCurrentGovernment()) continue;

        const int estimatedTokenValueAsGold = data->m_Amount * pointsThreshold;
        analysis.ExpectedBonusValue += ValueManager::DiscountFixedAmount(
            ValueManager::NormalizePseudoYields(
                GameCore::FixedPoint{estimatedTokenValueAsGold}, GameCore::PSEUDOYIELD_INFLUENCE,
                analysis.Player, static_cast<GameCore::PlayerTypes>(-1)),
            GameCore::FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
    }
    return true;
}

} // namespace GameCore::AI
