#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustWmdCountEffect
namespace GameCore::AI {
class AdjustWmdCountEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d0450
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d0580
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct WmdData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustWmdCountEffect::WmdData
namespace GameCore::AI {
struct AdjustWmdCountEffect::WmdData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20df500
    WmdData();
    // XP2 declaration 0x20e1c10
    virtual ~WmdData();  // virtual slot 0
    int m_amount;  // offset 0x8
    GameCore::WMDTypes m_bombType;  // offset 0xc
};
}
#endif // XP2 scaffold
