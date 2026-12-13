#pragma once

#include "c6/production.hpp"
#include "c6/turn.hpp"

#include <memory>
#include <variant>

namespace c6 {
namespace builder { struct Improvement; }
namespace city_range_attack { struct Manager; }
namespace city_transfer { struct World; }
namespace found_city { struct Record; }
namespace monopolies { struct Manager; }
namespace city_command_requests {
struct Parameters;
struct Inputs;
struct Request;
}
struct CityPurchase;
struct CityCommandManager;

// Decoded city command. Production kinds 0, 1 and 2 share Build's item,
// formation and location. There are no insertion fields on this path.
struct PurchaseRequest {
    std::optional<BuildQueueNode> parameters{};
    PurchaseYield yield = PurchaseYield::none;
    // Kind 4 carries a coordinate even when invalid. It has no production node.
    std::optional<PlotCoord> plot{};
    void SetPlot(PlotCoord location);
    void SetBuilding(std::int32_t index, std::int32_t plot, PurchaseYield);
    void SetUnit(std::int32_t index, std::int32_t formation, std::int32_t plot, PurchaseYield);
};

struct CityCommand {
    using Hash = std::uint32_t;
    static constexpr Hash purchase = 0x58dbb288, range_attack = 0x8abcccc1,
        set_focus = 0x8d20552a, manage_citizen = 0x2b759233,
        destroy = 0x7b72d9ea, swap_tile_owner = 0xb894d3b7;
    struct Focus {
        Hash mode;
        std::int32_t yield;
        bool enabled;
    };
    struct Location {
        PlotCoord plot;
        std::int32_t kind;
    };
    std::int32_t type = -1;
    // A single integer is a Destroy directive.
    using Payload = std::variant<std::monostate, PurchaseRequest, Focus, Location, std::int32_t, PlotCoord>;
    Payload parameters{};
    std::int32_t flags = 0;
    Hash modifiers = 0;
};

struct CityCommandResults {
    std::vector<std::uint32_t> plots{};
    std::vector<std::int32_t> workers{}, capacities{}, forced{};
    std::vector<std::uint32_t> attack_types{};
    ProductionDiagnostics production{};
};

// The game owns the registered handlers. Multiple cities can use the same table.
struct CityCommandRegistry {
    using Hash = CityCommand::Hash;
    using Id = std::int32_t;
    struct Handler {
        Hash hash;
        std::function<bool(const CityCommandManager&, const CityCommand&, bool, CityCommandResults*)> can_start{};
        std::function<bool(const CityCommandManager&, const CityCommand&)> start{};
        std::function<bool(const CityCommandManager&)> updates_blocking{};
        static std::shared_ptr<city_command_requests::Parameters> MakeParameters();
        std::shared_ptr<city_command_requests::Parameters> (*make_parameters)() = MakeParameters;
        Id type = -1;
        bool MakeRequest(const city_command_requests::Inputs&, city_command_requests::Request&) const;
        void Register(Id);
        [[nodiscard]] Id GetType() const;
        [[nodiscard]] Hash GetHash() const;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::City::Commands::BaseHandler
public:
    // XP2 declaration 0x28198c0
    Handler();
    // No separate body
    Handler(uint);
    // XP2 declaration 0x2705d00
    // XP2 declaration 0x2819470
    virtual ~Handler();  // virtual slot 0
    // No separate body
    virtual bool CanStart(const GameCore::City::Instance *, const GameCore::District::Instance *, const GameCore::City::Commands::Command &, bool, GameCore::City::Commands::ResultsType *) = 0;  // virtual slot 3
    // No separate body
    virtual bool UpdatesEndTurnBlockingState() const = 0;  // virtual slot 7
    // No separate body
    virtual GameCore::SharedParameters::Instance * EditParameters(GameCore::SharedParameters::Instance *) const = 0;  // virtual slot 8
    // No separate body
    virtual const GameCore::SharedParameters::Instance * GetParameters(const GameCore::SharedParameters::Instance *) const = 0;  // virtual slot 9
#endif // XP2 scaffold
    };

