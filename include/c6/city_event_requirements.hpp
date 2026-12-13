#pragma once

#include "c6/relation_requirements.hpp"

namespace c6::found_city { struct Record; }
namespace c6::city_transfer { enum class Step; }
namespace c6::diplomacy { struct ProposalEffects; }
namespace c6::modifiers { class RequirementSystem; }

namespace c6::requirements {

struct CityEventSignals {
    using Int = std::int32_t;
    PlayerQueries players;
    RelationQueries& world;
    const diplomacy::ProposalEffects& promises;
    const congress::EmergencyStore& emergencies;
    // A present interface may have lost its city. Only an absent interface allows fallback.
    std::function<std::optional<const found_city::Record*>(const Object&)> city;
    std::function<std::optional<std::pair<Int, Int>>(const Object&)> alliance{};
    std::function<std::string(const Parameters&)> transfer_type{};
    std::function<bool(const Parameters&)> only_owners_city{};

    Signal<Int, const WorkerCityID*> liberated{}, razed{}, loyalty{};
    Signal<const PlayerView&, const PlayerView&, const WorkerCityID&> converted{};
    void Forward(city_transfer::Step, const found_city::Record&, Int player);
    void SetHasCityConvertedBy(Int owner, Int responsible, bool value, const WorkerCityID&);
    bool Register(modifiers::RequirementSystem&, std::uint32_t, std::string_view);
};

struct CityHistoryRequirement : ConstRequirement {
    explicit CityHistoryRequirement(CityEventSignals& events) : events_(events) {}
protected:
    CityEventSignals& events_;
    const found_city::Record* City() const;
};

struct CityEventRequirement : RelationRequirement {
    explicit CityEventRequirement(CityEventSignals& events)
        : RelationRequirement(events.players, events.world), events_(events) {}
protected:
    CityEventSignals& events_;
};

struct CityOriginalOwner final : CityHistoryRequirement {
    using CityHistoryRequirement::CityHistoryRequirement;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityOriginalOwner
public:
    // XP2 declaration 0x2434fe0
    virtual ~CityOriginalOwner();  // virtual slot 0
    // XP2 declaration 0x2505180
    CityOriginalOwner();
    // XP2 declaration 0x23778e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct CityTransferTypeMatches final : CityHistoryRequirement {
    using CityHistoryRequirement::CityHistoryRequirement;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityTransferTypeMatches
public:
    // XP2 declaration 0x2435000
    virtual ~CityTransferTypeMatches();  // virtual slot 0
    // XP2 declaration 0x2505970
    CityTransferTypeMatches();
    // XP2 declaration 0x23779c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct FriendlyCityOccupied final : CityEventRequirement {
    // Linux XP2 RVA 0x250e3c0
    explicit FriendlyCityOccupied(CityEventSignals& events) : CityEventRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerTurnStart(const PlayerView*);

#if 0 // XP2 scaffold
// GameEffects::Requirements::FriendlyCityOccupied
public:
    // XP2 declaration 0x2379e90
    // XP2 declaration 0x2379ef0
    virtual ~FriendlyCityOccupied();  // virtual slot 0
    // XP2 declaration 0x2379dd0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct CityConverted final : CityEventRequirement {
    // Linux XP2 RVA 0x25a6240
    explicit CityConverted(CityEventSignals& events) : CityEventRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnCityConverted(View, View, const WorkerCityID&);

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityConverted
public:
    // XP2 declaration 0x23b00e0
    // XP2 declaration 0x23b0140
    virtual ~CityConverted();  // virtual slot 0
    // XP2 declaration 0x23b0020
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct CityLiberated final : CityEventRequirement {
    // Linux XP2 RVA 0x25acb20
    explicit CityLiberated(CityEventSignals& events) : CityEventRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnCityLiberated(Int, const WorkerCityID*);
private:
    bool only_owner_ = true;

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityLiberated
public:
    // XP2 declaration 0x23b3620
    // XP2 declaration 0x23b3680
    virtual ~CityLiberated();  // virtual slot 0
    // XP2 declaration 0x23b3510
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct CityOccupied final : CityEventRequirement {
    // Linux XP2 RVA 0x25ad350
    explicit CityOccupied(CityEventSignals& events) : CityEventRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnCityOccupied(Int, const WorkerCityID*);
    void OnCityLoyaltyChanged(Int, const WorkerCityID*);
    void OnCityBuilt(const WorkerCityID*);
    void OnCityDestroyed(const WorkerCityID*);
private:
    bool only_owner_ = true;

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityOccupied
public:
    // XP2 declaration 0x23b3b60
    // XP2 declaration 0x23b3c50
    virtual ~CityOccupied();  // virtual slot 0
    // XP2 declaration 0x23b3850
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct CityOwnerAllyIsAtWar final : CityEventRequirement {
    // Linux XP2 RVA 0x25adbd0
    explicit CityOwnerAllyIsAtWar(CityEventSignals& events) : CityEventRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnWar(View, View);
private:
    Int ally_ = -1;

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityOwnerAllyIsAtWar
public:
    // XP2 declaration 0x23b41a0
    // XP2 declaration 0x23b4220
    virtual ~CityOwnerAllyIsAtWar();  // virtual slot 0
    // XP2 declaration 0x23b3f80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct CityRazed final : CityEventRequirement {
    // Linux XP2 RVA 0x25ae3f0
    explicit CityRazed(CityEventSignals& events) : CityEventRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnCityRazed(Int, const WorkerCityID*);
private:
    bool only_owner_ = true;

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityRazed
public:
    // XP2 declaration 0x23b43e0
    // XP2 declaration 0x23b4440
    virtual ~CityRazed();  // virtual slot 0
    // XP2 declaration 0x23b42d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::requirements
