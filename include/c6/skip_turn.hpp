#pragma once

#include "c6/movement.hpp"

#include <cstdint>
#include <functional>
#include <iosfwd>
#include <map>
#include <string_view>
#include <memory>
#include <optional>
#include <vector>

namespace c6::initialization { struct StartingGrants; struct PlacementReport; }
namespace c6::visibility { struct Discovery; }
namespace c6::unit_sight { struct Manager; }
namespace c6::improvement_entry { struct Rules; }
namespace c6::fortify { struct ProcessingData; }

namespace c6::unit_operations {
class Registry;
struct Disabled;
struct Results;
using Arguments = std::map<std::uint32_t, std::uint32_t>;
}

namespace c6::skip_turn {

using ProcessingData = fortify::ProcessingData;
struct Manager;
struct MoveServices;
struct BaseHandler;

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
    virtual bool Read(const unit_operations::Arguments&) = 0;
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

struct Node : Operation {
    std::int32_t push_turn = 0;
    std::uint32_t previous_activity = UINT32_MAX;
    std::int32_t previous_automation = -1;
    Node();
    // Local constructors for supplying existing state.
    Node(const Operation& value, std::int32_t turn = 0, std::uint32_t activity = UINT32_MAX,
         std::int32_t automation = -1)
        : Operation(value), push_turn(turn), previous_activity(activity),
          previous_automation(automation) {}
    Node(std::int32_t id, std::int32_t turn, std::uint32_t activity, std::int32_t automation)
        : Node(Operation{id}, turn, activity, automation) {}
    bool operator==(const Node&) const = default;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::Node
public:
    // XP2 declaration 0x2bea5d0
    GameCore::Unit::Operations::Node & operator=(GameCore::Unit::Operations::Node &&);
    // XP2 declaration 0x2c3eef0
    Node(GameCore::Unit::Operations::Node &&);
    // XP2 declaration 0x2da4200
    Node(const GameCore::Unit::Operations::Node &);
    // XP2 declaration 0x2dba540
    GameCore::Unit::Operations::Node & operator=(const GameCore::Unit::Operations::Node &);
    // XP2 declaration 0x2da6a40
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

namespace node_queue {

[[nodiscard]] std::uint32_t GetSize(const std::vector<Node>&);
[[nodiscard]] bool IsEmpty(const std::vector<Node>&);
[[nodiscard]] const Node* Front(const std::vector<Node>&);
[[nodiscard]] Node* Front(std::vector<Node>&);
void PushBack(std::vector<Node>&, const Node&);
void PushFront(std::vector<Node>&, const Node&);
void Remove(std::vector<Node>&, const Node*);

} // namespace node_queue

struct StartData {
    bool remove;
    bool action;

    StartData();
};

struct Operations {
    std::vector<Node> queue;
    std::int32_t timer = 0;
    std::int32_t automation = -1;
    std::int32_t fortify_turns = 0;
    std::int32_t espionage_operation = -1;
    bool needs_movement_completion = false;
    bool delayed_death = false;
    PlotCoord location{-9999, -9999};

    [[nodiscard]] const Node* GetAt(std::uint32_t index) const;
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
    movement::Formation& formation;
    PlotCoord& location;
    std::function<Manager*(movement::Id)> find;
    bool& evaluating = formation.evaluating;

    FormationState(movement::Formation& group, PlotCoord position,
                   std::function<Manager*(movement::Id)> lookup)
        : formation(group), location(group.location), find(std::move(lookup)) { location = position; }

    void SetEvaluatingOperation(bool);
    [[nodiscard]] bool IsEvaluatingOperation() const;
    [[nodiscard]] const Manager* GetCombatUnit() const;
    [[nodiscard]] Manager* EditCombatUnit();
    [[nodiscard]] std::size_t GetUnits(std::vector<Manager*>& out) const;
    void CompleteMovement();
};

// Resolved player, game, registry and placement queries for one unit.
struct Context {
    std::int32_t owner;
    movement::Id unit_id;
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
    const Map* map = nullptr;
    std::function<bool(const Map::Plot&)> visible_to_owner{};
    std::function<bool(PlotCoord)> visible_to_any_human{};
    // Optional additional runtime registrations. Built-ins use skip_id and move_to_id.
    std::map<std::int32_t, const BaseHandler*> handlers{};
    // A legal adjacent location returns its integer plot movement cost.
    std::function<std::optional<std::int32_t>(const Map::Plot&)> adjacent_cost{};
    std::function<bool()> command_holds_cycling{}, operation_holds_cycling{};

