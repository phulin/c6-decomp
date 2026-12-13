#pragma once

#include "c6/relation_requirements.hpp"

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

#if 0 // XP2 scaffold
// GameEffects::Requirements::Ally
public:
    // XP2 declaration 0x2373f10
    // XP2 declaration 0x2373f70
    virtual ~Ally();  // virtual slot 0
    // XP2 declaration 0x2373fa0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct DeclaredFriend final : TreatyRequirement {
    // Linux XP2 RVA 0x25092d0
    explicit DeclaredFriend(TreatySignals& events) : TreatyRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerTurnStart(const PlayerView* player);
    void OnDeclareFriendship(View first, View second);

#if 0 // XP2 scaffold
// GameEffects::Requirements::DeclaredFriend
public:
    // XP2 declaration 0x2378520
    // XP2 declaration 0x23785a0
    virtual ~DeclaredFriend();  // virtual slot 0
    // XP2 declaration 0x23783d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct DefensivePact final : TreatyRequirement {
    // Linux XP2 RVA 0x2509b00
    explicit DefensivePact(TreatySignals& events) : TreatyRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnDefensivePactEstablished(View first, View second);

#if 0 // XP2 scaffold
// GameEffects::Requirements::DefensivePact
public:
    // XP2 declaration 0x2378860
    // XP2 declaration 0x23788e0
    virtual ~DefensivePact();  // virtual slot 0
    // XP2 declaration 0x2378740
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct Delegation final : TreatyRequirement {
    // Linux XP2 RVA 0x250a330
    explicit Delegation(TreatySignals& events) : TreatyRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnDelegationEstablished(View first, View second);

#if 0 // XP2 scaffold
// GameEffects::Requirements::Delegation
public:
    // XP2 declaration 0x2378b80
    // XP2 declaration 0x2378c00
    virtual ~Delegation();  // virtual slot 0
    // XP2 declaration 0x2378a40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct DemandReceived final : TreatyRequirement {
    // Linux XP2 RVA 0x250ab50
    explicit DemandReceived(TreatySignals& events) : TreatyRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnDemandReceived(View first, View second);

#if 0 // XP2 scaffold
// GameEffects::Requirements::DemandReceived
public:
    // XP2 declaration 0x2378e20
    // XP2 declaration 0x2378e80
    virtual ~DemandReceived();  // virtual slot 0
    // XP2 declaration 0x2378d60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct Denounced final : TreatyRequirement {
    // Linux XP2 RVA 0x250b370
    explicit Denounced(TreatySignals& events) : TreatyRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerDenounced(View first, View second);
    void OnPlayerDenounceEnded(View first, View second);

#if 0 // XP2 scaffold
// GameEffects::Requirements::Denounced
public:
    // XP2 declaration 0x2379160
    // XP2 declaration 0x23791e0
    virtual ~Denounced();  // virtual slot 0
    // XP2 declaration 0x2379020
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct DenouncedFriend final : TreatyRequirement {
    // Linux XP2 RVA 0x250bb90
    explicit DenouncedFriend(TreatySignals& events) : TreatyRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerTurnStart(const PlayerView* player);

#if 0 // XP2 scaffold
// GameEffects::Requirements::DenouncedFriend
public:
    // XP2 declaration 0x2379400
    // XP2 declaration 0x2379460
    virtual ~DenouncedFriend();  // virtual slot 0
    // XP2 declaration 0x2379340
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct EspionageIntrusionDetected final : TreatyRequirement {
    // Linux XP2 RVA 0x250d3a0
    explicit EspionageIntrusionDetected(TreatySignals& events) : TreatyRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnEspionageDetected(View first, View second);

#if 0 // XP2 scaffold
// GameEffects::Requirements::EspionageIntrusionDetected
public:
    // XP2 declaration 0x2379aa0
    // XP2 declaration 0x2379b00
    virtual ~EspionageIntrusionDetected();  // virtual slot 0
    // XP2 declaration 0x23799e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct HadFriendlyMeeting final : TreatyRequirement {
    // Linux XP2 RVA 0x25115d0
    explicit HadFriendlyMeeting(TreatySignals& events) : TreatyRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayersMet(View first, View second);

#if 0 // XP2 scaffold
// GameEffects::Requirements::HadFriendlyMeeting
public:
    // XP2 declaration 0x237ab90
    // XP2 declaration 0x237abf0
    virtual ~HadFriendlyMeeting();  // virtual slot 0
    // XP2 declaration 0x237aad0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Requirements::OpenBorders
public:
    // XP2 declaration 0x237b100
    // XP2 declaration 0x237b1b0
    virtual ~OpenBorders();  // virtual slot 0
    // XP2 declaration 0x237ae70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct ResidentEmbassy final : TreatyRequirement {
    // Linux XP2 RVA 0x254f6d0
    explicit ResidentEmbassy(TreatySignals& events) : TreatyRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnResidentEmbassyEstablished(View first, View second);

#if 0 // XP2 scaffold
// GameEffects::Requirements::ResidentEmbassy
public:
    // XP2 declaration 0x23915e0
    // XP2 declaration 0x2391660
    virtual ~ResidentEmbassy();  // virtual slot 0
    // XP2 declaration 0x23914c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::requirements
