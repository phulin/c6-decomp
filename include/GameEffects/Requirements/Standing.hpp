#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/Relation.hpp"

namespace GameCore::Player { struct Stats; }
namespace GameCore::Game { struct GreatPeople; }
namespace GameCore::Player { class GreatPeoplePoints; }
namespace Simulation::Tourism { struct Player; }
namespace GameCore::Map::Player::Visibility { struct Instance; }

namespace Simulation::Requirements {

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
    std::function<const GameCore::Player::Stats&(Int)> stats;
    std::function<GameCore::Map::Player::Visibility::Instance&(Int)> visibility;
    std::function<Int(Int)> tourism_q8{};
    std::array<const Tourism::Player*, 64> tourism{};
    Signal<const WorkerCityID*, Int> population{};
    Signal<const WorkerCityID*, Int, Int, bool> building_destroyed{};
    Signal<const WorkerCityID*, Int, bool> building_pillaged{};
    // The host resolves the district's city at dispatch.
    Signal<const WorkerCityID*, bool> district_constructed{};
    Signal<const WorkerCityID*> district_destroyed{};
    Signal<const StandingUnit*, const WorkerCityID*> created{};
    Signal<const StandingUnit*> destroyed{};
    Signal<const StandingUnit*, Int, Int, Int> great_person{};
    const GameCore::Game::GreatPeople* people = nullptr;
    std::array<const GameCore::Player::GreatPeoplePoints*, 64> points{};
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
    GameEffects::RequirementState CompareCounts(Int context, Int subject) const;
    GameEffects::RequirementState CompareFixed(Int context, Int subject) const;
    StandingQueries& data_;
    LeadRule rule_;
    Int minimum_ = 0;
    float ratio_ = 0;
};

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237e900
// Linux XP2 RVA 0x237e960
class PlayerExplorationLead final : public Simulation::Requirements::StandingRequirement {
public:
    // Linux XP2 RVA 0x251be00
    PlayerExplorationLead(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::StandingQueries& data, Simulation::Requirements::LeadRule rule = {})
        : Simulation::Requirements::StandingRequirement(std::move(queries), data, rule) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnPlayerTurnStart(const Simulation::Requirements::PlayerView* player);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x2385b20
// Linux XP2 RVA 0x2385b80
class PlayerIncomeLead final : public Simulation::Requirements::StandingRequirement {
public:
    // Linux XP2 RVA 0x252bd30
    PlayerIncomeLead(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::StandingQueries& data, Simulation::Requirements::LeadRule rule = {})
        : Simulation::Requirements::StandingRequirement(std::move(queries), data, rule) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnTurnStarted(const Simulation::Requirements::PlayerView* player);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23880e0
// Linux XP2 RVA 0x2388140
class PlayerMilitaryStrengthLead final : public Simulation::Requirements::StandingRequirement {
public:
    // Linux XP2 RVA 0x2534770
    PlayerMilitaryStrengthLead(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::StandingQueries& data, Simulation::Requirements::LeadRule rule = {})
        : Simulation::Requirements::StandingRequirement(std::move(queries), data, rule) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnTurnStarted(const Simulation::Requirements::PlayerView* player);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x2389c10
// Linux XP2 RVA 0x2389c70
class PlayerYieldLead final : public Simulation::Requirements::StandingRequirement {
public:
    // Linux XP2 RVA 0x2539250
    PlayerYieldLead(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::StandingQueries& data, Simulation::Requirements::LeadRule rule = {})
        : Simulation::Requirements::StandingRequirement(std::move(queries), data, rule) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnTurnStart(const Simulation::Requirements::PlayerView* player);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23bb7f0
// Linux XP2 RVA 0x23bb8e0
class PlayerHappinessLead final : public Simulation::Requirements::StandingRequirement {
public:
    // Linux XP2 RVA 0x25c0630
    PlayerHappinessLead(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::StandingQueries& data, Simulation::Requirements::LeadRule rule = {})
        : Simulation::Requirements::StandingRequirement(std::move(queries), data, rule) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnCityChanged(const Simulation::WorkerCityID* city);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23c2980
// Linux XP2 RVA 0x23c29e0
class PlayerPillageLead final : public Simulation::Requirements::StandingRequirement {
public:
    // Linux XP2 RVA 0x25d0120
    PlayerPillageLead(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::StandingQueries& data, Simulation::Requirements::LeadRule rule = {})
        : Simulation::Requirements::StandingRequirement(std::move(queries), data, rule) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnPlayerTurnStart(const Simulation::Requirements::PlayerView* player);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23c2d60
// Linux XP2 RVA 0x23c2de0
class PlayerPopulationLead final : public Simulation::Requirements::StandingRequirement {
public:
    // Linux XP2 RVA 0x25d0930
    PlayerPopulationLead(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::StandingQueries& data, Simulation::Requirements::LeadRule rule = {})
        : Simulation::Requirements::StandingRequirement(std::move(queries), data, rule) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnPopulationChanged();

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23c3650
// Linux XP2 RVA 0x23c36b0
class PlayerTourismLead final : public Simulation::Requirements::StandingRequirement {
public:
    // Linux XP2 RVA 0x25d19c0
    PlayerTourismLead(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::StandingQueries& data, Simulation::Requirements::LeadRule rule = {})
        : Simulation::Requirements::StandingRequirement(std::move(queries), data, rule) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnPlayerTurnStart(const Simulation::Requirements::PlayerView* player);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23f2910
// Linux XP2 RVA 0x23f2970
class PlayerDiploVPLead final : public Simulation::Requirements::StandingRequirement {
public:
    // Linux XP2 RVA 0x262eca0
    PlayerDiploVPLead(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::StandingQueries& data, Simulation::Requirements::LeadRule rule = {})
        : Simulation::Requirements::StandingRequirement(std::move(queries), data, rule) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnPlayerTurnStart(const Simulation::Requirements::PlayerView* player);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23f2ca0
// Linux XP2 RVA 0x23f2d00
class PlayerFavorLead final : public Simulation::Requirements::StandingRequirement {
public:
    // Linux XP2 RVA 0x262f4b0
    PlayerFavorLead(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::StandingQueries& data, Simulation::Requirements::LeadRule rule = {})
        : Simulation::Requirements::StandingRequirement(std::move(queries), data, rule) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnPlayerTurnStart(const Simulation::Requirements::PlayerView* player);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x237c1a0
// Linux XP2 RVA 0x237c200
class PlayerBuiltWonder final : public Simulation::Requirements::StandingRequirement {
public:
    // Linux XP2 RVA 0x2517500
    PlayerBuiltWonder(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::StandingQueries& data, Simulation::Requirements::LeadRule rule = {})
        : Simulation::Requirements::StandingRequirement(std::move(queries), data, rule) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnBuildingCompleted(const Simulation::WorkerCityID&);

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23bb240
// Linux XP2 RVA 0x23bb2a0
class PlayerGotGreatPerson final : public Simulation::Requirements::StandingRequirement {
public:
    // Linux XP2 RVA 0x25bfe00
    PlayerGotGreatPerson(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::StandingQueries& data, Simulation::Requirements::LeadRule rule = {})
        : Simulation::Requirements::StandingRequirement(std::move(queries), data, rule) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnGreatPersonGained(const Simulation::Requirements::StandingUnit&);

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23b8350
// Linux XP2 RVA 0x23b83b0
class PlayerCanEverEarnGreatPersonClass final : public Simulation::Requirements::StandingRequirement {
public:
    // Linux XP2 RVA 0x25bbba0
    PlayerCanEverEarnGreatPersonClass(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::StandingQueries& data, Simulation::Requirements::LeadRule rule = {})
        : Simulation::Requirements::StandingRequirement(std::move(queries), data, rule) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnGreatPersonCreated(const Simulation::Requirements::StandingUnit*);

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x237fb40
// Linux XP2 RVA 0x237fbc0
class PlayerHasAtLeastNumMilitaryUnits final : public Simulation::Requirements::StandingRequirement {
public:
    // Linux XP2 RVA 0x251f4b0
    PlayerHasAtLeastNumMilitaryUnits(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::StandingQueries& data, Simulation::Requirements::LeadRule rule = {})
        : Simulation::Requirements::StandingRequirement(std::move(queries), data, rule) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnUnitCreatedOrDestroyed(const Simulation::Requirements::StandingUnit*);

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23c4240
// Linux XP2 RVA 0x23c4330
class PlayerWallThreshold final : public Simulation::Requirements::StandingRequirement {
public:
    // Linux XP2 RVA 0x25d21c0
    PlayerWallThreshold(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::StandingQueries& data, Int threshold_q8 = 0, bool above = true)
        : Simulation::Requirements::StandingRequirement(std::move(queries), data, {.ratio_q8 = threshold_q8}), above_(above) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnCityBuilt(const Simulation::WorkerCityID*);
    void OnCityDestroyed(const Simulation::WorkerCityID*);
    void OnBuildingConstructed(const Simulation::WorkerCityID*, Int, Int, bool);
    void OnBuildingDestroyed(const Simulation::WorkerCityID*, Int, Int, bool);
    void OnBuildingPillageChanged(const Simulation::WorkerCityID*, Int, bool);
private:
    void Changed(const Simulation::WorkerCityID*);
    bool above_;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace GameEffects::Requirements
