#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustBuildingProductionEffect : public GameEffectAnalysis {
public:
    class BuildingProductionData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

class AdjustBuildingProductionEffect::BuildingProductionData : public GameEffectAnalysis::AnalysisData {
public:
    BuildingProductionData();
    ~BuildingProductionData() override;
private:
    friend class AdjustBuildingProductionEffect;
    BuildingTypes m_building;  // 0x8
    DistrictTypes m_district;  // 0xc
    FixedPoint m_multiplier;  // 0x10
    bool m_requiresPlacement;  // 0x14
    bool m_alreadyBuilt;  // 0x15
    TechTypes m_requiredTech;  // 0x18
    CivicTypes m_requiredCivic;  // 0x1c
    DistrictTypes m_requiredDistrict;  // 0x20
};

} // namespace GameCore::AI
