#pragma once

#include "c6/relation_requirements.hpp"

namespace c6::stats { struct Stats; }
namespace c6::tourism { struct Player; }
namespace c6::visibility { struct Instance; }

namespace c6::requirements {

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
    using StandingRequirement::StandingRequirement;
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerTurnStart(const PlayerView* player);
};

class PlayerIncomeLead final : public StandingRequirement {
public:
    using StandingRequirement::StandingRequirement;
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnTurnStarted(const PlayerView* player);
};

class PlayerMilitaryStrengthLead final : public StandingRequirement {
public:
    using StandingRequirement::StandingRequirement;
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnTurnStarted(const PlayerView* player);
};

class PlayerYieldLead final : public StandingRequirement {
public:
    using StandingRequirement::StandingRequirement;
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnTurnStart(const PlayerView* player);
};

class PlayerHappinessLead final : public StandingRequirement {
public:
    using StandingRequirement::StandingRequirement;
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnCityChanged(const WorkerCityID* city);
};

class PlayerPillageLead final : public StandingRequirement {
public:
    using StandingRequirement::StandingRequirement;
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerTurnStart(const PlayerView* player);
};

class PlayerPopulationLead final : public StandingRequirement {
public:
    using StandingRequirement::StandingRequirement;
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPopulationChanged();
};

class PlayerTourismLead final : public StandingRequirement {
public:
    using StandingRequirement::StandingRequirement;
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerTurnStart(const PlayerView* player);
};

class PlayerDiploVPLead final : public StandingRequirement {
public:
    using StandingRequirement::StandingRequirement;
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerTurnStart(const PlayerView* player);
};

class PlayerFavorLead final : public StandingRequirement {
public:
    using StandingRequirement::StandingRequirement;
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerTurnStart(const PlayerView* player);
};

} // namespace c6::requirements
