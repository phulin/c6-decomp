#include "Platform/Memory.hpp"
#include "GameCore/AI/PlayerSuzerainFavorMultiplierEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/PlayerSuzerainFavorMultiplierEffect.cpp.h"

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_DIPLOMATIC_FAVOR;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20cac20
GameCore::AI::GameEffectAnalysis::AnalysisData * PlayerSuzerainFavorMultiplierEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    SuzerainFavorMultiplierFavorData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            4086, 0x33, 0) SuzerainFavorMultiplierFavorData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20cad10
bool PlayerSuzerainFavorMultiplierEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (baseData) {
        const auto* data = static_cast<const SuzerainFavorMultiplierFavorData*>(baseData);
        if (!analysis.Player) return true;

        const int numTributaries = analysis.Player->GetInfluence().CountTributaries();
        const auto value = ValueManager::NormalizePseudoYields(
            FixedPoint{numTributaries * data->m_amount}, PSEUDOYIELD_DIPLOMATIC_FAVOR,
            analysis.Player, static_cast<PlayerTypes>(-1));
        const auto discounted = ValueManager::DiscountTimedIncomeStream(
            value, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
        return discounted.AsInt() != 0;
    }
    return false;
}

} // namespace GameCore::AI
