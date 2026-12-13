#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustDistrictFeaturesEffect
namespace GameCore::AI {
class AdjustDistrictFeaturesEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d06c0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d07e0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct DistrictFeatureData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustDistrictFeaturesEffect::DistrictFeatureData
namespace GameCore::AI {
struct AdjustDistrictFeaturesEffect::DistrictFeatureData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20df640
    DistrictFeatureData();
    // XP2 declaration 0x20e1c30
    virtual ~DistrictFeatureData();  // virtual slot 0
    GameCore::DistrictTypes m_district;  // offset 0x8
    GameCore::FeatureTypes m_feature;  // offset 0xc
};
}
#endif // XP2 scaffold
