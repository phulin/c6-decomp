#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustDuplicateFirstInfluenceTokenEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameEffects/ArgumentProcessor.inl"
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
