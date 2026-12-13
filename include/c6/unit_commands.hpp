#pragma once

#include "c6/espionage.hpp"
#include "c6/skip_turn.hpp"

#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <iosfwd>
#include <span>
#include <string_view>
#include <vector>

namespace c6 {
class Processor;
namespace initialization { struct GameSignals; }
struct ClanDispersal;
struct ClanEntry;
struct TurnUnit;
namespace unit_upgrade { struct Manager; }
namespace formation_commands { struct State; }
namespace dismissal_commands { struct State; }
namespace great_people { struct GreatActivation; }
namespace production_commands { struct World; }
namespace relocation_commands { struct State; }
namespace ranged_operations { struct World; struct Actor; }
namespace religious_actions { struct Rules; }
namespace trade_operations { struct World; }
struct PromoteUnit;
namespace combat { class HealthEffects; }
}

namespace c6::unit_commands {

using Hash = std::uint32_t;
using Int = std::int32_t;
inline constexpr Hash wake = 0x0bf458e5, cancel = 0x1fc9af6d, promote = 0xb4edd43f,
                      upgrade = 0xd34b69c0, disperse_clan = 0x25eb8706, raid_clan = 0xad4cd51e;
inline constexpr Hash priority_target = 0x940a6c81;
inline constexpr auto command_started = static_cast<skip_turn::EventType>(0xfc7db95e);

// Decoded scalar input and scalar/array output for the supported handlers.
struct Values {
    std::map<Hash, Int> scalars{};
    std::map<Hash, std::vector<Int>> arrays{};
    std::map<Hash, std::vector<NotificationTarget>> components{};
    std::map<Hash, std::vector<std::string_view>> strings{};
};

struct Codec;
struct Parameters {
    Int modifiers;
    Parameters();
    virtual ~Parameters() = default;
    virtual bool Read(const Values&) = 0;
    virtual void WritePayload(std::ostream&, const Codec&) const = 0;
    virtual void ReadPayload(std::istream&, const Codec&) = 0;
};

struct Command {
    Int runtime_id;
    std::shared_ptr<Parameters> parameters;
    Int flags;
    Command();
    Command(const Command&) = default;
    Command(Command&&) noexcept = default;
    // Linux XP2 RVA 0x213d710
    Command& operator=(const Command&) = default;
    // Linux XP2 RVA 0x263e0c0
    Command& operator=(Command&&) noexcept = default;

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::Command
public:
    // XP2 declaration 0x20216d0
    ~Command();
    // XP2 declaration 0x2140350
    Command(GameCore::Unit::Commands::Command &&);
    // XP2 declaration 0x21403f0
    Command(const GameCore::Unit::Commands::Command &);
    // No separate body
    Command(GameCore::UnitCommandTypes);
#endif // XP2 scaffold
};

struct Request : Command {
    bool from_user;
    Request();
    Request(const Request&) = default;
    Request(Request&&) noexcept = default;
    // Linux XP2 RVA 0x213d6e0
    Request& operator=(const Request&) = default;
    // Linux XP2 RVA 0x263d1a0
    Request& operator=(Request&&) noexcept = default;

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::Request
public:
    // XP2 declaration 0x2140310
    Request(GameCore::Unit::Commands::Request &&);
    // XP2 declaration 0x21403b0
    Request(const GameCore::Unit::Commands::Request &);
    // No separate body
    Request(GameCore::UnitCommandTypes);
#endif // XP2 scaffold
};

struct Actor;

struct AdjustUnitPromoteNoFinishMoves {
    bool enabled = false;
    bool Initialize(std::optional<bool> no_finish_moves);
    bool Apply(UnitExperience&) const;
    bool Remove(UnitExperience&) const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitPromoteNoFinishMoves
public:
    // XP2 declaration 0x2433570
    virtual ~AdjustUnitPromoteNoFinishMoves();  // virtual slot 0
    // XP2 declaration 0x24c5f50
    AdjustUnitPromoteNoFinishMoves();
    // XP2 declaration 0x235a840
    static const char * GetTypeName();
    // XP2 declaration 0x235a850
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct Promotions {
    UnitExperience& xp;
    combat::HealthEffects& health_effects;
    Int heal_amount;
    std::function<PromoteUnit*(Int owner)> find_notification{};
    std::function<void(Int)> level_changed{}, promotion_signal{};

    initialization::GameSignals* signals = nullptr;
    bool GetPromoteNoFinishMoves() const;
    void Promote(const Actor&, Int promotion);
};

// All references describe the same unit. Without a live processor the
// operations context supplies the resolved turn and player queries.
struct Actor {
    skip_turn::Manager& operations;
    initialization::StartingUnit& unit;
    Promotions* promotions = nullptr;
    const Processor* turns = nullptr;
    bool escaping_spy = false;
    unit_upgrade::Manager* upgrades = nullptr;
};

struct BaseHandler {
    explicit BaseHandler(Hash type) : hash(type) {}
    virtual ~BaseHandler() = default;
    const Hash hash;
    Int runtime_id = -1;
    Hash GetHash() const;
    void Register(Int id);
    virtual bool CanStart(const Actor&, const Command&, bool preview, Values*) = 0;
    virtual bool GetResults(const Actor&, const Command&, bool preview, Values*);
    virtual void Start(Actor&, const Command&);
    virtual bool MakeRequest(const Values&, Request&) const;
    virtual std::shared_ptr<Parameters> MakeParameters() const;

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::BaseHandler
public:
    // XP2 declaration 0x2d7d0c0
    BaseHandler();
    // No separate body
    BaseHandler(uint);
    // XP2 declaration 0x2d7d1c0
    // XP2 declaration 0x2d7e940
    virtual ~BaseHandler();  // virtual slot 0
    // No separate body
    virtual bool CanStart(const GameCore::Unit::Instance *, const GameCore::Unit::Commands::Command &, bool, GameCore::Unit::Commands::ResultsType *) = 0;  // virtual slot 3
    // XP2 declaration 0x2d7e880
    virtual Localization::String GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const;  // virtual slot 8
#endif // XP2 scaffold
};

struct Manager {
    // Loaded UnitCommands entries indexed by type hash. Absent definitions
    // remain registered, but cannot hold cycling.
    std::map<Hash, bool> hold_cycling{};
    // Optional factory for external commands. The second argument marks
    // an expansion-specific replacement or addition.
    std::function<std::unique_ptr<BaseHandler>(Hash, bool)> factory{};

