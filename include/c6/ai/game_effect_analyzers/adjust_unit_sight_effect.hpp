#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitSightEffect
namespace GameCore::AI {
class AdjustUnitSightEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d0250
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d0340
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct SightData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitSightEffect::SightData
namespace GameCore::AI {
struct AdjustUnitSightEffect::SightData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20df3e0
    SightData();
    // XP2 declaration 0x20e1be0
    virtual ~SightData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
