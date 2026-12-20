#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class GovernorIncreaseEnvoysEffect : public GameCore::AI::GameEffectAnalysis {
    struct EnvoysData;
public:
    // XP2 declaration 0x20d27e0
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d2920
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

struct GovernorIncreaseEnvoysEffect::EnvoysData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
    // XP2 declaration 0x20dfa30
    EnvoysData();
    // XP2 declaration 0x20e1ed0
    virtual ~EnvoysData();
    GameCore::FixedPoint m_amount;  // 0x8
};

} // namespace GameCore::AI
