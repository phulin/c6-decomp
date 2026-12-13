#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustGreatPersonPtsEffect
namespace GameCore::AI {
class AdjustGreatPersonPtsEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c6260
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c6390
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct GreatPersonData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustGreatPersonPtsEffect::GreatPersonData
namespace GameCore::AI {
struct AdjustGreatPersonPtsEffect::GreatPersonData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20de6b0
    GreatPersonData();
    // XP2 declaration 0x20e14b0
    virtual ~GreatPersonData();  // virtual slot 0
    GameCore::GreatPersonClassTypes m_greatPerson;  // offset 0x8
    int m_amount;  // offset 0xc
};
}
#endif // XP2 scaffold
