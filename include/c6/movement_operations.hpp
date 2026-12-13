#pragma once

#include "c6/formation_commands.hpp"
#include "c6/unit_operations.hpp"

namespace c6::plot_yield { struct Rules; }

namespace c6::movement_operations {

using unit_operations::Hash;
using unit_operations::Id;
using unit_operations::Registry;
namespace ops = skip_turn;

// Borrowed unit manager and placement lookups. The ordered occupant list comes
// from the actor's Placement. Resolve each live unit to its operation manager.
struct World {
    std::function<ops::Manager*(Id, movement::Id)> find;
    std::function<const movement::Placement&(const ops::Manager&)> placement;
    std::function<ops::Manager*(const movement::Unit&)> edit;
    Id city_cost;
};

[[nodiscard]] bool HasMovedIntoZOC(const ops::Manager&);
[[nodiscard]] bool IsImmobile(const ops::Manager&);
[[nodiscard]] bool AreSameFormationClass(const movement::Placement&, Id, Id);

// The host supplies the two AI queries. The scratch vector belongs to one
// CanStart or Update call and can retain state across successive destinations.
struct Exploration {
    std::function<PlotCoord(const ops::Manager&, Hash flags, std::vector<PlotCoord>&, bool first)>
        find_exploration_point;
    std::function<Id(Id owner, PlotCoord)> get_influence;
    std::function<bool(const ops::Manager&)> can_promote;
    const plot_yield::Rules* plots = nullptr; // Required for full admission with results.
};

struct AutomateExplore final : unit_operations::PreviewHandler {
    const Exploration& world;
    explicit AutomateExplore(const Exploration&);
    static Hash GetOperationHash();
    static Id GetOperationType(const ops::Context&);
    static std::unique_ptr<AutomateExplore> Create(const Exploration&);
    static bool Register(Registry&, const Exploration&);
    std::shared_ptr<ops::Parameters> MakeParameters() const override;
    unit_operations::SingleLocation* EditParameters(ops::Parameters*) const;
    const unit_operations::SingleLocation* GetParameters(const ops::Parameters*) const;
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool,
                  unit_operations::Results* = nullptr) const override;
    bool Update(ops::Manager&, const ops::Node&, ops::ProcessingData&) const override;
    bool CheckComplete(ops::Manager&, const ops::Node&, ops::ProcessingData&) const override;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::AutomateExplore
public:
    // XP2 declaration 0x2d96450
    virtual ~AutomateExplore();  // virtual slot 0
#endif // XP2 scaffold
};

struct Embark final : ops::MoveTo {
    Embark();
    static Hash GetOperationHash();
    static Id GetOperationType(const ops::Context&);
    static std::unique_ptr<Embark> Create();
    static bool Register(Registry&);
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override;
    void Start(ops::Manager&, const ops::Node&, ops::StartData&) const override;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::Embark
public:
    // XP2 declaration 0x2d9ccb0
    virtual ~Embark();  // virtual slot 0
#endif // XP2 scaffold
};

struct Disembark final : ops::MoveTo {
    Disembark();
    static Hash GetOperationHash();
    static Id GetOperationType(const ops::Context&);
    static std::unique_ptr<Disembark> Create();
    static bool Register(Registry&);
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override;
    void Start(ops::Manager&, const ops::Node&, ops::StartData&) const override;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::Disembark
public:
    // XP2 declaration 0x2d9cb40
    virtual ~Disembark();  // virtual slot 0
#endif // XP2 scaffold
};

// Operation-side adapter for the shared SingleUnit payload.
struct UnitTarget final : ops::Parameters {
    formation_commands::SingleUnit unit;
    void WriteStream(std::ostream&) const override;
    void ReadStream(std::istream&) override;
    bool Read(const unit_operations::Arguments&) override;
};

struct MoveToUnit final : ops::BaseHandler {
    const World& world;
    explicit MoveToUnit(const World&);
    static Hash GetOperationHash();
    static Id GetOperationType(const ops::Context&);
    static std::unique_ptr<MoveToUnit> Create(const World&);
    static bool Register(Registry&, const World&);
    std::shared_ptr<ops::Parameters> MakeParameters() const override;
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override;
    bool Update(ops::Manager&, const ops::Node&, ops::ProcessingData&) const override;
    bool CheckComplete(ops::Manager&, const ops::Node&, ops::ProcessingData&) const override;
    const Map::Plot* GetTargetPlot(const ops::Manager&, const ops::Node&) const override;
    Id CalculateTimer(const ops::Manager&, const ops::Node&, Id base, Id steps) const override;
    bool TimerComplete(ops::Manager&, const ops::Node&, ops::ProcessingData&) const override;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::MoveToUnit
public:
    // XP2 declaration 0x2da51a0
    virtual ~MoveToUnit();  // virtual slot 0
    // XP2 declaration 0x2da51c0
    virtual c6::movement_operations::MoveToUnit::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 17
    // XP2 declaration 0x2da51d0  stock game-access
    virtual const c6::movement_operations::MoveToUnit::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 18
#endif // XP2 scaffold
};

