#pragma once

#include "XP2/Types.hpp"
#include "GameCore/City/Founding.hpp"

#include "GameCore/Unit/Rebase.hpp"
#include "GameCore/City/Training.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/City/BuildQueue/Wonders.hpp"

namespace Simulation::Initialization { struct UnitType; }
namespace Simulation::TeleportOperations {

using UnitOperations::Hash;
using UnitOperations::Id;
using UnitOperations::Registry;
namespace ops = SkipTurn;

inline constexpr Hash targets = 0x7341ab55;

[[nodiscard]] Id GetFeatureType(const PlotYield::Plot&);
[[nodiscard]] bool IsImpassable(const PlotYield::Plot&);
[[nodiscard]] bool IsCity(const PlotYield::Plot&, const GameCore::AI::ValueManager&);
[[nodiscard]] GameCore::Player::ComponentID GetOwningCity(const PlotYield::Plot&);
[[nodiscard]] const GameCore::City::Instance* FindSlot(const FoundCity::Player::List&, Hash);
[[nodiscard]] const GameCore::City::Instance* FindCity(const FoundCity::Player&, Hash);
[[nodiscard]] bool IsSpy(const Initialization::UnitType&);
[[nodiscard]] Id GetOperation(const ops::Operations&);

// Keep the plot rules, formation views, district spans and operation managers live.
// The map rules share the builder's city, unit, terrain and landmass stores.
struct World {
    Wonders::World& terrain;
    const TrainingDistricts& districts;
    std::function<const GameCore::Rules::Players::Shared::Instance&(const GameCore::Unit::Operations::Manager&)> placement{};
    std::function<Rebase&(Id owner)> bases{};
    std::function<void(GameCore::Unit::Operations::Manager&)> refresh{}; // Rebind formation and cache after a split.
    std::set<Id> teleport_types{}; // Unit definition property 0x3f9140c1 resolves to true.

    void Register(Registry&) const;
    [[nodiscard]] GameCore::Player::ComponentID GetCity(PlotCoord) const;
    [[nodiscard]] const GameCore::City::Instance* GetCity(Id owner, Hash id) const;
    [[nodiscard]] const GameCore::City::Instance* GetCityAt(PlotCoord) const;
    // Teleport placement for deployed units, using options 0 or 8.
    Id SetUnit(GameCore::Unit::Operations::Manager&, PlotCoord, Hash options, Hash validate) const;
};

}

namespace GameCore::Unit::Operations {

struct TeleportTo final : BaseHandler {
    static GameCore::SharedParameters::SingleLocation* EditParameters(Simulation::SkipTurn::Parameters*);
    static const GameCore::SharedParameters::SingleLocation* GetParameters(const Simulation::SkipTurn::Parameters*);
    const Simulation::TeleportOperations::World& world;
    explicit TeleportTo(const Simulation::TeleportOperations::World&);
    static Simulation::TeleportOperations::Hash GetOperationHash();
    static Simulation::TeleportOperations::Id GetOperationType(const Simulation::SkipTurn::Context&);
    static std::unique_ptr<TeleportTo> Create(const Simulation::TeleportOperations::World&);
    static bool Register(Simulation::UnitOperations::Registry&, const Simulation::TeleportOperations::World&);
    static bool MakeRequest(const Simulation::UnitOperations::Registry&, Simulation::PlotCoord, Simulation::SkipTurn::Request&);
    std::shared_ptr<Simulation::SkipTurn::Parameters> MakeParameters() const override;
    [[nodiscard]] bool CanUnitEverTeleport(const Manager*) const;
    [[nodiscard]] bool IsValidTeleportDestination(const Manager*, const GameCore::Map::IInstance::Plot*) const;
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const override;
    void Start(Manager&, const Node&, Simulation::SkipTurn::StartData&) const override;

public:
    ~TeleportTo() override;
};

struct TeleportToCity : Simulation::UnitOperations::PreviewHandler {
    static GameCore::SharedParameters::SingleLocation* EditParameters(Simulation::SkipTurn::Parameters*);
    static const GameCore::SharedParameters::SingleLocation* GetParameters(const Simulation::SkipTurn::Parameters*);
    const Simulation::TeleportOperations::World& world;
    explicit TeleportToCity(const Simulation::TeleportOperations::World&);
    static Simulation::TeleportOperations::Hash GetOperationHash();
    static Simulation::TeleportOperations::Id GetOperationType(const Simulation::SkipTurn::Context&);
    static std::unique_ptr<TeleportToCity> Create(const Simulation::TeleportOperations::World&);
    static bool Register(Simulation::UnitOperations::Registry&, const Simulation::TeleportOperations::World&);
    std::shared_ptr<Simulation::SkipTurn::Parameters> MakeParameters() const override;
    [[nodiscard]] bool CanUnitEverTeleport(const Manager*) const;
    [[nodiscard]] bool IsValidTeleportDestination(const Manager*, Simulation::PlotCoord) const;
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool,
                  Simulation::UnitOperations::Results* = nullptr) const override;
    void Start(Manager&, const Node&, Simulation::SkipTurn::StartData&) const override;

protected:
    bool CheckTargets(const Manager&, const Simulation::SkipTurn::Operation&, const Simulation::PlotYield::Plot&,
                      Simulation::UnitOperations::Results*) const;

public:
    ~TeleportToCity() override;
};

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations::XP1 {

// Alternate registration with the same hash. The base registration is used by default.
struct TeleportToCity final : GameCore::Unit::Operations::TeleportToCity {
    explicit TeleportToCity(const Simulation::TeleportOperations::World&);
    static Simulation::TeleportOperations::Hash GetOperationHash();
    static Simulation::TeleportOperations::Id GetOperationType(const Simulation::SkipTurn::Context&);
    static std::unique_ptr<TeleportToCity> Create(const Simulation::TeleportOperations::World&);
    static bool Register(Simulation::UnitOperations::Registry&, const Simulation::TeleportOperations::World&);
    bool CanStart(const GameCore::Unit::Operations::Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool,
                  Simulation::UnitOperations::Results* = nullptr) const override;

public:
    ~TeleportToCity() override;
};

} // namespace GameCore::Unit::Operations::XP1

namespace GameCore::Unit::Operations {

struct ReBase final : Simulation::UnitOperations::PreviewHandler {
    static GameCore::SharedParameters::SingleLocation* EditParameters(Simulation::SkipTurn::Parameters*);
    static const GameCore::SharedParameters::SingleLocation* GetParameters(const Simulation::SkipTurn::Parameters*);
    const Simulation::TeleportOperations::World& world;
    explicit ReBase(const Simulation::TeleportOperations::World&);
    static Simulation::TeleportOperations::Hash GetOperationHash();
    static Simulation::TeleportOperations::Id GetOperationType(const Simulation::SkipTurn::Context&);
    static std::unique_ptr<ReBase> Create(const Simulation::TeleportOperations::World&);
    static bool Register(Simulation::UnitOperations::Registry&, const Simulation::TeleportOperations::World&);
    static bool MakeRequest(const Simulation::UnitOperations::Registry&, Simulation::PlotCoord, Simulation::SkipTurn::Request&);
    std::shared_ptr<Simulation::SkipTurn::Parameters> MakeParameters() const override;
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool,
                  Simulation::UnitOperations::Results* = nullptr) const override;
    void Start(Manager*, const Node&, Simulation::SkipTurn::StartData&) const;
    // Local adapter for the registry's non-null interface.
    void Start(Manager& actor, const Node& node, Simulation::SkipTurn::StartData& data) const override;

public:
    ~ReBase() override;
};

} // namespace GameCore::Unit::Operations
