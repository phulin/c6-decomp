#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustFullAccessStrategicEffect : public GameCore::AI::GameEffectAnalysis {
    struct FullAccessData;
public:
    // XP2 declaration 0x20d8cc0
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d8d80
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

struct AdjustFullAccessStrategicEffect::FullAccessData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
    // XP2 declaration 0x20e06b0
    FullAccessData();
    // XP2 declaration 0x20e28b0
    virtual ~FullAccessData();
    bool m_Access;  // 0x8
};

} // namespace GameCore::AI
