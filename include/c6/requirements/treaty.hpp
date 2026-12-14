#pragma once

#include "c6/requirements/relation.hpp"

namespace c6::deals { class Manager; }
namespace c6::diplomacy { struct ProposalEffects; }
namespace c6::modifiers { class RequirementSystem; }

namespace c6::requirements {

struct TreatySignals {
    PlayerQueries players;
    RelationQueries& world;
    const deals::Manager& deals;
    const diplomacy::ProposalEffects& promises;
    RelationQueries::Pair friendship{}, pact{}, pact_ended{}, delegation{}, delegation_ended{};
    RelationQueries::Pair demand{}, denounced{}, denounce_ended{}, spy_detected{};
    RelationQueries::Pair borders{}, borders_ended{}, embassy{}, embassy_ended{};
    std::function<std::int32_t(const Parameters&)> grace_period_q8{};
    bool Register(modifiers::RequirementSystem&, std::uint32_t type, std::string_view name);
};

struct TreatyRequirement : RelationRequirement {
    explicit TreatyRequirement(TreatySignals& events)
        : RelationRequirement(events.players, events.world), events_(events) {}
protected:
    TreatySignals& events_;
    bool Ordered(View context, View subject) const;
    bool Matches(const Object&, const PlayerView*) const;
};

struct Ally final : TreatyRequirement {
    // Linux XP2 RVA 0x24fc750
    explicit Ally(TreatySignals& events) : TreatyRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerTurnStart(const PlayerView* player);

};

struct DeclaredFriend final : TreatyRequirement {
    // Linux XP2 RVA 0x25092d0
    explicit DeclaredFriend(TreatySignals& events) : TreatyRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerTurnStart(const PlayerView* player);
    void OnDeclareFriendship(View first, View second);

};

struct DefensivePact final : TreatyRequirement {
    // Linux XP2 RVA 0x2509b00
    explicit DefensivePact(TreatySignals& events) : TreatyRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnDefensivePactEstablished(View first, View second);

};

struct Delegation final : TreatyRequirement {
    // Linux XP2 RVA 0x250a330
    explicit Delegation(TreatySignals& events) : TreatyRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnDelegationEstablished(View first, View second);

};

struct DemandReceived final : TreatyRequirement {
    // Linux XP2 RVA 0x250ab50
    explicit DemandReceived(TreatySignals& events) : TreatyRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnDemandReceived(View first, View second);

};

struct Denounced final : TreatyRequirement {
    // Linux XP2 RVA 0x250b370
    explicit Denounced(TreatySignals& events) : TreatyRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerDenounced(View first, View second);
    void OnPlayerDenounceEnded(View first, View second);

};

struct DenouncedFriend final : TreatyRequirement {
    // Linux XP2 RVA 0x250bb90
    explicit DenouncedFriend(TreatySignals& events) : TreatyRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerTurnStart(const PlayerView* player);

};

struct EspionageIntrusionDetected final : TreatyRequirement {
    // Linux XP2 RVA 0x250d3a0
    explicit EspionageIntrusionDetected(TreatySignals& events) : TreatyRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnEspionageDetected(View first, View second);

};

struct HadFriendlyMeeting final : TreatyRequirement {
    // Linux XP2 RVA 0x25115d0
    explicit HadFriendlyMeeting(TreatySignals& events) : TreatyRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayersMet(View first, View second);

};

struct OpenBorders final : TreatyRequirement {
    // Linux XP2 RVA 0x25125d0
    explicit OpenBorders(TreatySignals& events) : TreatyRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    Int GetTurnsSinceOpenBordersEnded(Int context, Int subject) const;
    void OnOpenBordersEstablished(View first, View second);
    void OnPlayerTurnStarted(const PlayerView* player);
private:
    Int grace_ = 0;

};

struct ResidentEmbassy final : TreatyRequirement {
    // Linux XP2 RVA 0x254f6d0
    explicit ResidentEmbassy(TreatySignals& events) : TreatyRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnResidentEmbassyEstablished(View first, View second);

};

} // namespace c6::requirements
