#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustAllianceEnvoysEffect
namespace GameCore::AI {
class AdjustAllianceEnvoysEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20dbbc0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20dbcb0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct AllianceEnvoysData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustAllianceEnvoysEffect::AllianceEnvoysData
namespace GameCore::AI {
struct AdjustAllianceEnvoysEffect::AllianceEnvoysData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e0b20
    AllianceEnvoysData();
    // XP2 declaration 0x20e2af0
    virtual ~AllianceEnvoysData();  // virtual slot 0
    int m_Amount;  // offset 0x8
};
}
#endif // XP2 scaffold
