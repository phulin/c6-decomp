#pragma once

#include "XP2/Types.hpp"

#include "GameCore/City/Gold.hpp"

namespace Simulation::Initialization { struct GrantPlayer; }

namespace Simulation::PurchaseEffects {
using Int = std::int32_t;

// Decoded argument values. Numeric arguments are signed Q8.

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x24310a0
struct AdjustBuildingPurchaseCost {
    Simulation::PurchaseEffects::Int building = -1, amount = 0;
    bool Initialize(Simulation::PurchaseEffects::Int type = -1, Simulation::PurchaseEffects::Int amount_q8 = 0);
    bool Apply(GameCore::City::Gold& gold, const Simulation::PlayerBuildingProduction& player) const;
    bool Remove(GameCore::City::Gold& gold, const Simulation::PlayerBuildingProduction& player) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x246ec20
    static void Construct();
};

// Linux XP2 RVA 0x24335b0 0x24335e0
struct AdjustUnitPurchaseCost {
    std::vector<Simulation::PurchaseEffects::Int> units{}, amounts{};
    bool Initialize(std::span<const Simulation::PurchaseEffects::Int> types, std::span<const Simulation::PurchaseEffects::Int> amounts_q8);
    bool Apply(GameCore::City::Gold& gold, const Simulation::Initialization::GrantPlayer& owner) const;
    bool Remove(GameCore::City::Gold& gold, const Simulation::Initialization::GrantPlayer& owner) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24c6a70
    static void Construct();
};

// Linux XP2 RVA 0x24373e0 0x2437410
struct AdjustAllUnitsPurchaseCost {
    Simulation::PurchaseEffects::Int amount = 0;
    std::string domain{};
    bool include_civilian = false;
    bool Initialize(Simulation::PurchaseEffects::Int amount_q8 = 0, std::string unit_domain = {}, bool civilians = false);
    bool Apply(GameCore::City::Gold& gold, std::span<const Simulation::TrainingDefinition> definitions) const;
    bool Remove(GameCore::City::Gold& gold, std::span<const Simulation::TrainingDefinition> definitions) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25e4ec0
    static void Construct();
};

// Linux XP2 RVA 0x2435830
struct AdjustAllBuildingsPurchaseCost {
    Simulation::PurchaseEffects::Int amount = 0;
    bool Initialize(Simulation::PurchaseEffects::Int amount_q8 = 0);
    bool Apply(GameCore::City::Gold& gold) const;
    bool Remove(GameCore::City::Gold& gold) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2574170
    static void Construct();
};

// Linux XP2 RVA 0x2437380
struct AdjustAllDistrictsPurchaseCost {
    Simulation::PurchaseEffects::Int amount = 0;
    bool Initialize(Simulation::PurchaseEffects::Int amount_q8 = 0);
    bool Apply(GameCore::City::Gold& gold) const;
    bool Remove(GameCore::City::Gold& gold) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25e3e80
    static void Construct();
};

// Linux XP2 RVA 0x2435a90
struct AdjustCityGoldFromCitizens {
    Simulation::PurchaseEffects::Int amount = 0;
    bool Initialize(Simulation::PurchaseEffects::Int amount_q8 = 0);
    bool Apply(GameCore::City::Gold& gold) const;
    bool Remove(GameCore::City::Gold& gold) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2579790
    static void Construct();
};

// Linux XP2 RVA 0x2432780
struct AdjustPlotPurchaseCost {
    Simulation::PurchaseEffects::Int amount = 0;
    bool Initialize(Simulation::PurchaseEffects::Int amount_q8 = 0);
    bool Apply(Simulation::CityPurchase& city) const;
    bool Remove(Simulation::CityPurchase& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24a6b90
    static void Construct();
};

// Linux XP2 RVA 0x24381a0
struct AdjustPlotPurchaseCostTerrain {
    Simulation::PurchaseEffects::Int terrain = -1, amount = 0;
    bool Initialize(Simulation::PurchaseEffects::Int type = -1, Simulation::PurchaseEffects::Int amount_q8 = 0);
    bool Apply(Simulation::CityPurchase& city) const;
    bool Remove(Simulation::CityPurchase& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2608ca0
    static void Construct();
};

// Linux XP2 RVA 0x2434270
struct EnableBuildingFaithPurchase {
    Simulation::PurchaseEffects::Int district = -1;
    bool Initialize(Simulation::PurchaseEffects::Int type = -1);
    bool Apply(GameCore::City::Gold& gold, std::span<const Simulation::BuildingDefinition> definitions) const;
    bool Remove(GameCore::City::Gold& gold, std::span<const Simulation::BuildingDefinition> definitions) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24e0430
    static void Construct();
};

// Linux XP2 RVA 0x2434290
struct EnableSpecificBuildingFaithPurchase {
    Simulation::PurchaseEffects::Int building = -1;
    bool Initialize(Simulation::PurchaseEffects::Int type = -1);
    bool Apply(GameCore::City::Gold& gold) const;
    bool Remove(GameCore::City::Gold& gold) const;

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
    bool Apply(GameCore::City::Gold& gold, std::span<const Simulation::TrainingDefinition> definitions,
        const GameCore::Tag::Repository& tags, bool heroes_active) const;
    bool Remove(GameCore::City::Gold& gold, std::span<const Simulation::TrainingDefinition> definitions,
        const GameCore::Tag::Repository& tags, bool heroes_active) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24e0ef0
    static void Construct();
};

} // namespace GameEffects::Effects
