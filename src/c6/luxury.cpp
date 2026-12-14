#include "c6/plot_yield/plot_yield.hpp"
#include "c6/luxury.hpp"

#include <algorithm>
#include <utility>

namespace c6 {

// Linux XP2 RVA 0x2b723a0 (initial sort), 0x2b73800 (after each resource)
bool luxury::LowerSurplus(CityScore a, CityScore b) noexcept {
    return a.surplus < b.surplus;
}

// Linux XP2 RVA 0x2b72f00
bool luxury::MorePoints(Supply a, Supply b) noexcept {
    return a.points > b.points;
}

namespace {

using i32 = std::int32_t;
using i64 = std::int64_t;

// The native heap fallback promotes the right child on a tie, then pushes
// the saved element back up the path only on strict comparisons.
template<class T, class Less>
void HeapSort(std::span<T> rows, Less less) {
    const auto adjust = [&](std::size_t start, std::size_t end) {
        auto pos = start;
        const auto saved = rows[pos];
        while (pos < end / 2) {
            auto child = 2 * pos + 1;
            if (child + 1 < end && !less(rows[child + 1], rows[child])) ++child;
            rows[pos] = rows[child];
            pos = child;
        }
        while (pos > start && less(rows[(pos - 1) / 2], saved)) {
            rows[pos] = rows[(pos - 1) / 2];
            pos = (pos - 1) / 2;
        }
        rows[pos] = saved;
    };
    for (auto i = rows.size() / 2; i > 0; --i) adjust(i - 1, rows.size());
    for (auto n = rows.size(); n > 1; --n) {
        std::swap(rows[0], rows[n - 1]);
        adjust(0, n - 1);
    }
}

// Above 32 rows, equal scores can move during partitioning. This affects
// who gets a scarce luxury, even when all resource point values are equal.
template<class T, class Less>
void AllocationSort(std::span<T> rows, std::size_t budget, Less less) {
    const auto n = rows.size();
    if (n <= 32) {
        for (std::size_t i = 1; i < n; ++i) {
            for (auto j = i; j > 0 && less(rows[j], rows[j - 1]); --j)
                std::swap(rows[j], rows[j - 1]);
        }
        return;
    }
    if (budget == 0) return HeapSort(rows, less);

    const auto median = [&](std::size_t a, std::size_t b, std::size_t c) {
        if (less(rows[b], rows[a])) std::swap(rows[a], rows[b]);
        if (less(rows[c], rows[b])) std::swap(rows[b], rows[c]);
        if (less(rows[b], rows[a])) std::swap(rows[a], rows[b]);
    };
    const auto mid = n / 2;
    if (n > 41) {
        const auto step = n / 8;
        median(0, step, 2 * step);
        median(mid - step, mid, mid + step);
        median(n - 1 - 2 * step, n - 1 - step, n - 1);
        median(step, mid, n - 1 - step);
    } else {
        median(0, mid, n - 1);
    }

    // Grow a block of pivot ties [lo, hi) while scanning outwards.
    const auto pivot = rows[mid];
    auto lo = mid, hi = mid + 1;
    auto left = lo, right = hi;
    for (;;) {
        while (right < n && !less(rows[right], pivot)) {
            if (!less(pivot, rows[right])) std::swap(rows[hi++], rows[right]);
            ++right;
        }
        while (left > 0 && !less(pivot, rows[left - 1])) {
            --left;
            if (!less(rows[left], pivot)) std::swap(rows[--lo], rows[left]);
        }
        if (left == 0 && right == n) break;
        if (left == 0) {
            if (right != hi) std::swap(rows[lo], rows[hi]);
            ++hi;
            std::swap(rows[lo++], rows[right++]);
        } else if (right == n) {
            std::swap(rows[--left], rows[--lo]);
            std::swap(rows[lo], rows[--hi]);
        } else {
            std::swap(rows[--left], rows[right++]);
        }
    }
    budget = budget / 2 + budget / 4;
    AllocationSort(rows.first(lo), budget, less);
    AllocationSort(rows.subspan(hi), budget, less);
}

}  // namespace

// Linux XP2 RVA 0x2b71e70 (initial sort), 0x2b732d0 (after each resource)
void luxury::SortCities(std::span<CityScore> rows, std::size_t budget) {
    AllocationSort(rows, budget, LowerSurplus);
}

// Linux XP2 RVA 0x2b729d0
void luxury::SortSupply(std::span<Supply> rows, std::size_t budget) {
    AllocationSort(rows, budget, MorePoints);
}

// Linux XP2 RVA 0x2be30c0
i32 plot_yield::Resource::GetHappinessInEra(std::optional<i32> chronology) const noexcept {
    if (happiness <= 0) return 0;
    if (!chronology || !peak_chronology) return happiness;
    const i32 delta = static_cast<i32>(i64{*chronology} - *peak_chronology);
    const auto distance = delta < 0 ? -i64{delta} : i64{delta};
    return std::max<i32>(2, static_cast<i32>(happiness - 2 * distance));
}

PlayerResources::PlayerResources(std::span<const plot_yield::Resource> definitions)
    : PlayerResources(Economic{100}, std::vector<std::optional<ResourceConsumption>>(definitions.size()), definitions) {}

// Linux XP2 RVA 0x2b71100
bool PlayerResources::IsBannedResource(i32 type) const noexcept {
    return type >= 0 && std::cmp_less(type, stock_.size()) && stock_[type].bans > 0;
}

// Linux XP2 RVA 0x2b6ffc0
bool PlayerResources::IsNoCapResource(i32 type) const noexcept {
    return type >= 0 && std::cmp_less(type, stock_.size()) && stock_[type].no_cap > 0;
}

// Linux XP2 RVA 0x2b71140
void PlayerResources::ChangeBannedResource(i32 type, i32 delta) noexcept {
    if (Valid(type)) stock_[type].bans = static_cast<i32>(i64{stock_[type].bans} + delta);
}

// Linux XP2 RVA 0x2b71190
void PlayerResources::ChangeNoCapResource(i32 type, i32 delta) noexcept {
    if (Valid(type)) stock_[type].no_cap = static_cast<i32>(i64{stock_[type].no_cap} + delta);
}

void PlayerResources::RefreshLuxuries(const ResourceEffects& effects) {
    if (effects.luxury_cities)
        AllocateLuxuries(*effects.luxury_cities, economic_, effects.chronology, effects);
    else if (effects.allocate_luxuries)
        effects.allocate_luxuries();
}

// Linux XP2 RVA 0x2b74cb0
i32 PlayerResources::GetExtraAmenitiesPerOwnedLuxuryResource() const noexcept {
    return extra_per_owned_luxury;
}

// Linux XP2 RVA 0x2b74cc0
i32 PlayerResources::GetExtraAmenitiesPerOwnedBonusResource() const noexcept {
    return extra_per_owned_bonus;
}

// Linux XP2 RVA 0x2b70470
void PlayerResources::ChangeExtraAmenitiesPerOwnedLuxuryResource(i32 delta, const ResourceEffects& effects) {
    extra_per_owned_luxury = static_cast<i32>(i64{extra_per_owned_luxury} + delta);
    RefreshLuxuries(effects);
}

// Linux XP2 RVA 0x2b704b0
void PlayerResources::ChangeExtraAmenitiesPerOwnedBonusResource(i32 delta, const ResourceEffects& effects) {
    extra_per_owned_bonus = static_cast<i32>(i64{extra_per_owned_bonus} + delta);
    RefreshLuxuries(effects);
}

// Linux XP2 RVA 0x2bcc800
bool PlayerResources::CanAccessResourceForAmenities(i32 type) const noexcept {
    return (HasResource(type, ResourceOwnership::Owned) ||
            HasResource(type, ResourceOwnership::Imported)) && !IsBannedResource(type);
}

// Linux XP2 RVA 0x2b703c0
i32 PlayerResources::GetNumOwnedLuxuries() const noexcept {
    i32 total = 0;
    for (i32 type = 0; std::cmp_less(type, definitions_.size()); ++type)
        if (definitions_[type].present && definitions_[type].class_name == "RESOURCECLASS_LUXURY" &&
            HasResource(type, ResourceOwnership::Owned)) ++total;
    return total;
}

// Linux XP2 RVA 0x2b70350
i32 PlayerResources::GetLuxuries(std::uint32_t city) const noexcept {
    return static_cast<i32>(std::ranges::count(assignments_, city, &CityResource::city));
}

// Linux XP2 RVA 0x2b6ea90
void PlayerResources::AllocateLuxuries(std::span<const LuxuryCity> cities,
    const Economic& economic, std::optional<i32> chronology, const ResourceEffects& effects) {
    assignments_.clear();
    std::vector<luxury::CityScore> scores;
    scores.reserve(cities.size());
    for (const auto& city : cities) {
        auto sources = city.sources;
        sources.amenities.assigned_luxuries = 0;
        const auto amenities = CityGrowth::GetAmenities(sources, economic);
        const auto luxury = CityGrowth::GetAmenitiesFromLuxuries(sources.amenities);
        const auto need = economic.GetAmenitiesNeeded(city.population);
        scores.push_back({city.id, static_cast<i32>(i64{amenities} - luxury - need)});
    }

    luxury::SortCities(scores, scores.size());

    std::vector<luxury::Supply> supply;
    for (i32 type = 0; std::cmp_less(type, definitions_.size()); ++type) {
        if (!definitions_[type].present || !CanAccessResourceForAmenities(type)) continue;
        const auto& definition = definitions_[type];
        const i32 copies = IsNoCapResource(type) ? GetAvailableResourceAmount(type) : 1;
        const auto happiness = definition.GetHappinessInEra(chronology);
        i64 points = i64{happiness} * copies;
        if (HasResource(type, ResourceOwnership::Owned)) {
            if (definition.class_name == "RESOURCECLASS_LUXURY") points += GetExtraAmenitiesPerOwnedLuxuryResource();
            if (definition.class_name == "RESOURCECLASS_BONUS") points += GetExtraAmenitiesPerOwnedBonusResource();
        }
        const auto amount = static_cast<i32>(points);
        if (amount > 0) supply.push_back({type, amount, copies > 1});
    }
    luxury::SortSupply(supply, supply.size());

    for (const auto& resource : supply) {
        std::size_t index = 0;
        for (i32 remaining = resource.points; remaining > 0 && index < scores.size(); --remaining) {
            auto& city = scores[index++];
            assignments_.push_back({city.id, resource.type});
            city.surplus = static_cast<i32>(i64{city.surplus} + 1);
            if (resource.repeat && index == scores.size()) index = 0;
        }
        luxury::SortCities(scores, scores.size());
    }
    if (effects.report_luxuries) effects.report_luxuries();
}

}  // namespace c6
