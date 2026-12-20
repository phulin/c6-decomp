#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustResourcePowerGovernorEffect : public GameCore::AI::GameEffectAnalysis {
    struct ResourcePowerGovernorData;
public:
    // XP2 declaration 0x20cb990
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20cba80
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

struct AdjustResourcePowerGovernorEffect::ResourcePowerGovernorData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
    // XP2 declaration 0x20ded00
    ResourcePowerGovernorData();
    // XP2 declaration 0x20e1870
    virtual ~ResourcePowerGovernorData();
    int m_amount;  // 0x8
};

} // namespace GameCore::AI
