#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::PlayerTourismEffect
namespace GameCore::AI {
class PlayerTourismEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20caf70
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20cb0b0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct TourismData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlayerTourismEffect::TourismData
namespace GameCore::AI {
struct PlayerTourismEffect::TourismData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dec60
    TourismData();
    // XP2 declaration 0x20e1810
    virtual ~TourismData();  // virtual slot 0
    GameCore::FixedPoint m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
