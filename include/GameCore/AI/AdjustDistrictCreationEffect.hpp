#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustDistrictCreationEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c6df0
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c7020
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
private:
    struct DistrictCreationData;
};

struct AdjustDistrictCreationEffect::DistrictCreationData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20de8b0
    DistrictCreationData();
    // XP2 declaration 0x20e1550
    virtual ~DistrictCreationData();
    GameCore::YieldTypes m_yield;  // 0x8
    GameCore::DistrictTypes m_district;  // 0xc
    int m_amount;  // 0x10
    bool m_yieldFromAppeal;  // 0x14
    bool m_replaceImprovement;  // 0x15
    GameCore::ImprovementTypes m_improvement;  // 0x18
};

} // namespace GameCore::AI
