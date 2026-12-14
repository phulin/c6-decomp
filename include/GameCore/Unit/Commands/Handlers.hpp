#pragma once

#include "Localization/String.hpp"

#include "XP2/Types.hpp"

#include "GameCore/Game/Components.hpp"

#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Unit/Operations/SkipTurn.hpp"

#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <iosfwd>
#include <span>
#include <string_view>
#include <vector>
#include <string>

namespace Simulation::UnitCommands { struct HeroCommands; }
namespace GameCore::Phase { class Processor; }
namespace GameCore::Game { struct Signals; }

namespace Simulation {

struct ClanDispersal;
struct ClanEntry;
struct TurnUnit;
}

namespace GameCore::Unit::Upgrade { struct Manager; }
namespace Simulation::FormationCommands { struct State; }
namespace Simulation::DismissalCommands { struct State; }
namespace Simulation::GreatPeople { struct GreatActivation; }
namespace Simulation::ProductionCommands { struct World; }
namespace Simulation::RelocationCommands { struct State; }
namespace GameCore::Combat { struct Manager; }
namespace Simulation::RangedOperations { struct Actor; }
namespace Simulation::ReligiousActions { struct Rules; }
namespace Simulation::TradeOperations { struct World; }
namespace GameCore::Reporting::Notification { struct PromoteUnit; }
namespace Simulation::Combat { class HealthEffects; }

namespace Simulation::UnitCommands {

using Hash = std::uint32_t;
using Int = std::int32_t;
inline constexpr Hash wake = 0x0bf458e5, cancel = 0x1fc9af6d, promote = 0xb4edd43f,
                      upgrade = 0xd34b69c0, disperse_clan = 0x25eb8706, raid_clan = 0xad4cd51e;
inline constexpr Hash priority_target = 0x940a6c81;
inline constexpr auto command_started = static_cast<SkipTurn::EventType>(0xfc7db95e);

// Decoded scalar input and scalar/array output for the supported handlers.
struct Values {
    std::map<Hash, Int> scalars{};
    std::map<Hash, std::vector<Int>> arrays{};
    std::map<Hash, std::vector<GameCore::Player::ComponentID>> components{};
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

}

namespace GameCore::Unit::Commands {

struct Command {
    Simulation::UnitCommands::Int runtime_id;
    std::shared_ptr<Simulation::UnitCommands::Parameters> parameters;
    Simulation::UnitCommands::Int flags;
    Command();
    Command(const Command&) = default;
    Command(Command&&) noexcept = default;
    // Linux XP2 RVA 0x213d710
    Command& operator=(const Command&) = default;
    // Linux XP2 RVA 0x263e0c0
    Command& operator=(Command&&) noexcept = default;

public:
    // XP2 declaration 0x20216d0
    void Destruct();
    // XP2 declaration 0x2140350
    static void Construct(GameCore::Unit::Commands::Command &&);
    // XP2 declaration 0x21403f0
    static void Construct(const GameCore::Unit::Commands::Command &);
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

public:
    // XP2 declaration 0x2140310
    static void Construct(GameCore::Unit::Commands::Request &&);
    // XP2 declaration 0x21403b0
    static void Construct(const GameCore::Unit::Commands::Request &);
};

} // namespace GameCore::Unit::Commands

namespace Simulation::UnitCommands {

struct Actor;

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2433570
struct AdjustUnitPromoteNoFinishMoves {
    bool enabled = false;
    bool Initialize(std::optional<bool> no_finish_moves);
    bool Apply(GameCore::Unit::Experience&) const;
    bool Remove(GameCore::Unit::Experience&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24c5f50
    static void Construct();
};

} // namespace GameEffects::Effects

namespace Simulation::UnitCommands {

// Resolve the operation queue, turn and movement state for an AI upgrade or dismissal.
bool TryUpgradeCommand(GameCore::Unit::Upgrade::Manager&, GameCore::Unit::Instance&,
                       const GameCore::Unit::Commands::Request&);

struct Promotions {
    GameCore::Unit::Experience& xp;
    Combat::HealthEffects& health_effects;
    Int heal_amount;
    std::function<GameCore::Reporting::Notification::PromoteUnit*(Int owner)> find_notification{};
    std::function<void(Int)> level_changed{}, promotion_signal{};

