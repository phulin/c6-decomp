#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Map/Plot/Yields.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Unit/Commands/Handlers.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

namespace GameCore::City { struct Placement; }
namespace Simulation::TradeOperations {

namespace ops = SkipTurn;
namespace commands = UnitCommands;
using Trade::Int;
using UnitOperations::Hash;
using UnitOperations::Registry;
inline constexpr Hash make_route = 0x8374d954, plunder_route = 0x5ea751e8;
inline constexpr Hash origin_x = 0x24704b93, origin_y = 0x3d6b7ad2, resource = 0xf6ddb036;
inline constexpr Hash result_mode = 0x3ba54863, targets = 0x7341ab55, failures = 0x87150719;

struct BonusFavor {
    std::map<Int, Int> by_bonus{};
    Int GetSendTradeRouteFavorByBonusType(Int bonus) const;
    void ChangeSendTradeRouteFavorByBonusType(Int bonus, Int delta);
};

struct World {
    GameCore::Trade::Manager& trade;
    GameCore::City::Placement& units;
    GameCore::Congress::Manager& congress;
    const GameCore::AI::ValueManager& definitions;
    std::map<Int, BonusFavor> bonuses{};

    // Bind after initializing both registries, before Registry::Bind.
    bool Register(Registry&, GameCore::XP2::Unit::Commands::Manager&);
};

struct Resources {
    const GameCore::AI::ValueManager& definitions;
    Int GetTypeIndex(Hash) const;
    Int GetIndex(Hash) const;
};

}

namespace GameCore::Unit::Operations {

struct MakeTradeRoute : Simulation::UnitOperations::PreviewHandler {
    struct ClassParameters final : Simulation::SkipTurn::Parameters {
        Simulation::TradeOperations::Resources resources;
        Simulation::PlotCoord origin{-9999, -9999};
        Simulation::TradeOperations::Int attached;
        explicit ClassParameters(Simulation::TradeOperations::Resources);
        void WriteStream(std::ostream&) const override;
        void ReadStream(std::istream&) override;
        bool Read(const Simulation::UnitOperations::Arguments&) override;
        void SetAsLocation0(Simulation::PlotCoord destination);
        void SetAsLocation1(Simulation::PlotCoord from);
        Simulation::PlotCoord AsLocation0() const;
        Simulation::PlotCoord AsLocation1() const;
        void SetResource(Simulation::TradeOperations::Int);
        Simulation::TradeOperations::Int GetResource() const;

    public:
        // XP2 declaration 0x2da05f0
        // DWARF: virtual AutoVariableString toString() const;
        std::string toString() const;
        // XP2 declaration 0x2da1180
        void Destruct();
    };

    Simulation::TradeOperations::World& world;
    explicit MakeTradeRoute(Simulation::TradeOperations::World&);
    static Simulation::TradeOperations::Hash GetOperationHash();
    static Simulation::TradeOperations::Int GetOperationType(const Simulation::SkipTurn::Context&);
    static std::unique_ptr<MakeTradeRoute> Create(Simulation::TradeOperations::World&);
    static bool Register(Simulation::UnitOperations::Registry&, Simulation::TradeOperations::World&);
    static bool MakeRequest(const Simulation::UnitOperations::Registry&, Simulation::PlotCoord from, Simulation::PlotCoord to, Simulation::TradeOperations::Int resource, Simulation::SkipTurn::Request&);
    std::shared_ptr<Simulation::SkipTurn::Parameters> MakeParameters() const override;
    const ClassParameters* GetParameters(const Simulation::SkipTurn::Parameters*) const;
    ClassParameters* EditParameters(Simulation::SkipTurn::Parameters*) const;
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool,
                  Simulation::UnitOperations::Results* = nullptr) const override;
    bool CanBeInterrupted() const override;
    void Start(Manager&, const Node&, Simulation::SkipTurn::StartData&) const override;
    bool Update(Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const override;
    bool CheckComplete(Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const override;
    bool Deactivate(Manager&, const Node&) const override;

public:
    ~MakeTradeRoute() override;
};

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations::XP2 {

struct MakeTradeRoute final : GameCore::Unit::Operations::MakeTradeRoute {
    explicit MakeTradeRoute(Simulation::TradeOperations::World&);
    static Simulation::TradeOperations::Hash GetOperationHash();
    static Simulation::TradeOperations::Int GetOperationType(const Simulation::SkipTurn::Context&);
    static std::unique_ptr<MakeTradeRoute> Create(Simulation::TradeOperations::World&);
    static bool Register(Simulation::UnitOperations::Registry&, Simulation::TradeOperations::World&);
    void Start(GameCore::Unit::Operations::Manager&, const GameCore::Unit::Operations::Node&, Simulation::SkipTurn::StartData&) const override;

public:
    ~MakeTradeRoute() override;
};

} // namespace GameCore::Unit::Operations::XP2

namespace GameCore::Unit::Commands {

struct PlunderTradeRoute : BaseHandler {
    Simulation::TradeOperations::World& world;
    explicit PlunderTradeRoute(Simulation::TradeOperations::World&);
    using BaseHandler::MakeRequest;
    static Request MakeRequest(const GameCore::XP2::Unit::Commands::Manager&);
    static std::unique_ptr<PlunderTradeRoute> Create(Simulation::TradeOperations::World&);
    static void Register(GameCore::XP2::Unit::Commands::Manager&, Simulation::TradeOperations::World&);
    bool CanStart(const Simulation::UnitCommands::Actor&, const Command&, bool, Simulation::UnitCommands::Values*) override;
    void Start(Simulation::UnitCommands::Actor&, const Command&) override;

public:
    ~PlunderTradeRoute() override;
};

} // namespace GameCore::Unit::Commands

namespace GameCore::Unit::Commands::XP2 {

struct PlunderTradeRoute final : GameCore::Unit::Commands::PlunderTradeRoute {
    explicit PlunderTradeRoute(Simulation::TradeOperations::World&);
    static std::unique_ptr<PlunderTradeRoute> Create(Simulation::TradeOperations::World&);
    static void Register(GameCore::XP2::Unit::Commands::Manager&, Simulation::TradeOperations::World&);
    bool CanStart(const Simulation::UnitCommands::Actor&, const GameCore::Unit::Commands::Command&, bool, Simulation::UnitCommands::Values*) override;
    void Start(Simulation::UnitCommands::Actor&, const GameCore::Unit::Commands::Command&) override;

public:
    ~PlunderTradeRoute() override;
};

} // namespace GameCore::Unit::Commands::XP2
