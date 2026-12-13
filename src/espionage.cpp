#include "c6/espionage.hpp"

#include "c6/contact.hpp"
#include "c6/elimination.hpp"
#include "c6/npc.hpp"
#include "c6/spy_operations.hpp"
#include "c6/teleport_operations.hpp"
#include "c6/starting_grants.hpp"
#include "c6/turn.hpp"

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <limits>
#include <stdexcept>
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

// Linux XP2 RVA 0x2af0700
PlayerEspionage PlayerEspionage::Create(Int owner, elimination::Captivity& captivity) {
    PlayerEspionage state{owner};
    state.Reset(captivity);
    return state;
}

// Linux XP2 RVA 0x2c17fe0
UnitExperience UnitExperience::Create(initialization::StartingUnit& unit, PlayerPromotions& player,
                                      bool& ready, bool& notify) {
    UnitExperience state{unit, unit.health, player, ready, notify};
    state.Reset();
    return state;
}

// Linux XP2 RVA 0x2d900d0
UnitExperience UnitExperience::Copy(const UnitExperience& source, initialization::StartingUnit& unit,
                                    bool& ready, bool& notify) {
    UnitExperience state{unit, unit.health, source.player, ready, notify};
    ready = source.can_promote;
    notify = source.notify_needed;
    state.at_threshold = source.at_threshold;
    state.level = source.level;
    state.points = source.points;
    unit.stored_promotions = source.unit.stored_promotions;
    unit.citizen_name = source.unit.citizen_name;
    unit.veteran_name = source.unit.veteran_name;
    state.general_q8 = source.general_q8;
    state.attacking_q8 = source.attacking_q8;
    unit.promotions = source.unit.promotions;
    state.no_finish_moves = source.no_finish_moves;
    return state;
}

// Linux XP2 RVA 0x2af47c0
const initialization::Player& PlayerEspionage::GetPlayer() const { return *parent; }

// Linux XP2 RVA 0x2af4be0
initialization::Player& PlayerEspionage::EditPlayer() { return *parent; }

// Linux XP2 RVA 0x2af0d00
void PlayerEspionage::Reset(elimination::Captivity& captivity) {
    capacity = global_offense = global_defense = extra_boosts = 0;
    captivity.spies.clear();
    off_map.clear();
    sources.clear();
    history.clear();
    counter_yields.clear();
    target_yields.clear();
}

// Linux XP2 RVA 0x2af0f20
void PlayerEspionage::Assign(const PlayerEspionage& source, elimination::Captivity& captivity,
                             const elimination::Captivity& source_captivity) {
    capacity = source.capacity;
    captivity.spies = source_captivity.spies;
    off_map = source.off_map;
    sources = source.sources;
    history = source.history;
    counter_yields = source.counter_yields;
    target_yields = source.target_yields;
    global_offense = source.global_offense;
    global_defense = source.global_defense;
    extra_boosts = source.extra_boosts;
}

// Linux XP2 RVA 0x2af1000
void PlayerEspionage::Initialize(initialization::Player& player, spy_operations::World& world) {
    using namespace spy_operations;
    parent = &player;
    owner = GetPlayer().GetID();
    major = world.contacts.game.GetConfiguration(owner).IsMajor();
    auto& captivity = world.captivity.at(owner);
    subscriptions.push_back(world.city_captured.Subscribe([this, &world](Int previous, const auto& city) {
        OnCityCaptured(world, previous, city);
    }));
    subscriptions.push_back(world.player_destroyed.Subscribe([&captivity](Int id) {
        captivity.OnPlayerDestroyed(id);
    }));
    // Success signals in subscription order, game offsets 0xf48 through 0x1020.
    for (auto type : {SpyDisruptRocketry::GetOperationHash(), SpyGreatWorkHeist::GetOperationHash(),
                      SpyRecruitPartisans::GetOperationHash(), SpySabotageProduction::GetOperationHash(),
                      SpySiphonFunds::GetOperationHash(), SpyStealTechBoost::GetOperationHash(),
                      xp1::SpyFabricateScandal::GetOperationHash(), xp1::SpyFomentUnrest::GetOperationHash(),
                      xp1::SpyNeutralizeGovernor::GetOperationHash(), xp2::SpyBreachDam::GetOperationHash()}) {
        subscriptions.push_back(world.mission_success[type].Subscribe(
            [this, &world](Int id, const auto* city, bool detected) {
                OnSpySuccessful(world, id, city, detected);
            }));
    }
    archive_id = NotificationTarget{std::int16_t(owner), 26, 0}.GetBits();
    Reset(captivity);
}

