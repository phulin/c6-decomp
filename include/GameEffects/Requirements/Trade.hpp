#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/SimpleRequirement.hpp"
#include "GameCore/Player/Trade.hpp"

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
    // Linux XP2 RVA 0x25a4fe0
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

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

class RouteCondition : public requirements::ConstRequirement {
public:
    explicit RouteCondition(RouteQueries queries) : queries_(std::move(queries)) {}
protected:
    RouteQueries queries_;
};

// Linux XP2 RVA 0x24371d0
class TradeRouteBetweenAllianceMembers final : public RouteCondition {
public:
    using RouteCondition::RouteCondition;
    static std::string_view GetTypeName();
    bool OnInitialize(const requirements::Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25dc2b0
    static void Construct();
};

// Linux XP2 RVA 0x24371f0
class TradeRouteBetweenEmergencyMemberAndTarget final : public RouteCondition {
public:
    using RouteCondition::RouteCondition;
    static std::string_view GetTypeName();
    bool OnInitialize(const requirements::Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25dca90
    static void Construct();
};

// Linux XP2 RVA 0x2437210
class TradeRouteBetweenEmergencyMembers final : public RouteCondition {
public:
    using RouteCondition::RouteCondition;
    static std::string_view GetTypeName();
    bool OnInitialize(const requirements::Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25dd270
    static void Construct();
};

// Linux XP2 RVA 0x2437230
class TradeRouteDestinationIsCityState final : public RouteCondition {
public:
    using RouteCondition::RouteCondition;
    static std::string_view GetTypeName();
    bool OnInitialize(const requirements::Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25dda50
    static void Construct();
};

} // namespace c6::trade
