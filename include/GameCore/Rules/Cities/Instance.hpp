#pragma once

#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Rules/IInstance.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameCore::Rules { struct Manager; }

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
[[nodiscard]] Instance* Get(const Manager&);

struct Instance final : Shared::Instance, IInstance {
    explicit Instance(const Simulation::DistrictConstruction::World&);
    Instance(const Instance&) = delete;
    Instance& operator=(const Instance&) = delete;
    ~Instance() override;

    const Simulation::DistrictConstruction::World& sites;
    std::uint32_t last_read_version;
    [[nodiscard]] bool IsKindOf(std::uint32_t) const;
    [[nodiscard]] bool IsFinalKindOf(std::uint32_t) const;
    [[nodiscard]] std::uint32_t GetID() const override;
    void Initialize() override;
    void InitializePostLoad() override;
    void Uninitialize() override;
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
