#pragma once

#include "c6/purchase.hpp"

namespace c6::initialization { struct GrantPlayer; }

namespace c6::purchase_effects {
using Int = std::int32_t;

// Decoded argument values. Numeric arguments are signed Q8.

struct AdjustBuildingPurchaseCost {
    Int building = -1, amount = 0;
    bool Initialize(Int type = -1, Int amount_q8 = 0);
    bool Apply(CityGold& gold, const PlayerBuildingProduction& player) const;
    bool Remove(CityGold& gold, const PlayerBuildingProduction& player) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustBuildingPurchaseCost
public:
    // XP2 declaration 0x24310a0
    virtual ~AdjustBuildingPurchaseCost();  // virtual slot 0
    // XP2 declaration 0x246ec20
    AdjustBuildingPurchaseCost();
    // XP2 declaration 0x2345400
    static const char * GetTypeName();
    // XP2 declaration 0x2345410
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitPurchaseCost {
    std::vector<Int> units{}, amounts{};
    bool Initialize(std::span<const Int> types, std::span<const Int> amounts_q8);
    bool Apply(CityGold& gold, const initialization::GrantPlayer& owner) const;
    bool Remove(CityGold& gold, const initialization::GrantPlayer& owner) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitPurchaseCost
public:
    // XP2 declaration 0x24335b0
    // XP2 declaration 0x24335e0
    virtual ~AdjustUnitPurchaseCost();  // virtual slot 0
    // XP2 declaration 0x24c6a70
    AdjustUnitPurchaseCost();
    // XP2 declaration 0x235aae0
    static const char * GetTypeName();
    // XP2 declaration 0x235aaf0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustAllUnitsPurchaseCost {
    Int amount = 0;
    std::string domain{};
    bool include_civilian = false;
    bool Initialize(Int amount_q8 = 0, std::string unit_domain = {}, bool civilians = false);
    bool Apply(CityGold& gold, std::span<const TrainingDefinition> definitions) const;
    bool Remove(CityGold& gold, std::span<const TrainingDefinition> definitions) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAllUnitsPurchaseCost
public:
    // XP2 declaration 0x24373e0
    // XP2 declaration 0x2437410
    virtual ~AdjustAllUnitsPurchaseCost();  // virtual slot 0
    // XP2 declaration 0x25e4ec0
    AdjustAllUnitsPurchaseCost();
    // XP2 declaration 0x23cd490
    static const char * GetTypeName();
    // XP2 declaration 0x23cd4a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustAllBuildingsPurchaseCost {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(CityGold& gold) const;
    bool Remove(CityGold& gold) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAllBuildingsPurchaseCost
public:
    // XP2 declaration 0x2435830
    virtual ~AdjustAllBuildingsPurchaseCost();  // virtual slot 0
    // XP2 declaration 0x2574170
    AdjustAllBuildingsPurchaseCost();
    // XP2 declaration 0x23a17c0
    static const char * GetTypeName();
    // XP2 declaration 0x23a17d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustAllDistrictsPurchaseCost {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(CityGold& gold) const;
    bool Remove(CityGold& gold) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAllDistrictsPurchaseCost
public:
    // XP2 declaration 0x2437380
    virtual ~AdjustAllDistrictsPurchaseCost();  // virtual slot 0
    // XP2 declaration 0x25e3e80
    AdjustAllDistrictsPurchaseCost();
    // XP2 declaration 0x23cd130
    static const char * GetTypeName();
    // XP2 declaration 0x23cd140
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityGoldFromCitizens {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(CityGold& gold) const;
    bool Remove(CityGold& gold) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityGoldFromCitizens
public:
    // XP2 declaration 0x2435a90
    virtual ~AdjustCityGoldFromCitizens();  // virtual slot 0
    // XP2 declaration 0x2579790
    AdjustCityGoldFromCitizens();
    // XP2 declaration 0x23a2d50
    static const char * GetTypeName();
    // XP2 declaration 0x23a2d60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlotPurchaseCost {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(CityPurchase& city) const;
    bool Remove(CityPurchase& city) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlotPurchaseCost
public:
    // XP2 declaration 0x2432780
    virtual ~AdjustPlotPurchaseCost();  // virtual slot 0
    // XP2 declaration 0x24a6b90
    AdjustPlotPurchaseCost();
    // XP2 declaration 0x2352df0
    static const char * GetTypeName();
    // XP2 declaration 0x2352e00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlotPurchaseCostTerrain {
    Int terrain = -1, amount = 0;
    bool Initialize(Int type = -1, Int amount_q8 = 0);
    bool Apply(CityPurchase& city) const;
    bool Remove(CityPurchase& city) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlotPurchaseCostTerrain
public:
    // XP2 declaration 0x24381a0
    virtual ~AdjustPlotPurchaseCostTerrain();  // virtual slot 0
    // XP2 declaration 0x2608ca0
    AdjustPlotPurchaseCostTerrain();
    // XP2 declaration 0x23d5fd0
    static const char * GetTypeName();
    // XP2 declaration 0x23d5fe0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct EnableBuildingFaithPurchase {
    Int district = -1;
    bool Initialize(Int type = -1);
    bool Apply(CityGold& gold, std::span<const BuildingDefinition> definitions) const;
    bool Remove(CityGold& gold, std::span<const BuildingDefinition> definitions) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::EnableBuildingFaithPurchase
public:
    // XP2 declaration 0x2434270
    virtual ~EnableBuildingFaithPurchase();  // virtual slot 0
    // XP2 declaration 0x24e0430
    EnableBuildingFaithPurchase();
    // XP2 declaration 0x23694f0
    static const char * GetTypeName();
    // XP2 declaration 0x2369500
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct EnableSpecificBuildingFaithPurchase {
    Int building = -1;
    bool Initialize(Int type = -1);
    bool Apply(CityGold& gold) const;
    bool Remove(CityGold& gold) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::EnableSpecificBuildingFaithPurchase
public:
    // XP2 declaration 0x2434290
    virtual ~EnableSpecificBuildingFaithPurchase();  // virtual slot 0
    // XP2 declaration 0x24e0990
    EnableSpecificBuildingFaithPurchase();
    // XP2 declaration 0x23695d0
    static const char * GetTypeName();
    // XP2 declaration 0x23695e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct EnableUnitFaithPurchase {
    std::string tag{};
    bool Initialize(std::string unit_tag = {});
    bool Apply(CityGold& gold, std::span<const TrainingDefinition> definitions,
        const TagRepository& tags, bool heroes_active) const;
    bool Remove(CityGold& gold, std::span<const TrainingDefinition> definitions,
        const TagRepository& tags, bool heroes_active) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::EnableUnitFaithPurchase
public:
    // XP2 declaration 0x24342b0
    // XP2 declaration 0x24342e0
    virtual ~EnableUnitFaithPurchase();  // virtual slot 0
    // XP2 declaration 0x24e0ef0
    EnableUnitFaithPurchase();
    // XP2 declaration 0x23696b0
    static const char * GetTypeName();
    // XP2 declaration 0x23696c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::purchase_effects