    GameCore::Game::Signals* signals = nullptr;
    bool GetPromoteNoFinishMoves() const;
    void Promote(const Actor&, Int promotion);
};

// All references describe the same unit. Without a live processor the
// operations context supplies the resolved turn and player queries.
struct Actor {
    GameCore::Unit::Operations::Manager& operations;
    GameCore::Unit::Instance& unit;
    Promotions* promotions = nullptr;
    const GameCore::Phase::Processor* turns = nullptr;
    bool escaping_spy = false;
    GameCore::Unit::Upgrade::Manager* upgrades = nullptr;
};

}

namespace GameCore::Unit::Commands {

struct BaseHandler {
    explicit BaseHandler(Simulation::UnitCommands::Hash type) : hash(type) {}
    virtual ~BaseHandler();
    const Simulation::UnitCommands::Hash hash;
    Simulation::UnitCommands::Int runtime_id = -1;
    Simulation::UnitCommands::Hash GetHash() const;
    void Register(Simulation::UnitCommands::Int id);
    virtual bool CanStart(const Simulation::UnitCommands::Actor&, const Command&, bool preview, Simulation::UnitCommands::Values*) = 0;
    virtual bool GetResults(const Simulation::UnitCommands::Actor&, const Command&, bool preview, Simulation::UnitCommands::Values*);
    virtual void Start(Simulation::UnitCommands::Actor&, const Command&);
    virtual bool MakeRequest(const Simulation::UnitCommands::Values&, Request&) const;
    virtual std::shared_ptr<Simulation::UnitCommands::Parameters> MakeParameters() const;

public:
    // XP2 declaration 0x2d7d0c0
    static void Construct();
    // XP2 declaration 0x2d7e880
    // DWARF: virtual Localization::String GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const;
    Localization::String GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const;
};

} // namespace GameCore::Unit::Commands

namespace GameCore::XP2::Unit::Commands {

struct Manager : public Simulation::Components::Component {
    static const Manager* Get(const Simulation::Components::Game&);
    static Manager* Edit(Simulation::Components::Game&);
    Manager();
    void Reset();

    // Loaded UnitCommands entries indexed by type hash. Absent definitions
    // remain registered, but cannot hold cycling.
    std::map<Simulation::UnitCommands::Hash, bool> hold_cycling{};
    // Optional factory for external commands. The second argument marks
    // an expansion-specific replacement or addition.
    std::function<std::unique_ptr<GameCore::Unit::Commands::BaseHandler>(Simulation::UnitCommands::Hash, bool)> factory{};

    Simulation::ClanDispersal* clans = nullptr;
    // Bind before Initialize. Each object must outlive registered handlers.
    struct Worlds {
        Simulation::DismissalCommands::State* dismissal = nullptr;
        Simulation::FormationCommands::State* formation = nullptr;
        Simulation::GreatPeople::GreatActivation* great_people = nullptr;
        Simulation::ProductionCommands::World* production = nullptr;
        Simulation::RelocationCommands::State* relocation = nullptr;
        Simulation::ReligiousActions::Rules* religious = nullptr;
        Simulation::TradeOperations::World* trade = nullptr;
        GameCore::Combat::Manager* ranged = nullptr;
        Simulation::UnitCommands::HeroCommands* heroes = nullptr;
    } worlds;

