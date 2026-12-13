#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityAmenetiesGovEffect
namespace GameCore::AI {
class AdjustCityAmenetiesGovEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20bfab0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20bfba0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct CityAmenetiesData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityAmenetiesGovEffect::CityAmenetiesData
namespace GameCore::AI {
struct AdjustCityAmenetiesGovEffect::CityAmenetiesData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20ddb60
    CityAmenetiesData();
    // XP2 declaration 0x20e0e50
    virtual ~CityAmenetiesData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
