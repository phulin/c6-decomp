#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/CityEffect.hpp"
#include "String/Basic.hpp"

#include <string>

#include "GameCore/Map/Plot/Yields.hpp"

namespace Simulation::PlotEffects {

using PlotYield::CityState;
using PlotYield::Hash;
using PlotYield::Index;
using PlotYield::Player;
using PlotYield::Property;

// Definition references resolved by the argument processor. Numeric arguments
// still have their signed Q8 values.
struct Arguments {
    Index amount_q8 = 0, scaling_factor_q8 = 100 * 256;
    Index yield = -1, terrain = -1, improvement = -1, person_class = -1, resource = -1;
    std::string key{};
    Index tiles_required_q8 = 256, district = -1, feature = -1;
    std::string description{};
};

struct PlotTarget {
    GameCore::Map::Improvement::Yields* rules = nullptr;
    std::function<PlotCoord()> location{}; // Empty when the object lacks IPlotInterface.
    std::function<Property()> create_map{}; // Empty uses the standard typed map.
};

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2431ee0
struct AdjustImprovementProperty {
    Simulation::PlotEffects::Hash key = 0;
    Simulation::PlotEffects::Index amount = 0;
    bool Initialize(const Simulation::PlotEffects::Arguments&);
    bool Apply(const Simulation::PlotEffects::PlotTarget&) const;
    bool Remove(const Simulation::PlotEffects::PlotTarget&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2490b80
    static void Construct();
};

// Linux XP2 RVA 0x2436d50
struct GrantImprovementAdjacentYields {
    Simulation::PlotEffects::Index scaling_factor = 100;
    bool Initialize(const Simulation::PlotEffects::Arguments&);
    bool Apply(const Simulation::PlotEffects::PlotTarget&) const;
    bool Remove(const Simulation::PlotEffects::PlotTarget&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25a14b0
    static void Construct();
};

// Linux XP2 RVA 0x24377b0
struct AdjustCityYieldPerFlood : CityEffect {
    AdjustCityYieldPerFlood();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::YieldTypes m_Yield;
    int m_Amount;
};

// Linux XP2 RVA 0x2438360
struct AdjustTerrainYieldFromAdjacentImprovements {
    Simulation::PlotEffects::Index terrain = -1, improvement = -1, yield = -1, amount = 0;
    bool Initialize(const Simulation::PlotEffects::Arguments&);
    bool Apply(Simulation::PlotYield::CityState&) const;
    bool Remove(Simulation::PlotYield::CityState&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x260d7e0
    static void Construct();
};

// Linux XP2 RVA 0x24377f0
struct AdjustCityYieldPerTerrainClassCitiesImprovement {
    Simulation::PlotEffects::Index yield = -1, improvement = -1, amount = 0;
    bool Initialize(const Simulation::PlotEffects::Arguments&);
    bool Apply(Simulation::PlotYield::CityState&) const;
    bool Remove(Simulation::PlotYield::CityState&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25ef540
    static void Construct();
};

// Linux XP2 RVA 0x24326e0
struct AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource {
    Simulation::PlotEffects::Index person_class = -1, resource = -1, yield = -1, amount = 0;
    bool Initialize(const Simulation::PlotEffects::Arguments&);
    bool Apply(Simulation::PlotYield::Player&) const;
    bool Remove(Simulation::PlotYield::Player&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24a50b0
    static void Construct();
};

// Linux XP2 RVA 0x2437b20
struct AdjustImprovementValidTerrain {
    Simulation::PlotEffects::Index terrain = -1, improvement = -1;
    bool Initialize(const Simulation::PlotEffects::Arguments&);
    bool Apply(Simulation::PlotYield::CityState&) const;
    bool Remove(Simulation::PlotYield::CityState&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25f7930
    static void Construct();
};

// Linux XP2 RVA 0x24359b0 0x25771f0
struct AdjustCityAllowedImprovement : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::ImprovementTypes m_eImprovement;
};

// Linux XP2 RVA 0x2434af0 0x2434b20
struct ImprovementAdjacency {
    Simulation::PlotEffects::Index improvement = -1, district = -1, yield = -1, tiles_required = 1, amount = 0;
    std::string description{};
    bool Initialize(const Simulation::PlotEffects::Arguments&);
    bool Apply(Simulation::PlotYield::CityState&) const;
    bool Remove(Simulation::PlotYield::CityState&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24f4630
    static void Construct();
};

// Linux XP2 RVA 0x2436be0 0x2436c10
struct DistrictAdjacency : CityEffect {
    DistrictAdjacency();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::DistrictTypes m_District;
    GameCore::YieldTypes m_Yield;
    int m_TilesRequired;
    int m_Amount;
    GameCore::LocalizationString m_Description;
};

// Linux XP2 RVA 0x2436c30 0x2436c60
struct FeatureAdjacency : CityEffect {
    FeatureAdjacency();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::DistrictTypes m_District;
    GameCore::FeatureTypes m_Feature;
    GameCore::YieldTypes m_Yield;
    int m_TilesRequired;
    int m_Amount;
    GameCore::LocalizationString m_Description;
};

// Linux XP2 RVA 0x2436e50 0x2436e80
struct RiverAdjacency {
    Simulation::PlotEffects::Index district = -1, yield = -1, amount = 0;
    std::string description{};
    bool Initialize(const Simulation::PlotEffects::Arguments&);
    bool Apply(Simulation::PlotYield::CityState&) const;
    bool Remove(Simulation::PlotYield::CityState&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25a2fd0
    static void Construct();
};

// Linux XP2 RVA 0x2436ea0 0x2436ed0
struct TerrainAdjacency : CityEffect {
    TerrainAdjacency();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::DistrictTypes m_District;
    GameCore::TerrainTypes m_Terrain;
    GameCore::YieldTypes m_Yield;
    int m_TilesRequired;
    int m_Amount;
    GameCore::LocalizationString m_Description;
};

} // namespace GameEffects::Effects
