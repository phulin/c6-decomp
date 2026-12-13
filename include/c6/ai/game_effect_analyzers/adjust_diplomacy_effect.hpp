#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustDiplomacyEffect
namespace GameCore::AI {
class AdjustDiplomacyEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c4f20
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c5010
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct DiplomacyData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustDiplomacyEffect::DiplomacyData
namespace GameCore::AI {
struct AdjustDiplomacyEffect::DiplomacyData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20de460
    DiplomacyData();
    // XP2 declaration 0x20e1370
    virtual ~DiplomacyData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
