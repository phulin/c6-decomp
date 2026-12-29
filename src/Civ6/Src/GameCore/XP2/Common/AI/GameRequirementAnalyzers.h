#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.h"

namespace GameCore::AI {

class AlwaysMetRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20f3810
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20f3820
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class IsMetRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20f3830
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20f3840
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class IsNotMetRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20f3850
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20f3860
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class NeverMetRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20f3870
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20f3880
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class SetIsMetRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20f3890
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20f38a0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::AI {

class CityHasBuildingRequirement : public GameCore::AI::GameRequirementAnalysis {
    struct BuildingTypeData;
    struct BuildingTypeData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
        GameCore::BuildingTypes m_buildingType;
    };
public:
    // XP2 declaration 0x20ee650
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20ee750
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
    // XP2 declaration 0x20ee7d0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class CityHasDistrictRequirement : public GameCore::AI::GameRequirementAnalysis {
    struct DistrictTypeData;
    struct DistrictTypeData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
        GameCore::DistrictTypes m_districtType;
    };
public:
    // XP2 declaration 0x20ee820
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20ee8f0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
    // XP2 declaration 0x20ee9c0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class CityHasDistrictsRequirement : public GameCore::AI::GameRequirementAnalysis {
    struct NumDistrictsData;
    struct NumDistrictsData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
        int m_numDistricts;
    };
public:
    // XP2 declaration 0x20eea10
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20eeae0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
    // XP2 declaration 0x20eeb30
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class CityHasGarrisonRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20eeb80
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20eeb90
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class CityHasGovernorRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20eebb0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20eebc0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class CityHasGoodDistrictRequirement : public GameCore::AI::GameRequirementAnalysis {
    struct DistrictData;
    struct DistrictData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
        GameCore::DistrictTypes m_district;
        GameCore::YieldTypes m_yield;
        int m_amount;
    };
public:
    // XP2 declaration 0x20eec00
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20eed80
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr baseData, GameCore::AI::AiMapChanges & changes) const;
    // XP2 declaration 0x20eedf0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class CityHasPopulationRequirement : public GameCore::AI::GameRequirementAnalysis {
    struct PopulationData;
    struct PopulationData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
        int m_amount;
    };
public:
    // XP2 declaration 0x20eee50
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20eef50
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr baseData, GameCore::AI::AiMapChanges & changes) const;
    // XP2 declaration 0x20eef80
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class CityHasPantheonRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20eefd0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20eefe0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class CityHasReligionRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20ef020
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20ef030
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class CityIsOwnerCapitalContinentRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20ef070
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20ef080
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class CombatTypeMatchesRequirement : public GameCore::AI::GameRequirementAnalysis {
    struct CombatTypeData;
    struct CombatTypeData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
        GameCore::CombatTypes m_combatType;
    };
public:
    // XP2 declaration 0x20ef0f0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20ef1d0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
    // XP2 declaration 0x20ef270
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class DeclaredFriendRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20ef2c0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20ef2d0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class HadFriendlyMeetingRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20ef300
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20ef310
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class HasDelegationRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20ef340
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20ef350
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class DistrictMatchesRequirement : public GameCore::AI::GameRequirementAnalysis {
    struct DistrictTypeData;
    struct DistrictTypeData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
        GameCore::DistrictTypes m_district;
    };
public:
    // XP2 declaration 0x20ef380
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20ef4d0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
    // XP2 declaration 0x20ef500
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class HasDenouncedRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20ef550
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20ef560
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class NearCultureBorderRequirement : public GameCore::AI::GameRequirementAnalysis {
    struct CultureBorderData;
    struct CultureBorderData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
        int m_rangeToBorder;
        int m_numberNeeded;
    };
