#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Effects/Attachment.hpp"
#include "GameCore/City/Culture.hpp"

namespace GameCore::City { struct Culture; }
namespace Simulation::Relics { struct Rules; }

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2437670
class AdjustCityGreenEnergyTourism final : public Simulation::Modifiers::CityEffectAdapter {
public:
    using Simulation::Modifiers::CityEffectAdapter::Apply;
    using Simulation::Modifiers::CityEffectAdapter::Remove;
    static std::string_view GetTypeName();
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(GameCore::City::Instance&) override;
    bool Remove(GameCore::City::Instance&) override;
    std::span<const GameEffects::ArgumentFunction> functions{};
private:
    Simulation::Tourism::Int amount_ = 0;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25eb500
    static void Construct();
};

} // namespace GameEffects::Effects

namespace Simulation::Tourism {

[[nodiscard]] std::optional<Modifiers::EffectFactory> TourismEffectFactory(
    Hash type, std::string_view name, std::span<const GameEffects::ArgumentFunction> functions = {});

// Resolved arguments. Numeric inputs are signed Q8 and types are collection indices.
struct Arguments {
    Int amount_q8 = 0, modifier_q8 = 0, change_q8 = 0, scaling_q8 = 0;
    Int object = -1, yield = -1, era = -1, improvement = -1, building = -1, slot = -1;
    bool boosts_wonders = false, religious = false, no_tourism = false, enable = false, is_wonder = false;
};

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x24319a0
struct AdjustDistrictTourismAdjacencyYieldModifier {
    Simulation::Tourism::Int amount = 0, yield = -1;
    bool Initialize(const GameEffects::ArgumentProcessor&, std::span<const std::string> yields);
    bool Apply(Simulation::Tourism::District&) const;
    bool Remove(Simulation::Tourism::District&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2484410
    static void Construct();
};

// Linux XP2 RVA 0x24312a0
struct AdjustCityGreatWorkYield {
    Simulation::Tourism::Int change = 0, scaling = 0, object = -1, yield = -1;
    bool Initialize(const Simulation::Tourism::Arguments&);
    bool Apply(GameCore::City::Culture&) const;
    bool Remove(GameCore::City::Culture&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2473250
    static void Construct();
};

// Linux XP2 RVA 0x2431500
struct AdjustCityTourismLateEras {
    Simulation::Tourism::Int era = -1, modifier = 0;
    bool Initialize(const Simulation::Tourism::Arguments&);
    bool Apply(GameCore::City::Culture&) const;
    bool Remove(GameCore::City::Culture&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2479a10
    static void Construct();
};

} // namespace GameEffects::Effects

namespace Simulation::Tourism {

struct CityObject final : GameEffects::Objects::ModifierObject {
    explicit CityObject(Int id) : GameEffects::Objects::ModifierObject(id) {}
    City* city = nullptr;
};

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2435c90
struct AdjustCityTourism {
    Simulation::Tourism::Int scaling = 0, improvement = -1, object = -1;
    bool wonders = false, religious = false;
    bool Initialize(const Simulation::Tourism::Arguments&);
    bool Apply(Simulation::Tourism::City&, Simulation::Tourism::Int source) const;
    bool Remove(Simulation::Tourism::City&, Simulation::Tourism::Int source) const;
    bool Apply(const Simulation::Modifiers::Object&, Simulation::Tourism::Int source) const;
    bool Remove(const Simulation::Modifiers::Object&, Simulation::Tourism::Int source) const;
    [[nodiscard]] Simulation::Modifiers::Effect Bind() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x257edd0
    static void Construct();
};

// Linux XP2 RVA 0x2431b00
struct AdjustExtraGreatWorkSlots {
    Simulation::Tourism::Int building = -1, slot = -1, amount = 0;
    bool Initialize(const Simulation::Tourism::Arguments&);
    bool Apply(Simulation::Relics::Buildings&, const Simulation::PlayerBuildingProduction&, const Simulation::Relics::Rules&) const;
    bool Remove(Simulation::Relics::Buildings&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2487f30
    static void Construct();
};

// Linux XP2 RVA 0x2434ab0
struct GrantYieldPerGreatWorkInCity {
    Simulation::Tourism::Int object = -1, yield = -1, amount = 0;
    bool Initialize(const Simulation::Tourism::Arguments&);
    bool Apply(const Simulation::Tourism::City&, const Simulation::PlotYield::YieldTypes&) const;
    bool Remove(const Simulation::Tourism::City&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24f3b20
    static void Construct();
};

// Linux XP2 RVA 0x2431fc0
struct AdjustPlayerAutoThemedBuilding {
    Simulation::Tourism::Int building = -1;
    bool Initialize(const Simulation::Tourism::Arguments&);
    bool Apply(GameCore::Player::Culture&, const Simulation::PlayerBuildingProduction&);
    bool Remove(GameCore::Player::Culture&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2493160
    static void Construct();
};

// Linux XP2 RVA 0x2437490
struct AdjustAutoThemedBuildingsWithXSlots {
    Simulation::Tourism::Int amount = 0;
    bool wonder = false;
    bool Initialize(const Simulation::Tourism::Arguments&);
    bool Apply(GameCore::Player::Culture&) const;
    bool Remove(GameCore::Player::Culture&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25e6450
    static void Construct();
};

// Linux XP2 RVA 0x2437a40
struct AdjustGreatWorkObjectNoTourism {
    Simulation::Tourism::Int object = -1;
    bool disabled = false;
    bool Initialize(const Simulation::Tourism::Arguments&);
    bool Apply(GameCore::Player::Culture&) const;
    bool Remove(GameCore::Player::Culture&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25f5310
    static void Construct();
};

// Linux XP2 RVA 0x2437a60
struct AdjustGreatWorkObjectTourismModifier {
    Simulation::Tourism::Int object = -1, amount = 0;
    bool Initialize(const Simulation::Tourism::Arguments&);
    bool Apply(GameCore::Player::Culture&) const;
    bool Remove(GameCore::Player::Culture&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25f5870
    static void Construct();
};

// Linux XP2 RVA 0x2431fa0
struct AdjustPlayerAlwaysFullReligiousTourism {
    bool enable = false;
    bool Initialize(const Simulation::Tourism::Arguments&);
    bool Apply(GameCore::Player::Culture&) const;
    bool Remove(GameCore::Player::Culture&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2492c00
    static void Construct();
};

// Linux XP2 RVA 0x2436350
struct AdjustPlayerTourismFromNationalParks {
    Simulation::Tourism::Int amount = 0;
    bool Initialize(const Simulation::Tourism::Arguments&);
    bool Apply(GameCore::Game::NationalParks&, Simulation::Tourism::Int player) const;
    bool Remove(GameCore::Game::NationalParks&, Simulation::Tourism::Int player) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2590190
    static void Construct();
};

// Linux XP2 RVA 0x24319c0
struct AdjustDistrictTourismChange {
    Simulation::Tourism::Int amount = 0;
    bool Initialize(const Simulation::Tourism::Arguments&);
    bool Apply(Simulation::Tourism::District&) const;
    bool Remove(Simulation::Tourism::District&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2484970
    static void Construct();
};

// Linux XP2 RVA 0x2437690
struct AdjustCityImprovementTourism {
    Simulation::Tourism::Int amount = 0;
    bool Initialize(const Simulation::Tourism::Arguments&);
    bool Apply(Simulation::Tourism::City&) const;
    bool Remove(Simulation::Tourism::City&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25eba60
    static void Construct();
};

// Linux XP2 RVA 0x24376b0
struct AdjustCityNationalParkTourism {
    Simulation::Tourism::Int amount = 0;
    bool Initialize(const Simulation::Tourism::Arguments&);
    bool Apply(Simulation::Tourism::City&) const;
    bool Remove(Simulation::Tourism::City&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25ebfc0
    static void Construct();
};

// Linux XP2 RVA 0x2437770
struct AdjustCityTourismPerFeature {
    Simulation::Tourism::Int amount = 0;
    bool Initialize(const Simulation::Tourism::Arguments&);
    bool Apply(Simulation::Tourism::City&) const;
    bool Remove(Simulation::Tourism::City&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25edfc0
    static void Construct();
};

// Linux XP2 RVA 0x24373a0
struct AdjustAllGreatWorksTourismModifier {
    Simulation::Tourism::Int amount = 0;
    bool Initialize(const Simulation::Tourism::Arguments&);
    bool Apply(GameCore::Player::Culture&) const;
    bool Remove(GameCore::Player::Culture&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25e43e0
    static void Construct();
};

// Linux XP2 RVA 0x24373c0
struct AdjustAllGreatWorksYieldsModifier {
    Simulation::Tourism::Int amount = 0;
    bool Initialize(const Simulation::Tourism::Arguments&);
    bool Apply(GameCore::Player::Culture&) const;
    bool Remove(GameCore::Player::Culture&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25e4940
    static void Construct();
};

// Linux XP2 RVA 0x2432330
struct AdjustPlayerReligiousTourismReduction {
    Simulation::Tourism::Int modifier = 0;
    bool Initialize(const Simulation::Tourism::Arguments&);
    bool Apply(GameCore::Player::Culture&) const;
    bool Remove(GameCore::Player::Culture&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x249bf70
    static void Construct();
};

// Linux XP2 RVA 0x2432450
struct AdjustPlayerTourism {
    Simulation::Tourism::Int amount = 0;
    bool Initialize(const Simulation::Tourism::Arguments&);
    bool Apply(GameCore::Player::Culture&) const;
    bool Remove(GameCore::Player::Culture&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x249e580
    static void Construct();
};

// Linux XP2 RVA 0x24324f0
struct AdjustPlayerTradeRouteTourismModifier {
    Simulation::Tourism::Int amount = 0;
    bool Initialize(const Simulation::Tourism::Arguments&);
    bool Apply(GameCore::Player::Culture&) const;
    bool Remove(GameCore::Player::Culture&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24a0160
    static void Construct();
};

// Linux XP2 RVA 0x2437ee0
struct AdjustPlayerOverallTourismReduction {
    Simulation::Tourism::Int modifier = 0;
    bool Initialize(const Simulation::Tourism::Arguments&);
    bool Apply(GameCore::Player::Culture&) const;
    bool Remove(GameCore::Player::Culture&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x26015b0
    static void Construct();
};

} // namespace GameEffects::Effects
