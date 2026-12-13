#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitNoForeignSpreadEffect
namespace GameCore::AI {
class AdjustUnitNoForeignSpreadEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20da5d0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20da6a0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct ForeignSpreadData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitNoForeignSpreadEffect::ForeignSpreadData
namespace GameCore::AI {
struct AdjustUnitNoForeignSpreadEffect::ForeignSpreadData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e08e0
    ForeignSpreadData();
    // XP2 declaration 0x20e29f0
    virtual ~ForeignSpreadData();  // virtual slot 0
    bool m_noSpread;  // offset 0x8
};
}
#endif // XP2 scaffold
