#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustAllianceTourismEffect
namespace GameCore::AI {
class AdjustAllianceTourismEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20dc3a0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20dc4d0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct AllianceTourismData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustAllianceTourismEffect::AllianceTourismData
namespace GameCore::AI {
struct AdjustAllianceTourismEffect::AllianceTourismData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e0ba0
    AllianceTourismData();
    // XP2 declaration 0x20e2b70
    virtual ~AllianceTourismData();  // virtual slot 0
    GameCore::FixedPoint m_Amount;  // offset 0x8
};
}
#endif // XP2 scaffold
