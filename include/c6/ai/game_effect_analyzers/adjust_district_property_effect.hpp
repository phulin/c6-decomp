#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustDistrictPropertyEffect
namespace GameCore::AI {
class AdjustDistrictPropertyEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c5450
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c5760
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct DistrictPropertyData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustDistrictPropertyEffect::DistrictPropertyData
namespace GameCore::AI {
struct AdjustDistrictPropertyEffect::DistrictPropertyData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20de5d0
    DistrictPropertyData();
    // XP2 declaration 0x20e13d0
    virtual ~DistrictPropertyData();  // virtual slot 0
    uint m_key;  // offset 0x8
    int m_amount;  // offset 0xc
};
}
#endif // XP2 scaffold
