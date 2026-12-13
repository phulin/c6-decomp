#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitRockBandTourismBomValuePeaceEffect
namespace GameCore::AI {
class AdjustUnitRockBandTourismBomValuePeaceEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20cfc70
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20cfd60
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct RockBandPeaceData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitRockBandTourismBomValuePeaceEffect::RockBandPeaceData
namespace GameCore::AI {
struct AdjustUnitRockBandTourismBomValuePeaceEffect::RockBandPeaceData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20df3a0
    RockBandPeaceData();
    // XP2 declaration 0x20e1ba0
    virtual ~RockBandPeaceData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
