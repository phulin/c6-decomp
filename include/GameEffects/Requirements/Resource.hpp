#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/Player.hpp"

#include <map>
#include <span>

namespace GameCore::Player { class Resources; }

namespace Simulation {
enum class ResourceOwnership : std::int32_t;
struct GrowthPlots;
}

namespace GameCore::City { struct Instance; }
namespace Simulation::PlotYield { struct Plot; }
namespace GameCore::Map::Improvement { struct Yields; }

namespace Simulation::Requirements {

struct ResourceQueries {
    using Int = std::int32_t;
    const GameCore::Map::Improvement::Yields& plots;
    std::map<Int, const GameCore::Player::Resources*> stock{};
    std::map<Int, std::span<const GrowthPlots>> cities{};
    Signal<const PlayerView*, Int> visibility{};
    Signal<const PlayerView*, Int, ResourceOwnership, Int> resources{};
    Signal<const PlotYield::Plot*> constructed{}, destroyed{}, pillaged{}, repaired{};
    Signal<Int, const GameCore::City::Instance*> conquered{};
    Signal<Int, Int> enacted{}, expired{}, reneged{};
};

class ResourceRequirement : public PlayerRequirement {
public:
    ResourceRequirement(PlayerQueries queries, ResourceQueries& resources)
        : PlayerRequirement(std::move(queries)), resources_(resources) {}
protected:
    using Int = std::int32_t;
    ResourceQueries& resources_;
    const GameCore::Player::Resources* Stock(const PlayerView*) const;
};

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2381640
// Linux XP2 RVA 0x23817b0
class PlayerHasDesiredLuxury final : public Simulation::Requirements::ResourceRequirement {
public:
    // Linux XP2 RVA 0x2523750
    PlayerHasDesiredLuxury(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::ResourceQueries& resources)
        : Simulation::Requirements::ResourceRequirement(std::move(queries), resources) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnLuxuriesChanged(const Simulation::PlotYield::Plot*);
    void OnTradeDealChanged(Int, Int);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace GameEffects::Requirements

namespace Simulation::Requirements {

class ResourceTypeRequirement : public ResourceRequirement {
public:
    ResourceTypeRequirement(PlayerQueries queries, ResourceQueries& resources, Int resource)
        : ResourceRequirement(std::move(queries), resources), type_(resource) {}
protected:
    Int type_;
    bool Matches(const PlayerView*, Int) const;
};

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2385000
// Linux XP2 RVA 0x2385060
class PlayerHasResourceVisibility final : public Simulation::Requirements::ResourceTypeRequirement {
public:
    // Linux XP2 RVA 0x25294d0
    PlayerHasResourceVisibility(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::ResourceQueries& resources, Int resource)
        : Simulation::Requirements::ResourceTypeRequirement(std::move(queries), resources, resource) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnPlayerResourceVisibilityChanged(const Simulation::Requirements::PlayerView*, Int);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23be530
// Linux XP2 RVA 0x23be590
class PlayerHasResourceOwned final : public Simulation::Requirements::ResourceTypeRequirement {
public:
    // Linux XP2 RVA 0x25c74d0
    PlayerHasResourceOwned(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::ResourceQueries& resources, Int resource)
        : Simulation::Requirements::ResourceTypeRequirement(std::move(queries), resources, resource) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnPlayerResourcesChanged(const Simulation::Requirements::PlayerView*, Int);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23f31c0
// Linux XP2 RVA 0x23f3220
class PlayerHasResourceImproved final : public Simulation::Requirements::ResourceTypeRequirement {
public:
    // Linux XP2 RVA 0x2631460
    PlayerHasResourceImproved(Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::ResourceQueries& resources, Int resource)
        : Simulation::Requirements::ResourceTypeRequirement(std::move(queries), resources, resource) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnPlayerResourcesChanged(const Simulation::Requirements::PlayerView*, Int);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace GameEffects::Requirements
