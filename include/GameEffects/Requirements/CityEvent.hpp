#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/Relation.hpp"

namespace GameCore::City { struct Instance; }
namespace Simulation::CityTransfer { enum class Step; }
namespace Simulation::Diplomacy { struct ProposalEffects; }
namespace GameEffects { class RequirementSystem; }

namespace Simulation::Requirements {

struct CityEventSignals {
    using Int = std::int32_t;
    PlayerQueries players;
    RelationQueries& world;
    const Diplomacy::ProposalEffects& promises;
    const Congress::EmergencyStore& emergencies;
    // A present interface may have lost its city. Only an absent interface allows fallback.
    std::function<std::optional<const GameCore::City::Instance*>(const Object&)> city;
    std::function<std::optional<std::pair<Int, Int>>(const Object&)> alliance{};
    std::function<std::string(const Parameters&)> transfer_type{};
    std::function<bool(const Parameters&)> only_owners_city{};

    Signal<Int, const WorkerCityID*> liberated{}, razed{}, loyalty{};
    Signal<const PlayerView&, const PlayerView&, const WorkerCityID&> converted{};
    void Forward(CityTransfer::Step, const GameCore::City::Instance&, Int player);
    void SetHasCityConvertedBy(Int owner, Int responsible, bool value, const WorkerCityID&);
    bool Register(GameEffects::RequirementSystem&, std::uint32_t, std::string_view);
};

struct CityHistoryRequirement : GameEffects::Requirements::ConstRequirement {
    explicit CityHistoryRequirement(CityEventSignals& events) : events_(events) {}
protected:
    CityEventSignals& events_;
    const GameCore::City::Instance* City() const;
};

struct CityEventRequirement : RelationRequirement {
    explicit CityEventRequirement(CityEventSignals& events)
        : RelationRequirement(events.players, events.world), events_(events) {}
protected:
    CityEventSignals& events_;
};

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2434fe0
struct CityOriginalOwner final : Simulation::Requirements::CityHistoryRequirement {
    using Simulation::Requirements::CityHistoryRequirement::CityHistoryRequirement;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2505180
    static void Construct();
};

// Linux XP2 RVA 0x2435000
struct CityTransferTypeMatches final : Simulation::Requirements::CityHistoryRequirement {
    using Simulation::Requirements::CityHistoryRequirement::CityHistoryRequirement;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2505970
    static void Construct();
};

// Linux XP2 RVA 0x2379e90
// Linux XP2 RVA 0x2379ef0
struct FriendlyCityOccupied final : Simulation::Requirements::CityEventRequirement {
    // Linux XP2 RVA 0x250e3c0
    explicit FriendlyCityOccupied(Simulation::Requirements::CityEventSignals& events) : Simulation::Requirements::CityEventRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnPlayerTurnStart(const Simulation::Requirements::PlayerView*);

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23b00e0
// Linux XP2 RVA 0x23b0140
struct CityConverted final : Simulation::Requirements::CityEventRequirement {
    // Linux XP2 RVA 0x25a6240
    explicit CityConverted(Simulation::Requirements::CityEventSignals& events) : Simulation::Requirements::CityEventRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnCityConverted(View, View, const Simulation::WorkerCityID&);

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23b3620
// Linux XP2 RVA 0x23b3680
struct CityLiberated final : Simulation::Requirements::CityEventRequirement {
    // Linux XP2 RVA 0x25acb20
    explicit CityLiberated(Simulation::Requirements::CityEventSignals& events) : Simulation::Requirements::CityEventRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnCityLiberated(Int, const Simulation::WorkerCityID*);
private:
    bool only_owner_ = true;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23b3b60
// Linux XP2 RVA 0x23b3c50
struct CityOccupied final : Simulation::Requirements::CityEventRequirement {
    // Linux XP2 RVA 0x25ad350
    explicit CityOccupied(Simulation::Requirements::CityEventSignals& events) : Simulation::Requirements::CityEventRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnCityOccupied(Int, const Simulation::WorkerCityID*);
    void OnCityLoyaltyChanged(Int, const Simulation::WorkerCityID*);
    void OnCityBuilt(const Simulation::WorkerCityID*);
    void OnCityDestroyed(const Simulation::WorkerCityID*);
private:
    bool only_owner_ = true;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23b41a0
// Linux XP2 RVA 0x23b4220
struct CityOwnerAllyIsAtWar final : Simulation::Requirements::CityEventRequirement {
    // Linux XP2 RVA 0x25adbd0
    explicit CityOwnerAllyIsAtWar(Simulation::Requirements::CityEventSignals& events) : Simulation::Requirements::CityEventRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnWar(View, View);
private:
    Int ally_ = -1;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23b43e0
// Linux XP2 RVA 0x23b4440
struct CityRazed final : Simulation::Requirements::CityEventRequirement {
    // Linux XP2 RVA 0x25ae3f0
    explicit CityRazed(Simulation::Requirements::CityEventSignals& events) : Simulation::Requirements::CityEventRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnCityRazed(Int, const Simulation::WorkerCityID*);
private:
    bool only_owner_ = true;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace GameEffects::Requirements
