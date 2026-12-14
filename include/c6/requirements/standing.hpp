#pragma once

#include "xp2/types.hpp"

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

public:
    // XP2 declaration 0x237e750
    static const char * GetTypeName();
    // XP2 declaration 0x237e760
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x237e900
    // XP2 declaration 0x237e960
    void Destruct();
};

class PlayerIncomeLead final : public StandingRequirement {
public:
    // Linux XP2 RVA 0x252bd30
    PlayerIncomeLead(PlayerQueries queries, StandingQueries& data, LeadRule rule = {})
        : StandingRequirement(std::move(queries), data, rule) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnTurnStarted(const PlayerView* player);

public:
    // XP2 declaration 0x2385970
    static const char * GetTypeName();
    // XP2 declaration 0x2385980
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2385b20
    // XP2 declaration 0x2385b80
    void Destruct();
};

class PlayerMilitaryStrengthLead final : public StandingRequirement {
public:
    // Linux XP2 RVA 0x2534770
    PlayerMilitaryStrengthLead(PlayerQueries queries, StandingQueries& data, LeadRule rule = {})
        : StandingRequirement(std::move(queries), data, rule) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnTurnStarted(const PlayerView* player);

public:
    // XP2 declaration 0x2387ed0
    static const char * GetTypeName();
    // XP2 declaration 0x2387ee0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23880e0
    // XP2 declaration 0x2388140
    void Destruct();
};

class PlayerYieldLead final : public StandingRequirement {
public:
    // Linux XP2 RVA 0x2539250
    PlayerYieldLead(PlayerQueries queries, StandingQueries& data, LeadRule rule = {})
        : StandingRequirement(std::move(queries), data, rule) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnTurnStart(const PlayerView* player);

public:
    // XP2 declaration 0x2389a30
    static const char * GetTypeName();
    // XP2 declaration 0x2389a40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2389c10
    // XP2 declaration 0x2389c70
    void Destruct();
};

class PlayerHappinessLead final : public StandingRequirement {
public:
    // Linux XP2 RVA 0x25c0630
    PlayerHappinessLead(PlayerQueries queries, StandingQueries& data, LeadRule rule = {})
        : StandingRequirement(std::move(queries), data, rule) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnCityChanged(const WorkerCityID* city);

public:
    // XP2 declaration 0x23bb420
    static const char * GetTypeName();
    // XP2 declaration 0x23bb430
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23bb7f0
    // XP2 declaration 0x23bb8e0
    void Destruct();
};

class PlayerPillageLead final : public StandingRequirement {
public:
    // Linux XP2 RVA 0x25d0120
    PlayerPillageLead(PlayerQueries queries, StandingQueries& data, LeadRule rule = {})
        : StandingRequirement(std::move(queries), data, rule) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerTurnStart(const PlayerView* player);

public:
    // XP2 declaration 0x23c27d0
    static const char * GetTypeName();
    // XP2 declaration 0x23c27e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23c2980
    // XP2 declaration 0x23c29e0
    void Destruct();
};

class PlayerPopulationLead final : public StandingRequirement {
public:
    // Linux XP2 RVA 0x25d0930
    PlayerPopulationLead(PlayerQueries queries, StandingQueries& data, LeadRule rule = {})
        : StandingRequirement(std::move(queries), data, rule) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPopulationChanged();

public:
    // XP2 declaration 0x23c2b20
    static const char * GetTypeName();
    // XP2 declaration 0x23c2b30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23c2d60
    // XP2 declaration 0x23c2de0
    void Destruct();
};

class PlayerTourismLead final : public StandingRequirement {
public:
    // Linux XP2 RVA 0x25d19c0
    PlayerTourismLead(PlayerQueries queries, StandingQueries& data, LeadRule rule = {})
        : StandingRequirement(std::move(queries), data, rule) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerTurnStart(const PlayerView* player);

public:
    // XP2 declaration 0x23c34a0
    static const char * GetTypeName();
    // XP2 declaration 0x23c34b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23c3650
    // XP2 declaration 0x23c36b0
    void Destruct();
};

class PlayerDiploVPLead final : public StandingRequirement {
public:
    // Linux XP2 RVA 0x262eca0
    PlayerDiploVPLead(PlayerQueries queries, StandingQueries& data, LeadRule rule = {})
        : StandingRequirement(std::move(queries), data, rule) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerTurnStart(const PlayerView* player);

public:
    // XP2 declaration 0x23f2760
    static const char * GetTypeName();
    // XP2 declaration 0x23f2770
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23f2910
    // XP2 declaration 0x23f2970
    void Destruct();
};

class PlayerFavorLead final : public StandingRequirement {
public:
    // Linux XP2 RVA 0x262f4b0
    PlayerFavorLead(PlayerQueries queries, StandingQueries& data, LeadRule rule = {})
        : StandingRequirement(std::move(queries), data, rule) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerTurnStart(const PlayerView* player);

public:
    // XP2 declaration 0x23f2af0
    static const char * GetTypeName();
    // XP2 declaration 0x23f2b00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23f2ca0
    // XP2 declaration 0x23f2d00
    void Destruct();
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

public:
    // XP2 declaration 0x237c060
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x237c1a0
    // XP2 declaration 0x237c200
    void Destruct();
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

public:
    // XP2 declaration 0x23bb0b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23bb240
    // XP2 declaration 0x23bb2a0
    void Destruct();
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

public:
    // XP2 declaration 0x23b8230
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b8350
    // XP2 declaration 0x23b83b0
    void Destruct();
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

public:
    // XP2 declaration 0x237f970
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x237fb40
    // XP2 declaration 0x237fbc0
    void Destruct();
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

public:
    // XP2 declaration 0x23c3830
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23c4240
    // XP2 declaration 0x23c4330
    void Destruct();
};

} // namespace c6::requirements
