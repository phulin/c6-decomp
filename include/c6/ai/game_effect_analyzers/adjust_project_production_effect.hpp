#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustProjectProductionEffect
namespace GameCore::AI {
class AdjustProjectProductionEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20cb460
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20cb5d0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct ProjectProductionData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustProjectProductionEffect::ProjectProductionData
namespace GameCore::AI {
struct AdjustProjectProductionEffect::ProjectProductionData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20decb0
    ProjectProductionData();
    // XP2 declaration 0x20e1850
    virtual ~ProjectProductionData();  // virtual slot 0
    GameCore::FixedPoint m_amount;  // offset 0x8
    GameCore::ProjectTypes m_project;  // offset 0xc
};
}
#endif // XP2 scaffold