    void Register(Handler);
    void UnregisterCommands();
    [[nodiscard]] Id GetHandlerIDFromHash(Hash) const;
    [[nodiscard]] Hash GetHash(Id) const;
    [[nodiscard]] const Handler* GetHandler(Id) const;
    [[nodiscard]] const Handler* GetHandlerFromHash(Hash) const;
    bool MakeRequest(Hash, const city_command_requests::Inputs&, city_command_requests::Request&) const;
    bool MakeParameters(Id, city_command_requests::Request&) const;
    void RegisterXP2();
    void RegisterPurchase();
    void RegisterRangeAttack();
    void RegisterDestroy();
    void RegisterSetFocus();
    void RegisterManageCitizen();
    void RegisterSwapTileOwner();
    [[nodiscard]] static const CityCommandRegistry& XP2();

private:
    std::vector<Handler> handlers{};
    std::map<Hash, Id> ids{};

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::City::Commands::Manager
public:
    // XP2 declaration 0x281b4d0  stock constructor
    CityCommandRegistry();
    // XP2 declaration 0x281ada0  stock game-access
    static const GameCore::City::Commands::Manager & Get();
    // XP2 declaration 0x281adc0  stock game-access
    static GameCore::City::Commands::Manager & Edit();
    // XP2 declaration 0x281ade0
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x281ae60
    static GameCore::City::Commands::Manager * CreateComponent();
    // XP2 declaration 0x281aef0
    // XP2 declaration 0x281af50
    virtual ~CityCommandRegistry();  // virtual slot 0
    // XP2 declaration 0x281af70  stock other-body
    virtual void Initialize(GameCore::Game::IInstance * pkParent);  // virtual slot 2
    // XP2 declaration 0x281afa0
    virtual void Uninitialize();  // virtual slot 3
    // XP2 declaration 0x281afb0
    virtual void Reset();  // virtual slot 4
    // XP2 declaration 0x281b030  stock game-access
    virtual GameCore::City::Commands::BaseHandler * GetHandler(GameCore::CityCommandTypes eCommand);  // virtual slot 12
    // XP2 declaration 0x281b070
    virtual GameCore::City::Commands::BaseHandler * GetHandlerFromHash(GameCore::City::Commands::Types::TypeHash hCommand);  // virtual slot 14
    // XP2 declaration 0x281afc0
    virtual void RegisterCommands();  // virtual slot 20
#endif // XP2 scaffold
};

// Bind the live city, its owner's transfer state, and the same mutable focus
// flags returned by the world's worker provider in yield definition order.
struct CityCommandContext {
    city_transfer::World& world;
    found_city::Record& city;
    std::span<WorkerYield> focus{};
    std::span<const builder::Improvement> improvements{};
    const monopolies::Manager* economic = nullptr;
    std::function<void(std::uint32_t, WorkerCityID)> report_focus{};
    std::function<void(WorkerCityID, PlotCoord)> report_managed{};
    WorkerCityID center_district{-1, 0};
    std::optional<WorkerCityID> district{};
    std::function<void(WorkerCityID, WorkerCityID, std::uint32_t, std::int32_t)> report_command{};
    const city_range_attack::Manager* range_attack = nullptr;