public:
    // XP2 declaration 0x20ef590
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20ef700
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
    // XP2 declaration 0x20ef9e0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class OpponentIsBarbarianRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20efa40
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20efa50
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class OpponentIsDistrictRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20efa70
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20efa80
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class OpponentIsFortifiedRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20efa90
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20efaa0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameCore::AI {

class OpponentPromotionClassRequirement : public GameCore::AI::GameRequirementAnalysis {
    struct PromotionClassData;
    struct PromotionClassData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
        ::String::Basic m_promotionClass;
    };
public:
    // XP2 declaration 0x20efac0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20efbd0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
    // XP2 declaration 0x20efc30
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class OpponentUnitTypeRequirement : public GameCore::AI::GameRequirementAnalysis {
    struct UnitTypeData;
    struct UnitTypeData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
        GameCore::UnitTypes m_unitType;
    };
public:
    // XP2 declaration 0x20efcc0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20efe00
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
    // XP2 declaration 0x20efe20
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::AI {

class OpponentUnitDomainRequirement : public GameCore::AI::GameRequirementAnalysis {
    struct UnitDomainData;
    struct UnitDomainData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
        uint m_domainHash;
    };
public:
    // XP2 declaration 0x20efe70
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20eff50
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
    // XP2 declaration 0x20eff90
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class PlayerAttackingRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20effe0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20efff0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class PlayerAtPeaceRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20f0000
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20f0010
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class PlayerIsBarbarianRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20f0040
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20f0050
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class PlayerIsMinorCivRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20f0070
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20f0080
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class PlayerIsReligionFounderRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20f00b0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20f00c0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class PlotAdjacentToDistrictRequirement : public GameCore::AI::GameRequirementAnalysis {
    struct AdjacentDistrictData;
    struct AdjacentDistrictData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
        GameCore::DistrictTypes m_district;
    };
public:
    // XP2 declaration 0x20ed790
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20ed8e0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
    // XP2 declaration 0x20ed9d0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class PlotAdjacentToCoastRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20eda20
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20eda30
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class PlotAdjacentToLakeRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20edae0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20edaf0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class PlotAdjacentToFeatureRequirement : public GameCore::AI::GameRequirementAnalysis {
    struct AdjacentFeatureData;
    struct AdjacentFeatureData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
        GameCore::FeatureTypes m_feature;
    };
public:
    // XP2 declaration 0x20edba0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20edce0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
    // XP2 declaration 0x20eddb0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class PlotAdjacentToImprovementRequirement : public GameCore::AI::GameRequirementAnalysis {
    struct AdjacentImprovementData;
    struct AdjacentImprovementData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
        GameCore::ImprovementTypes m_improvement;
    };
public:
    // XP2 declaration 0x20ede00
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20edf40
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
    // XP2 declaration 0x20ee060
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class PlotAdjacentToOwnerRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20ee0b0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20ee0c0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class PlotAdjacentToWonderRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20ee1f0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20ee200
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class PlotAdjacentToResourceRequirement : public GameCore::AI::GameRequirementAnalysis {
    struct AdjacentResourceData;
    struct AdjacentResourceData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
        ::String::Basic m_resourceClass;
    };
public:
    // XP2 declaration 0x20ee2b0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20ee3c0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
    // XP2 declaration 0x20ee560
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class PlotAdjacentToRiverRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20ee5f0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20ee600
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class PlotDistrictTagRequirement : public GameCore::AI::GameRequirementAnalysis {
    struct DistrictTagData;
    struct DistrictTagData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
        ::String::Basic m_tag;
    };
public:
    // XP2 declaration 0x20f0110
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20f0220
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
    // XP2 declaration 0x20f02c0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class PlotDistrictTypeRequirement : public GameCore::AI::GameRequirementAnalysis {
    struct DistrictTypeData;
    struct DistrictTypeData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
        GameCore::DistrictTypes m_district;
    };
public:
    // XP2 declaration 0x20f0350
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20f04a0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
    // XP2 declaration 0x20f0500
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class PlotFeatureRequirement : public GameCore::AI::GameRequirementAnalysis {
    struct FeatureData;
    struct FeatureData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
        GameCore::FeatureTypes m_feature;
    };
public:
    // XP2 declaration 0x20f0550
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20f0690
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
    // XP2 declaration 0x20f06d0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class PlayerGaveInfluenceRequirement : public GameCore::AI::GameRequirementAnalysis {
    struct InfluenceTypeData;
    struct InfluenceTypeData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
        int m_requiredAmount;
    };
public:
    // XP2 declaration 0x20f0720
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20f07f0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
    // XP2 declaration 0x20f0860
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class PlayerGaveMostInfluenceRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20f08b0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20f08c0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class PlayerInGoldenAgeRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20f0940
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20f0950
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class PlayerHasPantheonRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20f09b0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20f09c0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class PlotHasDistrict : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20f09f0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20f0a00
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class PlotHasImprovement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20f0ab0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20f0ac0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class PlotImprovementTagRequirement : public GameCore::AI::GameRequirementAnalysis {
    struct ImprovementTagData;
    struct ImprovementTagData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
        ::String::Basic m_tag;
    };
public:
    // XP2 declaration 0x20f0b70
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20f0c80
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
    // XP2 declaration 0x20f0d10
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class PlotImprovementTypeRequirement : public GameCore::AI::GameRequirementAnalysis {
    struct ImprovementTypeData;
    struct ImprovementTypeData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
        GameCore::ImprovementTypes m_improvement;
    };
public:
    // XP2 declaration 0x20f0da0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20f0ee0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
    // XP2 declaration 0x20f0f30
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class PlotAppealBetween : public GameCore::AI::GameRequirementAnalysis {
    struct AppealData;
    struct AppealData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
        int m_minAppeal;
        int m_maxAppeal;
    };
