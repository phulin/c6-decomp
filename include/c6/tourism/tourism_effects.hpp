#pragma once

#include "xp2/types.hpp"

#include "c6/modifiers/attachment_effects.hpp"
#include "c6/tourism/tourism.hpp"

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

public:
    // XP2 declaration 0x23cee50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437670
    void Destruct();
    // XP2 declaration 0x25eb500
    static void Construct();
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

public:
    // XP2 declaration 0x234abd0
    static const char * GetTypeName();
    // XP2 declaration 0x234abe0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24319a0
    void Destruct();
    // XP2 declaration 0x2484410
    static void Construct();
};

struct AdjustCityGreatWorkYield {
    Int change = 0, scaling = 0, object = -1, yield = -1;
    bool Initialize(const Arguments&);
    bool Apply(CityCulture&) const;
    bool Remove(CityCulture&) const;

public:
    // XP2 declaration 0x2346980
    static const char * GetTypeName();
    // XP2 declaration 0x2346990
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24312a0
    void Destruct();
    // XP2 declaration 0x2473250
    static void Construct();
};

struct AdjustCityTourismLateEras {
    Int era = -1, modifier = 0;
    bool Initialize(const Arguments&);
    bool Apply(CityCulture&) const;
    bool Remove(CityCulture&) const;

public:
    // XP2 declaration 0x2347f10
    static const char * GetTypeName();
    // XP2 declaration 0x2347f20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431500
    void Destruct();
    // XP2 declaration 0x2479a10
    static void Construct();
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

public:
    // XP2 declaration 0x23a3c10
    static const char * GetTypeName();
    // XP2 declaration 0x23a3c20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435c90
    void Destruct();
    // XP2 declaration 0x257edd0
    static void Construct();
};