    void Initialize() override;
    void Uninitialize() override;
    void RegisterCommands();
    void Bind(Simulation::ClanEntry&, std::function<Simulation::UnitCommands::Actor(Simulation::TurnUnit&)> resolve);
    void RegisterUpgrade();
    void RegisterXP2Upgrade();
    void RegisterRaidClan();
    void RegisterDisperseClan();
    void UnregisterCommands();
    void Register(std::unique_ptr<GameCore::Unit::Commands::BaseHandler>);
    GameCore::Unit::Commands::BaseHandler* GetHandler(Simulation::UnitCommands::Int);
    const GameCore::Unit::Commands::BaseHandler* GetHandler(Simulation::UnitCommands::Int) const;
    Simulation::UnitCommands::Int GetHandlerIDFromHash(Simulation::UnitCommands::Hash) const;
    GameCore::Unit::Commands::BaseHandler* GetHandlerFromHash(Simulation::UnitCommands::Hash);
    const GameCore::Unit::Commands::BaseHandler* GetHandlerFromHash(Simulation::UnitCommands::Hash) const;
    bool MakeRequest(Simulation::UnitCommands::Hash, const Simulation::UnitCommands::Values&, GameCore::Unit::Commands::Request&) const;
    bool MakeParameters(GameCore::Unit::Commands::Request&) const;
    bool CanStart(const Simulation::UnitCommands::Actor&, const GameCore::Unit::Commands::Command&, bool preview = false, Simulation::UnitCommands::Values* = nullptr);
    bool GetResults(const Simulation::UnitCommands::Actor&, const GameCore::Unit::Commands::Command&, bool preview = false, Simulation::UnitCommands::Values* = nullptr);
    void Start(Simulation::UnitCommands::Actor&, const GameCore::Unit::Commands::Request&);
    void Execute(Simulation::UnitCommands::Actor&, const GameCore::Unit::Commands::Request&);
    bool HoldCycling(const Simulation::UnitCommands::Actor&);

private:
    std::vector<std::unique_ptr<GameCore::Unit::Commands::BaseHandler>> handlers{};
    std::map<Simulation::UnitCommands::Hash, Simulation::UnitCommands::Int> ids{};
    bool RegisterBound(Simulation::UnitCommands::Hash, bool expansion);
    void RegisterExternal(Simulation::UnitCommands::Hash, bool expansion = false);

public:
    // XP2 declaration 0x2d7be40
    static GameCore::XP2::Unit::Commands::Manager * CreateComponent();
    // XP2 declaration 0x2d7beb0
    static void Construct();
    // XP2 declaration 0x2d7c030
    void Destruct();
};

} // namespace GameCore::XP2::Unit::Commands

namespace GameCore::Unit::Commands {

struct Upgrade : BaseHandler {
    struct Location final : Simulation::UnitCommands::Parameters {
        Simulation::PlotCoord target{-9999, -9999};
        void SetAsLocation(Simulation::PlotCoord);
        bool Read(const Simulation::UnitCommands::Values&) override;
        void WritePayload(std::ostream&, const Simulation::UnitCommands::Codec&) const override;
        void ReadPayload(std::istream&, const Simulation::UnitCommands::Codec&) override;
    };
    Upgrade();
    static std::unique_ptr<Upgrade> Create();
    static Simulation::UnitCommands::Int GetCommandType(const GameCore::XP2::Unit::Commands::Manager&);
    static Location& EditParameters(const std::shared_ptr<Simulation::UnitCommands::Parameters>&);
    static bool MakeRequests(const GameCore::XP2::Unit::Commands::Manager&, Simulation::PlotCoord location, Request&);
    std::shared_ptr<Simulation::UnitCommands::Parameters> MakeParameters() const override;
    bool CanStart(const Simulation::UnitCommands::Actor&, const Command&, bool, Simulation::UnitCommands::Values*) override;
    void Start(Simulation::UnitCommands::Actor&, const Command&) override;

public:
    ~Upgrade() override;
};

struct PriorityTarget final : BaseHandler {
    using Location = Upgrade::Location;
    GameCore::Combat::Manager* world;
    explicit PriorityTarget(GameCore::Combat::Manager*);
    static std::unique_ptr<PriorityTarget> Create(GameCore::Combat::Manager*);
    static void Register(GameCore::XP2::Unit::Commands::Manager&);
    static Request MakeRequest(const GameCore::XP2::Unit::Commands::Manager&);
    using BaseHandler::MakeRequest;
    static const Location* GetParameters(const std::shared_ptr<Simulation::UnitCommands::Parameters>&);
    std::shared_ptr<Simulation::UnitCommands::Parameters> MakeParameters() const override;
    struct Targets {
        std::vector<Simulation::UnitCommands::Int> plots{}, types{};
        bool any = false;
    };
    void VisitNeighbor(const Simulation::RangedOperations::Actor&, Simulation::PlotCoord origin, Simulation::UnitCommands::Int range, const GameCore::Map::IInstance::Plot&,
                       Targets&) const;
    bool CanStart(const Simulation::UnitCommands::Actor&, const Command&, bool preview, Simulation::UnitCommands::Values*) override;
    void Start(Simulation::UnitCommands::Actor&, const Command&) override;

public:
    ~PriorityTarget() override;
};

} // namespace GameCore::Unit::Commands

namespace GameCore::Unit::Commands::XP2 {

struct Upgrade final : GameCore::Unit::Commands::Upgrade {
    Upgrade();
    static std::unique_ptr<Upgrade> Create();
    void Start(Simulation::UnitCommands::Actor&, const GameCore::Unit::Commands::Command&) override;

public:
    ~Upgrade() override;
};

} // namespace GameCore::Unit::Commands::XP2

namespace GameCore::Unit::Commands {

struct RaidClan final : BaseHandler {
    Simulation::ClanDispersal& clans;
    Simulation::UnitCommands::Int camp;
    explicit RaidClan(Simulation::ClanDispersal&);
    static std::unique_ptr<RaidClan> Create(Simulation::ClanDispersal&);
    bool CanStart(const Simulation::UnitCommands::Actor&, const Command&, bool, Simulation::UnitCommands::Values*) override;
    void Start(Simulation::UnitCommands::Actor&, const Command&) override;

public:
    // XP2 declaration 0x2d90b00
    // DWARF: virtual Localization::String GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const;
    Localization::String GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const;
    ~RaidClan() override;
};

struct DisperseClan final : BaseHandler {
    Simulation::ClanDispersal& clans;
    Simulation::UnitCommands::Int camp, xp;
    explicit DisperseClan(Simulation::ClanDispersal&);
    static std::unique_ptr<DisperseClan> Create(Simulation::ClanDispersal&);
    bool CanStart(const Simulation::UnitCommands::Actor&, const Command&, bool, Simulation::UnitCommands::Values*) override;
    void Start(Simulation::UnitCommands::Actor&, const Command&) override;

public:
    // XP2 declaration 0x2d80040
    // DWARF: virtual Localization::String GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const;
    Localization::String GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const;
    ~DisperseClan() override;
};

struct Wake final : BaseHandler {
    Wake();
    bool CanStart(const Simulation::UnitCommands::Actor&, const Command&, bool, Simulation::UnitCommands::Values*) override;
    void Start(Simulation::UnitCommands::Actor&, const Command&) override;

public:
    // XP2 declaration 0x2d92060
    static void Register();
    // XP2 declaration 0x2d920e0
    static GameCore::Unit::Commands::Wake * Create();
    ~Wake() override;
};

struct Cancel final : BaseHandler {
    Cancel();
    bool CanStart(const Simulation::UnitCommands::Actor&, const Command&, bool, Simulation::UnitCommands::Values*) override;
    void Start(Simulation::UnitCommands::Actor&, const Command&) override;
    static Request MakeRequest(const GameCore::XP2::Unit::Commands::Manager&);
    using BaseHandler::MakeRequest;

public:
    // XP2 declaration 0x2d7ef70
    static void Register();
    // XP2 declaration 0x2d7eff0
    static GameCore::Unit::Commands::Cancel * Create();
    ~Cancel() override;
};

struct Promote final : BaseHandler {
    struct ClassParameters;
    static Promote::ClassParameters* EditParameters(const std::shared_ptr<Simulation::UnitCommands::Parameters>&);
    static const Promote::ClassParameters* GetParameters(const std::shared_ptr<Simulation::UnitCommands::Parameters>&);
    struct ClassParameters final : Simulation::UnitCommands::Parameters {
        Simulation::UnitCommands::Int promotion;
        ClassParameters();
        bool Read(const Simulation::UnitCommands::Values&) override;
        void WritePayload(std::ostream&, const Simulation::UnitCommands::Codec&) const override;
        void ReadPayload(std::istream&, const Simulation::UnitCommands::Codec&) override;

