#pragma once

#include "c6/relation_requirements.hpp"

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

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerExplorationLead
public:
    // XP2 declaration 0x237e900
    // XP2 declaration 0x237e960
    virtual ~PlayerExplorationLead();  // virtual slot 0
    // XP2 declaration 0x237e750
    static const char * GetTypeName();
    // XP2 declaration 0x237e760
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class PlayerIncomeLead final : public StandingRequirement {
public:
    // Linux XP2 RVA 0x252bd30
    PlayerIncomeLead(PlayerQueries queries, StandingQueries& data, LeadRule rule = {})
        : StandingRequirement(std::move(queries), data, rule) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnTurnStarted(const PlayerView* player);

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIncomeLead
public:
    // XP2 declaration 0x2385b20
    // XP2 declaration 0x2385b80
    virtual ~PlayerIncomeLead();  // virtual slot 0
    // XP2 declaration 0x2385970
    static const char * GetTypeName();
    // XP2 declaration 0x2385980
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class PlayerMilitaryStrengthLead final : public StandingRequirement {
public:
    // Linux XP2 RVA 0x2534770
    PlayerMilitaryStrengthLead(PlayerQueries queries, StandingQueries& data, LeadRule rule = {})
        : StandingRequirement(std::move(queries), data, rule) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnTurnStarted(const PlayerView* player);

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerMilitaryStrengthLead
public:
    // XP2 declaration 0x23880e0
    // XP2 declaration 0x2388140
    virtual ~PlayerMilitaryStrengthLead();  // virtual slot 0
    // XP2 declaration 0x2387ed0
    static const char * GetTypeName();
    // XP2 declaration 0x2387ee0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class PlayerYieldLead final : public StandingRequirement {
public:
    // Linux XP2 RVA 0x2539250
    PlayerYieldLead(PlayerQueries queries, StandingQueries& data, LeadRule rule = {})
        : StandingRequirement(std::move(queries), data, rule) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnTurnStart(const PlayerView* player);

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerYieldLead
public:
    // XP2 declaration 0x2389c10
    // XP2 declaration 0x2389c70
    virtual ~PlayerYieldLead();  // virtual slot 0
    // XP2 declaration 0x2389a30
    static const char * GetTypeName();
    // XP2 declaration 0x2389a40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class PlayerHappinessLead final : public StandingRequirement {
public:
    // Linux XP2 RVA 0x25c0630
    PlayerHappinessLead(PlayerQueries queries, StandingQueries& data, LeadRule rule = {})
        : StandingRequirement(std::move(queries), data, rule) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnCityChanged(const WorkerCityID* city);

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHappinessLead
public:
    // XP2 declaration 0x23bb7f0
    // XP2 declaration 0x23bb8e0
    virtual ~PlayerHappinessLead();  // virtual slot 0
    // XP2 declaration 0x23bb420
    static const char * GetTypeName();
    // XP2 declaration 0x23bb430
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class PlayerPillageLead final : public StandingRequirement {
public:
    // Linux XP2 RVA 0x25d0120
    PlayerPillageLead(PlayerQueries queries, StandingQueries& data, LeadRule rule = {})
        : StandingRequirement(std::move(queries), data, rule) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerTurnStart(const PlayerView* player);

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerPillageLead
public:
    // XP2 declaration 0x23c2980
    // XP2 declaration 0x23c29e0
    virtual ~PlayerPillageLead();  // virtual slot 0
    // XP2 declaration 0x23c27d0
    static const char * GetTypeName();
    // XP2 declaration 0x23c27e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class PlayerPopulationLead final : public StandingRequirement {
public:
    // Linux XP2 RVA 0x25d0930
    PlayerPopulationLead(PlayerQueries queries, StandingQueries& data, LeadRule rule = {})
        : StandingRequirement(std::move(queries), data, rule) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPopulationChanged();

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerPopulationLead
public:
    // XP2 declaration 0x23c2d60
    // XP2 declaration 0x23c2de0
    virtual ~PlayerPopulationLead();  // virtual slot 0
    // XP2 declaration 0x23c2b20
    static const char * GetTypeName();
    // XP2 declaration 0x23c2b30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class PlayerTourismLead final : public StandingRequirement {
public:
    // Linux XP2 RVA 0x25d19c0
    PlayerTourismLead(PlayerQueries queries, StandingQueries& data, LeadRule rule = {})
        : StandingRequirement(std::move(queries), data, rule) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerTurnStart(const PlayerView* player);

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerTourismLead
public:
    // XP2 declaration 0x23c3650
    // XP2 declaration 0x23c36b0
    virtual ~PlayerTourismLead();  // virtual slot 0
    // XP2 declaration 0x23c34a0
    static const char * GetTypeName();
    // XP2 declaration 0x23c34b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class PlayerDiploVPLead final : public StandingRequirement {
public:
    // Linux XP2 RVA 0x262eca0
    PlayerDiploVPLead(PlayerQueries queries, StandingQueries& data, LeadRule rule = {})
        : StandingRequirement(std::move(queries), data, rule) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerTurnStart(const PlayerView* player);

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerDiploVPLead
public:
    // XP2 declaration 0x23f2910
    // XP2 declaration 0x23f2970
    virtual ~PlayerDiploVPLead();  // virtual slot 0
    // XP2 declaration 0x23f2760
    static const char * GetTypeName();
    // XP2 declaration 0x23f2770
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class PlayerFavorLead final : public StandingRequirement {
public:
    // Linux XP2 RVA 0x262f4b0
    PlayerFavorLead(PlayerQueries queries, StandingQueries& data, LeadRule rule = {})
        : StandingRequirement(std::move(queries), data, rule) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerTurnStart(const PlayerView* player);

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerFavorLead
public:
    // XP2 declaration 0x23f2ca0
    // XP2 declaration 0x23f2d00
    virtual ~PlayerFavorLead();  // virtual slot 0
    // XP2 declaration 0x23f2af0
    static const char * GetTypeName();
    // XP2 declaration 0x23f2b00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerBuiltWonder
public:
    // XP2 declaration 0x237c1a0
    // XP2 declaration 0x237c200
    virtual ~PlayerBuiltWonder();  // virtual slot 0
    // XP2 declaration 0x237c060
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerGotGreatPerson
public:
    // XP2 declaration 0x23bb240
    // XP2 declaration 0x23bb2a0
    virtual ~PlayerGotGreatPerson();  // virtual slot 0
    // XP2 declaration 0x23bb0b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass
public:
    // XP2 declaration 0x23b8350
    // XP2 declaration 0x23b83b0
    virtual ~PlayerCanEverEarnGreatPersonClass();  // virtual slot 0
    // XP2 declaration 0x23b8230
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits
public:
    // XP2 declaration 0x237fb40
    // XP2 declaration 0x237fbc0
    virtual ~PlayerHasAtLeastNumMilitaryUnits();  // virtual slot 0
    // XP2 declaration 0x237f970
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerWallThreshold
public:
    // XP2 declaration 0x23c4240
    // XP2 declaration 0x23c4330
    virtual ~PlayerWallThreshold();  // virtual slot 0
    // XP2 declaration 0x23c3830
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::requirements
