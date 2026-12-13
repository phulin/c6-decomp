#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityBorderEffect
namespace GameCore::AI {
class AdjustCityBorderEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c0410
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c0550
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct CultureYieldData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityBorderEffect::CultureYieldData
namespace GameCore::AI {
struct AdjustCityBorderEffect::CultureYieldData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20ddbf0
    CultureYieldData();
    // XP2 declaration 0x20e0ed0
    virtual ~CultureYieldData();  // virtual slot 0
    GameCore::FixedPoint m_percentIncrease;  // offset 0x8
};
}
#endif // XP2 scaffold
