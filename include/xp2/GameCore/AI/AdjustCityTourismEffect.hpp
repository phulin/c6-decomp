#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/GameEffectAnalysis.hpp"

namespace xp2::GameCore::AI {

class AdjustCityTourismEffect : public GameCore::AI::GameEffectAnalysis {
public:
    class CityTourismData;
    // XP2 declaration 0x20c28a0
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c2a80
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const;
};

class AdjustCityTourismEffect::CityTourismData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20ddf20
    CityTourismData();
    // XP2 declaration 0x20e11b0
    virtual ~CityTourismData();
private:
    GameCore::FixedPoint m_multiplier;  // 0x8
    GameCore::ImprovementTypes m_improvement;  // 0xc
    GameCore::GreatWorkObjectTypes m_greatWorkType;  // 0x10
    bool m_effectsWonders;  // 0x14
};

} // namespace xp2::GameCore::AI
