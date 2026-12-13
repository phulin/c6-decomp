#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitMaintenanceDiscount
namespace GameCore::AI {
class AdjustUnitMaintenanceDiscount : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20cedd0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20ceec0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct MaintenanceData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitMaintenanceDiscount::MaintenanceData
namespace GameCore::AI {
struct AdjustUnitMaintenanceDiscount::MaintenanceData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20df1e0
    MaintenanceData();
    // XP2 declaration 0x20e1ae0
    virtual ~MaintenanceData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
