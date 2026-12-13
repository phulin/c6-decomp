#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustDistrictGreatPersonEffect
namespace GameCore::AI {
class AdjustDistrictGreatPersonEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c51a0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c52f0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
    // XP2 declaration 0x20c53a0
    virtual bool AnalyzeDefault(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData) const;  // virtual slot 2
private:
    struct DistrictGppData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustDistrictGreatPersonEffect::DistrictGppData
namespace GameCore::AI {
struct AdjustDistrictGreatPersonEffect::DistrictGppData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20de590
    DistrictGppData();
    // XP2 declaration 0x20e13b0
    virtual ~DistrictGppData();  // virtual slot 0
    GameCore::GreatPersonClassTypes m_gppType;  // offset 0x8
    GameCore::PseudoYieldTypes m_gppYieldType;  // offset 0xc
    int m_amount;  // offset 0x10
};
}
#endif // XP2 scaffold