    const unit_operations::Registry* registry = nullptr;
    const unit_operations::Disabled* disabled_operations = nullptr;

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
    virtual void Send(std::int32_t owner, movement::Id unit, Event event) = 0;
    virtual void ProcessPending() = 0;
    virtual void UpdateEndTurnBlockingState(std::int32_t owner) = 0;
};

struct BaseHandler {
    // Local registration helper for built-in and supplied handlers.
    explicit BaseHandler(std::uint32_t operation_hash) : hash(operation_hash) {}
    virtual ~BaseHandler() = default;
    bool Write(std::ostream&, const Node&) const;
    bool Read(std::istream&, Node&) const;
    const std::uint32_t hash;
    [[nodiscard]] std::uint32_t GetHash() const;

    [[nodiscard]] std::int32_t GetType() const;
    void Register(std::int32_t id);
    [[nodiscard]] virtual std::shared_ptr<Parameters> MakeParameters() const;
    virtual bool MakeRequestFromArguments(const unit_operations::Arguments&, Request&) const;
    virtual const Map::Plot* GetTargetPlot(const Manager&, const Node&) const;
    virtual std::int32_t GetTimeToComplete(const Manager&) const;
    virtual bool CheckInsert(Manager&, Request&) const;
    virtual bool CanBeInterrupted() const;
    virtual bool CheckAutoStart(Manager&, const Node&, StartData&) const;
    virtual bool CanStart(const Manager&, const Operation&, std::optional<PlotCoord> plot,
                          bool visible_only) const;
    // Local adapter for handlers that ignore the optional output.
    virtual bool CanStart(const Manager& actor, const Operation& order, std::optional<PlotCoord> plot,
                          bool visible_only, unit_operations::Results*) const {
        return CanStart(actor, order, plot, visible_only);
    }
    virtual void Start(Manager&, const Node&, StartData&) const;
    virtual bool Update(Manager&, const Node&, ProcessingData&) const;
    virtual bool CheckComplete(Manager&, const Node&, ProcessingData&) const;
    virtual bool TimerComplete(Manager&, const Node&, ProcessingData&) const;
    virtual std::int32_t CalculateTimer(const Manager&, const Node&, std::int32_t base,
                                        std::int32_t steps) const;
    virtual bool Deactivate(Manager&, const Node&) const;
private:
    std::int32_t runtime_id = -1;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Unit::Operations::BaseHandler
public:
    // XP2 declaration 0x2d95600
    BaseHandler();
    // No separate body
    BaseHandler(uint);
    // XP2 declaration 0x2d95620
    // XP2 declaration 0x2d96880
    virtual ~BaseHandler();  // virtual slot 0
    // XP2 declaration 0x2d95d10
    virtual GameCore::SharedParameters::Instance * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 17
    // XP2 declaration 0x2d95d20
    virtual const GameCore::SharedParameters::Instance * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 18
    // XP2 declaration 0x2d96840
    virtual Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;  // virtual slot 20
    // XP2 declaration 0x2d96860
    virtual Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;  // virtual slot 21
#endif // XP2 scaffold
};

struct SkipTurn : BaseHandler {
    // Linux XP2 RVA 0x2dac8b0
    SkipTurn() : BaseHandler(GetOperationHash()) {}
    static std::unique_ptr<SkipTurn> Create();
    static bool Register(unit_operations::Registry&);
    static std::int32_t GetOperationType(const Context&);
    static Request MakeRequest(const Context&);
    static std::uint32_t GetOperationHash();
    bool CanStart(const Manager&, const Operation&, std::optional<PlotCoord>, bool) const override;
    void Start(Manager&, const Node&, StartData&) const override;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Unit::Operations::SkipTurn
public:
    // XP2 declaration 0x2daca60
    virtual ~SkipTurn();  // virtual slot 0
#endif // XP2 scaffold
};

struct MoveTo : BaseHandler {
protected:
    // The shore operation subclasses replace the native Move To hash.
    explicit MoveTo(std::uint32_t derived_hash) : BaseHandler(derived_hash) {}
public:
    static bool ChangeSelectionCycle(Manager&);
    // Linux XP2 RVA 0x2da42e0
    MoveTo() : BaseHandler(GetOperationHash()) {}
    static std::unique_ptr<MoveTo> Create();
    static bool Register(unit_operations::Registry&);
    static std::int32_t GetOperationType(const Context&);
    static bool MakeRequest(const unit_operations::Registry&, PlotCoord, Request&);
    std::shared_ptr<Parameters> MakeParameters() const override;
    static std::uint32_t GetOperationHash();
    static Request MakeRequest(const Context&, std::int32_t x, std::int32_t y, std::int32_t flags);
    const Map::Plot* GetTargetPlot(const Manager&, const Node&) const override;
    bool CanStart(const Manager&, const Operation&, std::optional<PlotCoord>, bool) const override;
    void Start(Manager&, const Node&, StartData&) const override;
    bool Update(Manager&, const Node&, ProcessingData&) const override;
    bool CheckComplete(Manager&, const Node&, ProcessingData&) const override;
    bool TimerComplete(Manager&, const Node&, ProcessingData&) const override;
    std::int32_t CalculateTimer(const Manager&, const Node&, std::int32_t base,
                                std::int32_t steps) const override;
    bool Deactivate(Manager&, const Node&) const override;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Unit::Operations::MoveTo
public:
    // XP2 declaration 0x2da4df0
    virtual ~MoveTo();  // virtual slot 0
    // XP2 declaration 0x2d9cb60  stock game-access
    virtual c6::skip_turn::MoveTo::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 17
    // XP2 declaration 0x2d9cb70  stock game-access
    virtual const c6::skip_turn::MoveTo::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 18
#endif // XP2 scaffold
};

// Diagnostics for the last branch taken. The native message returns void.
enum class Result { empty, missing_actor, missing_handler, insertion_vetoed, queued, started,
                    continued, busy, rejected_retained, rejected_removed };

// The actor lookup stays separate from the operation manager for undeliverable messages.
struct UnitOperation {
    std::uint32_t type;
    std::string_view name;
    std::int32_t owner = -1;
    std::int16_t component_type = 0;
    movement::Id unit = UINT32_MAX;
    Request request;
    InsertMode mode = InsertMode::use_request;

