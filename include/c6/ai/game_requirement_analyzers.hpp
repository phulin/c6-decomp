#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AllianceTradeRouteRequirement
namespace GameCore::AI {
class AllianceTradeRouteRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20f1d10
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20f1d20
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AlwaysMetRequirement
namespace GameCore::AI {
class AlwaysMetRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20f3810
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20f3820
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CityHasBuildingRequirement
namespace GameCore::AI {
class CityHasBuildingRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20ee650
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20ee750
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
    // XP2 declaration 0x20ee7d0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;  // virtual slot 2
private:
    struct BuildingTypeData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CityHasBuildingRequirement::BuildingTypeData
namespace GameCore::AI {
struct CityHasBuildingRequirement::BuildingTypeData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20f3240
    BuildingTypeData();
    // XP2 declaration 0x20f3990
    virtual ~BuildingTypeData();  // virtual slot 0
    GameCore::BuildingTypes m_buildingType;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CityHasDistrictRequirement
namespace GameCore::AI {
class CityHasDistrictRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20ee820
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20ee8f0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
    // XP2 declaration 0x20ee9c0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;  // virtual slot 2
private:
    struct DistrictTypeData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CityHasDistrictRequirement::DistrictTypeData
namespace GameCore::AI {
struct CityHasDistrictRequirement::DistrictTypeData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20f3260
    DistrictTypeData();
    // XP2 declaration 0x20f39c0
    virtual ~DistrictTypeData();  // virtual slot 0
    GameCore::DistrictTypes m_districtType;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CityHasDistrictsRequirement
namespace GameCore::AI {
class CityHasDistrictsRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20eea10
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20eeae0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
    // XP2 declaration 0x20eeb30
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;  // virtual slot 2
private:
    struct NumDistrictsData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CityHasDistrictsRequirement::NumDistrictsData
namespace GameCore::AI {
struct CityHasDistrictsRequirement::NumDistrictsData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20f32c0
    NumDistrictsData();
    // XP2 declaration 0x20f39e0
    virtual ~NumDistrictsData();  // virtual slot 0
    int m_numDistricts;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CityHasGarrisonRequirement
namespace GameCore::AI {
class CityHasGarrisonRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20eeb80
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20eeb90
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CityHasGoodDistrictRequirement
namespace GameCore::AI {
class CityHasGoodDistrictRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20eec00
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20eed80
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
    // XP2 declaration 0x20eedf0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;  // virtual slot 2
private:
    struct DistrictData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CityHasGoodDistrictRequirement::DistrictData
namespace GameCore::AI {
struct CityHasGoodDistrictRequirement::DistrictData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20f32e0
    DistrictData();
    // XP2 declaration 0x20f3a00
    virtual ~DistrictData();  // virtual slot 0
    GameCore::DistrictTypes m_district;  // offset 0x8
    GameCore::YieldTypes m_yield;  // offset 0xc
    int m_amount;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CityHasGovernorRequirement
namespace GameCore::AI {
class CityHasGovernorRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20eebb0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20eebc0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CityHasPantheonRequirement
namespace GameCore::AI {
class CityHasPantheonRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20eefd0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20eefe0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CityHasPopulationRequirement
namespace GameCore::AI {
class CityHasPopulationRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20eee50
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20eef50
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
    // XP2 declaration 0x20eef80
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;  // virtual slot 2
private:
    struct PopulationData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CityHasPopulationRequirement::PopulationData
namespace GameCore::AI {
struct CityHasPopulationRequirement::PopulationData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20f3300
    PopulationData();
    // XP2 declaration 0x20f3a20
    virtual ~PopulationData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CityHasReligionRequirement
namespace GameCore::AI {
class CityHasReligionRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20ef020
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20ef030
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CityIsOwnerCapitalContinentRequirement
namespace GameCore::AI {
class CityIsOwnerCapitalContinentRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20ef070
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20ef080
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CombatTypeMatchesRequirement
namespace GameCore::AI {
class CombatTypeMatchesRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20ef0f0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20ef1d0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
    // XP2 declaration 0x20ef270
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;  // virtual slot 2
private:
    struct CombatTypeData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CombatTypeMatchesRequirement::CombatTypeData
namespace GameCore::AI {
struct CombatTypeMatchesRequirement::CombatTypeData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20f3330
    CombatTypeData();
    // XP2 declaration 0x20f3a40
    virtual ~CombatTypeData();  // virtual slot 0
    GameCore::CombatTypes m_combatType;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::DeclaredFriendRequirement
namespace GameCore::AI {
class DeclaredFriendRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20ef2c0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20ef2d0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::DistrictMatchesRequirement
namespace GameCore::AI {
class DistrictMatchesRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20ef380
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20ef4d0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
    // XP2 declaration 0x20ef500
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;  // virtual slot 2
private:
    struct DistrictTypeData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::DistrictMatchesRequirement::DistrictTypeData
namespace GameCore::AI {
struct DistrictMatchesRequirement::DistrictTypeData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20f3350
    DistrictTypeData();
    // XP2 declaration 0x20f3a60
    virtual ~DistrictTypeData();  // virtual slot 0
    GameCore::DistrictTypes m_district;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::HadFriendlyMeetingRequirement
namespace GameCore::AI {
class HadFriendlyMeetingRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20ef300
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20ef310
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::HasDelegationRequirement
namespace GameCore::AI {
class HasDelegationRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20ef340
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20ef350
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::HasDenouncedRequirement
namespace GameCore::AI {
class HasDenouncedRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20ef550
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20ef560
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::IsMetRequirement
namespace GameCore::AI {
class IsMetRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20f3830
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20f3840
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::IsNotMetRequirement
namespace GameCore::AI {
class IsNotMetRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20f3850
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20f3860
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::NearCultureBorderRequirement
namespace GameCore::AI {
class NearCultureBorderRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20ef590
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20ef700
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
    // XP2 declaration 0x20ef9e0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;  // virtual slot 2
private:
    struct CultureBorderData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::NearCultureBorderRequirement::CultureBorderData
namespace GameCore::AI {
struct NearCultureBorderRequirement::CultureBorderData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20f3370
    CultureBorderData();
    // XP2 declaration 0x20f3a80
    virtual ~CultureBorderData();  // virtual slot 0
    int m_rangeToBorder;  // offset 0x8
    int m_numberNeeded;  // offset 0xc
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::NeverMetRequirement
namespace GameCore::AI {
class NeverMetRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20f3870
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20f3880
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::OpponentIsBarbarianRequirement
namespace GameCore::AI {
class OpponentIsBarbarianRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20efa40
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20efa50
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::OpponentIsDistrictRequirement
namespace GameCore::AI {
class OpponentIsDistrictRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20efa70
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20efa80
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::OpponentIsFortifiedRequirement
namespace GameCore::AI {
class OpponentIsFortifiedRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20efa90
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20efaa0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::OpponentPromotionClassRequirement
namespace GameCore::AI {
class OpponentPromotionClassRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20efac0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20efbd0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
    // XP2 declaration 0x20efc30
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;  // virtual slot 2
private:
    struct PromotionClassData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::OpponentPromotionClassRequirement::PromotionClassData
namespace GameCore::AI {
struct OpponentPromotionClassRequirement::PromotionClassData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20f33c0
    PromotionClassData();
    // XP2 declaration 0x20f3aa0
    // XP2 declaration 0x20f3ad0
    virtual ~PromotionClassData();  // virtual slot 0
    String::Basic m_promotionClass;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::OpponentUnitDomainRequirement
namespace GameCore::AI {
class OpponentUnitDomainRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20efe70
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20eff50
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
    // XP2 declaration 0x20eff90
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;  // virtual slot 2
private:
    struct UnitDomainData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::OpponentUnitDomainRequirement::UnitDomainData
namespace GameCore::AI {
struct OpponentUnitDomainRequirement::UnitDomainData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20f3450
    UnitDomainData();
    // XP2 declaration 0x20f3b10
    virtual ~UnitDomainData();  // virtual slot 0
    uint m_domainHash;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::OpponentUnitTypeRequirement
namespace GameCore::AI {
class OpponentUnitTypeRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20efcc0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20efe00
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
    // XP2 declaration 0x20efe20
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;  // virtual slot 2
private:
    struct UnitTypeData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::OpponentUnitTypeRequirement::UnitTypeData
namespace GameCore::AI {
struct OpponentUnitTypeRequirement::UnitTypeData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20f3430
    UnitTypeData();
    // XP2 declaration 0x20f3af0
    virtual ~UnitTypeData();  // virtual slot 0
    GameCore::UnitTypes m_unitType;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlayerAtPeaceRequirement
namespace GameCore::AI {
class PlayerAtPeaceRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20f0000
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20f0010
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlayerAttackingRequirement
namespace GameCore::AI {
class PlayerAttackingRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20effe0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20efff0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlayerGaveInfluenceRequirement
namespace GameCore::AI {
class PlayerGaveInfluenceRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20f0720
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20f07f0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
    // XP2 declaration 0x20f0860
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;  // virtual slot 2
private:
    struct InfluenceTypeData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlayerGaveInfluenceRequirement::InfluenceTypeData
namespace GameCore::AI {
struct PlayerGaveInfluenceRequirement::InfluenceTypeData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20f34f0
    InfluenceTypeData();
    // XP2 declaration 0x20f3bc0
    virtual ~InfluenceTypeData();  // virtual slot 0
    int m_requiredAmount;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlayerGaveMostInfluenceRequirement
namespace GameCore::AI {
class PlayerGaveMostInfluenceRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20f08b0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20f08c0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlayerHasPantheonRequirement
namespace GameCore::AI {
class PlayerHasPantheonRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20f09b0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20f09c0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlayerInGoldenAgeRequirement
namespace GameCore::AI {
class PlayerInGoldenAgeRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20f0940
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20f0950
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlayerIsBarbarianRequirement
namespace GameCore::AI {
class PlayerIsBarbarianRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20f0040
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20f0050
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlayerIsMinorCivRequirement
namespace GameCore::AI {
class PlayerIsMinorCivRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20f0070
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20f0080
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlayerIsReligionFounderRequirement
namespace GameCore::AI {
class PlayerIsReligionFounderRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20f00b0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20f00c0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotAdjacentToCoastRequirement
namespace GameCore::AI {
class PlotAdjacentToCoastRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20eda20
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20eda30
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotAdjacentToDistrictRequirement
namespace GameCore::AI {
class PlotAdjacentToDistrictRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20ed790
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20ed8e0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
    // XP2 declaration 0x20ed9d0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;  // virtual slot 2
private:
    struct AdjacentDistrictData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotAdjacentToDistrictRequirement::AdjacentDistrictData
namespace GameCore::AI {
struct PlotAdjacentToDistrictRequirement::AdjacentDistrictData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20f3170
    AdjacentDistrictData();
    // XP2 declaration 0x20f38c0
    virtual ~AdjacentDistrictData();  // virtual slot 0
    GameCore::DistrictTypes m_district;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotAdjacentToFeatureRequirement
namespace GameCore::AI {
class PlotAdjacentToFeatureRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20edba0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20edce0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
    // XP2 declaration 0x20eddb0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;  // virtual slot 2
private:
    struct AdjacentFeatureData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotAdjacentToFeatureRequirement::AdjacentFeatureData
namespace GameCore::AI {
struct PlotAdjacentToFeatureRequirement::AdjacentFeatureData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20f3190
    AdjacentFeatureData();
    // XP2 declaration 0x20f3900
    virtual ~AdjacentFeatureData();  // virtual slot 0
    GameCore::FeatureTypes m_feature;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotAdjacentToImprovementRequirement
namespace GameCore::AI {
class PlotAdjacentToImprovementRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20ede00
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20edf40
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
    // XP2 declaration 0x20ee060
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;  // virtual slot 2
private:
    struct AdjacentImprovementData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotAdjacentToImprovementRequirement::AdjacentImprovementData
namespace GameCore::AI {
struct PlotAdjacentToImprovementRequirement::AdjacentImprovementData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20f31d0
    AdjacentImprovementData();
    // XP2 declaration 0x20f3920
    virtual ~AdjacentImprovementData();  // virtual slot 0
    GameCore::ImprovementTypes m_improvement;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotAdjacentToLakeRequirement
namespace GameCore::AI {
class PlotAdjacentToLakeRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20edae0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20edaf0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotAdjacentToOwnerRequirement
namespace GameCore::AI {
class PlotAdjacentToOwnerRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20ee0b0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20ee0c0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotAdjacentToResourceRequirement
namespace GameCore::AI {
class PlotAdjacentToResourceRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20ee2b0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20ee3c0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
    // XP2 declaration 0x20ee560
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;  // virtual slot 2
private:
    struct AdjacentResourceData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotAdjacentToResourceRequirement::AdjacentResourceData
namespace GameCore::AI {
struct PlotAdjacentToResourceRequirement::AdjacentResourceData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20f3200
    AdjacentResourceData();
    // XP2 declaration 0x20f3940
    // XP2 declaration 0x20f3970
    virtual ~AdjacentResourceData();  // virtual slot 0
    String::Basic m_resourceClass;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotAdjacentToRiverRequirement
namespace GameCore::AI {
class PlotAdjacentToRiverRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20ee5f0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20ee600
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotAdjacentToWonderRequirement
namespace GameCore::AI {
class PlotAdjacentToWonderRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20ee1f0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20ee200
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotAppealBetween
namespace GameCore::AI {
class PlotAppealBetween : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20f0f80
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20f10c0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
    // XP2 declaration 0x20f1110
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;  // virtual slot 2
private:
    struct AppealData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotAppealBetween::AppealData
namespace GameCore::AI {
struct PlotAppealBetween::AppealData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20f35a0
    AppealData();
    // XP2 declaration 0x20f3c50
    virtual ~AppealData();  // virtual slot 0
    int m_minAppeal;  // offset 0x8
    int m_maxAppeal;  // offset 0xc
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotDistrictTagRequirement
namespace GameCore::AI {
class PlotDistrictTagRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20f0110
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20f0220
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
    // XP2 declaration 0x20f02c0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;  // virtual slot 2
private:
    struct DistrictTagData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotDistrictTagRequirement::DistrictTagData
namespace GameCore::AI {
struct PlotDistrictTagRequirement::DistrictTagData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20f3470
    DistrictTagData();
    // XP2 declaration 0x20f3b30
    // XP2 declaration 0x20f3b60
    virtual ~DistrictTagData();  // virtual slot 0
    String::Basic m_tag;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotDistrictTypeRequirement
namespace GameCore::AI {
class PlotDistrictTypeRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20f0350
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20f04a0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
    // XP2 declaration 0x20f0500
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;  // virtual slot 2
private:
    struct DistrictTypeData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotDistrictTypeRequirement::DistrictTypeData
namespace GameCore::AI {
struct PlotDistrictTypeRequirement::DistrictTypeData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20f34b0
    DistrictTypeData();
    // XP2 declaration 0x20f3b80
    virtual ~DistrictTypeData();  // virtual slot 0
    GameCore::DistrictTypes m_district;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotFeatureRequirement
namespace GameCore::AI {
class PlotFeatureRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20f0550
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20f0690
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
    // XP2 declaration 0x20f06d0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;  // virtual slot 2
private:
    struct FeatureData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotFeatureRequirement::FeatureData
namespace GameCore::AI {
struct PlotFeatureRequirement::FeatureData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20f34d0
    FeatureData();
    // XP2 declaration 0x20f3ba0
    virtual ~FeatureData();  // virtual slot 0
    GameCore::FeatureTypes m_feature;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotHasDistrict
namespace GameCore::AI {
class PlotHasDistrict : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20f09f0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20f0a00
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotHasImprovement
namespace GameCore::AI {
class PlotHasImprovement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20f0ab0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20f0ac0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotImprovedResourceClassRequirement
namespace GameCore::AI {
class PlotImprovedResourceClassRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20f1430
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20f1540
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
    // XP2 declaration 0x20f1620
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;  // virtual slot 2
private:
    struct ResourceClassData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotImprovedResourceClassRequirement::ResourceClassData
namespace GameCore::AI {
struct PlotImprovedResourceClassRequirement::ResourceClassData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20f3610
    ResourceClassData();
    // XP2 declaration 0x20f3cc0
    // XP2 declaration 0x20f3cf0
    virtual ~ResourceClassData();  // virtual slot 0
    String::Basic m_resourceClass;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotImprovementTagRequirement
namespace GameCore::AI {
class PlotImprovementTagRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20f0b70
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20f0c80
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
    // XP2 declaration 0x20f0d10
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;  // virtual slot 2
private:
    struct ImprovementTagData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotImprovementTagRequirement::ImprovementTagData
namespace GameCore::AI {
struct PlotImprovementTagRequirement::ImprovementTagData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20f3540
    ImprovementTagData();
    // XP2 declaration 0x20f3be0
    // XP2 declaration 0x20f3c10
    virtual ~ImprovementTagData();  // virtual slot 0
    String::Basic m_tag;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotImprovementTypeRequirement
namespace GameCore::AI {
class PlotImprovementTypeRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20f0da0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20f0ee0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
    // XP2 declaration 0x20f0f30
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;  // virtual slot 2
private:
    struct ImprovementTypeData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotImprovementTypeRequirement::ImprovementTypeData
namespace GameCore::AI {
struct PlotImprovementTypeRequirement::ImprovementTypeData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20f3580
    ImprovementTypeData();
    // XP2 declaration 0x20f3c30
    virtual ~ImprovementTypeData();  // virtual slot 0
    GameCore::ImprovementTypes m_improvement;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotIsCoastRequirement
namespace GameCore::AI {
class PlotIsCoastRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20f1170
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20f1180
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotIsHillsRequirement
namespace GameCore::AI {
class PlotIsHillsRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20f11a0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20f11b0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotResourceClassRequirement
namespace GameCore::AI {
class PlotResourceClassRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20f11d0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20f12e0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
    // XP2 declaration 0x20f13a0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;  // virtual slot 2
private:
    struct ResourceClassData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotResourceClassRequirement::ResourceClassData
namespace GameCore::AI {
struct PlotResourceClassRequirement::ResourceClassData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20f35c0
    ResourceClassData();
    // XP2 declaration 0x20f3c70
    // XP2 declaration 0x20f3ca0
    virtual ~ResourceClassData();  // virtual slot 0
    String::Basic m_resourceClass;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotResourceTagRequirement
namespace GameCore::AI {
class PlotResourceTagRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20f16b0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20f17c0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
    // XP2 declaration 0x20f1850
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;  // virtual slot 2
private:
    struct ResourceTagData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotResourceTagRequirement::ResourceTagData
namespace GameCore::AI {
struct PlotResourceTagRequirement::ResourceTagData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20f3650
    ResourceTagData();
    // XP2 declaration 0x20f3d10
    // XP2 declaration 0x20f3d40
    virtual ~ResourceTagData();  // virtual slot 0
    String::Basic m_tag;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotResourceTypeRequirement
namespace GameCore::AI {
class PlotResourceTypeRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20f18e0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20f1a70
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
    // XP2 declaration 0x20f1ac0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;  // virtual slot 2
private:
    struct ResourceTypeData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotResourceTypeRequirement::ResourceTypeData
namespace GameCore::AI {
struct PlotResourceTypeRequirement::ResourceTypeData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20f3690
    ResourceTypeData();
    // XP2 declaration 0x20f3d60
    virtual ~ResourceTypeData();  // virtual slot 0
    GameCore::ResourceTypes m_resource;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotResourceVisibleRequirement
namespace GameCore::AI {
class PlotResourceVisibleRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20f1b10
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20f1b20
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotTerrainMatchRequirement
namespace GameCore::AI {
class PlotTerrainMatchRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20f1b80
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20f1c90
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
    // XP2 declaration 0x20f1cc0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;  // virtual slot 2
private:
    struct TerrainTypeData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotTerrainMatchRequirement::TerrainTypeData
namespace GameCore::AI {
struct PlotTerrainMatchRequirement::TerrainTypeData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20f36b0
    TerrainTypeData();
    // XP2 declaration 0x20f3d80
    virtual ~TerrainTypeData();  // virtual slot 0
    GameCore::TerrainTypes m_terrain;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::SetIsMetRequirement
namespace GameCore::AI {
class SetIsMetRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20f3890
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20f38a0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::UnitPromotionClassMatchesRequirement
namespace GameCore::AI {
class UnitPromotionClassMatchesRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20f1e10
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20f1f20
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
    // XP2 declaration 0x20f1fa0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;  // virtual slot 2
private:
    struct PromotionClassData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::UnitPromotionClassMatchesRequirement::PromotionClassData
namespace GameCore::AI {
struct UnitPromotionClassMatchesRequirement::PromotionClassData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20f3760
    PromotionClassData();
    // XP2 declaration 0x20f3dc0
    // XP2 declaration 0x20f3df0
    virtual ~PromotionClassData();  // virtual slot 0
    String::Basic m_promotionClass;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::UnitTagRequirement
namespace GameCore::AI {
class UnitTagRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20f2030
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20f2140
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
    // XP2 declaration 0x20f21d0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;  // virtual slot 2
private:
    struct UnitTagData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::UnitTagRequirement::UnitTagData
namespace GameCore::AI {
struct UnitTagRequirement::UnitTagData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20f37a0
    UnitTagData();
    // XP2 declaration 0x20f3e10
    // XP2 declaration 0x20f3e40
    virtual ~UnitTagData();  // virtual slot 0
    String::Basic m_tag;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::UnitTypeRequirement
namespace GameCore::AI {
class UnitTypeRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    // XP2 declaration 0x20f2260
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;  // virtual slot 0
    // XP2 declaration 0x20f23f0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
    // XP2 declaration 0x20f2420
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;  // virtual slot 2
private:
    struct UnitTypeData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::UnitTypeRequirement::UnitTypeData
namespace GameCore::AI {
struct UnitTypeRequirement::UnitTypeData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20f37e0
    UnitTypeData();
    // XP2 declaration 0x20f3e60
    virtual ~UnitTypeData();  // virtual slot 0
    GameCore::UnitTypes m_unit;  // offset 0x8
};
}
#endif // XP2 scaffold
