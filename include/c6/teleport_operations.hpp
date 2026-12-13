#pragma once

#include "c6/rebase.hpp"
#include "c6/training.hpp"
#include "c6/unit_operations.hpp"
#include "c6/wonders.hpp"

namespace c6::teleport_operations {

using unit_operations::Hash;
using unit_operations::Id;
using unit_operations::Registry;
namespace ops = skip_turn;

inline constexpr Hash targets = 0x7341ab55;

[[nodiscard]] Id GetFeatureType(const plot_yield::Plot&);
[[nodiscard]] bool IsImpassable(const plot_yield::Plot&);
[[nodiscard]] bool IsCity(const plot_yield::Plot&, const plot_yield::Definitions&);
[[nodiscard]] NotificationTarget GetOwningCity(const plot_yield::Plot&);
[[nodiscard]] const found_city::Record* FindSlot(const found_city::Player::List&, Hash);
[[nodiscard]] const found_city::Record* FindCity(const found_city::Player&, Hash);
[[nodiscard]] bool IsSpy(const initialization::UnitType&);
[[nodiscard]] Id GetOperation(const ops::Operations&);

// Keep the plot rules, formation views, district spans and operation managers live.
// The map rules share the builder's city, unit, terrain and landmass stores.
struct World {
    wonders::World& terrain;
    const TrainingDistricts& districts;
    std::function<const movement::Placement&(const ops::Manager&)> placement{};
    std::function<Rebase&(Id owner)> bases{};
    std::function<void(ops::Manager&)> refresh{}; // Rebind formation and cache after a split.
    std::set<Id> teleport_types{}; // Unit definition property 0x3f9140c1 resolves to true.

    void Register(Registry&) const;
    [[nodiscard]] NotificationTarget GetCity(PlotCoord) const;
    [[nodiscard]] const found_city::Record* GetCity(Id owner, Hash id) const;
    [[nodiscard]] const found_city::Record* GetCityAt(PlotCoord) const;
    // Teleport placement for deployed units, using options 0 or 8.
    Id SetUnit(ops::Manager&, PlotCoord, Hash options, Hash validate) const;
};

struct TeleportTo final : ops::BaseHandler {
    const World& world;
    explicit TeleportTo(const World&);
    static Hash GetOperationHash();
    static Id GetOperationType(const ops::Context&);
    static std::unique_ptr<TeleportTo> Create(const World&);
    static bool Register(Registry&, const World&);
    static bool MakeRequest(const Registry&, PlotCoord, ops::Request&);
    std::shared_ptr<ops::Parameters> MakeParameters() const override;
    [[nodiscard]] bool CanUnitEverTeleport(const ops::Manager*) const;
    [[nodiscard]] bool IsValidTeleportDestination(const ops::Manager*, const Map::Plot*) const;
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override;
    void Start(ops::Manager&, const ops::Node&, ops::StartData&) const override;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::TeleportTo
public:
    // XP2 declaration 0x2db85f0
    virtual ~TeleportTo();  // virtual slot 0
    // XP2 declaration 0x2db8610
    virtual c6::teleport_operations::TeleportTo::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 17
    // XP2 declaration 0x2db8620  stock game-access
    virtual const c6::teleport_operations::TeleportTo::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 18
#endif // XP2 scaffold
};

struct TeleportToCity : unit_operations::PreviewHandler {
    const World& world;
    explicit TeleportToCity(const World&);
    static Hash GetOperationHash();
    static Id GetOperationType(const ops::Context&);
    static std::unique_ptr<TeleportToCity> Create(const World&);
    static bool Register(Registry&, const World&);
    std::shared_ptr<ops::Parameters> MakeParameters() const override;
    [[nodiscard]] bool CanUnitEverTeleport(const ops::Manager*) const;
    [[nodiscard]] bool IsValidTeleportDestination(const ops::Manager*, PlotCoord) const;
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool,
                  unit_operations::Results* = nullptr) const override;
    void Start(ops::Manager&, const ops::Node&, ops::StartData&) const override;

protected:
    bool CheckTargets(const ops::Manager&, const ops::Operation&, const plot_yield::Plot&,
                      unit_operations::Results*) const;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::TeleportToCity
public:
    // XP2 declaration 0x2db8d70
    virtual ~TeleportToCity();  // virtual slot 0
    // XP2 declaration 0x2db8d90
    virtual c6::teleport_operations::TeleportToCity::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 17
    // XP2 declaration 0x2db8da0  stock game-access
    virtual const c6::teleport_operations::TeleportToCity::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 18
#endif // XP2 scaffold
};

namespace xp1 {
// Alternate registration with the same hash. The base registration is used by default.
struct TeleportToCity final : teleport_operations::TeleportToCity {
    explicit TeleportToCity(const World&);
    static Hash GetOperationHash();
    static Id GetOperationType(const ops::Context&);
    static std::unique_ptr<TeleportToCity> Create(const World&);
    static bool Register(Registry&, const World&);
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool,
                  unit_operations::Results* = nullptr) const override;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP1::TeleportToCity
public:
    // XP2 declaration 0x2dc2000
    virtual ~TeleportToCity();  // virtual slot 0
#endif // XP2 scaffold
};
} // namespace xp1

struct ReBase final : unit_operations::PreviewHandler {
    const World& world;
    explicit ReBase(const World&);
    static Hash GetOperationHash();
    static Id GetOperationType(const ops::Context&);
    static std::unique_ptr<ReBase> Create(const World&);
    static bool Register(Registry&, const World&);
    static bool MakeRequest(const Registry&, PlotCoord, ops::Request&);
    std::shared_ptr<ops::Parameters> MakeParameters() const override;
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool,
                  unit_operations::Results* = nullptr) const override;
    void Start(ops::Manager*, const ops::Node&, ops::StartData&) const;
    // Local adapter for the registry's non-null interface.
    void Start(ops::Manager& actor, const ops::Node& node, ops::StartData& data) const override {
        Start(&actor, node, data);
    }

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::ReBase
public:
    // XP2 declaration 0x2da8260
    virtual ~ReBase();  // virtual slot 0
    // XP2 declaration 0x2da8280
    virtual c6::teleport_operations::ReBase::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 17
    // XP2 declaration 0x2da8290  stock game-access
    virtual const c6::teleport_operations::ReBase::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 18
#endif // XP2 scaffold
};

} // namespace c6::teleport_operations
