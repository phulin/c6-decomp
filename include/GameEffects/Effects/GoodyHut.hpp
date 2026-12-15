#pragma once

#include "GameCore/Player/Goody_Hut.hpp"
#include "GameEffects/TypeInfo.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2434a30
struct GrantYield {
    Simulation::Village::Int yield = -1, amount = 0;
    bool scale = false;
    bool Initialize(Simulation::Village::Int amount_q8 = 0, bool scale_amount = false, Simulation::Village::Int yield_type = -1);
    bool Remove() const;
    [[nodiscard]] bool SupportsRemove() const;
    bool operator()(GameCore::Player::Goody_Hut&, const Simulation::Village::Subject&);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24f2550
    static void Construct();
};

// Linux XP2 RVA 0x2434a50
struct GrantYieldBasedOnCurrentYieldRate {
    Simulation::Village::Int grant = -1, base = -1, multiplier_q8 = 0;
    bool Initialize(Simulation::Village::Int yield_to_grant = -1, Simulation::Village::Int yield_to_base_on = -1, Simulation::Village::Int multiplier = 0);
    bool operator()(GameCore::Player::Goody_Hut&, const Simulation::Village::Subject&) const;
    bool Remove() const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24f2af0
    static void Construct();
};

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2433060
struct AdjustUnitGrantExperience {
    Simulation::Village::Int amount = 0;
    bool Initialize(Simulation::Village::Int amount_q8 = 0);
    bool operator()(GameCore::Player::Goody_Hut&, const Simulation::Village::Subject&) const;
    bool Remove() const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24bad50
    static void Construct();
};

// Linux XP2 RVA 0x2434860
struct GrantRelic {
    Simulation::Village::Int count = 0;
    Simulation::Village::Hash source = Simulation::Initialization::none;
    bool Initialize(Simulation::Village::Int amount_q8 = 0, const char* relic_source = "");
    bool Apply(const GameCore::Player::Instance*, const Simulation::Relics::Player*) const;
    bool operator()(GameCore::Player::Goody_Hut&, const Simulation::Village::Subject&) const;
    bool Remove() const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24ee9e0
    static void Construct();
};

// Linux XP2 RVA 0x2432310
struct AdjustPlayerRandomTechnologyBoostGoodyHut {
    Simulation::Village::Int count = 0;
    Simulation::Village::Int source = 1;
    bool Initialize(Simulation::Village::Int amount_q8 = 0, std::string_view source_name = {});
    bool operator()(GameCore::Player::Goody_Hut&, const Simulation::Village::Subject&) const;
    bool Remove() const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x249ba10
    static void Construct();
};

// Linux XP2 RVA 0x24322f0
struct AdjustPlayerRandomCivicBoostGoodyHut {
    Simulation::Village::Int count = 0;
    Simulation::Village::Int source = 1;
    bool Initialize(Simulation::Village::Int amount_q8 = 0, std::string_view source_name = {});
    bool operator()(GameCore::Player::Goody_Hut&, const Simulation::Village::Subject&) const;
    bool Remove() const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x249b4b0
    static void Construct();
};

// Linux XP2 RVA 0x2434650
struct GrantInfluenceToken {
    GameCore::Player::Influence& player;
    Simulation::Village::Int amount = 0;
    Simulation::Influence::Observer observer{};
    bool Initialize(Simulation::Village::Int amount_q8 = 0);
    bool operator()(GameCore::Player::Goody_Hut&, const Simulation::Village::Subject&) const;
    bool Remove() const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24e91b0
    static void Construct();
};

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2437b80
struct AdjustMostAdvancedStrategicResourceCount {
    Simulation::Village::Int amount = 0;
    bool Initialize(Simulation::Village::Int amount_q8 = 0);
    bool Remove() const;
    [[nodiscard]] bool SupportsRemove() const;
    Simulation::ResourceEffects effects{};
    bool operator()(GameCore::Player::Goody_Hut&, const Simulation::Village::Subject&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25f8950
    static void Construct();
};

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x24337e0
struct AdjustUnitUpgradeGoodyHut {
    const Simulation::Village::Upgrade& manager;
    Simulation::Village::Int count = 0;
    bool Initialize(Simulation::Village::Int amount_q8 = 0);
    bool operator()(GameCore::Player::Goody_Hut&, const Simulation::Village::Subject&) const;
    bool Remove() const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24cb0c0
    static void Construct();
};

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x24313a0
struct AdjustCityPopulation {
    Simulation::Village::Int amount = 0;
    std::function<const Simulation::PopulationEffects*(Simulation::Village::CityRecord&)> effects{};
    bool Initialize(Simulation::Village::Int amount_q8 = 0);
    bool operator()(Simulation::Village::CityRecord&) const;
    bool Remove(Simulation::Village::CityRecord&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2475d80
    static void Construct();
};

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x24345c0
struct GrantFreeUnitInCity {
    std::function<Simulation::Village::TrainingView(Simulation::Village::CityRecord&)> training;
    Simulation::Village::Int type = -1, count = 0;
    bool use_replacement = true;
    bool Initialize(Simulation::Village::Int unit_type = -1, Simulation::Village::Int amount_q8 = 0, bool allow_unique_override = true);
    bool Remove(Simulation::Village::CityRecord&) const;
    [[nodiscard]] bool SupportsRemove() const;
    bool operator()(Simulation::Village::CityRecord&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24e81b0
    static void Construct();
};

// Linux XP2 RVA 0x2434550
struct GrantFreeUnitByClass {
    std::function<Simulation::Village::TrainingView(Simulation::Village::CityRecord&)> training;
    const Simulation::Stats::Training& rules;
    Simulation::Village::Int promotion_class = -1;
    bool Initialize(Simulation::Village::Int unit_promotion_class = -1);
    bool Remove(Simulation::Village::CityRecord&) const;
    [[nodiscard]] bool SupportsRemove() const;
    bool operator()(Simulation::Village::CityRecord&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24e75b0
    static void Construct();
};

} // namespace GameEffects::Effects
