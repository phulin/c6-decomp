#pragma once

#include "xp2/types.hpp"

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

public:
    // XP2 declaration 0x2345400
    static const char * GetTypeName();
    // XP2 declaration 0x2345410
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24310a0
    void Destruct();
    // XP2 declaration 0x246ec20
    static void Construct();
};

struct AdjustUnitPurchaseCost {
    std::vector<Int> units{}, amounts{};
    bool Initialize(std::span<const Int> types, std::span<const Int> amounts_q8);
    bool Apply(CityGold& gold, const initialization::GrantPlayer& owner) const;
    bool Remove(CityGold& gold, const initialization::GrantPlayer& owner) const;

public:
    // XP2 declaration 0x235aae0
    static const char * GetTypeName();
    // XP2 declaration 0x235aaf0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24335b0
    // XP2 declaration 0x24335e0
    void Destruct();
    // XP2 declaration 0x24c6a70
    static void Construct();
};

struct AdjustAllUnitsPurchaseCost {
    Int amount = 0;
    std::string domain{};
    bool include_civilian = false;
    bool Initialize(Int amount_q8 = 0, std::string unit_domain = {}, bool civilians = false);
    bool Apply(CityGold& gold, std::span<const TrainingDefinition> definitions) const;
    bool Remove(CityGold& gold, std::span<const TrainingDefinition> definitions) const;

public:
    // XP2 declaration 0x23cd490
    static const char * GetTypeName();
    // XP2 declaration 0x23cd4a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24373e0
    // XP2 declaration 0x2437410
    void Destruct();
    // XP2 declaration 0x25e4ec0
    static void Construct();
};

struct AdjustAllBuildingsPurchaseCost {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(CityGold& gold) const;
    bool Remove(CityGold& gold) const;

public:
    // XP2 declaration 0x23a17c0
    static const char * GetTypeName();
    // XP2 declaration 0x23a17d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435830
    void Destruct();
    // XP2 declaration 0x2574170
    static void Construct();
};

struct AdjustAllDistrictsPurchaseCost {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(CityGold& gold) const;
    bool Remove(CityGold& gold) const;

public:
    // XP2 declaration 0x23cd130
    static const char * GetTypeName();
    // XP2 declaration 0x23cd140
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437380
    void Destruct();
    // XP2 declaration 0x25e3e80
    static void Construct();
};

struct AdjustCityGoldFromCitizens {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(CityGold& gold) const;
    bool Remove(CityGold& gold) const;

public:
    // XP2 declaration 0x23a2d50
    static const char * GetTypeName();
    // XP2 declaration 0x23a2d60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435a90
    void Destruct();
    // XP2 declaration 0x2579790
    static void Construct();
};

struct AdjustPlotPurchaseCost {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(CityPurchase& city) const;
    bool Remove(CityPurchase& city) const;

public:
    // XP2 declaration 0x2352df0
    static const char * GetTypeName();
    // XP2 declaration 0x2352e00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432780
    void Destruct();
    // XP2 declaration 0x24a6b90
    static void Construct();
};

struct AdjustPlotPurchaseCostTerrain {
    Int terrain = -1, amount = 0;
    bool Initialize(Int type = -1, Int amount_q8 = 0);
    bool Apply(CityPurchase& city) const;
    bool Remove(CityPurchase& city) const;

public:
    // XP2 declaration 0x23d5fd0
    static const char * GetTypeName();
    // XP2 declaration 0x23d5fe0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24381a0
    void Destruct();
    // XP2 declaration 0x2608ca0
    static void Construct();
};

struct EnableBuildingFaithPurchase {
    Int district = -1;
    bool Initialize(Int type = -1);
    bool Apply(CityGold& gold, std::span<const BuildingDefinition> definitions) const;
    bool Remove(CityGold& gold, std::span<const BuildingDefinition> definitions) const;

public:
    // XP2 declaration 0x23694f0
    static const char * GetTypeName();
    // XP2 declaration 0x2369500
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434270
    void Destruct();
    // XP2 declaration 0x24e0430
    static void Construct();
};

struct EnableSpecificBuildingFaithPurchase {
    Int building = -1;
    bool Initialize(Int type = -1);
    bool Apply(CityGold& gold) const;
    bool Remove(CityGold& gold) const;

public:
    // XP2 declaration 0x23695d0
    static const char * GetTypeName();
    // XP2 declaration 0x23695e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434290
    void Destruct();
    // XP2 declaration 0x24e0990
    static void Construct();
};

struct EnableUnitFaithPurchase {
    std::string tag{};
    bool Initialize(std::string unit_tag = {});
    bool Apply(CityGold& gold, std::span<const TrainingDefinition> definitions,
        const TagRepository& tags, bool heroes_active) const;
    bool Remove(CityGold& gold, std::span<const TrainingDefinition> definitions,
        const TagRepository& tags, bool heroes_active) const;

public:
    // XP2 declaration 0x23696b0
    static const char * GetTypeName();
    // XP2 declaration 0x23696c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24342b0
    // XP2 declaration 0x24342e0
    void Destruct();
    // XP2 declaration 0x24e0ef0
    static void Construct();
};

} // namespace c6::purchase_effects
