#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Map/IInstance.hpp"
#include "GameEffects/Requirements/Relation.hpp"

namespace GameCore::City { struct Placement; }
namespace GameCore::Map::Improvement { struct Yields; }
namespace GameCore::Player { struct Stats; }
namespace GameEffects { class RequirementSystem; }

namespace Simulation::Requirements {

struct TreatySignals;
struct CityEventSignals;

struct DiplomaticArguments {
    std::int32_t cleared_camp_q8 = 256, ignored_camp_q8 = 256, city_distance_q8 = 10 * 256;
    std::int32_t threshold_q8 = 0;
    bool below_threshold = false, sharing_well = true;
    std::int32_t allowed_distance_q8 = 2 * 256, units_q8 = 3 * 256, lookback_q8 = 10 * 256;
};

// Observations are supplied for the observer, without revealing the full map.
struct KnownUnit {
    std::uint32_t age;
    PlotCoord location;
};
struct KnownUnitType {
    bool trader = false, spy = false;
    std::int32_t formation = -1;
    std::span<const KnownUnit> observations{};
};

struct DiplomaticConditions {
    using Int = std::int32_t;
    CityEventSignals& cities;
    TreatySignals& treaties;
    const GameCore::City::Placement& settlements;
    const GameCore::Map::Improvement::Yields& plots;
    std::function<const GameCore::Player::Stats&(Int)> stats;
    std::function<std::span<const PlotCoord>(Int observer)> camps;
    std::function<std::span<const KnownUnitType>(Int observer, Int player)> known_units;
    std::function<DiplomaticArguments(const Parameters&)> arguments{};
    RelationQueries::Pair friendship_ended{};
    bool Register(GameEffects::RequirementSystem&, std::uint32_t, std::string_view);
};

class DiplomaticRequirement : public RelationRequirement {
public:
    explicit DiplomaticRequirement(DiplomaticConditions&);
protected:
    DiplomaticArguments Arguments(const Parameters&) const;
    DiplomaticConditions& data_;
};

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237c980
// Linux XP2 RVA 0x237c9e0
class PlayerCivilized final : public Simulation::Requirements::DiplomaticRequirement {
public:
    // Linux XP2 RVA 0x2518530
    explicit PlayerCivilized(Simulation::Requirements::DiplomaticConditions& events) : Simulation::Requirements::DiplomaticRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnTurnStarted(const Simulation::Requirements::PlayerView*);
private:
    Int cleared_ = 1, ignored_ = 1, distance_ = 10, threshold_ = 0;
    bool below_ = false;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x2386a10
// Linux XP2 RVA 0x2386a70
class PlayerIsNotWarmonger final : public Simulation::Requirements::DiplomaticRequirement {
public:
    // Linux XP2 RVA 0x252fd00
    explicit PlayerIsNotWarmonger(Simulation::Requirements::DiplomaticConditions& events) : Simulation::Requirements::DiplomaticRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnPlayerTurnStart(const Simulation::Requirements::PlayerView*);

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23b5ca0
// Linux XP2 RVA 0x23b5d00
class NearCultureBorder final : public Simulation::Requirements::DiplomaticRequirement {
public:
    // Linux XP2 RVA 0x25b4f50
    explicit NearCultureBorder(Simulation::Requirements::DiplomaticConditions& events) : Simulation::Requirements::DiplomaticRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnPlayerTurnStart(const Simulation::Requirements::PlayerView*);
private:
    Int distance_ = 2, units_ = 3, lookback_ = 10;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23bf800
// Linux XP2 RVA 0x23bf860
class PlayerIsSameReligion final : public Simulation::Requirements::DiplomaticRequirement {
public:
    // Linux XP2 RVA 0x25ca610
    explicit PlayerIsSameReligion(Simulation::Requirements::DiplomaticConditions& events) : Simulation::Requirements::DiplomaticRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    bool ArePlayersFollowingSameReligion(Int first, Int second) const;
    void OnCityConverted(View actor, View recipient);

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23c0240
// Linux XP2 RVA 0x23c03b0
class PlayerIsSharingInfo final : public Simulation::Requirements::DiplomaticRequirement {
public:
    // Linux XP2 RVA 0x25cbe10
    explicit PlayerIsSharingInfo(Simulation::Requirements::DiplomaticConditions& events) : Simulation::Requirements::DiplomaticRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnUpdate(View first, View second);
private:
    bool well_ = true;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace GameEffects::Requirements
