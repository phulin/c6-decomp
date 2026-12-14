#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Effects/Player.hpp"

namespace GameCore::City { struct BuildQueue; }

namespace Simulation {
struct ProjectProduction;
}

namespace Simulation::PlayerEffects {

struct Grants {
    GameCore::Player::Instance& player;
    // Borrow the live queue for each entry in player.city_order.
    std::function<GameCore::City::BuildQueue&(Id)> city{};
    std::function<Id(Id)> project_index{};
    // Event 0x2842ce14, order type, removed item sentinel.
    std::function<void(GameCore::City::BuildQueue&, Id, Id)> report_order{};

    void Bind(ProjectProduction&);
    void AddSpecialAllowedProject(Id);
    void RemoveSpecialAllowedProject(Id);
    [[nodiscard]] bool GetSpecialAllowedProject(Id) const;
    bool JustRemoveProject(GameCore::City::BuildQueue&, Id);
    bool RemoveProject(GameCore::City::BuildQueue&, Id);
    void AddSpecialAllowedImprovement(Id);
    void RemoveSpecialAllowedImprovement(Id);
    [[nodiscard]] bool GetSpecialAllowedImprovement(Id) const;
    void SetModifiedGoody(Id improvement, Id hut);
    void RemoveModifiedGoody(Id improvement);
    void AddChopFeatureBehavior(Id feature, bool banned, Id yield, Id amount);
    void RemoveChopFeatureBehavior(Id feature, bool banned, Id yield);
    void AddAdditionalPillaging(Id plunder, Id improvement, Id district, Id amount);
    void RemoveAdditionalPillaging(Id plunder, Id improvement, Id district, Id amount);
    [[nodiscard]] std::vector<Id> GetAdditionalPillagingPlunderTypesDistrict(Id) const;
    [[nodiscard]] std::vector<Id> GetAdditionalPillagingPlunderTypesImprovement(Id) const;
};

// Decoded arguments, in definition index space unless a project lookup is supplied.
struct GrantArguments {
    Id project = -1, improvement = -1, hut = -1, feature = -1;
    Id yield = -1, amount_q8 = 0, district = -1;
    std::string plunder_type{};
    std::vector<Id> improvements{};
};

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2430ed0
struct AddPlayerProjectAvailability {
    Simulation::PlayerEffects::Id project = -1;
    bool Initialize(const Simulation::PlayerEffects::GrantArguments&);
    bool Apply(Simulation::PlayerEffects::Grants&) const;
    bool Remove(Simulation::PlayerEffects::Grants&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x246a560
    static void Construct();
};

// Linux XP2 RVA 0x2432630 0x2432660
struct AdjustPlayerValidImprovement {
    std::vector<Simulation::PlayerEffects::Id> improvements;
    bool Initialize(const Simulation::PlayerEffects::GrantArguments&);
    bool Apply(Simulation::PlayerEffects::Grants&) const;
    bool Remove(Simulation::PlayerEffects::Grants&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24a37e0
    static void Construct();
};

// Linux XP2 RVA 0x2431ea0
struct AdjustImprovementGoodyHut {
    Simulation::PlayerEffects::Id improvement = -1, hut = -1;
    bool Initialize(const Simulation::PlayerEffects::GrantArguments&);
    bool Apply(Simulation::PlayerEffects::Grants&) const;
    bool Remove(Simulation::PlayerEffects::Grants&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24900c0
    static void Construct();
};

// Linux XP2 RVA 0x2437c00
struct AdjustPlayerAddChopYield {
    Simulation::PlayerEffects::Id amount = 0, yield = -1, feature = -1;
    bool Initialize(const Simulation::PlayerEffects::GrantArguments&);
    bool Apply(Simulation::PlayerEffects::Grants&) const;
    bool Remove(Simulation::PlayerEffects::Grants&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25f9ed0
    static void Construct();
};

// Linux XP2 RVA 0x2437c60
struct AdjustPlayerBanChop {
    Simulation::PlayerEffects::Id feature = -1;
    bool Initialize(const Simulation::PlayerEffects::GrantArguments&);
    bool Apply(Simulation::PlayerEffects::Grants&) const;
    bool Remove(Simulation::PlayerEffects::Grants&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25faed0
    static void Construct();
};

// Linux XP2 RVA 0x2437300
struct AdjustAdditionalPillaging {
    Simulation::PlayerEffects::Id amount = 0, district = -1, improvement = -1, plunder = -1;
    bool Initialize(const Simulation::PlayerEffects::GrantArguments&);
    bool Apply(Simulation::PlayerEffects::Grants&) const;
    bool Remove(Simulation::PlayerEffects::Grants&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25e2900
    static void Construct();
};

} // namespace GameEffects::Effects
