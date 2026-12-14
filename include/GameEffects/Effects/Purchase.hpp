#pragma once

#include "XP2/Types.hpp"

#include "GameCore/City/Gold.hpp"

namespace c6::initialization { struct GrantPlayer; }

namespace c6::purchase_effects {
using Int = std::int32_t;

// Decoded argument values. Numeric arguments are signed Q8.

// Linux XP2 RVA 0x24310a0
struct AdjustBuildingPurchaseCost {
    Int building = -1, amount = 0;
    bool Initialize(Int type = -1, Int amount_q8 = 0);
    bool Apply(CityGold& gold, const PlayerBuildingProduction& player) const;
    bool Remove(CityGold& gold, const PlayerBuildingProduction& player) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x246ec20
    static void Construct();
};

// Linux XP2 RVA 0x24335b0 0x24335e0
struct AdjustUnitPurchaseCost {
    std::vector<Int> units{}, amounts{};
    bool Initialize(std::span<const Int> types, std::span<const Int> amounts_q8);
    bool Apply(CityGold& gold, const initialization::GrantPlayer& owner) const;
    bool Remove(CityGold& gold, const initialization::GrantPlayer& owner) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24c6a70
    static void Construct();
};

// Linux XP2 RVA 0x24373e0 0x2437410
struct AdjustAllUnitsPurchaseCost {
    Int amount = 0;
    std::string domain{};
    bool include_civilian = false;
    bool Initialize(Int amount_q8 = 0, std::string unit_domain = {}, bool civilians = false);
    bool Apply(CityGold& gold, std::span<const TrainingDefinition> definitions) const;
    bool Remove(CityGold& gold, std::span<const TrainingDefinition> definitions) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25e4ec0
    static void Construct();
};

// Linux XP2 RVA 0x2435830
struct AdjustAllBuildingsPurchaseCost {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(CityGold& gold) const;
    bool Remove(CityGold& gold) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2574170
    static void Construct();
};

// Linux XP2 RVA 0x2437380
struct AdjustAllDistrictsPurchaseCost {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(CityGold& gold) const;
    bool Remove(CityGold& gold) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25e3e80
    static void Construct();
};

// Linux XP2 RVA 0x2435a90
struct AdjustCityGoldFromCitizens {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(CityGold& gold) const;
    bool Remove(CityGold& gold) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2579790
    static void Construct();
};

// Linux XP2 RVA 0x2432780
struct AdjustPlotPurchaseCost {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(CityPurchase& city) const;
    bool Remove(CityPurchase& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24a6b90
    static void Construct();
};

// Linux XP2 RVA 0x24381a0
struct AdjustPlotPurchaseCostTerrain {
    Int terrain = -1, amount = 0;
    bool Initialize(Int type = -1, Int amount_q8 = 0);
    bool Apply(CityPurchase& city) const;
    bool Remove(CityPurchase& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2608ca0
    static void Construct();
};

// Linux XP2 RVA 0x2434270
struct EnableBuildingFaithPurchase {
    Int district = -1;
    bool Initialize(Int type = -1);
    bool Apply(CityGold& gold, std::span<const BuildingDefinition> definitions) const;
    bool Remove(CityGold& gold, std::span<const BuildingDefinition> definitions) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24e0430
    static void Construct();
};

// Linux XP2 RVA 0x2434290
struct EnableSpecificBuildingFaithPurchase {
    Int building = -1;
    bool Initialize(Int type = -1);
    bool Apply(CityGold& gold) const;
    bool Remove(CityGold& gold) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24e0990
    static void Construct();
};

// Linux XP2 RVA 0x24342b0 0x24342e0
struct EnableUnitFaithPurchase {
    std::string tag{};
    bool Initialize(std::string unit_tag = {});
    bool Apply(CityGold& gold, std::span<const TrainingDefinition> definitions,
        const TagRepository& tags, bool heroes_active) const;
    bool Remove(CityGold& gold, std::span<const TrainingDefinition> definitions,
        const TagRepository& tags, bool heroes_active) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24e0ef0
    static void Construct();
};

} // namespace c6::purchase_effects
