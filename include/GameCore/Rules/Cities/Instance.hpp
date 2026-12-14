#pragma once

#include "GameCore/Map/IInstance.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace c6::district_placement { struct World; }
namespace c6::found_city { struct Record; }

namespace c6::rules::cities {

namespace shared {
struct Instance {
    Instance();
    [[nodiscard]] static const found_city::Record* GetNearestPlayerCity(
        const district_placement::World&, std::int32_t player, PlotCoord location, std::int32_t max_distance);
};
} // namespace shared

struct Instance;
struct DeleteInstance {
    void operator()(Instance*) const;
};
using Owner = std::unique_ptr<Instance, DeleteInstance>;
[[nodiscard]] Instance* Get(const Owner&);

struct Instance : shared::Instance {
    explicit Instance(const district_placement::World&);
    Instance(const Instance&) = delete;
    Instance& operator=(const Instance&) = delete;
    ~Instance();

    const district_placement::World& sites;
    std::uint32_t last_read_version;
    [[nodiscard]] bool IsKindOf(std::uint32_t) const;
    [[nodiscard]] bool IsFinalKindOf(std::uint32_t) const;
    [[nodiscard]] std::uint32_t GetID() const;
    void Initialize();
    void InitializePostLoad();
    void Uninitialize(Owner&);
    void Read(std::istream&);
    void Write(std::ostream&);
    void SubscribeToSignals();
    void UnsubscribeFromSignals();
    void OnPlotSubmergedStateChanged(const PlotCoord&, bool);
    [[nodiscard]] std::int32_t GetCanalWonderDirection(const Map::Plot& site) const;

private:
    requirements::Unsubscribe ownership{}, submerged{};
    // Message::Handle move assignment leaves the old subscription active.
    // Retain it for safe cleanup when the receiver is destroyed.
    std::vector<requirements::Unsubscribe> superseded{};
};

} // namespace c6::rules::cities
