#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class GovernorGrantEnvoysEffect : public GameCore::AI::GameEffectAnalysis {
    struct EnvoysData;
public:
    // XP2 declaration 0x20d2610
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d2700
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

struct GovernorGrantEnvoysEffect::EnvoysData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
    // XP2 declaration 0x20dfa10
    EnvoysData();
    // XP2 declaration 0x20e1eb0
    virtual ~EnvoysData();
    int m_amount;  // 0x8
};

} // namespace GameCore::AI