struct RouteTo final : ops::BaseHandler {
    RouteTo();
    static Hash GetOperationHash();
    static Id GetOperationType(const ops::Context&);
    static std::unique_ptr<RouteTo> Create();
    static bool Register(Registry&);
    std::shared_ptr<ops::Parameters> MakeParameters() const override;
    unit_operations::SingleLocation* EditParameters(ops::Parameters*) const;
    const unit_operations::SingleLocation* GetParameters(const ops::Parameters*) const;
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override;
    void Start(ops::Manager&, const ops::Node&, ops::StartData&) const override;
    bool Update(ops::Manager&, const ops::Node&, ops::ProcessingData&) const override;
    bool CheckComplete(ops::Manager&, const ops::Node&, ops::ProcessingData&) const override;
    const Map::Plot* GetTargetPlot(const ops::Manager&, const ops::Node&) const override;
    Id CalculateTimer(const ops::Manager&, const ops::Node&, Id base, Id steps) const override;
    bool TimerComplete(ops::Manager&, const ops::Node&, ops::ProcessingData&) const override;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::RouteTo
public:
    // XP2 declaration 0x2dab6c0
    virtual ~RouteTo();  // virtual slot 0
#endif // XP2 scaffold
};

struct WaitFor final : ops::BaseHandler {
    const World& world;
    explicit WaitFor(const World&);
    static Hash GetOperationHash();
    static Id GetOperationType(const ops::Context&);
    static std::unique_ptr<WaitFor> Create(const World&);
    static bool Register(Registry&, const World&);
    std::shared_ptr<ops::Parameters> MakeParameters() const override;
    UnitTarget* EditParameters(ops::Parameters*) const;
    const UnitTarget* GetParameters(const ops::Parameters*) const;
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override;
    bool CheckComplete(ops::Manager&, const ops::Node&, ops::ProcessingData&) const override;
    static void Insert(ops::Manager& actor, const ops::Manager& target);

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::WaitFor
public:
    // XP2 declaration 0x2dba4a0
    virtual ~WaitFor();  // virtual slot 0
#endif // XP2 scaffold
};

struct SwapUnits final : ops::BaseHandler {
    const World& world;
    explicit SwapUnits(const World&);
    static Hash GetOperationHash();
    static Id GetOperationType(const ops::Context&);
    static std::unique_ptr<SwapUnits> Create(const World&);
    static bool Register(Registry&, const World&);
    static ops::Request MakeRequest(const Registry&, Id x, Id y, Id flags);
    std::shared_ptr<ops::Parameters> MakeParameters() const override;
    [[nodiscard]] ops::Manager* GetSwapUnit(const ops::Manager*, PlotCoord) const;
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override;
    void Start(ops::Manager&, const ops::Node&, ops::StartData&) const override;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::SwapUnits
public:
    // XP2 declaration 0x2db7e90
    virtual ~SwapUnits();  // virtual slot 0
    // XP2 declaration 0x2db7eb0
    virtual c6::movement_operations::SwapUnits::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 17
    // XP2 declaration 0x2db7ec0  stock game-access
    virtual const c6::movement_operations::SwapUnits::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 18
#endif // XP2 scaffold
};

} // namespace c6::movement_operations

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::SharedParameters::Instance
namespace GameCore::SharedParameters {
struct Instance {
public:
    // XP2 declaration 0x270c0c0
    Instance(const GameCore::SharedParameters::Instance &);
    // XP2 declaration 0x2861ac0
    GameCore::SharedParameters::Instance & operator=(const GameCore::SharedParameters::Instance &);
    // XP2 declaration 0x2d51cd0
    // XP2 declaration 0x2d51fd0
    virtual ~Instance();  // virtual slot 0
    uint uiModifiers;  // offset 0x8
    // XP2 declaration 0x21a3950  stock other-body
    void SetModifiers(uint uiValue);
    // No separate body
    virtual bool Read(Serialization::IStream &) = 0;  // virtual slot 2
    // No separate body
    virtual bool Write(Serialization::OStream &) const = 0;  // virtual slot 3
    // No separate body
    virtual bool Read(const Data::TypedVariantMap &) = 0;  // virtual slot 4
    // XP2 declaration 0x28199e0
    virtual bool Write(Data::TypedVariantMap & kParameters) const;  // virtual slot 5
    // XP2 declaration 0x2d51fe0
    virtual AutoVariableString toString() const;  // virtual slot 6
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::SharedParameters::Location0
namespace GameCore::SharedParameters {
struct Location0 {
public:
    // XP2 declaration 0x281ad30
    Location0();
    // No separate body
    void SetAsLocation0(int, int);
    // No separate body
    void SetX0(int);
    // No separate body
    void SetY0(int);
protected:
    GameCore::PlotCoord kLocation0;  // offset 0x0
};
}
#endif // XP2 scaffold
