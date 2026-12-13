#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustFullAccessStrategicEffect
namespace GameCore::AI {
class AdjustFullAccessStrategicEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d8cc0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d8d80
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct FullAccessData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustFullAccessStrategicEffect::FullAccessData
namespace GameCore::AI {
struct AdjustFullAccessStrategicEffect::FullAccessData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e06b0
    FullAccessData();
    // XP2 declaration 0x20e28b0
    virtual ~FullAccessData();  // virtual slot 0
    bool m_Access;  // offset 0x8
};
}
#endif // XP2 scaffold
