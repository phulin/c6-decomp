#pragma once

#include "xp2/types.hpp"
#include "Data/typed_variant.hpp"

#include "c6/builder/builder.hpp"
#include "c6/world/fallout.hpp"
#include "c6/requirements/requirements.hpp"
#include "c6/unit_operations/unit_operations.hpp"

namespace c6::visibility { struct Instance; }

namespace c6::cleanup_orders {
using builder::Hash;
using builder::Id;
using builder::StartingUnit;
namespace ops = skip_turn;

using Property = ::Data::TypedVariant;

struct World {
    builder::World& build;
    world::Fallout& fallout;
    const visibility::Instance& local_visibility;
    ::Data::TypedVariantMap defaults{};
    std::function<void(StartingUnit&, const Map::Plot&, Id)> cleared{};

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

// Initialize once. The caller resolves the modifier interfaces and supplies both signal sources.
struct PlotHasFallout final : requirements::SimpleRequirement {
    using Changed = std::function<void(PlotCoord, Id, Id)>;
    using Moved = std::function<void(const StartingUnit&, PlotCoord, PlotCoord)>;
    std::function<const Map::Plot*(const requirements::Object&)> plot{};
    std::function<const world::Fallout*(const requirements::Object&)> game{};
    std::function<std::optional<initialization::Occupant>(const requirements::Object&)> unit{};
    std::function<requirements::Unsubscribe(Changed)> subscribe_changed{};
    std::function<requirements::Unsubscribe(Moved)> subscribe_moved{};

    // Linux XP2 RVA 0x2543620
    PlotHasFallout() = default;
    ~PlotHasFallout() override;
    bool OnInitialize(const requirements::Parameters&) override;
    requirements::State Test() override;
    void OnFalloutChanged(PlotCoord, Id turns, Id prevents_work);
    void OnUnitMoved(const StartingUnit&, PlotCoord from, PlotCoord to);
private:
    requirements::Unsubscribe stop_changed{}, stop_moved{};

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x238d830
    void Destruct();
};

struct ClearContamination final : ops::BaseHandler {
    World& world;
    explicit ClearContamination(World&);
    static std::unique_ptr<ClearContamination> Create(World&);
    static bool Register(unit_operations::Registry&, World&);
    [[nodiscard]] static Hash GetOperationHash();
    [[nodiscard]] static Id GetOperationType(const ops::Context&);
    [[nodiscard]] static ops::Request MakeRequest(const ops::Context&);
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override;
    void Start(ops::Manager&, const ops::Node&, ops::StartData&) const override;

public:
    ~ClearContamination() override;
};

struct Retrain final : ops::BaseHandler {
    Retrain();
    static std::unique_ptr<Retrain> Create();
    static bool Register(unit_operations::Registry&);
    [[nodiscard]] static Hash GetOperationHash();
    [[nodiscard]] static Id GetOperationType(const ops::Context&);
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override;
    void Start(ops::Manager&, const ops::Node&, ops::StartData&) const override;

public:
    ~Retrain() override;
};

} // namespace c6::cleanup_orders
