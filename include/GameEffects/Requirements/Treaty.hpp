#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/Relation.hpp"

namespace GameCore::Diplomacy::Deal { class Manager; }
namespace Simulation::Diplomacy { struct ProposalEffects; }
namespace GameEffects { class RequirementSystem; }

namespace Simulation::Requirements {

struct TreatySignals {
    PlayerQueries players;
    RelationQueries& world;
    const GameCore::Diplomacy::Deal::Manager& deals;
    const Diplomacy::ProposalEffects& promises;
    RelationQueries::Pair friendship{}, pact{}, pact_ended{}, delegation{}, delegation_ended{};
    RelationQueries::Pair demand{}, denounced{}, denounce_ended{}, spy_detected{};
    RelationQueries::Pair borders{}, borders_ended{}, embassy{}, embassy_ended{};
    std::function<std::int32_t(const Parameters&)> grace_period_q8{};
    bool Register(GameEffects::RequirementSystem&, std::uint32_t type, std::string_view name);
};

struct TreatyRequirement : RelationRequirement {
    explicit TreatyRequirement(TreatySignals& events)
        : RelationRequirement(events.players, events.world), events_(events) {}
protected:
    TreatySignals& events_;
    bool Ordered(View context, View subject) const;
    bool Matches(const Object&, const PlayerView*) const;
};

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2373f10
// Linux XP2 RVA 0x2373f70
struct Ally final : Simulation::Requirements::TreatyRequirement {
    // Linux XP2 RVA 0x24fc750
    explicit Ally(Simulation::Requirements::TreatySignals& events) : Simulation::Requirements::TreatyRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnPlayerTurnStart(const Simulation::Requirements::PlayerView* player);

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x2378520
// Linux XP2 RVA 0x23785a0
struct DeclaredFriend final : Simulation::Requirements::TreatyRequirement {
    // Linux XP2 RVA 0x25092d0
    explicit DeclaredFriend(Simulation::Requirements::TreatySignals& events) : Simulation::Requirements::TreatyRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnPlayerTurnStart(const Simulation::Requirements::PlayerView* player);
    void OnDeclareFriendship(View first, View second);

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x2378860
// Linux XP2 RVA 0x23788e0
struct DefensivePact final : Simulation::Requirements::TreatyRequirement {
    // Linux XP2 RVA 0x2509b00
    explicit DefensivePact(Simulation::Requirements::TreatySignals& events) : Simulation::Requirements::TreatyRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnDefensivePactEstablished(View first, View second);

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x2378b80
// Linux XP2 RVA 0x2378c00
struct Delegation final : Simulation::Requirements::TreatyRequirement {
    // Linux XP2 RVA 0x250a330
    explicit Delegation(Simulation::Requirements::TreatySignals& events) : Simulation::Requirements::TreatyRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnDelegationEstablished(View first, View second);

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x2378e20
// Linux XP2 RVA 0x2378e80
struct DemandReceived final : Simulation::Requirements::TreatyRequirement {
    // Linux XP2 RVA 0x250ab50
    explicit DemandReceived(Simulation::Requirements::TreatySignals& events) : Simulation::Requirements::TreatyRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnDemandReceived(View first, View second);

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x2379160
// Linux XP2 RVA 0x23791e0
struct Denounced final : Simulation::Requirements::TreatyRequirement {
    // Linux XP2 RVA 0x250b370
    explicit Denounced(Simulation::Requirements::TreatySignals& events) : Simulation::Requirements::TreatyRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnPlayerDenounced(View first, View second);
    void OnPlayerDenounceEnded(View first, View second);

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x2379400
// Linux XP2 RVA 0x2379460
struct DenouncedFriend final : Simulation::Requirements::TreatyRequirement {
    // Linux XP2 RVA 0x250bb90
    explicit DenouncedFriend(Simulation::Requirements::TreatySignals& events) : Simulation::Requirements::TreatyRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnPlayerTurnStart(const Simulation::Requirements::PlayerView* player);

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x2379aa0
// Linux XP2 RVA 0x2379b00
struct EspionageIntrusionDetected final : Simulation::Requirements::TreatyRequirement {
    // Linux XP2 RVA 0x250d3a0
    explicit EspionageIntrusionDetected(Simulation::Requirements::TreatySignals& events) : Simulation::Requirements::TreatyRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnEspionageDetected(View first, View second);

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x237ab90
// Linux XP2 RVA 0x237abf0
struct HadFriendlyMeeting final : Simulation::Requirements::TreatyRequirement {
    // Linux XP2 RVA 0x25115d0
    explicit HadFriendlyMeeting(Simulation::Requirements::TreatySignals& events) : Simulation::Requirements::TreatyRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnPlayersMet(View first, View second);

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x237b100
// Linux XP2 RVA 0x237b1b0
struct OpenBorders final : Simulation::Requirements::TreatyRequirement {
    // Linux XP2 RVA 0x25125d0
    explicit OpenBorders(Simulation::Requirements::TreatySignals& events) : Simulation::Requirements::TreatyRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    Int GetTurnsSinceOpenBordersEnded(Int context, Int subject) const;
    void OnOpenBordersEstablished(View first, View second);
    void OnPlayerTurnStarted(const Simulation::Requirements::PlayerView* player);
private:
    Int grace_ = 0;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23915e0
// Linux XP2 RVA 0x2391660
struct ResidentEmbassy final : Simulation::Requirements::TreatyRequirement {
    // Linux XP2 RVA 0x254f6d0
    explicit ResidentEmbassy(Simulation::Requirements::TreatySignals& events) : Simulation::Requirements::TreatyRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnResidentEmbassyEstablished(View first, View second);

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace GameEffects::Requirements
