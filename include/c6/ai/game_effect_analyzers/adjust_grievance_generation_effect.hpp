#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustGrievanceGenerationEffect
namespace GameCore::AI {
class AdjustGrievanceGenerationEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c8330
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c8420
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct GrievanceData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustGrievanceGenerationEffect::GrievanceData
namespace GameCore::AI {
struct AdjustGrievanceGenerationEffect::GrievanceData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dea50
    GrievanceData();
    // XP2 declaration 0x20e1650
    virtual ~GrievanceData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
