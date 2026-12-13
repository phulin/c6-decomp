#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustIgnoreZocEffect
namespace GameCore::AI {
class AdjustIgnoreZocEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20cea20
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20ceae0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct IgnoreData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustIgnoreZocEffect::IgnoreData
namespace GameCore::AI {
struct AdjustIgnoreZocEffect::IgnoreData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20df170
    IgnoreData();
    // XP2 declaration 0x20e1aa0
    virtual ~IgnoreData();  // virtual slot 0
    bool m_ignore;  // offset 0x8
};
}
#endif // XP2 scaffold