// Linux XP2 RVA 0x2af19f0
void PlayerEspionage::Uninitialize() {
    for (auto& release : subscriptions) release();
    subscriptions.clear();
    archive_id = UINT32_MAX;
    parent = nullptr;
    owner = -1;
}

// Linux XP2 RVA 0x2af16b0
void PlayerEspionage::OnCityCaptured(spy_operations::World& world, Int, const found_city::Record& city) {
    const auto& game = world.contacts.game;
    if (!game.turn_state(owner).alive) return;
    const auto& diplomacy = world.contacts.relations;
    if (city.key.owner != owner && !diplomacy.player(owner).HasAllied(city.key.owner, diplomacy)) return;
    const auto& terrain = world.placement.terrain.builder;
    auto& roster = terrain.game.grants;
    for (auto& [id, unit] : roster.players.at(owner).units) {
        const auto* plot = terrain.yields.map.GetPlot(unit.operations.location);
        if (!plot || teleport_operations::GetOwningCity(terrain.yields.plots.at(plot->index)) !=
                         city.GetComponentID() || !teleport_operations::IsSpy(roster.types.at(unit.type))) continue;
        const auto operation = teleport_operations::GetOperation(unit.GetEspionage());
        if (operation == -1) continue;
        auto& actor = world.manager(owner, id);
        actor.Clear();
        world.AbortMission(operation, actor);
    }
}

// Linux XP2 RVA 0x2af18f0
void PlayerEspionage::OnSpySuccessful(spy_operations::World& world, Int player,
                                      const found_city::Record* city, bool) {
    if (player == -1 || !city || player != GetPlayer().GetID()) return;
    auto& grants = world.placement.terrain.builder.game.grants;
    for (auto [yield, percent] : target_yields) {
        const auto& rates = city->yields.value();
        const auto amount = rates.GetYield(yield);
        const auto percent_q8 = Int(UInt(percent) << 8);
        const auto scaled = Int(std::int64_t(amount) * percent_q8 / (100 * 256));
        grants.GrantYield(EditPlayer().GetID(), yield, scaled, rates.rules.defs.types);
    }
}

// Linux XP2 RVA 0x2af1f30
void PlayerEspionage::ChangeSpyCapacity(Int delta) {
    capacity = major ? Int(UInt(capacity) + delta) : 0;
}

// Linux XP2 RVA 0x2421980
void PlayerEspionage::ChangeGlobalOffenseBonus(Int delta) {
    global_offense = Int(UInt(global_offense) + delta);
}

// Linux XP2 RVA 0x24219a0
void PlayerEspionage::ChangeGlobalDefenseBonus(Int delta) {
    global_defense = Int(UInt(global_defense) + delta);
}

// Linux XP2 RVA 0x2bea380
Int PlayerEspionage::GetGlobalOffenseBonus() const { return global_offense; }

// Linux XP2 RVA 0x2bea3c0
Int PlayerEspionage::GetGlobalDefenseBonus() const { return global_defense; }

// Linux XP2 RVA 0x24219d0
void PlayerEspionage::ChangeExtraStealTechBoosts(Int delta) {
    extra_boosts = Int(UInt(extra_boosts) + delta);
}

// Linux XP2 RVA 0x2af3060
void PlayerEspionage::AddCounterSpyYieldAwardPerLevel(Int yield, Int amount, Int divisor) {
    counter_yields.push_back({yield, amount, divisor});
}

// Linux XP2 RVA 0x2af3090
void PlayerEspionage::RemoveCounterSpyYieldAwardPerLevel(Int yield, Int amount, Int divisor) {
    // All three equality branches at 0x2af311d..0x2af312e skip the first such row.
    const auto it = std::ranges::find_if(counter_yields, [&](const auto& row) {
        return row.yield == yield || row.amount == amount || row.divisor == divisor;
    });
    if (it != counter_yields.end()) counter_yields.erase(it);
}

// Linux XP2 RVA 0x2af3260
void PlayerEspionage::ChangeTargetCitySpyYieldPercent(Int yield, Int percent) {
    if (yield == -1) return;
    const auto it = std::ranges::find(target_yields, yield, &TargetYield::yield);
    if (it == target_yields.end()) target_yields.push_back({yield, percent});
    else it->percent = Int(UInt(it->percent) + percent);
}

