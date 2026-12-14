#pragma once

#include "xp2/types.hpp"

#include "c6/found_city/found_city.hpp"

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

public:
    // XP2 declaration 0x2345690
    static const char * GetTypeName();
    // XP2 declaration 0x23456a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24310e0
    void Destruct();
    // XP2 declaration 0x246f6e0
    static void Construct();
};

struct AdjustCityYieldChange {
    std::vector<Id> yields{}, amounts{};
    bool Initialize(std::span<const Id> types, std::span<const Id> amounts_q8);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

public:
    // XP2 declaration 0x2348db0
    static const char * GetTypeName();
    // XP2 declaration 0x2348dc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431640
    // XP2 declaration 0x2431670
    void Destruct();
    // XP2 declaration 0x247d130
    static void Construct();
};

struct AdjustCityYieldModifierFromFaith {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

public:
    // XP2 declaration 0x2349470
    static const char * GetTypeName();
    // XP2 declaration 0x2349480
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431700
    void Destruct();
    // XP2 declaration 0x247e230
    static void Construct();
};

struct AdjustCityYieldPerDistrict {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

public:
    // XP2 declaration 0x2349590
    static const char * GetTypeName();
    // XP2 declaration 0x23495a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431720
    void Destruct();
    // XP2 declaration 0x247e790
    static void Construct();
};

struct AdjustCityYieldPerTerrainType {
    Id terrain = -1, yield = -1, amount_q8 = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

public:
    // XP2 declaration 0x2349840
    static const char * GetTypeName();
    // XP2 declaration 0x2349850
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431760
    void Destruct();
    // XP2 declaration 0x247f2d0
    static void Construct();
};

struct AdjustDistrictBaseYieldChange {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(DistrictYields&) const;
    bool Remove(DistrictYields&) const;

public:
    // XP2 declaration 0x234a2a0
    static const char * GetTypeName();
    // XP2 declaration 0x234a2b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24318a0
    void Destruct();
    // XP2 declaration 0x2481910
    static void Construct();
};

struct AdjustDistrictExtraRegionalYield {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(DistrictWork&) const;
    bool Remove(DistrictWork&) const;

public:
    // XP2 declaration 0x234a660
    static const char * GetTypeName();
    // XP2 declaration 0x234a670
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431920
    void Destruct();
    // XP2 declaration 0x2482e90
    static void Construct();
};

struct AdjustDistrictYieldBasedOnAdjacencyBonus {
    Id source = -1, target = -1;
    bool Initialize(const Arguments&);
    bool Apply(DistrictYields&) const;
    bool Remove(DistrictYields&) const;

public:
    // XP2 declaration 0x234aeb0
    static const char * GetTypeName();
    // XP2 declaration 0x234aec0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431a00
    void Destruct();
    // XP2 declaration 0x2485430
    static void Construct();
};

struct AdjustDistrictYieldChange {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(DistrictYields&) const;
    bool Remove(DistrictYields&) const;

public:
    // XP2 declaration 0x234afc0
    static const char * GetTypeName();
    // XP2 declaration 0x234afd0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431a20
    void Destruct();
    // XP2 declaration 0x2485990
    static void Construct();
};

struct AdjustDistrictYieldModifier {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(DistrictYields&) const;
    bool Remove(DistrictYields&) const;

public:
    // XP2 declaration 0x234b0e0
    static const char * GetTypeName();
    // XP2 declaration 0x234b0f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431a40
    void Destruct();
    // XP2 declaration 0x2485ef0
    static void Construct();
};

struct AdjustFollowerYieldModifier {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

public:
    // XP2 declaration 0x234c3e0
    static const char * GetTypeName();
    // XP2 declaration 0x234c3f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431c80
    void Destruct();
    // XP2 declaration 0x248a500
    static void Construct();
};

struct AdjustPlayerYieldChange {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(initialization::Player&, const plot_yield::YieldTypes&) const;
    bool Remove(initialization::Player&, const plot_yield::YieldTypes&) const;

public:
    // XP2 declaration 0x2352520
    static const char * GetTypeName();
    // XP2 declaration 0x2352530
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24326c0
    void Destruct();
    // XP2 declaration 0x24a4b50
    static void Construct();
};

