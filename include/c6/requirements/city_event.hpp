#pragma once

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

};

struct CityTransferTypeMatches final : CityHistoryRequirement {
    using CityHistoryRequirement::CityHistoryRequirement;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

};

struct FriendlyCityOccupied final : CityEventRequirement {
    // Linux XP2 RVA 0x250e3c0
    explicit FriendlyCityOccupied(CityEventSignals& events) : CityEventRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerTurnStart(const PlayerView*);

};

struct CityConverted final : CityEventRequirement {
    // Linux XP2 RVA 0x25a6240
    explicit CityConverted(CityEventSignals& events) : CityEventRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnCityConverted(View, View, const WorkerCityID&);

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

};

} // namespace c6::requirements