// Linux XP2 RVA 0x2af3360
Int PlayerEspionage::GetTargetCitySpyYieldPercent(Int yield) const {
    if (yield == -1) return 0;
    const auto it = std::ranges::find(target_yields, yield, &TargetYield::yield);
    return it == target_yields.end() ? 0 : it->percent;
}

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
    OffMapSpy record{type_hash, xp.GetVeteranName(), xp.GetLevel(), xp.GetExperiencePoints()};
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

// Partial. Only the promotion tables from Player::Units::Reset.
// Linux XP2 RVA 0x2ba4620
void PlayerPromotions::ResetPromotionChoices(initialization::GrantPlayer& owner) {
    unlimited.clear();
    selections.clear();
    proposed.clear();
    owner.base_promotions.clear();
    for (const auto& type : types) {
        if (type.random_choices <= 0) continue;
        for (std::size_t i = 0; i < definitions.size(); ++i) {
            const auto& row = definitions[i];
            // Reset compares strings. Resolved class IDs suffice for collision-free catalogs.
            const bool matches = type.class_name.empty() && row.class_name.empty()
                ? type.promotion_class == row.promotion_class : type.class_name == row.class_name;
            if (matches) selections.push_back({static_cast<Int>(i), 0});
        }
    }
}

// Linux XP2 RVA 0x2ba6230
void PlayerPromotions::AddUnlimitedPromotionChoiceUnitType(Int type) {
    if (!UnitTypeReceievesUnlimitedPromotionChoices(type)) unlimited.push_back(type);
}

// Linux XP2 RVA 0x2ba62e0
void PlayerPromotions::RemoveUnlimitedPromotionChoiceUnitType(Int type) {
    if (UnitTypeReceievesUnlimitedPromotionChoices(type)) std::erase(unlimited, type);
}

// Linux XP2 RVA 0x236e800
bool GrantUnitTypeUnlimitedPromotionChoices::Initialize(std::optional<Int> unit_type) {
    type = unit_type.value_or(-1);
    return true;
}

// Linux XP2 RVA 0x236e870
bool GrantUnitTypeUnlimitedPromotionChoices::Apply(PlayerPromotions& player) const {
    player.AddUnlimitedPromotionChoiceUnitType(type);
    return true;
}

// Linux XP2 RVA 0x236e890
bool GrantUnitTypeUnlimitedPromotionChoices::Remove(PlayerPromotions& player) const {
    player.RemoveUnlimitedPromotionChoiceUnitType(type);
    return true;
}

// Linux XP2 RVA 0x2370e70
bool PlayerUnitsGrantRandomBasePromotion::Initialize(std::optional<Int> unit_type) {
    type = unit_type.value_or(-1);
    return true;
}

// Linux XP2 RVA 0x2370ee0
bool PlayerUnitsGrantRandomBasePromotion::Apply(
        PlayerPromotions& player, initialization::StartingGrants& grants, Int owner) const {
    player.AddRandomBasePromotion(grants, owner, type);
    return true;
}

// Linux XP2 RVA 0x2370f00
bool PlayerUnitsGrantRandomBasePromotion::Remove() const {
    return false;
}

// Linux XP2 RVA 0x2ba6e10
bool PlayerPromotions::AddRandomBasePromotion(initialization::StartingGrants& grants, Int owner, Int type) {
    if (type == -1) return false;
    if (static_cast<UInt>(type) >= types.size()) throw std::out_of_range("unknown promotion unit type");
    auto& state = grants.State(owner);
    std::vector<Int> eligible;
    for (std::size_t i = 0; i < definitions.size(); ++i) {
        const auto index = static_cast<Int>(i);
        if (types[type].promotion_class == definitions[i].promotion_class &&
            !state.HasBasePromotion(type, index)) eligible.push_back(index);
    }
    const Int promotion = eligible.empty() ? -1
        : eligible[gameplay.Get(static_cast<std::uint16_t>(eligible.size()))];
    if (!state.ChangeBasePromotionCount(type, promotion, 1)) return false;
    grants.AssignBasePromotionsToUnits(owner);
    return true;
}

