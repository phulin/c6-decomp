#pragma once

#include "c6/requirements/relation.hpp"

namespace c6::stats { struct Stats; }
namespace c6::great_people { struct GreatPeople; class GreatPeoplePoints; }
namespace c6::tourism { struct Player; }
namespace c6::visibility { struct Instance; }

namespace c6::requirements {

struct StandingUnit {
    std::int32_t owner;
    bool combat = false;
    std::int32_t person_class = -1;
};

struct WallDefinition {
    std::int32_t building;
    std::optional<std::int32_t> hit_points{};
    std::int32_t civic = -1, tech = -1;
};

struct StandingQueries {
    using Int = std::int32_t;
    RelationQueries& relations;
    std::function<const stats::Stats&(Int)> stats;
    std::function<visibility::Instance&(Int)> visibility;
    std::function<Int(Int)> tourism_q8{};
    std::array<const tourism::Player*, 64> tourism{};
    Signal<const WorkerCityID*, Int> population{};
    Signal<const WorkerCityID*, Int, Int, bool> building_destroyed{};
    Signal<const WorkerCityID*, Int, bool> building_pillaged{};
    // The host resolves the district's city at dispatch.
    Signal<const WorkerCityID*, bool> district_constructed{};
    Signal<const WorkerCityID*> district_destroyed{};
    Signal<const StandingUnit*, const WorkerCityID*> created{};
    Signal<const StandingUnit*> destroyed{};
    Signal<const StandingUnit*, Int, Int, Int> great_person{};
    const great_people::GreatPeople* people = nullptr;
    std::array<const great_people::GreatPeoplePoints*, 64> points{};
    std::span<const WallDefinition> walls{};
};

// Arguments have been resolved to fixed point and definition indices.
struct LeadRule {
    std::optional<std::int32_t> minimum_q8{}, ratio_q8{};
    std::int32_t type = -1; // Yield or military domain.
};

class StandingRequirement : public RelationRequirement {
public:
    StandingRequirement(PlayerQueries queries, StandingQueries& data, LeadRule rule = {})
        : RelationRequirement(std::move(queries), data.relations), data_(data), rule_(rule) {}
protected:
    void SetThresholds(Int minimum, Int ratio_q8);
    bool Ratio(float context, float subject) const;
    State CompareCounts(Int context, Int subject) const;
    State CompareFixed(Int context, Int subject) const;
    StandingQueries& data_;
    LeadRule rule_;
    Int minimum_ = 0;
    float ratio_ = 0;
};

class PlayerExplorationLead final : public StandingRequirement {
public:
    // Linux XP2 RVA 0x251be00
    PlayerExplorationLead(PlayerQueries queries, StandingQueries& data, LeadRule rule = {})
        : StandingRequirement(std::move(queries), data, rule) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerTurnStart(const PlayerView* player);

};

class PlayerIncomeLead final : public StandingRequirement {
public:
    // Linux XP2 RVA 0x252bd30
    PlayerIncomeLead(PlayerQueries queries, StandingQueries& data, LeadRule rule = {})
        : StandingRequirement(std::move(queries), data, rule) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnTurnStarted(const PlayerView* player);

};

class PlayerMilitaryStrengthLead final : public StandingRequirement {
public:
    // Linux XP2 RVA 0x2534770
    PlayerMilitaryStrengthLead(PlayerQueries queries, StandingQueries& data, LeadRule rule = {})
        : StandingRequirement(std::move(queries), data, rule) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnTurnStarted(const PlayerView* player);

};

class PlayerYieldLead final : public StandingRequirement {
public:
    // Linux XP2 RVA 0x2539250
    PlayerYieldLead(PlayerQueries queries, StandingQueries& data, LeadRule rule = {})
        : StandingRequirement(std::move(queries), data, rule) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnTurnStart(const PlayerView* player);

};

class PlayerHappinessLead final : public StandingRequirement {
public:
    // Linux XP2 RVA 0x25c0630
    PlayerHappinessLead(PlayerQueries queries, StandingQueries& data, LeadRule rule = {})
        : StandingRequirement(std::move(queries), data, rule) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnCityChanged(const WorkerCityID* city);

};

class PlayerPillageLead final : public StandingRequirement {
public:
    // Linux XP2 RVA 0x25d0120
    PlayerPillageLead(PlayerQueries queries, StandingQueries& data, LeadRule rule = {})
        : StandingRequirement(std::move(queries), data, rule) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerTurnStart(const PlayerView* player);

};

class PlayerPopulationLead final : public StandingRequirement {
public:
    // Linux XP2 RVA 0x25d0930
    PlayerPopulationLead(PlayerQueries queries, StandingQueries& data, LeadRule rule = {})
        : StandingRequirement(std::move(queries), data, rule) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPopulationChanged();

};

class PlayerTourismLead final : public StandingRequirement {
public:
    // Linux XP2 RVA 0x25d19c0
    PlayerTourismLead(PlayerQueries queries, StandingQueries& data, LeadRule rule = {})
        : StandingRequirement(std::move(queries), data, rule) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerTurnStart(const PlayerView* player);

};

class PlayerDiploVPLead final : public StandingRequirement {
public:
    // Linux XP2 RVA 0x262eca0
    PlayerDiploVPLead(PlayerQueries queries, StandingQueries& data, LeadRule rule = {})
        : StandingRequirement(std::move(queries), data, rule) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerTurnStart(const PlayerView* player);

};

class PlayerFavorLead final : public StandingRequirement {
public:
    // Linux XP2 RVA 0x262f4b0
    PlayerFavorLead(PlayerQueries queries, StandingQueries& data, LeadRule rule = {})
        : StandingRequirement(std::move(queries), data, rule) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerTurnStart(const PlayerView* player);

};

class PlayerBuiltWonder final : public StandingRequirement {
public:
    // Linux XP2 RVA 0x2517500
    PlayerBuiltWonder(PlayerQueries queries, StandingQueries& data, LeadRule rule = {})
        : StandingRequirement(std::move(queries), data, rule) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnBuildingCompleted(const WorkerCityID&);

};

class PlayerGotGreatPerson final : public StandingRequirement {
public:
    // Linux XP2 RVA 0x25bfe00
    PlayerGotGreatPerson(PlayerQueries queries, StandingQueries& data, LeadRule rule = {})
        : StandingRequirement(std::move(queries), data, rule) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnGreatPersonGained(const StandingUnit&);

};

class PlayerCanEverEarnGreatPersonClass final : public StandingRequirement {
public:
    // Linux XP2 RVA 0x25bbba0
    PlayerCanEverEarnGreatPersonClass(PlayerQueries queries, StandingQueries& data, LeadRule rule = {})
        : StandingRequirement(std::move(queries), data, rule) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnGreatPersonCreated(const StandingUnit*);

};

class PlayerHasAtLeastNumMilitaryUnits final : public StandingRequirement {
public:
    // Linux XP2 RVA 0x251f4b0
    PlayerHasAtLeastNumMilitaryUnits(PlayerQueries queries, StandingQueries& data, LeadRule rule = {})
        : StandingRequirement(std::move(queries), data, rule) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnUnitCreatedOrDestroyed(const StandingUnit*);

};

class PlayerWallThreshold final : public StandingRequirement {
public:
    // Linux XP2 RVA 0x25d21c0
    PlayerWallThreshold(PlayerQueries queries, StandingQueries& data, Int threshold_q8 = 0, bool above = true)
        : StandingRequirement(std::move(queries), data, {.ratio_q8 = threshold_q8}), above_(above) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnCityBuilt(const WorkerCityID*);
    void OnCityDestroyed(const WorkerCityID*);
    void OnBuildingConstructed(const WorkerCityID*, Int, Int, bool);
    void OnBuildingDestroyed(const WorkerCityID*, Int, Int, bool);
    void OnBuildingPillageChanged(const WorkerCityID*, Int, bool);
private:
    void Changed(const WorkerCityID*);
    bool above_;

};

} // namespace c6::requirements
