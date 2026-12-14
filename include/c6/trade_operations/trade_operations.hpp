#pragma once

#include "xp2/types.hpp"

#include "c6/congress/congress.hpp"
#include "c6/found_city/found_city.hpp"
#include "c6/plot_yield/plot_yield.hpp"
#include "c6/trade/trade.hpp"
#include "c6/unit_commands/unit_commands.hpp"
#include "c6/unit_operations/unit_operations.hpp"

namespace c6::trade_operations {

namespace ops = skip_turn;
namespace commands = unit_commands;
using trade::Int;
using unit_operations::Hash;
using unit_operations::Registry;
inline constexpr Hash make_route = 0x8374d954, plunder_route = 0x5ea751e8;
inline constexpr Hash origin_x = 0x24704b93, origin_y = 0x3d6b7ad2, resource = 0xf6ddb036;
inline constexpr Hash result_mode = 0x3ba54863, targets = 0x7341ab55, failures = 0x87150719;

struct BonusFavor {
    std::map<Int, Int> by_bonus{};
    Int GetSendTradeRouteFavorByBonusType(Int bonus) const;
    void ChangeSendTradeRouteFavorByBonusType(Int bonus, Int delta);
};

struct World {
    trade::Manager& trade;
    found_city::World& units;
    congress::Manager& congress;
    const plot_yield::Definitions& definitions;
    std::map<Int, BonusFavor> bonuses{};

    // Bind after initializing both registries, before Registry::Bind.
    bool Register(Registry&, commands::Manager&);
};

struct Resources {
    const plot_yield::Definitions& definitions;
    Int GetTypeIndex(Hash) const;
    Int GetIndex(Hash) const;
};

struct MakeTradeRoute : unit_operations::PreviewHandler {
    struct ClassParameters final : ops::Parameters {
        Resources resources;
        PlotCoord origin{-9999, -9999};
        Int attached;
        explicit ClassParameters(Resources);
        void WriteStream(std::ostream&) const override;
        void ReadStream(std::istream&) override;
        bool Read(const unit_operations::Arguments&) override;
        void SetAsLocation0(PlotCoord destination);
        void SetAsLocation1(PlotCoord from);
        PlotCoord AsLocation0() const;
        PlotCoord AsLocation1() const;
        void SetResource(Int);
        Int GetResource() const;


    public:
        // XP2 declaration 0x2da05f0
        // DWARF: virtual AutoVariableString toString() const;
        std::string toString() const;
        // XP2 declaration 0x2da1180
        void Destruct();
    };

    World& world;
    explicit MakeTradeRoute(World&);
    static Hash GetOperationHash();
    static Int GetOperationType(const ops::Context&);
    static std::unique_ptr<MakeTradeRoute> Create(World&);
    static bool Register(Registry&, World&);
    static bool MakeRequest(const Registry&, PlotCoord from, PlotCoord to, Int resource, ops::Request&);
    std::shared_ptr<ops::Parameters> MakeParameters() const override;
    const ClassParameters* GetParameters(const ops::Parameters*) const;
    ClassParameters* EditParameters(ops::Parameters*) const;
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool,
                  unit_operations::Results* = nullptr) const override;
    bool CanBeInterrupted() const override;
    void Start(ops::Manager&, const ops::Node&, ops::StartData&) const override;
    bool Update(ops::Manager&, const ops::Node&, ops::ProcessingData&) const override;
    bool CheckComplete(ops::Manager&, const ops::Node&, ops::ProcessingData&) const override;
    bool Deactivate(ops::Manager&, const ops::Node&) const override;

public:
    // XP2 declaration 0x2da11a0
    void Destruct();
};

struct XP2MakeTradeRoute final : MakeTradeRoute {
    explicit XP2MakeTradeRoute(World&);
    static Hash GetOperationHash();
    static Int GetOperationType(const ops::Context&);
    static std::unique_ptr<XP2MakeTradeRoute> Create(World&);
    static bool Register(Registry&, World&);
    void Start(ops::Manager&, const ops::Node&, ops::StartData&) const override;

public:
    // XP2 declaration 0x2dc6cb0
    void Destruct();
};

struct PlunderTradeRoute : commands::BaseHandler {
    World& world;
    explicit PlunderTradeRoute(World&);
    using BaseHandler::MakeRequest;
    static commands::Request MakeRequest(const commands::Manager&);
    static std::unique_ptr<PlunderTradeRoute> Create(World&);
    static void Register(commands::Manager&, World&);
    bool CanStart(const commands::Actor&, const commands::Command&, bool, commands::Values*) override;
    void Start(commands::Actor&, const commands::Command&) override;

public:
    // XP2 declaration 0x2d8e9f0
    void Destruct();
};

struct XP2PlunderTradeRoute final : PlunderTradeRoute {
    explicit XP2PlunderTradeRoute(World&);
    static std::unique_ptr<XP2PlunderTradeRoute> Create(World&);
    static void Register(commands::Manager&, World&);
    bool CanStart(const commands::Actor&, const commands::Command&, bool, commands::Values*) override;
    void Start(commands::Actor&, const commands::Command&) override;

public:
    // XP2 declaration 0x2d94100
    void Destruct();
};

} // namespace c6::trade_operations
