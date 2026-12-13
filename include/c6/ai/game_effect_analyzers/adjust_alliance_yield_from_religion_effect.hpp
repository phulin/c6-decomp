#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustAllianceYieldFromReligionEffect
namespace GameCore::AI {
class AdjustAllianceYieldFromReligionEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20dc5e0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20dc710
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct AllianceYieldData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustAllianceYieldFromReligionEffect::AllianceYieldData
namespace GameCore::AI {
struct AdjustAllianceYieldFromReligionEffect::AllianceYieldData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e0bd0
    AllianceYieldData();
    // XP2 declaration 0x20e2b90
    virtual ~AllianceYieldData();  // virtual slot 0
    GameCore::FixedPoint m_Amount;  // offset 0x8
};
}
#endif // XP2 scaffold