    public:
        // XP2 declaration 0x2d90210
        void Destruct();
    };
    Promote();
    std::shared_ptr<Simulation::UnitCommands::Parameters> MakeParameters() const override;
    static Simulation::UnitCommands::Int GetCommandType(const GameCore::XP2::Unit::Commands::Manager&);
    static bool MakeRequests(const GameCore::XP2::Unit::Commands::Manager&, Simulation::UnitCommands::Int promotion, Request&);
    bool CanStart(const Simulation::UnitCommands::Actor&, const Command&, bool, Simulation::UnitCommands::Values*) override;
    bool GetResults(const Simulation::UnitCommands::Actor&, const Command&, bool, Simulation::UnitCommands::Values*) override;
    void Start(Simulation::UnitCommands::Actor&, const Command&) override;

public:
    // XP2 declaration 0x2d8f910
    static void Register();
    // XP2 declaration 0x2d8f990
    static GameCore::Unit::Commands::Promote * Create();
    ~Promote() override;
};

} // namespace GameCore::Unit::Commands

namespace GameCore::Cache::Unit { struct Manager; }

namespace GameCore::Messages {

struct UnitCommand {
    Simulation::UnitCommands::Hash type;
    std::string_view name;
    Simulation::UnitCommands::Int owner = -1;
    Simulation::Movement::Id unit = UINT32_MAX;
    std::int16_t component_type = 0;
    GameCore::Unit::Commands::Request request{};

