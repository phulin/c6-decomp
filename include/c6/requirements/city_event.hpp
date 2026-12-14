#pragma once

#include "xp2/types.hpp"

#include "c6/requirements/relation.hpp"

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

public:
    // XP2 declaration 0x23778e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434fe0
    void Destruct();
    // XP2 declaration 0x2505180
    static void Construct();
};

struct CityTransferTypeMatches final : CityHistoryRequirement {
    using CityHistoryRequirement::CityHistoryRequirement;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

public:
    // XP2 declaration 0x23779c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435000
    void Destruct();
    // XP2 declaration 0x2505970
    static void Construct();
};

struct FriendlyCityOccupied final : CityEventRequirement {
    // Linux XP2 RVA 0x250e3c0
    explicit FriendlyCityOccupied(CityEventSignals& events) : CityEventRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerTurnStart(const PlayerView*);

public:
    // XP2 declaration 0x2379dd0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2379e90
    // XP2 declaration 0x2379ef0
    void Destruct();
};

struct CityConverted final : CityEventRequirement {
    // Linux XP2 RVA 0x25a6240
    explicit CityConverted(CityEventSignals& events) : CityEventRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnCityConverted(View, View, const WorkerCityID&);

public:
    // XP2 declaration 0x23b0020
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b00e0
    // XP2 declaration 0x23b0140
    void Destruct();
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

public:
    // XP2 declaration 0x23b3510
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b3620
    // XP2 declaration 0x23b3680
    void Destruct();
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

public:
    // XP2 declaration 0x23b3850
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b3b60
    // XP2 declaration 0x23b3c50
    void Destruct();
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

public:
    // XP2 declaration 0x23b3f80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b41a0
    // XP2 declaration 0x23b4220
    void Destruct();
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

public:
    // XP2 declaration 0x23b42d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b43e0
    // XP2 declaration 0x23b4440
    void Destruct();
};

} // namespace c6::requirements
