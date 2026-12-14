#pragma once

#include "c6/attachment_effects.hpp"
#include "c6/tourism.hpp"

namespace c6 { struct CityCulture; }
namespace c6::relics { struct Rules; }

namespace c6::tourism {

using civics::PlayerCulture;

class AdjustCityGreenEnergyTourism final : public modifiers::CityEffect {
public:
    using CityEffect::Apply;
    using CityEffect::Remove;
    static std::string_view GetTypeName();
    bool Initialize(const modifiers::Definition&) override;
    bool Apply(found_city::Record&) override;
    bool Remove(found_city::Record&) override;
    std::span<const modifiers::ArgumentFunction> functions{};
private:
    Int amount_ = 0;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityGreenEnergyTourism
public:
    // XP2 declaration 0x2437670
    virtual ~AdjustCityGreenEnergyTourism();  // virtual slot 0
    // XP2 declaration 0x25eb500
    AdjustCityGreenEnergyTourism();
    // XP2 declaration 0x23cee50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

[[nodiscard]] std::optional<modifiers::EffectFactory> TourismEffectFactory(
    Hash type, std::string_view name, std::span<const modifiers::ArgumentFunction> functions = {});

// Resolved arguments. Numeric inputs are signed Q8 and types are collection indices.
struct Arguments {
    Int amount_q8 = 0, modifier_q8 = 0, change_q8 = 0, scaling_q8 = 0;
    Int object = -1, yield = -1, era = -1, improvement = -1, building = -1, slot = -1;
    bool boosts_wonders = false, religious = false, no_tourism = false, enable = false, is_wonder = false;
};

struct AdjustDistrictTourismAdjacencyYieldModifier {
    Int amount = 0, yield = -1;
    bool Initialize(const modifiers::ArgumentProcessor&, std::span<const std::string> yields);
    bool Apply(District&) const;
    bool Remove(District&) const;
};

struct AdjustCityGreatWorkYield {
    Int change = 0, scaling = 0, object = -1, yield = -1;
    bool Initialize(const Arguments&);
    bool Apply(CityCulture&) const;
    bool Remove(CityCulture&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityGreatWorkYield
public:
    // XP2 declaration 0x24312a0
    virtual ~AdjustCityGreatWorkYield();  // virtual slot 0
    // XP2 declaration 0x2473250
    AdjustCityGreatWorkYield();
    // XP2 declaration 0x2346980
    static const char * GetTypeName();
    // XP2 declaration 0x2346990
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityTourismLateEras {
    Int era = -1, modifier = 0;
    bool Initialize(const Arguments&);
    bool Apply(CityCulture&) const;
    bool Remove(CityCulture&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityTourismLateEras
public:
    // XP2 declaration 0x2431500
    virtual ~AdjustCityTourismLateEras();  // virtual slot 0
    // XP2 declaration 0x2479a10
    AdjustCityTourismLateEras();
    // XP2 declaration 0x2347f10
    static const char * GetTypeName();
    // XP2 declaration 0x2347f20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct CityObject final : modifiers::ModifierObject {
    explicit CityObject(Int id) : ModifierObject(id) {}
    City* city = nullptr;
};

struct AdjustCityTourism {
    Int scaling = 0, improvement = -1, object = -1;
    bool wonders = false, religious = false;
    bool Initialize(const Arguments&);
    bool Apply(City&, Int source) const;
    bool Remove(City&, Int source) const;
    bool Apply(const modifiers::Object&, Int source) const;
    bool Remove(const modifiers::Object&, Int source) const;
    [[nodiscard]] modifiers::Effect Bind() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityTourism
public:
    // XP2 declaration 0x2435c90
    virtual ~AdjustCityTourism();  // virtual slot 0
    // XP2 declaration 0x257edd0
    AdjustCityTourism();
    // XP2 declaration 0x23a3c10
    static const char * GetTypeName();
    // XP2 declaration 0x23a3c20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustExtraGreatWorkSlots {
    Int building = -1, slot = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(relics::Buildings&, const PlayerBuildingProduction&, const relics::Rules&) const;
    bool Remove(relics::Buildings&) const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustExtraGreatWorkSlots
public:
    // XP2 declaration 0x2431b00
    virtual ~AdjustExtraGreatWorkSlots();  // virtual slot 0
    // XP2 declaration 0x2487f30
    AdjustExtraGreatWorkSlots();
    // XP2 declaration 0x234b6c0
    static const char * GetTypeName();
    // XP2 declaration 0x234b6d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct GrantYieldPerGreatWorkInCity {
    Int object = -1, yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(const City&, const plot_yield::YieldTypes&) const;
    bool Remove(const City&) const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantYieldPerGreatWorkInCity
public:
    // XP2 declaration 0x2434ab0
    virtual ~GrantYieldPerGreatWorkInCity();  // virtual slot 0
    // XP2 declaration 0x24f3b20
    GrantYieldPerGreatWorkInCity();
    // XP2 declaration 0x236f2e0
    static const char * GetTypeName();
    // XP2 declaration 0x236f2f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerAutoThemedBuilding {
    Int building = -1;
    bool Initialize(const Arguments&);
    bool Apply(PlayerCulture&, const PlayerBuildingProduction&);
    bool Remove(PlayerCulture&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerAutoThemedBuilding
public:
    // XP2 declaration 0x2431fc0
    virtual ~AdjustPlayerAutoThemedBuilding();  // virtual slot 0
    // XP2 declaration 0x2493160
    AdjustPlayerAutoThemedBuilding();
    // XP2 declaration 0x234e170
    static const char * GetTypeName();
    // XP2 declaration 0x234e180
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustAutoThemedBuildingsWithXSlots {
    Int amount = 0;
    bool wonder = false;
    bool Initialize(const Arguments&);
    bool Apply(PlayerCulture&) const;
    bool Remove(PlayerCulture&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAutoThemedBuildingsWithXSlots
public:
    // XP2 declaration 0x2437490
    virtual ~AdjustAutoThemedBuildingsWithXSlots();  // virtual slot 0
    // XP2 declaration 0x25e6450
    AdjustAutoThemedBuildingsWithXSlots();
    // XP2 declaration 0x23cdce0
    static const char * GetTypeName();
    // XP2 declaration 0x23cdcf0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustGreatWorkObjectNoTourism {
    Int object = -1;
    bool disabled = false;
    bool Initialize(const Arguments&);
    bool Apply(PlayerCulture&) const;
    bool Remove(PlayerCulture&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGreatWorkObjectNoTourism
public:
    // XP2 declaration 0x2437a40
    virtual ~AdjustGreatWorkObjectNoTourism();  // virtual slot 0
    // XP2 declaration 0x25f5310
    AdjustGreatWorkObjectNoTourism();
    // XP2 declaration 0x23d12a0
    static const char * GetTypeName();
    // XP2 declaration 0x23d12b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustGreatWorkObjectTourismModifier {
    Int object = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(PlayerCulture&) const;
    bool Remove(PlayerCulture&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGreatWorkObjectTourismModifier
public:
    // XP2 declaration 0x2437a60
    virtual ~AdjustGreatWorkObjectTourismModifier();  // virtual slot 0
    // XP2 declaration 0x25f5870
    AdjustGreatWorkObjectTourismModifier();
    // XP2 declaration 0x23d13b0
    static const char * GetTypeName();
    // XP2 declaration 0x23d13c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerAlwaysFullReligiousTourism {
    bool enable = false;
    bool Initialize(const Arguments&);
    bool Apply(PlayerCulture&) const;
    bool Remove(PlayerCulture&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerAlwaysFullReligiousTourism
public:
    // XP2 declaration 0x2431fa0
    virtual ~AdjustPlayerAlwaysFullReligiousTourism();  // virtual slot 0
    // XP2 declaration 0x2492c00
    AdjustPlayerAlwaysFullReligiousTourism();
    // XP2 declaration 0x234e0a0
    static const char * GetTypeName();
    // XP2 declaration 0x234e0b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerTourismFromNationalParks {
    Int amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(culture_operations::NationalParks&, Int player) const;
    bool Remove(culture_operations::NationalParks&, Int player) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerTourismFromNationalParks
public:
    // XP2 declaration 0x2436350
    virtual ~AdjustPlayerTourismFromNationalParks();  // virtual slot 0
    // XP2 declaration 0x2590190
    AdjustPlayerTourismFromNationalParks();
    // XP2 declaration 0x23a7f00
    static const char * GetTypeName();
    // XP2 declaration 0x23a7f10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustDistrictTourismChange {
    Int amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(District&) const;
    bool Remove(District&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictTourismChange
public:
    // XP2 declaration 0x24319c0
    virtual ~AdjustDistrictTourismChange();  // virtual slot 0
    // XP2 declaration 0x2484970
    AdjustDistrictTourismChange();
    // XP2 declaration 0x234acf0
    static const char * GetTypeName();
    // XP2 declaration 0x234ad00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityImprovementTourism {
    Int amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(City&) const;
    bool Remove(City&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityImprovementTourism
public:
    // XP2 declaration 0x2437690
    virtual ~AdjustCityImprovementTourism();  // virtual slot 0
    // XP2 declaration 0x25eba60
    AdjustCityImprovementTourism();
    // XP2 declaration 0x23cef20
    static const char * GetTypeName();
    // XP2 declaration 0x23cef30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityNationalParkTourism {
    Int amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(City&) const;
    bool Remove(City&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityNationalParkTourism
public:
    // XP2 declaration 0x24376b0
    virtual ~AdjustCityNationalParkTourism();  // virtual slot 0
    // XP2 declaration 0x25ebfc0
    AdjustCityNationalParkTourism();
    // XP2 declaration 0x23cf000
    static const char * GetTypeName();
    // XP2 declaration 0x23cf010
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityTourismPerFeature {
    Int amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(City&) const;
    bool Remove(City&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityTourismPerFeature
public:
    // XP2 declaration 0x2437770
    virtual ~AdjustCityTourismPerFeature();  // virtual slot 0
    // XP2 declaration 0x25edfc0
    AdjustCityTourismPerFeature();
    // XP2 declaration 0x23cf4f0
    static const char * GetTypeName();
    // XP2 declaration 0x23cf500
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustAllGreatWorksTourismModifier {
    Int amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(PlayerCulture&) const;
    bool Remove(PlayerCulture&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAllGreatWorksTourismModifier
public:
    // XP2 declaration 0x24373a0
    virtual ~AdjustAllGreatWorksTourismModifier();  // virtual slot 0
    // XP2 declaration 0x25e43e0
    AdjustAllGreatWorksTourismModifier();
    // XP2 declaration 0x23cd2d0
    static const char * GetTypeName();
    // XP2 declaration 0x23cd2e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustAllGreatWorksYieldsModifier {
    Int amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(PlayerCulture&) const;
    bool Remove(PlayerCulture&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAllGreatWorksYieldsModifier
public:
    // XP2 declaration 0x24373c0
    virtual ~AdjustAllGreatWorksYieldsModifier();  // virtual slot 0
    // XP2 declaration 0x25e4940
    AdjustAllGreatWorksYieldsModifier();
    // XP2 declaration 0x23cd3b0
    static const char * GetTypeName();
    // XP2 declaration 0x23cd3c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerReligiousTourismReduction {
    Int modifier = 0;
    bool Initialize(const Arguments&);
    bool Apply(PlayerCulture&) const;
    bool Remove(PlayerCulture&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerReligiousTourismReduction
public:
    // XP2 declaration 0x2432330
    virtual ~AdjustPlayerReligiousTourismReduction();  // virtual slot 0
    // XP2 declaration 0x249bf70
    AdjustPlayerReligiousTourismReduction();
    // XP2 declaration 0x234ff70
    static const char * GetTypeName();
    // XP2 declaration 0x234ff80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerTourism {
    Int amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(PlayerCulture&) const;
    bool Remove(PlayerCulture&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerTourism
public:
    // XP2 declaration 0x2432450
    virtual ~AdjustPlayerTourism();  // virtual slot 0
    // XP2 declaration 0x249e580
    AdjustPlayerTourism();
    // XP2 declaration 0x2350cf0
    static const char * GetTypeName();
    // XP2 declaration 0x2350d00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerTradeRouteTourismModifier {
    Int amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(PlayerCulture&) const;
    bool Remove(PlayerCulture&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerTradeRouteTourismModifier
public:
    // XP2 declaration 0x24324f0
    virtual ~AdjustPlayerTradeRouteTourismModifier();  // virtual slot 0
    // XP2 declaration 0x24a0160
    AdjustPlayerTradeRouteTourismModifier();
    // XP2 declaration 0x23513f0
    static const char * GetTypeName();
    // XP2 declaration 0x2351400
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerOverallTourismReduction {
    Int modifier = 0;
    bool Initialize(const Arguments&);
    bool Apply(PlayerCulture&) const;
    bool Remove(PlayerCulture&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerOverallTourismReduction
public:
    // XP2 declaration 0x2437ee0
    virtual ~AdjustPlayerOverallTourismReduction();  // virtual slot 0
    // XP2 declaration 0x26015b0
    AdjustPlayerOverallTourismReduction();
    // XP2 declaration 0x23d3ef0
    static const char * GetTypeName();
    // XP2 declaration 0x23d3f00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::tourism
