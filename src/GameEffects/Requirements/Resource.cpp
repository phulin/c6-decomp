#include "GameEffects/Requirements/Resource.hpp"
#include "GameCore/Player/Instance.hpp"

#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Resources.hpp"

namespace Simulation::Requirements {

ResourceRequirement::ResourceRequirement(PlayerQueries queries, ResourceQueries& resources)
    : PlayerRequirement(std::move(queries)), resources_(resources) {}

ResourceTypeRequirement::ResourceTypeRequirement(PlayerQueries queries, ResourceQueries& resources, Int resource)
    : ResourceRequirement(std::move(queries), resources), type_(resource) {}

const GameCore::Player::Resources* ResourceRequirement::Stock(const PlayerView* p) const {
    if (!p) return nullptr;
    const auto it = resources_.stock.find(p->player.id);
    return it == resources_.stock.end() ? nullptr : it->second;
}

bool ResourceTypeRequirement::Matches(const PlayerView* player, Int resource) const {
    const auto* owner = ResolvePlayer(GetContext());
    return player && owner && &owner->player == &player->player && resource == type_;
}

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2523750
PlayerHasDesiredLuxury::PlayerHasDesiredLuxury(
    Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::ResourceQueries& resources)
    : Simulation::Requirements::ResourceRequirement(std::move(queries), resources) {}

// Linux XP2 RVA 0x25294d0
PlayerHasResourceVisibility::PlayerHasResourceVisibility(
    Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::ResourceQueries& resources,
    Int resource)
    : Simulation::Requirements::ResourceTypeRequirement(std::move(queries), resources, resource) {}

// Linux XP2 RVA 0x25c74d0
PlayerHasResourceOwned::PlayerHasResourceOwned(
    Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::ResourceQueries& resources,
    Int resource)
    : Simulation::Requirements::ResourceTypeRequirement(std::move(queries), resources, resource) {}

// Linux XP2 RVA 0x2631460
PlayerHasResourceImproved::PlayerHasResourceImproved(
    Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::ResourceQueries& resources,
    Int resource)
    : Simulation::Requirements::ResourceTypeRequirement(std::move(queries), resources, resource) {}

// Linux XP2 RVA 0x23811d0
bool PlayerHasDesiredLuxury::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    handles_[0] = resources_.constructed.Subscribe(
        // Linux XP2 RVA 0x2401bd0
        [this](const Simulation::PlotYield::Plot* p) { OnLuxuriesChanged(p); });
    handles_[1] = resources_.destroyed.Subscribe(
        // Linux XP2 RVA 0x2401cb0
        [this](const Simulation::PlotYield::Plot* p) { OnLuxuriesChanged(p); });
    // Linux XP2 RVA 0x2401d90
    auto changed = [this](const Simulation::PlotYield::Plot* p) { OnLuxuriesChanged(p); };
    handles_[2] = resources_.pillaged.Subscribe(changed);
    handles_[3] = resources_.repaired.Subscribe(changed);
    handles_[4] = resources_.conquered.Subscribe(
        // Linux XP2 RVA 0x2401e70
        [this](Int, const GameCore::City::Instance* city) {
            const auto& rules = resources_.plots;
            const auto* p = city ? rules.map.GetPlot(city->identity.location) : nullptr;
            OnLuxuriesChanged(p ? &rules.plots.at(p->index) : nullptr);
        });
    handles_[5] = resources_.enacted.Subscribe(
        // Linux XP2 RVA 0x2401f60
        [this](Int a, Int b) { OnTradeDealChanged(a, b); });
    // Linux XP2 RVA 0x2402040
    auto item = [this](Int a, Int b) { OnTradeDealChanged(a, b); };
    handles_[6] = resources_.expired.Subscribe(item);
    handles_[7] = resources_.reneged.Subscribe(item);
    return true;
}

