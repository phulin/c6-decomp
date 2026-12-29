#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameCore::AI {

class AddReligiousBuildingEffect : public GameCore::AI::GameEffectAnalysis {
    struct BuildingData;
    struct BuildingData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::BuildingTypes m_religiousBuilding;
    };
public:
    // XP2 declaration 0x20bd670
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20bd740
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AddReligiousBuildingMultEffect : public GameCore::AI::GameEffectAnalysis {
    struct BuildingData;
    struct BuildingData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
        bool m_founderOnly;
        GameCore::YieldTypes m_yield;
    };
public:
    // XP2 declaration 0x20bd8c0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20bd990
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AddReligiousUnitEffect : public GameCore::AI::GameEffectAnalysis {
    struct UnitData;
    struct UnitData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::UnitTypes m_religiousUnit;
    };
public:
    // XP2 declaration 0x20bd9b0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20bda80
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"

namespace GameCore::AI {

class AdjustBarbarianCombatEffect : public GameCore::AI::GameEffectAnalysis {
    struct CombatAdjustmentData;
    struct CombatAdjustmentData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::FixedPoint m_multiplier;
    };
public:
    // XP2 declaration 0x20d3150
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d32a0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustBuildingHousingEffect : public GameCore::AI::GameEffectAnalysis {
    struct HousingAdjustmentData;
    struct HousingAdjustmentData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20d3470
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d3560
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustBuildingProductionEffect : public GameCore::AI::GameEffectAnalysis {
    struct BuildingProductionData;
    struct BuildingProductionData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::BuildingTypes m_building;
        GameCore::DistrictTypes m_district;
        GameCore::FixedPoint m_multiplier;
        bool m_requiresPlacement;
        bool m_alreadyBuilt;
        GameCore::TechTypes m_requiredTech;
        GameCore::CivicTypes m_requiredCivic;
        GameCore::DistrictTypes m_requiredDistrict;
    };
public:
    // XP2 declaration 0x20bdc00
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20bdf20
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustBuildingPurchaseCostEffect : public GameCore::AI::GameEffectAnalysis {
    struct BuildingPurchaseData;
    struct BuildingPurchaseData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20be480
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20be570
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustBuildingYieldEffect : public GameCore::AI::GameEffectAnalysis {
    struct BuildingYieldData;
    struct BuildingYieldData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::BuildingTypes m_building;
        GameCore::YieldTypes m_yield;
        int m_amount;
    };
public:
    // XP2 declaration 0x20be770
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20be900
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustBuildingYieldModifier : public GameCore::AI::GameEffectAnalysis {
    struct BuildingYieldData;
    struct BuildingYieldData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::BuildingTypes m_building;
        GameCore::YieldTypes m_yield;
        GameCore::FixedPoint m_amount;
    };
public:
    // XP2 declaration 0x20bea50
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20bec20
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustBuildingYieldForDistrictEffect : public GameCore::AI::GameEffectAnalysis {
    struct DistrictYieldData;
    struct DistrictYieldData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::DistrictTypes m_district;
        GameCore::YieldTypes m_yield;
        GameCore::FixedPoint m_amount;
    };
public:
    // XP2 declaration 0x20bed20
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20beef0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustCityAirDefenseEffect : public GameCore::AI::GameEffectAnalysis {
    struct AirDefenseData;
    struct AirDefenseData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::FixedPoint m_amount;
    };
public:
    // XP2 declaration 0x20bf170
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20bf2b0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustCityAmenetiesEffect : public GameCore::AI::GameEffectAnalysis {
    struct CityAmenetiesData;
    struct CityAmenetiesData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20bf900
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20bf9f0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustCityAmenetiesGovEffect : public GameCore::AI::GameEffectAnalysis {
    struct CityAmenetiesData;
    struct CityAmenetiesData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20bfab0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20bfba0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustCityAttacksEffect : public GameCore::AI::GameEffectAnalysis {
    struct CityAttacksData;
    struct CityAttacksData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20bfc60
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20bfd50
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustCityCombatBonusEffect : public GameCore::AI::GameEffectAnalysis {
    struct CityCombatData;
    struct CityCombatData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20bff30
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c0020
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustCityCorpsArmyProductionEffect : public GameCore::AI::GameEffectAnalysis {
    struct CorpsDiscountData;
    struct CorpsDiscountData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::FixedPoint m_amount;
        GameCore::DomainTypes m_domain;
    };
public:
    // XP2 declaration 0x20c0130
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c02d0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustCityBorderEffect : public GameCore::AI::GameEffectAnalysis {
    struct CultureYieldData;
    struct CultureYieldData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::FixedPoint m_percentIncrease;
    };
public:
    // XP2 declaration 0x20c0410
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c0550
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustCityEntertainmentEffect : public GameCore::AI::GameEffectAnalysis {
    struct EntertainmentData;
    struct EntertainmentData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20c06b0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c07a0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustCityExtraAccumulationEffect : public GameCore::AI::GameEffectAnalysis {
    struct CityAccumulationData;
    struct CityAccumulationData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20c0830
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c0920
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustCityExtraAmenityForLuxuryDiversityEffect : public GameCore::AI::GameEffectAnalysis {
    struct LuxuryDiversityData;
    struct LuxuryDiversityData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20c0a90
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c0b80
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustCityFreePowerEffect : public GameCore::AI::GameEffectAnalysis {
    struct FreePowerData;
    struct FreePowerData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20c0c50
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c0d40
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustCityGreatPersonEffect : public GameCore::AI::GameEffectAnalysis {
    struct GreatPersonData;
    struct GreatPersonData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::FixedPoint m_percentIncrease;
    };
public:
    // XP2 declaration 0x20c0de0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c0f30
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustCityDistrictYieldEffect : public GameCore::AI::GameEffectAnalysis {
    struct DistrictYieldData;
    struct DistrictYieldData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
        GameCore::YieldTypes m_yield;
    };
public:
    // XP2 declaration 0x20c3c50
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c42b0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustCityPopulationYieldEffect : public GameCore::AI::GameEffectAnalysis {
    struct PopulationYieldData;
    struct PopulationYieldData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
        GameCore::YieldTypes m_yield;
    };
public:
    // XP2 declaration 0x20c43f0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c4520
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustCityPopulationGoldEffect : public GameCore::AI::GameEffectAnalysis {
    struct PopulationGoldData;
    struct PopulationGoldData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20c4650
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c4740
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustCityYieldPerTerrainClassEffect : public GameCore::AI::GameEffectAnalysis {
    struct YieldTerrainClassData;
    struct YieldTerrainClassData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
        GameCore::ImprovementTypes m_improvement;
        GameCore::YieldTypes m_yield;
    };
public:
    // XP2 declaration 0x20c4870
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c49f0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustCivicBoostEffect : public GameCore::AI::GameEffectAnalysis {
    struct ExtraBoostData;
    struct ExtraBoostData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20c4b20
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c4c10
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustTechBoostEffect : public GameCore::AI::GameEffectAnalysis {
    struct ExtraBoostData;
    struct ExtraBoostData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20c4d20
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c4e10
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustCityEraTagUnitProductionEffect : public GameCore::AI::GameEffectAnalysis {
    struct EraTagData;
    struct EraTagData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::EraTypes m_EraType;
        GameCore::UnitPromotionClassTypes m_ClassTag;
        int m_Amount;
    };
public:
    // XP2 declaration 0x20db4e0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20db650
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustCityGrowthEffect : public GameCore::AI::GameEffectAnalysis {
    struct CityGrowthData;
    struct CityGrowthData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::FixedPoint m_multiplier;
    };
public:
    // XP2 declaration 0x20c10a0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c11e0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustCityIgnoreStrategicsEffect : public GameCore::AI::GameEffectAnalysis {
    struct IgnoreData;
    struct IgnoreData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        bool m_shouldIgnore;
    };
public:
    // XP2 declaration 0x20c1300
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c13d0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustCityInnerDefenseEffect : public GameCore::AI::GameEffectAnalysis {
    struct InnerDefenseData;
    struct InnerDefenseData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20c1590
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c1680
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustCityOuterDefenseEffect : public GameCore::AI::GameEffectAnalysis {
    struct OuterDefenseData;
    struct OuterDefenseData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_multiplier;
    };
public:
    // XP2 declaration 0x20c1720
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c1810
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustCityPopulationEffect : public GameCore::AI::GameEffectAnalysis {
    struct CityPopData;
    struct CityPopData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20c1860
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c1950
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustCityProductionBuilding : public GameCore::AI::GameEffectAnalysis {
    struct ProductionChange;
    struct ProductionChange : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20c1a40
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c1b30
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustCityProductionDistrict : public GameCore::AI::GameEffectAnalysis {
    struct ProductionChange;
    struct ProductionChange : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20c1c00
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c1cf0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustCityProductionUnit : public GameCore::AI::GameEffectAnalysis {
    struct ProductionChange;
    struct ProductionChange : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20c1dc0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c1eb0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::AI {

class AdjustCityPropertyEffect : public GameCore::AI::GameEffectAnalysis {
    struct CityPropertyData;
    struct CityPropertyData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        uint m_key;
        int m_amount;
    };
public:
    // XP2 declaration 0x20c1f80
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c20e0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustCityRangeStrikeEffect : public GameCore::AI::GameEffectAnalysis {
    struct CityRangeStrikeData;
    struct CityRangeStrikeData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_multiplier;
    };
public:
    // XP2 declaration 0x20c20f0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c21e0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustCityReligiousPressureEffect : public GameCore::AI::GameEffectAnalysis {
    struct CityReligionData;
    struct CityReligionData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::FixedPoint m_amount;
    };
public:
    // XP2 declaration 0x20c2280
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c23c0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustCitySiegeProtectionEffect : public GameCore::AI::GameEffectAnalysis {
    struct CitySiegeData;
    struct CitySiegeData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        bool m_protect;
    };
public:
    // XP2 declaration 0x20c2490
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c2560
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustCitySpyDefenseEffect : public GameCore::AI::GameEffectAnalysis {
    struct CitySpyData;
    struct CitySpyData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::FixedPoint m_amount;
    };
public:
    // XP2 declaration 0x20c2670
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c2780
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustCityTourismEffect : public GameCore::AI::GameEffectAnalysis {
    struct CityTourismData;
    struct CityTourismData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::FixedPoint m_multiplier;
        GameCore::ImprovementTypes m_improvement;
        GameCore::GreatWorkObjectTypes m_greatWorkType;
        bool m_effectsWonders;
    };
public:
    // XP2 declaration 0x20c28a0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c2a80
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustCityTourismImprovementsEffect : public GameCore::AI::GameEffectAnalysis {
    struct CityTourismImprovementData;
    struct CityTourismImprovementData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20c2bc0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c2cb0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustCityTourismInEraEffect : public GameCore::AI::GameEffectAnalysis {
    struct CityTourismData;
    struct CityTourismData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_multiplier;
        GameCore::EraTypes m_era;
    };
public:
    // XP2 declaration 0x20c2dc0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c2ef0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustCityTourismPerFeatureEffect : public GameCore::AI::GameEffectAnalysis {
    struct CityTourismFeatureData;
    struct CityTourismFeatureData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_Amount;
    };
public:
    // XP2 declaration 0x20c3090
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c3180
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustCityTradeYieldPerDestLuxuryInternational : public GameCore::AI::GameEffectAnalysis {
    struct CityTradeYieldChangeData;
    struct CityTradeYieldChangeData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::YieldTypes m_YieldType;
        int m_Amount;
    };
public:
    // XP2 declaration 0x20d81d0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d8300
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustCityTradeYieldPerDestStrategicInternational : public GameCore::AI::GameEffectAnalysis {
    struct CityTradeYieldChangeData;
    struct CityTradeYieldChangeData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::YieldTypes m_YieldType;
        int m_Amount;
    };
public:
    // XP2 declaration 0x20d83d0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d8500
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustCityUnitProductionEffect : public GameCore::AI::GameEffectAnalysis {
    struct CityUnitsData;
    struct CityUnitsData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::FixedPoint m_amount;
        GameCore::EraTypes m_startEra;
        GameCore::EraTypes m_endEra;
    };
public:
    // XP2 declaration 0x20bf380
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20bf540
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustCityUnitDomainProductionEffect : public GameCore::AI::GameEffectAnalysis {
    struct CityUnitsDomainData;
    struct CityUnitsDomainData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
        GameCore::DomainTypes m_domain;
    };
public:
    // XP2 declaration 0x20bf690
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20bf7e0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustCityYieldEffect : public GameCore::AI::GameEffectAnalysis {
    struct YieldChangeData;
    struct YieldChangeData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_multiplier;
        GameCore::YieldTypes m_yield;
    };
public:
    // XP2 declaration 0x20c32d0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c3400
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustCityYieldModifierEffect : public GameCore::AI::GameEffectAnalysis {
    struct YieldModifierData;
    struct YieldModifierData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_multiplier;
        GameCore::YieldTypes m_yield;
    };
public:
    // XP2 declaration 0x20c34d0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c3600
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustBanCityProductionEffect : public GameCore::AI::GameEffectAnalysis {
    struct ProductionData;
    struct ProductionData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::BuildingTypes bannedBuilding;
        GameCore::DistrictTypes bannedDistrict;
        GameCore::ProjectTypes bannedProject;
        bool banAllDistrictBuildings;
    };
public:
    // XP2 declaration 0x20c3700
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c3860
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustBanResourceEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20e0c10
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c3af0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustBlockUnitEntryEffect : public GameCore::AI::GameEffectAnalysis {
    struct BlockUnitEntryData;
    struct BlockUnitEntryData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::UnitTypes m_unit;
    };
public:
    // XP2 declaration 0x20c3d80
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c3e50
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustDiplomacyEffect : public GameCore::AI::GameEffectAnalysis {
    struct DiplomacyData;
    struct DiplomacyData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20c4f20
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c5010
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustDistrictCreationEffect : public GameCore::AI::GameEffectAnalysis {
    struct DistrictCreationData;
    struct DistrictCreationData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::YieldTypes m_yield;
        GameCore::DistrictTypes m_district;
        int m_amount;
        bool m_yieldFromAppeal;
        bool m_replaceImprovement;
        GameCore::ImprovementTypes m_improvement;
    };
public:
    // XP2 declaration 0x20c6df0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c7020
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustDiplomaticBuildingFavorPerTurnEffect : public GameCore::AI::GameEffectAnalysis {
    struct BuildingFavorPerTurnData;
    struct BuildingFavorPerTurnData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
        GameCore::BuildingTypes m_building;
    };
public:
    // XP2 declaration 0x20c71b0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c72e0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustDiplomaticFavorEffect : public GameCore::AI::GameEffectAnalysis {
    struct PlayerFavorData;
    struct PlayerFavorData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20c74b0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c75a0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustDiplomaticFavorPerTurnEffect : public GameCore::AI::GameEffectAnalysis {
    struct FavorPerTurnData;
    struct FavorPerTurnData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20c7670
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c7760
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustDiplomaticPointsEffect : public GameCore::AI::GameEffectAnalysis {
    struct DiploPointsData;
    struct DiploPointsData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20c7870
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c7960
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustDistrictAmenityEffect : public GameCore::AI::GameEffectAnalysis {
    struct DistrictAmenityData;
    struct DistrictAmenityData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20c5020
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c5110
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustDistrictFeaturesEffect : public GameCore::AI::GameEffectAnalysis {
    struct DistrictFeatureData;
    struct DistrictFeatureData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::DistrictTypes m_district;
        GameCore::FeatureTypes m_feature;
    };
public:
    // XP2 declaration 0x20d06c0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d07e0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustDistrictGreatPersonEffect : public GameCore::AI::GameEffectAnalysis {
    struct DistrictGppData;
    struct DistrictGppData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::GreatPersonClassTypes m_gppType;
        GameCore::PseudoYieldTypes m_gppYieldType;
        int m_amount;
    };
public:
    // XP2 declaration 0x20c51a0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c52f0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    // XP2 declaration 0x20c53a0
    virtual bool AnalyzeDefault(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustDistrictHousingEffect : public GameCore::AI::GameEffectAnalysis {
    struct DistrictHousingData;
    struct DistrictHousingData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20c55b0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c56a0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustDistrictProductionEffect : public GameCore::AI::GameEffectAnalysis {
    struct DistrictProductionData;
    struct DistrictProductionData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::DistrictTypes DistrictType;
        int ProductionModifier;
    };
public:
    // XP2 declaration 0x20d85d0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d8700
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustDistrictPropertyEffect : public GameCore::AI::GameEffectAnalysis {
    struct DistrictPropertyData;
    struct DistrictPropertyData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        uint m_key;
        int m_amount;
    };
public:
    // XP2 declaration 0x20c5450
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c5760
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustDistrictYieldAppealEffect : public GameCore::AI::GameEffectAnalysis {
    struct YieldModifierData;
    struct YieldModifierData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
        int m_requiredAppeal;
        GameCore::YieldTypes m_yield;
    };
public:
    // XP2 declaration 0x20c5770
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c5900
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustDistrictBaseYieldEffect : public GameCore::AI::GameEffectAnalysis {
    struct YieldModifierData;
    struct YieldModifierData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
        GameCore::YieldTypes m_yield;
    };
public:
    // XP2 declaration 0x20c5a50
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c5b80
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustDistrictYieldChangeEffect : public GameCore::AI::GameEffectAnalysis {
    struct YieldModifierData;
    struct YieldModifierData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
        GameCore::YieldTypes m_yield;
    };
public:
    // XP2 declaration 0x20c5c50
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c5d80
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustDistrictYieldModifierEffect : public GameCore::AI::GameEffectAnalysis {
    struct YieldModifierData;
    struct YieldModifierData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_multiplier;
        GameCore::YieldTypes m_yield;
    };
public:
    // XP2 declaration 0x20c5e90
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c5fc0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustDuplicateFirstInfluenceTokenEffect : public GameCore::AI::GameEffectAnalysis {
    struct TokenData;
    struct TokenData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_Amount;
    };
public:
    // XP2 declaration 0x20d8810
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d8900
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustDuplicateInfluenceTokenRivalEffect : public GameCore::AI::GameEffectAnalysis {
    struct TokenData;
    struct TokenData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_Amount;
    };
public:
    // XP2 declaration 0x20d8a10
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d8b00
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustGreatPersonPatronageEffect : public GameCore::AI::GameEffectAnalysis {
    struct PatronageData;
    struct PatronageData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::YieldTypes yieldType;
        int m_amount;
    };
public:
    // XP2 declaration 0x20d3610
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d3740
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustPlayerBuffUnitProductionYieldEffect : public GameCore::AI::GameEffectAnalysis {
    struct ProductionYieldData;
    struct ProductionYieldData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::YieldTypes yieldType;
        int m_amount;
    };
public:
    // XP2 declaration 0x20d38f0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d3a20
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustEraScoreCivicBoostEffect : public GameCore::AI::GameEffectAnalysis {
    struct EraScoreData;
    struct EraScoreData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20d3d30
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d3e20
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustEraScoreTechBoostEffect : public GameCore::AI::GameEffectAnalysis {
    struct EraScoreData;
    struct EraScoreData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20d3f30
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d4020
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustPlayerResourceStockpileCapEffect : public GameCore::AI::GameEffectAnalysis {
    struct StockpileData;
    struct StockpileData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
        GameCore::ResourceTypes m_resource;
    };
public:
    // XP2 declaration 0x20d4130
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d4260
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustPlayerValidBuildingEffect : public GameCore::AI::GameEffectAnalysis {
    struct ValidBuildingData;
    struct ValidBuildingData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::BuildingTypes m_building;
    };
public:
    // XP2 declaration 0x20d4420
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d44f0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustExtraUnitEffect : public GameCore::AI::GameEffectAnalysis {
    struct ExtraUnitData;
    struct ExtraUnitData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_extraCopies;
        GameCore::UnitTypes m_unit;
    };
public:
    // XP2 declaration 0x20d4670
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d47a0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustFullAccessStrategicEffect : public GameCore::AI::GameEffectAnalysis {
    struct FullAccessData;
    struct FullAccessData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        bool m_Access;
    };
public:
    // XP2 declaration 0x20d8cc0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d8d80
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustFaithDispersalEffect : public GameCore::AI::GameEffectAnalysis {
    struct FaithDispersalData;
    struct FaithDispersalData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20c7ca0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c7d90
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustGamePropertyEffect : public GameCore::AI::GameEffectAnalysis {
    struct GamePropertyData;
    struct GamePropertyData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        uint m_key;
        int m_amount;
    };
public:
    // XP2 declaration 0x20c60f0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c6250
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustGovernmentSlotsEffect : public GameCore::AI::GameEffectAnalysis {
    struct GovernmentData;
    struct GovernmentData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::GovernmentSlotTypes m_slotType;
    };
public:
    // XP2 declaration 0x20c7ec0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c7f90
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustGovernorPointsEffect : public GameCore::AI::GameEffectAnalysis {
    struct GovernorData;
    struct GovernorData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20c8130
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c8220
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustGrievanceGenerationEffect : public GameCore::AI::GameEffectAnalysis {
    struct GrievanceData;
    struct GrievanceData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20c8330
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c8420
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustGreatPersonBonusEffect : public GameCore::AI::GameEffectAnalysis {
    struct GpBonusData;
    struct GpBonusData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::FixedPoint m_percentageBonus;
        GameCore::GovernmentBonusTypes m_bonusType;
    };
public:
    // XP2 declaration 0x20c86e0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c8880
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustGreatPersonPtsEffect : public GameCore::AI::GameEffectAnalysis {
    struct GreatPersonData;
    struct GreatPersonData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::GreatPersonClassTypes m_greatPerson;
        int m_amount;
    };
public:
    // XP2 declaration 0x20c6260
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c6390
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustGreatPersonPtsPercentEffect : public GameCore::AI::GameEffectAnalysis {
    struct GreatPersonData;
    struct GreatPersonData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::GreatPersonClassTypes m_greatPerson;
        int m_amount;
    };
public:
    // XP2 declaration 0x20c6460
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c6550
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustGovernmentSlotsAllPlayersEffect : public GameCore::AI::GameEffectAnalysis {
    struct GovernmentData;
    struct GovernmentData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
        GameCore::GovernmentSlotTypes m_slotType;
    };
public:
    // XP2 declaration 0x20c6690
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c67c0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustImprovementAmenityEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c6a30
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c6a40
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustHappinessEffect : public GameCore::AI::GameEffectAnalysis {
    struct HappyData;
    struct HappyData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20c9510
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c9600
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustHealingFromDispersalEffect : public GameCore::AI::GameEffectAnalysis {
    struct DispersalHealingData;
    struct DispersalHealingData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20c9710
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c9800
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustNoCapResourceEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c9970
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c9980
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustIgnoreZocEffect : public GameCore::AI::GameEffectAnalysis {
    struct IgnoreData;
    struct IgnoreData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        bool m_ignore;
    };
public:
    // XP2 declaration 0x20cea20
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20ceae0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustParadropEffect : public GameCore::AI::GameEffectAnalysis {
    struct ParadropData;
    struct ParadropData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        bool m_paradrop;
    };
public:
    // XP2 declaration 0x20cec00
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20cecc0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustImprovementPropertyEffect : public GameCore::AI::GameEffectAnalysis {
    struct ImprovementPropertyData;
    struct ImprovementPropertyData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        uint m_key;
        int m_amount;
    };
public:
    // XP2 declaration 0x20c6ad0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c6c30
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustImprovementHousingEffect : public GameCore::AI::GameEffectAnalysis {
    struct ImprovementHousingData;
    struct ImprovementHousingData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20c6c40
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c6d30
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustInfluencePointsPerTurnEffect : public GameCore::AI::GameEffectAnalysis {
    struct InfluenceData;
    struct InfluenceData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20c9af0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c9be0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustNoGreatPersonPtsEffect : public GameCore::AI::GameEffectAnalysis {
    struct GreatPersonData;
public:
    // XP2 declaration 0x20c9cf0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c9d00
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustInvalidTerrainEffect : public GameCore::AI::GameEffectAnalysis {
    struct TerrainData;
    struct TerrainData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::TerrainTypes m_terrain;
    };
public:
    // XP2 declaration 0x20cf2c0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20cf390
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustMoveAndAttackEffect : public GameCore::AI::GameEffectAnalysis {
    struct AttackData;
    struct AttackData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        bool m_enable;
    };
public:
    // XP2 declaration 0x20cf0e0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20cf1a0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustNumberStolenTechsEffect : public GameCore::AI::GameEffectAnalysis {
    struct SpyBonusData;
    struct SpyBonusData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_Amount;
    };
public:
    // XP2 declaration 0x20d91d0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d92c0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustOpenBordersInfluenceEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d8ef0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d8f00
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustPillageImprovementModEffect : public GameCore::AI::GameEffectAnalysis {
    struct PillageModData;
    struct PillageModData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_Amount;
    };
public:
    // XP2 declaration 0x20dacf0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20dade0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustPlayerDistrictPilliageModEffect : public GameCore::AI::GameEffectAnalysis {
    struct PillageModData;
    struct PillageModData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_Amount;
    };
public:
    // XP2 declaration 0x20da2a0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20da390
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustUnitNoForeignSpreadEffect : public GameCore::AI::GameEffectAnalysis {
    struct ForeignSpreadData;
    struct ForeignSpreadData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        bool m_noSpread;
    };
public:
    // XP2 declaration 0x20da5d0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20da6a0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustPlayerPropertyEffect : public GameCore::AI::GameEffectAnalysis {
    struct PlayerPropertyData;
    struct PlayerPropertyData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        uint m_key;
        int m_amount;
    };
public:
    // XP2 declaration 0x20ca530
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20ca690
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustPlayerReligiousTourismEffect : public GameCore::AI::GameEffectAnalysis {
    struct TourismData;
    struct TourismData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        bool m_enable;
    };
public:
    // XP2 declaration 0x20c9ed0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c9fa0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustPlayerTradeRouteFavorEffect : public GameCore::AI::GameEffectAnalysis {
    struct TradeData;
    struct TradeData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20ca0f0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20ca1e0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustPlayerTradeRoutePlunderFavorEffect : public GameCore::AI::GameEffectAnalysis {
    struct TradeData;
    struct TradeData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20ca300
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20ca3f0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustPlayerTradeRouteDomesticEffect : public GameCore::AI::GameEffectAnalysis {
    struct TradeData;
    struct TradeData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_Amount;
        GameCore::YieldTypes m_Yield;
    };
public:
    // XP2 declaration 0x20da850
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20da980
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustPlayerTradeRouteForeignEffect : public GameCore::AI::GameEffectAnalysis {
    struct TradeData;
    struct TradeData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_Amount;
        GameCore::YieldTypes m_Yield;
    };
public:
    // XP2 declaration 0x20daaa0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20dabd0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustPlayerWarWearinessModEffect : public GameCore::AI::GameEffectAnalysis {
    struct WarWearinessData;
    struct WarWearinessData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        bool m_Halved;
        int m_Amount;
    };
public:
    // XP2 declaration 0x20db8c0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20dba60
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustAllianceEnvoysEffect : public GameCore::AI::GameEffectAnalysis {
    struct AllianceEnvoysData;
    struct AllianceEnvoysData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_Amount;
    };
public:
    // XP2 declaration 0x20dbbc0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20dbcb0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustAlliancePlayerStrengthEffect : public GameCore::AI::GameEffectAnalysis {
    struct AllianceStrengthData;
    struct AllianceStrengthData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_Amount;
    };
public:
    // XP2 declaration 0x20dbdb0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20dbea0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustAllianceResearchAgreementEffect : public GameCore::AI::GameEffectAnalysis {
    struct AllianceResearchData;
    struct AllianceResearchData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_Amount;
    };
public:
    // XP2 declaration 0x20dbfe0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20dc0d0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustAllianceScienceEffect : public GameCore::AI::GameEffectAnalysis {
    struct AllianceScienceData;
    struct AllianceScienceData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_Amount;
    };
public:
    // XP2 declaration 0x20dc1c0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20dc2b0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustAllianceTourismEffect : public GameCore::AI::GameEffectAnalysis {
    struct AllianceTourismData;
    struct AllianceTourismData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::FixedPoint m_Amount;
    };
public:
    // XP2 declaration 0x20dc3a0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20dc4d0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustAllianceYieldFromReligionEffect : public GameCore::AI::GameEffectAnalysis {
    struct AllianceYieldData;
    struct AllianceYieldData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::FixedPoint m_Amount;
    };
public:
    // XP2 declaration 0x20dc5e0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20dc710
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustPlayerYieldEffect : public GameCore::AI::GameEffectAnalysis {
    struct YieldChangeData;
    struct YieldChangeData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_multiplier;
        GameCore::YieldTypes m_yield;
    };
public:
    // XP2 declaration 0x20d7a40
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d7b70
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustPlayerYieldPerToken : public GameCore::AI::GameEffectAnalysis {
    struct PlayerYieldData;
    struct PlayerYieldData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::YieldTypes m_Yield;
        int m_amount;
    };
public:
    // XP2 declaration 0x20d9e00
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d9f30
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustPlayerYieldPerGreatPersonEffect : public GameCore::AI::GameEffectAnalysis {
    struct YieldChangeData;
    struct YieldChangeData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
        GameCore::YieldTypes m_yield;
        GameCore::ResourceTypes m_resource;
        GameCore::GreatPersonClassTypes m_gpType;
    };
public:
    // XP2 declaration 0x20d7c80
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d7e30
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustPlayerYieldPerTributaryEffect : public GameCore::AI::GameEffectAnalysis {
    struct YieldChangeData;
    struct YieldChangeData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
        GameCore::YieldTypes m_yield;
    };
public:
    // XP2 declaration 0x20d7f70
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d80a0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustPlayerYieldPerTributaryModEffect : public GameCore::AI::GameEffectAnalysis {
    struct YieldChangeData;
    struct YieldChangeData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::FixedPoint m_multiplier;
        GameCore::YieldTypes m_yield;
    };
public:
    // XP2 declaration 0x20da000
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20da170
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustPlotYieldEffect : public GameCore::AI::GameEffectAnalysis {
    struct AdjustYieldData;
    struct AdjustYieldData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
        GameCore::YieldTypes m_yield;
    };
public:
    // XP2 declaration 0x20cb200
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20cb330
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustProjectProductionEffect : public GameCore::AI::GameEffectAnalysis {
    struct ProjectProductionData;
    struct ProjectProductionData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::FixedPoint m_amount;
        GameCore::ProjectTypes m_project;
    };
public:
    // XP2 declaration 0x20cb460
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20cb5d0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustResourcePowerGovernorEffect : public GameCore::AI::GameEffectAnalysis {
    struct ResourcePowerGovernorData;
    struct ResourcePowerGovernorData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20cb990
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20cba80
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustPolicyAmenityEffect : public GameCore::AI::GameEffectAnalysis {
    struct PolicyAmenityData;
    struct PolicyAmenityData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20ca6a0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20ca790
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustPolicyHousingEffect : public GameCore::AI::GameEffectAnalysis {
    struct PolicyHousingData;
    struct PolicyHousingData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20ca820
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20ca910
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustPurchasePlotEffect : public GameCore::AI::GameEffectAnalysis {
    struct PurchasePlotData;
    struct PurchasePlotData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_multiplier;
    };
public:
    // XP2 declaration 0x20d6a60
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d6b50
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustResourceAccumulationEffect : public GameCore::AI::GameEffectAnalysis {
    struct PlayerResourceAccumulationtData;
    struct PlayerResourceAccumulationtData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
        GameCore::ResourceTypes eResource;
    };
public:
    // XP2 declaration 0x20d6c60
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d6d90
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustScienceVictoryPointsEffect : public GameCore::AI::GameEffectAnalysis {
    struct ScienceVictoryData;
    struct ScienceVictoryData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20d6f70
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d7060
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustRiverDistrictEffect : public GameCore::AI::GameEffectAnalysis {
    struct AdjustCostData;
    struct AdjustCostData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::FixedPoint m_amount;
    };
public:
    // XP2 declaration 0x20cbc10
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20cbd50
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustRiverWonderEffect : public GameCore::AI::GameEffectAnalysis {
    struct AdjustCostData;
    struct AdjustCostData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::FixedPoint m_amount;
    };
public:
    // XP2 declaration 0x20cbf20
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20cc060
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustSeeThroughEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20ce8f0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20ce930
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustSpaceRaceProductionEffect : public GameCore::AI::GameEffectAnalysis {
    struct AdjustSpaceRaceData;
    struct AdjustSpaceRaceData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::FixedPoint m_amount;
    };
public:
    // XP2 declaration 0x20cc220
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20cc360
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustSpyBonusEffect : public GameCore::AI::GameEffectAnalysis {
    struct SpyBonusData;
    struct SpyBonusData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        bool m_Offense;
        int m_Amount;
    };
public:
    // XP2 declaration 0x20d8f90
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d90c0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustTradeRouteCapacityEffect : public GameCore::AI::GameEffectAnalysis {
    struct TradeData;
    struct TradeData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20cc580
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20cc670
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustTradeRouteImmunityEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20cc6f0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20cc700
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustTradeRouteDestinationAllyEffect : public GameCore::AI::GameEffectAnalysis {
    struct TradeData;
    struct TradeData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
        GameCore::YieldTypes m_Yield;
    };
public:
    // XP2 declaration 0x20d9920
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d9a50
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustTradeRouteOriginAllyEffect : public GameCore::AI::GameEffectAnalysis {
    struct TradeData;
    struct TradeData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
        GameCore::YieldTypes m_Yield;
    };
public:
    // XP2 declaration 0x20d9b90
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d9cc0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustCitySpyYieldEffect : public GameCore::AI::GameEffectAnalysis {
    struct SpyYieldData;
    struct SpyYieldData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::FixedPoint m_percentage;
        GameCore::YieldTypes m_yield;
    };
public:
    // XP2 declaration 0x20d9470
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d95e0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustTradeRouteTourismEffect : public GameCore::AI::GameEffectAnalysis {
    struct TradeData;
    struct TradeData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20d9670
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d9760
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustTradeRouteYieldEffect : public GameCore::AI::GameEffectAnalysis {
    struct TradeData;
    struct TradeData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
        GameCore::YieldTypes m_yield;
        bool m_onOrigin;
        bool m_onDestination;
    };
public:
    // XP2 declaration 0x20cc7e0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20cc980
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustTradeRouteYieldOtherEffect : public GameCore::AI::GameEffectAnalysis {
    struct TradeData;
    struct TradeData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
        GameCore::YieldTypes m_yield;
    };
public:
    // XP2 declaration 0x20ccb10
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20ccc40
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustUnitAttackWallEffect : public GameCore::AI::GameEffectAnalysis {
    struct AttackData;
    struct AttackData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        bool m_enable;
    };
public:
    // XP2 declaration 0x20cdaa0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20cdb60
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustUnitAttackWallWholeGamePromotionClassEffect : public GameCore::AI::GameEffectAnalysis {
    struct AttackPromotionClassData;
    struct AttackPromotionClassData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        bool m_enable;
        GameCore::UnitPromotionClassTypes m_ClassTag;
    };
public:
    // XP2 declaration 0x20cdb70
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20cdc70
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustUnitBypassWallEffect : public GameCore::AI::GameEffectAnalysis {
    struct BypassData;
    struct BypassData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        bool m_enable;
    };
public:
    // XP2 declaration 0x20cd2d0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20cd390
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustUnitCannotAttackEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20cd3a0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20cd3b0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustUnitChargesEffect : public GameCore::AI::GameEffectAnalysis {
    struct ChargeData;
    struct ChargeData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20ccff0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20cd0e0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustUnitExtraMovesEffect : public GameCore::AI::GameEffectAnalysis {
    struct MoveData;
    struct MoveData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20cd610
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20cd700
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustUnitLoyaltyDamageEffect : public GameCore::AI::GameEffectAnalysis {
    struct DamageData;
    struct DamageData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20cd880
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20cd970
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustUnitGrantExperienceEffect : public GameCore::AI::GameEffectAnalysis {
    struct XpData;
    struct XpData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::FixedPoint m_amount;
    };
public:
    // XP2 declaration 0x20cdd60
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20cde80
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustUnitMaintenanceDiscount : public GameCore::AI::GameEffectAnalysis {
    struct MaintenanceData;
    struct MaintenanceData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20cedd0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20ceec0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustUnitProductionEffect : public GameCore::AI::GameEffectAnalysis {
    struct UnitProductionData;
    struct UnitProductionData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::UnitTypes m_unit;
        GameCore::TechTypes m_requiredTech;
        GameCore::FixedPoint m_multiplier;
    };
public:
    // XP2 declaration 0x20cf3a0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20cf560
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustUnitPurchaseCostEffect : public GameCore::AI::GameEffectAnalysis {
    struct UnitPurchaseData;
    struct UnitPurchaseData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20cf820
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20cf910
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustUnitPropertyEffect : public GameCore::AI::GameEffectAnalysis {
    struct UnitPropertyData;
    struct UnitPropertyData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        uint m_key;
        int m_amount;
    };
public:
    // XP2 declaration 0x20cfb00
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20cfc60
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustUnitRockBandTourismBomValuePeaceEffect : public GameCore::AI::GameEffectAnalysis {
    struct RockBandPeaceData;
    struct RockBandPeaceData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20cfc70
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20cfd60
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustUnitSeaMovesEffect : public GameCore::AI::GameEffectAnalysis {
    struct MoveData;
    struct MoveData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20d0020
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d0110
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustUnitSightEffect : public GameCore::AI::GameEffectAnalysis {
    struct SightData;
    struct SightData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20d0250
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d0340
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustUnitSpyOperationTimeEffect : public GameCore::AI::GameEffectAnalysis {
    struct OperationData;
    struct OperationData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::UnitOperationTypes opType;
        int m_Amount;
    };
public:
    // XP2 declaration 0x20db050
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20db180
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustUnitStrengthReductionEffect : public GameCore::AI::GameEffectAnalysis {
    struct StengthData;
    struct StengthData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_Amount;
    };
public:
    // XP2 declaration 0x20db2a0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20db390
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustUnitMovement : public GameCore::AI::GameEffectAnalysis {
    struct MoveData;
    struct MoveData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20ce3b0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20ce490
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustUnitTerrainEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20ce260
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20ce2a0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustUnitUpgradeDiscountEffect : public GameCore::AI::GameEffectAnalysis {
    struct DiscountData;
    struct DiscountData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::FixedPoint m_amount;
    };
public:
    // XP2 declaration 0x20ce640
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20ce770
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustUnitXpEffect : public GameCore::AI::GameEffectAnalysis {
    struct XpData;
    struct XpData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::FixedPoint m_amount;
    };
public:
    // XP2 declaration 0x20ccd60
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20ccec0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustWmdCountEffect : public GameCore::AI::GameEffectAnalysis {
    struct WmdData;
    struct WmdData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
        GameCore::WMDTypes m_bombType;
    };
public:
    // XP2 declaration 0x20d0450
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d0580
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AdjustWonderFeaturesEffect : public GameCore::AI::GameEffectAnalysis {
    struct WonderFeatureData;
    struct WonderFeatureData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::BuildingTypes m_building;
        GameCore::FeatureTypes m_feature;
    };
public:
    // XP2 declaration 0x20d08d0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d09a0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameCore::AI {

class AssignCityPropertyEffect : public GameCore::AI::GameEffectAnalysis {
    struct PropertyData;
    struct PropertyData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        uint m_key;
        ::String::Basic m_value;
        ::String::Basic m_removeValue;
    };
public:
    // XP2 declaration 0x20d0a50
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d0c80
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AssignDistrictPropertyEffect : public GameCore::AI::GameEffectAnalysis {
    struct PropertyData;
    struct PropertyData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        uint m_key;
        ::String::Basic m_value;
        ::String::Basic m_removeValue;
    };
public:
    // XP2 declaration 0x20d0c90
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d0ec0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AssignGamePropertyEffect : public GameCore::AI::GameEffectAnalysis {
    struct PropertyData;
    struct PropertyData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        uint m_key;
        ::String::Basic m_value;
        ::String::Basic m_removeValue;
    };
public:
    // XP2 declaration 0x20d0ed0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d1100
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AssignPlayerPropertyEffect : public GameCore::AI::GameEffectAnalysis {
    struct PropertyData;
    struct PropertyData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        uint m_key;
        ::String::Basic m_value;
        ::String::Basic m_removeValue;
    };
public:
    // XP2 declaration 0x20d1110
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d1340
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AssignUnitPropertyEffect : public GameCore::AI::GameEffectAnalysis {
    struct PropertyData;
    struct PropertyData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        uint m_key;
        ::String::Basic m_value;
        ::String::Basic m_removeValue;
    };
public:
    // XP2 declaration 0x20d1350
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d1580
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class GrantHeroEffect : public GameCore::AI::GameEffectAnalysis {
    struct HeroData;
    struct HeroData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::HeroClassTypes m_heroType;
        GameCore::BuildingTypes m_building;
    };
public:
    // XP2 declaration 0x20d1590
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d16a0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class RecommissionReactorEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d16c0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d16d0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class DisableGrievanceDecayEffect : public GameCore::AI::GameEffectAnalysis {
    struct GrievanceDecayData;
    struct GrievanceDecayData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        bool m_disable;
    };
public:
    // XP2 declaration 0x20d17f0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d18c0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class CityDistrictProductionEffect : public GameCore::AI::GameEffectAnalysis {
    struct DistrictProductionData;
    struct DistrictProductionData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::FixedPoint m_multiplier;
    };
public:
    // XP2 declaration 0x20bd1c0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20bd310
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AttachModifierEffect : public GameCore::AI::GameEffectAnalysis {
    struct ModifierData;
    struct ModifierData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::AI::ModifierAnalyzer m_subModifier;
    };
public:
    // XP2 declaration 0x20bd430
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20bd5d0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class EnableUnitFaithPurchaseEffect : public GameCore::AI::GameEffectAnalysis {
    struct UnitTagData;
    struct UnitTagData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        ::String::Basic m_tag;
    };
public:
    // XP2 declaration 0x20d1a30
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d1b70
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class ExploreMapEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d1b90
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d1ba0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class FeatureAdjacencyEffect : public GameCore::AI::GameEffectAnalysis {
    struct FeatureData;
    struct FeatureData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
        GameCore::YieldTypes m_yield;
        GameCore::FeatureTypes m_feature;
        GameCore::DistrictTypes m_district;
    };
public:
    // XP2 declaration 0x20d1c90
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d1e50
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class GovernorCopyLuxuriesEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d2350
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d2360
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class GovernorCopyStrategicsEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d24b0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d24c0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class GovernorGrantEnvoysEffect : public GameCore::AI::GameEffectAnalysis {
    struct EnvoysData;
    struct EnvoysData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20d2610
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d2700
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class GovernorIncreaseEnvoysEffect : public GameCore::AI::GameEffectAnalysis {
    struct EnvoysData;
    struct EnvoysData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::FixedPoint m_amount;
    };
public:
    // XP2 declaration 0x20d27e0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d2920
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }
namespace GameCore::AI { struct ModifierAnalyzer; }

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::AI {

class GrantAbilityEffect : public GameCore::AI::GameEffectAnalysis {
    struct AbilityData;
    struct AbilityData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        ::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> > m_subModifiers;
    };
public:
    // XP2 declaration 0x20d2a50
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d2cb0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class GrantAllTechBoostByEra : public GameCore::AI::GameEffectAnalysis {
    struct EraData;
    struct EraData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::EraTypes m_startEra;
        GameCore::EraTypes m_endEra;
    };
public:
    // XP2 declaration 0x20d2da0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d2ec0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class GrantBuildingEffect : public GameCore::AI::GameEffectAnalysis {
    struct GrantBuildingData;
    struct GrantBuildingData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::BuildingTypes m_building;
    };
public:
    // XP2 declaration 0x20d4840
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d4910
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class GrantInfluenceWonderEffect : public GameCore::AI::GameEffectAnalysis {
    struct GrantInfluenceData;
    struct GrantInfluenceData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20d49c0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d4ab0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class GrantCityYieldEffect : public GameCore::AI::GameEffectAnalysis {
    struct GrantCityYieldData;
    struct GrantCityYieldData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::FixedPoint m_unitCostPercentage;
        GameCore::YieldTypes m_yield;
    };
public:
    // XP2 declaration 0x20d4b70
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d4ce0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class GrantCombatAdjacencyEffect : public GameCore::AI::GameEffectAnalysis {
    struct GrantAdjacencyData;
    struct GrantAdjacencyData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        bool m_enable;
    };
public:
    // XP2 declaration 0x20d4e50
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d4f20
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class GrantFaithFromFeature : public GameCore::AI::GameEffectAnalysis {
    struct FaithData;
    struct FaithData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20d5830
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d5920
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class GrantFaithFromHarvest : public GameCore::AI::GameEffectAnalysis {
    struct FaithData;
    struct FaithData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20d56a0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d5790
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class GrantGreatPersonEffect : public GameCore::AI::GameEffectAnalysis {
    struct GrantGreatPersonData;
    struct GrantGreatPersonData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::GreatPersonClassTypes m_gpClass;
    };
public:
    // XP2 declaration 0x20d4fd0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d50a0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class GrantInfluenceTokenEffect : public GameCore::AI::GameEffectAnalysis {
    struct GrantInfluenceTokenData;
    struct GrantInfluenceTokenData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20d54f0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d55e0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class GrantFreeResourceExtractionEffect : public GameCore::AI::GameEffectAnalysis {
    struct FreeResourceExtractionData;
    struct FreeResourceExtractionData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
        GameCore::ResourceTypes m_resource;
    };
public:
    // XP2 declaration 0x20d51c0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d52f0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class GrantFreeResourceVisibilityEffect : public GameCore::AI::GameEffectAnalysis {
    struct FreeResourceVisbilityData;
    struct FreeResourceVisbilityData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::ResourceTypes m_resource;
    };
public:
    // XP2 declaration 0x20d53d0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d54a0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class GrantRandomCivicBoostEffect : public GameCore::AI::GameEffectAnalysis {
    struct BoostData;
    struct BoostData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
        GameCore::EraTypes m_startEra;
        GameCore::EraTypes m_endEra;
    };
public:
    // XP2 declaration 0x20d5e20
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d5fa0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class GrantRandomTechBoostEffect : public GameCore::AI::GameEffectAnalysis {
    struct BoostData;
    struct BoostData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
        GameCore::EraTypes m_startEra;
        GameCore::EraTypes m_endEra;
    };
public:
    // XP2 declaration 0x20d59c0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d5b40
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class GrantSpyEffect : public GameCore::AI::GameEffectAnalysis {
    struct SpyData;
    struct SpyData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20d6280
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d6370
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class GrantUnitEffect : public GameCore::AI::GameEffectAnalysis {
    struct GrantUnitData;
    struct GrantUnitData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
        GameCore::UnitTypes m_unit;
    };
public:
    // XP2 declaration 0x20d6420
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d6560
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class GrantYieldEffect : public GameCore::AI::GameEffectAnalysis {
    struct GrantYieldData;
    struct GrantYieldData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
        GameCore::YieldTypes m_yield;
    };
public:
    // XP2 declaration 0x20d6630
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d6760
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class GrantYieldFromYieldRateEffect : public GameCore::AI::GameEffectAnalysis {
    struct GrantYieldData;
    struct GrantYieldData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_multiplier;
        GameCore::YieldTypes m_yieldGranted;
        GameCore::YieldTypes m_yieldBased;
    };
public:
    // XP2 declaration 0x20d6800
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d6980
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class PlayerTourismEffect : public GameCore::AI::GameEffectAnalysis {
    struct TourismData;
    struct TourismData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::FixedPoint m_amount;
    };
public:
    // XP2 declaration 0x20caf70
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20cb0b0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class PlayerUnitStrengthEffect : public GameCore::AI::GameEffectAnalysis {
    struct UnitCombatStrengthData;
    struct UnitCombatStrengthData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20ca9d0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20caac0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class PlayerSuzerainFavorMultiplierEffect : public GameCore::AI::GameEffectAnalysis {
    struct SuzerainFavorMultiplierFavorData;
    struct SuzerainFavorMultiplierFavorData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20cac20
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20cad10
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class PlayerTokenForTradeRouteEffect : public GameCore::AI::GameEffectAnalysis {
    struct PlayerTokenForTradeRouteData;
    struct PlayerTokenForTradeRouteData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20cadf0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20caee0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class MountainTunnelEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d71a0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d71b0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class TerrainAdjacencyEffect : public GameCore::AI::GameEffectAnalysis {
    struct TerrainData;
    struct TerrainData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
        GameCore::YieldTypes m_yield;
        GameCore::TerrainTypes m_terrain;
        GameCore::DistrictTypes m_district;
    };
public:
    // XP2 declaration 0x20d73a0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d7560
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
namespace GameCore::AI {
inline GameEffectAnalysis::AnalysisData* AdjustGreatPersonPatronageEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        6349, 0x33, 0) PatronageData;
    data->yieldType = YieldTypes(int(processor.GetDefinitionIndex(
        "YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX)));
    data->m_amount = amount;
    return data;
}
}

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
namespace GameCore::AI {
inline GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustPlayerValidBuildingEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    ValidBuildingData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto building = processor.GetDefinitionIndex("BuildingType", Definitions::GetBuildingDefinitions(), UINT32_MAX);
    if (building == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        6616, 0x33, 0) ValidBuildingData;
    data->m_building = BuildingTypes(int(building));
    return data;
}
}

#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
namespace GameCore::AI {
inline GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustPlayerYieldPerGreatPersonEffect::InitializeData(
    const GameEffects::ArgumentList & arguments) const {
    YieldChangeData * data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex(
        "YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        7635, 0x33, 0) YieldChangeData;
    data->m_amount = amount;
    data->m_yield = static_cast<YieldTypes>(yield);
    data->m_resource = static_cast<ResourceTypes>(processor.GetDefinitionIndex(
        "ResourceType", Definitions::GetResourceDefinitions(), UINT32_MAX));
    data->m_gpType = static_cast<GreatPersonClassTypes>(processor.GetDefinitionIndex(
        "GreatPersonClassType", Definitions::GetGreatPersonClassDefinitions(), UINT32_MAX));
    return data;
}
}

namespace GameCore::AI {
inline GameEffectAnalysis::AnalysisData* AdjustCitySpyYieldEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    SpyYieldData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Percent", 0).AsInt();
    if (!amount) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        8074, 0x33, 0) SpyYieldData;
    data->m_percentage = float(amount) * 0.01f;
    data->m_yield = YieldTypes(processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX));
    return data;
}
}

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
namespace GameCore::AI {
inline GameEffectAnalysis::AnalysisData* AdjustUnitLoyaltyDamageEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    DamageData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            4843, 0x33, 0) DamageData;
        data->m_amount = amount;
    }
    return data;
}
}

namespace GameCore::AI {
inline GameEffectAnalysis::AnalysisData* GrantHeroEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    HeroData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto heroType = processor.GetDefinitionIndex(
        "HeroClassType", Definitions::GetHeroClassDefinitions(), UINT32_MAX);
    const auto building = processor.GetDefinitionIndex(
        "LocationBuildingType", Definitions::GetBuildingDefinitions(), UINT32_MAX);
    if (heroType == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        0x16bd, 0x33, 0) HeroData;
    data->m_heroType = HeroClassTypes(int(heroType));
    data->m_building = BuildingTypes(int(building));
    return data;
}
}

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
namespace GameCore::AI {
inline GameCore::AI::GameEffectAnalysis::AnalysisData * GrantFreeResourceVisibilityEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    FreeResourceVisbilityData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto resource = processor.GetDefinitionIndex("ResourceType", Definitions::GetResourceDefinitions(), UINT32_MAX);
    if (resource == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        6919, 0x33, 0) FreeResourceVisbilityData;
    data->m_resource = ResourceTypes(resource);
    return data;
}
}

#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
namespace GameCore::AI {
inline GameCore::AI::GameEffectAnalysis::AnalysisData * PlayerTokenForTradeRouteEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        4122, 0x33, 0) PlayerTokenForTradeRouteData;
    data->m_amount = amount;
    return data;
}
}
