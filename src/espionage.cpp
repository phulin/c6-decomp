#include "c6/espionage.hpp"

#include "c6/npc.hpp"
#include "c6/starting_grants.hpp"
#include "c6/turn.hpp"

#include <algorithm>
#include <array>
#include <bit>
#include <limits>
#include <utility>

namespace c6 {
namespace {
using Int = std::int32_t;
using UInt = std::uint32_t;

bool escaping(const SpyDecisionUnit& u) {
    return !u.unit.IsDelayedDeath() && u.spy && u.escaping;
}

bool pursued(const SpyDecisionUnit& u, Int owner) {
    return u.unit.health.owner != owner && !u.unit.IsDelayedDeath() && u.spy &&
           u.unit.location.IsValid() && u.plot_owner == owner && u.escaping;
}
} // namespace

// Linux XP2 RVA 0x2af1ad0
void PlayerEspionage::DoTurn(Int turn) {
    TurnStartExpireSources(turn);
    TurnStartReturnSpies(turn);
    CheckNotifications();
}

// Linux XP2 RVA 0x2af1af0
void PlayerEspionage::TurnStartExpireSources(Int turn) {
    std::erase_if(sources, [turn](const auto& source) { return source.expires <= turn; });
}

// Linux XP2 RVA 0x2af1bc0
void PlayerEspionage::TurnStartReturnSpies(Int turn) {
    if (off_map.empty()) return;
    auto pending = off_map;
    off_map.clear();
    for (auto& spy : pending) {
        auto city = city_at(spy.destination);
        if (spy.return_turn == -1) {
            off_map.push_back(spy);
            continue;
        }
        // XP2 queries the saved destination owner's diplomacy after checking
        // equality. The two player IDs passed to IsAllied are therefore equal.
        const auto saved = spy.destination_owner;
        if (!city || (saved != -1 && (city->owner != saved ||
                (relations && relations->IsAllied(saved, city->owner))))) {
            if (auto home = capital()) {
                spy.destination = *home;
                AddReturningSpy(spy);
                if (notify) notify(owner, Notification{.type = mission_aborted, .location = *home});
            }
        } else if (spy.return_turn <= turn) {
            AddReturningSpy(spy);
        } else {
            off_map.push_back(spy);
        }
    }
}

// Linux XP2 RVA 0x2af1ec0
void PlayerEspionage::CheckNotifications() const {
    if (notify) notify(owner, Notification{.type = escape_route});
    if (notify) notify(owner, Notification{.type = dragnet_priority});
}

// Linux XP2 RVA 0x2af25f0
void PlayerEspionage::MoveSpyOffMap(SpyUnit& spy, UInt type_hash, Int return_turn, PlotCoord destination) {
    const auto& xp = spy.experience;
    OffMapSpy record{type_hash, xp.unit.citizen_name, xp.GetLevel(), xp.GetExperiencePoints()};
    record.promotions = xp.GetPromotions();
    record.return_turn = return_turn;
    record.destination = destination;
    if (auto city = city_at(destination)) record.destination_owner = city->owner;
    record.controller = spy.controller;
    record.previous_id = xp.unit.id;
    off_map.push_back(record);
    destroy(spy, true, -1);
}

// Linux XP2 RVA 0x2af27b0
SpyUnit* PlayerEspionage::AddReturningSpy(const OffMapSpy& saved) {
    auto* spy = init_unit(owner, saved.destination, saved.type_hash, true);
    if (!spy) return nullptr;
    auto& xp = spy->experience;
    xp.SetVeteranName(saved.name);
    if (saved.previous_id != UINT32_MAX) {
        xp.player.SwapProposedPromotionUnitID(saved.previous_id, xp.unit.id);
    }
    xp.SetLevelAndExperience(saved.level, saved.experience);
    for (const auto promotion : saved.promotions) xp.GrantPromotion(promotion, true);
    if (control && control->Find(saved.controller)) spy->SetAiController(saved.controller);
    if (unit_created) unit_created(*spy);
    if (report) report(*spy, 0xb653d624, 0x79f8c073);
    return spy;
}

// Linux XP2 RVA 0x1fe5c10
void SpyUnit::SetAiController(UInt value) {
    controller = value;
}

// Linux XP2 RVA 0x21d63a0
UInt PlayerEspionage::GetNumSpiesOffMap() const {
    return static_cast<UInt>(off_map.size());
}

// Linux XP2 RVA 0x2704950
const OffMapSpy& PlayerEspionage::GetNthOffMapSpy(Int index) const {
    return off_map.at(static_cast<UInt>(index));
}

// Linux XP2 RVA 0x2af2ea0
void PlayerEspionage::AddCityWithSources(WorkerCityID city, Int turn, Int operation_turns,
                                        Int multiplier, const Economic& economic) {
    const auto duration = static_cast<UInt>(operation_turns) * multiplier;
    const auto adjusted = economic.AdjustForGameSpeed(static_cast<Int>(duration << 8)) >> 8;
    sources.push_back({city, static_cast<Int>(static_cast<UInt>(turn) + adjusted)});
}

// Linux XP2 RVA 0x2af2f60
bool PlayerEspionage::IsCityWithSources(WorkerCityID city) const {
    return std::ranges::find(sources, city, &CityWithSources::city) != sources.end();
}

// Linux XP2 RVA 0x2af2fd0
Int PlayerEspionage::GetSourceTurnsRemaining(const WorkerCityID* city, Int turn) const {
    if (!city) return 0;
    const auto it = std::ranges::find(sources, *city, &CityWithSources::city);
    return it == sources.end() ? 0 : static_cast<Int>(static_cast<UInt>(it->expires) - turn);
}

// Linux XP2 RVA 0x2af3420
bool PlayerEspionage::HasEscapingSpy(std::span<const SpyDecisionUnit> own) const {
    return std::ranges::any_of(own, escaping);
}

// Linux XP2 RVA 0x2af3540
bool PlayerEspionage::IsTrackingSpy(std::span<const SpyDecisionUnit> majors) const {
    return std::ranges::any_of(majors, [this](const auto& u) { return pursued(u, owner); });
}

// Linux XP2 RVA 0x2af3700
const TurnUnit* PlayerEspionage::GetNextEscapingSpy(std::span<const SpyDecisionUnit> own) const {
    for (const auto& u : own) if (escaping(u)) return &u.unit;
    return nullptr;
}

// Linux XP2 RVA 0x2af3810
const TurnUnit* PlayerEspionage::GetNextPursuedSpy(std::span<const SpyDecisionUnit> majors) const {
    for (const auto& u : majors) if (pursued(u, owner)) return &u.unit;
    return nullptr;
}

// Linux XP2 RVA 0x2be1880
bool PlayerPromotions::IsPromotionOfValidClass(Int type, Int promotion) const {
    return static_cast<UInt>(type) < types.size() && static_cast<UInt>(promotion) < definitions.size()
        && types[type].promotion_class == definitions[promotion].promotion_class;
}

// Linux XP2 RVA 0x2ba6270
bool PlayerPromotions::UnitTypeReceievesUnlimitedPromotionChoices(Int type) const {
    return std::ranges::find(unlimited, type) != unlimited.end();
}

// Linux XP2 RVA 0x2baac60
RandomPromotionSelection PlayerPromotions::RemoveAtRandom(
        std::vector<RandomPromotionSelection>& pool, Random& rng) {
    const auto index = rng.Get(static_cast<std::uint16_t>(pool.size()));
    const auto result = pool.at(index);
    pool.erase(pool.begin() + index);
    return result;
}

// The partition pass can reorder ties, changing the choices shown to the player.
// Linux XP2 RVA 0x2ba8900
void PlayerPromotions::SortByCount(std::span<RandomPromotionSelection> pool) {
    if (pool.empty()) return;
    using Rows = std::span<RandomPromotionSelection>;
    const auto heap_sort = [](Rows rows) {
        const auto adjust = [&](std::size_t start, std::size_t n) {
            auto pos = start;
            const auto saved = rows[pos];
            while (pos < n / 2) {
                auto child = 2 * pos + 1;
                if (child + 1 < n && rows[child + 1].count >= rows[child].count) ++child;
                rows[pos] = rows[child];
                pos = child;
            }
            while (pos > start && rows[(pos - 1) / 2].count < saved.count) {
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
    };
    const auto partition = [&](auto&& self, Rows rows, int depth) -> void {
        if (depth == 0) return heap_sort(rows);
        if (rows.size() <= 28) return;
        std::array sample{rows.front().count, rows[rows.size() / 2].count, rows.back().count};
        std::ranges::sort(sample);
        const auto pivot = sample[1];
        std::size_t left = 0, right = rows.size();
        for (;;) {
            while (rows[left].count < pivot) ++left;
            do { --right; } while (rows[right].count > pivot);
            if (left >= right) break;
            std::swap(rows[left++], rows[right]);
        }
        self(self, rows.subspan(left), depth - 1);
        self(self, rows.first(left), depth - 1);
    };
    partition(partition, pool, 2 * (static_cast<int>(std::bit_width(pool.size())) - 1));
    std::ranges::stable_sort(pool, {}, &RandomPromotionSelection::count);
}

// Linux XP2 RVA 0x2ba6370
void PlayerPromotions::GenerateRandomPromotions(Int type, UInt unit) {
    const auto choices = static_cast<UInt>(types[type].random_choices);
    std::vector<RandomPromotionSelection> pool;
    for (auto entry : selections) {
        if (IsPromotionOfValidClass(type, entry.promotion)) pool.push_back(entry);
    }
    if (!UnitTypeReceievesUnlimitedPromotionChoices(type)) {
        std::vector<RandomPromotionSelection> shuffled;
        while (!pool.empty()) shuffled.push_back(RemoveAtRandom(pool, gameplay));
        SortByCount(shuffled);
        if (shuffled.size() > choices) shuffled.resize(choices);
        pool = std::move(shuffled);
    }
    for (auto entry : pool) proposed.push_back({entry.promotion, unit});
}

// Linux XP2 RVA 0x2ba6680
bool PlayerPromotions::IsProposedPromotion(UInt unit, Int promotion) const {
    return std::ranges::find(proposed, ProposedPromotion{promotion, unit}) != proposed.end();
}

// Linux XP2 RVA 0x2ba6730
void PlayerPromotions::SetPromotionSelected(UInt unit, Int promotion, bool clear) {
    auto it = std::ranges::find(selections, promotion, &RandomPromotionSelection::promotion);
    if (it != selections.end()) it->count = static_cast<Int>(static_cast<UInt>(it->count) + 1);
    if (clear) std::erase_if(proposed, [unit](auto row) { return row.unit == unit; });
}

// Linux XP2 RVA 0x2ba68a0
void PlayerPromotions::SwapProposedPromotionUnitID(UInt previous, UInt current) {
    for (auto& row : proposed) if (row.unit == previous) row.unit = current;
}

// Linux XP2 RVA 0x2ba6900
bool PlayerPromotions::HasProposedPromotions(UInt unit) const {
    return std::ranges::find(proposed, unit, &ProposedPromotion::unit) != proposed.end();
}

// Linux XP2 RVA 0x2c181d0
bool UnitExperience::CanEarnPromotion(Int promotion, bool ignore_choices) const {
    if (static_cast<UInt>(promotion) >= player.definitions.size() || HasPromotion(promotion)) return false;
    if (!ignore_choices && player.types[unit.type].random_choices > 0 &&
        !player.IsProposedPromotion(unit.id, promotion)) return false;
    if (!player.IsPromotionOfValidClass(unit.type, promotion)) return false;
    const auto& prereqs = player.definitions[promotion].prerequisites;
    return prereqs.empty() || std::ranges::any_of(prereqs, [this](Int p) { return HasPromotion(p); });
}

// Linux XP2 RVA 0x2c18330
bool UnitExperience::HasPromotion(Int promotion) const {
    return unit.promotions.contains(promotion);
}

// Linux XP2 RVA 0x2c18350
std::vector<Int> UnitExperience::GetPromotions() const {
    return {unit.promotions.begin(), unit.promotions.end()};
}

// Linux XP2 RVA 0x2c183d0
void UnitExperience::SetPromotion(Int promotion) {
    unit.promotions.insert(promotion);
    if (promoted) promoted(promotion);
    if (report) report(0x661109d9, promotion);
}

// Linux XP2 RVA 0x2c18460
void UnitExperience::GrantPromotion(Int promotion, bool ignore_choices) {
    if (!CanEarnPromotion(promotion, ignore_choices)) return;
    player.SetPromotionSelected(unit.id, promotion, false);
    SetPromotion(promotion);
}

// Linux XP2 RVA 0x2c186f0
Int UnitExperience::GetExperienceForNextLevel() const {
    const double square = static_cast<double>(level) * level;
    const Int truncated = square < 0x1p31 ? static_cast<Int>(square) : std::numeric_limits<Int>::min();
    const auto count = static_cast<Int>(static_cast<UInt>(truncated) + level) / 2;
    return static_cast<Int>(static_cast<UInt>(count) * player.level_multiplier * 3u);
}

// Linux XP2 RVA 0x2c18730
Int UnitExperience::GetExperiencePoints() const {
    return points;
}

// Linux XP2 RVA 0x2c18740
void UnitExperience::ChangeExperience(Int delta) {
    if (delta <= 0 || at_threshold || health.IsDead() || health.barbarian) return;
    points = static_cast<Int>(static_cast<UInt>(points) + delta);
    const auto threshold = GetExperienceForNextLevel();
    if (points >= threshold) {
        points = threshold;
        at_threshold = can_promote = notify_needed = true;
        if (player.types[unit.type].random_choices != 0 && !player.HasProposedPromotions(unit.id)) {
            player.GenerateRandomPromotions(unit.type, unit.id);
        }
    }
    if (report) report(0xa479f83f, -1);
}

// Linux XP2 RVA 0x2c189e0
Int UnitExperience::GetLevel() const {
    return level;
}

// Linux XP2 RVA 0x2c18d30
void UnitExperience::SetVeteranName(Int name) {
    unit.citizen_name = name;
    if (report) report(0xa479f83f, -1);
}

// Linux XP2 RVA 0x2c18db0
void UnitExperience::SetLevelAndExperience(Int new_level, Int experience) {
    can_promote = notify_needed = at_threshold = false;
    level = new_level;
    points = 0;
    ChangeExperience(experience);
}

} // namespace c6
