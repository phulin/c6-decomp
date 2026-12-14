#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

namespace GameCore::Map::Improvement { struct Yields; }

namespace Simulation::MovementOperations {

using UnitOperations::Hash;
using UnitOperations::Id;
using UnitOperations::Registry;
namespace ops = SkipTurn;

// Borrowed unit manager and placement lookups. The ordered occupant list comes
// from the actor's Placement. Resolve each live unit to its operation manager.
struct World {
    std::function<GameCore::Unit::Operations::Manager*(Id, Simulation::Movement::Id)> find;
    std::function<const GameCore::Rules::Players::Shared::Instance&(const GameCore::Unit::Operations::Manager&)> placement;
    std::function<GameCore::Unit::Operations::Manager*(const Simulation::Movement::Unit&)> edit;
    Id city_cost;
};

[[nodiscard]] bool HasMovedIntoZOC(const GameCore::Unit::Operations::Manager&);
[[nodiscard]] bool IsImmobile(const GameCore::Unit::Operations::Manager&);
[[nodiscard]] bool AreSameFormationClass(const GameCore::Rules::Players::Shared::Instance&, Id, Id);

// The host supplies the two AI queries. The scratch vector belongs to one
// CanStart or Update call and can retain state across successive destinations.
struct Exploration {
    std::function<PlotCoord(const GameCore::Unit::Operations::Manager&, Hash flags, std::vector<PlotCoord>&, bool first)>
        find_exploration_point;
    std::function<Id(Id owner, PlotCoord)> get_influence;
    std::function<bool(const GameCore::Unit::Operations::Manager&)> can_promote;
    const GameCore::Map::Improvement::Yields* plots = nullptr; // Required for full admission with results.
};

}

