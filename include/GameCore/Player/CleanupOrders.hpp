#pragma once

#include "XP2/Types.hpp"
#include "Data/TypedVariant.hpp"

#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

namespace GameCore::Map::Player::Visibility { struct Instance; }

namespace Simulation::CleanupOrders {
using Builder::Hash;
using Builder::Id;

namespace ops = SkipTurn;

using Property = ::Data::TypedVariant;

struct World {
    GameCore::Map::Improvement::Builder& build;
    GameCore::Game::Fallout::Manager& fallout;
    const GameCore::Map::Player::Visibility::Instance& local_visibility;
    ::Data::TypedVariantMap defaults{};
    std::function<void(GameCore::Unit::Instance&, const GameCore::Map::IInstance::Plot&, Id)> cleared{};

    [[nodiscard]] const Property* FindDefaultProperty(Hash) const;
    [[nodiscard]] const Property* FindProperty(Id player, Hash) const;
    [[nodiscard]] const Property* FindDefaultProperty(Hash section, Hash key) const;
    [[nodiscard]] const Property* FindProperty(Id player, Hash section, Hash key) const;
    [[nodiscard]] const Property& GetDefaultProperty(Hash key) const;
    [[nodiscard]] const Property& GetDefaultProperty(Hash section, Hash key) const;
    [[nodiscard]] const Property& GetProperty(Id player, Hash key) const;
    [[nodiscard]] const Property& GetProperty(Id player, Hash section, Hash key) const;
    [[nodiscard]] ::Data::TypedVariantKeyedContainer& EditDefaultProperties();
    [[nodiscard]] bool IsAllowedToWorkFallout(Id player, Id index) const;
    [[nodiscard]] bool ObserverCanSeePlayer(Id player) const;

    // Keep this world alive and stationary while the builder borrows its rules.
    void BindBuilder() const;
    void RefreshWorker(WorkerPlot&) const;
};

}

namespace GameEffects::Requirements {

// Initialize once. The caller resolves the modifier interfaces and supplies both signal sources.
struct PlotHasFallout final : SimpleRequirement {
    using Changed = std::function<void(Simulation::PlotCoord, Simulation::CleanupOrders::Id, Simulation::CleanupOrders::Id)>;
    using Moved = std::function<void(const GameCore::Unit::Instance&, Simulation::PlotCoord, Simulation::PlotCoord)>;
    std::function<const GameCore::Map::IInstance::Plot*(const Simulation::Requirements::Object&)> plot{};
    std::function<const GameCore::Game::Fallout::Manager*(const Simulation::Requirements::Object&)> game{};
    std::function<std::optional<Simulation::Initialization::Occupant>(const Simulation::Requirements::Object&)> unit{};
    std::function<Simulation::Requirements::Unsubscribe(Changed)> subscribe_changed{};
    std::function<Simulation::Requirements::Unsubscribe(Moved)> subscribe_moved{};

    // Linux XP2 RVA 0x2543620
    PlotHasFallout() = default;
    ~PlotHasFallout() override;
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnFalloutChanged(Simulation::PlotCoord, Simulation::CleanupOrders::Id turns, Simulation::CleanupOrders::Id prevents_work);
    void OnUnitMoved(const GameCore::Unit::Instance&, Simulation::PlotCoord from, Simulation::PlotCoord to);
private:
    Simulation::Requirements::Unsubscribe stop_changed{}, stop_moved{};

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace GameEffects::Requirements

namespace GameCore::Unit::Operations {

struct ClearContamination final : BaseHandler {
    Simulation::CleanupOrders::World& world;
    explicit ClearContamination(Simulation::CleanupOrders::World&);
    static std::unique_ptr<ClearContamination> Create(Simulation::CleanupOrders::World&);
    static bool Register(Simulation::UnitOperations::Registry&, Simulation::CleanupOrders::World&);
    [[nodiscard]] static Simulation::CleanupOrders::Hash GetOperationHash();
    [[nodiscard]] static Simulation::CleanupOrders::Id GetOperationType(const Simulation::SkipTurn::Context&);
    [[nodiscard]] static Simulation::SkipTurn::Request MakeRequest(const Simulation::SkipTurn::Context&);
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const override;
    void Start(Manager&, const Node&, Simulation::SkipTurn::StartData&) const override;

public:
    ~ClearContamination() override;
};

struct Retrain final : BaseHandler {
    Retrain();
    static std::unique_ptr<Retrain> Create();
    static bool Register(Simulation::UnitOperations::Registry&);
    [[nodiscard]] static Simulation::CleanupOrders::Hash GetOperationHash();
    [[nodiscard]] static Simulation::CleanupOrders::Id GetOperationType(const Simulation::SkipTurn::Context&);
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const override;
    void Start(Manager&, const Node&, Simulation::SkipTurn::StartData&) const override;

public:
    ~Retrain() override;
};

} // namespace GameCore::Unit::Operations
