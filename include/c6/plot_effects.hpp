#pragma once

#include "xp2/types.hpp"

#include "c6/plot_yield/plot_yield.hpp"

namespace c6::plot_effects {

using plot_yield::CityState;
using plot_yield::Hash;
using plot_yield::Index;
using plot_yield::Player;
using plot_yield::Property;
using plot_yield::Rules;

// Definition references resolved by the argument processor. Numeric arguments
// still have their signed Q8 values.
struct Arguments {
    Index amount_q8 = 0, scaling_factor_q8 = 100 * 256;
    Index yield = -1, terrain = -1, improvement = -1, person_class = -1, resource = -1;
    std::string key{};
    Index tiles_required_q8 = 256, district = -1, feature = -1;
};

struct PlotTarget {
    Rules* rules = nullptr;
    std::function<PlotCoord()> location{}; // Empty when the object lacks IPlotInterface.
    std::function<Property()> create_map{}; // Empty uses the standard typed map.
};

struct AdjustImprovementProperty {
    Hash key = 0;
    Index amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(const PlotTarget&) const;
    bool Remove(const PlotTarget&) const;

public:
    // XP2 declaration 0x234d810
    static const char * GetTypeName();
    // XP2 declaration 0x234d820
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431ee0
    void Destruct();
    // XP2 declaration 0x2490b80
    static void Construct();
};

struct GrantImprovementAdjacentYields {
    Index scaling_factor = 100;
    bool Initialize(const Arguments&);
    bool Apply(const PlotTarget&) const;
    bool Remove(const PlotTarget&) const;

public:
    // XP2 declaration 0x23ae1f0
    static const char * GetTypeName();
    // XP2 declaration 0x23ae200
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436d50
    void Destruct();
    // XP2 declaration 0x25a14b0
    static void Construct();
};

struct AdjustCityYieldPerFlood {
    Index yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(CityState&) const;
    bool Remove(CityState&) const;

public:
    // XP2 declaration 0x23cf6f0
    static const char * GetTypeName();
    // XP2 declaration 0x23cf700
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24377b0
    void Destruct();
    // XP2 declaration 0x25eea80
    static void Construct();
};

struct AdjustTerrainYieldFromAdjacentImprovements {
    Index terrain = -1, improvement = -1, yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(CityState&) const;
    bool Remove(CityState&) const;

public:
    // XP2 declaration 0x23d6e10
    static const char * GetTypeName();
    // XP2 declaration 0x23d6e20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438360
    void Destruct();
    // XP2 declaration 0x260d7e0
    static void Construct();
};

struct AdjustCityYieldPerTerrainClassCitiesImprovement {
    Index yield = -1, improvement = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(CityState&) const;
    bool Remove(CityState&) const;

public:
    // XP2 declaration 0x23cf930
    static const char * GetTypeName();
    // XP2 declaration 0x23cf940
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24377f0
    void Destruct();
    // XP2 declaration 0x25ef540
    static void Construct();
};

struct AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource {
    Index person_class = -1, resource = -1, yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

public:
    // XP2 declaration 0x2352640
    static const char * GetTypeName();
    // XP2 declaration 0x2352650
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24326e0
    void Destruct();
    // XP2 declaration 0x24a50b0
    static void Construct();
};

struct AdjustImprovementValidTerrain {
    Index terrain = -1, improvement = -1;
    bool Initialize(const Arguments&);
    bool Apply(CityState&) const;
    bool Remove(CityState&) const;

public:
    // XP2 declaration 0x23d1bd0
    static const char * GetTypeName();
    // XP2 declaration 0x23d1be0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437b20
    void Destruct();
    // XP2 declaration 0x25f7930
    static void Construct();
};

struct AdjustCityAllowedImprovement {
    Index improvement = -1;
    bool Initialize(const Arguments&);
    bool Apply(CityState&) const;
    bool Remove(CityState&) const;

public:
    // XP2 declaration 0x23a2740
    static const char * GetTypeName();
    // XP2 declaration 0x23a2750
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24359b0
    void Destruct();
    // XP2 declaration 0x25771f0
    static void Construct();
};

struct ImprovementAdjacency {
    Index improvement = -1, district = -1, yield = -1, tiles_required = 1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(CityState&) const;
    bool Remove(CityState&) const;

public:
    // XP2 declaration 0x236f690
    static const char * GetTypeName();
    // XP2 declaration 0x236f6a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434af0
    // XP2 declaration 0x2434b20
    void Destruct();
    // XP2 declaration 0x24f4630
    static void Construct();
};

struct DistrictAdjacency {
    Index district = -1, yield = -1, tiles_required = 1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(CityState&) const;
    bool Remove(CityState&) const;

public:
    // XP2 declaration 0x23ad3a0
    static const char * GetTypeName();
    // XP2 declaration 0x23ad3b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436be0
    // XP2 declaration 0x2436c10
    void Destruct();
    // XP2 declaration 0x259e900
    static void Construct();
};

struct FeatureAdjacency {
    Index feature = -1, district = -1, yield = -1, tiles_required = 1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(CityState&) const;
    bool Remove(CityState&) const;

public:
    // XP2 declaration 0x23ad6f0
    static const char * GetTypeName();
    // XP2 declaration 0x23ad700
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436c30
    // XP2 declaration 0x2436c60
    void Destruct();
    // XP2 declaration 0x259eed0
    static void Construct();
};

struct RiverAdjacency {
    Index district = -1, yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(CityState&) const;
    bool Remove(CityState&) const;

public:
    // XP2 declaration 0x23aef40
    static const char * GetTypeName();
    // XP2 declaration 0x23aef50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436e50
    // XP2 declaration 0x2436e80
    void Destruct();
    // XP2 declaration 0x25a2fd0
    static void Construct();
};

struct TerrainAdjacency {
    Index district = -1, terrain = -1, yield = -1, tiles_required = 1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(CityState&) const;
    bool Remove(CityState&) const;

public:
    // XP2 declaration 0x23af240
    static const char * GetTypeName();
    // XP2 declaration 0x23af250
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436ea0
    // XP2 declaration 0x2436ed0
    void Destruct();
    // XP2 declaration 0x25a35a0
    static void Construct();
};

} // namespace c6::plot_effects
