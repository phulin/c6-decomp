#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityIgnoreStrategicsEffect
namespace GameCore::AI {
class AdjustCityIgnoreStrategicsEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c1300
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c13d0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct IgnoreData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityIgnoreStrategicsEffect::IgnoreData
namespace GameCore::AI {
struct AdjustCityIgnoreStrategicsEffect::IgnoreData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20ddd40
    IgnoreData();
    // XP2 declaration 0x20e0ff0
    virtual ~IgnoreData();  // virtual slot 0
    bool m_shouldIgnore;  // offset 0x8
};
}
#endif // XP2 scaffold
