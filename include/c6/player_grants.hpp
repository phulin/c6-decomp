#pragma once

#include "c6/player_effects.hpp"

namespace c6 {
struct CityBuildQueue;
struct ProjectProduction;
}

namespace c6::player_effects {

struct Grants {
    Player& player;
    // Borrow the live queue for each entry in player.city_order.
    std::function<CityBuildQueue&(Id)> city{};
    std::function<Id(Id)> project_index{};
    // Event 0x2842ce14, order type, removed item sentinel.
    std::function<void(CityBuildQueue&, Id, Id)> report_order{};

    void Bind(ProjectProduction&);
    void AddSpecialAllowedProject(Id);
    void RemoveSpecialAllowedProject(Id);
    [[nodiscard]] bool GetSpecialAllowedProject(Id) const;
    bool JustRemoveProject(CityBuildQueue&, Id);
    bool RemoveProject(CityBuildQueue&, Id);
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

struct AddPlayerProjectAvailability {
    Id project = -1;
    bool Initialize(const GrantArguments&);
    bool Apply(Grants&) const;
    bool Remove(Grants&) const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AddPlayerProjectAvailability
public:
    // XP2 declaration 0x2430ed0
    virtual ~AddPlayerProjectAvailability();  // virtual slot 0
    // XP2 declaration 0x246a560
    AddPlayerProjectAvailability();
    // XP2 declaration 0x2344080
    static const char * GetTypeName();
    // XP2 declaration 0x2344090
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerValidImprovement {
    std::vector<Id> improvements;
    bool Initialize(const GrantArguments&);
    bool Apply(Grants&) const;
    bool Remove(Grants&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerValidImprovement
public:
    // XP2 declaration 0x2432630
    // XP2 declaration 0x2432660
    virtual ~AdjustPlayerValidImprovement();  // virtual slot 0
    // XP2 declaration 0x24a37e0
    AdjustPlayerValidImprovement();
    // XP2 declaration 0x2352150
    static const char * GetTypeName();
    // XP2 declaration 0x2352160
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustImprovementGoodyHut {
    Id improvement = -1, hut = -1;
    bool Initialize(const GrantArguments&);
    bool Apply(Grants&) const;
    bool Remove(Grants&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustImprovementGoodyHut
public:
    // XP2 declaration 0x2431ea0
    virtual ~AdjustImprovementGoodyHut();  // virtual slot 0
    // XP2 declaration 0x24900c0
    AdjustImprovementGoodyHut();
    // XP2 declaration 0x234d620
    static const char * GetTypeName();
    // XP2 declaration 0x234d630
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerAddChopYield {
    Id amount = 0, yield = -1, feature = -1;
    bool Initialize(const GrantArguments&);
    bool Apply(Grants&) const;
    bool Remove(Grants&) const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerAddChopYield
public:
    // XP2 declaration 0x2437c00
    virtual ~AdjustPlayerAddChopYield();  // virtual slot 0
    // XP2 declaration 0x25f9ed0
    AdjustPlayerAddChopYield();
    // XP2 declaration 0x23d2440
    static const char * GetTypeName();
    // XP2 declaration 0x23d2450
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerBanChop {
    Id feature = -1;
    bool Initialize(const GrantArguments&);
    bool Apply(Grants&) const;
    bool Remove(Grants&) const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerBanChop
public:
    // XP2 declaration 0x2437c60
    virtual ~AdjustPlayerBanChop();  // virtual slot 0
    // XP2 declaration 0x25faed0
    AdjustPlayerBanChop();
    // XP2 declaration 0x23d2720
    static const char * GetTypeName();
    // XP2 declaration 0x23d2730
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustAdditionalPillaging {
    Id amount = 0, district = -1, improvement = -1, plunder = -1;
    bool Initialize(const GrantArguments&);
    bool Apply(Grants&) const;
    bool Remove(Grants&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAdditionalPillaging
public:
    // XP2 declaration 0x2437300
    virtual ~AdjustAdditionalPillaging();  // virtual slot 0
    // XP2 declaration 0x25e2900
    AdjustAdditionalPillaging();
    // XP2 declaration 0x23cccc0
    static const char * GetTypeName();
    // XP2 declaration 0x23cccd0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::player_effects
