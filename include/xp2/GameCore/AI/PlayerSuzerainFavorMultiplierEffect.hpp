#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/GameEffectAnalysis.hpp"

namespace xp2::GameCore::AI {

class PlayerSuzerainFavorMultiplierEffect : public GameCore::AI::GameEffectAnalysis {
public:
    class SuzerainFavorMultiplierFavorData;
    // XP2 declaration 0x20cac20
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20cad10
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const;
};

class PlayerSuzerainFavorMultiplierEffect::SuzerainFavorMultiplierFavorData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dec10
    SuzerainFavorMultiplierFavorData();
    // XP2 declaration 0x20e17d0
    virtual ~SuzerainFavorMultiplierFavorData();
private:
    int m_amount;  // 0x8
};

} // namespace xp2::GameCore::AI
