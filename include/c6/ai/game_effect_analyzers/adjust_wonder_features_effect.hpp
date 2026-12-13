#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustWonderFeaturesEffect
namespace GameCore::AI {
class AdjustWonderFeaturesEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d08d0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d09a0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct WonderFeatureData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustWonderFeaturesEffect::WonderFeatureData
namespace GameCore::AI {
struct AdjustWonderFeaturesEffect::WonderFeatureData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20df660
    WonderFeatureData();
    // XP2 declaration 0x20e1c50
    virtual ~WonderFeatureData();  // virtual slot 0
    GameCore::BuildingTypes m_building;  // offset 0x8
    GameCore::FeatureTypes m_feature;  // offset 0xc
};
}
#endif // XP2 scaffold
