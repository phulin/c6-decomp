#pragma once

#include "c6/geometry.hpp"
#include "c6/relation_requirements.hpp"

namespace c6::found_city { struct World; }
namespace c6::plot_yield { struct Rules; }
namespace c6::stats { struct Stats; }
namespace c6::modifiers { class RequirementSystem; }

namespace c6::requirements {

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
    const found_city::World& settlements;
    const plot_yield::Rules& plots;
    std::function<const stats::Stats&(Int)> stats;
    std::function<std::span<const PlotCoord>(Int observer)> camps;
    std::function<std::span<const KnownUnitType>(Int observer, Int player)> known_units;
    std::function<DiplomaticArguments(const Parameters&)> arguments{};
    RelationQueries::Pair friendship_ended{};
    bool Register(modifiers::RequirementSystem&, std::uint32_t, std::string_view);
};

class DiplomaticRequirement : public RelationRequirement {
public:
    explicit DiplomaticRequirement(DiplomaticConditions&);
protected:
    DiplomaticArguments Arguments(const Parameters&) const;
    DiplomaticConditions& data_;
};

class PlayerCivilized final : public DiplomaticRequirement {
public:
    // Linux XP2 RVA 0x2518530
    explicit PlayerCivilized(DiplomaticConditions& events) : DiplomaticRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnTurnStarted(const PlayerView*);
private:
    Int cleared_ = 1, ignored_ = 1, distance_ = 10, threshold_ = 0;
    bool below_ = false;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerCivilized
public:
    // XP2 declaration 0x237c980
    // XP2 declaration 0x237c9e0
    virtual ~PlayerCivilized();  // virtual slot 0
    // XP2 declaration 0x237c700
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class PlayerIsNotWarmonger final : public DiplomaticRequirement {
public:
    // Linux XP2 RVA 0x252fd00
    explicit PlayerIsNotWarmonger(DiplomaticConditions& events) : DiplomaticRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerTurnStart(const PlayerView*);

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsNotWarmonger
public:
    // XP2 declaration 0x2386a10
    // XP2 declaration 0x2386a70
    virtual ~PlayerIsNotWarmonger();  // virtual slot 0
    // XP2 declaration 0x2386830
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class NearCultureBorder final : public DiplomaticRequirement {
public:
    // Linux XP2 RVA 0x25b4f50
    explicit NearCultureBorder(DiplomaticConditions& events) : DiplomaticRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerTurnStart(const PlayerView*);
private:
    Int distance_ = 2, units_ = 3, lookback_ = 10;

#if 0 // XP2 scaffold
// GameEffects::Requirements::NearCultureBorder
public:
    // XP2 declaration 0x23b5ca0
    // XP2 declaration 0x23b5d00
    virtual ~NearCultureBorder();  // virtual slot 0
    // XP2 declaration 0x23b5ac0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class PlayerIsSameReligion final : public DiplomaticRequirement {
public:
    // Linux XP2 RVA 0x25ca610
    explicit PlayerIsSameReligion(DiplomaticConditions& events) : DiplomaticRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    bool ArePlayersFollowingSameReligion(Int first, Int second) const;
    void OnCityConverted(View actor, View recipient);

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsSameReligion
public:
    // XP2 declaration 0x23bf800
    // XP2 declaration 0x23bf860
    virtual ~PlayerIsSameReligion();  // virtual slot 0
    // XP2 declaration 0x23bf740
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class PlayerIsSharingInfo final : public DiplomaticRequirement {
public:
    // Linux XP2 RVA 0x25cbe10
    explicit PlayerIsSharingInfo(DiplomaticConditions& events) : DiplomaticRequirement(events) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnUpdate(View first, View second);
private:
    bool well_ = true;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsSharingInfo
public:
    // XP2 declaration 0x23c0240
    // XP2 declaration 0x23c03b0
    virtual ~PlayerIsSharingInfo();  // virtual slot 0
    // XP2 declaration 0x23bfe20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::requirements
