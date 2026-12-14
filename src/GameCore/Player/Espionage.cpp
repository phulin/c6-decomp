#include "GameCore/Utilities/WeightedVector.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameCore/Player/Espionage.hpp"

#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "GameCore/Player/Elimination.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Player/Processor.hpp"

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <utility>

namespace Simulation {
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

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2af0700
Espionage Espionage::Create(Simulation::Int owner, Simulation::Elimination::Captivity& captivity) {
    Espionage state{owner};
    state.Reset(captivity);
    return state;
}

} // namespace GameCore::Player

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c17fe0
Experience Experience::Create(Instance& unit, Simulation::PlayerPromotions& player,
                                      bool& ready, bool& notify) {
    Experience state{unit, unit.health, player, ready, notify};
    state.Reset();
    return state;
}

// Linux XP2 RVA 0x2d900d0
Experience Experience::Copy(const Experience& source, Instance& unit,
                                    bool& ready, bool& notify) {
    Experience state{unit, unit.health, source.player, ready, notify};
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

} // namespace GameCore::Unit

namespace GameCore::Player {

// Linux XP2 RVA 0x2af47c0
const Instance& Espionage::GetPlayer() const { return *parent; }

// Linux XP2 RVA 0x2af4be0
Instance& Espionage::EditPlayer() { return *parent; }

// Linux XP2 RVA 0x2af0d00
void Espionage::Reset(Simulation::Elimination::Captivity& captivity) {
    capacity = global_offense = global_defense = extra_boosts = 0;
    captivity.spies.clear();
    off_map.clear();
    sources.clear();
    history.clear();
    counter_yields.clear();
    target_yields.clear();
}

// Linux XP2 RVA 0x2af0f20
void Espionage::Assign(const Espionage& source, Simulation::Elimination::Captivity& captivity,
                             const Simulation::Elimination::Captivity& source_captivity) {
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
void Espionage::Initialize(Instance& player, GameCore::Rules::Espionage::Shared::Instance& world) {
    using namespace Simulation::SpyOperations;
    parent = &player;
    owner = GetPlayer().GetID();
    major = world.contacts.game.GetConfiguration(owner).IsMajor();
    auto& captivity = world.captivity.at(owner);
    subscriptions.push_back(world.city_captured.Subscribe([this, &world](Simulation::Int previous, const auto& city) {
        OnCityCaptured(world, previous, city);
    }));
    subscriptions.push_back(world.player_destroyed.Subscribe([&captivity](Simulation::Int id) {
        captivity.OnPlayerDestroyed(id);
    }));
    // Success signals in subscription order, game offsets 0xf48 through 0x1020.
    for (auto type : {GameCore::Unit::Operations::SpyDisruptRocketry::GetOperationHash(), GameCore::Unit::Operations::SpyGreatWorkHeist::GetOperationHash(),
                      GameCore::Unit::Operations::SpyRecruitPartisans::GetOperationHash(), GameCore::Unit::Operations::SpySabotageProduction::GetOperationHash(),
                      GameCore::Unit::Operations::SpySiphonFunds::GetOperationHash(), GameCore::Unit::Operations::SpyStealTechBoost::GetOperationHash(),
                      GameCore::Unit::Operations::XP1::SpyFabricateScandal::GetOperationHash(), GameCore::Unit::Operations::XP1::SpyFomentUnrest::GetOperationHash(),
                      GameCore::Unit::Operations::XP1::SpyNeutralizeGovernor::GetOperationHash(), GameCore::Unit::Operations::XP2::SpyBreachDam::GetOperationHash()}) {
        subscriptions.push_back(world.mission_success[type].Subscribe(
            [this, &world](Simulation::Int id, const auto* city, bool detected) {
                OnSpySuccessful(world, id, city, detected);
            }));
    }
    archive_id = ComponentID{std::int16_t(owner), 26, 0}.GetBits();
    Reset(captivity);
}

// Linux XP2 RVA 0x2af19f0
void Espionage::Uninitialize() {
    for (auto& release : subscriptions) release();
    subscriptions.clear();
    archive_id = UINT32_MAX;
    parent = nullptr;
    owner = -1;
}

// Linux XP2 RVA 0x2af16b0
void Espionage::OnCityCaptured(GameCore::Rules::Espionage::Shared::Instance& world, Simulation::Int, const GameCore::City::Instance& city) {
    const auto& game = world.contacts.game;
    if (!game.turn_state(owner).alive) return;
    const auto& diplomacy = world.contacts.relations;
    if (city.key.owner != owner && !diplomacy.player(owner).HasAllied(city.key.owner, diplomacy)) return;
    const auto& terrain = world.placement.terrain.builder;
    auto& roster = terrain.game.grants;
    for (auto& [id, unit] : roster.players.at(owner).units) {
        const auto* plot = terrain.yields.map.GetPlot(unit.operations.location);
        if (!plot || Simulation::TeleportOperations::GetOwningCity(terrain.yields.plots.at(plot->index)) !=
                         city.GetComponentID() || !Simulation::TeleportOperations::IsSpy(roster.types.at(unit.type))) continue;
        const auto operation = Simulation::TeleportOperations::GetOperation(unit.GetEspionage());
        if (operation == -1) continue;
        auto& actor = world.manager(owner, id);
        actor.Clear();
        world.AbortMission(operation, actor);
    }
}

// Linux XP2 RVA 0x2af18f0
void Espionage::OnSpySuccessful(GameCore::Rules::Espionage::Shared::Instance& world, Simulation::Int player,
                                      const GameCore::City::Instance* city, bool) {
    if (player == -1 || !city || player != GetPlayer().GetID()) return;
    auto& grants = world.placement.terrain.builder.game.grants;
    for (auto [yield, percent] : target_yields) {
        const auto& rates = city->yields.value();
        const auto amount = rates.GetYield(yield);
        const auto percent_q8 = Simulation::Int(Simulation::UInt(percent) << 8);
        const auto scaled = Simulation::Int(std::int64_t(amount) * percent_q8 / (100 * 256));
        grants.GrantYield(EditPlayer().GetID(), yield, scaled, rates.rules.defs.types);
    }
}

// Linux XP2 RVA 0x2af1f30
void Espionage::ChangeSpyCapacity(Simulation::Int delta) {
    capacity = major ? Simulation::Int(Simulation::UInt(capacity) + delta) : 0;
}

// Linux XP2 RVA 0x2421980
void Espionage::ChangeGlobalOffenseBonus(Simulation::Int delta) {
    global_offense = Simulation::Int(Simulation::UInt(global_offense) + delta);
}

// Linux XP2 RVA 0x24219a0
void Espionage::ChangeGlobalDefenseBonus(Simulation::Int delta) {
    global_defense = Simulation::Int(Simulation::UInt(global_defense) + delta);
}

// Linux XP2 RVA 0x2bea380
Simulation::Int Espionage::GetGlobalOffenseBonus() const { return global_offense; }

// Linux XP2 RVA 0x2bea3c0
Simulation::Int Espionage::GetGlobalDefenseBonus() const { return global_defense; }

// Linux XP2 RVA 0x24219d0
void Espionage::ChangeExtraStealTechBoosts(Simulation::Int delta) {
    extra_boosts = Simulation::Int(Simulation::UInt(extra_boosts) + delta);
}

// Linux XP2 RVA 0x2af3060
void Espionage::AddCounterSpyYieldAwardPerLevel(Simulation::Int yield, Simulation::Int amount, Simulation::Int divisor) {
    counter_yields.push_back({yield, amount, divisor});
}

// Linux XP2 RVA 0x2af3090
void Espionage::RemoveCounterSpyYieldAwardPerLevel(Simulation::Int yield, Simulation::Int amount, Simulation::Int divisor) {
    // All three equality branches at 0x2af311d..0x2af312e skip the first such row.
    const auto it = std::ranges::find_if(counter_yields, [&](const auto& row) {
        return row.yield == yield || row.amount == amount || row.divisor == divisor;
    });
    if (it != counter_yields.end()) counter_yields.erase(it);
}

// Linux XP2 RVA 0x2af3260
void Espionage::ChangeTargetCitySpyYieldPercent(Simulation::Int yield, Simulation::Int percent) {
    if (yield == -1) return;
    const auto it = std::ranges::find(target_yields, yield, &TargetYield::yield);
    if (it == target_yields.end()) target_yields.push_back({yield, percent});
    else it->percent = Simulation::Int(Simulation::UInt(it->percent) + percent);
}

// Linux XP2 RVA 0x2af3360
Simulation::Int Espionage::GetTargetCitySpyYieldPercent(Simulation::Int yield) const {
    if (yield == -1) return 0;
    const auto it = std::ranges::find(target_yields, yield, &TargetYield::yield);
    return it == target_yields.end() ? 0 : it->percent;
}

// Linux XP2 RVA 0x2af1ad0
void Espionage::DoTurn(Simulation::Int turn) {
    TurnStartExpireSources(turn);
    TurnStartReturnSpies(turn);
    CheckNotifications();
}

// Linux XP2 RVA 0x2af1af0
void Espionage::TurnStartExpireSources(Simulation::Int turn) {
    std::erase_if(sources, [turn](const auto& source) { return source.expires <= turn; });
}

// Linux XP2 RVA 0x2af1bc0
void Espionage::TurnStartReturnSpies(Simulation::Int turn) {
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
                if (notify) notify(owner, GameCore::Reporting::Notification::Instance{.type = mission_aborted, .location = *home});
            }
        } else if (spy.return_turn <= turn) {
            AddReturningSpy(spy);
        } else {
            off_map.push_back(spy);
        }
    }
}

