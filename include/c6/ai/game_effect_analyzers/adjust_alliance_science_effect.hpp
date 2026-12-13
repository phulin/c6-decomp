#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustAllianceScienceEffect
namespace GameCore::AI {
class AdjustAllianceScienceEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20dc1c0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20dc2b0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct AllianceScienceData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustAllianceScienceEffect::AllianceScienceData
namespace GameCore::AI {
struct AdjustAllianceScienceEffect::AllianceScienceData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e0b80
    AllianceScienceData();
    // XP2 declaration 0x20e2b50
    virtual ~AllianceScienceData();  // virtual slot 0
    int m_Amount;  // offset 0x8
};
}
#endif // XP2 scaffold
