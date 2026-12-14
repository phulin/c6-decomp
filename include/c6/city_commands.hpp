#pragma once

#include "xp2/types.hpp"
#include "GameCore/City/Commands/BaseHandler.hpp"

#include "c6/components/game_components.hpp"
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
struct SetFocus;
struct ManageCitizen;
struct SwapTileOwner;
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
struct CityCommandRegistry : components::Component {
    using Hash = CityCommand::Hash;
    using Id = std::int32_t;
    using Base = GameCore::City::Commands::BaseHandler;
    struct Handler : Base {
        std::function<bool(const CityCommandManager&, const CityCommand&, bool, CityCommandResults*)> can_start{};
        std::function<bool(const CityCommandManager&, const CityCommand&)> start{};
        std::function<bool(const CityCommandManager&)> updates_blocking{};
        static std::shared_ptr<city_command_requests::Parameters> MakeParameters();
        std::shared_ptr<city_command_requests::Parameters> (*make_parameters)() = MakeParameters;
        Handler(Hash key, decltype(can_start) check = {}, decltype(start) run = {},
                decltype(updates_blocking) update = {}, decltype(make_parameters) factory = MakeParameters)
            : can_start(std::move(check)), start(std::move(run)), updates_blocking(std::move(update)),
              make_parameters(factory) { hash = key; }
        bool Supported() const override { return can_start || start; }
        std::shared_ptr<Payload> NewParameters() const override { return make_parameters(); }
        bool CanStart(const CityCommandManager& city, const CityCommand& request, bool preview,
                      CityCommandResults* results) const override {
            return can_start && can_start(city, request, preview, results);
        }
        bool Start(const CityCommandManager& city, const CityCommand& request) const override {
            return start && start(city, request);
        }
        bool UpdatesBlocking(const CityCommandManager& city) const override {
            return updates_blocking && updates_blocking(city);
        }
    };

    CityCommandRegistry();
    static const CityCommandRegistry* Get(const components::Game&);
    static CityCommandRegistry* Edit(components::Game&);
    static void RegisterComponent(components::Game&, const char*, components::Factory);
    static std::unique_ptr<CityCommandRegistry> CreateComponent();
    void Initialize() override;
    void Uninitialize() override;
    virtual void Reset();
    virtual void RegisterCommands();
    [[nodiscard]] Base* GetHandler(Id);
    [[nodiscard]] Base* GetHandlerFromHash(Hash);
    void Register(Handler handler) { Register(std::make_unique<Handler>(std::move(handler))); }
    void Register(std::unique_ptr<Base>);
    void UnregisterCommands();
    [[nodiscard]] Id GetHandlerIDFromHash(Hash) const;
    [[nodiscard]] Hash GetHash(Id) const;
    [[nodiscard]] const Base* GetHandler(Id) const;
    [[nodiscard]] const Base* GetHandlerFromHash(Hash) const;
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
    std::vector<std::unique_ptr<Base>> handlers{};
    std::map<Hash, Id> ids{};

public:
    ~CityCommandRegistry() override;
    CityCommandRegistry(CityCommandRegistry&&) = default;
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
    static city_command_requests::SetFocus* EditParameters(city_command_requests::Parameters*);
    static const city_command_requests::SetFocus* GetParameters(const city_command_requests::Parameters*);
    static void SetParameters(CityCommand&, std::int32_t yield, bool enabled);
    static bool MakeRequest(const CityCommandRegistry&, std::int32_t yield, bool enabled, CityCommand&);
    static bool CanStart(const CityCommandManager&, const CityCommand&, bool, CityCommandResults*);
    static bool Start(const CityCommandManager&, const CityCommand&);
    static bool UpdatesEndTurnBlockingState();

public:
    class ClassParameters;
    // XP2 declaration 0x28194b0
    static GameCore::City::Commands::SetFocus * Create();
    // XP2 declaration 0x28194f0
    static void Construct();
    // XP2 declaration 0x28199f0
    void Destruct();
};

struct ManageCitizen {
    static city_command_requests::ManageCitizen* EditParameters(city_command_requests::Parameters*);
    static const city_command_requests::ManageCitizen* GetParameters(const city_command_requests::Parameters*);
    static void SetParameters(CityCommand&, PlotCoord);
    static bool MakeRequest(const CityCommandRegistry&, PlotCoord, CityCommand&);
    static bool CanStart(const CityCommandManager&, const CityCommand&, bool, CityCommandResults*);
    static bool Start(const CityCommandManager&, const CityCommand&);
    static bool UpdatesEndTurnBlockingState();

public:
    class ClassParameters;
    // XP2 declaration 0x281a7c0
    static GameCore::City::Commands::ManageCitizen * Create();
    // XP2 declaration 0x281a800
    static void Construct();
    // XP2 declaration 0x281ace0
    void Destruct();
};

struct SwapTileOwner {
    static city_command_requests::SwapTileOwner* EditParameters(city_command_requests::Parameters*);
    static const city_command_requests::SwapTileOwner* GetParameters(const city_command_requests::Parameters*);
    static void SetParameters(CityCommand&, PlotCoord);
    static bool MakeRequest(const CityCommandRegistry&, PlotCoord, CityCommand&);
    static bool CanStart(const CityCommandManager&, const CityCommand&, bool, CityCommandResults*);
    static bool Start(const CityCommandManager&, const CityCommand&);
    static bool UpdatesEndTurnBlockingState();

public:
    class ClassParameters;
    // XP2 declaration 0x281ead0
    static GameCore::City::Commands::SwapTileOwner * Create();
    // XP2 declaration 0x281eb10
    static void Construct();
    // XP2 declaration 0x281f0d0
    void Destruct();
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
#include "GameCore/SharedParameters/shared_parameters.hpp"
#include "GameCore/SharedParameters/Location0.hpp"

namespace c6 {

class ManageCitizen::ClassParameters : public GameCore::SharedParameters::Location0, public GameCore::SharedParameters::Instance {
public:
    // XP2 declaration 0x281a930
    // DWARF: virtual AutoVariableString toString() const;
    virtual std::string toString() const;
    // XP2 declaration 0x281acc0
    virtual ~ClassParameters();
private:
    unsigned int eDirective;  // 0x14
};

} // namespace c6
#include "GameCore/SharedParameters/shared_parameters.hpp"
#include "GameCore/SharedParameters/Location0.hpp"

namespace c6 {

class SetFocus::ClassParameters : public GameCore::SharedParameters::Instance {
public:
    // XP2 declaration 0x2819660
    // DWARF: virtual AutoVariableString toString() const;
    virtual std::string toString() const;
    // XP2 declaration 0x28199c0
    virtual ~ClassParameters();
private:
    unsigned int eDirective;  // 0xc
    GameCore::YieldTypes eYield;  // 0x10
    bool bIsFavor;  // 0x14
};

} // namespace c6
#include "GameCore/SharedParameters/shared_parameters.hpp"
#include "GameCore/SharedParameters/Location0.hpp"

namespace c6 {

class SwapTileOwner::ClassParameters : public GameCore::SharedParameters::Location0, public GameCore::SharedParameters::Instance {
public:
    // XP2 declaration 0x281ec20
    // DWARF: virtual AutoVariableString toString() const;
    virtual std::string toString() const;
    // XP2 declaration 0x281f0b0
    virtual ~ClassParameters();
private:
    unsigned int eDirective;  // 0x14
};

} // namespace c6