struct AdjustExtraGreatWorkSlots {
    Int building = -1, slot = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(relics::Buildings&, const PlayerBuildingProduction&, const relics::Rules&) const;
    bool Remove(relics::Buildings&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    // XP2 declaration 0x234b6c0
    static const char * GetTypeName();
    // XP2 declaration 0x234b6d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431b00
    void Destruct();
    // XP2 declaration 0x2487f30
    static void Construct();
};

struct GrantYieldPerGreatWorkInCity {
    Int object = -1, yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(const City&, const plot_yield::YieldTypes&) const;
    bool Remove(const City&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    // XP2 declaration 0x236f2e0
    static const char * GetTypeName();
    // XP2 declaration 0x236f2f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434ab0
    void Destruct();
    // XP2 declaration 0x24f3b20
    static void Construct();
};

struct AdjustPlayerAutoThemedBuilding {
    Int building = -1;
    bool Initialize(const Arguments&);
    bool Apply(PlayerCulture&, const PlayerBuildingProduction&);
    bool Remove(PlayerCulture&) const;

public:
    // XP2 declaration 0x234e170
    static const char * GetTypeName();
    // XP2 declaration 0x234e180
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431fc0
    void Destruct();
    // XP2 declaration 0x2493160
    static void Construct();
};

struct AdjustAutoThemedBuildingsWithXSlots {
    Int amount = 0;
    bool wonder = false;
    bool Initialize(const Arguments&);
    bool Apply(PlayerCulture&) const;
    bool Remove(PlayerCulture&) const;

public:
    // XP2 declaration 0x23cdce0
    static const char * GetTypeName();
    // XP2 declaration 0x23cdcf0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437490
    void Destruct();
    // XP2 declaration 0x25e6450
    static void Construct();
};

struct AdjustGreatWorkObjectNoTourism {
    Int object = -1;
    bool disabled = false;
    bool Initialize(const Arguments&);
    bool Apply(PlayerCulture&) const;
    bool Remove(PlayerCulture&) const;

public:
    // XP2 declaration 0x23d12a0
    static const char * GetTypeName();
    // XP2 declaration 0x23d12b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437a40
    void Destruct();
    // XP2 declaration 0x25f5310
    static void Construct();
};

struct AdjustGreatWorkObjectTourismModifier {
    Int object = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(PlayerCulture&) const;
    bool Remove(PlayerCulture&) const;

public:
    // XP2 declaration 0x23d13b0
    static const char * GetTypeName();
    // XP2 declaration 0x23d13c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437a60
    void Destruct();
    // XP2 declaration 0x25f5870
    static void Construct();
};

struct AdjustPlayerAlwaysFullReligiousTourism {
    bool enable = false;
    bool Initialize(const Arguments&);
    bool Apply(PlayerCulture&) const;
    bool Remove(PlayerCulture&) const;

public:
    // XP2 declaration 0x234e0a0
    static const char * GetTypeName();
    // XP2 declaration 0x234e0b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431fa0
    void Destruct();
    // XP2 declaration 0x2492c00
    static void Construct();
};

struct AdjustPlayerTourismFromNationalParks {
    Int amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(culture_operations::NationalParks&, Int player) const;
    bool Remove(culture_operations::NationalParks&, Int player) const;

public:
    // XP2 declaration 0x23a7f00
    static const char * GetTypeName();
    // XP2 declaration 0x23a7f10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436350
    void Destruct();
    // XP2 declaration 0x2590190
    static void Construct();
};

struct AdjustDistrictTourismChange {
    Int amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(District&) const;
    bool Remove(District&) const;

public:
    // XP2 declaration 0x234acf0
    static const char * GetTypeName();
    // XP2 declaration 0x234ad00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24319c0
    void Destruct();
    // XP2 declaration 0x2484970
    static void Construct();
};

struct AdjustCityImprovementTourism {
    Int amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(City&) const;
    bool Remove(City&) const;

public:
    // XP2 declaration 0x23cef20
    static const char * GetTypeName();
    // XP2 declaration 0x23cef30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437690
    void Destruct();
    // XP2 declaration 0x25eba60
    static void Construct();
};

struct AdjustCityNationalParkTourism {
    Int amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(City&) const;
    bool Remove(City&) const;

public:
    // XP2 declaration 0x23cf000
    static const char * GetTypeName();
    // XP2 declaration 0x23cf010
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24376b0
    void Destruct();
    // XP2 declaration 0x25ebfc0
    static void Construct();
};

struct AdjustCityTourismPerFeature {
    Int amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(City&) const;
    bool Remove(City&) const;

public:
    // XP2 declaration 0x23cf4f0
    static const char * GetTypeName();
    // XP2 declaration 0x23cf500
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437770
    void Destruct();
    // XP2 declaration 0x25edfc0
    static void Construct();
};

struct AdjustAllGreatWorksTourismModifier {
    Int amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(PlayerCulture&) const;
    bool Remove(PlayerCulture&) const;

public:
    // XP2 declaration 0x23cd2d0
    static const char * GetTypeName();
    // XP2 declaration 0x23cd2e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24373a0
    void Destruct();
    // XP2 declaration 0x25e43e0
    static void Construct();
};

struct AdjustAllGreatWorksYieldsModifier {
    Int amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(PlayerCulture&) const;
    bool Remove(PlayerCulture&) const;

public:
    // XP2 declaration 0x23cd3b0
    static const char * GetTypeName();
    // XP2 declaration 0x23cd3c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24373c0
    void Destruct();
    // XP2 declaration 0x25e4940
    static void Construct();
};

struct AdjustPlayerReligiousTourismReduction {
    Int modifier = 0;
    bool Initialize(const Arguments&);
    bool Apply(PlayerCulture&) const;
    bool Remove(PlayerCulture&) const;

public:
    // XP2 declaration 0x234ff70
    static const char * GetTypeName();
    // XP2 declaration 0x234ff80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432330
    void Destruct();
    // XP2 declaration 0x249bf70
    static void Construct();
};

struct AdjustPlayerTourism {
    Int amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(PlayerCulture&) const;
    bool Remove(PlayerCulture&) const;

public:
    // XP2 declaration 0x2350cf0
    static const char * GetTypeName();
    // XP2 declaration 0x2350d00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432450
    void Destruct();
    // XP2 declaration 0x249e580
    static void Construct();
};

struct AdjustPlayerTradeRouteTourismModifier {
    Int amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(PlayerCulture&) const;
    bool Remove(PlayerCulture&) const;

public:
    // XP2 declaration 0x23513f0
    static const char * GetTypeName();
    // XP2 declaration 0x2351400
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24324f0
    void Destruct();
    // XP2 declaration 0x24a0160
    static void Construct();
};

struct AdjustPlayerOverallTourismReduction {
    Int modifier = 0;
    bool Initialize(const Arguments&);
    bool Apply(PlayerCulture&) const;
    bool Remove(PlayerCulture&) const;

public:
    // XP2 declaration 0x23d3ef0
    static const char * GetTypeName();
    // XP2 declaration 0x23d3f00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437ee0
    void Destruct();
    // XP2 declaration 0x26015b0
    static void Construct();
};

} // namespace c6::tourism