public:
    // XP2 declaration 0x20f0f80
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20f10c0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
    // XP2 declaration 0x20f1110
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class PlotIsCoastRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20f1170
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20f1180
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class PlotIsHillsRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20f11a0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20f11b0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class PlotResourceClassRequirement : public GameCore::AI::GameRequirementAnalysis {
    struct ResourceClassData;
    struct ResourceClassData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
        ::String::Basic m_resourceClass;
    };
public:
    // XP2 declaration 0x20f11d0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20f12e0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
    // XP2 declaration 0x20f13a0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class PlotImprovedResourceClassRequirement : public GameCore::AI::GameRequirementAnalysis {
    struct ResourceClassData;
    struct ResourceClassData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
        ::String::Basic m_resourceClass;
    };
public:
    // XP2 declaration 0x20f1430
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20f1540
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
    // XP2 declaration 0x20f1620
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class PlotResourceTagRequirement : public GameCore::AI::GameRequirementAnalysis {
    struct ResourceTagData;
    struct ResourceTagData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
        ::String::Basic m_tag;
    };
public:
    // XP2 declaration 0x20f16b0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20f17c0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
    // XP2 declaration 0x20f1850
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class PlotResourceTypeRequirement : public GameCore::AI::GameRequirementAnalysis {
    struct ResourceTypeData;
    struct ResourceTypeData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
        GameCore::ResourceTypes m_resource;
    };
public:
    // XP2 declaration 0x20f18e0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20f1a70
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
    // XP2 declaration 0x20f1ac0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class PlotResourceVisibleRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20f1b10
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20f1b20
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class PlotTerrainMatchRequirement : public GameCore::AI::GameRequirementAnalysis {
    struct TerrainTypeData;
    struct TerrainTypeData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
        GameCore::TerrainTypes m_terrain;
    };
public:
    // XP2 declaration 0x20f1b80
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20f1c90
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
    // XP2 declaration 0x20f1cc0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class AllianceTradeRouteRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20f1d10
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20f1d20
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class UnitPromotionClassMatchesRequirement : public GameCore::AI::GameRequirementAnalysis {
    struct PromotionClassData;
    struct PromotionClassData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
        ::String::Basic m_promotionClass;
    };
public:
    // XP2 declaration 0x20f1e10
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20f1f20
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
    // XP2 declaration 0x20f1fa0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class UnitTagRequirement : public GameCore::AI::GameRequirementAnalysis {
    struct UnitTagData;
    struct UnitTagData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
        ::String::Basic m_tag;
    };
public:
    // XP2 declaration 0x20f2030
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20f2140
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
    // XP2 declaration 0x20f21d0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;
};

} // namespace GameCore::AI

namespace GameCore::AI { struct GameModifierAnalysis; }

namespace GameCore::AI {

class UnitTypeRequirement : public GameCore::AI::GameRequirementAnalysis {
    struct UnitTypeData;
    struct UnitTypeData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
        GameCore::UnitTypes m_unit;
    };
public:
    // XP2 declaration 0x20f2260
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20f23f0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
    // XP2 declaration 0x20f2420
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;
};

// Linux XP2 RVA 0x20f3810
inline GameRequirementAnalysis::DataPtr AlwaysMetRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f3820
inline bool AlwaysMetRequirement::MeetsRequirement(GameModifierAnalysis&, DataPtr, AiMapChanges&) const {
    return true;
}

// Linux XP2 RVA 0x20f3830
inline GameRequirementAnalysis::DataPtr IsMetRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f3840
inline bool IsMetRequirement::MeetsRequirement(GameModifierAnalysis&, DataPtr, AiMapChanges&) const {
    return true;
}

// Linux XP2 RVA 0x20f3850
inline GameRequirementAnalysis::DataPtr IsNotMetRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f3860
inline bool IsNotMetRequirement::MeetsRequirement(
    GameModifierAnalysis&, DataPtr, AiMapChanges&) const {
    return false;
}

// Linux XP2 RVA 0x20f3870
inline GameRequirementAnalysis::DataPtr NeverMetRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f3880
inline bool NeverMetRequirement::MeetsRequirement(GameModifierAnalysis&, DataPtr, AiMapChanges&) const {
    return false;
}

// Linux XP2 RVA 0x20f3890
inline GameRequirementAnalysis::DataPtr SetIsMetRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f38a0
inline bool SetIsMetRequirement::MeetsRequirement(GameModifierAnalysis&, DataPtr, AiMapChanges&) const {
    return true;
}

} // namespace GameCore::AI
