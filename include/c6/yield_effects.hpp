#pragma once

#include "c6/found_city.hpp"

namespace c6::yield_effects {

using found_city::Record;
using Id = std::int32_t;

// Argument processor results. Numeric values are still signed Q8.
struct Arguments {
    Id yield = -1, amount_q8 = 0;
    Id building = -1, district = -1, terrain = -1, feature = -1;
    bool city_states_only = false;
    Id yield_to_mirror = -1, yield_to_grant = -1;
    Id required_appeal_q8 = 0, tiles_required_q8 = 256, yield_change_q8 = 0;
};

struct AdjustBuildingYieldModifier {
    Id building = -1, yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustBuildingYieldModifier
public:
    // XP2 declaration 0x24310e0
    virtual ~AdjustBuildingYieldModifier();  // virtual slot 0
    // XP2 declaration 0x246f6e0
    AdjustBuildingYieldModifier();
    // XP2 declaration 0x2345690
    static const char * GetTypeName();
    // XP2 declaration 0x23456a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityYieldChange {
    std::vector<Id> yields{}, amounts{};
    bool Initialize(std::span<const Id> types, std::span<const Id> amounts_q8);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityYieldChange
public:
    // XP2 declaration 0x2431640
    // XP2 declaration 0x2431670
    virtual ~AdjustCityYieldChange();  // virtual slot 0
    // XP2 declaration 0x247d130
    AdjustCityYieldChange();
    // XP2 declaration 0x2348db0
    static const char * GetTypeName();
    // XP2 declaration 0x2348dc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityYieldModifierFromFaith {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityYieldModifierFromFaith
public:
    // XP2 declaration 0x2431700
    virtual ~AdjustCityYieldModifierFromFaith();  // virtual slot 0
    // XP2 declaration 0x247e230
    AdjustCityYieldModifierFromFaith();
    // XP2 declaration 0x2349470
    static const char * GetTypeName();
    // XP2 declaration 0x2349480
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityYieldPerDistrict {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityYieldPerDistrict
public:
    // XP2 declaration 0x2431720
    virtual ~AdjustCityYieldPerDistrict();  // virtual slot 0
    // XP2 declaration 0x247e790
    AdjustCityYieldPerDistrict();
    // XP2 declaration 0x2349590
    static const char * GetTypeName();
    // XP2 declaration 0x23495a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityYieldPerTerrainType {
    Id terrain = -1, yield = -1, amount_q8 = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityYieldPerTerrainType
public:
    // XP2 declaration 0x2431760
    virtual ~AdjustCityYieldPerTerrainType();  // virtual slot 0
    // XP2 declaration 0x247f2d0
    AdjustCityYieldPerTerrainType();
    // XP2 declaration 0x2349840
    static const char * GetTypeName();
    // XP2 declaration 0x2349850
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustDistrictBaseYieldChange {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(DistrictYields&) const;
    bool Remove(DistrictYields&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictBaseYieldChange
public:
    // XP2 declaration 0x24318a0
    virtual ~AdjustDistrictBaseYieldChange();  // virtual slot 0
    // XP2 declaration 0x2481910
    AdjustDistrictBaseYieldChange();
    // XP2 declaration 0x234a2a0
    static const char * GetTypeName();
    // XP2 declaration 0x234a2b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustDistrictExtraRegionalYield {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(DistrictWork&) const;
    bool Remove(DistrictWork&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictExtraRegionalYield
public:
    // XP2 declaration 0x2431920
    virtual ~AdjustDistrictExtraRegionalYield();  // virtual slot 0
    // XP2 declaration 0x2482e90
    AdjustDistrictExtraRegionalYield();
    // XP2 declaration 0x234a660
    static const char * GetTypeName();
    // XP2 declaration 0x234a670
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustDistrictYieldBasedOnAdjacencyBonus {
    Id source = -1, target = -1;
    bool Initialize(const Arguments&);
    bool Apply(DistrictYields&) const;
    bool Remove(DistrictYields&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictYieldBasedOnAdjacencyBonus
public:
    // XP2 declaration 0x2431a00
    virtual ~AdjustDistrictYieldBasedOnAdjacencyBonus();  // virtual slot 0
    // XP2 declaration 0x2485430
    AdjustDistrictYieldBasedOnAdjacencyBonus();
    // XP2 declaration 0x234aeb0
    static const char * GetTypeName();
    // XP2 declaration 0x234aec0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustDistrictYieldChange {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(DistrictYields&) const;
    bool Remove(DistrictYields&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictYieldChange
public:
    // XP2 declaration 0x2431a20
    virtual ~AdjustDistrictYieldChange();  // virtual slot 0
    // XP2 declaration 0x2485990
    AdjustDistrictYieldChange();
    // XP2 declaration 0x234afc0
    static const char * GetTypeName();
    // XP2 declaration 0x234afd0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustDistrictYieldModifier {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(DistrictYields&) const;
    bool Remove(DistrictYields&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictYieldModifier
public:
    // XP2 declaration 0x2431a40
    virtual ~AdjustDistrictYieldModifier();  // virtual slot 0
    // XP2 declaration 0x2485ef0
    AdjustDistrictYieldModifier();
    // XP2 declaration 0x234b0e0
    static const char * GetTypeName();
    // XP2 declaration 0x234b0f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustFollowerYieldModifier {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustFollowerYieldModifier
public:
    // XP2 declaration 0x2431c80
    virtual ~AdjustFollowerYieldModifier();  // virtual slot 0
    // XP2 declaration 0x248a500
    AdjustFollowerYieldModifier();
    // XP2 declaration 0x234c3e0
    static const char * GetTypeName();
    // XP2 declaration 0x234c3f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerYieldChange {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(initialization::Player&, const plot_yield::YieldTypes&) const;
    bool Remove(initialization::Player&, const plot_yield::YieldTypes&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerYieldChange
public:
    // XP2 declaration 0x24326c0
    virtual ~AdjustPlayerYieldChange();  // virtual slot 0
    // XP2 declaration 0x24a4b50
    AdjustPlayerYieldChange();
    // XP2 declaration 0x2352520
    static const char * GetTypeName();
    // XP2 declaration 0x2352530
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustResourceYieldByCount {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustResourceYieldByCount
public:
    // XP2 declaration 0x2432940
    virtual ~AdjustResourceYieldByCount();  // virtual slot 0
    // XP2 declaration 0x24aa9c0
    AdjustResourceYieldByCount();
    // XP2 declaration 0x2353da0
    static const char * GetTypeName();
    // XP2 declaration 0x2353db0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustWonderYieldChange {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustWonderYieldChange
public:
    // XP2 declaration 0x2433900
    virtual ~AdjustWonderYieldChange();  // virtual slot 0
    // XP2 declaration 0x24ce120
    AdjustWonderYieldChange();
    // XP2 declaration 0x235cc90
    static const char * GetTypeName();
    // XP2 declaration 0x235cca0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustYieldByNumberOfResources {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustYieldByNumberOfResources
public:
    // XP2 declaration 0x2433920
    virtual ~AdjustYieldByNumberOfResources();  // virtual slot 0
    // XP2 declaration 0x24ce680
    AdjustYieldByNumberOfResources();
    // XP2 declaration 0x235cdb0
    static const char * GetTypeName();
    // XP2 declaration 0x235cdc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct CityAdjustBuildingFeatureYieldChange {
    Id feature = -1, yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::CityAdjustBuildingFeatureYieldChange
public:
    // XP2 declaration 0x2433b70
    virtual ~CityAdjustBuildingFeatureYieldChange();  // virtual slot 0
    // XP2 declaration 0x24d1a50
    CityAdjustBuildingFeatureYieldChange();
    // XP2 declaration 0x235e940
    static const char * GetTypeName();
    // XP2 declaration 0x235e950
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustBuildingYieldChange {
    Id building = -1, yield = -1, amount = 0;
    bool city_states_only = false;
    bool Initialize(const Arguments&);
    bool Apply(Record&);
    bool Remove(Record&);

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustBuildingYieldChange
public:
    // XP2 declaration 0x2435930
    virtual ~AdjustBuildingYieldChange();  // virtual slot 0
    // XP2 declaration 0x2575c70
    AdjustBuildingYieldChange();
    // XP2 declaration 0x23a2010
    static const char * GetTypeName();
    // XP2 declaration 0x23a2020
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustBuildingYieldModifiersForDistrict {
    Id district = -1, yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    // With no explicit collection indices, the definition order is dense.
    bool Apply(Record&, std::span<const Id> indices = {}) const;
    bool Remove(Record&, std::span<const Id> indices = {}) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustBuildingYieldModifiersForDistrict
public:
    // XP2 declaration 0x2435950
    virtual ~AdjustBuildingYieldModifiersForDistrict();  // virtual slot 0
    // XP2 declaration 0x25761d0
    AdjustBuildingYieldModifiersForDistrict();
    // XP2 declaration 0x23a2230
    static const char * GetTypeName();
    // XP2 declaration 0x23a2240
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityAllYieldsChange {
    Id amount = 0;
    bool Initialize(const Arguments&);
    // With no explicit collection indices, the definition order is dense.
    bool Apply(Record&, std::span<const Id> indices = {}) const;
    bool Remove(Record&, std::span<const Id> indices = {}) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityAllYieldsChange
public:
    // XP2 declaration 0x2435990
    virtual ~AdjustCityAllYieldsChange();  // virtual slot 0
    // XP2 declaration 0x2576c90
    AdjustCityAllYieldsChange();
    // XP2 declaration 0x23a25a0
    static const char * GetTypeName();
    // XP2 declaration 0x23a25b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityAllowedIncomingRegionalStacking {
    Id yield = -1;
    bool Initialize(const Arguments&);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityAllowedIncomingRegionalStacking
public:
    // XP2 declaration 0x24359d0
    virtual ~AdjustCityAllowedIncomingRegionalStacking();  // virtual slot 0
    // XP2 declaration 0x2577750
    AdjustCityAllowedIncomingRegionalStacking();
    // XP2 declaration 0x23a2810
    static const char * GetTypeName();
    // XP2 declaration 0x23a2820
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityYieldPerPopulation {
    Id yield = -1;
    float amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityYieldPerPopulation
public:
    // XP2 declaration 0x2435cd0
    virtual ~AdjustCityYieldPerPopulation();  // virtual slot 0
    // XP2 declaration 0x257f8d0
    AdjustCityYieldPerPopulation();
    // XP2 declaration 0x23a4030
    static const char * GetTypeName();
    // XP2 declaration 0x23a4040
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustDistrictYieldBasedOnAppeal {
    Id district = -1, yield = -1, minimum = 0, tiles = 1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(plot_yield::CityState&) const;
    bool Remove(plot_yield::CityState&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictYieldBasedOnAppeal
public:
    // XP2 declaration 0x2435e00
    // XP2 declaration 0x2435e30
    virtual ~AdjustDistrictYieldBasedOnAppeal();  // virtual slot 0
    // XP2 declaration 0x2582490
    AdjustDistrictYieldBasedOnAppeal();
    // XP2 declaration 0x23a4c20
    static const char * GetTypeName();
    // XP2 declaration 0x23a4c30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityYieldFromPoweredBuilding {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityYieldFromPoweredBuilding
public:
    // XP2 declaration 0x2437790
    virtual ~AdjustCityYieldFromPoweredBuilding();  // virtual slot 0
    // XP2 declaration 0x25ee520
    AdjustCityYieldFromPoweredBuilding();
    // XP2 declaration 0x23cf5d0
    static const char * GetTypeName();
    // XP2 declaration 0x23cf5e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityYieldPerTerrainClassCities {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityYieldPerTerrainClassCities
public:
    // XP2 declaration 0x24377d0
    virtual ~AdjustCityYieldPerTerrainClassCities();  // virtual slot 0
    // XP2 declaration 0x25eefe0
    AdjustCityYieldPerTerrainClassCities();
    // XP2 declaration 0x23cf810
    static const char * GetTypeName();
    // XP2 declaration 0x23cf820
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::yield_effects
