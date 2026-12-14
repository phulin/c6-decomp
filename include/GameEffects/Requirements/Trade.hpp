#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/SimpleRequirement.hpp"
#include "GameCore/Player/Trade.hpp"

namespace GameEffects { class RequirementSystem; }
namespace GameCore::Emergency { struct Instance; }

namespace Simulation::Trade {

// Bind these to the manager's started and ended effects.
struct RouteSignals {
    Requirements::Signal<CityID, CityID> started;
    Requirements::Signal<Int, CityID> ended; // Destination player and origin city.
};

struct RouteQueries {
    using Object = Requirements::Object;
    using Alliance = std::pair<Int, Int>;
    const GameCore::Trade::Manager& game;
    RouteSignals& signals;
    std::function<std::optional<Alliance>(const Object&)> alliance{};
    std::function<const GameCore::Emergency::Instance*(const Object&)> emergency{};
    std::function<const GameCore::Trade::Route*(const Object&)> route{};
    std::function<const GameCore::City::Trade*(const Object&)> city{};

    bool Register(GameEffects::RequirementSystem& system, std::uint32_t type, std::string_view name) const;
};

}

namespace GameEffects::Requirements {

class AllianceCityHasRouteBetweenAllies final : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x25a4fe0
    explicit AllianceCityHasRouteBetweenAllies(Simulation::Trade::RouteQueries queries) : queries_(std::move(queries)) {}
    ~AllianceCityHasRouteBetweenAllies() override;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnRouteChanged(Simulation::Trade::CityID from, Simulation::Trade::Int to);
    void OnRouteAdded(Simulation::Trade::CityID from, Simulation::Trade::CityID to);
    void OnRouteEnded(Simulation::Trade::Int destination, Simulation::Trade::CityID from);
    void CheckDestination(const GameCore::Trade::Route&, Simulation::Trade::Int ally, GameEffects::RequirementState& state) const;

private:
    Simulation::Trade::RouteQueries queries_;
    Simulation::Requirements::Unsubscribe started_{}, ended_{};

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace GameEffects::Requirements

namespace Simulation::Trade {

class RouteCondition : public GameEffects::Requirements::ConstRequirement {
public:
    explicit RouteCondition(RouteQueries queries) : queries_(std::move(queries)) {}
protected:
    RouteQueries queries_;
};

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x24371d0
class TradeRouteBetweenAllianceMembers final : public Simulation::Trade::RouteCondition {
public:
    using Simulation::Trade::RouteCondition::RouteCondition;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25dc2b0
    static void Construct();
};

// Linux XP2 RVA 0x24371f0
class TradeRouteBetweenEmergencyMemberAndTarget final : public Simulation::Trade::RouteCondition {
public:
    using Simulation::Trade::RouteCondition::RouteCondition;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25dca90
    static void Construct();
};

// Linux XP2 RVA 0x2437210
class TradeRouteBetweenEmergencyMembers final : public Simulation::Trade::RouteCondition {
public:
    using Simulation::Trade::RouteCondition::RouteCondition;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25dd270
    static void Construct();
};

// Linux XP2 RVA 0x2437230
class TradeRouteDestinationIsCityState final : public Simulation::Trade::RouteCondition {
public:
    using Simulation::Trade::RouteCondition::RouteCondition;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25dda50
    static void Construct();
};

} // namespace GameEffects::Requirements
