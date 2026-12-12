#include "c6/luxury.hpp"

#include <algorithm>
#include <utility>

namespace c6 {
namespace {

using i32 = std::int32_t;
using i64 = std::int64_t;

struct CityScore {
    std::uint32_t id;
    i32 surplus;
};

struct Supply {
    i32 type;
    i32 points;
    bool repeat;
};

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

i32 ResourceDefinition::GetHappinessInEra(std::optional<i32> chronology) const noexcept {
    if (happiness <= 0) return 0;
    if (!chronology || !peak_chronology) return happiness;
    const i32 delta = static_cast<i32>(i64{*chronology} - *peak_chronology);
    const auto distance = delta < 0 ? -i64{delta} : i64{delta};
    return std::max<i32>(2, static_cast<i32>(happiness - 2 * distance));
}

PlayerResources::PlayerResources(std::span<const ResourceDefinition> definitions)
    : definitions_(definitions), stock_(definitions.size()) {}

i32 PlayerResources::GetReservedResourceAmount(i32 type) const noexcept {
    return type >= 0 && std::cmp_less(type, stock_.size()) ? stock_[type].reserved : 0;
}

i32 PlayerResources::GetResourceAmount(
    i32 type, ResourceOwnership ownership, bool subtract_reserved) const noexcept {
    const auto channel = static_cast<i32>(ownership);
    if (type < 0 || std::cmp_greater_equal(type, stock_.size()) || channel < 0 || channel > 2)
        return 0;
    const i32 amount = stock_[type].amounts[channel];
    if (ownership == ResourceOwnership::Owned && subtract_reserved)
        return static_cast<i32>(i64{amount} - std::max(0, GetReservedResourceAmount(type)));
    return amount;
}

i32 PlayerResources::GetAvailableResourceAmount(i32 type, bool subtract_reserved) const noexcept {
    const auto owned = GetResourceAmount(type, ResourceOwnership::Owned, subtract_reserved);
    const auto imported = GetResourceAmount(type, ResourceOwnership::Imported, subtract_reserved);
    return static_cast<i32>(i64{owned} + imported);
}

bool PlayerResources::HasResource(i32 type, ResourceOwnership ownership) const noexcept {
    return GetResourceAmount(type, ownership) > 0;
}

bool PlayerResources::IsBannedResource(i32 type) const noexcept {
    return type >= 0 && std::cmp_less(type, stock_.size()) && stock_[type].bans > 0;
}

bool PlayerResources::IsNoCapResource(i32 type) const noexcept {
    return type >= 0 && std::cmp_less(type, stock_.size()) && stock_[type].no_cap > 0;
}

bool PlayerResources::CanAccessResourceForAmenities(i32 type) const noexcept {
    return (HasResource(type, ResourceOwnership::Owned) ||
            HasResource(type, ResourceOwnership::Imported)) && !IsBannedResource(type);
}

i32 PlayerResources::GetNumOwnedLuxuries() const noexcept {
    i32 total = 0;
    for (i32 type = 0; std::cmp_less(type, definitions_.size()); ++type)
        if (definitions_[type].resource_class == ResourceClass::Luxury &&
            HasResource(type, ResourceOwnership::Owned)) ++total;
    return total;
}

i32 PlayerResources::GetLuxuries(std::uint32_t city) const noexcept {
    return static_cast<i32>(std::ranges::count(assignments_, city, &CityResource::city));
}

void PlayerResources::AllocateLuxuries(std::span<const LuxuryCity> cities,
    const Economic& economic, std::optional<i32> chronology) {
    std::vector<CityScore> scores;
    scores.reserve(cities.size());
    for (const auto& city : cities) {
        auto sources = city.sources;
        sources.amenities.assigned_luxuries = 0;
        const auto amenities = CityGrowth::GetAmenities(sources, economic);
        const auto luxury = CityGrowth::GetAmenitiesFromLuxuries(sources.amenities);
        const auto need = economic.GetAmenitiesNeeded(city.population);
        scores.push_back({city.id, static_cast<i32>(i64{amenities} - luxury - need)});
    }

    assignments_.clear();
    const auto rank_cities = [&] {
        AllocationSort(std::span{scores}, scores.size(),
            [](CityScore a, CityScore b) { return a.surplus < b.surplus; });
    };
    rank_cities();

    std::vector<Supply> supply;
    for (i32 type = 0; std::cmp_less(type, definitions_.size()); ++type) {
        if (!CanAccessResourceForAmenities(type)) continue;
        const auto& definition = definitions_[type];
        const i32 copies = IsNoCapResource(type) ? GetAvailableResourceAmount(type) : 1;
        const auto happiness = definition.GetHappinessInEra(chronology);
        i64 points = i64{happiness} * copies;
        if (HasResource(type, ResourceOwnership::Owned)) {
            if (definition.resource_class == ResourceClass::Luxury) points += extra_per_owned_luxury;
            if (definition.resource_class == ResourceClass::Bonus) points += extra_per_owned_bonus;
        }
        const auto amount = static_cast<i32>(points);
        if (amount > 0) supply.push_back({type, amount, copies > 1});
    }
    AllocationSort(std::span{supply}, supply.size(),
        [](Supply a, Supply b) { return a.points > b.points; });

    for (const auto& resource : supply) {
        std::size_t index = 0;
        for (i32 remaining = resource.points; remaining > 0 && index < scores.size(); --remaining) {
            auto& city = scores[index++];
            assignments_.push_back({city.id, resource.type});
            city.surplus = static_cast<i32>(i64{city.surplus} + 1);
            if (resource.repeat && index == scores.size()) index = 0;
        }
        rank_cities();
    }
}

}  // namespace c6
