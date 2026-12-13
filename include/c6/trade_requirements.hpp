#pragma once

#include "c6/requirements.hpp"
#include "c6/trade.hpp"

namespace c6::modifiers { class RequirementSystem; }
namespace c6::congress { struct Emergency; }

namespace c6::trade {

// Bind these to the manager's started and ended effects.
struct RouteSignals {
    requirements::Signal<CityID, CityID> started;
    requirements::Signal<Int, CityID> ended; // Destination player and origin city.
};

struct RouteQueries {
    using Object = requirements::Object;
    using Alliance = std::pair<Int, Int>;
    const Manager& game;
    RouteSignals& signals;
    std::function<std::optional<Alliance>(const Object&)> alliance{};
    std::function<const congress::Emergency*(const Object&)> emergency{};
    std::function<const Route*(const Object&)> route{};
    std::function<const CityTrade*(const Object&)> city{};

    bool Register(modifiers::RequirementSystem& system, std::uint32_t type, std::string_view name) const;
};

class AllianceCityHasRouteBetweenAllies final : public requirements::SimpleRequirement {
public:
    explicit AllianceCityHasRouteBetweenAllies(RouteQueries queries) : queries_(std::move(queries)) {}
    ~AllianceCityHasRouteBetweenAllies() override;
    static std::string_view GetTypeName();
    bool OnInitialize(const requirements::Parameters&) override;
    requirements::State Test() override;
    void OnRouteChanged(CityID from, Int to);
    void OnRouteAdded(CityID from, CityID to);
    void OnRouteEnded(Int destination, CityID from);
    void CheckDestination(const Route&, Int ally, requirements::State& state) const;

private:
    RouteQueries queries_;
    requirements::Unsubscribe started_{}, ended_{};

#if 0 // XP2 scaffold
// GameEffects::Requirements::AllianceCityHasRouteBetweenAllies
public:
    // XP2 declaration 0x25a4fe0
    AllianceCityHasRouteBetweenAllies();
    // XP2 declaration 0x23afb30
    // XP2 declaration 0x23afbb0
    virtual ~AllianceCityHasRouteBetweenAllies();  // virtual slot 0
    // XP2 declaration 0x23af9e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class RouteCondition : public requirements::ConstRequirement {
public:
    explicit RouteCondition(RouteQueries queries) : queries_(std::move(queries)) {}
protected:
    RouteQueries queries_;
};

class TradeRouteBetweenAllianceMembers final : public RouteCondition {
public:
    using RouteCondition::RouteCondition;
    static std::string_view GetTypeName();
    bool OnInitialize(const requirements::Parameters&) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::TradeRouteBetweenAllianceMembers
public:
    // XP2 declaration 0x24371d0
    virtual ~TradeRouteBetweenAllianceMembers();  // virtual slot 0
    // XP2 declaration 0x25dc2b0
    TradeRouteBetweenAllianceMembers();
    // XP2 declaration 0x23c9880
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class TradeRouteBetweenEmergencyMemberAndTarget final : public RouteCondition {
public:
    using RouteCondition::RouteCondition;
    static std::string_view GetTypeName();
    bool OnInitialize(const requirements::Parameters&) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget
public:
    // XP2 declaration 0x24371f0
    virtual ~TradeRouteBetweenEmergencyMemberAndTarget();  // virtual slot 0
    // XP2 declaration 0x25dca90
    TradeRouteBetweenEmergencyMemberAndTarget();
    // XP2 declaration 0x23c99b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class TradeRouteBetweenEmergencyMembers final : public RouteCondition {
public:
    using RouteCondition::RouteCondition;
    static std::string_view GetTypeName();
    bool OnInitialize(const requirements::Parameters&) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::TradeRouteBetweenEmergencyMembers
public:
    // XP2 declaration 0x2437210
    virtual ~TradeRouteBetweenEmergencyMembers();  // virtual slot 0
    // XP2 declaration 0x25dd270
    TradeRouteBetweenEmergencyMembers();
    // XP2 declaration 0x23c9ad0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class TradeRouteDestinationIsCityState final : public RouteCondition {
public:
    using RouteCondition::RouteCondition;
    static std::string_view GetTypeName();
    bool OnInitialize(const requirements::Parameters&) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::TradeRouteDestinationIsCityState
public:
    // XP2 declaration 0x2437230
    virtual ~TradeRouteDestinationIsCityState();  // virtual slot 0
    // XP2 declaration 0x25dda50
    TradeRouteDestinationIsCityState();
    // XP2 declaration 0x23c9bf0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::trade
