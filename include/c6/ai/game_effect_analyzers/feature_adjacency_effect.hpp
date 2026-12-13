#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::FeatureAdjacencyEffect
namespace GameCore::AI {
class FeatureAdjacencyEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d1c90
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d1e50
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct FeatureData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::FeatureAdjacencyEffect::FeatureData
namespace GameCore::AI {
struct FeatureAdjacencyEffect::FeatureData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20df9d0
    FeatureData();
    // XP2 declaration 0x20e1e90
    virtual ~FeatureData();  // virtual slot 0
    int m_amount;  // offset 0x8
    GameCore::YieldTypes m_yield;  // offset 0xc
    GameCore::FeatureTypes m_feature;  // offset 0x10
    GameCore::DistrictTypes m_district;  // offset 0x14
};
}
#endif // XP2 scaffold
