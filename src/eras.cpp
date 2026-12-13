#include "c6/eras.hpp"
#include "c6/history.hpp"
#include "c6/world_turn.hpp"
#include "c6/player_events.hpp"
#include "c6/city_transfer.hpp"

#include <algorithm>
#include <bit>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <utility>

namespace c6::eras {
namespace {

constexpr Int maximum = std::numeric_limits<Int>::max();
constexpr Hash age_report = 0x2c333ac8;
// PlayerScores stores modifier words starting at 0x20, with spy missions at 0x64.
constexpr Int spy_modifier = 17;

bool valid(const auto& rows, Int i) {
    return i >= 0 && static_cast<std::size_t>(i) < rows.size();
}

Int add(Int a, Int b) {
    return static_cast<Int>(static_cast<std::uint32_t>(a) + b);
}

Int subtract(Int a, Int b) {
    return static_cast<Int>(static_cast<std::uint32_t>(a) - b);
}

Int multiply(Int a, Int b) {
    return static_cast<Int>(static_cast<std::uint32_t>(a) * b);
}

Int starting_era(const initialization::Configuration& config) {
    if (config.start_era < config.eras.size()) return static_cast<Int>(config.start_era);
    auto it = std::ranges::find(config.eras, config.start_era, &initialization::Era::type);
    return it == config.eras.end() ? -1 : static_cast<Int>(it - config.eras.begin());
}

void report(const Effects& effects, Hash type, Int first, std::optional<Int> second = {}) {
    if (effects.report) effects.report(type, first, second);
}

} // namespace

// Linux XP2 RVA 0x2d578f0
Int ClampToInt(std::int64_t value) {
    return static_cast<Int>(std::clamp<std::int64_t>(value, -maximum, maximum));
}

// Linux XP2 RVA 0x2d57930
Int ScaleByPercentageClamped(Int value, Int percent) {
    return ClampToInt(static_cast<std::int64_t>(value) * percent / 100);
}

// Linux XP2 RVA 0x2be3980
Int Speed::GameSpeedScalingMultiplier(Int value, Hash type) const {
    for (const auto& row : scaling) {
        if (row.type != type) continue;
        for (const auto& [standard, scaled] : row.durations) {
            if (standard == value) return scaled;
        }
        return ScaleByPercentageClamped(value, row.percent);
    }
    return 0;
}

// Linux XP2 RVA 0x2be3a70
Int Speed::AdjustForGameSpeed(Int value, Hash type) const {
    if (cost_percent) {
        const Int adjusted = GameSpeedScalingMultiplier(value, type);
        if (adjusted != 0) return adjusted;
    }
    return ScaleByPercentageClamped(value, cost_percent.value_or(100));
}

// Linux XP2 RVA 0x29946a0
PlayerThresholds::PlayerThresholds(const Rules& rules) {
    Reset(rules);
}

// Linux XP2 RVA 0x29946e0
void PlayerThresholds::Reset(const Rules& rules) {
    SetBaseline(0, rules);
    shifts.assign(11, 0);
}

// Linux XP2 RVA 0x2994720
void PlayerThresholds::SetBaseline(Int score, const Rules& rules) {
    baseline = score;
    golden = add(score, rules.speed.AdjustForGameSpeed(rules.golden, 0x50b150fa));
    dark = add(score, rules.speed.AdjustForGameSpeed(rules.dark, 0x50b150fa));
}

// Linux XP2 RVA 0x2994830
Int PlayerThresholds::GetBaseline() const {
    return baseline;
}

// Linux XP2 RVA 0x2994790
Int PlayerThresholds::GetGoldenAgeThreshold() const {
    Int result = golden;
    for (Int shift : shifts) result = add(result, shift);
    return std::max(0, result);
}

// Linux XP2 RVA 0x29947e0
Int PlayerThresholds::GetDarkAgeThreshold() const {
    Int result = dark;
    for (Int shift : shifts) result = add(result, shift);
    return std::max(0, result);
}

// Linux XP2 RVA 0x2994540
PlayerChoices::PlayerChoices() {
    Reset();
}

// Linux XP2 RVA 0x299efc0
PlayerChoices::PlayerChoices(const PlayerChoices&) = default;

// Linux XP2 RVA 0x299f390
PlayerChoices::PlayerChoices(PlayerChoices&&) noexcept = default;

// Linux XP2 RVA 0x2994590
void PlayerChoices::Reset() {
    available.clear();
    compliments.clear();
    active.clear();
    remaining = 0;
}

void EraListeners::Clear() {
    for (auto& remove : handles) remove();
    handles.clear();
}

// Linux XP2 RVA 0x29949e0
GameEras GameEras::Construct(initialization::Initializer& parent, great_people::GreatPeople& people,
                             research::GameTechs& techs, civics::GameCulture& culture, score::Eras& scores) {
    people.current_era = techs.current_era = culture.current_era = -1;
    scores.current.clear();
    scores.previous.clear();
    scores.extra_per_pride_moment.clear();
    scores.minimum_for_extra.clear();
    return {parent, people, techs, culture, scores};
}

// Linux XP2 RVA 0x29948b0
const GameEras* GameEras::Get(const components::Game& registry) {
    const auto* slot = dynamic_cast<const components::ErasComponent*>(registry.GetComponentByIndex(registry.eras_index));
    return slot ? &slot->manager : nullptr;
}

// Linux XP2 RVA 0x299aa40
initialization::Initializer* GameEras::EditParent() { return &game; }

// Linux XP2 RVA 0x2996600
const initialization::Initializer* GameEras::GetParent() const { return &game; }

// Linux XP2 RVA 0x2995540
void GameEras::Initialize(EraSignals& signals) {
    Reset();
    SubscribeToSignals(signals);
    if (configuration_present) SetCurrentEra(starting_era(game.config), game.processor.turn);
}

void GameEras::Award(Int player, Int amount, Int type) {
    if (amount) scores.ChangeEraScore(player, amount, type);
}

// Linux XP2 RVA 0x29962e0
void GameEras::UnsubscribeFromSignals() {
    if (GetParent()->game_attached) listeners.Clear();
}

// Linux XP2 RVA 0x2995590
void GameEras::SubscribeToSignals(EraSignals& signals) {
    listeners.Clear();
    if (!game.game_attached) return;
    auto& handles = listeners.handles;
    handles.push_back(signals.tech_boost.Subscribe(
        // Linux XP2 RVA 0x299b970
        [this](Int id) { Award(id, GetPlayerEraScorePerTechBoost(id), 1); }));
    handles.push_back(signals.civic_boost.Subscribe(
        // Linux XP2 RVA 0x299bad0
        [this](Int id) { Award(id, GetPlayerEraScorePerCivicBoost(id), 2); }));
    handles.push_back(signals.technology.Subscribe(
        // Linux XP2 RVA 0x299bc30
        [this](Int id) { Award(id, GetPlayerEraScorePerCurrentTech(id), 18); }));
    handles.push_back(signals.civic.Subscribe(
        // Linux XP2 RVA 0x299bd90
        [this](Int id) { Award(id, GetPlayerEraScorePerCurrentCivic(id), 19); }));
    handles.push_back(signals.religion_changed.Subscribe(
        // Linux XP2 RVA 0x299bef0
        [this](const religion::GameReligion& faith, const religion::CityReligion& city, Int type) {
            const auto* row = faith.GetReligion(type);
            if (!row || city.HasBeenInitiated(type)) return;
            Award(row->founder, GetPlayerEraScorePerCityReligionConversion(row->founder), 3);
        }));
    handles.push_back(signals.district.Subscribe(
        // Linux XP2 RVA 0x299c050
        [this](const ScoreDistrict* d, bool built) {
            if (!d || !built || d->pillaged || d->center || d->internal || !d->specialty) return;
            Award(d->owner, GetPlayerEraScorePerDistrictConstructed(d->owner), 4);
        }));
    handles.push_back(signals.combat.Subscribe([this](const ScoreCombat& c) { OnCombatOccurred(c); }));
    handles.push_back(signals.trade_ended.Subscribe(
        // Linux XP2 RVA 0x299c670
        [this](Int id, bool completed) {
            if (completed) Award(id, GetPlayerEraScorePerTradeRouteCompleted(id), 8);
        }));
    handles.push_back(signals.continent.Subscribe(
        // Linux XP2 RVA 0x299c7a0
        [this](Int id) { Award(id, GetPlayerEraScorePerContinentDiscovered(id), 9); }));
    handles.push_back(signals.wonder.Subscribe(
        // Linux XP2 RVA 0x299c8e0
        [this](Int id) { Award(id, GetPlayerEraScorePerNaturalWonderDiscovered(id), 9); }));
    // XP2 also hooks OnMomentRecorded to a logging-only subscriber here.
    handles.push_back(signals.building.Subscribe(
        [this](Int id, const ScoreBuilding& b) { OnBuildingConstructed(id, b); }));
    for (auto& mission : signals.spy) {
        handles.push_back(mission.Subscribe(
            [this](Int id, const City* city, bool detected) { OnSpySuccessfulMission(id, city, detected); }));
    }
    handles.push_back(signals.artifact.Subscribe(
        // Linux XP2 RVA 0x299ce60
        [this](Int owner) { Award(owner, GetPlayerEraScorePerArtifactExtracted(owner), 16); }));
    // Linux XP2 RVA 0x299cf90
    const auto person_score = [this](Int owner) { Award(owner, GetPlayerEraScorePerGreatPersonEarned(owner), 17); };
    handles.push_back(signals.great_person.Subscribe(person_score));
    handles.push_back(game.GetSignals().great_person_created.Subscribe(
        [person_score](const initialization::StartingUnit* unit, Int, Int, Int) {
            if (unit) person_score(unit->GetOwner());
        }));
    handles.push_back(game.GetSignals().team_victorious.Subscribe(
        [this](Int, Int) { OnTeamVictorious(); }));
    handles.push_back(signals.promotion.Subscribe(
        // Linux XP2 RVA 0x299d270
        [this](Int owner, Int level, bool combat) {
            if (level >= 3 && combat) Award(owner, GetPlayerEraScorePerUnitPromotionEarned(owner), 21);
        }));
}

// Linux XP2 RVA 0x299c1d0
void GameEras::OnCombatOccurred(const ScoreCombat& result) {
    const auto credit = [&](const ScoreCombatant* victim, const ScoreCombatant* other, Int district) {
        if (!victim || !victim->dead || victim->barbarian) return;
        const auto player = other ? other->owner : district;
        if (!valid(scores.current, player)) return;
        if (victim->formation == 1) Award(player, GetPlayerEraScorePerCorpsKilled(player), 5);
        if (victim->formation == 2) Award(player, GetPlayerEraScorePerArmyKilled(player), 6);
        if (victim->domain == 0) Award(player, GetPlayerEraScorePerNonBarbarianUnitSeaKilled(player), 10);
        // Both XP2 branches test the attacker's type, including when the attacker dies.
        if (result.attacker && result.attacker->giant_death_robot)
            Award(player, GetPlayerEraScorePerNonBarbarianUnitKilledByGDR(player), 20);
    };
    credit(result.attacker, result.defender, result.defending_district_owner);
    credit(result.defender, result.attacker, result.attacking_district_owner);
}

// Linux XP2 RVA 0x299ca00
void GameEras::OnBuildingConstructed(Int player, const ScoreBuilding& building) {
    if (!valid(scores.current, player) || building.wonder) return;
    // The listener uses the writer offsets. The named getters read the opposite slots.
    for (const auto& yield : building.yield_changes) {
        if (yield && *yield == building.science) Award(player, Modifier(player, 13), 11);
    }
    if (building.work_collections) Award(player, Modifier(player, 14), 12);
    if (building.district_domain == 1) Award(player, GetPlayerEraScorePerAerodromeBuildingConstructed(player), 13);
    if (std::max(building.civic_chronology, building.tech_chronology) >= 5)
        Award(player, GetPlayerEraScorePerIndustrialBuildingConstructed(player), 14);
}

// Linux XP2 RVA 0x299d0c0
void GameEras::OnTeamVictorious() {
    if (GetCurrentEra() != people.GetLastEra()) return;
    for (auto id : game.GetAliveMajorIDs()) {
        if (!valid(choices, id)) continue;
        UncommemorateAll(id);
        SetGoldenAge(id, false);
        SetDarkAge(id, false);
        report(effects, age_report, id);
    }
}

// Linux XP2 RVA 0x2999ec0
void GameEras::Reset() {
    people.current_era = technologies.current_era = civics.current_era = -1;
    start_turn = countdown = -1;
    player_eras_changed = thresholds_calculated = false;
    golden.assign(64, false);
    dark.assign(64, false);
    credits.assign(64, 0);
    always_allowed.assign(64, 0);
    scores.extra_per_pride_moment.assign(64, 0);
    scores.minimum_for_extra.assign(64, 1);
    scores.current.assign(64, score::PlayerScores{});
    scores.previous.assign(64, score::PlayerScores{});
    older_scores.assign(64, score::PlayerScores{});
    choices.assign(64, PlayerChoices{});
    thresholds.assign(64, PlayerThresholds{rules});
    previous_thresholds.assign(64, PlayerThresholds{rules});
}

// Linux XP2 RVA 0x26adc20
Int GameEras::GetFirstEra() const {
    Int first = -1, lowest = maximum;
    for (Int era = 0; valid(people.eras, era); ++era) {
        if (people.eras[era].chronology < lowest) {
            lowest = people.eras[era].chronology;
            first = era;
        }
    }
    return first;
}

// Linux XP2 RVA 0x20de3f0
Int GameEras::GetCurrentEra() const {
    return people.current_era;
}

// Linux XP2 RVA 0x29961d0
void GameEras::SetCurrentEra(Int era, Int turn) {
    const Int previous = GetCurrentEra();
    if (era == previous) return;
    people.current_era = technologies.current_era = civics.current_era = era;
    if (!game.game_attached || !configuration_present) return;
    start_turn = era == starting_era(game.config) ? game.config.GetStartTurn() : turn;
    game.GetSignals().game_era_changed.Emit(previous, era);
    if (effects.era_changed) effects.era_changed(previous, era);
    report(effects, 0xf50673b7, previous, era);
}

// Linux XP2 RVA 0x274c3c0
Int GameEras::GetCurrentEraStartTurn() const {
    return start_turn;
}

// Linux XP2 RVA 0x2996430
Int GameEras::GetCurrentEraMinimumEndTurn() const {
    const auto era = GetCurrentEra();
    if (GetCurrentEraStartTurn() < 0 || !valid(people.eras, era) || !valid(durations, era)
        || !durations[era].minimum) return 0;
    return add(start_turn, people.AdjustForGameSpeed(*durations[era].minimum));
}

// Linux XP2 RVA 0x29964f0
Int GameEras::GetCurrentEraMaximumEndTurn() const {
    if (!game.game_attached) return maximum;
    const auto era = GetCurrentEra();
    if (GetCurrentEraStartTurn() < 0 || !valid(people.eras, era) || !valid(durations, era)
        || !durations[era].maximum) return game.GetGameEndTurn();
    return add(start_turn, people.AdjustForGameSpeed(*durations[era].maximum));
}

// Linux XP2 RVA 0x2996610
Int GameEras::GetCurrentEraNumPlayersMoreAdvanced() const {
    const auto era = GetCurrentEra();
    if (era == -1) return 0;
    Int count = 0;
    for (Int id : game.lists.majors) {
        if (!valid(game.players, id)) continue;
        const auto other = game.players[id].era;
        if (era != other && great_people::GetMaxEra(people.eras, era, other) == other) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x29966c0
Int GameEras::GetCurrentEraNumPlayersAsOrLessAdvanced() const {
    return static_cast<Int>(game.lists.majors.size()) - GetCurrentEraNumPlayersMoreAdvanced();
}

// Linux XP2 RVA 0x2997890
bool GameEras::IsReadyForTransition(Int turn) const {
    if (!game.game_attached || turn < subtract(GetCurrentEraMinimumEndTurn(), rules.countdown))
        return false;
    if (turn >= subtract(GetCurrentEraMaximumEndTurn(), rules.countdown)) return true;
    return GetCurrentEraNumPlayersMoreAdvanced() >= GetCurrentEraNumPlayersAsOrLessAdvanced();
}

// Linux XP2 RVA 0x29966f0
bool GameEras::HasGoldenAge(Int player) const {
    return valid(golden, player) && golden[player];
}

// Linux XP2 RVA 0x29967a0
bool GameEras::HasDarkAge(Int player) const {
    return valid(dark, player) && dark[player];
}

// Linux XP2 RVA 0x2996730
bool GameEras::HasHeroicGoldenAge(Int player) const {
    if (!valid(choices, player) || !HasGoldenAge(player)) return false;
    const auto& row = choices[player];
    return add(static_cast<Int>(row.active.size()), row.remaining) > 1;
}

// Linux XP2 RVA 0x299a2a0
void GameEras::SetGoldenAge(Int player, bool value) {
    if (!valid(golden, player) || HasGoldenAge(player) == value) return;
    golden[player] = value;
    if (game.game_attached && effects.golden_changed) effects.golden_changed(player, value);
}

// Linux XP2 RVA 0x299a320
void GameEras::SetDarkAge(Int player, bool value) {
    if (!valid(golden, player) || HasDarkAge(player) == value) return;
    dark.at(player) = value;
    if (game.game_attached && effects.dark_changed) effects.dark_changed(player, value);
}

// Linux XP2 RVA 0x2996a30
Int GameEras::GetPlayerGoldenAgeThreshold(Int player) const {
    return valid(thresholds, player) ? thresholds[player].GetGoldenAgeThreshold() : rules.golden;
}

// Linux XP2 RVA 0x2996a80
Int GameEras::GetPlayerDarkAgeThreshold(Int player) const {
    return valid(thresholds, player) ? thresholds[player].GetDarkAgeThreshold() : rules.dark;
}

// Linux XP2 RVA 0x2996ad0
Int GameEras::GetPlayerPreviousGoldenAgeThreshold(Int player) const {
    return valid(previous_thresholds, player)
        ? previous_thresholds[player].GetGoldenAgeThreshold() : rules.golden;
}

// Linux XP2 RVA 0x2996b20
Int GameEras::GetPlayerPreviousDarkAgeThreshold(Int player) const {
    return valid(previous_thresholds, player)
        ? previous_thresholds[player].GetDarkAgeThreshold() : rules.dark;
}

// Linux XP2 RVA 0x21d5c00
Int GameEras::GetThresholdShiftFromGovernment(Int) {
    return 0;
}

// Linux XP2 RVA 0x29972b0
void GameEras::RecalculateThresholdShifts(Int player, Int era) {
    if (!valid(thresholds, player) || thresholds[player].shifts.size() != 11) return;
    auto& shifts = thresholds[player].shifts;
    const auto& p = players.at(player);
    const auto& order = game.players[player].city_order;
    shifts[0] = multiply(std::max(0, static_cast<Int>(order.size()) - 1), rules.per_city);
    shifts[1] = 0;
    for (Int city : order) {
        const auto& view = p.cities.at(city);
        const auto amenities = CityGrowth::GetAmenities(view.growth, people.economic);
        const auto needed = people.economic.GetAmenitiesNeeded(view.identity.city.GetPopulation());
        const auto surplus = subtract(amenities, needed);
        if (surplus < 0) shifts[1] = subtract(shifts[1], multiply(rules.per_missing_amenity, surplus));
    }
    shifts[2] = GetThresholdShiftFromGovernment(p.government);
    shifts[3] = shifts[5] = 0;
    for (Int i = 0; valid(technologies.definitions, i); ++i) {
        const auto ref = technologies.definitions[i].era;
        if (!valid(people.eras, ref) || (p.techs && p.techs->HasTech(technologies, i))) continue;
        if (ref == era) shifts[3] = add(shifts[3], rules.era_tech);
        else if (great_people::GetMaxEra(people.eras, era, ref) == era)
            shifts[5] = add(shifts[5], rules.old_tech);
    }
    shifts[4] = shifts[6] = 0;
    for (Int i = 0; valid(civics.definitions, i); ++i) {
        const auto ref = civics.definitions[i].era;
        if (!valid(people.eras, ref) || (p.culture && p.culture->HasCivic(civics, i))) continue;
        if (ref == era) shifts[4] = add(shifts[4], rules.era_civic);
        else if (great_people::GetMaxEra(people.eras, era, ref) == era)
            shifts[6] = add(shifts[6], rules.old_civic);
    }
    shifts[10] = valid(people.eras, era) && valid(durations, era) ? durations[era].threshold_shift : 0;
    report(effects, 0x788b7534, player);
}

// Linux XP2 RVA 0x29967e0
void GameEras::GetPlayerCommemorateChoices(Int player, std::vector<Int>& result) const {
    result.clear();
    if (valid(choices, player)) result = choices[player].available;
}

// Linux XP2 RVA 0x2996830
void GameEras::GetPlayerComplimentChoices(Int player, std::vector<Int>& result) const {
    result.clear();
    if (valid(choices, player)) result = choices[player].compliments;
}

// Linux XP2 RVA 0x29969a0
void GameEras::GetPlayerActiveCommemorations(Int player, std::vector<Int>& result) const {
    result.clear();
    if (valid(choices, player)) result = choices[player].active;
}

// Linux XP2 RVA 0x29969f0
Int GameEras::GetPlayerNumAllowedCommemorations(Int player) const {
    return valid(choices, player) ? choices[player].remaining : 0;
}

// Linux XP2 RVA 0x2996920
bool GameEras::HasActiveCommemoration(Int player, Int choice) const {
    if (choice == -1 || !valid(choices, player)) return false;
    const auto& active = choices[player].active;
    return std::ranges::find(active, choice) != active.end();
}

// Linux XP2 RVA 0x2996b70
bool GameEras::IsPlayerAlwaysAllowedCommemorationQuest(Int player) const {
    return valid(always_allowed, player) && always_allowed[player] > 0;
}

// Linux XP2 RVA 0x2999e70
void GameEras::ChangePlayerAlwaysAllowedCommemorationQuestCount(Int player, Int delta) {
    if (valid(always_allowed, player)) always_allowed[player] = add(always_allowed[player], delta);
}

void GameEras::ChangeModifier(Int player, std::size_t slot, Int delta) {
    if (!valid(scores.current, player)) return;
    auto& value = scores.current[player].modifiers.at(slot);
    value = add(value, delta);
    if (scores.report) scores.report(player, delta);
}

Int GameEras::Modifier(Int player, std::size_t slot) const {
    return valid(scores.current, player) ? scores.current[player].modifiers.at(slot) : 0;
}

// Linux XP2 RVA 0x2998cd0
void GameEras::ChangePlayerEraScorePerTechBoost(Int player, Int delta) {
    ChangeModifier(player, 0, delta);
}

// Linux XP2 RVA 0x2999600
Int GameEras::GetPlayerEraScorePerTechBoost(Int player) const {
    return Modifier(player, 0);
}

// Linux XP2 RVA 0x23a7270
bool AdjustPlayerEraScorePerTechBoost::Initialize(Int amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a72f0
bool AdjustPlayerEraScorePerTechBoost::Apply(GameEras& world, Int player) const {
    if (!world.game.game_attached) return false;
    world.ChangePlayerEraScorePerTechBoost(player, amount);
    return true;
}

// Linux XP2 RVA 0x23a7330
bool AdjustPlayerEraScorePerTechBoost::Remove(GameEras& world, Int player) const {
    if (!world.game.game_attached) return false;
    world.ChangePlayerEraScorePerTechBoost(player, subtract(0, amount));
    return true;
}

// Linux XP2 RVA 0x2998d40
void GameEras::ChangePlayerEraScorePerCivicBoost(Int player, Int delta) {
    ChangeModifier(player, 1, delta);
}

// Linux XP2 RVA 0x2999640
Int GameEras::GetPlayerEraScorePerCivicBoost(Int player) const {
    return Modifier(player, 1);
}

// Linux XP2 RVA 0x23a6300
bool AdjustPlayerEraScorePerCivicBoost::Initialize(Int amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a6380
bool AdjustPlayerEraScorePerCivicBoost::Apply(GameEras& world, Int player) const {
    if (!world.game.game_attached) return false;
    world.ChangePlayerEraScorePerCivicBoost(player, amount);
    return true;
}

// Linux XP2 RVA 0x23a63c0
bool AdjustPlayerEraScorePerCivicBoost::Remove(GameEras& world, Int player) const {
    if (!world.game.game_attached) return false;
    world.ChangePlayerEraScorePerCivicBoost(player, subtract(0, amount));
    return true;
}

// Linux XP2 RVA 0x2998db0
void GameEras::ChangePlayerEraScorePerCurrentTech(Int player, Int delta) {
    ChangeModifier(player, 2, delta);
}

// Linux XP2 RVA 0x2999680
Int GameEras::GetPlayerEraScorePerCurrentTech(Int player) const {
    return Modifier(player, 2);
}

// Linux XP2 RVA 0x23a68f0
bool AdjustPlayerEraScorePerCurrentTech::Initialize(Int amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a6970
bool AdjustPlayerEraScorePerCurrentTech::Apply(GameEras& world, Int player) const {
    if (!world.game.game_attached) return false;
    world.ChangePlayerEraScorePerCurrentTech(player, amount);
    return true;
}

// Linux XP2 RVA 0x23a69b0
bool AdjustPlayerEraScorePerCurrentTech::Remove(GameEras& world, Int player) const {
    if (!world.game.game_attached) return false;
    world.ChangePlayerEraScorePerCurrentTech(player, subtract(0, amount));
    return true;
}

// Linux XP2 RVA 0x2998e20
void GameEras::ChangePlayerEraScorePerCurrentCivic(Int player, Int delta) {
    ChangeModifier(player, 3, delta);
}

// Linux XP2 RVA 0x29996c0
Int GameEras::GetPlayerEraScorePerCurrentCivic(Int player) const {
    return Modifier(player, 3);
}

// Linux XP2 RVA 0x23a67c0
bool AdjustPlayerEraScorePerCurrentCivic::Initialize(Int amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a6840
bool AdjustPlayerEraScorePerCurrentCivic::Apply(GameEras& world, Int player) const {
    if (!world.game.game_attached) return false;
    world.ChangePlayerEraScorePerCurrentCivic(player, amount);
    return true;
}

// Linux XP2 RVA 0x23a6880
bool AdjustPlayerEraScorePerCurrentCivic::Remove(GameEras& world, Int player) const {
    if (!world.game.game_attached) return false;
    world.ChangePlayerEraScorePerCurrentCivic(player, subtract(0, amount));
    return true;
}

// Linux XP2 RVA 0x2998e90
void GameEras::ChangePlayerEraScorePerCityReligionConversion(Int player, Int delta) {
    ChangeModifier(player, 4, delta);
}

// Linux XP2 RVA 0x2999700
Int GameEras::GetPlayerEraScorePerCityReligionConversion(Int player) const {
    return Modifier(player, 4);
}

// Linux XP2 RVA 0x23a61d0
bool AdjustPlayerEraScorePerCityReligionConversion::Initialize(Int amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a6250
bool AdjustPlayerEraScorePerCityReligionConversion::Apply(GameEras& world, Int player) const {
    if (!world.game.game_attached) return false;
    world.ChangePlayerEraScorePerCityReligionConversion(player, amount);
    return true;
}

// Linux XP2 RVA 0x23a6290
bool AdjustPlayerEraScorePerCityReligionConversion::Remove(GameEras& world, Int player) const {
    if (!world.game.game_attached) return false;
    world.ChangePlayerEraScorePerCityReligionConversion(player, subtract(0, amount));
    return true;
}

// Linux XP2 RVA 0x2998f00
void GameEras::ChangePlayerEraScorePerDistrictConstructed(Int player, Int delta) {
    ChangeModifier(player, 5, delta);
}

// Linux XP2 RVA 0x2999740
Int GameEras::GetPlayerEraScorePerDistrictConstructed(Int player) const {
    return Modifier(player, 5);
}

// Linux XP2 RVA 0x23a6a20
bool AdjustPlayerEraScorePerDistrictConstructed::Initialize(Int amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a6aa0
bool AdjustPlayerEraScorePerDistrictConstructed::Apply(GameEras& world, Int player) const {
    if (!world.game.game_attached) return false;
    world.ChangePlayerEraScorePerDistrictConstructed(player, amount);
    return true;
}

// Linux XP2 RVA 0x23a6ae0
bool AdjustPlayerEraScorePerDistrictConstructed::Remove(GameEras& world, Int player) const {
    if (!world.game.game_attached) return false;
    world.ChangePlayerEraScorePerDistrictConstructed(player, subtract(0, amount));
    return true;
}

// Linux XP2 RVA 0x2998f70
void GameEras::ChangePlayerEraScorePerCorpsKilled(Int player, Int delta) {
    ChangeModifier(player, 7, delta);
}

// Linux XP2 RVA 0x2999780
Int GameEras::GetPlayerEraScorePerCorpsKilled(Int player) const {
    return Modifier(player, 7);
}

// Linux XP2 RVA 0x23a6560
bool AdjustPlayerEraScorePerCorpsKilled::Initialize(Int amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a65e0
bool AdjustPlayerEraScorePerCorpsKilled::Apply(GameEras& world, Int player) const {
    if (!world.game.game_attached) return false;
    world.ChangePlayerEraScorePerCorpsKilled(player, amount);
    return true;
}

// Linux XP2 RVA 0x23a6620
bool AdjustPlayerEraScorePerCorpsKilled::Remove(GameEras& world, Int player) const {
    if (!world.game.game_attached) return false;
    world.ChangePlayerEraScorePerCorpsKilled(player, subtract(0, amount));
    return true;
}

// Linux XP2 RVA 0x2998fe0
void GameEras::ChangePlayerEraScorePerArmyKilled(Int player, Int delta) {
    ChangeModifier(player, 8, delta);
}

// Linux XP2 RVA 0x29997c0
Int GameEras::GetPlayerEraScorePerArmyKilled(Int player) const {
    return Modifier(player, 8);
}

// Linux XP2 RVA 0x23a5f70
bool AdjustPlayerEraScorePerArmyKilled::Initialize(Int amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a5ff0
bool AdjustPlayerEraScorePerArmyKilled::Apply(GameEras& world, Int player) const {
    if (!world.game.game_attached) return false;
    world.ChangePlayerEraScorePerArmyKilled(player, amount);
    return true;
}

// Linux XP2 RVA 0x23a6030
bool AdjustPlayerEraScorePerArmyKilled::Remove(GameEras& world, Int player) const {
    if (!world.game.game_attached) return false;
    world.ChangePlayerEraScorePerArmyKilled(player, subtract(0, amount));
    return true;
}

// Linux XP2 RVA 0x29990c0
void GameEras::ChangePlayerEraScorePerTradeRouteCompleted(Int player, Int delta) {
    ChangeModifier(player, 9, delta);
}

// Linux XP2 RVA 0x2999840
Int GameEras::GetPlayerEraScorePerTradeRouteCompleted(Int player) const {
    return Modifier(player, 9);
}

// Linux XP2 RVA 0x23a73a0
bool AdjustPlayerEraScorePerTradeRouteCompleted::Initialize(Int amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a7420
bool AdjustPlayerEraScorePerTradeRouteCompleted::Apply(GameEras& world, Int player) const {
    if (!world.game.game_attached) return false;
    world.ChangePlayerEraScorePerTradeRouteCompleted(player, amount);
    return true;
}

// Linux XP2 RVA 0x23a7460
bool AdjustPlayerEraScorePerTradeRouteCompleted::Remove(GameEras& world, Int player) const {
    if (!world.game.game_attached) return false;
    world.ChangePlayerEraScorePerTradeRouteCompleted(player, subtract(0, amount));
    return true;
}

// Linux XP2 RVA 0x2999130
void GameEras::ChangePlayerEraScorePerContinentDiscovered(Int player, Int delta) {
    ChangeModifier(player, 10, delta);
}

// Linux XP2 RVA 0x2999880
Int GameEras::GetPlayerEraScorePerContinentDiscovered(Int player) const {
    return Modifier(player, 10);
}

// Linux XP2 RVA 0x23a6430
bool AdjustPlayerEraScorePerContinentDiscovered::Initialize(Int amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a64b0
bool AdjustPlayerEraScorePerContinentDiscovered::Apply(GameEras& world, Int player) const {
    if (!world.game.game_attached) return false;
    world.ChangePlayerEraScorePerContinentDiscovered(player, amount);
    return true;
}

// Linux XP2 RVA 0x23a64f0
bool AdjustPlayerEraScorePerContinentDiscovered::Remove(GameEras& world, Int player) const {
    if (!world.game.game_attached) return false;
    world.ChangePlayerEraScorePerContinentDiscovered(player, subtract(0, amount));
    return true;
}

// Linux XP2 RVA 0x29991a0
void GameEras::ChangePlayerEraScorePerNaturalWonderDiscovered(Int player, Int delta) {
    ChangeModifier(player, 11, delta);
}

// Linux XP2 RVA 0x29998c0
Int GameEras::GetPlayerEraScorePerNaturalWonderDiscovered(Int player) const {
    return Modifier(player, 11);
}

// Linux XP2 RVA 0x23a6db0
bool AdjustPlayerEraScorePerNaturalWonderDiscovered::Initialize(Int amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a6e30
bool AdjustPlayerEraScorePerNaturalWonderDiscovered::Apply(GameEras& world, Int player) const {
    if (!world.game.game_attached) return false;
    world.ChangePlayerEraScorePerNaturalWonderDiscovered(player, amount);
    return true;
}

// Linux XP2 RVA 0x23a6e70
bool AdjustPlayerEraScorePerNaturalWonderDiscovered::Remove(GameEras& world, Int player) const {
    if (!world.game.game_attached) return false;
    world.ChangePlayerEraScorePerNaturalWonderDiscovered(player, subtract(0, amount));
    return true;
}

// Linux XP2 RVA 0x2999050
void GameEras::ChangePlayerEraScorePerNonBarbarianUnitSeaKilled(Int player, Int delta) {
    ChangeModifier(player, 12, delta);
}

// Linux XP2 RVA 0x2999800
Int GameEras::GetPlayerEraScorePerNonBarbarianUnitSeaKilled(Int player) const {
    return Modifier(player, 12);
}

// Linux XP2 RVA 0x23a6ee0
bool AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled::Initialize(Int amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a6f60
bool AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled::Apply(GameEras& world, Int player) const {
    if (!world.game.game_attached) return false;
    world.ChangePlayerEraScorePerNonBarbarianUnitSeaKilled(player, amount);
    return true;
}

// Linux XP2 RVA 0x23a6fa0
bool AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled::Remove(GameEras& world, Int player) const {
    if (!world.game.game_attached) return false;
    world.ChangePlayerEraScorePerNonBarbarianUnitSeaKilled(player, subtract(0, amount));
    return true;
}

// Linux XP2 RVA 0x2999210
void GameEras::ChangePlayerEraScorePerScienceBuildingConstructed(Int player, Int delta) {
    ChangeModifier(player, 13, delta);
}

// Linux XP2 RVA 0x2999900
Int GameEras::GetPlayerEraScorePerScienceBuildingConstructed(Int player) const {
    return Modifier(player, 14);
}

// Linux XP2 RVA 0x23a7010
bool AdjustPlayerEraScorePerScienceBuildingConstructed::Initialize(Int amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a7090
bool AdjustPlayerEraScorePerScienceBuildingConstructed::Apply(GameEras& world, Int player) const {
    if (!world.game.game_attached) return false;
    world.ChangePlayerEraScorePerScienceBuildingConstructed(player, amount);
    return true;
}

// Linux XP2 RVA 0x23a70d0
bool AdjustPlayerEraScorePerScienceBuildingConstructed::Remove(GameEras& world, Int player) const {
    if (!world.game.game_attached) return false;
    world.ChangePlayerEraScorePerScienceBuildingConstructed(player, subtract(0, amount));
    return true;
}

// Linux XP2 RVA 0x2999280
void GameEras::ChangePlayerEraScorePerCultureBuildingConstructed(Int player, Int delta) {
    ChangeModifier(player, 14, delta);
}

// Linux XP2 RVA 0x2999940
Int GameEras::GetPlayerEraScorePerCultureBuildingConstructed(Int player) const {
    return Modifier(player, 13);
}

// Linux XP2 RVA 0x23a6690
bool AdjustPlayerEraScorePerCultureBuildingConstructed::Initialize(Int amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a6710
bool AdjustPlayerEraScorePerCultureBuildingConstructed::Apply(GameEras& world, Int player) const {
    if (!world.game.game_attached) return false;
    world.ChangePlayerEraScorePerCultureBuildingConstructed(player, amount);
    return true;
}

// Linux XP2 RVA 0x23a6750
bool AdjustPlayerEraScorePerCultureBuildingConstructed::Remove(GameEras& world, Int player) const {
    if (!world.game.game_attached) return false;
    world.ChangePlayerEraScorePerCultureBuildingConstructed(player, subtract(0, amount));
    return true;
}

// Linux XP2 RVA 0x29992f0
void GameEras::ChangePlayerEraScorePerAerodromeBuildingConstructed(Int player, Int delta) {
    ChangeModifier(player, 15, delta);
}

// Linux XP2 RVA 0x2999980
Int GameEras::GetPlayerEraScorePerAerodromeBuildingConstructed(Int player) const {
    return Modifier(player, 15);
}

// Linux XP2 RVA 0x23a5e40
bool AdjustPlayerEraScorePerAerodromeBuildingConstructed::Initialize(Int amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a5ec0
bool AdjustPlayerEraScorePerAerodromeBuildingConstructed::Apply(GameEras& world, Int player) const {
    if (!world.game.game_attached) return false;
    world.ChangePlayerEraScorePerAerodromeBuildingConstructed(player, amount);
    return true;
}

// Linux XP2 RVA 0x23a5f00
bool AdjustPlayerEraScorePerAerodromeBuildingConstructed::Remove(GameEras& world, Int player) const {
    if (!world.game.game_attached) return false;
    world.ChangePlayerEraScorePerAerodromeBuildingConstructed(player, subtract(0, amount));
    return true;
}

// Linux XP2 RVA 0x2999360
void GameEras::ChangePlayerEraScorePerIndustrialBuildingConstructed(Int player, Int delta) {
    ChangeModifier(player, 16, delta);
}

// Linux XP2 RVA 0x29999c0
Int GameEras::GetPlayerEraScorePerIndustrialBuildingConstructed(Int player) const {
    return Modifier(player, 16);
}

// Linux XP2 RVA 0x23a6c80
bool AdjustPlayerEraScorePerIndustrialBuildingConstructed::Initialize(Int amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a6d00
bool AdjustPlayerEraScorePerIndustrialBuildingConstructed::Apply(GameEras& world, Int player) const {
    if (!world.game.game_attached) return false;
    world.ChangePlayerEraScorePerIndustrialBuildingConstructed(player, amount);
    return true;
}

// Linux XP2 RVA 0x23a6d40
bool AdjustPlayerEraScorePerIndustrialBuildingConstructed::Remove(GameEras& world, Int player) const {
    if (!world.game.game_attached) return false;
    world.ChangePlayerEraScorePerIndustrialBuildingConstructed(player, subtract(0, amount));
    return true;
}

// Linux XP2 RVA 0x2999440
void GameEras::ChangePlayerEraScorePerArtifactExtracted(Int player, Int delta) {
    ChangeModifier(player, 18, delta);
}

// Linux XP2 RVA 0x2999a40
Int GameEras::GetPlayerEraScorePerArtifactExtracted(Int player) const {
    return Modifier(player, 18);
}

// Linux XP2 RVA 0x23a60a0
bool AdjustPlayerEraScorePerArtifactExtracted::Initialize(Int amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a6120
bool AdjustPlayerEraScorePerArtifactExtracted::Apply(GameEras& world, Int player) const {
    if (!world.game.game_attached) return false;
    world.ChangePlayerEraScorePerArtifactExtracted(player, amount);
    return true;
}

// Linux XP2 RVA 0x23a6160
bool AdjustPlayerEraScorePerArtifactExtracted::Remove(GameEras& world, Int player) const {
    if (!world.game.game_attached) return false;
    world.ChangePlayerEraScorePerArtifactExtracted(player, subtract(0, amount));
    return true;
}

// Linux XP2 RVA 0x29994b0
void GameEras::ChangePlayerEraScorePerGreatPersonEarned(Int player, Int delta) {
    ChangeModifier(player, 19, delta);
}

// Linux XP2 RVA 0x2999a80
Int GameEras::GetPlayerEraScorePerGreatPersonEarned(Int player) const {
    return Modifier(player, 19);
}

// Linux XP2 RVA 0x23a6b50
bool AdjustPlayerEraScorePerGreatPersonEarned::Initialize(Int amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a6bd0
bool AdjustPlayerEraScorePerGreatPersonEarned::Apply(GameEras& world, Int player) const {
    if (!world.game.game_attached) return false;
    world.ChangePlayerEraScorePerGreatPersonEarned(player, amount);
    return true;
}

// Linux XP2 RVA 0x23a6c10
bool AdjustPlayerEraScorePerGreatPersonEarned::Remove(GameEras& world, Int player) const {
    if (!world.game.game_attached) return false;
    world.ChangePlayerEraScorePerGreatPersonEarned(player, subtract(0, amount));
    return true;
}

// Linux XP2 RVA 0x2999520
void GameEras::ChangePlayerEraScorePerNonBarbarianUnitKilledByGDR(Int player, Int delta) {
    ChangeModifier(player, 20, delta);
}

// Linux XP2 RVA 0x2999ac0
Int GameEras::GetPlayerEraScorePerNonBarbarianUnitKilledByGDR(Int player) const {
    return Modifier(player, 20);
}

// Linux XP2 RVA 0x23d3600
bool AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR::Initialize(Int amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d3680
bool AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR::Apply(GameEras& world, Int player) const {
    if (!world.game.game_attached) return false;
    world.ChangePlayerEraScorePerNonBarbarianUnitKilledByGDR(player, amount);
    return true;
}

// Linux XP2 RVA 0x23d36c0
bool AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR::Remove(GameEras& world, Int player) const {
    if (!world.game.game_attached) return false;
    world.ChangePlayerEraScorePerNonBarbarianUnitKilledByGDR(player, subtract(0, amount));
    return true;
}

// Linux XP2 RVA 0x2999590
void GameEras::ChangePlayerEraScorePerUnitPromotionEarned(Int player, Int delta) {
    ChangeModifier(player, 21, delta);
}

// Linux XP2 RVA 0x2999b00
Int GameEras::GetPlayerEraScorePerUnitPromotionEarned(Int player) const {
    return Modifier(player, 21);
}

// Linux XP2 RVA 0x23a74d0
bool AdjustPlayerEraScorePerUnitPromotionEarned::Initialize(Int amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a7550
bool AdjustPlayerEraScorePerUnitPromotionEarned::Apply(GameEras& world, Int player) const {
    if (!world.game.game_attached) return false;
    world.ChangePlayerEraScorePerUnitPromotionEarned(player, amount);
    return true;
}

// Linux XP2 RVA 0x23a7590
bool AdjustPlayerEraScorePerUnitPromotionEarned::Remove(GameEras& world, Int player) const {
    if (!world.game.game_attached) return false;
    world.ChangePlayerEraScorePerUnitPromotionEarned(player, subtract(0, amount));
    return true;
}

// Linux XP2 RVA 0x29993d0
void GameEras::ChangePlayerEraScorePerSpySuccessfulMission(Int player, Int delta) {
    if (!valid(scores.current, player)) return;
    auto& value = scores.current[player].modifiers[spy_modifier];
    value = add(value, delta);
    if (scores.report) scores.report(player, delta);
}

// Linux XP2 RVA 0x2999a00
Int GameEras::GetPlayerEraScorePerSpySuccessfulMission(Int player) const {
    return valid(scores.current, player) ? scores.current[player].modifiers[spy_modifier] : 0;
}

// Linux XP2 RVA 0x23a7140
bool AdjustPlayerEraScorePerSpySuccessfulMission::Initialize(Int amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a71c0
bool AdjustPlayerEraScorePerSpySuccessfulMission::Apply(GameEras& world, Int player) const {
    if (!world.game.game_attached) return false;
    world.ChangePlayerEraScorePerSpySuccessfulMission(player, amount);
    return true;
}

// Linux XP2 RVA 0x23a7200
bool AdjustPlayerEraScorePerSpySuccessfulMission::Remove(GameEras& world, Int player) const {
    if (!world.game.game_attached) return false;
    world.ChangePlayerEraScorePerSpySuccessfulMission(player, subtract(0, amount));
    return true;
}

// Linux XP2 RVA 0x299cd40
void GameEras::OnSpySuccessfulMission(Int player, const City* city, bool /*detected*/) {
    if (!city) return;
    const Int amount = GetPlayerEraScorePerSpySuccessfulMission(player);
    if (amount) scores.ChangeEraScore(player, amount, 15);
}

// Linux XP2 RVA 0x2999b40
void GameEras::Commemorate(Int player, Int choice) {
    if (!valid(choices, player) || !valid(commemorations, choice) || choices[player].remaining <= 0)
        return;
    --choices[player].remaining;
    choices[player].active.push_back(choice);
    if (!game.game_attached) return;
    if (effects.commemorated) effects.commemorated(choice, player);
    report(effects, age_report, player);
}

// Linux XP2 RVA 0x2997ad0
void GameEras::UncommemorateAll(Int player) {
    if (!game.game_attached || !valid(choices, player)) return;
    auto& active = choices[player].active;
    for (std::size_t i = 0; i < active.size(); ++i) {
        if (active[i] == -1) continue;
        const Int choice = std::exchange(active[i], -1);
        if (effects.uncommemorated) effects.uncommemorated(choice, player);
    }
    active.clear();
}

// Linux XP2 RVA 0x2999d50
void GameEras::ComplimentPrideMoment(Int player, Int moment) {
    if (!valid(choices, player)) return;
    auto& offered = choices[player].compliments;
    if (std::ranges::find(offered, moment) == offered.end()) return;
    offered.clear();
    if (!game.game_attached) return;
    if (live_history) {
        const auto* entry = live_history->GetMomentByID(moment);
        if (entry && entry->actor != -1 && effects.complimented)
            effects.complimented(moment, Int(entry->type), player, entry->actor);
        return;
    }
    const auto it = moments.find(moment);
    if (it != moments.end() && it->second.actor != -1 && effects.complimented)
        effects.complimented(moment, it->second.type, player, it->second.actor);
}

// Linux XP2 RVA 0x299b4e0
bool GameEras::LessPressure(Int player, Int first, Int second) const {
    const auto& cities = players.at(player).cities;
    const auto a = cities.find(first), b = cities.find(second);
    if (a == cities.end() || b == cities.end()) return false;
    if (!pressure) throw std::logic_error("dark age city loss requires identity pressure");
    const auto raw = [&](const identity::CulturalIdentity& city) {
        identity::PressureQuery query{*pressure, city.owner, city.location, city.liberator, false};
        return query.GetLoyaltyPerTurnFromIdentityPressureRatio(nullptr, true);
    };
    const Int left = raw(a->second.identity);
    return left < raw(b->second.identity);
}

// Equal-pressure cities can change places during partitioning. Use the same
// cutoff, pivot and right-child heap tie break as the tourism plot sort.
// Linux XP2 RVA 0x299aee0
void GameEras::SortByPressure(Int player, std::span<Int> cities) const {
    if (cities.empty()) return;
    const auto less = [&](Int a, Int b) { return LessPressure(player, a, b); };
    const auto heap_sort = [&](std::span<Int> rows) {
        const auto adjust = [&](std::size_t root, std::size_t n, Int city) {
            auto hole = root;
            while (2 * hole + 1 < n) {
                auto child = 2 * hole + 1;
                if (child + 1 < n && !less(rows[child + 1], rows[child])) ++child;
                rows[hole] = rows[child];
                hole = child;
            }
            while (hole > root && less(rows[(hole - 1) / 2], city)) {
                rows[hole] = rows[(hole - 1) / 2];
                hole = (hole - 1) / 2;
            }
            rows[hole] = city;
        };
        for (auto i = rows.size() / 2; i > 0; --i) adjust(i - 1, rows.size(), rows[i - 1]);
        for (auto n = rows.size(); n > 1; --n) {
            const auto city = std::exchange(rows[n - 1], rows.front());
            adjust(0, n - 1, city);
        }
    };
    const auto partition = [&](auto&& self, std::span<Int> rows, int depth) -> void {
        if (depth == 0) return heap_sort(rows);
        if (rows.size() <= 28) return;
        std::array sample{rows.front(), rows[rows.size() / 2], rows.back()};
        std::ranges::sort(sample, less);
        const auto pivot = sample[1];
        std::size_t i = 0, j = rows.size();
        for (;;) {
            while (less(rows[i], pivot)) ++i;
            do { --j; } while (less(pivot, rows[j]));
            if (i >= j) break;
            std::swap(rows[i++], rows[j]);
        }
        self(self, rows.subspan(i), depth - 1);
        self(self, rows.first(i), depth - 1);
    };
    partition(partition, cities, 2 * (static_cast<int>(std::bit_width(cities.size())) - 1));
    std::stable_sort(cities.begin(), cities.end(), less);
}

// Linux XP2 RVA 0x299a3a0
void GameEras::HandleDarkAgeCityLoss(Int player) {
    if (!valid(players, player)) return;
    const auto& owner = game.processor.players[player];
    if (!owner.alive || !owner.major) return;
    const auto& state = game.players[player];
    if (!valid(difficulties, state.difficulty)) return;
    const auto& difficulty = difficulties[state.difficulty];
    const Int percent = owner.human ? difficulty.human_loss_percent : difficulty.ai_loss_percent;
    if (!percent || game.lists.free.empty() || game.lists.free.front() == -1) return;
    const Int target = game.lists.free.front();
    const auto& p = players[player];
    std::vector<Int> eligible;
    for (Int city : state.city_order) {
        if (!p.cities.at(city).identity.capital) eligible.push_back(city);
    }
    SortByPressure(player, eligible);
    const auto product = static_cast<std::uint32_t>(eligible.size()) * static_cast<Hash>(percent);
    const auto count = std::max(1u, static_cast<unsigned>(std::round(static_cast<float>(product) / 100.f)));
    for (std::size_t i = 0; i < eligible.size() && i < count; ++i) {
        const Int city = eligible[i];
        if (!p.cities.contains(city)) continue;
        if (!game.game_attached) break;
        if (!p.city_transfers && !p.transfers)
            throw std::logic_error("dark age city loss requires a transfer manager");
        if (effects.city_lost) effects.city_lost(player, city);
        if (p.city_transfers) p.city_transfers->TransferCityByCulturalIdentity(city, target);
        else p.transfers->TransferCityByCulturalIdentity(city, target);
    }
}

// Linux XP2 RVA 0x2997bf0
void GameEras::DoGoldenAgesAndDarkAges(Int previous, Int next) {
    if (!valid(people.eras, previous) || !valid(people.eras, next)) return;
    for (Int id : game.lists.majors) {
        const bool was_dark = HasDarkAge(id);
        SetDarkAge(id, false);
        SetGoldenAge(id, false);
        const Int score = scores.GetPlayerCurrentScore(id);
        if (score >= GetPlayerGoldenAgeThreshold(id)) {
            SetGoldenAge(id, true);
            report(effects, age_report, id);
            if (was_dark) {
                if (!valid(choices, id)) continue;
                auto& row = choices[id];
                row.remaining = std::min(static_cast<Int>(row.available.size()), rules.maximum_choices);
            }
            const auto excess = subtract(score, GetPlayerGoldenAgeThreshold(id));
            players.at(id).excess_score = excess;
            if (players[id].loyalty) players[id].loyalty->excess_score = excess;
        } else if (score < GetPlayerDarkAgeThreshold(id)) {
            SetDarkAge(id, true);
            report(effects, 0xa7e78c7a, id);
            report(effects, age_report, id);
            HandleDarkAgeCityLoss(id);
        }
        if (!valid(thresholds, id) || thresholds[id].shifts.size() != 11) continue;
        auto& row = thresholds[id];
        row.shifts[9] = 0;
        row.SetBaseline(score, rules);
        RecalculateThresholdShifts(id, next);
        if (HasGoldenAge(id)) row.shifts[7] = add(row.shifts[7], rules.past_golden);
        else if (HasDarkAge(id)) row.shifts[8] = add(row.shifts[8], rules.past_dark);
        report(effects, age_report, id);
    }
}

// Linux XP2 RVA 0x2996cd0
void GameEras::DoTurn(Int turn) {
    if (!enabled) return;
    if (GetCurrentEra() == -1 || !thresholds_calculated) {
        Int first = GetCurrentEra();
        if (first == -1) first = configuration_present ? starting_era(game.config) : GetFirstEra();
        if (!thresholds_calculated) {
            for (Int id : game.lists.majors) RecalculateThresholdShifts(id, first);
        }
        thresholds_calculated = true;
        if (GetCurrentEra() == -1) SetCurrentEra(first, turn);
    }
    if (GetCurrentEra() == people.GetLastEra()) return;
    if (countdown == -1 && IsReadyForTransition(turn)) {
        countdown = rules.countdown;
        for (Int id : game.lists.majors) {
            if (id != -1) report(effects, 0xa47d34e3, id, countdown);
        }
    }
    if (countdown < 0 || countdown-- > 0) return;
    countdown = -1;
    const Int previous = GetCurrentEra();
    const Int next = people.GetNextEra(previous);
    if (previous == next) return;
    older_scores = scores.previous;
    scores.previous = scores.current;
    previous_thresholds = thresholds;

    // The global top-six moments feed logging only.
    for (Int id : game.lists.majors) {
        if (!valid(choices, id)) continue;
        UncommemorateAll(id);
        PlayerChoices row;
        for (Int i = 0; valid(commemorations, i); ++i) {
            const auto [minimum, maximum] = commemorations[i];
            if (minimum != -1 && minimum != next
                && great_people::GetMaxEra(people.eras, minimum, next) == minimum) continue;
            if (maximum != -1 && maximum != next
                && great_people::GetMaxEra(people.eras, maximum, next) == next) continue;
            row.available.push_back(i);
        }
        row.remaining = std::min(static_cast<Int>(row.available.size()), rules.base_choices);
        choices[id] = std::move(row);
        if (game.processor.players[id].human && effects.notify) {
            effects.notify(id, 0x403ba153);
            effects.notify(id, 0x23ec7eff);
        }
    }
    if (ages_enabled) {
        DoGoldenAgesAndDarkAges(previous, next);
        game.InitializePlayerRandomAgendasForEra(next);
    }
    SetCurrentEra(next, turn);
}

// Linux XP2 RVA 0x2aee4c0
PlayerEras PlayerEras::Construct(GameEras& world, Int player) {
    if (player != -1) {
        auto& game = *world.EditParent();
        auto& owner = player == game.scratch_id ? game.scratch_player : game.players.at(player);
        owner.era = owner.game_era = -1;
    }
    return {world, player};
}

// Linux XP2 RVA 0x2aee6c0
void PlayerEras::Initialize(const initialization::Player& player) {
    id = player.GetID();
    archive_id = player.IsParticipant()
        ? NotificationTarget{static_cast<std::int16_t>(id), 0x14, 0}.GetBits() : UINT32_MAX;
}

// Linux XP2 RVA 0x2aee680
void PlayerEras::Uninitialize() {
    archive_id = UINT32_MAX;
    Reset();
}

// Linux XP2 RVA 0x2aee750
void PlayerEras::Reset() {
    auto& game = world.game;
    (id == game.scratch_id ? game.scratch_player : game.players.at(id)).era = -1;
}

// Linux XP2 RVA 0x24235f0
Int PlayerEras::GetEra() const {
    const auto& game = world.game;
    return (id == game.scratch_id ? game.scratch_player : game.players.at(id)).era;
}

// Linux XP2 RVA 0x2036940
Int PlayerEras::GetGameEra() const {
    const auto& game = world.game;
    return (id == game.scratch_id ? game.scratch_player : game.players.at(id)).game_era;
}

// Linux XP2 RVA 0x2aee980
bool PlayerEras::HasGoldenAge() const {
    return world.game.game_attached && id != -1 && world.HasGoldenAge(id);
}

// Linux XP2 RVA 0x2aeea00
bool PlayerEras::HasDarkAge() const {
    return world.game.game_attached && id != -1 && world.HasDarkAge(id);
}

// Linux XP2 RVA 0x2aeead0
Int PlayerEras::CalculateEra() const {
    Int tech = world.GetFirstEra();
    if (id == -1) return tech;
    const auto& p = world.players.at(id);
    const auto& eras = world.people.eras;
    Int highest = std::numeric_limits<Int>::min();
    for (Int i = 0; valid(world.technologies.definitions, i); ++i) {
        if (!p.techs || !p.techs->HasTech(world.technologies, i)) continue;
        const auto era = world.technologies.definitions[i].era;
        if (!valid(eras, era) || eras[era].chronology <= highest) continue;
        highest = eras[era].chronology;
        tech = era;
    }
    Int civic = world.GetFirstEra();
    highest = std::numeric_limits<Int>::min();
    for (Int i = 0; valid(world.civics.definitions, i); ++i) {
        if (!p.culture || !p.culture->HasCivic(world.civics, i)) continue;
        const auto era = world.civics.definitions[i].era;
        if (!valid(eras, era) || eras[era].chronology <= highest) continue;
        highest = eras[era].chronology;
        civic = era;
    }
    return great_people::GetMaxEra(eras, tech, civic);
}

// Linux XP2 RVA 0x2aeea80
void PlayerEras::DoTurnActivate() {
    world.game.SetEra(id, static_cast<Hash>(CalculateEra()));
    world.game.players.at(id).game_era = world.GetCurrentEra();
}

} // namespace c6::eras

#if 0 // XP2 scaffold
// GameCore::Game::Eras
// XP2 pending 0x299e4d0
c6::eras::GameEras::~GameEras() {
    throw "TODO: reconstruct 0x299e4d0";
}
// XP2 pending 0x299e700
c6::eras::GameEras::~GameEras() {
    throw "TODO: reconstruct 0x299e700";
}
// XP2 pending 0x2994970
GameCore::Game::Eras * c6::eras::GameEras::CreateComponent() {
    throw "TODO: reconstruct 0x2994970";
}
// XP2 pending 0x29962c0
void c6::eras::GameEras::Uninitialize() {
    throw "TODO: reconstruct 0x29962c0";
}
// XP2 pending 0x2996140
void c6::eras::GameEras::InitializeLogging() {
    throw "TODO: reconstruct 0x2996140";
}
// XP2 pending 0x2997910
void c6::eras::GameEras::LogTopGlobalMoments(GameCore::EraTypes eEra, const GameCore::Game::History::MomentList & vMoments) {
    throw "TODO: reconstruct 0x2997910";
}
// XP2 pending 0x299a620
void c6::eras::GameEras::LogGoldenAgesAndDarkAges(GameCore::EraTypes eEra, const eastl::vector<bool, eastl::allocator> & vPreviousGoldenAges, const eastl::vector<bool, eastl::allocator> & vPreviousDarkAges) {
    throw "TODO: reconstruct 0x299a620";
}
// XP2 pending 0x299ab90
void c6::eras::GameEras::LogPrideMoment(int momentId, GameCore::MomentTypes momentType, GameCore::PlayerTypes player) {
    throw "TODO: reconstruct 0x299ab90";
}
// XP2 pending 0x2998b70
void c6::eras::GameEras::SendQuestRecordedNotification(GameCore::PlayerTypes ePlayer, Localization::String szEra, c6::eras::GameEras::EraScoreTypes eScore) {
    throw "TODO: reconstruct 0x2998b70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Eras::PlayerChoices
// XP2 pending 0x299def0
GameCore::Game::Eras::PlayerChoices & c6::eras::PlayerChoices::operator=(const GameCore::Game::Eras::PlayerChoices &) {
    throw "TODO: reconstruct 0x299def0";
}
// XP2 pending 0x299df30
c6::eras::PlayerChoices::~PlayerChoices() {
    throw "TODO: reconstruct 0x299df30";
}
// XP2 pending 0x299f730
GameCore::Game::Eras::PlayerChoices & c6::eras::PlayerChoices::operator=(GameCore::Game::Eras::PlayerChoices &&) {
    throw "TODO: reconstruct 0x299f730";
}
// XP2 pending 0x29945c0
AutoVariableString c6::eras::PlayerChoices::toString() const {
    throw "TODO: reconstruct 0x29945c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Eras::PlayerThresholds
// XP2 pending 0x299e250
c6::eras::PlayerThresholds::~PlayerThresholds() {
    throw "TODO: reconstruct 0x299e250";
}
// XP2 pending 0x29a0430
GameCore::Game::Eras::PlayerThresholds & c6::eras::PlayerThresholds::operator=(const GameCore::Game::Eras::PlayerThresholds &) {
    throw "TODO: reconstruct 0x29a0430";
}
// XP2 pending 0x29a0550
c6::eras::PlayerThresholds::PlayerThresholds(const GameCore::Game::Eras::PlayerThresholds &) {
    throw "TODO: reconstruct 0x29a0550";
}
// XP2 pending 0x29a0850
c6::eras::PlayerThresholds::PlayerThresholds(GameCore::Game::Eras::PlayerThresholds &&) {
    throw "TODO: reconstruct 0x29a0850";
}
// XP2 pending 0x29a09a0
GameCore::Game::Eras::PlayerThresholds & c6::eras::PlayerThresholds::operator=(GameCore::Game::Eras::PlayerThresholds &&) {
    throw "TODO: reconstruct 0x29a09a0";
}
// XP2 pending 0x2994840
AutoVariableString c6::eras::PlayerThresholds::toString() const {
    throw "TODO: reconstruct 0x2994840";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Eras
// XP2 pending 0x2aee600
c6::eras::PlayerEras::~PlayerEras() {
    throw "TODO: reconstruct 0x2aee600";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerAerodromeBuildingConstructed
// XP2 pending 0x2435ff0
c6::eras::AdjustPlayerEraScorePerAerodromeBuildingConstructed::~AdjustPlayerEraScorePerAerodromeBuildingConstructed() {
    throw "TODO: reconstruct 0x2435ff0";
}
// XP2 pending 0x2587030
c6::eras::AdjustPlayerEraScorePerAerodromeBuildingConstructed::AdjustPlayerEraScorePerAerodromeBuildingConstructed() {
    throw "TODO: reconstruct 0x2587030";
}
// XP2 pending 0x23a5e20
const char * c6::eras::AdjustPlayerEraScorePerAerodromeBuildingConstructed::GetTypeName() {
    throw "TODO: reconstruct 0x23a5e20";
}
// XP2 pending 0x23a5e30
void c6::eras::AdjustPlayerEraScorePerAerodromeBuildingConstructed::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a5e30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerArmyKilled
// XP2 pending 0x2436010
c6::eras::AdjustPlayerEraScorePerArmyKilled::~AdjustPlayerEraScorePerArmyKilled() {
    throw "TODO: reconstruct 0x2436010";
}
// XP2 pending 0x2587590
c6::eras::AdjustPlayerEraScorePerArmyKilled::AdjustPlayerEraScorePerArmyKilled() {
    throw "TODO: reconstruct 0x2587590";
}
// XP2 pending 0x23a5f50
const char * c6::eras::AdjustPlayerEraScorePerArmyKilled::GetTypeName() {
    throw "TODO: reconstruct 0x23a5f50";
}
// XP2 pending 0x23a5f60
void c6::eras::AdjustPlayerEraScorePerArmyKilled::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a5f60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerArtifactExtracted
// XP2 pending 0x2436030
c6::eras::AdjustPlayerEraScorePerArtifactExtracted::~AdjustPlayerEraScorePerArtifactExtracted() {
    throw "TODO: reconstruct 0x2436030";
}
// XP2 pending 0x2587af0
c6::eras::AdjustPlayerEraScorePerArtifactExtracted::AdjustPlayerEraScorePerArtifactExtracted() {
    throw "TODO: reconstruct 0x2587af0";
}
// XP2 pending 0x23a6080
const char * c6::eras::AdjustPlayerEraScorePerArtifactExtracted::GetTypeName() {
    throw "TODO: reconstruct 0x23a6080";
}
// XP2 pending 0x23a6090
void c6::eras::AdjustPlayerEraScorePerArtifactExtracted::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a6090";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerCityReligionConversion
// XP2 pending 0x2436050
c6::eras::AdjustPlayerEraScorePerCityReligionConversion::~AdjustPlayerEraScorePerCityReligionConversion() {
    throw "TODO: reconstruct 0x2436050";
}
// XP2 pending 0x2588050
c6::eras::AdjustPlayerEraScorePerCityReligionConversion::AdjustPlayerEraScorePerCityReligionConversion() {
    throw "TODO: reconstruct 0x2588050";
}
// XP2 pending 0x23a61b0
const char * c6::eras::AdjustPlayerEraScorePerCityReligionConversion::GetTypeName() {
    throw "TODO: reconstruct 0x23a61b0";
}
// XP2 pending 0x23a61c0
void c6::eras::AdjustPlayerEraScorePerCityReligionConversion::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a61c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerCivicBoost
// XP2 pending 0x2436070
c6::eras::AdjustPlayerEraScorePerCivicBoost::~AdjustPlayerEraScorePerCivicBoost() {
    throw "TODO: reconstruct 0x2436070";
}
// XP2 pending 0x25885b0
c6::eras::AdjustPlayerEraScorePerCivicBoost::AdjustPlayerEraScorePerCivicBoost() {
    throw "TODO: reconstruct 0x25885b0";
}
// XP2 pending 0x23a62e0
const char * c6::eras::AdjustPlayerEraScorePerCivicBoost::GetTypeName() {
    throw "TODO: reconstruct 0x23a62e0";
}
// XP2 pending 0x23a62f0
void c6::eras::AdjustPlayerEraScorePerCivicBoost::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a62f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerContinentDiscovered
// XP2 pending 0x2436090
c6::eras::AdjustPlayerEraScorePerContinentDiscovered::~AdjustPlayerEraScorePerContinentDiscovered() {
    throw "TODO: reconstruct 0x2436090";
}
// XP2 pending 0x2588b10
c6::eras::AdjustPlayerEraScorePerContinentDiscovered::AdjustPlayerEraScorePerContinentDiscovered() {
    throw "TODO: reconstruct 0x2588b10";
}
// XP2 pending 0x23a6410
const char * c6::eras::AdjustPlayerEraScorePerContinentDiscovered::GetTypeName() {
    throw "TODO: reconstruct 0x23a6410";
}
// XP2 pending 0x23a6420
void c6::eras::AdjustPlayerEraScorePerContinentDiscovered::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a6420";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerCorpsKilled
// XP2 pending 0x24360b0
c6::eras::AdjustPlayerEraScorePerCorpsKilled::~AdjustPlayerEraScorePerCorpsKilled() {
    throw "TODO: reconstruct 0x24360b0";
}
// XP2 pending 0x2589070
c6::eras::AdjustPlayerEraScorePerCorpsKilled::AdjustPlayerEraScorePerCorpsKilled() {
    throw "TODO: reconstruct 0x2589070";
}
// XP2 pending 0x23a6540
const char * c6::eras::AdjustPlayerEraScorePerCorpsKilled::GetTypeName() {
    throw "TODO: reconstruct 0x23a6540";
}
// XP2 pending 0x23a6550
void c6::eras::AdjustPlayerEraScorePerCorpsKilled::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a6550";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerCultureBuildingConstructed
// XP2 pending 0x24360d0
c6::eras::AdjustPlayerEraScorePerCultureBuildingConstructed::~AdjustPlayerEraScorePerCultureBuildingConstructed() {
    throw "TODO: reconstruct 0x24360d0";
}
// XP2 pending 0x25895d0
c6::eras::AdjustPlayerEraScorePerCultureBuildingConstructed::AdjustPlayerEraScorePerCultureBuildingConstructed() {
    throw "TODO: reconstruct 0x25895d0";
}
// XP2 pending 0x23a6670
const char * c6::eras::AdjustPlayerEraScorePerCultureBuildingConstructed::GetTypeName() {
    throw "TODO: reconstruct 0x23a6670";
}
// XP2 pending 0x23a6680
void c6::eras::AdjustPlayerEraScorePerCultureBuildingConstructed::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a6680";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerCurrentCivic
// XP2 pending 0x24360f0
c6::eras::AdjustPlayerEraScorePerCurrentCivic::~AdjustPlayerEraScorePerCurrentCivic() {
    throw "TODO: reconstruct 0x24360f0";
}
// XP2 pending 0x2589b30
c6::eras::AdjustPlayerEraScorePerCurrentCivic::AdjustPlayerEraScorePerCurrentCivic() {
    throw "TODO: reconstruct 0x2589b30";
}
// XP2 pending 0x23a67a0
const char * c6::eras::AdjustPlayerEraScorePerCurrentCivic::GetTypeName() {
    throw "TODO: reconstruct 0x23a67a0";
}
// XP2 pending 0x23a67b0
void c6::eras::AdjustPlayerEraScorePerCurrentCivic::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a67b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerCurrentTech
// XP2 pending 0x2436110
c6::eras::AdjustPlayerEraScorePerCurrentTech::~AdjustPlayerEraScorePerCurrentTech() {
    throw "TODO: reconstruct 0x2436110";
}
// XP2 pending 0x258a090
c6::eras::AdjustPlayerEraScorePerCurrentTech::AdjustPlayerEraScorePerCurrentTech() {
    throw "TODO: reconstruct 0x258a090";
}
// XP2 pending 0x23a68d0
const char * c6::eras::AdjustPlayerEraScorePerCurrentTech::GetTypeName() {
    throw "TODO: reconstruct 0x23a68d0";
}
// XP2 pending 0x23a68e0
void c6::eras::AdjustPlayerEraScorePerCurrentTech::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a68e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerDistrictConstructed
// XP2 pending 0x2436130
c6::eras::AdjustPlayerEraScorePerDistrictConstructed::~AdjustPlayerEraScorePerDistrictConstructed() {
    throw "TODO: reconstruct 0x2436130";
}
// XP2 pending 0x258a5f0
c6::eras::AdjustPlayerEraScorePerDistrictConstructed::AdjustPlayerEraScorePerDistrictConstructed() {
    throw "TODO: reconstruct 0x258a5f0";
}
// XP2 pending 0x23a6a00
const char * c6::eras::AdjustPlayerEraScorePerDistrictConstructed::GetTypeName() {
    throw "TODO: reconstruct 0x23a6a00";
}
// XP2 pending 0x23a6a10
void c6::eras::AdjustPlayerEraScorePerDistrictConstructed::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a6a10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerGreatPersonEarned
// XP2 pending 0x2436150
c6::eras::AdjustPlayerEraScorePerGreatPersonEarned::~AdjustPlayerEraScorePerGreatPersonEarned() {
    throw "TODO: reconstruct 0x2436150";
}
// XP2 pending 0x258ab50
c6::eras::AdjustPlayerEraScorePerGreatPersonEarned::AdjustPlayerEraScorePerGreatPersonEarned() {
    throw "TODO: reconstruct 0x258ab50";
}
// XP2 pending 0x23a6b30
const char * c6::eras::AdjustPlayerEraScorePerGreatPersonEarned::GetTypeName() {
    throw "TODO: reconstruct 0x23a6b30";
}
// XP2 pending 0x23a6b40
void c6::eras::AdjustPlayerEraScorePerGreatPersonEarned::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a6b40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerIndustrialBuildingConstructed
// XP2 pending 0x2436170
c6::eras::AdjustPlayerEraScorePerIndustrialBuildingConstructed::~AdjustPlayerEraScorePerIndustrialBuildingConstructed() {
    throw "TODO: reconstruct 0x2436170";
}
// XP2 pending 0x258b0b0
c6::eras::AdjustPlayerEraScorePerIndustrialBuildingConstructed::AdjustPlayerEraScorePerIndustrialBuildingConstructed() {
    throw "TODO: reconstruct 0x258b0b0";
}
// XP2 pending 0x23a6c60
const char * c6::eras::AdjustPlayerEraScorePerIndustrialBuildingConstructed::GetTypeName() {
    throw "TODO: reconstruct 0x23a6c60";
}
// XP2 pending 0x23a6c70
void c6::eras::AdjustPlayerEraScorePerIndustrialBuildingConstructed::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a6c70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerNaturalWonderDiscovered
// XP2 pending 0x2436190
c6::eras::AdjustPlayerEraScorePerNaturalWonderDiscovered::~AdjustPlayerEraScorePerNaturalWonderDiscovered() {
    throw "TODO: reconstruct 0x2436190";
}
// XP2 pending 0x258b610
c6::eras::AdjustPlayerEraScorePerNaturalWonderDiscovered::AdjustPlayerEraScorePerNaturalWonderDiscovered() {
    throw "TODO: reconstruct 0x258b610";
}
// XP2 pending 0x23a6d90
const char * c6::eras::AdjustPlayerEraScorePerNaturalWonderDiscovered::GetTypeName() {
    throw "TODO: reconstruct 0x23a6d90";
}
// XP2 pending 0x23a6da0
void c6::eras::AdjustPlayerEraScorePerNaturalWonderDiscovered::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a6da0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR
// XP2 pending 0x2437de0
c6::eras::AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR::~AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR() {
    throw "TODO: reconstruct 0x2437de0";
}
// XP2 pending 0x25feab0
c6::eras::AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR::AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR() {
    throw "TODO: reconstruct 0x25feab0";
}
// XP2 pending 0x23d35e0
const char * c6::eras::AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR::GetTypeName() {
    throw "TODO: reconstruct 0x23d35e0";
}
// XP2 pending 0x23d35f0
void c6::eras::AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d35f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled
// XP2 pending 0x24361b0
c6::eras::AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled::~AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled() {
    throw "TODO: reconstruct 0x24361b0";
}
// XP2 pending 0x258bb70
c6::eras::AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled::AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled() {
    throw "TODO: reconstruct 0x258bb70";
}
// XP2 pending 0x23a6ec0
const char * c6::eras::AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled::GetTypeName() {
    throw "TODO: reconstruct 0x23a6ec0";
}
// XP2 pending 0x23a6ed0
void c6::eras::AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a6ed0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerScienceBuildingConstructed
// XP2 pending 0x24361d0
c6::eras::AdjustPlayerEraScorePerScienceBuildingConstructed::~AdjustPlayerEraScorePerScienceBuildingConstructed() {
    throw "TODO: reconstruct 0x24361d0";
}
// XP2 pending 0x258c0d0
c6::eras::AdjustPlayerEraScorePerScienceBuildingConstructed::AdjustPlayerEraScorePerScienceBuildingConstructed() {
    throw "TODO: reconstruct 0x258c0d0";
}
// XP2 pending 0x23a6ff0
const char * c6::eras::AdjustPlayerEraScorePerScienceBuildingConstructed::GetTypeName() {
    throw "TODO: reconstruct 0x23a6ff0";
}
// XP2 pending 0x23a7000
void c6::eras::AdjustPlayerEraScorePerScienceBuildingConstructed::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a7000";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerSpySuccessfulMission
// XP2 pending 0x24361f0
c6::eras::AdjustPlayerEraScorePerSpySuccessfulMission::~AdjustPlayerEraScorePerSpySuccessfulMission() {
    throw "TODO: reconstruct 0x24361f0";
}
// XP2 pending 0x258c630
c6::eras::AdjustPlayerEraScorePerSpySuccessfulMission::AdjustPlayerEraScorePerSpySuccessfulMission() {
    throw "TODO: reconstruct 0x258c630";
}
// XP2 pending 0x23a7120
const char * c6::eras::AdjustPlayerEraScorePerSpySuccessfulMission::GetTypeName() {
    throw "TODO: reconstruct 0x23a7120";
}
// XP2 pending 0x23a7130
void c6::eras::AdjustPlayerEraScorePerSpySuccessfulMission::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a7130";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerTechBoost
// XP2 pending 0x2436210
c6::eras::AdjustPlayerEraScorePerTechBoost::~AdjustPlayerEraScorePerTechBoost() {
    throw "TODO: reconstruct 0x2436210";
}
// XP2 pending 0x258cb90
c6::eras::AdjustPlayerEraScorePerTechBoost::AdjustPlayerEraScorePerTechBoost() {
    throw "TODO: reconstruct 0x258cb90";
}
// XP2 pending 0x23a7250
const char * c6::eras::AdjustPlayerEraScorePerTechBoost::GetTypeName() {
    throw "TODO: reconstruct 0x23a7250";
}
// XP2 pending 0x23a7260
void c6::eras::AdjustPlayerEraScorePerTechBoost::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a7260";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerTradeRouteCompleted
// XP2 pending 0x2436230
c6::eras::AdjustPlayerEraScorePerTradeRouteCompleted::~AdjustPlayerEraScorePerTradeRouteCompleted() {
    throw "TODO: reconstruct 0x2436230";
}
// XP2 pending 0x258d0f0
c6::eras::AdjustPlayerEraScorePerTradeRouteCompleted::AdjustPlayerEraScorePerTradeRouteCompleted() {
    throw "TODO: reconstruct 0x258d0f0";
}
// XP2 pending 0x23a7380
const char * c6::eras::AdjustPlayerEraScorePerTradeRouteCompleted::GetTypeName() {
    throw "TODO: reconstruct 0x23a7380";
}
// XP2 pending 0x23a7390
void c6::eras::AdjustPlayerEraScorePerTradeRouteCompleted::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a7390";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerUnitPromotionEarned
// XP2 pending 0x2436250
c6::eras::AdjustPlayerEraScorePerUnitPromotionEarned::~AdjustPlayerEraScorePerUnitPromotionEarned() {
    throw "TODO: reconstruct 0x2436250";
}
// XP2 pending 0x258d650
c6::eras::AdjustPlayerEraScorePerUnitPromotionEarned::AdjustPlayerEraScorePerUnitPromotionEarned() {
    throw "TODO: reconstruct 0x258d650";
}
// XP2 pending 0x23a74b0
const char * c6::eras::AdjustPlayerEraScorePerUnitPromotionEarned::GetTypeName() {
    throw "TODO: reconstruct 0x23a74b0";
}
// XP2 pending 0x23a74c0
void c6::eras::AdjustPlayerEraScorePerUnitPromotionEarned::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a74c0";
}
#endif // XP2 scaffold