// Linux XP2 RVA 0x23817d0
GameEffects::RequirementState PlayerHasDesiredLuxury::Test() {
    const auto* context = Stock(ResolvePlayer(GetContext()));
    const auto* subject = Stock(ResolvePlayer(GetSubject()));
    if (!context || !subject) return GameEffects::RequirementState::NotMet;
    constexpr std::uint32_t luxury = 0xa9f06a65;
    const auto& definitions = resources_.plots.defs.resources;
    for (std::size_t i = 0; i < definitions.size(); ++i) {
        if (Simulation::GrowthPlots::GetResourceClassTypeHash(definitions[i]) != luxury) continue;
        const Int id = static_cast<Int>(i);
        if (context->GetAvailableResourceAmount(id, true) == 0 &&
            subject->GetAvailableResourceAmount(id, true) > 0) return GameEffects::RequirementState::Met;
    }
    return GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23818f0
void PlayerHasDesiredLuxury::OnLuxuriesChanged(const Simulation::PlotYield::Plot* plot) {
    const auto* a = ResolvePlayer(GetContext());
    const auto* b = ResolvePlayer(GetSubject());
    if (a && b && plot && (plot->owner == a->player.id || plot->owner == b->player.id)) Invalidate();
}

// Linux XP2 RVA 0x2381990
void PlayerHasDesiredLuxury::OnTradeDealChanged(Int first, Int second) {
    const auto* a = ResolvePlayer(GetContext());
    const auto* b = ResolvePlayer(GetSubject());
    if (a && b && (a->player.id == first || a->player.id == second ||
                   b->player.id == first || b->player.id == second)) Invalidate();
}

// Linux XP2 RVA 0x2384ef0
bool PlayerHasResourceVisibility::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    handles_[0] = resources_.visibility.Subscribe(
        // Linux XP2 RVA 0x2403a30
        [this](const Simulation::Requirements::PlayerView* p, Int type) { OnPlayerResourceVisibilityChanged(p, type); });
    return true;
}

// Linux XP2 RVA 0x2385080
GameEffects::RequirementState PlayerHasResourceVisibility::Test() {
    const auto* owner = ResolvePlayer(GetContext());
    const auto& rules = resources_.plots;
    const auto* p = owner ? rules.players.GetValidPlayer(owner->player.id) : nullptr;
    return p && rules.IsResourceVisible(*p, type_) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23850d0
void PlayerHasResourceVisibility::OnPlayerResourceVisibilityChanged(const Simulation::Requirements::PlayerView* p, Int type) {
    if (Matches(p, type)) Invalidate();
}

// Linux XP2 RVA 0x23be420
bool PlayerHasResourceOwned::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    handles_[0] = resources_.resources.Subscribe(
        // Linux XP2 RVA 0x2414860
        [this](const Simulation::Requirements::PlayerView* p, Int type, Simulation::ResourceOwnership, Int) { OnPlayerResourcesChanged(p, type); });
    return true;
}

// Linux XP2 RVA 0x23be5b0
GameEffects::RequirementState PlayerHasResourceOwned::Test() {
    const auto* stock = Stock(ResolvePlayer(GetContext()));
    return stock && stock->HasResource(type_, Simulation::ResourceOwnership::Owned) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23be600
void PlayerHasResourceOwned::OnPlayerResourcesChanged(const Simulation::Requirements::PlayerView* player, Int type) {
    if (Matches(player, type)) Invalidate();
}

// Linux XP2 RVA 0x23f30b0
bool PlayerHasResourceImproved::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    handles_[0] = resources_.resources.Subscribe(
        // Linux XP2 RVA 0x241a6e0
        [this](const Simulation::Requirements::PlayerView* p, Int type, Simulation::ResourceOwnership, Int) { OnPlayerResourcesChanged(p, type); });
    return true;
}

// Linux XP2 RVA 0x23f3240
GameEffects::RequirementState PlayerHasResourceImproved::Test() {
    const auto* p = ResolvePlayer(GetContext());
    if (!p) return GameEffects::RequirementState::NotMet;
    const auto cities = resources_.cities.find(p->player.id);
    if (cities != resources_.cities.end()) {
        for (const auto& area : cities->second)
            if (area.CountLocalResourceTypes(type_, true) > 0) return GameEffects::RequirementState::Met;
    }
    return GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23f3330
void PlayerHasResourceImproved::OnPlayerResourcesChanged(const Simulation::Requirements::PlayerView* p, Int type) {
    if (Matches(p, type)) Invalidate();
}

// Linux XP2 RVA 0x23811b0
const char* PlayerHasDesiredLuxury::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_DESIRED_LUXURY"; }

// Linux XP2 RVA 0x23811c0
void PlayerHasDesiredLuxury::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23f3090
const char* PlayerHasResourceImproved::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_RESOURCE_IMPROVED"; }

// Linux XP2 RVA 0x23f30a0
void PlayerHasResourceImproved::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23be400
const char* PlayerHasResourceOwned::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_RESOURCE_OWNED"; }

// Linux XP2 RVA 0x23be410
void PlayerHasResourceOwned::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2384ed0
const char* PlayerHasResourceVisibility::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_RESOURCE_VISIBILITY"; }

// Linux XP2 RVA 0x2384ee0
void PlayerHasResourceVisibility::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Requirements
