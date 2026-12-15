#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/SimpleRequirement.hpp"
#include "GameCore/Player/Trade.hpp"

namespace GameEffects { class RequirementSystem; }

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
    std::function<const GameCore::City::Trade*(const Object&)> city{};

    bool Register(GameEffects::RequirementSystem& system, std::uint32_t type, std::string_view name) const;
};

}

namespace GameEffects::Requirements {

class AllianceCityHasRouteBetweenAllies final : public SimpleRequirement {
public:
    explicit AllianceCityHasRouteBetweenAllies(Simulation::Trade::RouteQueries queries);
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

// Linux XP2 RVA 0x24371d0
class TradeRouteBetweenAllianceMembers final : public ConstRequirement {
public:
    TradeRouteBetweenAllianceMembers();
    static const char* GetTypeName();
    bool OnInitialize(const RequirementParameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x24371f0
class TradeRouteBetweenEmergencyMemberAndTarget final : public ConstRequirement {
public:
    TradeRouteBetweenEmergencyMemberAndTarget();
    static const char* GetTypeName();
    bool OnInitialize(const RequirementParameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x2437210
class TradeRouteBetweenEmergencyMembers final : public ConstRequirement {
public:
    TradeRouteBetweenEmergencyMembers();
    static const char* GetTypeName();
    bool OnInitialize(const RequirementParameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x2437230
class TradeRouteDestinationIsCityState final : public ConstRequirement {
public:
    TradeRouteDestinationIsCityState();
    static const char* GetTypeName();
    bool OnInitialize(const RequirementParameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace GameEffects::Requirements
