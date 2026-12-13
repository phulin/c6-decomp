#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustGreatPersonPtsPercentEffect
namespace GameCore::AI {
class AdjustGreatPersonPtsPercentEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c6460
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c6550
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct GreatPersonData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustGreatPersonPtsPercentEffect::GreatPersonData
namespace GameCore::AI {
struct AdjustGreatPersonPtsPercentEffect::GreatPersonData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20de740
    GreatPersonData();
    // XP2 declaration 0x20e14d0
    virtual ~GreatPersonData();  // virtual slot 0
    GameCore::GreatPersonClassTypes m_greatPerson;  // offset 0x8
    int m_amount;  // offset 0xc
};
}
#endif // XP2 scaffold
