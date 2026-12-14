#pragma once

#include "Localization/String.hpp"

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

#include "GameCore/Unit/Movement.hpp"

#include <cstdint>
#include <functional>
#include <iosfwd>
#include <map>
#include <string_view>
#include <memory>
#include <optional>
#include <vector>

namespace GameCore::SharedParameters { struct SingleLocation; }
namespace Simulation::Initialization { struct StartingGrants; struct PlacementReport; }
namespace Simulation::Visibility { struct Discovery; }
namespace GameCore::Unit::Sight { struct Manager; }
namespace Simulation::ImprovementEntry { struct Rules; }
namespace Simulation::Fortify { struct ProcessingData; }

namespace Simulation::UnitOperations {
class Registry;
struct Disabled;
struct Results;
using Arguments = std::map<std::uint32_t, std::uint32_t>;
}

namespace Simulation::SkipTurn {

using ProcessingData = Fortify::ProcessingData;
}

namespace GameCore::Unit::Operations { struct Manager; }

namespace Simulation::SkipTurn {
struct MoveServices;
}

namespace GameCore::Unit::Operations { struct BaseHandler; }

namespace Simulation::SkipTurn {

inline constexpr std::uint32_t awake = 0x6b25012e;
inline constexpr std::uint32_t operation = 0x490cc8e1;
inline constexpr std::uint32_t hold = 0x047c048b;
inline constexpr std::uint32_t sleep = 0x024a74eb;
inline constexpr std::uint32_t intercept = 0x5ff1bbdf;
inline constexpr std::uint32_t skip_hash = 0x2c681908;
inline constexpr std::uint32_t move_to_hash = 0x580f2f68;

struct Parameters {
    PlotCoord target{-9999, -9999};
    std::int32_t modifiers = 0;
    std::int32_t improvement = -1;

    [[nodiscard]] std::int32_t GetModifiers() const;
    virtual ~Parameters() = default;
    virtual void WriteStream(std::ostream&) const;
    virtual void ReadStream(std::istream&);
    virtual bool Read(const UnitOperations::Arguments&) = 0;
};

struct Operation {
    std::int32_t runtime_id = -1;
    std::int32_t directive = -1;
    std::shared_ptr<Parameters> parameters{};
    std::int32_t flags = 0;
    bool operator==(const Operation&) const = default;
};

struct Request : Operation {
    bool append = false;
    bool from_user = false;
};

enum class InsertMode : std::int32_t { use_request, clear, append, prepend };

}

namespace GameCore::Unit::Operations {

struct Node : Simulation::SkipTurn::Operation {
    std::int32_t push_turn = 0;
    std::uint32_t previous_activity = UINT32_MAX;
    std::int32_t previous_automation = -1;
    Node();
    // Local constructors for supplying existing state.
    Node(const Simulation::SkipTurn::Operation& value, std::int32_t turn = 0, std::uint32_t activity = UINT32_MAX,
         std::int32_t automation = -1)
        : Simulation::SkipTurn::Operation(value), push_turn(turn), previous_activity(activity),
          previous_automation(automation) {}
    Node(std::int32_t id, std::int32_t turn, std::uint32_t activity, std::int32_t automation)
        : Node(Simulation::SkipTurn::Operation{id}, turn, activity, automation) {}
    bool operator==(const Node&) const = default;

public:
    // XP2 declaration 0x2bea5d0
    GameCore::Unit::Operations::Node & Assign(GameCore::Unit::Operations::Node &&);
    // XP2 declaration 0x2c3eef0
    static void Construct(GameCore::Unit::Operations::Node &&);
    // XP2 declaration 0x2da4200
    static void Construct(const GameCore::Unit::Operations::Node &);
    // XP2 declaration 0x2da6a40
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x2dba540
    GameCore::Unit::Operations::Node & Assign(const GameCore::Unit::Operations::Node &);
};

} // namespace GameCore::Unit::Operations

