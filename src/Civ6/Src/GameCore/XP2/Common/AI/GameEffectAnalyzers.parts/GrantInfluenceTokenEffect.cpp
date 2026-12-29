#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/GrantInfluenceTokenEffect.cpp.h"

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_INFLUENCE;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20d54f0
GameCore::AI::GameEffectAnalysis::AnalysisData * GrantInfluenceTokenEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    GrantInfluenceTokenData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            3483, 0x33, 0) GrantInfluenceTokenData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20d55e0
bool GrantInfluenceTokenEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData) return false;
    const auto* const data = static_cast<const GrantInfluenceTokenData*>(baseData);
    int estimatedTokenValueAsGold;
    if (analysis.Player) {
        estimatedTokenValueAsGold = analysis.Player->GetInfluence().GetPointsThreshold();
    } else {
        estimatedTokenValueAsGold = 30;
    }
    estimatedTokenValueAsGold = static_cast<int>(
        static_cast<unsigned int>(estimatedTokenValueAsGold) *
        static_cast<unsigned int>(data->m_amount));
    analysis.ExpectedBonusValue += ValueManager::DiscountFixedAmount(
        ValueManager::NormalizePseudoYields(
            FixedPoint{estimatedTokenValueAsGold}, PSEUDOYIELD_INFLUENCE,
            analysis.Player, static_cast<PlayerTypes>(-1)),
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
    return true;
}

} // namespace GameCore::AI
