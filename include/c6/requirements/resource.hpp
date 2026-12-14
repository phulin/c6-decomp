#pragma once

#include "c6/requirements/player.hpp"

#include <map>
#include <span>

namespace c6 {
class PlayerResources;
enum class ResourceOwnership : std::int32_t;
struct GrowthPlots;
namespace found_city { struct Record; }
namespace plot_yield { struct Plot; struct Rules; }
}

namespace c6::requirements {

struct ResourceQueries {
    using Int = std::int32_t;
    const plot_yield::Rules& plots;
    std::map<Int, const PlayerResources*> stock{};
    std::map<Int, std::span<const GrowthPlots>> cities{};
    Signal<const PlayerView*, Int> visibility{};
    Signal<const PlayerView*, Int, ResourceOwnership, Int> resources{};
    Signal<const plot_yield::Plot*> constructed{}, destroyed{}, pillaged{}, repaired{};
    Signal<Int, const found_city::Record*> conquered{};
    Signal<Int, Int> enacted{}, expired{}, reneged{};
};

class ResourceRequirement : public PlayerRequirement {
public:
    ResourceRequirement(PlayerQueries queries, ResourceQueries& resources)
        : PlayerRequirement(std::move(queries)), resources_(resources) {}
protected:
    using Int = std::int32_t;
    ResourceQueries& resources_;
    const PlayerResources* Stock(const PlayerView*) const;
};

class PlayerHasDesiredLuxury final : public ResourceRequirement {
public:
    // Linux XP2 RVA 0x2523750
    PlayerHasDesiredLuxury(PlayerQueries queries, ResourceQueries& resources)
        : ResourceRequirement(std::move(queries), resources) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnLuxuriesChanged(const plot_yield::Plot*);
    void OnTradeDealChanged(Int, Int);

};

class ResourceTypeRequirement : public ResourceRequirement {
public:
    ResourceTypeRequirement(PlayerQueries queries, ResourceQueries& resources, Int resource)
        : ResourceRequirement(std::move(queries), resources), type_(resource) {}
protected:
    Int type_;
    bool Matches(const PlayerView*, Int) const;
};

class PlayerHasResourceVisibility final : public ResourceTypeRequirement {
public:
    // Linux XP2 RVA 0x25294d0
    PlayerHasResourceVisibility(PlayerQueries queries, ResourceQueries& resources, Int resource)
        : ResourceTypeRequirement(std::move(queries), resources, resource) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerResourceVisibilityChanged(const PlayerView*, Int);

};

class PlayerHasResourceOwned final : public ResourceTypeRequirement {
public:
    // Linux XP2 RVA 0x25c74d0
    PlayerHasResourceOwned(PlayerQueries queries, ResourceQueries& resources, Int resource)
        : ResourceTypeRequirement(std::move(queries), resources, resource) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerResourcesChanged(const PlayerView*, Int);

};

class PlayerHasResourceImproved final : public ResourceTypeRequirement {
public:
    // Linux XP2 RVA 0x2631460
    PlayerHasResourceImproved(PlayerQueries queries, ResourceQueries& resources, Int resource)
        : ResourceTypeRequirement(std::move(queries), resources, resource) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerResourcesChanged(const PlayerView*, Int);

};

} // namespace c6::requirements