// Linux XP2 RVA 0x2af1ec0
void Espionage::CheckNotifications() const {
    if (notify) notify(owner, GameCore::Reporting::Notification::Instance{.type = escape_route});
    if (notify) notify(owner, GameCore::Reporting::Notification::Instance{.type = dragnet_priority});
}

// Linux XP2 RVA 0x2af25f0
void Espionage::MoveSpyOffMap(Simulation::SpyUnit& spy, Simulation::UInt type_hash, Simulation::Int return_turn, Simulation::PlotCoord destination) {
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
Simulation::SpyUnit* Espionage::AddReturningSpy(const OffMapSpy& saved) {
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

} // namespace GameCore::Player

namespace Simulation {

// Linux XP2 RVA 0x1fe5c10
void SpyUnit::SetAiController(UInt value) {
    controller = value;
}

}

namespace GameCore::Player {

// Linux XP2 RVA 0x21d63a0
Simulation::UInt Espionage::GetNumSpiesOffMap() const {
    return static_cast<Simulation::UInt>(off_map.size());
}

// Linux XP2 RVA 0x2704950
const OffMapSpy& Espionage::GetNthOffMapSpy(Simulation::Int index) const {
    return off_map.at(static_cast<Simulation::UInt>(index));
}

// Linux XP2 RVA 0x2af2ea0
void Espionage::AddCityWithSources(Simulation::WorkerCityID city, Simulation::Int turn, Simulation::Int operation_turns,
                                        Simulation::Int multiplier, const Simulation::Economic& economic) {
    const auto duration = static_cast<Simulation::UInt>(operation_turns) * multiplier;
    const auto adjusted = economic.AdjustForGameSpeed(static_cast<Simulation::Int>(duration << 8)) >> 8;
    sources.push_back({city, static_cast<Simulation::Int>(static_cast<Simulation::UInt>(turn) + adjusted)});
}

// Linux XP2 RVA 0x2af2f60
bool Espionage::IsCityWithSources(Simulation::WorkerCityID city) const {
    return std::ranges::find(sources, city, &Simulation::CityWithSources::city) != sources.end();
}

// Linux XP2 RVA 0x2af2fd0
Simulation::Int Espionage::GetSourceTurnsRemaining(const Simulation::WorkerCityID* city, Simulation::Int turn) const {
    if (!city) return 0;
    const auto it = std::ranges::find(sources, *city, &Simulation::CityWithSources::city);
    return it == sources.end() ? 0 : static_cast<Simulation::Int>(static_cast<Simulation::UInt>(it->expires) - turn);
}

// Linux XP2 RVA 0x2af3420
bool Espionage::HasEscapingSpy(std::span<const Simulation::SpyDecisionUnit> own) const {
    return std::ranges::any_of(own, Simulation::escaping);
}

// Linux XP2 RVA 0x2af3540
bool Espionage::IsTrackingSpy(std::span<const Simulation::SpyDecisionUnit> majors) const {
    return std::ranges::any_of(majors, [this](const auto& u) { return Simulation::pursued(u, owner); });
}

// Linux XP2 RVA 0x2af3700
const Simulation::TurnUnit* Espionage::GetNextEscapingSpy(std::span<const Simulation::SpyDecisionUnit> own) const {
    for (const auto& u : own) if (Simulation::escaping(u)) return &u.unit;
    return nullptr;
}

// Linux XP2 RVA 0x2af3810
const Simulation::TurnUnit* Espionage::GetNextPursuedSpy(std::span<const Simulation::SpyDecisionUnit> majors) const {
    for (const auto& u : majors) if (Simulation::pursued(u, owner)) return &u.unit;
    return nullptr;
}

} // namespace GameCore::Player

namespace Simulation {

// Linux XP2 RVA 0x2be1880
bool PlayerPromotions::IsPromotionOfValidClass(Int type, Int promotion) const {
    return static_cast<UInt>(type) < types.size() && static_cast<UInt>(promotion) < definitions.size()
        && types[type].promotion_class == definitions[promotion].promotion_class;
}

// Partial. Only the promotion tables from Player::Units::Reset.
// Linux XP2 RVA 0x2ba4620
void PlayerPromotions::ResetPromotionChoices(Initialization::GrantPlayer& owner) {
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

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236e800
bool GrantUnitTypeUnlimitedPromotionChoices::Initialize(std::optional<Simulation::Int> unit_type) {
    type = unit_type.value_or(-1);
    return true;
}

// Linux XP2 RVA 0x236e870
bool GrantUnitTypeUnlimitedPromotionChoices::Apply(Simulation::PlayerPromotions& player) const {
    player.AddUnlimitedPromotionChoiceUnitType(type);
    return true;
}

// Linux XP2 RVA 0x236e890
bool GrantUnitTypeUnlimitedPromotionChoices::Remove(Simulation::PlayerPromotions& player) const {
    player.RemoveUnlimitedPromotionChoiceUnitType(type);
    return true;
}

// Linux XP2 RVA 0x2370e70
bool PlayerUnitsGrantRandomBasePromotion::Initialize(std::optional<Simulation::Int> unit_type) {
    type = unit_type.value_or(-1);
    return true;
}

// Linux XP2 RVA 0x2370ee0
bool PlayerUnitsGrantRandomBasePromotion::Apply(
        Simulation::PlayerPromotions& player, Simulation::Initialization::StartingGrants& grants, Simulation::Int owner) const {
    player.AddRandomBasePromotion(grants, owner, type);
    return true;
}

// Linux XP2 RVA 0x2370f00
bool PlayerUnitsGrantRandomBasePromotion::Remove() const {
    return false;
}

} // namespace GameEffects::Effects

namespace Simulation {

// Linux XP2 RVA 0x2ba6e10
bool PlayerPromotions::AddRandomBasePromotion(Initialization::StartingGrants& grants, Int owner, Int type) {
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
        std::vector<RandomPromotionSelection>& pool, GameCore::Random& rng) {
    return GameCore::Utilities::WeightedVector<RandomPromotionSelection, 20>::RemoveAtRandom(pool, rng);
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

}

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c18060
void Experience::Reset() {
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
void Experience::Initialize() {
    Reset();
}

// Linux XP2 RVA 0x213cfe0
Simulation::Int Experience::GetVeteranName() const {
    return unit.citizen_name;
}

// The XP2 setter increments even for negative arguments.
// Linux XP2 RVA 0x2422fe0
void Experience::ChangePromoteNoFinishMoves(Simulation::Int) {
    no_finish_moves = static_cast<Simulation::Int>(static_cast<Simulation::UInt>(no_finish_moves) + 1);
}

// Linux XP2 RVA 0x2ce4520
void Experience::SetExperienceLocked(bool value) {
    at_threshold = value;
}

} // namespace GameCore::Unit

namespace Simulation {

namespace {
UInt percent_q8(float amount) {
    const float value = amount * 0.01f;
    const float whole = std::floor(value);
    return (static_cast<UInt>(static_cast<Int>(whole)) << 8) |
           (static_cast<UInt>((value - whole) * 256.0f) & 255u);
}
}

}

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c18be0
Simulation::Int Experience::GetExperienceModifier(bool attacking, Simulation::Int government_percent) const {
    Simulation::UInt result = static_cast<Simulation::UInt>(general_q8) + Simulation::percent_q8(government_percent);
    if (attacking) result += Simulation::percent_q8(static_cast<float>(attacking_q8) / 256.0f);
    return static_cast<Simulation::Int>(result);
}

// Linux XP2 RVA 0x2c18cc0
void Experience::ChangeGeneralExperienceModifier(Simulation::Int amount) {
    general_q8 = static_cast<Simulation::Int>(static_cast<Simulation::UInt>(general_q8) + Simulation::percent_q8(amount));
}

// Linux XP2 RVA 0x2c18d00
void Experience::ChangeAttackingExperienceModifier(Simulation::Int amount) {
    attacking_q8 = static_cast<Simulation::Int>(static_cast<Simulation::UInt>(attacking_q8) + (static_cast<Simulation::UInt>(amount) << 8));
}

// Linux XP2 RVA 0x2c181d0
bool Experience::CanEarnPromotion(Simulation::Int promotion, bool ignore_choices) const {
    if (static_cast<Simulation::UInt>(promotion) >= player.definitions.size() || HasPromotion(promotion)) return false;
    if (!ignore_choices && player.types[unit.type].random_choices > 0 &&
        !player.IsProposedPromotion(unit.id, promotion)) return false;
    if (!player.IsPromotionOfValidClass(unit.type, promotion)) return false;
    const auto& prereqs = player.definitions[promotion].prerequisites;
    return prereqs.empty() || std::ranges::any_of(prereqs, [this](Simulation::Int p) { return HasPromotion(p); });
}

// Linux XP2 RVA 0x2c18330
bool Experience::HasPromotion(Simulation::Int promotion) const {
    return unit.promotions.contains(promotion);
}

// Linux XP2 RVA 0x2c18350
std::vector<Simulation::Int> Experience::GetPromotions() const {
    return {unit.promotions.begin(), unit.promotions.end()};
}

// Linux XP2 RVA 0x2c183d0
void Experience::SetPromotion(Simulation::Int promotion) {
    unit.promotions.insert(promotion);
    if (promoted) promoted(promotion);
    if (report) report(0x661109d9, promotion);
}

// Linux XP2 RVA 0x2c18460
void Experience::GrantPromotion(Simulation::Int promotion, bool ignore_choices) {
    if (!CanEarnPromotion(promotion, ignore_choices)) return;
    player.SetPromotionSelected(unit.id, promotion, false);
    SetPromotion(promotion);
}

// Linux XP2 RVA 0x2c186f0
Simulation::Int Experience::GetExperienceForNextLevel() const {
    return GetExperienceForLevel(level);
}

// Linux XP2 RVA 0x2c18d80
Simulation::Int Experience::GetExperienceForLevel(Simulation::Int requested_level) const {
    const double square = static_cast<double>(requested_level) * requested_level;
    const Simulation::Int truncated = square < 0x1p31 ? static_cast<Simulation::Int>(square) : std::numeric_limits<Simulation::Int>::min();
    const auto count = static_cast<Simulation::Int>(static_cast<Simulation::UInt>(truncated) + requested_level) / 2;
    return static_cast<Simulation::Int>(static_cast<Simulation::UInt>(count) * player.level_multiplier * 3u);
}

// Linux XP2 RVA 0x2c18730
Simulation::Int Experience::GetExperiencePoints() const {
    return points;
}

// Linux XP2 RVA 0x2c18740
void Experience::ChangeExperience(Simulation::Int delta) {
    if (delta <= 0 || at_threshold || health.IsDead() || health.barbarian) return;
    points = static_cast<Simulation::Int>(static_cast<Simulation::UInt>(points) + delta);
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
Simulation::Int Experience::GetLevel() const {
    return level;
}

// Linux XP2 RVA 0x2c18d30
void Experience::SetVeteranName(Simulation::Int name) {
    unit.citizen_name = name;
    if (report) report(0xa479f83f, -1);
}

// Linux XP2 RVA 0x2c18db0
void Experience::SetLevelAndExperience(Simulation::Int new_level, Simulation::Int experience) {
    can_promote = notify_needed = at_threshold = false;
    level = new_level;
    points = 0;
    ChangeExperience(experience);
}

} // namespace GameCore::Unit

namespace GameCore::Player {

// XP2 pending 0x2af0df0
void Espionage::Destruct() {
    /* XP2 assembly
    0x2af0df0: push   rbx
    0x2af0df1: mov    rbx,rdi
    0x2af0df4: lea    rdi,[rbx+0x2d0]
    0x2af0dfb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2af0e00: lea    rdi,[rbx+0x2c0]
    0x2af0e07: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2af0e0c: lea    rdi,[rbx+0x2b0]
    0x2af0e13: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2af0e18: lea    rdi,[rbx+0x2a0]
    0x2af0e1f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2af0e24: lea    rdi,[rbx+0x290]
    0x2af0e2b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2af0e30: lea    rdi,[rbx+0x280]
    0x2af0e37: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2af0e3c: lea    rdi,[rbx+0x270]
    0x2af0e43: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2af0e48: lea    rdi,[rbx+0x260]
    0x2af0e4f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2af0e54: lea    rdi,[rbx+0x250]
    0x2af0e5b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2af0e60: lea    rdi,[rbx+0x240]
    0x2af0e67: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2af0e6c: lea    rdi,[rbx+0x230]
    0x2af0e73: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2af0e78: lea    rdi,[rbx+0x220]
    0x2af0e7f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2af0e84: lea    rdi,[rbx+0x1f0]
    0x2af0e8b: call   1e78560 <FAutoVariable<eastl::vector<GameCore::Player::TargetCitySpyYieldPercent, eastl::allocator>, GameCore::Player::Espionage>::~FAutoVariable()@plt>
    0x2af0e90: lea    rdi,[rbx+0x1c0]
    0x2af0e97: call   1f12e10 <FAutoVariable<eastl::vector<GameCore::Player::CounterSpyYieldAward, eastl::allocator>, GameCore::Player::Espionage>::~FAutoVariable()@plt>
    0x2af0e9c: lea    rdi,[rbx+0x190]
    0x2af0ea3: call   1f94010 <FAutoVariable<eastl::vector<GameCore::Player::MissionHistoryRecord, eastl::allocator>, GameCore::Player::Espionage>::~FAutoVariable()@plt>
    0x2af0ea8: lea    rdi,[rbx+0x160]
    0x2af0eaf: call   1f67570 <FAutoVariable<eastl::vector<GameCore::Player::CityWithSources, eastl::allocator>, GameCore::Player::Espionage>::~FAutoVariable()@plt>
    0x2af0eb4: lea    rdi,[rbx+0x130]
    0x2af0ebb: call   1f03450 <FAutoVariable<eastl::vector<GameCore::Player::OffMapSpy, eastl::allocator>, GameCore::Player::Espionage>::~FAutoVariable()@plt>
    0x2af0ec0: lea    rdi,[rbx+0x100]
    0x2af0ec7: call   1edf450 <FAutoVariable<eastl::vector<GameCore::Player::CapturedSpy, eastl::allocator>, GameCore::Player::Espionage>::~FAutoVariable()@plt>
    0x2af0ecc: lea    rdi,[rbx+0xe8]
    0x2af0ed3: call   1e04e40 <FAutoVariable<int, GameCore::Player::Espionage>::~FAutoVariable()@plt>
    0x2af0ed8: lea    rdi,[rbx+0xd0]
    0x2af0edf: call   1e04e40 <FAutoVariable<int, GameCore::Player::Espionage>::~FAutoVariable()@plt>
    0x2af0ee4: lea    rdi,[rbx+0xb8]
    0x2af0eeb: call   1e04e40 <FAutoVariable<int, GameCore::Player::Espionage>::~FAutoVariable()@plt>
    0x2af0ef0: lea    rdi,[rbx+0xa0]
    0x2af0ef7: call   1e04e40 <FAutoVariable<int, GameCore::Player::Espionage>::~FAutoVariable()@plt>
    0x2af0efc: lea    rdi,[rbx+0x98]
    0x2af0f03: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2af0f08: mov    rdi,rbx
    0x2af0f0b: pop    rbx
    0x2af0f0c: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
    ::xp2::unimplemented(0x2af0df0);
}

// XP2 pending 0x2af5460
AutoVariableString MissionHistoryRecord::toString() const {
    /* XP2 assembly
    0x2af5460: push   r15
    0x2af5462: push   r14
    0x2af5464: push   r13
    0x2af5466: push   r12
    0x2af5468: push   rbx
    0x2af5469: mov    rbx,rsi
    0x2af546c: mov    r14,rdi
    0x2af546f: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2af5474: mov    esi,0x100
    0x2af5479: mov    rdi,r14
    0x2af547c: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2af5481: mov    edx,DWORD PTR [rbx]
    0x2af5483: mov    ecx,DWORD PTR [rbx+0x4]
    0x2af5486: mov    r8d,DWORD PTR [rbx+0x8]
    0x2af548a: mov    r9d,DWORD PTR [rbx+0xc]
    0x2af548e: mov    r10d,DWORD PTR [rbx+0x10]
    0x2af5492: mov    r11d,DWORD PTR [rbx+0x14]
    0x2af5496: mov    r15d,DWORD PTR [rbx+0x18]
    0x2af549a: mov    r12d,DWORD PTR [rbx+0x1c]
    0x2af549e: mov    r13d,DWORD PTR [rbx+0x20]
    0x2af54a2: mov    ebx,DWORD PTR [rbx+0x24]
    0x2af54a5: lea    rsi,[rip+0x468d5e]        # 2f5e20a <GameCore::INVALID_ID+0x226>
    0x2af54ac: mov    eax,0x0
    0x2af54b1: mov    rdi,r14
    0x2af54b4: push   rbx
    0x2af54b5: push   r13
    0x2af54b7: push   r12
    0x2af54b9: push   r15
    0x2af54bb: push   r11
    0x2af54bd: push   r10
    0x2af54bf: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2af54c4: add    rsp,0x30
    0x2af54c8: mov    rax,r14
    0x2af54cb: pop    rbx
    0x2af54cc: pop    r12
    0x2af54ce: pop    r13
    0x2af54d0: pop    r14
    0x2af54d2: pop    r15
    0x2af54d4: ret
    0x2af54d5: mov    rbx,rax
    0x2af54d8: mov    rdi,r14
    0x2af54db: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2af54e0: mov    rdi,rbx
    0x2af54e3: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2af5460);
}

// XP2 pending 0x2af4b60
void OffMapSpy::Destruct() {
    /* XP2 assembly
    0x2af4b60: add    rdi,0x28
    0x2af4b64: jmp    1eb7f90 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    ::xp2::unimplemented(0x2af4b60);
}

// XP2 pending 0x2af5340
AutoVariableString OffMapSpy::toString() const {
    /* XP2 assembly
    0x2af5340: push   r15
    0x2af5342: push   r14
    0x2af5344: push   r12
    0x2af5346: push   rbx
    0x2af5347: push   rax
    0x2af5348: mov    r15,rsi
    0x2af534b: mov    r14,rdi
    0x2af534e: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2af5353: mov    esi,0x100
    0x2af5358: mov    rdi,r14
    0x2af535b: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2af5360: mov    edx,DWORD PTR [r15+0x4]
    0x2af5364: mov    ecx,DWORD PTR [r15+0x8]
    0x2af5368: mov    r8d,DWORD PTR [r15+0xc]
    0x2af536c: mov    r9d,DWORD PTR [r15+0x10]
    0x2af5370: mov    r10d,DWORD PTR [r15+0x14]
    0x2af5374: mov    ebx,DWORD PTR [r15+0x40]
    0x2af5378: lea    rsi,[rip+0x468df6]        # 2f5e175 <GameCore::INVALID_ID+0x191>
    0x2af537f: mov    eax,0x0
    0x2af5384: mov    rdi,r14
    0x2af5387: push   rbx
    0x2af5388: push   r10
    0x2af538a: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2af538f: add    rsp,0x10
    0x2af5393: add    r15,0x28
    0x2af5397: mov    rdi,r15
    0x2af539a: call   1fb7610 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2af539f: mov    rbx,rax
    0x2af53a2: mov    rdi,r15
    0x2af53a5: call   1f6a4e0 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2af53aa: mov    r15,rax
    0x2af53ad: cmp    rbx,r15
    0x2af53b0: je     2af53d8
    0x2af53b2: lea    r12,[rip+0x468dad]        # 2f5e166 <GameCore::INVALID_ID+0x182>
    0x2af53b9: nop    DWORD PTR [rax+0x0]
    0x2af53c0: mov    edx,DWORD PTR [rbx]
    0x2af53c2: xor    eax,eax
    0x2af53c4: mov    rdi,r14
    0x2af53c7: mov    rsi,r12
    0x2af53ca: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x2af53cf: add    rbx,0x4
    0x2af53d3: cmp    r15,rbx
    0x2af53d6: jne    2af53c0
    0x2af53d8: mov    rax,r14
    0x2af53db: add    rsp,0x8
    0x2af53df: pop    rbx
    0x2af53e0: pop    r12
    0x2af53e2: pop    r14
    0x2af53e4: pop    r15
    0x2af53e6: ret
    0x2af53e7: jmp    2af53eb
    0x2af53e9: jmp    2af53eb
    0x2af53eb: mov    rbx,rax
    0x2af53ee: mov    rdi,r14
    0x2af53f1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2af53f6: mov    rdi,rbx
    0x2af53f9: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2af5340);
}

// XP2 pending 0x2af8990
GameCore::Player::OffMapSpy & OffMapSpy::Assign(GameCore::Player::OffMapSpy &&) {
    /* XP2 assembly
    0x2af8990: push   r14
    0x2af8992: push   rbx
    0x2af8993: push   rax
    0x2af8994: mov    r14,rsi
    0x2af8997: mov    rbx,rdi
    0x2af899a: mov    rax,QWORD PTR [r14+0x10]
    0x2af899e: mov    QWORD PTR [rbx+0x10],rax
    0x2af89a2: movups xmm0,XMMWORD PTR [r14]
    0x2af89a6: movups XMMWORD PTR [rbx],xmm0
    0x2af89a9: mov    rax,QWORD PTR [r14+0x18]
    0x2af89ad: mov    QWORD PTR [rbx+0x18],rax
    0x2af89b1: mov    eax,DWORD PTR [r14+0x20]
    0x2af89b5: mov    DWORD PTR [rbx+0x20],eax
    0x2af89b8: lea    rdi,[rbx+0x28]
    0x2af89bc: lea    rsi,[r14+0x28]
    0x2af89c0: call   1f055d0 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2af89c5: mov    eax,DWORD PTR [r14+0x40]
    0x2af89c9: mov    DWORD PTR [rbx+0x40],eax
    0x2af89cc: mov    rax,rbx
    0x2af89cf: add    rsp,0x8
    0x2af89d3: pop    rbx
    0x2af89d4: pop    r14
    0x2af89d6: ret
    */
    ::xp2::unimplemented(0x2af8990);
}

// XP2 pending 0x2afe670
GameCore::Player::OffMapSpy & OffMapSpy::Assign(const GameCore::Player::OffMapSpy &) {
    /* XP2 assembly
    0x2afe670: push   r14
    0x2afe672: push   rbx
    0x2afe673: push   rax
    0x2afe674: mov    r14,rsi
    0x2afe677: mov    rbx,rdi
    0x2afe67a: mov    eax,DWORD PTR [r14+0x20]
    0x2afe67e: mov    DWORD PTR [rbx+0x20],eax
    0x2afe681: movups xmm0,XMMWORD PTR [r14]
    0x2afe685: movups xmm1,XMMWORD PTR [r14+0x10]
    0x2afe68a: movups XMMWORD PTR [rbx+0x10],xmm1
    0x2afe68e: movups XMMWORD PTR [rbx],xmm0
    0x2afe691: lea    rdi,[rbx+0x28]
    0x2afe695: lea    rsi,[r14+0x28]
    0x2afe699: call   1f4f580 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2afe69e: mov    eax,DWORD PTR [r14+0x40]
    0x2afe6a2: mov    DWORD PTR [rbx+0x40],eax
    0x2afe6a5: mov    rax,rbx
    0x2afe6a8: add    rsp,0x8
    0x2afe6ac: pop    rbx
    0x2afe6ad: pop    r14
    0x2afe6af: ret
    */
    ::xp2::unimplemented(0x2afe670);
}

} // namespace GameCore::Player

namespace GameCore::Unit {

// XP2 pending 0x2c180e0
void Experience::Destruct() {
    /* XP2 assembly
    0x2c180e0: push   rbx
    0x2c180e1: mov    rbx,rdi
    0x2c180e4: lea    rdi,[rbx+0x30]
    0x2c180e8: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2c180ed: lea    rdi,[rbx+0x20]
    0x2c180f1: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2c180f6: mov    rdi,rbx
    0x2c180f9: pop    rbx
    0x2c180fa: jmp    1f88790 <GameCore::ParentPtr<GameCore::Unit::Instance>::~ParentPtr()@plt>
    */
    ::xp2::unimplemented(0x2c180e0);
}

// XP2 pending 0x2c18dd0
AutoVariableString Experience::toString() const {
    /* XP2 assembly
    0x2c18dd0: push   rbp
    0x2c18dd1: push   r15
    0x2c18dd3: push   r14
    0x2c18dd5: push   r13
    0x2c18dd7: push   r12
    0x2c18dd9: push   rbx
    0x2c18dda: sub    rsp,0x28
    0x2c18dde: mov    r15,rsi
    0x2c18de1: mov    r14,rdi
    0x2c18de4: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2c18de9: mov    esi,0x200
    0x2c18dee: mov    rdi,r14
    0x2c18df1: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2c18df6: movzx  eax,BYTE PTR [r15+0x8]
    0x2c18dfb: mov    DWORD PTR [rsp+0xc],eax
    0x2c18dff: movzx  eax,BYTE PTR [r15+0x9]
    0x2c18e04: mov    DWORD PTR [rsp+0x8],eax
    0x2c18e08: movzx  r13d,BYTE PTR [r15+0xa]
    0x2c18e0d: mov    ebp,DWORD PTR [r15+0xc]
    0x2c18e11: mov    eax,DWORD PTR [r15+0x10]
    0x2c18e15: mov    QWORD PTR [rsp+0x20],rax
    0x2c18e1a: mov    eax,DWORD PTR [r15+0x14]
    0x2c18e1e: mov    QWORD PTR [rsp+0x18],rax
    0x2c18e23: mov    eax,DWORD PTR [r15+0x18]
    0x2c18e27: mov    QWORD PTR [rsp+0x10],rax
    0x2c18e2c: lea    rdi,[r15+0x28]
    0x2c18e30: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2c18e35: movss  DWORD PTR [rsp+0x4],xmm0
    0x2c18e3b: lea    rdi,[r15+0x2c]
    0x2c18e3f: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2c18e44: mov    r12d,eax
    0x2c18e47: lea    rdi,[r15+0x20]
    0x2c18e4b: call   1f3d700 <String::Base<(String::Encoding)1>::c_str() const@plt>
    0x2c18e50: mov    rbx,rax
    0x2c18e53: movss  xmm0,DWORD PTR [rsp+0x4]
    0x2c18e59: cvtss2sd xmm0,xmm0
    0x2c18e5d: sub    rsp,0x8
    0x2c18e61: lea    rsi,[rip+0x35810c]        # 2f70f74 <Serialization::CurrentVersion+0x4>
    0x2c18e68: mov    al,0x1
    0x2c18e6a: mov    rdi,r14
    0x2c18e6d: mov    edx,DWORD PTR [rsp+0x14]
    0x2c18e71: mov    ecx,DWORD PTR [rsp+0x10]
    0x2c18e75: mov    r8d,r13d
    0x2c18e78: mov    r9d,ebp
    0x2c18e7b: push   rbx
    0x2c18e7c: push   r12
    0x2c18e7e: push   QWORD PTR [rsp+0x28]
    0x2c18e82: push   QWORD PTR [rsp+0x38]
    0x2c18e86: push   QWORD PTR [rsp+0x48]
    0x2c18e8a: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2c18e8f: add    rsp,0x30
    0x2c18e93: add    r15,0x30
    0x2c18e97: mov    rdi,r15
    0x2c18e9a: call   1e5cd30 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c18e9f: mov    rbx,rax
    0x2c18ea2: mov    rdi,r15
    0x2c18ea5: call   1e1da40 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c18eaa: cmp    rbx,rax
    0x2c18ead: je     2c18ef9
    0x2c18eaf: lea    r12,[rip+0x2d3ff8]        # 2eeceae <typeinfo name for GameCore::Barbarian::ClansManager::SubscribeToSignals()::$_3+0x64e>
    0x2c18eb6: lea    r13,[rip+0x2138a7]        # 2e2c764 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x304>
    0x2c18ebd: nop    DWORD PTR [rax]
    0x2c18ec0: mov    rdi,r15
    0x2c18ec3: call   1e5cd30 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c18ec8: cmp    rbx,rax
    0x2c18ecb: je     2c18ed8
    0x2c18ecd: mov    rdi,r14
    0x2c18ed0: mov    rsi,r13
    0x2c18ed3: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2c18ed8: movzx  edx,BYTE PTR [rbx]
    0x2c18edb: xor    eax,eax
    0x2c18edd: mov    rdi,r14
    0x2c18ee0: mov    rsi,r12
    0x2c18ee3: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x2c18ee8: add    rbx,0x1
    0x2c18eec: mov    rdi,r15
    0x2c18eef: call   1e1da40 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c18ef4: cmp    rbx,rax
    0x2c18ef7: jne    2c18ec0
    0x2c18ef9: lea    rsi,[rip+0x27ceba]        # 2e95dba <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x68a>
    0x2c18f00: mov    rdi,r14
    0x2c18f03: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2c18f08: mov    rax,r14
    0x2c18f0b: add    rsp,0x28
    0x2c18f0f: pop    rbx
    0x2c18f10: pop    r12
    0x2c18f12: pop    r13
    0x2c18f14: pop    r14
    0x2c18f16: pop    r15
    0x2c18f18: pop    rbp
    0x2c18f19: ret
    0x2c18f1a: jmp    2c18f1c
    0x2c18f1c: mov    rbx,rax
    0x2c18f1f: mov    rdi,r14
    0x2c18f22: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2c18f27: mov    rdi,rbx
    0x2c18f2a: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2c18dd0);
}

// XP2 pending 0x2c3b410
GameCore::Unit::Experience & Experience::Assign(const GameCore::Unit::Experience &) {
    /* XP2 assembly
    0x2c3b410: push   r14
    0x2c3b412: push   rbx
    0x2c3b413: push   rax
    0x2c3b414: mov    r14,rsi
    0x2c3b417: mov    rbx,rdi
    0x2c3b41a: call   1fb0b50 <GameCore::ParentPtr<GameCore::Unit::Instance>::operator=(GameCore::ParentPtr<GameCore::Unit::Instance> const&)@plt>
    0x2c3b41f: movups xmm0,XMMWORD PTR [r14+0x8]
    0x2c3b424: movups XMMWORD PTR [rbx+0x8],xmm0
    0x2c3b428: mov    eax,DWORD PTR [r14+0x18]
    0x2c3b42c: mov    DWORD PTR [rbx+0x18],eax
    0x2c3b42f: lea    rdi,[rbx+0x20]
    0x2c3b433: lea    rsi,[r14+0x20]
    0x2c3b437: call   1e67f40 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1> const&)@plt>
    0x2c3b43c: lea    rdi,[rbx+0x28]
    0x2c3b440: lea    rsi,[r14+0x28]
    0x2c3b444: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2c3b449: lea    rdi,[rbx+0x2c]
    0x2c3b44d: lea    rsi,[r14+0x2c]
    0x2c3b451: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2c3b456: lea    rdi,[rbx+0x30]
    0x2c3b45a: lea    rsi,[r14+0x30]
    0x2c3b45e: call   1ef5aa0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2c3b463: mov    eax,DWORD PTR [r14+0x48]
    0x2c3b467: mov    DWORD PTR [rbx+0x48],eax
    0x2c3b46a: mov    rax,rbx
    0x2c3b46d: add    rsp,0x8
    0x2c3b471: pop    rbx
    0x2c3b472: pop    r14
    0x2c3b474: ret
    */
    ::xp2::unimplemented(0x2c3b410);
}

} // namespace GameCore::Unit

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236e7b0
const char* GrantUnitTypeUnlimitedPromotionChoices::GetTypeName() { return "EFFECT_GRANT_UNIT_TYPE_UNLIMITED_PROMOTION_CHOICES"; }

// Linux XP2 RVA 0x236e7c0
void GrantUnitTypeUnlimitedPromotionChoices::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("UnitType")
        .ArgumentType("database")
        .DatabaseKind("KIND_UNIT")
        .IsRequired();
}

// XP2 pending 0x24f1a90
void GrantUnitTypeUnlimitedPromotionChoices::Construct() {
    /* XP2 assembly
    0x24f1a90: push   rbx
    0x24f1a91: mov    rbx,rdi
    0x24f1a94: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24f1a99: mov    rax,QWORD PTR [rip+0x162dce0]        # 3b1f780 <vtable for GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices+0xd5f98>
    0x24f1aa0: add    rax,0x10
    0x24f1aa4: mov    QWORD PTR [rbx],rax
    0x24f1aa7: pop    rbx
    0x24f1aa8: ret
    */
    ::xp2::unimplemented(0x24f1a90);
}

// Linux XP2 RVA 0x2370e50
const char* PlayerUnitsGrantRandomBasePromotion::GetTypeName() { return "EFFECT_GRANT_RANDOM_BASE_PROMOTION"; }

// Linux XP2 RVA 0x2370e60
void PlayerUnitsGrantRandomBasePromotion::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24f96c0
void PlayerUnitsGrantRandomBasePromotion::Construct() {
    /* XP2 assembly
    0x24f96c0: push   rbx
    0x24f96c1: mov    rbx,rdi
    0x24f96c4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24f96c9: mov    rax,QWORD PTR [rip+0x16159c0]        # 3b0f090 <vtable for GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion+0xc49d0>
    0x24f96d0: add    rax,0x10
    0x24f96d4: mov    QWORD PTR [rbx],rax
    0x24f96d7: pop    rbx
    0x24f96d8: ret
    */
    ::xp2::unimplemented(0x24f96c0);
}

} // namespace GameEffects::Effects