namespace Simulation::SkipTurn {

namespace NodeQueue {

[[nodiscard]] std::uint32_t GetSize(const std::vector<GameCore::Unit::Operations::Node>&);
[[nodiscard]] bool IsEmpty(const std::vector<GameCore::Unit::Operations::Node>&);
[[nodiscard]] const GameCore::Unit::Operations::Node* Front(const std::vector<GameCore::Unit::Operations::Node>&);
[[nodiscard]] GameCore::Unit::Operations::Node* Front(std::vector<GameCore::Unit::Operations::Node>&);
void PushBack(std::vector<GameCore::Unit::Operations::Node>&, const GameCore::Unit::Operations::Node&);
void PushFront(std::vector<GameCore::Unit::Operations::Node>&, const GameCore::Unit::Operations::Node&);
void Remove(std::vector<GameCore::Unit::Operations::Node>&, const GameCore::Unit::Operations::Node*);

} // namespace NodeQueue

struct StartData {
    bool remove;
    bool action;

    StartData();
};

struct Operations {
    std::vector<GameCore::Unit::Operations::Node> queue;
    std::int32_t timer = 0;
    std::int32_t automation = -1;
    std::int32_t fortify_turns = 0;
    std::int32_t espionage_operation = -1;
    bool needs_movement_completion = false;
    bool delayed_death = false;
    PlotCoord location{-9999, -9999};

    [[nodiscard]] const GameCore::Unit::Operations::Node* GetAt(std::uint32_t index) const;
    [[nodiscard]] std::int32_t GetOperationTimer() const;
    [[nodiscard]] std::int32_t GetAutomateType() const;
    [[nodiscard]] bool GetNeedsMovementCompletion() const;
    void SetNeedsMovementCompletion(bool);
    void SetLocation(PlotCoord);
    [[nodiscard]] bool IsDelayedDeath() const;
    [[nodiscard]] bool IsBusy() const;
    [[nodiscard]] bool HasPendingOperations() const;
    [[nodiscard]] bool IsAutomated() const;
};

// Formation state shared by all its members. Missing units resolve to null.
struct FormationState {
    GameCore::Formation::Instance& formation;
    PlotCoord& location;
    std::function<GameCore::Unit::Operations::Manager*(Simulation::Movement::Id)> find;
    bool& evaluating = formation.evaluating;

    FormationState(GameCore::Formation::Instance& group, PlotCoord position,
                   std::function<GameCore::Unit::Operations::Manager*(Simulation::Movement::Id)> lookup)
        : formation(group), location(group.location), find(std::move(lookup)) { location = position; }

    void SetEvaluatingOperation(bool);
    [[nodiscard]] bool IsEvaluatingOperation() const;
    [[nodiscard]] const GameCore::Unit::Operations::Manager* GetCombatUnit() const;
    [[nodiscard]] GameCore::Unit::Operations::Manager* EditCombatUnit();
    [[nodiscard]] std::size_t GetUnits(std::vector<GameCore::Unit::Operations::Manager*>& out) const;
    void CompleteMovement();
};

// Resolved player, game, registry and placement queries for one unit.
struct Context {
    std::int32_t owner;
    Simulation::Movement::Id unit_id;
    std::int32_t local_player;
    std::int32_t automation_player;
    std::int32_t turn;
    std::int32_t skip_id;
    std::int32_t move_to_id;
    bool tactical_commands;
    bool turn_active;
    bool player_human;
    bool paused;
    bool disabled;
    bool has_plot;
    bool unit_human;
    std::uint32_t friendly_count;
    std::uint32_t plot_unit_limit;
    bool immobile = false;
    bool spy = false;
    bool makes_trade_routes = false;
    bool move_disabled = false;
    const GameCore::Map::IInstance* map = nullptr;
    std::function<bool(const GameCore::Map::IInstance::Plot&)> visible_to_owner{};
    std::function<bool(PlotCoord)> visible_to_any_human{};
    // Optional additional runtime registrations. Built-ins use skip_id and move_to_id.
    std::map<std::int32_t, const GameCore::Unit::Operations::BaseHandler*> handlers{};
    // A legal adjacent location returns its integer plot movement cost.
    std::function<std::optional<std::int32_t>(const GameCore::Map::IInstance::Plot&)> adjacent_cost{};
    std::function<bool()> command_holds_cycling{}, operation_holds_cycling{};

