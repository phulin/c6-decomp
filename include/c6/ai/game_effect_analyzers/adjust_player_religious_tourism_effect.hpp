#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerReligiousTourismEffect
namespace GameCore::AI {
class AdjustPlayerReligiousTourismEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c9ed0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c9fa0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct TourismData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerReligiousTourismEffect::TourismData
namespace GameCore::AI {
struct AdjustPlayerReligiousTourismEffect::TourismData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20deb20
    TourismData();
    // XP2 declaration 0x20e16f0
    virtual ~TourismData();  // virtual slot 0
    bool m_enable;  // offset 0x8
};
}
#endif // XP2 scaffold
