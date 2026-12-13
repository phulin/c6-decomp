#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityInnerDefenseEffect
namespace GameCore::AI {
class AdjustCityInnerDefenseEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c1590
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c1680
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct InnerDefenseData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityInnerDefenseEffect::InnerDefenseData
namespace GameCore::AI {
struct AdjustCityInnerDefenseEffect::InnerDefenseData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20ddd90
    InnerDefenseData();
    // XP2 declaration 0x20e1050
    virtual ~InnerDefenseData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