    UnitOperation();
    UnitOperation(std::int32_t player, movement::Id id, const Request& order, InsertMode insert)
        : UnitOperation() { Init(player, id, order, insert); }
    static std::string_view GetInstanceName();
    static std::unique_ptr<UnitOperation> CreateMessage();
    void Init(std::int32_t owner, movement::Id, const Request&, InsertMode);
    [[nodiscard]] bool GetUnreadiesTurn() const;
    Result Execute(const std::function<bool(std::int32_t)>& valid_owner,
                   const std::function<Manager*(std::int32_t, movement::Id)>& find) const;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Messages::UnitOperation
public:
    // XP2 declaration 0x28079d0
    // XP2 declaration 0x2d28d70
    virtual ~UnitOperation();  // virtual slot 0
protected:
    // XP2 declaration 0x2d28b30
    virtual void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;  // virtual slot 7
#endif // XP2 scaffold
};

struct Manager {
    movement::Unit& unit;
    Operations& operations;
    PathCache* cache;
    const Context& context;
    Effects& effects;
    FormationState* formation = nullptr;
    MoveServices* moves = nullptr;

    [[nodiscard]] const Map::Plot* GetTargetPlot() const;
    [[nodiscard]] const Node* GetNodeData(std::int32_t index) const;
    [[nodiscard]] std::vector<Node>& GetQueue();
    [[nodiscard]] const std::vector<Node>& GetQueue() const;

