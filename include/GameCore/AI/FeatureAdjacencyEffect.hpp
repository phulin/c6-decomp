#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class FeatureAdjacencyEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d1c90
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d1e50
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
private:
    struct FeatureData;
};

struct FeatureAdjacencyEffect::FeatureData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20df9d0
    FeatureData();
    // XP2 declaration 0x20e1e90
    virtual ~FeatureData();
    int m_amount;  // 0x8
    GameCore::YieldTypes m_yield;  // 0xc
    GameCore::FeatureTypes m_feature;  // 0x10
    GameCore::DistrictTypes m_district;  // 0x14
};

} // namespace GameCore::AI
