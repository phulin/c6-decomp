#pragma once

#include "c6/player_requirements.hpp"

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

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasDesiredLuxury
public:
    // XP2 declaration 0x2381640
    // XP2 declaration 0x23817b0
    virtual ~PlayerHasDesiredLuxury();  // virtual slot 0
    // XP2 declaration 0x23811b0
    static const char * GetTypeName();
    // XP2 declaration 0x23811c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasResourceVisibility
public:
    // XP2 declaration 0x2385000
    // XP2 declaration 0x2385060
    virtual ~PlayerHasResourceVisibility();  // virtual slot 0
    // XP2 declaration 0x2384ed0
    static const char * GetTypeName();
    // XP2 declaration 0x2384ee0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class PlayerHasResourceOwned final : public ResourceTypeRequirement {
public:
    // Linux XP2 RVA 0x25c74d0
    PlayerHasResourceOwned(PlayerQueries queries, ResourceQueries& resources, Int resource)
        : ResourceTypeRequirement(std::move(queries), resources, resource) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerResourcesChanged(const PlayerView*, Int);

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasResourceOwned
public:
    // XP2 declaration 0x23be530
    // XP2 declaration 0x23be590
    virtual ~PlayerHasResourceOwned();  // virtual slot 0
    // XP2 declaration 0x23be400
    static const char * GetTypeName();
    // XP2 declaration 0x23be410
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class PlayerHasResourceImproved final : public ResourceTypeRequirement {
public:
    // Linux XP2 RVA 0x2631460
    PlayerHasResourceImproved(PlayerQueries queries, ResourceQueries& resources, Int resource)
        : ResourceTypeRequirement(std::move(queries), resources, resource) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerResourcesChanged(const PlayerView*, Int);

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasResourceImproved
public:
    // XP2 declaration 0x23f31c0
    // XP2 declaration 0x23f3220
    virtual ~PlayerHasResourceImproved();  // virtual slot 0
    // XP2 declaration 0x23f3090
    static const char * GetTypeName();
    // XP2 declaration 0x23f30a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::requirements