    UnitCommand();
    static std::string_view GetInstanceName();
    static std::unique_ptr<UnitCommand> CreateMessage();
    void Init(Simulation::UnitCommands::Int, Simulation::Movement::Id, const GameCore::Unit::Commands::Request&);
    [[nodiscard]] bool GetUnreadiesTurn() const;
    void Execute(const GameCore::Cache::Unit::Manager&) const;

public:
    // XP2 declaration 0x2807a00
    // XP2 declaration 0x2d287e0
    void Destruct();
    // XP2 declaration 0x2d28770
    void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
};

} // namespace GameCore::Messages

namespace GameCore::Cache::Unit {

struct Manager {
    GameCore::XP2::Unit::Commands::Manager& registry;
    std::function<Simulation::UnitCommands::Actor*(Simulation::UnitCommands::Int, Simulation::Movement::Id)> find;
    std::function<bool(Simulation::UnitCommands::Int)> cached_turn_active, live_turn_active;
    std::function<void(const GameCore::Messages::UnitCommand&)> broadcast;
    // Optional engine read lock around CanStartCommand.
    std::function<void(bool)> lock{};

    bool CanStartCommand(Simulation::UnitCommands::Int owner, Simulation::Movement::Id, Simulation::UnitCommands::Hash, const Simulation::UnitCommands::Values&, bool preview, Simulation::UnitCommands::Values* results) const;
    bool GetCommandResults(Simulation::UnitCommands::Int owner, Simulation::Movement::Id, Simulation::UnitCommands::Hash, const Simulation::UnitCommands::Values&, bool preview, Simulation::UnitCommands::Values* results) const;
    void RequestCommand(Simulation::UnitCommands::Int owner, Simulation::Movement::Id, Simulation::UnitCommands::Hash, const Simulation::UnitCommands::Values&) const;
    void RequestCommandImmediate(Simulation::UnitCommands::Int owner, Simulation::Movement::Id, Simulation::UnitCommands::Hash, const Simulation::UnitCommands::Values&) const;

public:
    // XP2 declaration 0x2805fd0
    static const GameCore::Cache::Unit::Instance * GetUnit(const GameCore::Player::ComponentID & kUnitID);
    // XP2 declaration 0x2806470
    // DWARF: static Localization::String GetCommandHelpText(GameCore::Unit::Commands::Types::TypeHash eCommand, GameCore::PlayerTypes ePlayer, GameCore::Cache::Unit::Instance * pkUnit);
    static Localization::String GetCommandHelpText(GameCore::Unit::Commands::Types::TypeHash eCommand, GameCore::PlayerTypes ePlayer, GameCore::Cache::Unit::Instance * pkUnit);
    // XP2 declaration 0x2806730
    // DWARF: static void GetUnitAbilitySummaries(GameCore::UnitAbilityTypes eAbilityType, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & OutAbilitySummaries);
    static void GetUnitAbilitySummaries(GameCore::UnitAbilityTypes eAbilityType, std::vector<std::string> & OutAbilitySummaries);
    // XP2 declaration 0x28068c0
    static const char * GetTypeName(GameCore::UnitTypes eType);
    // XP2 declaration 0x28068d0
    static int GetQueuedDestination(const GameCore::Player::ComponentID & kUnit);
    // XP2 declaration 0x28069e0
    static bool GetMoveToPath(const GameCore::Player::ComponentID & kUnit, unsigned int nEndPlotID, GameCore::Cache::Unit::MovementNodeArray & movementNodes, GameCore::Cache::Unit::MovementObstacles & obstacles);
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
    // DWARF: static Localization::String GetOperationConfirmationText(GameCore::UnitOperationTypes eOperation, GameCore::Cache::Unit::Instance * pkUnit);
    static Localization::String GetOperationConfirmationText(GameCore::UnitOperationTypes eOperation, GameCore::Cache::Unit::Instance * pkUnit);
    // XP2 declaration 0x28077d0
    // DWARF: static Localization::String GetOperationDetailText(GameCore::UnitOperationTypes eOperation, GameCore::Cache::Unit::Instance * pkUnit, const GameCore::Cache::Map::Plot::Instance * pkPlot);
    static Localization::String GetOperationDetailText(GameCore::UnitOperationTypes eOperation, GameCore::Cache::Unit::Instance * pkUnit, const GameCore::Cache::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2807890
    static int GetTravelTime(GameCore::Cache::Unit::Instance * pkUnit, GameCore::Cache::City::Instance * pkCity);
    // XP2 declaration 0x2807920
    static int GetEstablishInCityTime(GameCore::Cache::Unit::Instance * pkUnit, GameCore::Cache::City::Instance * pkCity);
};

} // namespace GameCore::Cache::Unit

namespace GameCore::Exports {

struct UnitCommands {
    const GameCore::Cache::Unit::Manager& cache;
    bool CanStart(Simulation::UnitCommands::Int, Simulation::Movement::Id, Simulation::UnitCommands::Hash, const Simulation::UnitCommands::Values&, bool preview, Simulation::UnitCommands::Values* results) const;
    void Request(Simulation::UnitCommands::Int, Simulation::Movement::Id, Simulation::UnitCommands::Hash, const Simulation::UnitCommands::Values&) const;

public:
    // XP2 declaration 0x2c93de0
    static void Deallocate(void * p);
    // XP2 declaration 0x2c93df0
    static void* Allocate(size_t bytes);
    // XP2 declaration 0x2c93e00
    static void Construct();
    // XP2 declaration 0x2c93e20
    void Destruct();
    // XP2 declaration 0x2c93e30
    void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c93e90
    void Destroy();
    // XP2 declaration 0x2c93f10
    unsigned int IncrementReference();
    // XP2 declaration 0x2c93f20
    unsigned int DecrementReference();
};

} // namespace GameCore::Exports

namespace Simulation::UnitCommands {

struct Codec {
    const GameCore::XP2::Unit::Commands::Manager& registry;
    std::span<const Hash> promotions{};

