#include "c6/resource_requirements.hpp"

#include "c6/found_city.hpp"
#include "c6/plot_yield.hpp"
#include "c6/stockpile.hpp"

namespace c6::requirements {

const PlayerResources* ResourceRequirement::Stock(const PlayerView* p) const {
    if (!p) return nullptr;
    const auto it = resources_.stock.find(p->player.id);
    return it == resources_.stock.end() ? nullptr : it->second;
}

bool ResourceTypeRequirement::Matches(const PlayerView* player, Int resource) const {
    const auto* owner = ResolvePlayer(GetContext());
    return player && owner && &owner->player == &player->player && resource == type_;
}

// Linux XP2 RVA 0x23811d0
bool PlayerHasDesiredLuxury::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = resources_.constructed.Subscribe(
        // Linux XP2 RVA 0x2401bd0
        [this](const plot_yield::Plot* p) { OnLuxuriesChanged(p); });
    handles_[1] = resources_.destroyed.Subscribe(
        // Linux XP2 RVA 0x2401cb0
        [this](const plot_yield::Plot* p) { OnLuxuriesChanged(p); });
    // Linux XP2 RVA 0x2401d90
    auto changed = [this](const plot_yield::Plot* p) { OnLuxuriesChanged(p); };
    handles_[2] = resources_.pillaged.Subscribe(changed);
    handles_[3] = resources_.repaired.Subscribe(changed);
    handles_[4] = resources_.conquered.Subscribe(
        // Linux XP2 RVA 0x2401e70
        [this](Int, const found_city::Record* city) {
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
State PlayerHasDesiredLuxury::Test() {
    const auto* context = Stock(ResolvePlayer(GetContext()));
    const auto* subject = Stock(ResolvePlayer(GetSubject()));
    if (!context || !subject) return NotMet;
    constexpr std::uint32_t luxury = 0xa9f06a65;
    const auto& definitions = resources_.plots.defs.resources;
    for (std::size_t i = 0; i < definitions.size(); ++i) {
        if (GrowthPlots::GetResourceClassTypeHash(definitions[i]) != luxury) continue;
        const Int id = static_cast<Int>(i);
        if (context->GetAvailableResourceAmount(id, true) == 0 &&
            subject->GetAvailableResourceAmount(id, true) > 0) return Met;
    }
    return NotMet;
}

// Linux XP2 RVA 0x23818f0
void PlayerHasDesiredLuxury::OnLuxuriesChanged(const plot_yield::Plot* plot) {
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
bool PlayerHasResourceVisibility::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = resources_.visibility.Subscribe(
        // Linux XP2 RVA 0x2403a30
        [this](const PlayerView* p, Int type) { OnPlayerResourceVisibilityChanged(p, type); });
    return true;
}

// Linux XP2 RVA 0x2385080
State PlayerHasResourceVisibility::Test() {
    const auto* owner = ResolvePlayer(GetContext());
    const auto& rules = resources_.plots;
    const auto* p = owner ? rules.players.GetValidPlayer(owner->player.id) : nullptr;
    return p && rules.IsResourceVisible(*p, type_) ? Met : NotMet;
}

// Linux XP2 RVA 0x23850d0
void PlayerHasResourceVisibility::OnPlayerResourceVisibilityChanged(const PlayerView* p, Int type) {
    if (Matches(p, type)) Invalidate();
}

// Linux XP2 RVA 0x23be420
bool PlayerHasResourceOwned::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = resources_.resources.Subscribe(
        // Linux XP2 RVA 0x2414860
        [this](const PlayerView* p, Int type, ResourceOwnership, Int) { OnPlayerResourcesChanged(p, type); });
    return true;
}

// Linux XP2 RVA 0x23be5b0
State PlayerHasResourceOwned::Test() {
    const auto* stock = Stock(ResolvePlayer(GetContext()));
    return stock && stock->HasResource(type_, ResourceOwnership::Owned) ? Met : NotMet;
}

// Linux XP2 RVA 0x23be600
void PlayerHasResourceOwned::OnPlayerResourcesChanged(const PlayerView* player, Int type) {
    if (Matches(player, type)) Invalidate();
}

// Linux XP2 RVA 0x23f30b0
bool PlayerHasResourceImproved::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = resources_.resources.Subscribe(
        // Linux XP2 RVA 0x241a6e0
        [this](const PlayerView* p, Int type, ResourceOwnership, Int) { OnPlayerResourcesChanged(p, type); });
    return true;
}

// Linux XP2 RVA 0x23f3240
State PlayerHasResourceImproved::Test() {
    const auto* p = ResolvePlayer(GetContext());
    if (!p) return NotMet;
    const auto cities = resources_.cities.find(p->player.id);
    if (cities != resources_.cities.end()) {
        for (const auto& area : cities->second)
            if (area.CountLocalResourceTypes(type_, true) > 0) return Met;
    }
    return NotMet;
}

// Linux XP2 RVA 0x23f3330
void PlayerHasResourceImproved::OnPlayerResourcesChanged(const PlayerView* p, Int type) {
    if (Matches(p, type)) Invalidate();
}

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasDesiredLuxury
// XP2 pending 0x2523750
c6::requirements::PlayerHasDesiredLuxury::PlayerHasDesiredLuxury() {
    throw "TODO: reconstruct 0x2523750";
}
// XP2 pending 0x2381640
c6::requirements::PlayerHasDesiredLuxury::~PlayerHasDesiredLuxury() {
    throw "TODO: reconstruct 0x2381640";
}
// XP2 pending 0x23817b0
c6::requirements::PlayerHasDesiredLuxury::~PlayerHasDesiredLuxury() {
    throw "TODO: reconstruct 0x23817b0";
}
// XP2 pending 0x23811b0
const char * c6::requirements::PlayerHasDesiredLuxury::GetTypeName() {
    throw "TODO: reconstruct 0x23811b0";
}
// XP2 pending 0x23811c0
void c6::requirements::PlayerHasDesiredLuxury::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23811c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasResourceImproved
// XP2 pending 0x2631460
c6::requirements::PlayerHasResourceImproved::PlayerHasResourceImproved() {
    throw "TODO: reconstruct 0x2631460";
}
// XP2 pending 0x23f31c0
c6::requirements::PlayerHasResourceImproved::~PlayerHasResourceImproved() {
    throw "TODO: reconstruct 0x23f31c0";
}
// XP2 pending 0x23f3220
c6::requirements::PlayerHasResourceImproved::~PlayerHasResourceImproved() {
    throw "TODO: reconstruct 0x23f3220";
}
// XP2 pending 0x23f3090
const char * c6::requirements::PlayerHasResourceImproved::GetTypeName() {
    throw "TODO: reconstruct 0x23f3090";
}
// XP2 pending 0x23f30a0
void c6::requirements::PlayerHasResourceImproved::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23f30a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasResourceOwned
// XP2 pending 0x25c74d0
c6::requirements::PlayerHasResourceOwned::PlayerHasResourceOwned() {
    throw "TODO: reconstruct 0x25c74d0";
}
// XP2 pending 0x23be530
c6::requirements::PlayerHasResourceOwned::~PlayerHasResourceOwned() {
    throw "TODO: reconstruct 0x23be530";
}
// XP2 pending 0x23be590
c6::requirements::PlayerHasResourceOwned::~PlayerHasResourceOwned() {
    throw "TODO: reconstruct 0x23be590";
}
// XP2 pending 0x23be400
const char * c6::requirements::PlayerHasResourceOwned::GetTypeName() {
    throw "TODO: reconstruct 0x23be400";
}
// XP2 pending 0x23be410
void c6::requirements::PlayerHasResourceOwned::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23be410";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasResourceVisibility
// XP2 pending 0x25294d0
c6::requirements::PlayerHasResourceVisibility::PlayerHasResourceVisibility() {
    throw "TODO: reconstruct 0x25294d0";
}
// XP2 pending 0x2385000
c6::requirements::PlayerHasResourceVisibility::~PlayerHasResourceVisibility() {
    throw "TODO: reconstruct 0x2385000";
}
// XP2 pending 0x2385060
c6::requirements::PlayerHasResourceVisibility::~PlayerHasResourceVisibility() {
    throw "TODO: reconstruct 0x2385060";
}
// XP2 pending 0x2384ed0
const char * c6::requirements::PlayerHasResourceVisibility::GetTypeName() {
    throw "TODO: reconstruct 0x2384ed0";
}
// XP2 pending 0x2384ee0
void c6::requirements::PlayerHasResourceVisibility::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2384ee0";
}
#endif // XP2 scaffold
