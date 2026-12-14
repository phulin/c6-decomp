#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/GameEffectAnalysis.hpp"

namespace xp2::GameCore::AI {

class FeatureAdjacencyEffect : public GameCore::AI::GameEffectAnalysis {
public:
    class FeatureData;
    // XP2 declaration 0x20d1c90
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d1e50
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const;
};

class FeatureAdjacencyEffect::FeatureData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20df9d0
    FeatureData();
    // XP2 declaration 0x20e1e90
    virtual ~FeatureData();
private:
    int m_amount;  // 0x8
    GameCore::YieldTypes m_yield;  // 0xc
    GameCore::FeatureTypes m_feature;  // 0x10
    GameCore::DistrictTypes m_district;  // 0x14
};

} // namespace xp2::GameCore::AI
