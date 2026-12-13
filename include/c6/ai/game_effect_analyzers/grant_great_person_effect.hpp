#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::GrantGreatPersonEffect
namespace GameCore::AI {
class GrantGreatPersonEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d4fd0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d50a0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct GrantGreatPersonData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GrantGreatPersonEffect::GrantGreatPersonData
namespace GameCore::AI {
struct GrantGreatPersonEffect::GrantGreatPersonData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e0030
    GrantGreatPersonData();
    // XP2 declaration 0x20e2100
    virtual ~GrantGreatPersonData();  // virtual slot 0
    GameCore::GreatPersonClassTypes m_gpClass;  // offset 0x8
};
}
#endif // XP2 scaffold