    [[nodiscard]] WorkerInputs Workers() const;
    void BaseStart(std::uint32_t hash) const;
    [[nodiscard]] bool IsYieldFavored(std::int32_t) const;
    [[nodiscard]] bool IsYieldDisfavored(std::int32_t) const;
    void SetFavoredYield(std::int32_t, bool) const;
    void SetDisfavoredYield(std::int32_t, bool) const;
    [[nodiscard]] bool GetManagedPlots(CityCommandResults*) const;
    void CheckSwapNeighbor(const Map::Plot*, bool& adjacent, bool& other_center) const;
    [[nodiscard]] bool CanSwapPlotFromCity(PlotCoord) const;
    void SwapPlotFromCity(PlotCoord) const;
};

struct SetFocus {
    static void SetParameters(CityCommand&, std::int32_t yield, bool enabled);
    static bool MakeRequest(const CityCommandRegistry&, std::int32_t yield, bool enabled, CityCommand&);
    static bool CanStart(const CityCommandManager&, const CityCommand&, bool, CityCommandResults*);
    static bool Start(const CityCommandManager&, const CityCommand&);
    static bool UpdatesEndTurnBlockingState();

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::City::Commands::SetFocus
public:
    // XP2 declaration 0x28199f0
    virtual ~SetFocus();  // virtual slot 0
    // XP2 declaration 0x28194b0
    static GameCore::City::Commands::SetFocus * Create();
    // XP2 declaration 0x28194f0
    SetFocus();
    // XP2 declaration 0x2819a20
    virtual c6::SetFocus::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 8
    // XP2 declaration 0x2819a30  stock game-access
    virtual const c6::SetFocus::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 9
#endif // XP2 scaffold
};

struct ManageCitizen {
    static void SetParameters(CityCommand&, PlotCoord);
    static bool MakeRequest(const CityCommandRegistry&, PlotCoord, CityCommand&);
    static bool CanStart(const CityCommandManager&, const CityCommand&, bool, CityCommandResults*);
    static bool Start(const CityCommandManager&, const CityCommand&);
    static bool UpdatesEndTurnBlockingState();

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::City::Commands::ManageCitizen
public:
    // XP2 declaration 0x281ace0
    virtual ~ManageCitizen();  // virtual slot 0
    // XP2 declaration 0x281a7c0
    static GameCore::City::Commands::ManageCitizen * Create();
    // XP2 declaration 0x281a800
    ManageCitizen();
    // XP2 declaration 0x281ad10
    virtual c6::ManageCitizen::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 8
    // XP2 declaration 0x281ad20  stock game-access
    virtual const c6::ManageCitizen::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 9
#endif // XP2 scaffold
};

struct SwapTileOwner {
    static void SetParameters(CityCommand&, PlotCoord);
    static bool MakeRequest(const CityCommandRegistry&, PlotCoord, CityCommand&);
    static bool CanStart(const CityCommandManager&, const CityCommand&, bool, CityCommandResults*);
    static bool Start(const CityCommandManager&, const CityCommand&);
    static bool UpdatesEndTurnBlockingState();

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::City::Commands::SwapTileOwner
public:
    // XP2 declaration 0x281f0d0
    virtual ~SwapTileOwner();  // virtual slot 0
    // XP2 declaration 0x281ead0
    static GameCore::City::Commands::SwapTileOwner * Create();
    // XP2 declaration 0x281eb10
    SwapTileOwner();
    // XP2 declaration 0x281f100
    virtual c6::SwapTileOwner::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 8
    // XP2 declaration 0x281f110  stock game-access
    virtual const c6::SwapTileOwner::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 9
#endif // XP2 scaffold
};

struct CityCommandManager {
    const Processor& turns;
    const CityPurchase* purchase = nullptr;
    bool paused = false;
    const CityCommandContext* context = nullptr;
    const CityCommandRegistry& handlers = CityCommandRegistry::XP2();

    [[nodiscard]] bool CanStart(const CityCommand&, bool preview = false, CityCommandResults* = nullptr) const;
    // Native Start is void. The local result reports dispatch or creation success.
    bool Start(const CityCommand&) const;

    bool MakePlot(PlotCoord, PurchaseRequest&) const;
    bool MakeBuilding(std::int32_t index, std::int32_t plot, PurchaseYield, PurchaseRequest&) const;
    bool MakeUnit(std::int32_t index, std::int32_t formation, std::int32_t plot,
        PurchaseYield, PurchaseRequest&) const;
    [[nodiscard]] bool CanStart(const PurchaseRequest&, bool preview = false,
        std::vector<std::uint32_t>* plot_results = nullptr) const;
    bool Start(const PurchaseRequest&) const;
    // Local convenience for callers that have not yet validated the request.
    bool Execute(const PurchaseRequest& request) const {
        return CanStart(request) && Start(request);
    }
};

} // namespace c6