    ClanDispersal* clans = nullptr;
    // Bind before Initialize. Each object must outlive registered handlers.
    struct Worlds {
        dismissal_commands::State* dismissal = nullptr;
        formation_commands::State* formation = nullptr;
        great_people::GreatActivation* great_people = nullptr;
        production_commands::World* production = nullptr;
        relocation_commands::State* relocation = nullptr;
        religious_actions::Rules* religious = nullptr;
        trade_operations::World* trade = nullptr;
        ranged_operations::World* ranged = nullptr;
    } worlds;

    void Initialize();
    void Uninitialize();
    void RegisterCommands();
    void Bind(ClanEntry&, std::function<Actor(TurnUnit&)> resolve);
    void RegisterUpgrade();
    void RegisterXP2Upgrade();
    void RegisterRaidClan();
    void RegisterDisperseClan();
    void UnregisterCommands();
    void Register(std::unique_ptr<BaseHandler>);
    BaseHandler* GetHandler(Int);
    const BaseHandler* GetHandler(Int) const;
    Int GetHandlerIDFromHash(Hash) const;
    BaseHandler* GetHandlerFromHash(Hash);
    const BaseHandler* GetHandlerFromHash(Hash) const;
    bool MakeRequest(Hash, const Values&, Request&) const;
    bool MakeParameters(Request&) const;
    bool CanStart(const Actor&, const Command&, bool preview = false, Values* = nullptr);
    bool GetResults(const Actor&, const Command&, bool preview = false, Values* = nullptr);
    void Start(Actor&, const Request&);
    void Execute(Actor&, const Request&);
    bool HoldCycling(const Actor&);

private:
    std::vector<std::unique_ptr<BaseHandler>> handlers{};
    std::map<Hash, Int> ids{};
    bool RegisterBound(Hash, bool expansion);
    void RegisterExternal(Hash, bool expansion = false);

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::Manager
public:
    // XP2 declaration 0x2d7bfb0  stock constructor
    Manager();
    // XP2 declaration 0x2d8b3c0  stock game-access
    static const GameCore::Unit::Commands::Manager & Get();
    // XP2 declaration 0x2d8b3e0  stock game-access
    static GameCore::Unit::Commands::Manager & Edit();
    // XP2 declaration 0x2d8b400
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x2d8b480
    static GameCore::Unit::Commands::Manager * CreateComponent();
    // XP2 declaration 0x2d8b510
    // XP2 declaration 0x2d8b570
    virtual ~Manager();  // virtual slot 0
    // XP2 declaration 0x2d8b5d0
    virtual void Reset();  // virtual slot 4
    // XP2 declaration 0x2d8b5e0
    virtual void RegisterCommands();  // virtual slot 22
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::XP2::Unit::Commands::Manager
public:
    // XP2 declaration 0x2d7c030
    virtual ~Manager();  // virtual slot 0
    // XP2 declaration 0x2d7be40
    static GameCore::XP2::Unit::Commands::Manager * CreateComponent();
    // XP2 declaration 0x2d7beb0
    Manager();
#endif // XP2 scaffold
};

struct Upgrade : BaseHandler {
    struct Location final : Parameters {
        PlotCoord target{-9999, -9999};
        void SetAsLocation(PlotCoord);
        bool Read(const Values&) override;
        void WritePayload(std::ostream&, const Codec&) const override;
        void ReadPayload(std::istream&, const Codec&) override;
    };
    Upgrade();
    static std::unique_ptr<Upgrade> Create();
    static Int GetCommandType(const Manager&);
    static Location& EditParameters(const std::shared_ptr<Parameters>&);
    static bool MakeRequests(const Manager&, PlotCoord location, Request&);
    std::shared_ptr<Parameters> MakeParameters() const override;
    bool CanStart(const Actor&, const Command&, bool, Values*) override;
    void Start(Actor&, const Command&) override;

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::Upgrade
public:
    // XP2 declaration 0x2d92040
    virtual ~Upgrade();  // virtual slot 0
    // No separate body
    static const c6::unit_commands::Upgrade::ClassParameters * GetParameters(const GameCore::SharedParameters::InstanceRef);
#endif // XP2 scaffold
};

struct PriorityTarget final : BaseHandler {
    using Location = Upgrade::Location;
    ranged_operations::World* world;
    explicit PriorityTarget(ranged_operations::World*);
    static std::unique_ptr<PriorityTarget> Create(ranged_operations::World*);
    static void Register(Manager&);
    static Request MakeRequest(const Manager&);
    using BaseHandler::MakeRequest;
    static const Location* GetParameters(const std::shared_ptr<Parameters>&);
    std::shared_ptr<Parameters> MakeParameters() const override;
    struct Targets {
        std::vector<Int> plots{}, types{};
        bool any = false;
    };
    void VisitNeighbor(const ranged_operations::Actor&, PlotCoord origin, Int range, const Map::Plot&,
                       Targets&) const;
    bool CanStart(const Actor&, const Command&, bool preview, Values*) override;
    void Start(Actor&, const Command&) override;

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::PriorityTarget
public:
    // XP2 declaration 0x2d8f3e0
    virtual ~PriorityTarget();  // virtual slot 0
    // No separate body
    static c6::unit_commands::PriorityTarget::ClassParameters * EditParameters(GameCore::SharedParameters::InstanceRef);
#endif // XP2 scaffold
};

struct XP2Upgrade final : Upgrade {
    XP2Upgrade();
    static std::unique_ptr<XP2Upgrade> Create();
    void Start(Actor&, const Command&) override;

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::XP2::Upgrade
// Native base: public GameCore::Unit::Commands::Upgrade
public:
    // XP2 declaration 0x2d94a70
    virtual ~XP2Upgrade();  // virtual slot 0
#endif // XP2 scaffold
};

struct RaidClan final : BaseHandler {
    ClanDispersal& clans;
    Int camp;
    explicit RaidClan(ClanDispersal&);
    static std::unique_ptr<RaidClan> Create(ClanDispersal&);
    bool CanStart(const Actor&, const Command&, bool, Values*) override;
    void Start(Actor&, const Command&) override;

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::RaidClan
// Native base: public GameCore::Unit::Commands::BaseHandler
// Native 0x10: GameCore::ImprovementTypes m_eBarbCampImprovement;
public:
    // XP2 declaration 0x2d90c90
    virtual ~RaidClan();  // virtual slot 0
    // XP2 declaration 0x2d90b00
    virtual Localization::String GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const;  // virtual slot 8
#endif // XP2 scaffold
};

struct DisperseClan final : BaseHandler {
    ClanDispersal& clans;
    Int camp, xp;
    explicit DisperseClan(ClanDispersal&);
    static std::unique_ptr<DisperseClan> Create(ClanDispersal&);
    bool CanStart(const Actor&, const Command&, bool, Values*) override;
    void Start(Actor&, const Command&) override;

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::DisperseClan
// Native base: public GameCore::Unit::Commands::BaseHandler
// Native 0x10: uint m_uiXPReward;
// Native 0x14: GameCore::ImprovementTypes m_eBarbCampImprovement;
public:
    // XP2 declaration 0x2d80110
    virtual ~DisperseClan();  // virtual slot 0
    // XP2 declaration 0x2d80040
    virtual Localization::String GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const;  // virtual slot 8
#endif // XP2 scaffold
};

struct Wake final : BaseHandler {
    Wake();
    bool CanStart(const Actor&, const Command&, bool, Values*) override;
    void Start(Actor&, const Command&) override;

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::Wake
public:
    // XP2 declaration 0x2d921f0
    virtual ~Wake();  // virtual slot 0
    // XP2 declaration 0x2d92060
    static void Register();
    // XP2 declaration 0x2d920e0
    static GameCore::Unit::Commands::Wake * Create();
#endif // XP2 scaffold
};

struct Cancel final : BaseHandler {
    Cancel();
    bool CanStart(const Actor&, const Command&, bool, Values*) override;
    void Start(Actor&, const Command&) override;
    static Request MakeRequest(const Manager&);
    using BaseHandler::MakeRequest;

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::Cancel
public:
    // XP2 declaration 0x2d7f110
    virtual ~Cancel();  // virtual slot 0
    // XP2 declaration 0x2d7ef70
    static void Register();
    // XP2 declaration 0x2d7eff0
    static GameCore::Unit::Commands::Cancel * Create();
#endif // XP2 scaffold
};

struct Promote final : BaseHandler {
    struct ClassParameters final : Parameters {
        Int promotion;
        ClassParameters();
        bool Read(const Values&) override;
        void WritePayload(std::ostream&, const Codec&) const override;
        void ReadPayload(std::istream&, const Codec&) override;

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::Promote::ClassParameters
// Native base: public GameCore::SharedParameters::Instance
// Native 0xc: GameCore::UnitPromotionTypes ePromotion;
public:
    // XP2 declaration 0x2d90210
    virtual ~ClassParameters();  // virtual slot 0
#endif // XP2 scaffold
    };
    Promote();
    std::shared_ptr<Parameters> MakeParameters() const override;
    static Int GetCommandType(const Manager&);
    static bool MakeRequests(const Manager&, Int promotion, Request&);
    bool CanStart(const Actor&, const Command&, bool, Values*) override;
    bool GetResults(const Actor&, const Command&, bool, Values*) override;
    void Start(Actor&, const Command&) override;

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::Promote
public:
    // XP2 declaration 0x2d90230
    virtual ~Promote();  // virtual slot 0
    // XP2 declaration 0x2d8f910
    static void Register();
    // XP2 declaration 0x2d8f990
    static GameCore::Unit::Commands::Promote * Create();
    // XP2 declaration 0x2d90170
    static c6::unit_commands::Promote::ClassParameters * EditParameters(GameCore::SharedParameters::InstanceRef pkParameters);
    // XP2 declaration 0x2d900c0  stock game-access
    static const c6::unit_commands::Promote::ClassParameters * GetParameters(const GameCore::SharedParameters::InstanceRef pkParameters);
#endif // XP2 scaffold
};

struct Cache;
struct UnitCommand {
    Hash type;
    std::string_view name;
    Int owner = -1;
    movement::Id unit = UINT32_MAX;
    std::int16_t component_type = 0;
    Request request{};