    const UnitOperations::Registry* registry = nullptr;
    const UnitOperations::Disabled* disabled_operations = nullptr;

    [[nodiscard]] std::int32_t GetHandlerIDFromHash(std::uint32_t hash) const;
};

enum class EventType : std::uint32_t {
    activity = 0xe23b112d,
    inserted = 0x15c35863,
    started = 0x3d4006f2,
    deactivated = 0xa60328c5,
    emptied = 0x383669f1,
    user_operation = 0x7b4264e9,
    movement_completed = 0x6e7ef927,
    segment_ended = 0xcb0345f1,
};

struct Event {
    EventType type;
    std::uint32_t subtype = 0;
    std::optional<std::int32_t> first{};
    std::optional<std::int32_t> second{};
    std::optional<PlotCoord> location{};
    bool operator==(const Event&) const = default;
};

struct Effects {
    virtual ~Effects() = default;
    // No result includes an absent script system and an unsuccessful CallTestAll.
    virtual std::optional<bool> CanStartOperation(std::int32_t owner, std::int32_t unit,
                                                  std::int32_t operation_id) = 0;
    virtual void Send(std::int32_t owner, Simulation::Movement::Id unit, Event event) = 0;
    virtual void ProcessPending() = 0;
    virtual void UpdateEndTurnBlockingState(std::int32_t owner) = 0;
};

}

namespace GameCore::Unit::Operations {

struct BaseHandler {
    static Simulation::SkipTurn::Parameters* EditParameters(Simulation::SkipTurn::Parameters*);
    static const Simulation::SkipTurn::Parameters* GetParameters(const Simulation::SkipTurn::Parameters*);
    // Local registration helper for built-in and supplied handlers.
    explicit BaseHandler(std::uint32_t operation_hash) : hash(operation_hash) {}
    virtual ~BaseHandler();
    bool Write(std::ostream&, const Node&) const;
    bool Read(std::istream&, Node&) const;
    const std::uint32_t hash;
    [[nodiscard]] std::uint32_t GetHash() const;