namespace GameCore::Unit::Operations {

struct AutomateExplore final : Simulation::UnitOperations::PreviewHandler {
    const Simulation::MovementOperations::Exploration& world;
    explicit AutomateExplore(const Simulation::MovementOperations::Exploration&);
    static Simulation::MovementOperations::Hash GetOperationHash();
    static Simulation::MovementOperations::Id GetOperationType(const Simulation::SkipTurn::Context&);
    static std::unique_ptr<AutomateExplore> Create(const Simulation::MovementOperations::Exploration&);
    static bool Register(Simulation::UnitOperations::Registry&, const Simulation::MovementOperations::Exploration&);
    std::shared_ptr<Simulation::SkipTurn::Parameters> MakeParameters() const override;
    GameCore::SharedParameters::SingleLocation* EditParameters(Simulation::SkipTurn::Parameters*) const;
    const GameCore::SharedParameters::SingleLocation* GetParameters(const Simulation::SkipTurn::Parameters*) const;
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool,
                  Simulation::UnitOperations::Results* = nullptr) const override;
    bool Update(Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const override;
    bool CheckComplete(Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const override;

public:
    ~AutomateExplore() override;
};

struct Embark final : MoveTo {
    Embark();
    static Simulation::MovementOperations::Hash GetOperationHash();
    static Simulation::MovementOperations::Id GetOperationType(const Simulation::SkipTurn::Context&);
    static std::unique_ptr<Embark> Create();
    static bool Register(Simulation::UnitOperations::Registry&);
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const override;
    void Start(Manager&, const Node&, Simulation::SkipTurn::StartData&) const override;

public:
    ~Embark() override;
};

struct Disembark final : MoveTo {
    Disembark();
    static Simulation::MovementOperations::Hash GetOperationHash();
    static Simulation::MovementOperations::Id GetOperationType(const Simulation::SkipTurn::Context&);
    static std::unique_ptr<Disembark> Create();
    static bool Register(Simulation::UnitOperations::Registry&);
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const override;
    void Start(Manager&, const Node&, Simulation::SkipTurn::StartData&) const override;

public:
    ~Disembark() override;
};

} // namespace GameCore::Unit::Operations

namespace Simulation::MovementOperations {

// Operation-side adapter for the shared SingleUnit payload.
struct UnitTarget final : ops::Parameters {
    GameCore::SharedParameters::SingleUnit unit;
    void WriteStream(std::ostream&) const override;
    void ReadStream(std::istream&) override;
    bool Read(const UnitOperations::Arguments&) override;
};

}

namespace GameCore::Unit::Operations {

struct MoveToUnit final : BaseHandler {
    static Simulation::MovementOperations::UnitTarget* EditParameters(Simulation::SkipTurn::Parameters*);
    static const Simulation::MovementOperations::UnitTarget* GetParameters(const Simulation::SkipTurn::Parameters*);
    const Simulation::MovementOperations::World& world;
    explicit MoveToUnit(const Simulation::MovementOperations::World&);
    static Simulation::MovementOperations::Hash GetOperationHash();
    static Simulation::MovementOperations::Id GetOperationType(const Simulation::SkipTurn::Context&);
    static std::unique_ptr<MoveToUnit> Create(const Simulation::MovementOperations::World&);
    static bool Register(Simulation::UnitOperations::Registry&, const Simulation::MovementOperations::World&);
    std::shared_ptr<Simulation::SkipTurn::Parameters> MakeParameters() const override;
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const override;
    bool Update(Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const override;
    bool CheckComplete(Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const override;
    const GameCore::Map::IInstance::Plot* GetTargetPlot(const Manager&, const Node&) const override;
    Simulation::MovementOperations::Id CalculateTimer(const Manager&, const Node&, Simulation::MovementOperations::Id base, Simulation::MovementOperations::Id steps) const override;
    bool TimerComplete(Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const override;

public:
    ~MoveToUnit() override;
};

struct RouteTo final : BaseHandler {
    RouteTo();
    static Simulation::MovementOperations::Hash GetOperationHash();
    static Simulation::MovementOperations::Id GetOperationType(const Simulation::SkipTurn::Context&);
    static std::unique_ptr<RouteTo> Create();
    static bool Register(Simulation::UnitOperations::Registry&);
    std::shared_ptr<Simulation::SkipTurn::Parameters> MakeParameters() const override;
    GameCore::SharedParameters::SingleLocation* EditParameters(Simulation::SkipTurn::Parameters*) const;
    const GameCore::SharedParameters::SingleLocation* GetParameters(const Simulation::SkipTurn::Parameters*) const;
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const override;
    void Start(Manager&, const Node&, Simulation::SkipTurn::StartData&) const override;
    bool Update(Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const override;
    bool CheckComplete(Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const override;
    const GameCore::Map::IInstance::Plot* GetTargetPlot(const Manager&, const Node&) const override;
    Simulation::MovementOperations::Id CalculateTimer(const Manager&, const Node&, Simulation::MovementOperations::Id base, Simulation::MovementOperations::Id steps) const override;
    bool TimerComplete(Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const override;

public:
    ~RouteTo() override;
};

struct WaitFor final : BaseHandler {
    const Simulation::MovementOperations::World& world;
    explicit WaitFor(const Simulation::MovementOperations::World&);
    static Simulation::MovementOperations::Hash GetOperationHash();
    static Simulation::MovementOperations::Id GetOperationType(const Simulation::SkipTurn::Context&);
    static std::unique_ptr<WaitFor> Create(const Simulation::MovementOperations::World&);
    static bool Register(Simulation::UnitOperations::Registry&, const Simulation::MovementOperations::World&);
    std::shared_ptr<Simulation::SkipTurn::Parameters> MakeParameters() const override;
    Simulation::MovementOperations::UnitTarget* EditParameters(Simulation::SkipTurn::Parameters*) const;
    const Simulation::MovementOperations::UnitTarget* GetParameters(const Simulation::SkipTurn::Parameters*) const;
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const override;
    bool CheckComplete(Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const override;
    static void Insert(Manager& actor, const Manager& target);

public:
    ~WaitFor() override;
};

struct SwapUnits final : BaseHandler {
    static GameCore::SharedParameters::SingleLocation* EditParameters(Simulation::SkipTurn::Parameters*);
    static const GameCore::SharedParameters::SingleLocation* GetParameters(const Simulation::SkipTurn::Parameters*);
    const Simulation::MovementOperations::World& world;
    explicit SwapUnits(const Simulation::MovementOperations::World&);
    static Simulation::MovementOperations::Hash GetOperationHash();
    static Simulation::MovementOperations::Id GetOperationType(const Simulation::SkipTurn::Context&);
    static std::unique_ptr<SwapUnits> Create(const Simulation::MovementOperations::World&);
    static bool Register(Simulation::UnitOperations::Registry&, const Simulation::MovementOperations::World&);
    static Simulation::SkipTurn::Request MakeRequest(const Simulation::UnitOperations::Registry&, Simulation::MovementOperations::Id x, Simulation::MovementOperations::Id y, Simulation::MovementOperations::Id flags);
    std::shared_ptr<Simulation::SkipTurn::Parameters> MakeParameters() const override;
    [[nodiscard]] Manager* GetSwapUnit(const Manager*, Simulation::PlotCoord) const;
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const override;
    void Start(Manager&, const Node&, Simulation::SkipTurn::StartData&) const override;

public:
    ~SwapUnits() override;
};

} // namespace GameCore::Unit::Operations
