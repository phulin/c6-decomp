#pragma once

#include "GameCore/Map/IInstance.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace Simulation::DistrictConstruction { struct World; }
namespace GameCore::City { struct Instance; }

namespace GameCore::Rules::Cities {

namespace Shared {
struct Instance {
    Instance();
    [[nodiscard]] static const GameCore::City::Instance* GetNearestPlayerCity(
        const Simulation::DistrictConstruction::World&, std::int32_t player, Simulation::PlotCoord location, std::int32_t max_distance);
};
} // namespace Shared

struct Instance;
} // namespace GameCore::Rules::Cities

namespace Simulation::Rules::Cities {
struct DeleteInstance {
    void operator()(GameCore::Rules::Cities::Instance*) const;
};
using Owner = std::unique_ptr<GameCore::Rules::Cities::Instance, DeleteInstance>;
} // namespace Simulation::Rules::Cities

namespace GameCore::Rules::Cities {
[[nodiscard]] Instance* Get(const Simulation::Rules::Cities::Owner&);

struct Instance : Shared::Instance {
    explicit Instance(const Simulation::DistrictConstruction::World&);
    Instance(const Instance&) = delete;
    Instance& operator=(const Instance&) = delete;
    ~Instance();

    const Simulation::DistrictConstruction::World& sites;
    std::uint32_t last_read_version;
    [[nodiscard]] bool IsKindOf(std::uint32_t) const;
    [[nodiscard]] bool IsFinalKindOf(std::uint32_t) const;
    [[nodiscard]] std::uint32_t GetID() const;
    void Initialize();
    void InitializePostLoad();
    void Uninitialize(Simulation::Rules::Cities::Owner&);
    void Read(std::istream&);
    void Write(std::ostream&);
    void SubscribeToSignals();
    void UnsubscribeFromSignals();
    void OnPlotSubmergedStateChanged(const Simulation::PlotCoord&, bool);
    [[nodiscard]] std::int32_t GetCanalWonderDirection(const GameCore::Map::IInstance::Plot& site) const;

private:
    Simulation::Requirements::Unsubscribe ownership{}, submerged{};
    // Message::Handle move assignment leaves the old subscription active.
    // Retain it for safe cleanup when the receiver is destroyed.
    std::vector<Simulation::Requirements::Unsubscribe> superseded{};
};

} // namespace GameCore::Rules::Cities