// Linux XP2 RVA 0x2ba8ce0
bool RandomPromotionSelection::LessByCount(RandomPromotionSelection a, RandomPromotionSelection b) {
    return a.count < b.count;
}

// Linux XP2 RVA 0x2ba8f00
bool ProposedPromotion::Matches(UInt id, Int index) const {
    return promotion == index && unit == id;
}

// Linux XP2 RVA 0x2ba8f20
bool RandomPromotionSelection::Matches(Int index) const {
    return promotion == index;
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
    constexpr auto less = RandomPromotionSelection::LessByCount;
    const auto heap_sort = [less](Rows rows) {
        const auto adjust = [&](std::size_t start, std::size_t n) {
            auto pos = start;
            const auto saved = rows[pos];
            while (pos < n / 2) {
                auto child = 2 * pos + 1;
                if (child + 1 < n && !less(rows[child + 1], rows[child])) ++child;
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
    };
    const auto partition = [&](auto&& self, Rows rows, int depth) -> void {
        if (depth == 0) return heap_sort(rows);
        if (rows.size() <= 28) return;
        std::array sample{rows.front(), rows[rows.size() / 2], rows.back()};
        std::ranges::sort(sample, less);
        const auto pivot = sample[1];
        std::size_t left = 0, right = rows.size();
        for (;;) {
            while (less(rows[left], pivot)) ++left;
            do { --right; } while (less(pivot, rows[right]));
            if (left >= right) break;
            std::swap(rows[left++], rows[right]);
        }
        self(self, rows.subspan(left), depth - 1);
        self(self, rows.first(left), depth - 1);
    };
    partition(partition, pool, 2 * (static_cast<int>(std::bit_width(pool.size())) - 1));
    std::ranges::stable_sort(pool, less);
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
    return std::ranges::any_of(proposed, [=](const auto& row) { return row.Matches(unit, promotion); });
}

// Linux XP2 RVA 0x2ba6730
void PlayerPromotions::SetPromotionSelected(UInt unit, Int promotion, bool clear) {
    auto it = std::ranges::find_if(selections, [=](const auto& row) { return row.Matches(promotion); });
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

// Linux XP2 RVA 0x2c18060
void UnitExperience::Reset() {
    can_promote = notify_needed = at_threshold = false;
    points = 0;
    level = 1;
    unit.stored_promotions = no_finish_moves = 0;
    general_q8 = 256;
    attacking_q8 = 0;
    unit.citizen_name = -1;
    unit.veteran_name.clear();
    unit.promotions.clear();
}

// The host binds the parent reference when constructing this view.
// Linux XP2 RVA 0x2c18100
void UnitExperience::Initialize() {
    Reset();
}

// Linux XP2 RVA 0x213cfe0
Int UnitExperience::GetVeteranName() const {
    return unit.citizen_name;
}

// The XP2 setter increments even for negative arguments.
// Linux XP2 RVA 0x2422fe0
void UnitExperience::ChangePromoteNoFinishMoves(Int) {
    no_finish_moves = static_cast<Int>(static_cast<UInt>(no_finish_moves) + 1);
}

// Linux XP2 RVA 0x2ce4520
void UnitExperience::SetExperienceLocked(bool value) {
    at_threshold = value;
}

namespace {
UInt percent_q8(float amount) {
    const float value = amount * 0.01f;
    const float whole = std::floor(value);
    return (static_cast<UInt>(static_cast<Int>(whole)) << 8) |
           (static_cast<UInt>((value - whole) * 256.0f) & 255u);
}
}

// Linux XP2 RVA 0x2c18be0
Int UnitExperience::GetExperienceModifier(bool attacking, Int government_percent) const {
    UInt result = static_cast<UInt>(general_q8) + percent_q8(government_percent);
    if (attacking) result += percent_q8(static_cast<float>(attacking_q8) / 256.0f);
    return static_cast<Int>(result);
}

// Linux XP2 RVA 0x2c18cc0
void UnitExperience::ChangeGeneralExperienceModifier(Int amount) {
    general_q8 = static_cast<Int>(static_cast<UInt>(general_q8) + percent_q8(amount));
}

// Linux XP2 RVA 0x2c18d00
void UnitExperience::ChangeAttackingExperienceModifier(Int amount) {
    attacking_q8 = static_cast<Int>(static_cast<UInt>(attacking_q8) + (static_cast<UInt>(amount) << 8));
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
    return GetExperienceForLevel(level);
}

// Linux XP2 RVA 0x2c18d80
Int UnitExperience::GetExperienceForLevel(Int requested_level) const {
    const double square = static_cast<double>(requested_level) * requested_level;
    const Int truncated = square < 0x1p31 ? static_cast<Int>(square) : std::numeric_limits<Int>::min();
    const auto count = static_cast<Int>(static_cast<UInt>(truncated) + requested_level) / 2;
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

#if 0 // XP2 scaffold
// GameCore::Player::Espionage
// XP2 pending 0x2af0df0
c6::PlayerEspionage::~PlayerEspionage() {
    throw "TODO: reconstruct 0x2af0df0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::MissionHistoryRecord
// XP2 pending 0x2af5460
AutoVariableString c6::MissionHistoryRecord::toString() const {
    throw "TODO: reconstruct 0x2af5460";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Experience
// XP2 pending 0x2c3b410
GameCore::Unit::Experience & c6::UnitExperience::operator=(const GameCore::Unit::Experience &) {
    throw "TODO: reconstruct 0x2c3b410";
}
// XP2 pending 0x2c180e0
c6::UnitExperience::~UnitExperience() {
    throw "TODO: reconstruct 0x2c180e0";
}
// XP2 pending 0x2c18dd0
AutoVariableString c6::UnitExperience::toString() const {
    throw "TODO: reconstruct 0x2c18dd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::Player::RandomPromotionSelection, 20>
// XP2 pending 0x2baabb0
c6::PlayerPromotions::WeightedVector() {
    throw "TODO: reconstruct 0x2baabb0";
}
// XP2 pending 0x2baad70
c6::PlayerPromotions::~WeightedVector() {
    throw "TODO: reconstruct 0x2baad70";
}
// XP2 pending 0x2baabc0
unsigned int c6::PlayerPromotions::push_back(const GameCore::Player::RandomPromotionSelection & element, int iWeight) {
    throw "TODO: reconstruct 0x2baabc0";
}
// XP2 pending 0x2baac20
int c6::PlayerPromotions::size() const {
    throw "TODO: reconstruct 0x2baac20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::Player::RandomPromotionSelection, 20>::WeightedElement
// XP2 pending 0x2bb94e0
GameCore::Utilities::WeightedVector<GameCore::Player::RandomPromotionSelection, 20>::WeightedElement::WeightedElement() {
    throw "TODO: reconstruct 0x2bb94e0";
}
// XP2 pending 0x2bb96a0
GameCore::Utilities::WeightedVector<GameCore::Player::RandomPromotionSelection, 20>::WeightedElement::WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::Player::RandomPromotionSelection, 20>::WeightedElement & source) {
    throw "TODO: reconstruct 0x2bb96a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices
// XP2 pending 0x24349f0
c6::GrantUnitTypeUnlimitedPromotionChoices::~GrantUnitTypeUnlimitedPromotionChoices() {
    throw "TODO: reconstruct 0x24349f0";
}
// XP2 pending 0x24f1a90
c6::GrantUnitTypeUnlimitedPromotionChoices::GrantUnitTypeUnlimitedPromotionChoices() {
    throw "TODO: reconstruct 0x24f1a90";
}
// XP2 pending 0x236e7b0
const char * c6::GrantUnitTypeUnlimitedPromotionChoices::GetTypeName() {
    throw "TODO: reconstruct 0x236e7b0";
}
// XP2 pending 0x236e7c0
void c6::GrantUnitTypeUnlimitedPromotionChoices::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x236e7c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion
// XP2 pending 0x2434d10
c6::PlayerUnitsGrantRandomBasePromotion::~PlayerUnitsGrantRandomBasePromotion() {
    throw "TODO: reconstruct 0x2434d10";
}
// XP2 pending 0x24f96c0
c6::PlayerUnitsGrantRandomBasePromotion::PlayerUnitsGrantRandomBasePromotion() {
    throw "TODO: reconstruct 0x24f96c0";
}
// XP2 pending 0x2370e50
const char * c6::PlayerUnitsGrantRandomBasePromotion::GetTypeName() {
    throw "TODO: reconstruct 0x2370e50";
}
// XP2 pending 0x2370e60
void c6::PlayerUnitsGrantRandomBasePromotion::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2370e60";
}
#endif // XP2 scaffold
