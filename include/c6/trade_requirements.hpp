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
};

// Local bridge from the engine's ConstRequirement to the shared leaf registry.
// Test only reads the result captured at initialization.
class RouteCondition : public requirements::SimpleRequirement {
public:
    explicit RouteCondition(RouteQueries queries) : queries_(std::move(queries)) {}
    requirements::State Test() override { return state_; }
protected:
    RouteQueries queries_;
    requirements::State state_ = requirements::NeverMet;
};

class TradeRouteBetweenAllianceMembers final : public RouteCondition {
public:
    using RouteCondition::RouteCondition;
    static std::string_view GetTypeName();
    bool OnInitialize(const requirements::Parameters&) override;
};

class TradeRouteBetweenEmergencyMemberAndTarget final : public RouteCondition {
public:
    using RouteCondition::RouteCondition;
    static std::string_view GetTypeName();
    bool OnInitialize(const requirements::Parameters&) override;
};

class TradeRouteBetweenEmergencyMembers final : public RouteCondition {
public:
    using RouteCondition::RouteCondition;
    static std::string_view GetTypeName();
    bool OnInitialize(const requirements::Parameters&) override;
};

class TradeRouteDestinationIsCityState final : public RouteCondition {
public:
    using RouteCondition::RouteCondition;
    static std::string_view GetTypeName();
    bool OnInitialize(const requirements::Parameters&) override;
};

} // namespace c6::trade
