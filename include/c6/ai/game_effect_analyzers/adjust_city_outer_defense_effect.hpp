#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityOuterDefenseEffect
namespace GameCore::AI {
class AdjustCityOuterDefenseEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c1720
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c1810
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct OuterDefenseData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityOuterDefenseEffect::OuterDefenseData
namespace GameCore::AI {
struct AdjustCityOuterDefenseEffect::OuterDefenseData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dddb0
    OuterDefenseData();
    // XP2 declaration 0x20e1070
    virtual ~OuterDefenseData();  // virtual slot 0
    int m_multiplier;  // offset 0x8
};
}
#endif // XP2 scaffold
