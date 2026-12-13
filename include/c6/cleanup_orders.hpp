#pragma once

#include "c6/builder.hpp"
#include "c6/fallout.hpp"
#include "c6/requirements.hpp"
#include "c6/unit_operations.hpp"

namespace c6::visibility { struct Instance; }

namespace c6::cleanup_orders {
using builder::Hash;
using builder::Id;
using builder::StartingUnit;
namespace ops = skip_turn;

// Only the payload bits inspected by the native boolean conversion are needed.
struct Property {
    std::uint16_t type;
    std::uint64_t bits;
    std::uint32_t flags = 0;
    [[nodiscard]] bool HasFlag(std::uint32_t mask) const;
    [[nodiscard]] bool IsArray() const;
    [[nodiscard]] std::uint16_t GetType() const;
    explicit operator bool() const;
};

struct World {
    builder::World& build;
    world::Fallout& fallout;
    const visibility::Instance& local_visibility;
    std::map<Hash, Property> defaults{};
    std::map<Id, std::map<Hash, Property>> properties{};
    std::function<void(StartingUnit&, const Map::Plot&, Id)> cleared{};

    [[nodiscard]] const Property* FindDefaultProperty(Hash) const;
    [[nodiscard]] const Property* FindProperty(Id player, Hash) const;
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

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotHasFallout
public:
    // XP2 declaration 0x238d830
    virtual ~PlotHasFallout();  // virtual slot 0
    // XP2 declaration 0x238d650
    static const char * GetTypeName();
    // XP2 declaration 0x238d660
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::ClearContamination
public:
    // XP2 declaration 0x2d99fd0
    virtual ~ClearContamination();  // virtual slot 0
#endif // XP2 scaffold
};

struct Retrain final : ops::BaseHandler {
    Retrain();
    static std::unique_ptr<Retrain> Create();
    static bool Register(unit_operations::Registry&);
    [[nodiscard]] static Hash GetOperationHash();
    [[nodiscard]] static Id GetOperationType(const ops::Context&);
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override;
    void Start(ops::Manager&, const ops::Node&, ops::StartData&) const override;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::Retrain
public:
    // XP2 declaration 0x2dab340
    virtual ~Retrain();  // virtual slot 0
#endif // XP2 scaffold
};

} // namespace c6::cleanup_orders
