#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustGreatPersonBonusEffect
namespace GameCore::AI {
class AdjustGreatPersonBonusEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c86e0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c8880
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct GpBonusData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustGreatPersonBonusEffect::GpBonusData
namespace GameCore::AI {
struct AdjustGreatPersonBonusEffect::GpBonusData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dea70
    GpBonusData();
    // XP2 declaration 0x20e1670
    virtual ~GpBonusData();  // virtual slot 0
    GameCore::FixedPoint m_percentageBonus;  // offset 0x8
    GameCore::GovernmentBonusTypes m_bonusType;  // offset 0xc
};
}
#endif // XP2 scaffold