struct AdjustResourceYieldByCount {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

public:
    // XP2 declaration 0x2353da0
    static const char * GetTypeName();
    // XP2 declaration 0x2353db0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432940
    void Destruct();
    // XP2 declaration 0x24aa9c0
    static void Construct();
};

struct AdjustWonderYieldChange {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

public:
    // XP2 declaration 0x235cc90
    static const char * GetTypeName();
    // XP2 declaration 0x235cca0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433900
    void Destruct();
    // XP2 declaration 0x24ce120
    static void Construct();
};

struct AdjustYieldByNumberOfResources {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

public:
    // XP2 declaration 0x235cdb0
    static const char * GetTypeName();
    // XP2 declaration 0x235cdc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433920
    void Destruct();
    // XP2 declaration 0x24ce680
    static void Construct();
};

struct CityAdjustBuildingFeatureYieldChange {
    Id feature = -1, yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

public:
    // XP2 declaration 0x235e940
    static const char * GetTypeName();
    // XP2 declaration 0x235e950
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433b70
    void Destruct();
    // XP2 declaration 0x24d1a50
    static void Construct();
};

struct AdjustBuildingYieldChange {
    Id building = -1, yield = -1, amount = 0;
    bool city_states_only = false;
    bool Initialize(const Arguments&);
    bool Apply(Record&);
    bool Remove(Record&);

public:
    // XP2 declaration 0x23a2010
    static const char * GetTypeName();
    // XP2 declaration 0x23a2020
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435930
    void Destruct();
    // XP2 declaration 0x2575c70
    static void Construct();
};

struct AdjustBuildingYieldModifiersForDistrict {
    Id district = -1, yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    // With no explicit collection indices, the definition order is dense.
    bool Apply(Record&, std::span<const Id> indices = {}) const;
    bool Remove(Record&, std::span<const Id> indices = {}) const;

public:
    // XP2 declaration 0x23a2230
    static const char * GetTypeName();
    // XP2 declaration 0x23a2240
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435950
    void Destruct();
    // XP2 declaration 0x25761d0
    static void Construct();
};

struct AdjustCityAllYieldsChange {
    Id amount = 0;
    bool Initialize(const Arguments&);
    // With no explicit collection indices, the definition order is dense.
    bool Apply(Record&, std::span<const Id> indices = {}) const;
    bool Remove(Record&, std::span<const Id> indices = {}) const;

public:
    // XP2 declaration 0x23a25a0
    static const char * GetTypeName();
    // XP2 declaration 0x23a25b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435990
    void Destruct();
    // XP2 declaration 0x2576c90
    static void Construct();
};

struct AdjustCityAllowedIncomingRegionalStacking {
    Id yield = -1;
    bool Initialize(const Arguments&);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

public:
    // XP2 declaration 0x23a2810
    static const char * GetTypeName();
    // XP2 declaration 0x23a2820
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24359d0
    void Destruct();
    // XP2 declaration 0x2577750
    static void Construct();
};

struct AdjustCityYieldPerPopulation {
    Id yield = -1;
    float amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

public:
    // XP2 declaration 0x23a4030
    static const char * GetTypeName();
    // XP2 declaration 0x23a4040
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435cd0
    void Destruct();
    // XP2 declaration 0x257f8d0
    static void Construct();
};

struct AdjustDistrictYieldBasedOnAppeal {
    Id district = -1, yield = -1, minimum = 0, tiles = 1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(plot_yield::CityState&) const;
    bool Remove(plot_yield::CityState&) const;

public:
    // XP2 declaration 0x23a4c20
    static const char * GetTypeName();
    // XP2 declaration 0x23a4c30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435e00
    // XP2 declaration 0x2435e30
    void Destruct();
    // XP2 declaration 0x2582490
    static void Construct();
};

struct AdjustCityYieldFromPoweredBuilding {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

public:
    // XP2 declaration 0x23cf5d0
    static const char * GetTypeName();
    // XP2 declaration 0x23cf5e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437790
    void Destruct();
    // XP2 declaration 0x25ee520
    static void Construct();
};

struct AdjustCityYieldPerTerrainClassCities {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

public:
    // XP2 declaration 0x23cf810
    static const char * GetTypeName();
    // XP2 declaration 0x23cf820
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24377d0
    void Destruct();
    // XP2 declaration 0x25eefe0
    static void Construct();
};

} // namespace c6::yield_effects
