#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustScienceVictoryPointsEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "Types/Vector.inl"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustScienceVictoryPointsEffect.cpp.h"

namespace GameCore {
extern GameCore::PseudoYieldTypes PSEUDOYIELD_SPACE_RACE;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20d6f70
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustScienceVictoryPointsEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    ScienceVictoryData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            7455, 0x33, 0) ScienceVictoryData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20d7060
bool AdjustScienceVictoryPointsEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.Player) return true;

    int numPlayersInSpaceRace = 0;
    int numPlayersAheadOfMe = 0;
    const GameCore::FixedPoint myScore = analysis.Player->GetStats().GetScienceVictoryPoints();
    const auto& aliveMajors = GameCore::Player::Manager::GetInstance().GetAliveMajors();
    for (GameCore::Player::Instance* const major : aliveMajors) {
        const GameCore::FixedPoint scienceScore = major->GetStats().GetScienceVictoryPoints();
        if (scienceScore > GameCore::FixedPoint{0}) ++numPlayersInSpaceRace;
        if (scienceScore > myScore) ++numPlayersAheadOfMe;
    }

    const int baseValue = numPlayersAheadOfMe * numPlayersAheadOfMe + numPlayersInSpaceRace;
    analysis.ExpectedBonusValue += ValueManager::NormalizePseudoYields(
        GameCore::FixedPoint{baseValue}, GameCore::PSEUDOYIELD_SPACE_RACE,
        analysis.Player, static_cast<GameCore::PlayerTypes>(-1)).AsInt();
    return true;
}

} // namespace GameCore::AI
