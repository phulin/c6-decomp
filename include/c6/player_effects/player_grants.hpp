#pragma once

#include "c6/player_effects/player_effects.hpp"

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

};

struct AdjustPlayerValidImprovement {
    std::vector<Id> improvements;
    bool Initialize(const GrantArguments&);
    bool Apply(Grants&) const;
    bool Remove(Grants&) const;

};

struct AdjustImprovementGoodyHut {
    Id improvement = -1, hut = -1;
    bool Initialize(const GrantArguments&);
    bool Apply(Grants&) const;
    bool Remove(Grants&) const;

};

struct AdjustPlayerAddChopYield {
    Id amount = 0, yield = -1, feature = -1;
    bool Initialize(const GrantArguments&);
    bool Apply(Grants&) const;
    bool Remove(Grants&) const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct AdjustPlayerBanChop {
    Id feature = -1;
    bool Initialize(const GrantArguments&);
    bool Apply(Grants&) const;
    bool Remove(Grants&) const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct AdjustAdditionalPillaging {
    Id amount = 0, district = -1, improvement = -1, plunder = -1;
    bool Initialize(const GrantArguments&);
    bool Apply(Grants&) const;
    bool Remove(Grants&) const;

};

} // namespace c6::player_effects
