#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerResourceStockpileCapEffect
namespace GameCore::AI {
class AdjustPlayerResourceStockpileCapEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d4130
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d4260
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct StockpileData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerResourceStockpileCapEffect::StockpileData
namespace GameCore::AI {
struct AdjustPlayerResourceStockpileCapEffect::StockpileData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dfe00
    StockpileData();
    // XP2 declaration 0x20e2020
    virtual ~StockpileData();  // virtual slot 0
    int m_amount;  // offset 0x8
    GameCore::ResourceTypes m_resource;  // offset 0xc
};
}
#endif // XP2 scaffold