    // Shared placement query at this actor's layered location.
    [[nodiscard]] std::uint32_t FormationFriendlyCount() const;

    // Convenience entry points for a parameter-free Skip Turn.
    [[nodiscard]] bool HandlerCanStart() const;
    [[nodiscard]] bool CanStart(bool visible_only = false, bool supplied_plot = false) const;
    Result Execute();

    [[nodiscard]] bool CanCurrentOperationBeInterrupted(std::int32_t requested) const;
    [[nodiscard]] bool CanStart(const Operation&, std::optional<PlotCoord> plot = {},
                                bool visible_only = false, unit_operations::Results* = nullptr) const;
    Result Execute(const Request&, InsertMode = InsertMode::use_request);
    Result Add(const Request&, InsertMode = InsertMode::use_request);
    void GetPushNodeDefaults(Node&, bool has_unit = true) const;
    Result InsertAtEnd(const Node&, bool activate);
    Result Activate();
    void UpdateAutomation();
    [[nodiscard]] static bool IsFormationMemberReadyToMove(const Manager* member);
    [[nodiscard]] bool IsReadyToMove() const;
    [[nodiscard]] bool HasAdjacentMove() const;
    [[nodiscard]] bool CanCyclePast() const;
    void Start(StartData&);
    void Continue(ProcessingData&);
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
    void Send(Event event);

private:
    [[nodiscard]] const BaseHandler* FindHandler(std::int32_t id) const;
    [[nodiscard]] const BaseHandler& FrontHandler() const;
    [[nodiscard]] std::optional<PlotCoord> CurrentPlot() const;
    void CheckQueue() const;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Unit::Operations::Manager
public:
    // XP2 declaration 0x2da2e10  stock constructor
    Manager();
    // XP2 declaration 0x2da3230
    // XP2 declaration 0x2da3260
    virtual ~Manager();  // virtual slot 0
    // XP2 declaration 0x2da1260  stock game-access
    static const GameCore::Unit::Operations::Manager & Get();
    // XP2 declaration 0x2da1280  stock game-access
    static GameCore::Unit::Operations::Manager & Edit();
    // XP2 declaration 0x2da12a0
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x2da1320
    static GameCore::Unit::Operations::Manager * CreateComponent();
    // XP2 declaration 0x2da16b0
    virtual const char * GetHandlerName(GameCore::UnitOperationTypes eOperation) const;  // virtual slot 22
    // XP2 declaration 0x2da2d40
    virtual Localization::String GetOperationConfirmationText(GameCore::UnitOperationTypes eOperation, GameCore::Unit::Instance * pkUnit) const;  // virtual slot 36
    // XP2 declaration 0x2da2da0
    virtual Localization::String GetOperationDetailText(GameCore::UnitOperationTypes eOperation, GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;  // virtual slot 37
#endif // XP2 scaffold
};

// The search owns the linked working nodes until CopyPath has read them.
struct SearchResult {
    bool found;
    const movement::PathNode* last;
};

struct Child {
    std::uint32_t type;
    movement::Id id;
};

// Operation-side bindings for Unit::Placement::Set.
// Subscribers must operate on the live objects and keep their identities valid.
struct PlacementEffects {
    std::function<void(Manager&, PlotCoord)> remove, add, report_move, update_sight,
        improvement_moved;
    std::function<void(Manager&, PlotCoord, PlotCoord)> aftermath;
    std::function<std::vector<std::int32_t>(PlotCoord)> fortification_grants;
    visibility::Discovery* discovery = nullptr;
    improvement_entry::Rules* entry = nullptr;
    unit_sight::Manager* unit_sight = nullptr;
    // Bind the live roster to share map membership, sight, city and rule listeners.
    initialization::StartingGrants* grants = nullptr;
    // Standalone managers can supply the local visibility state and typed reports.
    std::function<std::int32_t(const Manager&, PlotCoord, bool arriving)> visibility_state{};
    std::function<void(Manager&, const initialization::PlacementReport&)> report{};
    std::function<void(Manager&, bool embarked, bool was_placed)> embark_changed{};
};

// Occupants for the formation's layer at the entered plot, in map order.
// A null slot represents a component ID with no live unit.
struct CaptureServices {
    std::function<const std::vector<Manager*>&(PlotCoord)> occupants;
    std::function<bool(std::int32_t, std::int32_t)> at_war;
    std::function<std::int32_t(Manager&, Manager&, PlotCoord)> try_capture;
    std::function<void(Manager&, bool, std::int32_t)> kill;
    std::function<void(Manager&, Manager&, std::uint32_t, PlotCoord)> notify;
    std::function<std::int32_t(const Manager&)> religious_strength, religion;
    std::function<void(std::int32_t, std::int32_t, PlotCoord, std::int32_t, bool)> impact;
};

// Services are owner-specific. Each reached query or effect must be supplied.
struct MoveServices {
    movement::Player& player;
    movement::Reporter& reports;
    movement::UnitPlacement validate{};
    movement::TwoLayer* finder = nullptr;
    std::int32_t tribe = -1;
    std::function<movement::Step(PlotCoord, PlotCoord)> edge{};
    std::function<bool(PlotCoord, PlotCoord, PlotCoord)> slowed_by_zoc{};
    std::function<void(Manager&)> remove_unit{}, create_formation{};
    std::function<bool(PlotCoord)> water{}, in_zoc{}, best_defender{}, enemy_city{};
    std::function<std::uint32_t(const Manager&)> friendly_count{};
    std::function<bool(const Manager&, const Map::Plot&)> test_target_attack{};
    std::function<bool(const Manager&, PlotCoord)> test_attack{}, enemy_at{};
    std::function<void(Manager&, PlotCoord, bool&)> attack{};
    std::function<std::int32_t(Manager&, PlotCoord)> tutorial{};
    CaptureServices captures{};
    std::function<std::vector<Child>(const Manager&)> children{};
    std::function<void(Manager&, PlotCoord, PlotCoord, bool)> rebase_unit{};
    // Optional override for a specialized placement adapter.
    std::function<std::int32_t(Manager&, PlotCoord, std::uint32_t, std::uint32_t)> placement{};
    PlacementEffects ordinary{};
    std::function<std::uint32_t(const Manager&)> formation_friendly_count{};