    [[nodiscard]] std::int32_t GetType() const;
    void Register(std::int32_t id);
    [[nodiscard]] virtual std::shared_ptr<Simulation::SkipTurn::Parameters> MakeParameters() const;
    virtual bool MakeRequestFromArguments(const Simulation::UnitOperations::Arguments&, Simulation::SkipTurn::Request&) const;
    virtual const GameCore::Map::IInstance::Plot* GetTargetPlot(const Manager&, const Node&) const;
    virtual std::int32_t GetTimeToComplete(const Manager&) const;
    virtual bool CheckInsert(Manager&, Simulation::SkipTurn::Request&) const;
    virtual bool CanBeInterrupted() const;
    virtual bool CheckAutoStart(Manager&, const Node&, Simulation::SkipTurn::StartData&) const;
    virtual bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord> plot,
                          bool visible_only) const;
    // Local adapter for handlers that ignore the optional output.
    virtual bool CanStart(const Manager& actor, const Simulation::SkipTurn::Operation& order, std::optional<Simulation::PlotCoord> plot,
                          bool visible_only, Simulation::UnitOperations::Results*) const {
        return CanStart(actor, order, plot, visible_only);
    }
    virtual void Start(Manager&, const Node&, Simulation::SkipTurn::StartData&) const;
    virtual bool Update(Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const;
    virtual bool CheckComplete(Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const;
    virtual bool TimerComplete(Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const;
    virtual std::int32_t CalculateTimer(const Manager&, const Node&, std::int32_t base,
                                        std::int32_t steps) const;
    virtual bool Deactivate(Manager&, const Node&) const;
private:
    std::int32_t runtime_id = -1;

public:
    // XP2 declaration 0x2d95600
    static void Construct();
    // XP2 declaration 0x2d96880
    void Destruct();
    // XP2 declaration 0x2d96840
    // DWARF: virtual Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;
    Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2d96860
    // DWARF: virtual Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;
    Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;
};

struct SkipTurn : BaseHandler {
    // Linux XP2 RVA 0x2dac8b0
    SkipTurn() : BaseHandler(GetOperationHash()) {}
    static std::unique_ptr<SkipTurn> Create();
    static bool Register(Simulation::UnitOperations::Registry&);
    static std::int32_t GetOperationType(const Simulation::SkipTurn::Context&);
    static Simulation::SkipTurn::Request MakeRequest(const Simulation::SkipTurn::Context&);
    static std::uint32_t GetOperationHash();
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const override;
    void Start(Manager&, const Node&, Simulation::SkipTurn::StartData&) const override;

public:
    ~SkipTurn() override;
};

struct MoveTo : BaseHandler {
    static GameCore::SharedParameters::SingleLocation* EditParameters(Simulation::SkipTurn::Parameters*);
    static const GameCore::SharedParameters::SingleLocation* GetParameters(const Simulation::SkipTurn::Parameters*);
protected:
    // The shore operation subclasses replace the native Move To hash.
    explicit MoveTo(std::uint32_t derived_hash) : BaseHandler(derived_hash) {}
public:
    static bool ChangeSelectionCycle(Manager&);
    // Linux XP2 RVA 0x2da42e0
    MoveTo() : BaseHandler(GetOperationHash()) {}
    static std::unique_ptr<MoveTo> Create();
    static bool Register(Simulation::UnitOperations::Registry&);
    static std::int32_t GetOperationType(const Simulation::SkipTurn::Context&);
    static bool MakeRequest(const Simulation::UnitOperations::Registry&, Simulation::PlotCoord, Simulation::SkipTurn::Request&);
    std::shared_ptr<Simulation::SkipTurn::Parameters> MakeParameters() const override;
    static std::uint32_t GetOperationHash();
    static Simulation::SkipTurn::Request MakeRequest(const Simulation::SkipTurn::Context&, std::int32_t x, std::int32_t y, std::int32_t flags);
    const GameCore::Map::IInstance::Plot* GetTargetPlot(const Manager&, const Node&) const override;
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const override;
    void Start(Manager&, const Node&, Simulation::SkipTurn::StartData&) const override;
    bool Update(Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const override;
    bool CheckComplete(Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const override;
    bool TimerComplete(Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const override;
    std::int32_t CalculateTimer(const Manager&, const Node&, std::int32_t base,
                                std::int32_t steps) const override;
    bool Deactivate(Manager&, const Node&) const override;

public:
    ~MoveTo() override;
};

} // namespace GameCore::Unit::Operations

namespace Simulation::SkipTurn {

// Diagnostics for the last branch taken. The native message returns void.
enum class Result { empty, missing_actor, missing_handler, insertion_vetoed, queued, started,
                    continued, busy, rejected_retained, rejected_removed };

}

namespace GameCore::Messages {

// The actor lookup stays separate from the operation manager for undeliverable messages.
struct UnitOperation {
    std::uint32_t type;
    std::string_view name;
    std::int32_t owner = -1;
    std::int16_t component_type = 0;
    Simulation::Movement::Id unit = UINT32_MAX;
    Simulation::SkipTurn::Request request;
    Simulation::SkipTurn::InsertMode mode = Simulation::SkipTurn::InsertMode::use_request;

    UnitOperation();
    UnitOperation(std::int32_t player, Simulation::Movement::Id id, const Simulation::SkipTurn::Request& order, Simulation::SkipTurn::InsertMode insert)
        : UnitOperation() { Init(player, id, order, insert); }
    static std::string_view GetInstanceName();
    static std::unique_ptr<UnitOperation> CreateMessage();
    void Init(std::int32_t owner, Simulation::Movement::Id, const Simulation::SkipTurn::Request&, Simulation::SkipTurn::InsertMode);
    [[nodiscard]] bool GetUnreadiesTurn() const;
    Simulation::SkipTurn::Result Execute(const std::function<bool(std::int32_t)>& valid_owner,
                   const std::function<GameCore::Unit::Operations::Manager*(std::int32_t, Simulation::Movement::Id)>& find) const;

public:
    // XP2 declaration 0x28079d0
    // XP2 declaration 0x2d28d70
    void Destruct();
    // XP2 declaration 0x2d28b30
    void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
};

} // namespace GameCore::Messages

namespace GameCore::Unit::Operations {

struct Manager {
    Simulation::Movement::Unit& unit;
    Simulation::SkipTurn::Operations& operations;
    GameCore::Pathfinder::ResultNodeArray* cache;
    const Simulation::SkipTurn::Context& context;
    Simulation::SkipTurn::Effects& effects;
    Simulation::SkipTurn::FormationState* formation = nullptr;
    Simulation::SkipTurn::MoveServices* moves = nullptr;

    [[nodiscard]] const GameCore::Map::IInstance::Plot* GetTargetPlot() const;
    [[nodiscard]] const Node* GetNodeData(std::int32_t index) const;
    [[nodiscard]] std::vector<Node>& GetQueue();
    [[nodiscard]] const std::vector<Node>& GetQueue() const;

    // Shared placement query at this actor's layered location.
    [[nodiscard]] std::uint32_t FormationFriendlyCount() const;

    // Convenience entry points for a parameter-free Skip Turn.
    [[nodiscard]] bool HandlerCanStart() const;
    [[nodiscard]] bool CanStart(bool visible_only = false, bool supplied_plot = false) const;
    Simulation::SkipTurn::Result Execute();

    [[nodiscard]] bool CanCurrentOperationBeInterrupted(std::int32_t requested) const;
    [[nodiscard]] bool CanStart(const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord> plot = {},
                                bool visible_only = false, Simulation::UnitOperations::Results* = nullptr) const;
    Simulation::SkipTurn::Result Execute(const Simulation::SkipTurn::Request&, Simulation::SkipTurn::InsertMode = Simulation::SkipTurn::InsertMode::use_request);
    Simulation::SkipTurn::Result Add(const Simulation::SkipTurn::Request&, Simulation::SkipTurn::InsertMode = Simulation::SkipTurn::InsertMode::use_request);
    void GetPushNodeDefaults(Node&, bool has_unit = true) const;
    Simulation::SkipTurn::Result InsertAtEnd(const Node&, bool activate);
    Simulation::SkipTurn::Result Activate();
    void UpdateAutomation();
    [[nodiscard]] static bool IsFormationMemberReadyToMove(const Manager* member);
    [[nodiscard]] bool IsReadyToMove() const;
    [[nodiscard]] bool HasAdjacentMove() const;
    [[nodiscard]] bool CanCyclePast() const;
    void Start(Simulation::SkipTurn::StartData&);
    void Continue(Simulation::SkipTurn::ProcessingData&);
    void PopFront();
    void DeleteNode(std::size_t index);
    void Clear();
    void Deactivate();
    void CompleteMovement();

    void SetActivityType(std::uint32_t activity);
    void SetAutomateType(std::int32_t automation);
    [[nodiscard]] bool IsReadyToSelect() const;
    [[nodiscard]] bool IsDoingPartialMove() const;
    [[nodiscard]] bool ShouldShowMoves() const;
    [[nodiscard]] std::int32_t CalculateTimer(std::int32_t steps) const;
    void UpdateTimer(std::int32_t steps);
    void SetTimer(std::int32_t timer);
    void Send(Simulation::SkipTurn::Event event);

    [[nodiscard]] const BaseHandler* FindHandler(std::int32_t id) const;

private:
    [[nodiscard]] const BaseHandler& FrontHandler() const;
    [[nodiscard]] std::optional<Simulation::PlotCoord> CurrentPlot() const;
    void CheckQueue() const;

public:
    // XP2 declaration 0x2da12a0
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x2da1320
    static GameCore::Unit::Operations::Manager * CreateComponent();
    // XP2 declaration 0x2da16b0
    const char * GetHandlerName(GameCore::UnitOperationTypes eOperation) const;
    // XP2 declaration 0x2da2d40
    // DWARF: virtual Localization::String GetOperationConfirmationText(GameCore::UnitOperationTypes eOperation, GameCore::Unit::Instance * pkUnit) const;
    Localization::String GetOperationConfirmationText(GameCore::UnitOperationTypes eOperation, GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2da2da0
    // DWARF: virtual Localization::String GetOperationDetailText(GameCore::UnitOperationTypes eOperation, GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;
    Localization::String GetOperationDetailText(GameCore::UnitOperationTypes eOperation, GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;
    // XP2 declaration 0x2da3230
    // XP2 declaration 0x2da3260
    void Destruct();
};

} // namespace GameCore::Unit::Operations

namespace Simulation::SkipTurn {

// The search owns the linked working nodes until CopyPath has read them.
struct SearchResult {
    bool found;
    const GameCore::Pathfinder::WorkingNode* last;
};

struct Child {
    std::uint32_t type;
    Simulation::Movement::Id id;
};

// Operation-side bindings for Unit::Placement::Set.
// Subscribers must operate on the live objects and keep their identities valid.
struct PlacementEffects {
    std::function<void(GameCore::Unit::Operations::Manager&, PlotCoord)> remove, add, report_move, update_sight,
        improvement_moved;
    std::function<void(GameCore::Unit::Operations::Manager&, PlotCoord, PlotCoord)> aftermath;
    std::function<std::vector<std::int32_t>(PlotCoord)> fortification_grants;
    Visibility::Discovery* discovery = nullptr;
    ImprovementEntry::Rules* entry = nullptr;
    GameCore::Unit::Sight::Manager* unit_sight = nullptr;
    // Bind the live roster to share map membership, sight, city and rule listeners.
    Initialization::StartingGrants* grants = nullptr;
    // Standalone managers can supply the local visibility state and typed reports.
    std::function<std::int32_t(const GameCore::Unit::Operations::Manager&, PlotCoord, bool arriving)> visibility_state{};
    std::function<void(GameCore::Unit::Operations::Manager&, const Initialization::PlacementReport&)> report{};
    std::function<void(GameCore::Unit::Operations::Manager&, bool embarked, bool was_placed)> embark_changed{};
};

// Occupants for the formation's layer at the entered plot, in map order.
// A null slot represents a component ID with no live unit.
struct CaptureServices {
    std::function<const std::vector<GameCore::Unit::Operations::Manager*>&(PlotCoord)> occupants;
    std::function<bool(std::int32_t, std::int32_t)> at_war;
    std::function<std::int32_t(GameCore::Unit::Operations::Manager&, GameCore::Unit::Operations::Manager&, PlotCoord)> try_capture;
    std::function<void(GameCore::Unit::Operations::Manager&, bool, std::int32_t)> kill;
    std::function<void(GameCore::Unit::Operations::Manager&, GameCore::Unit::Operations::Manager&, std::uint32_t, PlotCoord)> notify;
    std::function<void(std::int32_t, std::int32_t, PlotCoord, std::int32_t, bool)> impact;
};

// Services are owner-specific. Each reached query or effect must be supplied.
struct MoveServices {
    Simulation::Movement::Player& player;
    Simulation::Movement::Reporter& reports;
    Simulation::Movement::UnitPlacement validate{};
    GameCore::Pathfinder::TwoLayer* finder = nullptr;
    std::int32_t tribe = -1;
    std::function<GameCore::Rules::Movement::Instance(PlotCoord, PlotCoord)> edge{};
    std::function<bool(PlotCoord, PlotCoord, PlotCoord)> slowed_by_zoc{};
    std::function<void(GameCore::Unit::Operations::Manager&)> remove_unit{}, create_formation{};
    std::function<bool(PlotCoord)> water{}, in_zoc{}, best_defender{}, enemy_city{};
    std::function<std::uint32_t(const GameCore::Unit::Operations::Manager&)> friendly_count{};
    std::function<bool(const GameCore::Unit::Operations::Manager&, const GameCore::Map::IInstance::Plot&)> test_target_attack{};
    std::function<bool(const GameCore::Unit::Operations::Manager&, PlotCoord)> test_attack{}, enemy_at{};
    std::function<void(GameCore::Unit::Operations::Manager&, PlotCoord, bool&)> attack{};
    std::function<std::int32_t(GameCore::Unit::Operations::Manager&, PlotCoord)> tutorial{};
    CaptureServices captures{};
    std::function<std::vector<Child>(const GameCore::Unit::Operations::Manager&)> children{};
    std::function<void(GameCore::Unit::Operations::Manager&, PlotCoord, PlotCoord, bool)> rebase_unit{};
    // Optional override for a specialized placement adapter.
    std::function<std::int32_t(GameCore::Unit::Operations::Manager&, PlotCoord, std::uint32_t, std::uint32_t)> placement{};
    PlacementEffects ordinary{};
    std::function<std::uint32_t(const GameCore::Unit::Operations::Manager&)> formation_friendly_count{};

    const GameCore::Rules::Players::Shared::Instance* placement_rules = nullptr;
    // Install a common borrowed placement world for the finder and this manager.
    void BindPlacement(const GameCore::Rules::Players::Shared::Instance&);
};

struct MoveExecution {
    explicit MoveExecution(const GameCore::Unit::Operations::Manager&);
    [[nodiscard]] SearchResult GeneratePathTo(PlotCoord, std::uint32_t flags, bool reuse) const;
    [[nodiscard]] static std::int32_t GetPathTurns(const GameCore::Pathfinder::WorkingNode*);
    bool GeneratePath(GameCore::Pathfinder::ResultNodeArray* output, PlotCoord, std::uint32_t flags, bool reuse,
                      std::int32_t* turns) const;
    bool GeneratePath(PlotCoord, std::uint32_t flags, bool reuse = false,
                      std::int32_t* turns = nullptr);
    void AddPathMetaData(GameCore::Pathfinder::ResultNodeArray* output = nullptr) const;
    bool UpdatePathCache(PlotCoord, std::uint32_t flags);
    // Const overloads leave the formation operation cache alone.
    std::int32_t TestMoveTo(GameCore::Pathfinder::ResultNodeArray& output, PlotCoord, std::uint32_t flags) const;
    std::int32_t TestMoveTo(GameCore::Pathfinder::ResultNodeArray* output, PlotCoord, std::uint32_t flags) const;
    std::int32_t TestMoveTo(PlotCoord, std::uint32_t flags) const;
    std::int32_t TestMoveTo(const GameCore::Map::IInstance::Plot*, std::uint32_t flags);
    std::int32_t TestMoveTo(PlotCoord, std::uint32_t flags);
    std::int32_t MoveTo(PlotCoord, std::uint32_t flags);
    std::int32_t SetUnit(GameCore::Unit::Operations::Manager&, PlotCoord, std::uint32_t options, std::uint32_t validate);
    std::int32_t SetFormation(PlotCoord, std::uint32_t options, std::uint32_t validate);
    bool MoveChildren(PlotCoord from, PlotCoord to, bool complete);
    [[nodiscard]] bool IsInZOC() const;

private:
    MoveServices& world;
    FormationState& group;
    GameCore::Pathfinder::ResultNodeArray& cache;
    const Context& context;
    Simulation::Movement::Id id;

    void ResolveCaptures(PlotCoord entered, PlotCoord target);
    [[nodiscard]] std::uint32_t SearchFlags(std::uint32_t flags) const;
    [[nodiscard]] std::int32_t Valid(PlotCoord, std::uint32_t options) const;
};

}  // namespace Simulation::SkipTurn
