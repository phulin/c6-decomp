#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

namespace Simulation { struct ClanDispersal; }

namespace Simulation::CoastalRaid {
namespace ops = SkipTurn;
using Initialization::Hash;
using Initialization::Id;
using Unit = GameCore::Unit::Instance;
using Registry = UnitOperations::Registry;
using Plot = GameCore::Map::IInstance::Plot;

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

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2433600
struct AdjustUnitRaiding {
    bool enabled = false;
    Simulation::CoastalRaid::Id bonus = 0;
    bool Initialize(bool can_raid = false, Simulation::CoastalRaid::Id bonus_q8 = 0);
    bool Apply(Simulation::CoastalRaid::Modifiers&) const;
    bool Remove(Simulation::CoastalRaid::Modifiers&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24c7010
    static void Construct();
};

// Linux XP2 RVA 0x2438440
struct AdjustUnitAdvancedCoastalRaid {
    bool enabled = false;
    bool Initialize(bool use_advanced = false);
    bool Apply(Simulation::CoastalRaid::Modifiers&) const;
    bool Remove(Simulation::CoastalRaid::Modifiers&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x260fd80
    static void Construct();
};

} // namespace GameEffects::Effects

namespace Simulation::CoastalRaid {

// The combat manager also accepts ordinary melee/ranged captures. Bind the
// first UnitCaptures row per victim type and any retreat-enabled definitions.
struct Capture {
    GameCore::Unit::Manager& lifetime;
    Combat::HealthEffects& health;
    ops::Effects& effects;
    std::map<std::pair<Id, Hash>, Modifiers> modifiers{};
    std::map<Id, Id> become{};
    std::set<Id> retreat_types{};
    Id base_difference = 20, max_hit_points = 100;
    std::function<PlotCoord(Unit&, WorkerCityID)> best_retreat{};
    std::function<GameCore::Unit::Operations::Manager&(Unit&)> operations{};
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
    UnitPillage::World& pillage;
    ImprovementEntry::Rules& entry;
    Capture& capture;
    ClanDispersal* clans = nullptr;
    Id advanced_cost = 0;
    std::function<void(Unit& actor, Unit& victim)> on_capture{};
    // Defaults to plot ownership when the district belongs to the owning city.
    std::function<Id(const Plot&)> district_owner{};

    [[nodiscard]] Id GetMinimumCoastalRaidMovement(const Unit&) const;
    [[nodiscard]] Unit& Actor(const GameCore::Unit::Operations::Manager&) const;
    [[nodiscard]] Id RaidCost(const Unit&, bool expansion) const;
    void RaidSite(Unit&, const Plot&, bool expansion) const;
};

}

namespace GameCore::Unit::Operations {

struct CoastalRaid : BaseHandler {
    static GameCore::SharedParameters::SingleLocation* EditParameters(Simulation::SkipTurn::Parameters*);
    static const GameCore::SharedParameters::SingleLocation* GetParameters(const Simulation::SkipTurn::Parameters*);
    Simulation::CoastalRaid::World& world;
    explicit CoastalRaid(Simulation::CoastalRaid::World&);
    static Simulation::CoastalRaid::Hash GetOperationHash();
    static std::unique_ptr<CoastalRaid> Create(Simulation::CoastalRaid::World&);
    static bool Register(Simulation::CoastalRaid::Registry&, Simulation::CoastalRaid::World&);
    std::shared_ptr<Simulation::SkipTurn::Parameters> MakeParameters() const override;
    static bool MakeRequest(const Simulation::CoastalRaid::Registry&, Simulation::PlotCoord, Simulation::SkipTurn::Request&);
    [[nodiscard]] bool CanRaidPlot(const Manager&, const Simulation::CoastalRaid::Plot*) const;
    static Simulation::CoastalRaid::Id GetOperationType(const Simulation::SkipTurn::Context&);
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>,
                  bool visible_only) const override;
    [[nodiscard]] bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&,
                                bool visible_only, Simulation::CoastalRaid::Preview*) const;
    void Start(Manager&, const Node&, Simulation::SkipTurn::StartData&) const override;
    ~CoastalRaid() override;

protected:
    bool CheckRaid(const Manager&, const Simulation::SkipTurn::Operation&, bool visible_only,
                   Simulation::CoastalRaid::Preview*, bool expansion) const;
    void ExecuteRaid(Manager&, const Node&, Simulation::SkipTurn::StartData&, bool expansion) const;
};

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations::XP2 {

struct CoastalRaid final : GameCore::Unit::Operations::CoastalRaid {
    explicit CoastalRaid(Simulation::CoastalRaid::World&);
    static Simulation::CoastalRaid::Hash GetOperationHash();
    static std::unique_ptr<CoastalRaid> Create(Simulation::CoastalRaid::World&);
    static bool Register(Simulation::CoastalRaid::Registry&, Simulation::CoastalRaid::World&);
    bool CanStart(const GameCore::Unit::Operations::Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>,
                  bool visible_only) const override;
    [[nodiscard]] bool CanStart(const GameCore::Unit::Operations::Manager&, const Simulation::SkipTurn::Operation&,
                                bool visible_only, Simulation::CoastalRaid::Preview*) const;
    void Start(GameCore::Unit::Operations::Manager&, const GameCore::Unit::Operations::Node&, Simulation::SkipTurn::StartData&) const override;
    static Simulation::CoastalRaid::Id GetOperationType(const Simulation::SkipTurn::Context&);
    ~CoastalRaid() override;
};

} // namespace GameCore::Unit::Operations::XP2