    Hash IndexToHash(Int) const;
    Int HashToIndex(Hash) const;
    void WriteIndexToHash(std::ostream&, Int) const;
    void WritePromotion(std::ostream&, Int) const;
    Int ReadPromotion(std::istream&) const;
    void WritePromote(std::ostream&, const GameCore::Unit::Commands::Promote::ClassParameters&) const;
    void ReadPromote(std::istream&, GameCore::Unit::Commands::Promote::ClassParameters&) const;
    static void WriteUnitID(std::ostream&, const GameCore::Player::ComponentID&);
    static void ReadUnitID(std::istream&, GameCore::Player::ComponentID&);
    static void WriteUnit(std::ostream&, const GameCore::Player::ComponentID&, Int modifiers);
    static void ReadUnit(std::istream&, GameCore::Player::ComponentID&, Int& modifiers);
    static void WriteLocation(std::ostream&, PlotCoord, Int modifiers);
    static void ReadLocation(std::istream&, PlotCoord&, Int& modifiers);
    static void WriteType(std::ostream&, Int);
    static Int ReadType(std::istream&);
    std::ostream& WriteRequest(std::ostream&, const GameCore::Unit::Commands::Request&) const;
    std::istream& ReadRequest(std::istream&, GameCore::Unit::Commands::Request&) const;
    void PutInBufferBody(std::ostream&, const GameCore::Messages::UnitCommand&) const;
    void SetFromBufferBody(std::istream&, GameCore::Messages::UnitCommand&) const;
};

} // namespace Simulation::UnitCommands
