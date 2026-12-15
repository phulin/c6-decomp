#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustUnitMaintenanceDiscount : public GameEffectAnalysis {
public:
    class MaintenanceData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

class AdjustUnitMaintenanceDiscount::MaintenanceData : public GameEffectAnalysis::AnalysisData {
public:
    MaintenanceData();
    ~MaintenanceData() override;
private:
    friend class AdjustUnitMaintenanceDiscount;
    int m_amount;  // 0x8
};

} // namespace GameCore::AI
