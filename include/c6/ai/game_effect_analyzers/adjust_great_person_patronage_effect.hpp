#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustGreatPersonPatronageEffect
namespace GameCore::AI {
class AdjustGreatPersonPatronageEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d3610
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d3740
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct PatronageData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustGreatPersonPatronageEffect::PatronageData
namespace GameCore::AI {
struct AdjustGreatPersonPatronageEffect::PatronageData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dfd80
    PatronageData();
    // XP2 declaration 0x20e1fa0
    virtual ~PatronageData();  // virtual slot 0
    GameCore::YieldTypes yieldType;  // offset 0x8
    int m_amount;  // offset 0xc
};
}
#endif // XP2 scaffold