    UnitCommand();
    static std::string_view GetInstanceName();
    static std::unique_ptr<UnitCommand> CreateMessage();
    void Init(Int, movement::Id, const Request&);
    [[nodiscard]] bool GetUnreadiesTurn() const;
    void Execute(const Cache&) const;

#if 0 // XP2 scaffold
// GameCore::Messages::UnitCommand
public:
    // XP2 declaration 0x2807a00
    // XP2 declaration 0x2d287e0
    virtual ~UnitCommand();  // virtual slot 0
protected:
    // XP2 declaration 0x2d28770
    virtual void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;  // virtual slot 7
#endif // XP2 scaffold
};

struct Cache {
    Manager& registry;
    std::function<Actor*(Int, movement::Id)> find;
    std::function<bool(Int)> cached_turn_active, live_turn_active;
    std::function<void(const UnitCommand&)> broadcast;
    // Optional engine read lock around CanStartCommand.
    std::function<void(bool)> lock{};

    bool CanStartCommand(Int owner, movement::Id, Hash, const Values&, bool preview, Values* results) const;
    bool GetCommandResults(Int owner, movement::Id, Hash, const Values&, bool preview, Values* results) const;
    void RequestCommand(Int owner, movement::Id, Hash, const Values&) const;
    void RequestCommandImmediate(Int owner, movement::Id, Hash, const Values&) const;

#if 0 // XP2 scaffold
// GameCore::Cache::Unit::Manager
public:
    // XP2 declaration 0x2805fd0
    static const GameCore::Cache::Unit::Instance * GetUnit(const GameCore::Player::ComponentID & kUnitID);
    // XP2 declaration 0x2806470
    static Localization::String GetCommandHelpText(GameCore::Unit::Commands::Types::TypeHash eCommand, GameCore::PlayerTypes ePlayer, GameCore::Cache::Unit::Instance * pkUnit);
    // XP2 declaration 0x2806730
    static void GetUnitAbilitySummaries(GameCore::UnitAbilityTypes eAbilityType, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & OutAbilitySummaries);
    // XP2 declaration 0x28068c0
    static const char * GetTypeName(GameCore::UnitTypes eType);
    // XP2 declaration 0x28068d0
    static int GetQueuedDestination(const GameCore::Player::ComponentID & kUnit);
    // XP2 declaration 0x28069e0
    static bool GetMoveToPath(const GameCore::Player::ComponentID & kUnit, uint nEndPlotID, GameCore::Cache::Unit::MovementNodeArray & movementNodes, GameCore::Cache::Unit::MovementObstacles & obstacles);
    // XP2 declaration 0x2806ee0
    static bool GetReachableZonesOfControl(const GameCore::Player::ComponentID & kUnit, GameCore::Cache::Unit::PlotList & hexList, bool bOnlyVisible);
    // XP2 declaration 0x2807220
    static bool GetReachableMovement(const GameCore::Player::ComponentID & kUnit, int iTurns, GameCore::Cache::Unit::PlotListWithTurns & hexList);
    // XP2 declaration 0x28073b0
    static bool GetReachableTargets(const GameCore::Player::ComponentID & kUnit, int iTurns, GameCore::Cache::Unit::PlotListWithTurns & hexList, const GameCore::Cache::Unit::CombatTypesArray * pkExcludeCombatTypes, const GameCore::Cache::Unit::CombatTypesArray * pkIncludeCombatTypes);
    // XP2 declaration 0x2807680
    static GameCore::FixedPoint GetResultProbability(GameCore::Rules::EspionageResultTypes eResult, GameCore::UnitOperationTypes eOperation, GameCore::Cache::Unit::Instance * pkUnit, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2807700
    static int GetTimeToComplete(GameCore::UnitOperationTypes eOperation, GameCore::Cache::Unit::Instance * pkUnit);
    // XP2 declaration 0x2807760
    static Localization::String GetOperationConfirmationText(GameCore::UnitOperationTypes eOperation, GameCore::Cache::Unit::Instance * pkUnit);
    // XP2 declaration 0x28077d0
    static Localization::String GetOperationDetailText(GameCore::UnitOperationTypes eOperation, GameCore::Cache::Unit::Instance * pkUnit, const GameCore::Cache::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2807890
    static int GetTravelTime(GameCore::Cache::Unit::Instance * pkUnit, GameCore::Cache::City::Instance * pkCity);
    // XP2 declaration 0x2807920
    static int GetEstablishInCityTime(GameCore::Cache::Unit::Instance * pkUnit, GameCore::Cache::City::Instance * pkCity);
#endif // XP2 scaffold
};

struct UnitCommands {
    const Cache& cache;
    bool CanStart(Int, movement::Id, Hash, const Values&, bool preview, Values* results) const;
    void Request(Int, movement::Id, Hash, const Values&) const;

#if 0 // XP2 scaffold
// GameCore::Exports::UnitCommands
public:
    // XP2 declaration 0x2c93e00
    UnitCommands();
    // XP2 declaration 0x2c93e20
    ~UnitCommands();
    // XP2 declaration 0x2c93e30
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
protected:
    // XP2 declaration 0x2c93e90
    virtual void Destroy();  // virtual slot 1
    // XP2 declaration 0x2c93f10
    unsigned int IncrementReference();
    // XP2 declaration 0x2c93f20
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c93de0
    static void operator delete(void * p);
    // XP2 declaration 0x2c93df0
    static void * operator new(size_t bytes);
#endif // XP2 scaffold
};

struct Codec {
    const Manager& registry;
    std::span<const Hash> promotions{};

    Hash IndexToHash(Int) const;
    Int HashToIndex(Hash) const;
    void WriteIndexToHash(std::ostream&, Int) const;
    void WritePromotion(std::ostream&, Int) const;
    Int ReadPromotion(std::istream&) const;
    void WritePromote(std::ostream&, const Promote::ClassParameters&) const;
    void ReadPromote(std::istream&, Promote::ClassParameters&) const;
    static void WriteUnitID(std::ostream&, const NotificationTarget&);
    static void ReadUnitID(std::istream&, NotificationTarget&);
    static void WriteUnit(std::ostream&, const NotificationTarget&, Int modifiers);
    static void ReadUnit(std::istream&, NotificationTarget&, Int& modifiers);
    static void WriteLocation(std::ostream&, PlotCoord, Int modifiers);
    static void ReadLocation(std::istream&, PlotCoord&, Int& modifiers);
    static void WriteType(std::ostream&, Int);
    static Int ReadType(std::istream&);
    std::ostream& WriteRequest(std::ostream&, const Request&) const;
    std::istream& ReadRequest(std::istream&, Request&) const;
    void PutInBufferBody(std::ostream&, const UnitCommand&) const;
    void SetFromBufferBody(std::istream&, UnitCommand&) const;
};

} // namespace c6::unit_commands
