#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustInfluencePointsPerTurnEffect
namespace GameCore::AI {
class AdjustInfluencePointsPerTurnEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c9af0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c9be0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct InfluenceData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustInfluencePointsPerTurnEffect::InfluenceData
namespace GameCore::AI {
struct AdjustInfluencePointsPerTurnEffect::InfluenceData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20deb00
    InfluenceData();
    // XP2 declaration 0x20e16d0
    virtual ~InfluenceData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
