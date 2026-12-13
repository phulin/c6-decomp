#pragma once

#include "c6/unit_pillage.hpp"
#include "c6/unit_lifetime.hpp"
#include "c6/unit_operations.hpp"

namespace c6 { struct ClanDispersal; }

namespace c6::coastal_raid {
namespace ops = skip_turn;
using initialization::Hash;
using initialization::Id;
using Unit = initialization::StartingUnit;
using Registry = unit_operations::Registry;
using Plot = Map::Plot;

struct Modifiers {
    bool conduct = false, capture_combat = false;
    Id bonus = 0, advanced = 0;
    [[nodiscard]] bool CanConductRaid() const;
    void SetConductRaid(bool);
    [[nodiscard]] Id GetRaidBonus() const;
    void ChangeRaidBonus(Id);
    [[nodiscard]] bool GetAdvancedCoastalRaid() const;
    void ChangeAdvancedCoastalRaid(Id);
    [[nodiscard]] bool CanCaptureCombatUnits() const;
};

struct AdjustUnitRaiding {
    bool enabled = false;
    Id bonus = 0;
    bool Initialize(bool can_raid = false, Id bonus_q8 = 0);
    bool Apply(Modifiers&) const;
    bool Remove(Modifiers&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitRaiding
public:
    // XP2 declaration 0x2433600
    virtual ~AdjustUnitRaiding();  // virtual slot 0
    // XP2 declaration 0x24c7010
    AdjustUnitRaiding();
    // XP2 declaration 0x235ae40
    static const char * GetTypeName();
    // XP2 declaration 0x235ae50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitAdvancedCoastalRaid {
    bool enabled = false;
    bool Initialize(bool use_advanced = false);
    bool Apply(Modifiers&) const;
    bool Remove(Modifiers&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitAdvancedCoastalRaid
public:
    // XP2 declaration 0x2438440
    virtual ~AdjustUnitAdvancedCoastalRaid();  // virtual slot 0
    // XP2 declaration 0x260fd80
    AdjustUnitAdvancedCoastalRaid();
    // XP2 declaration 0x23d75f0
    static const char * GetTypeName();
    // XP2 declaration 0x23d7600
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

// The combat manager also accepts ordinary melee/ranged captures. Bind the
// first UnitCaptures row per victim type and any retreat-enabled definitions.
struct Capture {
    unit_lifetime::Manager& lifetime;
    combat::HealthEffects& health;
    ops::Effects& effects;
    std::map<std::pair<Id, Hash>, Modifiers> modifiers{};
    std::map<Id, Id> become{};
    std::set<Id> retreat_types{};
    Id base_difference = 20, max_hit_points = 100;
    std::function<PlotCoord(Unit&, WorkerCityID)> best_retreat{};
    std::function<ops::Manager&(Unit&)> operations{};
    std::function<void(Unit&)> retreated{}, captured{};
    std::function<void(const Unit&, const Unit&)> notify{};

    [[nodiscard]] const Modifiers& Effects(const Unit&) const;
    [[nodiscard]] Id GetCaptureChance(const Unit& victim, const Unit& attacker) const;
    void AssignReligion(Unit& target, const Unit& source) const;
    Id TryCaptureUnit(Unit* victim, Unit* attacker, PlotCoord location,
                      Id override_type = -1, bool allow_capture = false,
                      WorkerCityID city = {-1, UINT32_MAX}) const;
};

struct Preview {
    bool insufficient_moves = false;
    std::vector<Hash> plots{};
};

struct World {
    unit_pillage::World& pillage;
    improvement_entry::Rules& entry;
    Capture& capture;
    ClanDispersal* clans = nullptr;
    Id advanced_cost = 0;
    std::function<void(Unit& actor, Unit& victim)> on_capture{};
    // Defaults to plot ownership when the district belongs to the owning city.
    std::function<Id(const Plot&)> district_owner{};

    [[nodiscard]] Id GetMinimumCoastalRaidMovement(const Unit&) const;
    [[nodiscard]] Unit& Actor(const ops::Manager&) const;
    void RaidSite(Unit&, const Plot&) const;
};

// XP2 replaces the base registration before gameplay. Only its request
// factory and shared plot test are needed from the base handler.
struct CoastalRaid : ops::BaseHandler {
    World& world;
    explicit CoastalRaid(World&);
    static Hash GetOperationHash();
    static std::unique_ptr<CoastalRaid> Create(World&);
    static bool Register(Registry&, World&);
    std::shared_ptr<ops::Parameters> MakeParameters() const override;
    static bool MakeRequest(const Registry&, PlotCoord, ops::Request&);
    [[nodiscard]] bool CanRaidPlot(const ops::Manager&, const Plot*) const;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::CoastalRaid
public:
    // XP2 declaration 0x2d9b040
    virtual ~CoastalRaid();  // virtual slot 0
    // XP2 declaration 0x2d9a0e0
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2d9a140
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);  // virtual slot 9
    // XP2 declaration 0x2d9a7c0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;  // virtual slot 3
    // XP2 declaration 0x2d9b060
    virtual c6::coastal_raid::CoastalRaid::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 17
    // XP2 declaration 0x2d9b070  stock game-access
    virtual const c6::coastal_raid::CoastalRaid::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 18
#endif // XP2 scaffold
};

namespace xp2 {
struct CoastalRaid final : coastal_raid::CoastalRaid {
    explicit CoastalRaid(World&);
    static Hash GetOperationHash();
    static std::unique_ptr<CoastalRaid> Create(World&);
    static bool Register(Registry&, World&);
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>,
                  bool visible_only) const override;
    [[nodiscard]] bool CanStart(const ops::Manager&, const ops::Operation&,
                                bool visible_only, Preview*) const;
    void Start(ops::Manager&, const ops::Node&, ops::StartData&) const override;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP2::CoastalRaid
public:
    // XP2 declaration 0x2dc68e0
    virtual ~CoastalRaid();  // virtual slot 0
    // XP2 declaration 0x2dc5e60
    static GameCore::UnitOperationTypes GetOperationType();
#endif // XP2 scaffold
};
} // namespace xp2
} // namespace c6::coastal_raid
