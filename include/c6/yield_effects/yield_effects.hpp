#pragma once

#include "xp2/types.hpp"

#include <string>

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
    std::string description{};
};

// Linux XP2 RVA 0x24310e0
struct AdjustBuildingYieldModifier {
    Id building = -1, yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x246f6e0
    static void Construct();
};

// Linux XP2 RVA 0x2431640 0x2431670
struct AdjustCityYieldChange {
    std::vector<Id> yields{}, amounts{};
    bool Initialize(std::span<const Id> types, std::span<const Id> amounts_q8);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x247d130
    static void Construct();
};

// Linux XP2 RVA 0x2431700
struct AdjustCityYieldModifierFromFaith {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x247e230
    static void Construct();
};

// Linux XP2 RVA 0x2431720
struct AdjustCityYieldPerDistrict {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x247e790
    static void Construct();
};

// Linux XP2 RVA 0x2431760
struct AdjustCityYieldPerTerrainType {
    Id terrain = -1, yield = -1, amount_q8 = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x247f2d0
    static void Construct();
};

// Linux XP2 RVA 0x24318a0
struct AdjustDistrictBaseYieldChange {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(DistrictYields&) const;
    bool Remove(DistrictYields&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2481910
    static void Construct();
};

// Linux XP2 RVA 0x2431920
struct AdjustDistrictExtraRegionalYield {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(DistrictWork&) const;
    bool Remove(DistrictWork&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2482e90
    static void Construct();
};

// Linux XP2 RVA 0x2431a00
struct AdjustDistrictYieldBasedOnAdjacencyBonus {
    Id source = -1, target = -1;
    bool Initialize(const Arguments&);
    bool Apply(DistrictYields&) const;
    bool Remove(DistrictYields&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2485430
    static void Construct();
};

// Linux XP2 RVA 0x2431a20
struct AdjustDistrictYieldChange {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(DistrictYields&) const;
    bool Remove(DistrictYields&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2485990
    static void Construct();
};

// Linux XP2 RVA 0x2431a40
struct AdjustDistrictYieldModifier {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(DistrictYields&) const;
    bool Remove(DistrictYields&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2485ef0
    static void Construct();
};

// Linux XP2 RVA 0x2431c80
struct AdjustFollowerYieldModifier {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x248a500
    static void Construct();
};

// Linux XP2 RVA 0x24326c0
struct AdjustPlayerYieldChange {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(initialization::Player&, const plot_yield::YieldTypes&) const;
    bool Remove(initialization::Player&, const plot_yield::YieldTypes&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24a4b50
    static void Construct();
};

// Linux XP2 RVA 0x2432940
struct AdjustResourceYieldByCount {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24aa9c0
    static void Construct();
};

// Linux XP2 RVA 0x2433900
struct AdjustWonderYieldChange {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24ce120
    static void Construct();
};

// Linux XP2 RVA 0x2433920
struct AdjustYieldByNumberOfResources {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24ce680
    static void Construct();
};

// Linux XP2 RVA 0x2433b70
struct CityAdjustBuildingFeatureYieldChange {
    Id feature = -1, yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24d1a50
    static void Construct();
};

// Linux XP2 RVA 0x2435930
struct AdjustBuildingYieldChange {
    Id building = -1, yield = -1, amount = 0;
    bool city_states_only = false;
    bool Initialize(const Arguments&);
    bool Apply(Record&);
    bool Remove(Record&);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2575c70
    static void Construct();
};

// Linux XP2 RVA 0x2435950
struct AdjustBuildingYieldModifiersForDistrict {
    Id district = -1, yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    // With no explicit collection indices, the definition order is dense.
    bool Apply(Record&, std::span<const Id> indices = {}) const;
    bool Remove(Record&, std::span<const Id> indices = {}) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25761d0
    static void Construct();
};

// Linux XP2 RVA 0x2435990
struct AdjustCityAllYieldsChange {
    Id amount = 0;
    bool Initialize(const Arguments&);
    // With no explicit collection indices, the definition order is dense.
    bool Apply(Record&, std::span<const Id> indices = {}) const;
    bool Remove(Record&, std::span<const Id> indices = {}) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2576c90
    static void Construct();
};

// Linux XP2 RVA 0x24359d0
struct AdjustCityAllowedIncomingRegionalStacking {
    Id yield = -1;
    bool Initialize(const Arguments&);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2577750
    static void Construct();
};

// Linux XP2 RVA 0x2435cd0
struct AdjustCityYieldPerPopulation {
    Id yield = -1;
    float amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x257f8d0
    static void Construct();
};

// Linux XP2 RVA 0x2435e00 0x2435e30
struct AdjustDistrictYieldBasedOnAppeal {
    Id district = -1, yield = -1, minimum = 0, tiles = 1, amount = 0;
    std::string description{};
    bool Initialize(const Arguments&);
    bool Apply(plot_yield::CityState&) const;
    bool Remove(plot_yield::CityState&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2582490
    static void Construct();
};

// Linux XP2 RVA 0x2437790
struct AdjustCityYieldFromPoweredBuilding {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25ee520
    static void Construct();
};

// Linux XP2 RVA 0x24377d0
struct AdjustCityYieldPerTerrainClassCities {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25eefe0
    static void Construct();
};

} // namespace c6::yield_effects
