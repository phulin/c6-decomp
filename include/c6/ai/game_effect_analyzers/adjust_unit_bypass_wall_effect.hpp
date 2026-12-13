#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitBypassWallEffect
namespace GameCore::AI {
class AdjustUnitBypassWallEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20cd2d0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20cd390
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct BypassData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitBypassWallEffect::BypassData
namespace GameCore::AI {
struct AdjustUnitBypassWallEffect::BypassData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20def00
    BypassData();
    // XP2 declaration 0x20e1990
    virtual ~BypassData();  // virtual slot 0
    bool m_enable;  // offset 0x8
};
}
#endif // XP2 scaffold
