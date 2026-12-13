#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::DisableGrievanceDecayEffect
namespace GameCore::AI {
class DisableGrievanceDecayEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d17f0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d18c0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct GrievanceDecayData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::DisableGrievanceDecayEffect::GrievanceDecayData
namespace GameCore::AI {
struct DisableGrievanceDecayEffect::GrievanceDecayData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20df970
    GrievanceDecayData();
    // XP2 declaration 0x20e1e20
    virtual ~GrievanceDecayData();  // virtual slot 0
    bool m_disable;  // offset 0x8
};
}
#endif // XP2 scaffold