    const movement::Placement* placement_rules = nullptr;
    // Install a common borrowed placement world for the finder and this manager.
    void BindPlacement(const movement::Placement&);
};

struct MoveExecution {
    explicit MoveExecution(const Manager&);
    [[nodiscard]] SearchResult GeneratePathTo(PlotCoord, std::uint32_t flags, bool reuse) const;
    [[nodiscard]] static std::int32_t GetPathTurns(const movement::PathNode*);
    bool GeneratePath(PathCache* output, PlotCoord, std::uint32_t flags, bool reuse,
                      std::int32_t* turns) const;
    bool GeneratePath(PlotCoord, std::uint32_t flags, bool reuse = false,
                      std::int32_t* turns = nullptr);
    void AddPathMetaData(PathCache* output = nullptr) const;
    bool UpdatePathCache(PlotCoord, std::uint32_t flags);
    // Const overloads leave the formation operation cache alone.
    std::int32_t TestMoveTo(PathCache* output, PlotCoord, std::uint32_t flags) const;
    std::int32_t TestMoveTo(PlotCoord, std::uint32_t flags) const;
    std::int32_t TestMoveTo(const Map::Plot*, std::uint32_t flags);
    std::int32_t TestMoveTo(PlotCoord, std::uint32_t flags);
    std::int32_t MoveTo(PlotCoord, std::uint32_t flags);
    std::int32_t SetUnit(Manager&, PlotCoord, std::uint32_t options, std::uint32_t validate);
    std::int32_t SetFormation(PlotCoord, std::uint32_t options, std::uint32_t validate);
    bool MoveChildren(PlotCoord from, PlotCoord to, bool complete);
    [[nodiscard]] bool IsInZOC() const;

private:
    MoveServices& world;
    FormationState& group;
    PathCache& cache;
    const Context& context;
    movement::Id id;

    void ResolveCaptures(PlotCoord entered, PlotCoord target);
    [[nodiscard]] std::uint32_t SearchFlags(std::uint32_t flags) const;
    [[nodiscard]] std::int32_t Valid(PlotCoord, std::uint32_t options) const;
};

}  // namespace c6::skip_turn

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Unit::CInstance
namespace GameCore::Unit {
class CInstance : public GameCore::Unit::IInstance {
public:
    // XP2 declaration 0x2c12ad0
    // XP2 declaration 0x2c12b40
    virtual ~CInstance();  // virtual slot 0
    // No separate body
    virtual const char * GetName() const = 0;  // virtual slot 6
protected:
    FAutoVariable<GameCore::UnitAutomateTypes, GameCore::Unit::CInstance> m_eAutomation;  // offset 0x268
    FAutoVariable<GameCore::UnitActivityTypes, GameCore::Unit::CInstance> m_eActivity;  // offset 0x280
    FAutoVariable<GameCore::DomainTypes, GameCore::Unit::CInstance> m_eDomain;  // offset 0x298
    FAutoVariable<bool, GameCore::Unit::CInstance> m_bEmbarked;  // offset 0x2b0
    FAutoVariable<bool, GameCore::Unit::CInstance> m_bImmobile;  // offset 0x2c8
    FAutoVariable<bool, GameCore::Unit::CInstance> m_bDelayedDeath;  // offset 0x2e0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>
namespace GameCore::Utilities {
class Queue<GameCore::Unit::Operations::Node, 4> {
private:
    /* template argument T = GameCore::Unit::Operations::Node */
    /* template argument InlineNodeCount = 4 */
public:
    // XP2 declaration 0x2c3eb40
    ~Queue();
    // XP2 declaration 0x2c3ec10
    GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4> & operator=(GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4> &&);
    // XP2 declaration 0x2da6a30
    Queue();
    // No separate body
    Queue(const GameCore::Unit::Operations::Node *, uint);
private:
    using NodeArray = Types::InlineVector<GameCore::Unit::Operations::Node, 4, Platform::c_eMPoolGameCore, 0>;
    using NodeArrayIterator = Types::Vector<GameCore::Unit::Operations::Node, Types::LinearAlloc::DefaultInline<GameCore::Unit::Operations::Node, 4, 51, 0> >::const_iterator;
public:
    // No separate body
    GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::NodeArrayIterator Find(const GameCore::Unit::Operations::Node &) const;
    // No separate body
    bool Contains(const GameCore::Unit::Operations::Node &) const;
    // No separate body
    const GameCore::Unit::Operations::Node * Back() const;
    // XP2 declaration 0x20e0720
    GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::NodeArrayIterator Begin() const;
    // XP2 declaration 0x20e0730
    GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::NodeArrayIterator End() const;
    // XP2 declaration 0x21a3a70
    void Clear();
    // No separate body
    void PopBack();
    // No separate body
    void RemoveByValue(const GameCore::Unit::Operations::Node &);
    // No separate body
    void Remove(const GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4> &);
    // No separate body
    void PushBack(const GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4> &);
    // No separate body
    void PushFront(const GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4> &);
    // No separate body
    void InsertAt(uint, const GameCore::Unit::Operations::Node &);
    // No separate body
    void RemoveAt(uint);
    // No separate body
    bool Swap(uint, uint);
    // No separate body
    bool Move(uint, uint);
    // No separate body
    bool operator==(const GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4> &) const;
    // No separate body
    bool operator!=(const GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4> &) const;
    // XP2 declaration 0x2da6ad0
    AutoVariableString toString() const;
protected:
    GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::NodeArray m_kNodes;  // offset 0x0
};
}
#endif // XP2 scaffold
