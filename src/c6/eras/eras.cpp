#include "c6/eras/eras.hpp"
#include "c6/history/history.hpp"
#include "c6/components/world_turn.hpp"
#include "c6/initialization/player_events.hpp"
#include "c6/city_transfer/city_transfer.hpp"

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

namespace c6::eras {

// XP2 pending 0x2994970
GameCore::Game::Eras * GameEras::CreateComponent() {
    /* XP2 assembly
    0x2994970: push   rbp
    0x2994971: push   r14
    0x2994973: push   rbx
    0x2994974: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2994979: mov    ebp,eax
    0x299497b: lea    rdx,[rip+0x5a5677]        # 2f39ff9 <typeinfo name for GameCore::Game::Eras::SubscribeToSignals()::$_0+0x419>
    0x2994982: mov    edi,0x508
    0x2994987: mov    ecx,0x1c4
    0x299498c: mov    r8d,0x33
    0x2994992: xor    r9d,r9d
    0x2994995: mov    esi,ebp
    0x2994997: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x299499c: mov    rbx,rax
    0x299499f: mov    rdi,rbx
    0x29949a2: call   1e5abf0 <GameCore::Game::Eras::Eras()@plt>
    0x29949a7: mov    rax,rbx
    0x29949aa: pop    rbx
    0x29949ab: pop    r14
    0x29949ad: pop    rbp
    0x29949ae: ret
    0x29949af: mov    r14,rax
    0x29949b2: lea    rdx,[rip+0x5a5640]        # 2f39ff9 <typeinfo name for GameCore::Game::Eras::SubscribeToSignals()::$_0+0x419>
    0x29949b9: mov    ecx,0x1c4
    0x29949be: mov    r8d,0x33
    0x29949c4: xor    r9d,r9d
    0x29949c7: mov    rdi,rbx
    0x29949ca: mov    esi,ebp
    0x29949cc: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x29949d1: mov    rdi,r14
    0x29949d4: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2994970);
}

// XP2 pending 0x2996140
void GameEras::InitializeLogging() {
    /* XP2 assembly
    0x2996140: push   r15
    0x2996142: push   r14
    0x2996144: push   rbx
    0x2996145: sub    rsp,0x10
    0x2996149: lea    rsi,[rip+0x5a4394]        # 2f3a4e4 <typeinfo name for GameCore::Game::Eras::SubscribeToSignals()::$_0+0x904>
    0x2996150: lea    r14,[rsp+0x8]
    0x2996155: mov    rdi,r14
    0x2996158: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x299615d: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2996162: mov    rbx,rax
    0x2996165: mov    rax,QWORD PTR [rbx]
    0x2996168: mov    r15,QWORD PTR [rax+0x40]
    0x299616c: mov    rdi,r14
    0x299616f: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2996174: lea    rdx,[rip+0x5a4521]        # 2f3a69c <typeinfo name for GameCore::Game::Eras::SubscribeToSignals()::$_0+0xabc>
    0x299617b: mov    esi,0x40c815e3
    0x2996180: xor    ecx,ecx
    0x2996182: mov    rdi,rbx
    0x2996185: mov    r8,rax
    0x2996188: call   r15
    0x299618b: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2996190: mov    rcx,QWORD PTR [rax]
    0x2996193: mov    esi,0x40c815e3
    0x2996198: mov    edx,0x1
    0x299619d: mov    rdi,rax
    0x29961a0: call   QWORD PTR [rcx+0x28]
    0x29961a3: lea    rdi,[rsp+0x8]
    0x29961a8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x29961ad: add    rsp,0x10
    0x29961b1: pop    rbx
    0x29961b2: pop    r14
    0x29961b4: pop    r15
    0x29961b6: ret
    0x29961b7: mov    rbx,rax
    0x29961ba: lea    rdi,[rsp+0x8]
    0x29961bf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x29961c4: mov    rdi,rbx
    0x29961c7: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2996140);
}

// XP2 pending 0x29962c0
void GameEras::Uninitialize() {
    /* XP2 assembly
    0x29962c0: push   rbx
    0x29962c1: mov    rbx,rdi
    0x29962c4: mov    rax,QWORD PTR [rbx]
    0x29962c7: call   QWORD PTR [rax+0x20]
    0x29962ca: mov    rdi,rbx
    0x29962cd: pop    rbx
    0x29962ce: jmp    1f4f120 <GameCore::Game::Eras::UnsubscribeFromSignals()@plt>
    */
    ::xp2::unimplemented(0x29962c0);
}

// XP2 pending 0x2997910
void GameEras::LogTopGlobalMoments(GameCore::EraTypes eEra, const GameCore::Game::History::MomentList & vMoments) {
    /* XP2 assembly
    0x2997910: push   rbp
    0x2997911: push   r15
    0x2997913: push   r14
    0x2997915: push   r13
    0x2997917: push   r12
    0x2997919: push   rbx
    0x299791a: sub    rsp,0x48
    0x299791e: mov    r14,rdx
    0x2997921: mov    ebp,esi
    0x2997923: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2997928: mov    rcx,QWORD PTR [rax]
    0x299792b: mov    esi,0x40c815e3
    0x2997930: mov    rdi,rax
    0x2997933: call   QWORD PTR [rcx+0x48]
    0x2997936: mov    rbx,rax
    0x2997939: test   rbx,rbx
    0x299793c: je     2997962
    0x299793e: mov    rax,QWORD PTR [rbx]
    0x2997941: mov    rdi,rbx
    0x2997944: call   QWORD PTR [rax+0x38]
    0x2997947: test   al,al
    0x2997949: je     2997962
    0x299794b: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2997950: mov    rcx,QWORD PTR [rax]
    0x2997953: mov    esi,0xb10225be
    0x2997958: mov    rdi,rax
    0x299795b: call   QWORD PTR [rcx+0x38]
    0x299795e: test   eax,eax
    0x2997960: je     2997971
    0x2997962: add    rsp,0x48
    0x2997966: pop    rbx
    0x2997967: pop    r12
    0x2997969: pop    r13
    0x299796b: pop    r14
    0x299796d: pop    r15
    0x299796f: pop    rbp
    0x2997970: ret
    0x2997971: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x2997976: mov    rdi,rax
    0x2997979: mov    esi,ebp
    0x299797b: call   1e4cae0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::At(unsigned int) const@plt>
    0x2997980: mov    QWORD PTR [rsp+0x40],rax
    0x2997985: test   rax,rax
    0x2997988: je     2997962
    0x299798a: lea    rsi,[rip+0x4653c1]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2997991: lea    rdi,[rsp+0x10]
    0x2997996: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x299799b: mov    rdi,r14
    0x299799e: call   1f4f1b0 <eastl::vector<GameCore::Game::History::Moment, eastl::allocator>::begin() const@plt>
    0x29979a3: mov    r15,rax
    0x29979a6: mov    rdi,r14
    0x29979a9: call   1e05c70 <eastl::vector<GameCore::Game::History::Moment, eastl::allocator>::end() const@plt>
    0x29979ae: mov    QWORD PTR [rsp+0x38],rax
    0x29979b3: cmp    r15,rax
    0x29979b6: je     2997aa5
    0x29979bc: mov    rdi,r15
    0x29979bf: call   1f3e640 <GameCore::Game::History::Moment::GetActingPlayerID() const@plt>
    0x29979c4: mov    edi,eax
    0x29979c6: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x29979cb: mov    r13,rax
    0x29979ce: call   1f25ae0 <GameCore::Definitions::GetMomentDefinitions()@plt>
    0x29979d3: mov    rbp,rax
    0x29979d6: mov    rdi,r15
    0x29979d9: call   1e7ad80 <GameCore::Game::History::Moment::GetType() const@plt>
    0x29979de: mov    rdi,rbp
    0x29979e1: mov    esi,eax
    0x29979e3: call   1e54e20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::Find(unsigned int) const@plt>
    0x29979e8: mov    r12,rax
    0x29979eb: test   r12,r12
    0x29979ee: je     2997a96
    0x29979f4: mov    rdi,r15
    0x29979f7: call   1f8f190 <GameCore::Game::History::Moment::GetTurn() const@plt>
    0x29979fc: mov    DWORD PTR [rsp+0x1c],eax
    0x2997a00: mov    rdi,QWORD PTR [rsp+0x40]
    0x2997a05: call   1f96a20 <GameCore::Definition::Era::GetName() const@plt>
    0x2997a0a: mov    QWORD PTR [rsp+0x30],rax
    0x2997a0f: mov    rdi,r13
    0x2997a12: call   1e06ed0 <GameCore::Player::Instance::GetCivilizationDescription() const@plt>
    0x2997a17: mov    QWORD PTR [rsp+0x28],rax
    0x2997a1c: mov    rdi,r12
    0x2997a1f: call   1eedca0 <GameCore::Definition::Moment::GetName() const@plt>
    0x2997a24: mov    QWORD PTR [rsp+0x20],rax
    0x2997a29: call   1ef1b30 <GameCore::Game::History::Manager::Get()@plt>
    0x2997a2e: mov    r14,rax
    0x2997a31: mov    rdi,r12
    0x2997a34: call   1e9fb00 <GameCore::Definition::Moment::GetCollectionIndex() const@plt>
    0x2997a39: mov    ebp,eax
    0x2997a3b: mov    rdi,r13
    0x2997a3e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2997a43: mov    rdi,r14
    0x2997a46: mov    esi,ebp
    0x2997a48: mov    edx,eax
    0x2997a4a: call   1fa6400 <GameCore::Game::History::Manager::GetEraScore(GameCore::MomentTypes, GameCore::PlayerTypes) const@plt>
    0x2997a4f: mov    DWORD PTR [rsp],eax
    0x2997a52: xor    eax,eax
    0x2997a54: lea    rdi,[rsp+0x10]
    0x2997a59: mov    r8,QWORD PTR [rsp+0x28]
    0x2997a5e: lea    rsi,[rip+0x5a2799]        # 2f3a1fe <typeinfo name for GameCore::Game::Eras::SubscribeToSignals()::$_0+0x61e>
    0x2997a65: mov    edx,DWORD PTR [rsp+0x1c]
    0x2997a69: mov    rcx,QWORD PTR [rsp+0x30]
    0x2997a6e: mov    r9,QWORD PTR [rsp+0x20]
    0x2997a73: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2997a78: mov    rax,QWORD PTR [rbx]
    0x2997a7b: mov    rbp,QWORD PTR [rax+0x10]
    0x2997a7f: lea    rdi,[rsp+0x10]
    0x2997a84: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2997a89: mov    rcx,rax
    0x2997a8c: xor    eax,eax
    0x2997a8e: mov    rdi,rbx
    0x2997a91: mov    rsi,rcx
    0x2997a94: call   rbp
    0x2997a96: add    r15,0x60
    0x2997a9a: cmp    QWORD PTR [rsp+0x38],r15
    0x2997a9f: jne    29979bc
    0x2997aa5: lea    rdi,[rsp+0x10]
    0x2997aaa: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2997aaf: jmp    2997962
    0x2997ab4: jmp    2997ab6
    0x2997ab6: mov    rbx,rax
    0x2997ab9: lea    rdi,[rsp+0x10]
    0x2997abe: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2997ac3: mov    rdi,rbx
    0x2997ac6: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2997910);
}

// XP2 pending 0x2998b70
void GameEras::SendQuestRecordedNotification(GameCore::PlayerTypes ePlayer, ::xp2::Type<"Localization::String"> szEra, ::xp2::Type<"GameCore::Game::Eras::EraScoreTypes"> eScore) {
    /* XP2 assembly
    0x2998b70: push   rbp
    0x2998b71: push   r14
    0x2998b73: push   rbx
    0x2998b74: sub    rsp,0x1e0
    0x2998b7b: mov    r14d,ecx
    0x2998b7e: mov    rbp,rdx
    0x2998b81: mov    ebx,esi
    0x2998b83: lea    rsi,[rip+0x5a1abf]        # 2f3a649 <typeinfo name for GameCore::Game::Eras::SubscribeToSignals()::$_0+0xa69>
    0x2998b8a: lea    rdi,[rsp+0x160]
    0x2998b92: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2998b97: lea    rsi,[rip+0x5a1ad3]        # 2f3a671 <typeinfo name for GameCore::Game::Eras::SubscribeToSignals()::$_0+0xa91>
    0x2998b9e: lea    rdi,[rsp+0x60]
    0x2998ba3: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2998ba8: lea    rdi,[rsp+0xe0]
    0x2998bb0: mov    rsi,rbp
    0x2998bb3: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2998bb8: lea    rdi,[rsp+0x60]
    0x2998bbd: lea    rsi,[rsp+0xe0]
    0x2998bc5: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2998bca: lea    rdi,[rsp+0xe0]
    0x2998bd2: call   1e2f960 <Localization::String::~String()@plt>
    0x2998bd7: lea    rdi,[rsp+0x10]
    0x2998bdc: mov    esi,0xb620cc6a
    0x2998be1: call   1efc750 <GameCore::Reporting::Notification::Type::Type(unsigned int)@plt>
    0x2998be6: lea    rdi,[rsp+0x20]
    0x2998beb: mov    esi,0xf06a2af2
    0x2998bf0: mov    edx,ebx
    0x2998bf2: call   1fa60b0 <GameCore::Reporting::Value::Value(unsigned int, int)@plt>
    0x2998bf7: lea    rbp,[rsp+0x40]
    0x2998bfc: mov    esi,0x876d1a64
    0x2998c01: mov    rdi,rbp
    0x2998c04: mov    edx,r14d
    0x2998c07: call   1fa60b0 <GameCore::Reporting::Value::Value(unsigned int, int)@plt>
    0x2998c0c: mov    rdx,QWORD PTR [rsp+0x10]
    0x2998c11: mov    QWORD PTR [rsp],rbp
    0x2998c15: lea    rdi,[rsp+0x18]
    0x2998c1a: lea    rcx,[rsp+0x160]
    0x2998c22: lea    r8,[rsp+0x60]
    0x2998c27: lea    r9,[rsp+0x20]
    0x2998c2c: mov    esi,ebx
    0x2998c2e: call   1eb2c80 <GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, Localization::String&, Localization::String&, GameCore::Reporting::Value const&, GameCore::Reporting::Value const&)@plt>
    0x2998c33: lea    rdi,[rsp+0x40]
    0x2998c38: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2998c3d: lea    rdi,[rsp+0x20]
    0x2998c42: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2998c47: lea    rdi,[rsp+0x60]
    0x2998c4c: call   1e2f960 <Localization::String::~String()@plt>
    0x2998c51: lea    rdi,[rsp+0x160]
    0x2998c59: call   1e2f960 <Localization::String::~String()@plt>
    0x2998c5e: add    rsp,0x1e0
    0x2998c65: pop    rbx
    0x2998c66: pop    r14
    0x2998c68: pop    rbp
    0x2998c69: ret
    0x2998c6a: mov    rbx,rax
    0x2998c6d: lea    rdi,[rsp+0x40]
    0x2998c72: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2998c77: jmp    2998c7c
    0x2998c79: mov    rbx,rax
    0x2998c7c: lea    rdi,[rsp+0x20]
    0x2998c81: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2998c86: jmp    2998c9f
    0x2998c88: jmp    2998c9c
    0x2998c8a: mov    rbx,rax
    0x2998c8d: lea    rdi,[rsp+0xe0]
    0x2998c95: call   1e2f960 <Localization::String::~String()@plt>
    0x2998c9a: jmp    2998c9f
    0x2998c9c: mov    rbx,rax
    0x2998c9f: lea    rdi,[rsp+0x60]
    0x2998ca4: call   1e2f960 <Localization::String::~String()@plt>
    0x2998ca9: lea    rdi,[rsp+0x160]
    0x2998cb1: call   1e2f960 <Localization::String::~String()@plt>
    0x2998cb6: mov    rdi,rbx
    0x2998cb9: call   1f76d40 <_Unwind_Resume@plt>
    0x2998cbe: mov    rbx,rax
    0x2998cc1: jmp    2998ca9
    */
    ::xp2::unimplemented(0x2998b70);
}

// XP2 pending 0x299a620
void GameEras::LogGoldenAgesAndDarkAges(GameCore::EraTypes eEra, const ::xp2::Type<"eastl::vector<bool, eastl::allocator>"> & vPreviousGoldenAges, const ::xp2::Type<"eastl::vector<bool, eastl::allocator>"> & vPreviousDarkAges) {
    /* XP2 assembly
    0x299a620: push   rbp
    0x299a621: push   r15
    0x299a623: push   r14
    0x299a625: push   r13
    0x299a627: push   r12
    0x299a629: push   rbx
    0x299a62a: sub    rsp,0x88
    0x299a631: mov    r13,rcx
    0x299a634: mov    r12,rdx
    0x299a637: mov    ebp,esi
    0x299a639: mov    rbx,rdi
    0x299a63c: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x299a641: mov    rcx,QWORD PTR [rax]
    0x299a644: mov    esi,0x40c815e3
    0x299a649: mov    rdi,rax
    0x299a64c: call   QWORD PTR [rcx+0x48]
    0x299a64f: mov    r15,rax
    0x299a652: test   r15,r15
    0x299a655: je     299a9b7
    0x299a65b: mov    rax,QWORD PTR [r15]
    0x299a65e: mov    rdi,r15
    0x299a661: call   QWORD PTR [rax+0x38]
    0x299a664: test   al,al
    0x299a666: je     299a9b7
    0x299a66c: mov    rdi,rbx
    0x299a66f: call   1f11ab0 <GameCore::Game::Eras::GetParent() const@plt>
    0x299a674: mov    rdi,rax
    0x299a677: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x299a67c: mov    r14d,eax
    0x299a67f: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x299a684: mov    rdi,rax
    0x299a687: mov    esi,ebp
    0x299a689: call   1e4cae0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::At(unsigned int) const@plt>
    0x299a68e: test   rax,rax
    0x299a691: je     299a9b7
    0x299a697: mov    QWORD PTR [rsp+0x40],r13
    0x299a69c: mov    QWORD PTR [rsp+0x78],rax
    0x299a6a1: mov    DWORD PTR [rsp+0x34],r14d
    0x299a6a6: mov    QWORD PTR [rsp+0x18],rbx
    0x299a6ab: lea    rsi,[rip+0x4626a0]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x299a6b2: lea    rdi,[rsp+0x8]
    0x299a6b7: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x299a6bc: call   1f1a120 <GameCore::Context::Globals::GetPlayerManager()@plt>
    0x299a6c1: mov    rdi,rax
    0x299a6c4: call   1f67580 <GameCore::Player::Manager::GetAliveMajorIDs() const@plt>
    0x299a6c9: mov    rbp,rax
    0x299a6cc: mov    rdi,rbp
    0x299a6cf: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x299a6d4: mov    r13,rax
    0x299a6d7: mov    rdi,rbp
    0x299a6da: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x299a6df: mov    rbp,rax
    0x299a6e2: cmp    r13,rbp
    0x299a6e5: je     299a9ad
    0x299a6eb: mov    rax,QWORD PTR [rsp+0x18]
    0x299a6f0: lea    rbx,[rax+0x258]
    0x299a6f7: lea    rax,[rax+0x2e8]
    0x299a6fe: mov    QWORD PTR [rsp+0x70],rax
    0x299a703: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x299a710: mov    r14d,DWORD PTR [r13+0x0]
    0x299a714: cmp    r14d,0xffffffff
    0x299a718: je     299a9a0
    0x299a71e: mov    rdi,r12
    0x299a721: call   1f045f0 <eastl::vector<bool, eastl::allocator>::size() const@plt>
    0x299a726: cmp    eax,r14d
    0x299a729: jle    299a9a0
    0x299a72f: mov    rdi,QWORD PTR [rsp+0x40]
    0x299a734: call   1f045f0 <eastl::vector<bool, eastl::allocator>::size() const@plt>
    0x299a739: cmp    eax,r14d
    0x299a73c: jle    299a9a0
    0x299a742: mov    rdi,rbx
    0x299a745: call   1e99810 <eastl::vector<GameCore::Game::Eras::PlayerScores, eastl::allocator>::size() const@plt>
    0x299a74a: cmp    eax,r14d
    0x299a74d: jle    299a9a0
    0x299a753: mov    edi,r14d
    0x299a756: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x299a75b: mov    QWORD PTR [rsp+0x10],rax
    0x299a760: mov    rdi,QWORD PTR [rsp+0x18]
    0x299a765: mov    esi,r14d
    0x299a768: call   1efa460 <GameCore::Game::Eras::HasDarkAge(GameCore::PlayerTypes) const@plt>
    0x299a76d: lea    rsi,[rip+0x4624dd]        # 2dfcc51 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x481>
    0x299a774: test   al,al
    0x299a776: je     299a79a
    0x299a778: mov    rdi,QWORD PTR [rsp+0x40]
    0x299a77d: mov    esi,r14d
    0x299a780: call   1ebecd0 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int) const@plt>
    0x299a785: cmp    BYTE PTR [rax],0x0
    0x299a788: lea    rsi,[rip+0x59fe6d]        # 2f3a5fc <typeinfo name for GameCore::Game::Eras::SubscribeToSignals()::$_0+0xa1c>
    0x299a78f: lea    rax,[rip+0x573258]        # 2f0d9ee <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x1ce>
    0x299a796: cmove  rsi,rax
    0x299a79a: lea    rdi,[rsp+0x28]
    0x299a79f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x299a7a4: mov    rdi,QWORD PTR [rsp+0x18]
    0x299a7a9: mov    esi,r14d
    0x299a7ac: call   1f608b0 <GameCore::Game::Eras::HasGoldenAge(GameCore::PlayerTypes) const@plt>
    0x299a7b1: lea    rsi,[rip+0x462499]        # 2dfcc51 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x481>
    0x299a7b8: test   al,al
    0x299a7ba: je     299a7dc
    0x299a7bc: mov    rdi,r12
    0x299a7bf: mov    esi,r14d
    0x299a7c2: call   1ebecd0 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int) const@plt>
    0x299a7c7: cmp    BYTE PTR [rax],0x0
    0x299a7ca: lea    rsi,[rip+0x59fe3f]        # 2f3a610 <typeinfo name for GameCore::Game::Eras::SubscribeToSignals()::$_0+0xa30>
    0x299a7d1: lea    rax,[rip+0x573208]        # 2f0d9e0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x1c0>
    0x299a7d8: cmove  rsi,rax
    0x299a7dc: lea    rdi,[rsp+0x20]
    0x299a7e1: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x299a7e6: mov    rdi,rsp
    0x299a7e9: lea    rsi,[rip+0x462562]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x299a7f0: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x299a7f5: mov    QWORD PTR [rsp+0x38],rbx
    0x299a7fa: mov    QWORD PTR [rsp+0x68],r12
    0x299a7ff: call   1faa020 <GameCore::Definitions::GetCommemorationTypeDefinitions()@plt>
    0x299a804: mov    rbx,rax
    0x299a807: mov    QWORD PTR [rsp+0x60],rbp
    0x299a80c: mov    rdi,QWORD PTR [rsp+0x70]
    0x299a811: mov    esi,r14d
    0x299a814: call   1f93e80 <eastl::vector<GameCore::Game::Eras::PlayerChoices, eastl::allocator>::operator[](unsigned int) const@plt>
    0x299a819: mov    rbp,rax
    0x299a81c: add    rbp,0x40
    0x299a820: mov    rdi,rbp
    0x299a823: call   1f52240 <eastl::vector<GameCore::CommemorationTypes, eastl::allocator>::begin() const@plt>
    0x299a828: mov    r12,rax
    0x299a82b: mov    rdi,rbp
    0x299a82e: call   1ef2070 <eastl::vector<GameCore::CommemorationTypes, eastl::allocator>::end() const@plt>
    0x299a833: mov    rbp,rax
    0x299a836: cmp    r12,rbp
    0x299a839: je     299a883
    0x299a83b: nop    DWORD PTR [rax+rax*1+0x0]
    0x299a840: mov    rdi,rsp
    0x299a843: call   1f86640 <String::Base<(String::Encoding)0>::IsEmpty() const@plt>
    0x299a848: test   al,al
    0x299a84a: jne    299a85b
    0x299a84c: mov    rdi,rsp
    0x299a84f: lea    rsi,[rip+0x59fdd0]        # 2f3a626 <typeinfo name for GameCore::Game::Eras::SubscribeToSignals()::$_0+0xa46>
    0x299a856: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x299a85b: mov    esi,DWORD PTR [r12]
    0x299a85f: mov    rdi,rbx
    0x299a862: call   1e77920 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>::At(unsigned int) const@plt>
    0x299a867: mov    rdi,rax
    0x299a86a: call   1e4e0c0 <GameCore::Definition::CommemorationType::GetCommemorationType() const@plt>
    0x299a86f: mov    rdi,rsp
    0x299a872: mov    rsi,rax
    0x299a875: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x299a87a: add    r12,0x4
    0x299a87e: cmp    rbp,r12
    0x299a881: jne    299a840
    0x299a883: mov    rdi,QWORD PTR [rsp+0x78]
    0x299a888: call   1f96a20 <GameCore::Definition::Era::GetName() const@plt>
    0x299a88d: mov    r12,rax
    0x299a890: mov    rdi,QWORD PTR [rsp+0x10]
    0x299a895: call   1e06ed0 <GameCore::Player::Instance::GetCivilizationDescription() const@plt>
    0x299a89a: mov    rbp,rax
    0x299a89d: lea    rdi,[rsp+0x28]
    0x299a8a2: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x299a8a7: mov    rbx,rax
    0x299a8aa: lea    rdi,[rsp+0x20]
    0x299a8af: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x299a8b4: mov    QWORD PTR [rsp+0x10],rax
    0x299a8b9: mov    rdi,rsp
    0x299a8bc: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x299a8c1: mov    QWORD PTR [rsp+0x48],rax
    0x299a8c6: mov    QWORD PTR [rsp+0x50],rbx
    0x299a8cb: mov    QWORD PTR [rsp+0x58],rbp
    0x299a8d0: mov    rbp,QWORD PTR [rsp+0x38]
    0x299a8d5: mov    rdi,rbp
    0x299a8d8: mov    esi,r14d
    0x299a8db: call   1f7be50 <eastl::vector<GameCore::Game::Eras::PlayerScores, eastl::allocator>::operator[](unsigned int) const@plt>
    0x299a8e0: mov    rdi,rax
    0x299a8e3: call   1ee2fc0 <GameCore::Game::Eras::PlayerScores::GetTotalScore() const@plt>
    0x299a8e8: mov    ebx,eax
    0x299a8ea: mov    rdi,rbp
    0x299a8ed: mov    esi,r14d
    0x299a8f0: call   1f7be50 <eastl::vector<GameCore::Game::Eras::PlayerScores, eastl::allocator>::operator[](unsigned int) const@plt>
    0x299a8f5: lea    r14,[rsp+0x80]
    0x299a8fd: mov    rdi,r14
    0x299a900: mov    rsi,rax
    0x299a903: call   1eb0660 <GameCore::Game::Eras::PlayerScores::GetLogString() const@plt>
    0x299a908: mov    rdi,r14
    0x299a90b: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x299a910: mov    rbp,rax
    0x299a913: mov    eax,0x0
    0x299a918: lea    rdi,[rsp+0x8]
    0x299a91d: lea    rsi,[rip+0x59fd06]        # 2f3a62a <typeinfo name for GameCore::Game::Eras::SubscribeToSignals()::$_0+0xa4a>
    0x299a924: mov    edx,DWORD PTR [rsp+0x34]
    0x299a928: mov    rcx,r12
    0x299a92b: mov    r8,QWORD PTR [rsp+0x58]
    0x299a930: mov    r9,QWORD PTR [rsp+0x50]
    0x299a935: push   rbp
    0x299a936: push   rbx
    0x299a937: push   QWORD PTR [rsp+0x58]
    0x299a93b: push   QWORD PTR [rsp+0x28]
    0x299a93f: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x299a944: add    rsp,0x20
    0x299a948: mov    rdi,r14
    0x299a94b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x299a950: mov    rax,QWORD PTR [r15]
    0x299a953: mov    rbp,QWORD PTR [rax+0x10]
    0x299a957: lea    rdi,[rsp+0x8]
    0x299a95c: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x299a961: mov    rcx,rax
    0x299a964: xor    eax,eax
    0x299a966: mov    rdi,r15
    0x299a969: mov    rsi,rcx
    0x299a96c: call   rbp
    0x299a96e: mov    rdi,rsp
    0x299a971: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x299a976: lea    rdi,[rsp+0x20]
    0x299a97b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x299a980: lea    rdi,[rsp+0x28]
    0x299a985: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x299a98a: mov    r12,QWORD PTR [rsp+0x68]
    0x299a98f: mov    rbp,QWORD PTR [rsp+0x60]
    0x299a994: mov    rbx,QWORD PTR [rsp+0x38]
    0x299a999: nop    DWORD PTR [rax+0x0]
    0x299a9a0: add    r13,0x4
    0x299a9a4: cmp    r13,rbp
    0x299a9a7: jne    299a710
    0x299a9ad: lea    rdi,[rsp+0x8]
    0x299a9b2: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x299a9b7: add    rsp,0x88
    0x299a9be: pop    rbx
    0x299a9bf: pop    r12
    0x299a9c1: pop    r13
    0x299a9c3: pop    r14
    0x299a9c5: pop    r15
    0x299a9c7: pop    rbp
    0x299a9c8: ret
    0x299a9c9: mov    rbx,rax
    0x299a9cc: jmp    299aa19
    0x299a9ce: jmp    299a9fa
    0x299a9d0: mov    rbx,rax
    0x299a9d3: lea    rdi,[rsp+0x80]
    0x299a9db: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x299a9e0: jmp    299a9fd
    0x299a9e2: jmp    299a9fa
    0x299a9e4: mov    rbx,rax
    0x299a9e7: jmp    299aa05
    0x299a9e9: mov    rbx,rax
    0x299a9ec: jmp    299aa0f
    0x299a9ee: mov    rbx,rax
    0x299a9f1: jmp    299aa19
    0x299a9f3: mov    rbx,rax
    0x299a9f6: jmp    299aa19
    0x299a9f8: jmp    299a9fa
    0x299a9fa: mov    rbx,rax
    0x299a9fd: mov    rdi,rsp
    0x299aa00: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x299aa05: lea    rdi,[rsp+0x20]
    0x299aa0a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x299aa0f: lea    rdi,[rsp+0x28]
    0x299aa14: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x299aa19: lea    rdi,[rsp+0x8]
    0x299aa1e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x299aa23: mov    rdi,rbx
    0x299aa26: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x299a620);
}

// XP2 pending 0x299ab90
void GameEras::LogPrideMoment(int momentId, GameCore::MomentTypes momentType, GameCore::PlayerTypes player) {
    /* XP2 assembly
    0x299ab90: push   rbp
    0x299ab91: push   r15
    0x299ab93: push   r14
    0x299ab95: push   r13
    0x299ab97: push   r12
    0x299ab99: push   rbx
    0x299ab9a: sub    rsp,0x28
    0x299ab9e: mov    ebp,ecx
    0x299aba0: mov    r12d,edx
    0x299aba3: mov    r14,rdi
    0x299aba6: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x299abab: mov    rcx,QWORD PTR [rax]
    0x299abae: mov    esi,0x40c815e3
    0x299abb3: mov    rdi,rax
    0x299abb6: call   QWORD PTR [rcx+0x48]
    0x299abb9: mov    rbx,rax
    0x299abbc: test   rbx,rbx
    0x299abbf: je     299acfd
    0x299abc5: mov    rax,QWORD PTR [rbx]
    0x299abc8: mov    rdi,rbx
    0x299abcb: call   QWORD PTR [rax+0x38]
    0x299abce: test   al,al
    0x299abd0: je     299acfd
    0x299abd6: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x299abdb: mov    rcx,QWORD PTR [rax]
    0x299abde: mov    esi,0xb10225be
    0x299abe3: mov    rdi,rax
    0x299abe6: call   QWORD PTR [rcx+0x38]
    0x299abe9: test   eax,eax
    0x299abeb: je     299acfd
    0x299abf1: mov    rdi,r14
    0x299abf4: call   1fb9098 <GameCore::Game::Eras::GetCurrentEra() const@plt>
    0x299abf9: mov    r15d,eax
    0x299abfc: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x299ac01: mov    rdi,rax
    0x299ac04: mov    esi,r15d
    0x299ac07: call   1e4cae0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::At(unsigned int) const@plt>
    0x299ac0c: mov    r13,rax
    0x299ac0f: test   r13,r13
    0x299ac12: je     299acfd
    0x299ac18: mov    edi,ebp
    0x299ac1a: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x299ac1f: mov    r15,rax
    0x299ac22: lea    rsi,[rip+0x462129]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x299ac29: lea    rdi,[rsp+0x8]
    0x299ac2e: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x299ac33: call   1f25ae0 <GameCore::Definitions::GetMomentDefinitions()@plt>
    0x299ac38: mov    rdi,rax
    0x299ac3b: mov    esi,r12d
    0x299ac3e: call   1e54e20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::Find(unsigned int) const@plt>
    0x299ac43: mov    r12,rax
    0x299ac46: test   r12,r12
    0x299ac49: je     299acf3
    0x299ac4f: mov    rdi,r14
    0x299ac52: call   1f11ab0 <GameCore::Game::Eras::GetParent() const@plt>
    0x299ac57: mov    rdi,rax
    0x299ac5a: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x299ac5f: mov    DWORD PTR [rsp+0x14],eax
    0x299ac63: mov    rdi,r13
    0x299ac66: call   1f96a20 <GameCore::Definition::Era::GetName() const@plt>
    0x299ac6b: mov    QWORD PTR [rsp+0x20],rax
    0x299ac70: mov    rdi,r15
    0x299ac73: call   1e06ed0 <GameCore::Player::Instance::GetCivilizationDescription() const@plt>
    0x299ac78: mov    QWORD PTR [rsp+0x18],rax
    0x299ac7d: mov    rdi,r12
    0x299ac80: call   1eedca0 <GameCore::Definition::Moment::GetName() const@plt>
    0x299ac85: mov    r13,rax
    0x299ac88: call   1ef1b30 <GameCore::Game::History::Manager::Get()@plt>
    0x299ac8d: mov    r14,rax
    0x299ac90: mov    rdi,r12
    0x299ac93: call   1e9fb00 <GameCore::Definition::Moment::GetCollectionIndex() const@plt>
    0x299ac98: mov    ebp,eax
    0x299ac9a: mov    rdi,r15
    0x299ac9d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x299aca2: mov    rdi,r14
    0x299aca5: mov    esi,ebp
    0x299aca7: mov    edx,eax
    0x299aca9: call   1fa6400 <GameCore::Game::History::Manager::GetEraScore(GameCore::MomentTypes, GameCore::PlayerTypes) const@plt>
    0x299acae: mov    DWORD PTR [rsp],eax
    0x299acb1: lea    rsi,[rip+0x59f546]        # 2f3a1fe <typeinfo name for GameCore::Game::Eras::SubscribeToSignals()::$_0+0x61e>
    0x299acb8: lea    rdi,[rsp+0x8]
    0x299acbd: xor    eax,eax
    0x299acbf: mov    edx,DWORD PTR [rsp+0x14]
    0x299acc3: mov    rcx,QWORD PTR [rsp+0x20]
    0x299acc8: mov    r8,QWORD PTR [rsp+0x18]
    0x299accd: mov    r9,r13
    0x299acd0: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x299acd5: mov    rax,QWORD PTR [rbx]
    0x299acd8: mov    rbp,QWORD PTR [rax+0x10]
    0x299acdc: lea    rdi,[rsp+0x8]
    0x299ace1: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x299ace6: mov    rcx,rax
    0x299ace9: xor    eax,eax
    0x299aceb: mov    rdi,rbx
    0x299acee: mov    rsi,rcx
    0x299acf1: call   rbp
    0x299acf3: lea    rdi,[rsp+0x8]
    0x299acf8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x299acfd: add    rsp,0x28
    0x299ad01: pop    rbx
    0x299ad02: pop    r12
    0x299ad04: pop    r13
    0x299ad06: pop    r14
    0x299ad08: pop    r15
    0x299ad0a: pop    rbp
    0x299ad0b: ret
    0x299ad0c: mov    rbx,rax
    0x299ad0f: lea    rdi,[rsp+0x8]
    0x299ad14: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x299ad19: mov    rdi,rbx
    0x299ad1c: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x299ab90);
}

// XP2 pending 0x299e4d0
// XP2 pending 0x299e700
void GameEras::Destruct() {
    /* XP2 assembly
    0x299e4d0: push   rbx
    0x299e4d1: mov    rbx,rdi
    0x299e4d4: mov    rax,QWORD PTR [rip+0x1170ced]        # 3b0f1c8 <vtable for GameCore::Game::Eras+0x45898>
    0x299e4db: add    rax,0x10
    0x299e4df: mov    QWORD PTR [rbx],rax
    0x299e4e2: lea    rdi,[rbx+0x4f8]
    0x299e4e9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x299e4ee: lea    rdi,[rbx+0x4e8]
    0x299e4f5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x299e4fa: lea    rdi,[rbx+0x4d8]
    0x299e501: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x299e506: lea    rdi,[rbx+0x4c8]
    0x299e50d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x299e512: lea    rdi,[rbx+0x4b8]
    0x299e519: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x299e51e: lea    rdi,[rbx+0x4a8]
    0x299e525: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x299e52a: lea    rdi,[rbx+0x498]
    0x299e531: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x299e536: lea    rdi,[rbx+0x488]
    0x299e53d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x299e542: lea    rdi,[rbx+0x478]
    0x299e549: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x299e54e: lea    rdi,[rbx+0x468]
    0x299e555: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x299e55a: lea    rdi,[rbx+0x458]
    0x299e561: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x299e566: lea    rdi,[rbx+0x448]
    0x299e56d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x299e572: lea    rdi,[rbx+0x438]
    0x299e579: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x299e57e: lea    rdi,[rbx+0x428]
    0x299e585: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x299e58a: lea    rdi,[rbx+0x418]
    0x299e591: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x299e596: lea    rdi,[rbx+0x408]
    0x299e59d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x299e5a2: lea    rdi,[rbx+0x3f8]
    0x299e5a9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x299e5ae: lea    rdi,[rbx+0x3e8]
    0x299e5b5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x299e5ba: lea    rdi,[rbx+0x3d8]
    0x299e5c1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x299e5c6: lea    rdi,[rbx+0x3c8]
    0x299e5cd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x299e5d2: lea    rdi,[rbx+0x3b8]
    0x299e5d9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x299e5de: lea    rdi,[rbx+0x3a8]
    0x299e5e5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x299e5ea: lea    rdi,[rbx+0x398]
    0x299e5f1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x299e5f6: lea    rdi,[rbx+0x388]
    0x299e5fd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x299e602: lea    rdi,[rbx+0x378]
    0x299e609: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x299e60e: lea    rdi,[rbx+0x368]
    0x299e615: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x299e61a: lea    rdi,[rbx+0x338]
    0x299e621: call   1f759e0 <FAutoVariable<eastl::vector<GameCore::Game::Eras::PlayerThresholds, eastl::allocator>, GameCore::Game::Eras>::~FAutoVariable()@plt>
    0x299e626: lea    rdi,[rbx+0x308]
    0x299e62d: call   1f759e0 <FAutoVariable<eastl::vector<GameCore::Game::Eras::PlayerThresholds, eastl::allocator>, GameCore::Game::Eras>::~FAutoVariable()@plt>
    0x299e632: lea    rdi,[rbx+0x2d8]
    0x299e639: call   1f53ec0 <FAutoVariable<eastl::vector<GameCore::Game::Eras::PlayerChoices, eastl::allocator>, GameCore::Game::Eras>::~FAutoVariable()@plt>
    0x299e63e: lea    rdi,[rbx+0x2a8]
    0x299e645: call   1eda0c0 <FAutoVariable<eastl::vector<GameCore::Game::Eras::PlayerScores, eastl::allocator>, GameCore::Game::Eras>::~FAutoVariable()@plt>
    0x299e64a: lea    rdi,[rbx+0x278]
    0x299e651: call   1eda0c0 <FAutoVariable<eastl::vector<GameCore::Game::Eras::PlayerScores, eastl::allocator>, GameCore::Game::Eras>::~FAutoVariable()@plt>
    0x299e656: lea    rdi,[rbx+0x248]
    0x299e65d: call   1eda0c0 <FAutoVariable<eastl::vector<GameCore::Game::Eras::PlayerScores, eastl::allocator>, GameCore::Game::Eras>::~FAutoVariable()@plt>
    0x299e662: lea    rdi,[rbx+0x218]
    0x299e669: call   1e38a80 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Game::Eras>::~FAutoVariable()@plt>
    0x299e66e: lea    rdi,[rbx+0x1e8]
    0x299e675: call   1e38a80 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Game::Eras>::~FAutoVariable()@plt>
    0x299e67a: lea    rdi,[rbx+0x1b8]
    0x299e681: call   1e38a80 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Game::Eras>::~FAutoVariable()@plt>
    0x299e686: lea    rdi,[rbx+0x188]
    0x299e68d: call   1e38a80 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Game::Eras>::~FAutoVariable()@plt>
    0x299e692: lea    rdi,[rbx+0x158]
    0x299e699: call   1fa1ac0 <FAutoVariable<eastl::vector<bool, eastl::allocator>, GameCore::Game::Eras>::~FAutoVariable()@plt>
    0x299e69e: lea    rdi,[rbx+0x128]
    0x299e6a5: call   1fa1ac0 <FAutoVariable<eastl::vector<bool, eastl::allocator>, GameCore::Game::Eras>::~FAutoVariable()@plt>
    0x299e6aa: lea    rdi,[rbx+0x110]
    0x299e6b1: call   1f27ad0 <FAutoVariable<bool, GameCore::Game::Eras>::~FAutoVariable()@plt>
    0x299e6b6: lea    rdi,[rbx+0xf8]
    0x299e6bd: call   1f27ad0 <FAutoVariable<bool, GameCore::Game::Eras>::~FAutoVariable()@plt>
    0x299e6c2: lea    rdi,[rbx+0xe0]
    0x299e6c9: call   1e74840 <FAutoVariable<int, GameCore::Game::Eras>::~FAutoVariable()@plt>
    0x299e6ce: lea    rdi,[rbx+0xc8]
    0x299e6d5: call   1e74840 <FAutoVariable<int, GameCore::Game::Eras>::~FAutoVariable()@plt>
    0x299e6da: lea    rdi,[rbx+0xb0]
    0x299e6e1: call   1fb4580 <FAutoVariable<GameCore::EraTypes, GameCore::Game::Eras>::~FAutoVariable()@plt>
    0x299e6e6: lea    rdi,[rbx+0x18]
    0x299e6ea: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x299e6ef: mov    rdi,rbx
    0x299e6f2: pop    rbx
    0x299e6f3: jmp    1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    */
    /* XP2 assembly
    0x299e700: push   rbx
    0x299e701: mov    rbx,rdi
    0x299e704: call   1e46390 <GameCore::Game::Eras::~Eras()@plt>
    0x299e709: mov    rdi,rbx
    0x299e70c: pop    rbx
    0x299e70d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x299e4d0);
}

// XP2 pending 0x29945c0
::xp2::Type<"AutoVariableString"> PlayerChoices::toString() const {
    /* XP2 assembly
    0x29945c0: push   r14
    0x29945c2: push   rbx
    0x29945c3: sub    rsp,0x28
    0x29945c7: mov    r14,rsi
    0x29945ca: mov    rbx,rdi
    0x29945cd: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x29945d2: mov    esi,0x200
    0x29945d7: mov    rdi,rbx
    0x29945da: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x29945df: lea    rsi,[rip+0x46876c]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x29945e6: lea    rdi,[rsp+0x8]
    0x29945eb: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x29945f0: lea    rsi,[rsp+0x8]
    0x29945f5: mov    rdi,rbx
    0x29945f8: call   1f1c8b0 <AutoVariableString::operator=(AutoVariableString const&)@plt>
    0x29945fd: lea    rdi,[rsp+0x8]
    0x2994602: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2994607: lea    rsi,[rip+0x5a5931]        # 2f39f3f <typeinfo name for GameCore::Game::Eras::SubscribeToSignals()::$_0+0x35f>
    0x299460e: mov    rdi,rbx
    0x2994611: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2994616: mov    rdi,rbx
    0x2994619: mov    rsi,r14
    0x299461c: call   1e836e0 <AutoVariableString& AutoVariable::toStringVec<eastl::vector<GameCore::CommemorationTypes, eastl::allocator> >(AutoVariableString&, eastl::vector<GameCore::CommemorationTypes, eastl::allocator> const&)@plt>
    0x2994621: lea    rsi,[rip+0x5a592e]        # 2f39f56 <typeinfo name for GameCore::Game::Eras::SubscribeToSignals()::$_0+0x376>
    0x2994628: mov    rdi,rbx
    0x299462b: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2994630: lea    rsi,[r14+0x20]
    0x2994634: mov    rdi,rbx
    0x2994637: call   1f35ba0 <AutoVariableString& AutoVariable::toStringVec<eastl::vector<int, eastl::allocator> >(AutoVariableString&, eastl::vector<int, eastl::allocator> const&)@plt>
    0x299463c: lea    rsi,[rip+0x5a592b]        # 2f39f6e <typeinfo name for GameCore::Game::Eras::SubscribeToSignals()::$_0+0x38e>
    0x2994643: mov    rdi,rbx
    0x2994646: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x299464b: lea    rsi,[r14+0x40]
    0x299464f: mov    rdi,rbx
    0x2994652: call   1e836e0 <AutoVariableString& AutoVariable::toStringVec<eastl::vector<GameCore::CommemorationTypes, eastl::allocator> >(AutoVariableString&, eastl::vector<GameCore::CommemorationTypes, eastl::allocator> const&)@plt>
    0x2994657: mov    edx,DWORD PTR [r14+0x60]
    0x299465b: lea    rsi,[rip+0x5a5927]        # 2f39f89 <typeinfo name for GameCore::Game::Eras::SubscribeToSignals()::$_0+0x3a9>
    0x2994662: xor    eax,eax
    0x2994664: mov    rdi,rbx
    0x2994667: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x299466c: mov    rax,rbx
    0x299466f: add    rsp,0x28
    0x2994673: pop    rbx
    0x2994674: pop    r14
    0x2994676: ret
    0x2994677: mov    r14,rax
    0x299467a: lea    rdi,[rsp+0x8]
    0x299467f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2994684: jmp    299468b
    0x2994686: jmp    2994688
    0x2994688: mov    r14,rax
    0x299468b: mov    rdi,rbx
    0x299468e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2994693: mov    rdi,r14
    0x2994696: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x29945c0);
}

// XP2 pending 0x299def0
PlayerChoices & PlayerChoices::Assign(const PlayerChoices &) {
    /* XP2 assembly
    0x299def0: push   r14
    0x299def2: push   rbx
    0x299def3: push   rax
    0x299def4: mov    r14,rsi
    0x299def7: mov    rbx,rdi
    0x299defa: call   1ef39d0 <eastl::vector<GameCore::CommemorationTypes, eastl::allocator>::operator=(eastl::vector<GameCore::CommemorationTypes, eastl::allocator> const&)@plt>
    0x299deff: lea    rdi,[rbx+0x20]
    0x299df03: lea    rsi,[r14+0x20]
    0x299df07: call   1ea69b0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator> const&)@plt>
    0x299df0c: lea    rdi,[rbx+0x40]
    0x299df10: lea    rsi,[r14+0x40]
    0x299df14: call   1ef39d0 <eastl::vector<GameCore::CommemorationTypes, eastl::allocator>::operator=(eastl::vector<GameCore::CommemorationTypes, eastl::allocator> const&)@plt>
    0x299df19: mov    eax,DWORD PTR [r14+0x60]
    0x299df1d: mov    DWORD PTR [rbx+0x60],eax
    0x299df20: mov    rax,rbx
    0x299df23: add    rsp,0x8
    0x299df27: pop    rbx
    0x299df28: pop    r14
    0x299df2a: ret
    */
    ::xp2::unimplemented(0x299def0);
}

// XP2 pending 0x299df30
void PlayerChoices::Destruct() {
    /* XP2 assembly
    0x299df30: push   rbx
    0x299df31: mov    rbx,rdi
    0x299df34: lea    rdi,[rbx+0x40]
    0x299df38: call   1e87fd0 <eastl::vector<GameCore::CommemorationTypes, eastl::allocator>::~vector()@plt>
    0x299df3d: lea    rdi,[rbx+0x20]
    0x299df41: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x299df46: mov    rdi,rbx
    0x299df49: pop    rbx
    0x299df4a: jmp    1e87fd0 <eastl::vector<GameCore::CommemorationTypes, eastl::allocator>::~vector()@plt>
    */
    ::xp2::unimplemented(0x299df30);
}

// XP2 pending 0x299f730
PlayerChoices & PlayerChoices::Assign(PlayerChoices &&) {
    /* XP2 assembly
    0x299f730: push   r14
    0x299f732: push   rbx
    0x299f733: push   rax
    0x299f734: mov    r14,rsi
    0x299f737: mov    rbx,rdi
    0x299f73a: call   1f3b900 <eastl::vector<GameCore::CommemorationTypes, eastl::allocator>::operator=(eastl::vector<GameCore::CommemorationTypes, eastl::allocator>&&)@plt>
    0x299f73f: lea    rdi,[rbx+0x20]
    0x299f743: lea    rsi,[r14+0x20]
    0x299f747: call   1e57ce0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator>&&)@plt>
    0x299f74c: lea    rdi,[rbx+0x40]
    0x299f750: lea    rsi,[r14+0x40]
    0x299f754: call   1f3b900 <eastl::vector<GameCore::CommemorationTypes, eastl::allocator>::operator=(eastl::vector<GameCore::CommemorationTypes, eastl::allocator>&&)@plt>
    0x299f759: mov    eax,DWORD PTR [r14+0x60]
    0x299f75d: mov    DWORD PTR [rbx+0x60],eax
    0x299f760: mov    rax,rbx
    0x299f763: add    rsp,0x8
    0x299f767: pop    rbx
    0x299f768: pop    r14
    0x299f76a: ret
    */
    ::xp2::unimplemented(0x299f730);
}

// XP2 pending 0x2994290
String::Basic GameEras::PlayerScores::GetLogString() const {
    /* XP2 assembly
    0x2994290: push   rbp
    0x2994291: push   r15
    0x2994293: push   r14
    0x2994295: push   r13
    0x2994297: push   r12
    0x2994299: push   rbx
    0x299429a: sub    rsp,0x18
    0x299429e: mov    r12,rsi
    0x29942a1: mov    r14,rdi
    0x29942a4: mov    rdi,r12
    0x29942a7: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x29942ac: cmp    eax,0x16
    0x29942af: jne    299436d
    0x29942b5: lea    rbx,[rip+0x468a96]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x29942bc: lea    rdi,[rsp+0x10]
    0x29942c1: mov    rsi,rbx
    0x29942c4: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x29942c9: lea    rdi,[rsp+0x8]
    0x29942ce: mov    rsi,rbx
    0x29942d1: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x29942d6: lea    r15,[rip+0x5a2916]        # 2f36bf3 <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x3b3>
    0x29942dd: lea    rbx,[rsp+0x8]
    0x29942e2: lea    r13,[rsp+0x10]
    0x29942e7: xor    ebp,ebp
    0x29942e9: nop    DWORD PTR [rax+0x0]
    0x29942f0: mov    rdi,r12
    0x29942f3: mov    esi,ebp
    0x29942f5: call   1ec5cc0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int) const@plt>
    0x29942fa: mov    edx,DWORD PTR [rax]
    0x29942fc: xor    eax,eax
    0x29942fe: mov    rdi,rbx
    0x2994301: mov    rsi,r15
    0x2994304: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2994309: mov    rdi,r13
    0x299430c: mov    rsi,rbx
    0x299430f: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2994314: add    ebp,0x1
    0x2994317: cmp    ebp,0x16
    0x299431a: jb     29942f0
    0x299431c: mov    rdi,r12
    0x299431f: call   1ee2fc0 <GameCore::Game::Eras::PlayerScores::GetTotalScore() const@plt>
    0x2994324: mov    ecx,eax
    0x2994326: lea    rsi,[rip+0x5a026f]        # 2f3459c <typeinfo name for GameCore::Emergency::Manager::CheckNewReligiousGoal(GameCore::Definition::EmergencyAlliance const* const&, unsigned int)::$_48+0x2dc>
    0x299432d: lea    rdi,[rsp+0x8]
    0x2994332: xor    eax,eax
    0x2994334: mov    edx,ecx
    0x2994336: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x299433b: lea    rdi,[rsp+0x10]
    0x2994340: lea    rsi,[rsp+0x8]
    0x2994345: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x299434a: lea    rsi,[rsp+0x10]
    0x299434f: mov    rdi,r14
    0x2994352: call   1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2994357: lea    rdi,[rsp+0x8]
    0x299435c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2994361: lea    rdi,[rsp+0x10]
    0x2994366: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x299436b: jmp    299437c
    0x299436d: lea    rsi,[rip+0x4689de]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2994374: mov    rdi,r14
    0x2994377: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x299437c: mov    rax,r14
    0x299437f: add    rsp,0x18
    0x2994383: pop    rbx
    0x2994384: pop    r12
    0x2994386: pop    r13
    0x2994388: pop    r14
    0x299438a: pop    r15
    0x299438c: pop    rbp
    0x299438d: ret
    0x299438e: jmp    2994395
    0x2994390: mov    rbx,rax
    0x2994393: jmp    29943a2
    0x2994395: mov    rbx,rax
    0x2994398: lea    rdi,[rsp+0x8]
    0x299439d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x29943a2: lea    rdi,[rsp+0x10]
    0x29943a7: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x29943ac: mov    rdi,rbx
    0x29943af: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2994290);
}

// XP2 pending 0x29943c0
::xp2::Type<"AutoVariableString"> GameEras::PlayerScores::toString() const {
    /* XP2 assembly
    0x29943c0: push   rbp
    0x29943c1: push   r15
    0x29943c3: push   r14
    0x29943c5: push   r13
    0x29943c7: push   r12
    0x29943c9: push   rbx
    0x29943ca: sub    rsp,0x78
    0x29943ce: mov    rbx,rsi
    0x29943d1: mov    r14,rdi
    0x29943d4: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x29943d9: mov    esi,0x200
    0x29943de: mov    rdi,r14
    0x29943e1: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x29943e6: lea    rsi,[rip+0x468965]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x29943ed: lea    rdi,[rsp+0x58]
    0x29943f2: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x29943f7: lea    rsi,[rsp+0x58]
    0x29943fc: mov    rdi,r14
    0x29943ff: call   1f1c8b0 <AutoVariableString::operator=(AutoVariableString const&)@plt>
    0x2994404: lea    rdi,[rsp+0x58]
    0x2994409: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x299440e: lea    rsi,[rip+0x5a57fc]        # 2f39c11 <typeinfo name for GameCore::Game::Eras::SubscribeToSignals()::$_0+0x31>
    0x2994415: mov    rdi,r14
    0x2994418: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x299441d: mov    rdi,r14
    0x2994420: mov    rsi,rbx
    0x2994423: call   1f35ba0 <AutoVariableString& AutoVariable::toStringVec<eastl::vector<int, eastl::allocator> >(AutoVariableString&, eastl::vector<int, eastl::allocator> const&)@plt>
    0x2994428: mov    edx,DWORD PTR [rbx+0x30]
    0x299442b: mov    ecx,DWORD PTR [rbx+0x20]
    0x299442e: mov    r8d,DWORD PTR [rbx+0x24]
    0x2994432: mov    r9d,DWORD PTR [rbx+0x28]
    0x2994436: mov    eax,DWORD PTR [rbx+0x2c]
    0x2994439: mov    QWORD PTR [rsp+0x50],rax
    0x299443e: mov    eax,DWORD PTR [rbx+0x34]
    0x2994441: mov    QWORD PTR [rsp+0x48],rax
    0x2994446: mov    eax,DWORD PTR [rbx+0x38]
    0x2994449: mov    QWORD PTR [rsp+0x40],rax
    0x299444e: mov    eax,DWORD PTR [rbx+0x3c]
    0x2994451: mov    QWORD PTR [rsp+0x38],rax
    0x2994456: mov    eax,DWORD PTR [rbx+0x40]
    0x2994459: mov    QWORD PTR [rsp+0x30],rax
    0x299445e: mov    eax,DWORD PTR [rbx+0x44]
    0x2994461: mov    QWORD PTR [rsp+0x28],rax
    0x2994466: mov    eax,DWORD PTR [rbx+0x48]
    0x2994469: mov    QWORD PTR [rsp+0x20],rax
    0x299446e: mov    eax,DWORD PTR [rbx+0x4c]
    0x2994471: mov    QWORD PTR [rsp+0x18],rax
    0x2994476: mov    eax,DWORD PTR [rbx+0x50]
    0x2994479: mov    QWORD PTR [rsp+0x10],rax
    0x299447e: mov    eax,DWORD PTR [rbx+0x54]
    0x2994481: mov    QWORD PTR [rsp+0x8],rax
    0x2994486: mov    r13d,DWORD PTR [rbx+0x58]
    0x299448a: mov    ebp,DWORD PTR [rbx+0x5c]
    0x299448d: mov    r10d,DWORD PTR [rbx+0x60]
    0x2994491: mov    r11d,DWORD PTR [rbx+0x64]
    0x2994495: mov    r15d,DWORD PTR [rbx+0x68]
    0x2994499: mov    r12d,DWORD PTR [rbx+0x6c]
    0x299449d: mov    ebx,DWORD PTR [rbx+0x70]
    0x29944a0: sub    rsp,0x8
    0x29944a4: lea    rsi,[rip+0x5a5774]        # 2f39c1f <typeinfo name for GameCore::Game::Eras::SubscribeToSignals()::$_0+0x3f>
    0x29944ab: mov    eax,0x0
    0x29944b0: mov    rdi,r14
    0x29944b3: push   rbx
    0x29944b4: push   r12
    0x29944b6: push   r15
    0x29944b8: push   r11
    0x29944ba: push   r10
    0x29944bc: push   rbp
    0x29944bd: push   r13
    0x29944bf: push   QWORD PTR [rsp+0x48]
    0x29944c3: push   QWORD PTR [rsp+0x58]
    0x29944c7: push   QWORD PTR [rsp+0x68]
    0x29944cb: push   QWORD PTR [rsp+0x78]
    0x29944cf: push   QWORD PTR [rsp+0x88]
    0x29944d6: push   QWORD PTR [rsp+0x98]
    0x29944dd: push   QWORD PTR [rsp+0xa8]
    0x29944e4: push   QWORD PTR [rsp+0xb8]
    0x29944eb: push   QWORD PTR [rsp+0xc8]
    0x29944f2: push   QWORD PTR [rsp+0xd8]
    0x29944f9: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x29944fe: add    rsp,0x90
    0x2994505: mov    rax,r14
    0x2994508: add    rsp,0x78
    0x299450c: pop    rbx
    0x299450d: pop    r12
    0x299450f: pop    r13
    0x2994511: pop    r14
    0x2994513: pop    r15
    0x2994515: pop    rbp
    0x2994516: ret
    0x2994517: mov    rbx,rax
    0x299451a: lea    rdi,[rsp+0x58]
    0x299451f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2994524: jmp    299452b
    0x2994526: jmp    2994528
    0x2994528: mov    rbx,rax
    0x299452b: mov    rdi,r14
    0x299452e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2994533: mov    rdi,rbx
    0x2994536: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x29943c0);
}

// XP2 pending 0x299e170
GameEras::PlayerScores::~PlayerScores() {
    /* XP2 assembly
    0x299e170: jmp    1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    */
    ::xp2::unimplemented(0x299e170);
}

// XP2 pending 0x2994840
::xp2::Type<"AutoVariableString"> PlayerThresholds::toString() const {
    /* XP2 assembly
    0x2994840: push   r14
    0x2994842: push   rbx
    0x2994843: push   rax
    0x2994844: mov    r14,rsi
    0x2994847: mov    rbx,rdi
    0x299484a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x299484f: mov    esi,0x80
    0x2994854: mov    rdi,rbx
    0x2994857: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x299485c: mov    edx,DWORD PTR [r14]
    0x299485f: mov    ecx,DWORD PTR [r14+0x4]
    0x2994863: lea    rsi,[rip+0x5a5740]        # 2f39faa <typeinfo name for GameCore::Game::Eras::SubscribeToSignals()::$_0+0x3ca>
    0x299486a: xor    eax,eax
    0x299486c: mov    rdi,rbx
    0x299486f: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2994874: lea    rsi,[rip+0x5a5768]        # 2f39fe3 <typeinfo name for GameCore::Game::Eras::SubscribeToSignals()::$_0+0x403>
    0x299487b: mov    rdi,rbx
    0x299487e: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2994883: add    r14,0x10
    0x2994887: mov    rdi,rbx
    0x299488a: mov    rsi,r14
    0x299488d: call   1f35ba0 <AutoVariableString& AutoVariable::toStringVec<eastl::vector<int, eastl::allocator> >(AutoVariableString&, eastl::vector<int, eastl::allocator> const&)@plt>
    0x2994892: mov    rax,rbx
    0x2994895: add    rsp,0x8
    0x2994899: pop    rbx
    0x299489a: pop    r14
    0x299489c: ret
    0x299489d: mov    r14,rax
    0x29948a0: mov    rdi,rbx
    0x29948a3: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x29948a8: mov    rdi,r14
    0x29948ab: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2994840);
}

// XP2 pending 0x299e250
void PlayerThresholds::Destruct() {
    /* XP2 assembly
    0x299e250: add    rdi,0x10
    0x299e254: jmp    1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    */
    ::xp2::unimplemented(0x299e250);
}

// XP2 pending 0x29a0430
PlayerThresholds & PlayerThresholds::Assign(const PlayerThresholds &) {
    /* XP2 assembly
    0x29a0430: push   rbx
    0x29a0431: mov    rbx,rdi
    0x29a0434: mov    eax,DWORD PTR [rsi+0x8]
    0x29a0437: mov    DWORD PTR [rbx+0x8],eax
    0x29a043a: mov    rax,QWORD PTR [rsi]
    0x29a043d: mov    QWORD PTR [rbx],rax
    0x29a0440: lea    rdi,[rbx+0x10]
    0x29a0444: add    rsi,0x10
    0x29a0448: call   1ea69b0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator> const&)@plt>
    0x29a044d: mov    rax,rbx
    0x29a0450: pop    rbx
    0x29a0451: ret
    */
    ::xp2::unimplemented(0x29a0430);
}

// XP2 pending 0x29a0550
void PlayerThresholds::Construct(const PlayerThresholds &) {
    /* XP2 assembly
    0x29a0550: mov    eax,DWORD PTR [rsi+0x8]
    0x29a0553: mov    DWORD PTR [rdi+0x8],eax
    0x29a0556: mov    rax,QWORD PTR [rsi]
    0x29a0559: mov    QWORD PTR [rdi],rax
    0x29a055c: add    rdi,0x10
    0x29a0560: add    rsi,0x10
    0x29a0564: jmp    1ed5530 <eastl::vector<int, eastl::allocator>::vector(eastl::vector<int, eastl::allocator> const&)@plt>
    */
    ::xp2::unimplemented(0x29a0550);
}

// XP2 pending 0x29a0850
void PlayerThresholds::Construct(PlayerThresholds &&) {
    /* XP2 assembly
    0x29a0850: mov    eax,DWORD PTR [rsi+0x8]
    0x29a0853: mov    DWORD PTR [rdi+0x8],eax
    0x29a0856: mov    rax,QWORD PTR [rsi]
    0x29a0859: mov    QWORD PTR [rdi],rax
    0x29a085c: add    rdi,0x10
    0x29a0860: add    rsi,0x10
    0x29a0864: jmp    1e87820 <eastl::vector<int, eastl::allocator>::vector(eastl::vector<int, eastl::allocator>&&)@plt>
    */
    ::xp2::unimplemented(0x29a0850);
}

// XP2 pending 0x29a09a0
PlayerThresholds & PlayerThresholds::Assign(PlayerThresholds &&) {
    /* XP2 assembly
    0x29a09a0: push   rbx
    0x29a09a1: mov    rbx,rdi
    0x29a09a4: mov    eax,DWORD PTR [rsi+0x8]
    0x29a09a7: mov    DWORD PTR [rbx+0x8],eax
    0x29a09aa: mov    rax,QWORD PTR [rsi]
    0x29a09ad: mov    QWORD PTR [rbx],rax
    0x29a09b0: lea    rdi,[rbx+0x10]
    0x29a09b4: add    rsi,0x10
    0x29a09b8: call   1e57ce0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator>&&)@plt>
    0x29a09bd: mov    rax,rbx
    0x29a09c0: pop    rbx
    0x29a09c1: ret
    */
    ::xp2::unimplemented(0x29a09a0);
}

} // namespace c6::eras

namespace c6::eras {

// XP2 pending 0x2aee600
void PlayerEras::Destruct() {
    /* XP2 assembly
    0x2aee600: push   r14
    0x2aee602: push   rbx
    0x2aee603: push   rax
    0x2aee604: mov    rbx,rdi
    0x2aee607: call   1e4c530 <GameCore::Player::Eras::Uninitialize()@plt>
    0x2aee60c: lea    rdi,[rbx+0xb8]
    0x2aee613: call   1fb6810 <FAutoVariable<GameCore::EraTypes, GameCore::Player::Eras>::~FAutoVariable()@plt>
    0x2aee618: lea    rdi,[rbx+0xa0]
    0x2aee61f: call   1fb6810 <FAutoVariable<GameCore::EraTypes, GameCore::Player::Eras>::~FAutoVariable()@plt>
    0x2aee624: lea    rdi,[rbx+0x98]
    0x2aee62b: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2aee630: mov    rdi,rbx
    0x2aee633: add    rsp,0x8
    0x2aee637: pop    rbx
    0x2aee638: pop    r14
    0x2aee63a: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2aee63f: mov    r14,rax
    0x2aee642: lea    rdi,[rbx+0xb8]
    0x2aee649: call   1fb6810 <FAutoVariable<GameCore::EraTypes, GameCore::Player::Eras>::~FAutoVariable()@plt>
    0x2aee64e: lea    rdi,[rbx+0xa0]
    0x2aee655: call   1fb6810 <FAutoVariable<GameCore::EraTypes, GameCore::Player::Eras>::~FAutoVariable()@plt>
    0x2aee65a: lea    rdi,[rbx+0x98]
    0x2aee661: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2aee666: mov    rdi,rbx
    0x2aee669: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2aee66e: mov    rdi,r14
    0x2aee671: call   1fcd1f0 <__clang_call_terminate>
    */
    ::xp2::unimplemented(0x2aee600);
}

} // namespace c6::eras

namespace c6::eras {

// XP2 pending 0x23a5e20
const char * AdjustPlayerEraScorePerAerodromeBuildingConstructed::GetTypeName() {
    /* XP2 assembly
    0x23a5e20: lea    rax,[rip+0xaf8762]        # 2e9e589 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8e59>
    0x23a5e27: ret
    */
    ::xp2::unimplemented(0x23a5e20);
}

// XP2 pending 0x23a5e30
void AdjustPlayerEraScorePerAerodromeBuildingConstructed::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a5e30: ret
    */
    ::xp2::unimplemented(0x23a5e30);
}

// XP2 pending 0x2435ff0
void AdjustPlayerEraScorePerAerodromeBuildingConstructed::Destruct() {
    /* XP2 assembly
    0x2435ff0: push   rbx
    0x2435ff1: mov    rbx,rdi
    0x2435ff4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435ff9: mov    rdi,rbx
    0x2435ffc: pop    rbx
    0x2435ffd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2435ff0);
}

// XP2 pending 0x2587030
void AdjustPlayerEraScorePerAerodromeBuildingConstructed::Construct() {
    /* XP2 assembly
    0x2587030: push   rbx
    0x2587031: mov    rbx,rdi
    0x2587034: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2587039: mov    rax,QWORD PTR [rip+0x15947c8]        # 3b1b808 <vtable for GameEffects::Effects::AdjustPlayerEraScorePerAerodromeBuildingConstructed+0xc9610>
    0x2587040: add    rax,0x10
    0x2587044: mov    QWORD PTR [rbx],rax
    0x2587047: pop    rbx
    0x2587048: ret
    */
    ::xp2::unimplemented(0x2587030);
}

} // namespace c6::eras

namespace c6::eras {

// XP2 pending 0x23a5f50
const char * AdjustPlayerEraScorePerArmyKilled::GetTypeName() {
    /* XP2 assembly
    0x23a5f50: lea    rax,[rip+0xaf8674]        # 2e9e5cb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8e9b>
    0x23a5f57: ret
    */
    ::xp2::unimplemented(0x23a5f50);
}

// XP2 pending 0x23a5f60
void AdjustPlayerEraScorePerArmyKilled::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a5f60: ret
    */
    ::xp2::unimplemented(0x23a5f60);
}

// XP2 pending 0x2436010
void AdjustPlayerEraScorePerArmyKilled::Destruct() {
    /* XP2 assembly
    0x2436010: push   rbx
    0x2436011: mov    rbx,rdi
    0x2436014: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436019: mov    rdi,rbx
    0x243601c: pop    rbx
    0x243601d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2436010);
}

// XP2 pending 0x2587590
void AdjustPlayerEraScorePerArmyKilled::Construct() {
    /* XP2 assembly
    0x2587590: push   rbx
    0x2587591: mov    rbx,rdi
    0x2587594: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2587599: mov    rax,QWORD PTR [rip+0x158fe38]        # 3b173d8 <vtable for GameEffects::Effects::AdjustPlayerEraScorePerArmyKilled+0xc5140>
    0x25875a0: add    rax,0x10
    0x25875a4: mov    QWORD PTR [rbx],rax
    0x25875a7: pop    rbx
    0x25875a8: ret
    */
    ::xp2::unimplemented(0x2587590);
}

} // namespace c6::eras

namespace c6::eras {

// XP2 pending 0x23a6080
const char * AdjustPlayerEraScorePerArtifactExtracted::GetTypeName() {
    /* XP2 assembly
    0x23a6080: lea    rax,[rip+0xaf8573]        # 2e9e5fa <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8eca>
    0x23a6087: ret
    */
    ::xp2::unimplemented(0x23a6080);
}

// XP2 pending 0x23a6090
void AdjustPlayerEraScorePerArtifactExtracted::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a6090: ret
    */
    ::xp2::unimplemented(0x23a6090);
}

// XP2 pending 0x2436030
void AdjustPlayerEraScorePerArtifactExtracted::Destruct() {
    /* XP2 assembly
    0x2436030: push   rbx
    0x2436031: mov    rbx,rdi
    0x2436034: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436039: mov    rdi,rbx
    0x243603c: pop    rbx
    0x243603d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2436030);
}

// XP2 pending 0x2587af0
void AdjustPlayerEraScorePerArtifactExtracted::Construct() {
    /* XP2 assembly
    0x2587af0: push   rbx
    0x2587af1: mov    rbx,rdi
    0x2587af4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2587af9: mov    rax,QWORD PTR [rip+0x1591018]        # 3b18b18 <vtable for GameEffects::Effects::AdjustPlayerEraScorePerArtifactExtracted+0xc67e0>
    0x2587b00: add    rax,0x10
    0x2587b04: mov    QWORD PTR [rbx],rax
    0x2587b07: pop    rbx
    0x2587b08: ret
    */
    ::xp2::unimplemented(0x2587af0);
}

} // namespace c6::eras

namespace c6::eras {

// XP2 pending 0x23a61b0
const char * AdjustPlayerEraScorePerCityReligionConversion::GetTypeName() {
    /* XP2 assembly
    0x23a61b0: lea    rax,[rip+0xaf8479]        # 2e9e630 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8f00>
    0x23a61b7: ret
    */
    ::xp2::unimplemented(0x23a61b0);
}

// XP2 pending 0x23a61c0
void AdjustPlayerEraScorePerCityReligionConversion::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a61c0: ret
    */
    ::xp2::unimplemented(0x23a61c0);
}

// XP2 pending 0x2436050
void AdjustPlayerEraScorePerCityReligionConversion::Destruct() {
    /* XP2 assembly
    0x2436050: push   rbx
    0x2436051: mov    rbx,rdi
    0x2436054: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436059: mov    rdi,rbx
    0x243605c: pop    rbx
    0x243605d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2436050);
}

// XP2 pending 0x2588050
void AdjustPlayerEraScorePerCityReligionConversion::Construct() {
    /* XP2 assembly
    0x2588050: push   rbx
    0x2588051: mov    rbx,rdi
    0x2588054: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2588059: mov    rax,QWORD PTR [rip+0x1594748]        # 3b1c7a8 <vtable for GameEffects::Effects::AdjustPlayerEraScorePerCityReligionConversion+0xca3d0>
    0x2588060: add    rax,0x10
    0x2588064: mov    QWORD PTR [rbx],rax
    0x2588067: pop    rbx
    0x2588068: ret
    */
    ::xp2::unimplemented(0x2588050);
}

} // namespace c6::eras

namespace c6::eras {

// XP2 pending 0x23a62e0
const char * AdjustPlayerEraScorePerCivicBoost::GetTypeName() {
    /* XP2 assembly
    0x23a62e0: lea    rax,[rip+0xa6c28d]        # 2e12574 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xac4>
    0x23a62e7: ret
    */
    ::xp2::unimplemented(0x23a62e0);
}

// XP2 pending 0x23a62f0
void AdjustPlayerEraScorePerCivicBoost::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a62f0: ret
    */
    ::xp2::unimplemented(0x23a62f0);
}

// XP2 pending 0x2436070
void AdjustPlayerEraScorePerCivicBoost::Destruct() {
    /* XP2 assembly
    0x2436070: push   rbx
    0x2436071: mov    rbx,rdi
    0x2436074: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436079: mov    rdi,rbx
    0x243607c: pop    rbx
    0x243607d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2436070);
}

// XP2 pending 0x25885b0
void AdjustPlayerEraScorePerCivicBoost::Construct() {
    /* XP2 assembly
    0x25885b0: push   rbx
    0x25885b1: mov    rbx,rdi
    0x25885b4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25885b9: mov    rax,QWORD PTR [rip+0x1586288]        # 3b0e848 <vtable for GameEffects::Effects::AdjustPlayerEraScorePerCivicBoost+0xbc3d0>
    0x25885c0: add    rax,0x10
    0x25885c4: mov    QWORD PTR [rbx],rax
    0x25885c7: pop    rbx
    0x25885c8: ret
    */
    ::xp2::unimplemented(0x25885b0);
}

} // namespace c6::eras

namespace c6::eras {

// XP2 pending 0x23a6410
const char * AdjustPlayerEraScorePerContinentDiscovered::GetTypeName() {
    /* XP2 assembly
    0x23a6410: lea    rax,[rip+0xaf8255]        # 2e9e66c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8f3c>
    0x23a6417: ret
    */
    ::xp2::unimplemented(0x23a6410);
}

// XP2 pending 0x23a6420
void AdjustPlayerEraScorePerContinentDiscovered::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a6420: ret
    */
    ::xp2::unimplemented(0x23a6420);
}

// XP2 pending 0x2436090
void AdjustPlayerEraScorePerContinentDiscovered::Destruct() {
    /* XP2 assembly
    0x2436090: push   rbx
    0x2436091: mov    rbx,rdi
    0x2436094: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436099: mov    rdi,rbx
    0x243609c: pop    rbx
    0x243609d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2436090);
}

// XP2 pending 0x2588b10
void AdjustPlayerEraScorePerContinentDiscovered::Construct() {
    /* XP2 assembly
    0x2588b10: push   rbx
    0x2588b11: mov    rbx,rdi
    0x2588b14: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2588b19: mov    rax,QWORD PTR [rip+0x158b8b8]        # 3b143d8 <vtable for GameEffects::Effects::AdjustPlayerEraScorePerContinentDiscovered+0xc1ec0>
    0x2588b20: add    rax,0x10
    0x2588b24: mov    QWORD PTR [rbx],rax
    0x2588b27: pop    rbx
    0x2588b28: ret
    */
    ::xp2::unimplemented(0x2588b10);
}

} // namespace c6::eras

namespace c6::eras {

// XP2 pending 0x23a6540
const char * AdjustPlayerEraScorePerCorpsKilled::GetTypeName() {
    /* XP2 assembly
    0x23a6540: lea    rax,[rip+0xaf815d]        # 2e9e6a4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8f74>
    0x23a6547: ret
    */
    ::xp2::unimplemented(0x23a6540);
}

// XP2 pending 0x23a6550
void AdjustPlayerEraScorePerCorpsKilled::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a6550: ret
    */
    ::xp2::unimplemented(0x23a6550);
}

// XP2 pending 0x24360b0
void AdjustPlayerEraScorePerCorpsKilled::Destruct() {
    /* XP2 assembly
    0x24360b0: push   rbx
    0x24360b1: mov    rbx,rdi
    0x24360b4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24360b9: mov    rdi,rbx
    0x24360bc: pop    rbx
    0x24360bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x24360b0);
}

// XP2 pending 0x2589070
void AdjustPlayerEraScorePerCorpsKilled::Construct() {
    /* XP2 assembly
    0x2589070: push   rbx
    0x2589071: mov    rbx,rdi
    0x2589074: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2589079: mov    rax,QWORD PTR [rip+0x158d298]        # 3b16318 <vtable for GameEffects::Effects::AdjustPlayerEraScorePerCorpsKilled+0xc3d60>
    0x2589080: add    rax,0x10
    0x2589084: mov    QWORD PTR [rbx],rax
    0x2589087: pop    rbx
    0x2589088: ret
    */
    ::xp2::unimplemented(0x2589070);
}

} // namespace c6::eras

namespace c6::eras {

// XP2 pending 0x23a6670
const char * AdjustPlayerEraScorePerCultureBuildingConstructed::GetTypeName() {
    /* XP2 assembly
    0x23a6670: lea    rax,[rip+0xaf805d]        # 2e9e6d4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8fa4>
    0x23a6677: ret
    */
    ::xp2::unimplemented(0x23a6670);
}

// XP2 pending 0x23a6680
void AdjustPlayerEraScorePerCultureBuildingConstructed::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a6680: ret
    */
    ::xp2::unimplemented(0x23a6680);
}

// XP2 pending 0x24360d0
void AdjustPlayerEraScorePerCultureBuildingConstructed::Destruct() {
    /* XP2 assembly
    0x24360d0: push   rbx
    0x24360d1: mov    rbx,rdi
    0x24360d4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24360d9: mov    rdi,rbx
    0x24360dc: pop    rbx
    0x24360dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x24360d0);
}

// XP2 pending 0x25895d0
void AdjustPlayerEraScorePerCultureBuildingConstructed::Construct() {
    /* XP2 assembly
    0x25895d0: push   rbx
    0x25895d1: mov    rbx,rdi
    0x25895d4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25895d9: mov    rax,QWORD PTR [rip+0x157d650]        # 3b06c30 <vtable for GameEffects::Effects::AdjustPlayerEraScorePerCultureBuildingConstructed+0xb45d8>
    0x25895e0: add    rax,0x10
    0x25895e4: mov    QWORD PTR [rbx],rax
    0x25895e7: pop    rbx
    0x25895e8: ret
    */
    ::xp2::unimplemented(0x25895d0);
}

} // namespace c6::eras

namespace c6::eras {

// XP2 pending 0x23a67a0
const char * AdjustPlayerEraScorePerCurrentCivic::GetTypeName() {
    /* XP2 assembly
    0x23a67a0: lea    rax,[rip+0xaf7f6d]        # 2e9e714 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8fe4>
    0x23a67a7: ret
    */
    ::xp2::unimplemented(0x23a67a0);
}

// XP2 pending 0x23a67b0
void AdjustPlayerEraScorePerCurrentCivic::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a67b0: ret
    */
    ::xp2::unimplemented(0x23a67b0);
}

// XP2 pending 0x24360f0
void AdjustPlayerEraScorePerCurrentCivic::Destruct() {
    /* XP2 assembly
    0x24360f0: push   rbx
    0x24360f1: mov    rbx,rdi
    0x24360f4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24360f9: mov    rdi,rbx
    0x24360fc: pop    rbx
    0x24360fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x24360f0);
}

// XP2 pending 0x2589b30
void AdjustPlayerEraScorePerCurrentCivic::Construct() {
    /* XP2 assembly
    0x2589b30: push   rbx
    0x2589b31: mov    rbx,rdi
    0x2589b34: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2589b39: mov    rax,QWORD PTR [rip+0x1589818]        # 3b13358 <vtable for GameEffects::Effects::AdjustPlayerEraScorePerCurrentCivic+0xc0c60>
    0x2589b40: add    rax,0x10
    0x2589b44: mov    QWORD PTR [rbx],rax
    0x2589b47: pop    rbx
    0x2589b48: ret
    */
    ::xp2::unimplemented(0x2589b30);
}

} // namespace c6::eras

namespace c6::eras {

// XP2 pending 0x23a68d0
const char * AdjustPlayerEraScorePerCurrentTech::GetTypeName() {
    /* XP2 assembly
    0x23a68d0: lea    rax,[rip+0xaf7e6e]        # 2e9e745 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9015>
    0x23a68d7: ret
    */
    ::xp2::unimplemented(0x23a68d0);
}

// XP2 pending 0x23a68e0
void AdjustPlayerEraScorePerCurrentTech::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a68e0: ret
    */
    ::xp2::unimplemented(0x23a68e0);
}

// XP2 pending 0x2436110
void AdjustPlayerEraScorePerCurrentTech::Destruct() {
    /* XP2 assembly
    0x2436110: push   rbx
    0x2436111: mov    rbx,rdi
    0x2436114: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436119: mov    rdi,rbx
    0x243611c: pop    rbx
    0x243611d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2436110);
}

// XP2 pending 0x258a090
void AdjustPlayerEraScorePerCurrentTech::Construct() {
    /* XP2 assembly
    0x258a090: push   rbx
    0x258a091: mov    rbx,rdi
    0x258a094: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x258a099: mov    rax,QWORD PTR [rip+0x1592428]        # 3b1c4c8 <vtable for GameEffects::Effects::AdjustPlayerEraScorePerCurrentTech+0xc9d30>
    0x258a0a0: add    rax,0x10
    0x258a0a4: mov    QWORD PTR [rbx],rax
    0x258a0a7: pop    rbx
    0x258a0a8: ret
    */
    ::xp2::unimplemented(0x258a090);
}

} // namespace c6::eras

namespace c6::eras {

// XP2 pending 0x23a6a00
const char * AdjustPlayerEraScorePerDistrictConstructed::GetTypeName() {
    /* XP2 assembly
    0x23a6a00: lea    rax,[rip+0xaf7d6e]        # 2e9e775 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9045>
    0x23a6a07: ret
    */
    ::xp2::unimplemented(0x23a6a00);
}

// XP2 pending 0x23a6a10
void AdjustPlayerEraScorePerDistrictConstructed::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a6a10: ret
    */
    ::xp2::unimplemented(0x23a6a10);
}

// XP2 pending 0x2436130
void AdjustPlayerEraScorePerDistrictConstructed::Destruct() {
    /* XP2 assembly
    0x2436130: push   rbx
    0x2436131: mov    rbx,rdi
    0x2436134: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436139: mov    rdi,rbx
    0x243613c: pop    rbx
    0x243613d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2436130);
}

// XP2 pending 0x258a5f0
void AdjustPlayerEraScorePerDistrictConstructed::Construct() {
    /* XP2 assembly
    0x258a5f0: push   rbx
    0x258a5f1: mov    rbx,rdi
    0x258a5f4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x258a5f9: mov    rax,QWORD PTR [rip+0x158c3b8]        # 3b169b8 <vtable for GameEffects::Effects::AdjustPlayerEraScorePerDistrictConstructed+0xc4180>
    0x258a600: add    rax,0x10
    0x258a604: mov    QWORD PTR [rbx],rax
    0x258a607: pop    rbx
    0x258a608: ret
    */
    ::xp2::unimplemented(0x258a5f0);
}

} // namespace c6::eras

namespace c6::eras {

// XP2 pending 0x23a6b30
const char * AdjustPlayerEraScorePerGreatPersonEarned::GetTypeName() {
    /* XP2 assembly
    0x23a6b30: lea    rax,[rip+0xaf7c76]        # 2e9e7ad <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x907d>
    0x23a6b37: ret
    */
    ::xp2::unimplemented(0x23a6b30);
}

// XP2 pending 0x23a6b40
void AdjustPlayerEraScorePerGreatPersonEarned::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a6b40: ret
    */
    ::xp2::unimplemented(0x23a6b40);
}

// XP2 pending 0x2436150
void AdjustPlayerEraScorePerGreatPersonEarned::Destruct() {
    /* XP2 assembly
    0x2436150: push   rbx
    0x2436151: mov    rbx,rdi
    0x2436154: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436159: mov    rdi,rbx
    0x243615c: pop    rbx
    0x243615d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2436150);
}

// XP2 pending 0x258ab50
void AdjustPlayerEraScorePerGreatPersonEarned::Construct() {
    /* XP2 assembly
    0x258ab50: push   rbx
    0x258ab51: mov    rbx,rdi
    0x258ab54: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x258ab59: mov    rax,QWORD PTR [rip+0x15934a8]        # 3b1e008 <vtable for GameEffects::Effects::AdjustPlayerEraScorePerGreatPersonEarned+0xcb730>
    0x258ab60: add    rax,0x10
    0x258ab64: mov    QWORD PTR [rbx],rax
    0x258ab67: pop    rbx
    0x258ab68: ret
    */
    ::xp2::unimplemented(0x258ab50);
}

} // namespace c6::eras

namespace c6::eras {

// XP2 pending 0x23a6c60
const char * AdjustPlayerEraScorePerIndustrialBuildingConstructed::GetTypeName() {
    /* XP2 assembly
    0x23a6c60: lea    rax,[rip+0xaf7b7d]        # 2e9e7e4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x90b4>
    0x23a6c67: ret
    */
    ::xp2::unimplemented(0x23a6c60);
}

// XP2 pending 0x23a6c70
void AdjustPlayerEraScorePerIndustrialBuildingConstructed::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a6c70: ret
    */
    ::xp2::unimplemented(0x23a6c70);
}

// XP2 pending 0x2436170
void AdjustPlayerEraScorePerIndustrialBuildingConstructed::Destruct() {
    /* XP2 assembly
    0x2436170: push   rbx
    0x2436171: mov    rbx,rdi
    0x2436174: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436179: mov    rdi,rbx
    0x243617c: pop    rbx
    0x243617d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2436170);
}

// XP2 pending 0x258b0b0
void AdjustPlayerEraScorePerIndustrialBuildingConstructed::Construct() {
    /* XP2 assembly
    0x258b0b0: push   rbx
    0x258b0b1: mov    rbx,rdi
    0x258b0b4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x258b0b9: mov    rax,QWORD PTR [rip+0x1595d88]        # 3b20e48 <vtable for GameEffects::Effects::AdjustPlayerEraScorePerIndustrialBuildingConstructed+0xce4d0>
    0x258b0c0: add    rax,0x10
    0x258b0c4: mov    QWORD PTR [rbx],rax
    0x258b0c7: pop    rbx
    0x258b0c8: ret
    */
    ::xp2::unimplemented(0x258b0b0);
}

} // namespace c6::eras

namespace c6::eras {

// XP2 pending 0x23a6d90
const char * AdjustPlayerEraScorePerNaturalWonderDiscovered::GetTypeName() {
    /* XP2 assembly
    0x23a6d90: lea    rax,[rip+0xaf7a90]        # 2e9e827 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x90f7>
    0x23a6d97: ret
    */
    ::xp2::unimplemented(0x23a6d90);
}

// XP2 pending 0x23a6da0
void AdjustPlayerEraScorePerNaturalWonderDiscovered::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a6da0: ret
    */
    ::xp2::unimplemented(0x23a6da0);
}

// XP2 pending 0x2436190
void AdjustPlayerEraScorePerNaturalWonderDiscovered::Destruct() {
    /* XP2 assembly
    0x2436190: push   rbx
    0x2436191: mov    rbx,rdi
    0x2436194: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436199: mov    rdi,rbx
    0x243619c: pop    rbx
    0x243619d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2436190);
}

// XP2 pending 0x258b610
void AdjustPlayerEraScorePerNaturalWonderDiscovered::Construct() {
    /* XP2 assembly
    0x258b610: push   rbx
    0x258b611: mov    rbx,rdi
    0x258b614: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x258b619: mov    rax,QWORD PTR [rip+0x157db88]        # 3b091a8 <vtable for GameEffects::Effects::AdjustPlayerEraScorePerNaturalWonderDiscovered+0xb6790>
    0x258b620: add    rax,0x10
    0x258b624: mov    QWORD PTR [rbx],rax
    0x258b627: pop    rbx
    0x258b628: ret
    */
    ::xp2::unimplemented(0x258b610);
}

} // namespace c6::eras

namespace c6::eras {

// XP2 pending 0x23d35e0
const char * AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR::GetTypeName() {
    /* XP2 assembly
    0x23d35e0: lea    rax,[rip+0xacfb01]        # 2ea30e8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd9b8>
    0x23d35e7: ret
    */
    ::xp2::unimplemented(0x23d35e0);
}

// XP2 pending 0x23d35f0
void AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d35f0: ret
    */
    ::xp2::unimplemented(0x23d35f0);
}

// XP2 pending 0x2437de0
void AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR::Destruct() {
    /* XP2 assembly
    0x2437de0: push   rbx
    0x2437de1: mov    rbx,rdi
    0x2437de4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437de9: mov    rdi,rbx
    0x2437dec: pop    rbx
    0x2437ded: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2437de0);
}

// XP2 pending 0x25feab0
void AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR::Construct() {
    /* XP2 assembly
    0x25feab0: push   rbx
    0x25feab1: mov    rbx,rdi
    0x25feab4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25feab9: mov    rax,QWORD PTR [rip+0x1522db0]        # 3b21870 <vtable for GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR+0xc6868>
    0x25feac0: add    rax,0x10
    0x25feac4: mov    QWORD PTR [rbx],rax
    0x25feac7: pop    rbx
    0x25feac8: ret
    */
    ::xp2::unimplemented(0x25feab0);
}

} // namespace c6::eras

namespace c6::eras {

// XP2 pending 0x23a6ec0
const char * AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled::GetTypeName() {
    /* XP2 assembly
    0x23a6ec0: lea    rax,[rip+0xaf799d]        # 2e9e864 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9134>
    0x23a6ec7: ret
    */
    ::xp2::unimplemented(0x23a6ec0);
}

// XP2 pending 0x23a6ed0
void AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a6ed0: ret
    */
    ::xp2::unimplemented(0x23a6ed0);
}

// XP2 pending 0x24361b0
void AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled::Destruct() {
    /* XP2 assembly
    0x24361b0: push   rbx
    0x24361b1: mov    rbx,rdi
    0x24361b4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24361b9: mov    rdi,rbx
    0x24361bc: pop    rbx
    0x24361bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x24361b0);
}

// XP2 pending 0x258bb70
void AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled::Construct() {
    /* XP2 assembly
    0x258bb70: push   rbx
    0x258bb71: mov    rbx,rdi
    0x258bb74: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x258bb79: mov    rax,QWORD PTR [rip+0x1587998]        # 3b13518 <vtable for GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled+0xc0a60>
    0x258bb80: add    rax,0x10
    0x258bb84: mov    QWORD PTR [rbx],rax
    0x258bb87: pop    rbx
    0x258bb88: ret
    */
    ::xp2::unimplemented(0x258bb70);
}

} // namespace c6::eras

namespace c6::eras {

// XP2 pending 0x23a6ff0
const char * AdjustPlayerEraScorePerScienceBuildingConstructed::GetTypeName() {
    /* XP2 assembly
    0x23a6ff0: lea    rax,[rip+0xaf78ae]        # 2e9e8a5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9175>
    0x23a6ff7: ret
    */
    ::xp2::unimplemented(0x23a6ff0);
}

// XP2 pending 0x23a7000
void AdjustPlayerEraScorePerScienceBuildingConstructed::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a7000: ret
    */
    ::xp2::unimplemented(0x23a7000);
}

// XP2 pending 0x24361d0
void AdjustPlayerEraScorePerScienceBuildingConstructed::Destruct() {
    /* XP2 assembly
    0x24361d0: push   rbx
    0x24361d1: mov    rbx,rdi
    0x24361d4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24361d9: mov    rdi,rbx
    0x24361dc: pop    rbx
    0x24361dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x24361d0);
}

// XP2 pending 0x258c0d0
void AdjustPlayerEraScorePerScienceBuildingConstructed::Construct() {
    /* XP2 assembly
    0x258c0d0: push   rbx
    0x258c0d1: mov    rbx,rdi
    0x258c0d4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x258c0d9: mov    rax,QWORD PTR [rip+0x1579d40]        # 3b05e20 <vtable for GameEffects::Effects::AdjustPlayerEraScorePerScienceBuildingConstructed+0xb32c8>
    0x258c0e0: add    rax,0x10
    0x258c0e4: mov    QWORD PTR [rbx],rax
    0x258c0e7: pop    rbx
    0x258c0e8: ret
    */
    ::xp2::unimplemented(0x258c0d0);
}

} // namespace c6::eras

namespace c6::eras {

// XP2 pending 0x23a7120
const char * AdjustPlayerEraScorePerSpySuccessfulMission::GetTypeName() {
    /* XP2 assembly
    0x23a7120: lea    rax,[rip+0xaf77be]        # 2e9e8e5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x91b5>
    0x23a7127: ret
    */
    ::xp2::unimplemented(0x23a7120);
}

// XP2 pending 0x23a7130
void AdjustPlayerEraScorePerSpySuccessfulMission::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a7130: ret
    */
    ::xp2::unimplemented(0x23a7130);
}

// XP2 pending 0x24361f0
void AdjustPlayerEraScorePerSpySuccessfulMission::Destruct() {
    /* XP2 assembly
    0x24361f0: push   rbx
    0x24361f1: mov    rbx,rdi
    0x24361f4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24361f9: mov    rdi,rbx
    0x24361fc: pop    rbx
    0x24361fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x24361f0);
}

// XP2 pending 0x258c630
void AdjustPlayerEraScorePerSpySuccessfulMission::Construct() {
    /* XP2 assembly
    0x258c630: push   rbx
    0x258c631: mov    rbx,rdi
    0x258c634: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x258c639: mov    rax,QWORD PTR [rip+0x157c6e0]        # 3b08d20 <vtable for GameEffects::Effects::AdjustPlayerEraScorePerSpySuccessfulMission+0xb6128>
    0x258c640: add    rax,0x10
    0x258c644: mov    QWORD PTR [rbx],rax
    0x258c647: pop    rbx
    0x258c648: ret
    */
    ::xp2::unimplemented(0x258c630);
}

} // namespace c6::eras

namespace c6::eras {

// XP2 pending 0x23a7250
const char * AdjustPlayerEraScorePerTechBoost::GetTypeName() {
    /* XP2 assembly
    0x23a7250: lea    rax,[rip+0xa6b34c]        # 2e125a3 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xaf3>
    0x23a7257: ret
    */
    ::xp2::unimplemented(0x23a7250);
}

// XP2 pending 0x23a7260
void AdjustPlayerEraScorePerTechBoost::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a7260: ret
    */
    ::xp2::unimplemented(0x23a7260);
}

// XP2 pending 0x2436210
void AdjustPlayerEraScorePerTechBoost::Destruct() {
    /* XP2 assembly
    0x2436210: push   rbx
    0x2436211: mov    rbx,rdi
    0x2436214: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436219: mov    rdi,rbx
    0x243621c: pop    rbx
    0x243621d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2436210);
}

// XP2 pending 0x258cb90
void AdjustPlayerEraScorePerTechBoost::Construct() {
    /* XP2 assembly
    0x258cb90: push   rbx
    0x258cb91: mov    rbx,rdi
    0x258cb94: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x258cb99: mov    rax,QWORD PTR [rip+0x1592240]        # 3b1ede0 <vtable for GameEffects::Effects::AdjustPlayerEraScorePerTechBoost+0xcc148>
    0x258cba0: add    rax,0x10
    0x258cba4: mov    QWORD PTR [rbx],rax
    0x258cba7: pop    rbx
    0x258cba8: ret
    */
    ::xp2::unimplemented(0x258cb90);
}

} // namespace c6::eras

namespace c6::eras {

// XP2 pending 0x23a7380
const char * AdjustPlayerEraScorePerTradeRouteCompleted::GetTypeName() {
    /* XP2 assembly
    0x23a7380: lea    rax,[rip+0xaf7598]        # 2e9e91f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x91ef>
    0x23a7387: ret
    */
    ::xp2::unimplemented(0x23a7380);
}

// XP2 pending 0x23a7390
void AdjustPlayerEraScorePerTradeRouteCompleted::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a7390: ret
    */
    ::xp2::unimplemented(0x23a7390);
}

// XP2 pending 0x2436230
void AdjustPlayerEraScorePerTradeRouteCompleted::Destruct() {
    /* XP2 assembly
    0x2436230: push   rbx
    0x2436231: mov    rbx,rdi
    0x2436234: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436239: mov    rdi,rbx
    0x243623c: pop    rbx
    0x243623d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2436230);
}

// XP2 pending 0x258d0f0
void AdjustPlayerEraScorePerTradeRouteCompleted::Construct() {
    /* XP2 assembly
    0x258d0f0: push   rbx
    0x258d0f1: mov    rbx,rdi
    0x258d0f4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x258d0f9: mov    rax,QWORD PTR [rip+0x1591520]        # 3b1e620 <vtable for GameEffects::Effects::AdjustPlayerEraScorePerTradeRouteCompleted+0xcb8e8>
    0x258d100: add    rax,0x10
    0x258d104: mov    QWORD PTR [rbx],rax
    0x258d107: pop    rbx
    0x258d108: ret
    */
    ::xp2::unimplemented(0x258d0f0);
}

} // namespace c6::eras

namespace c6::eras {

// XP2 pending 0x23a74b0
const char * AdjustPlayerEraScorePerUnitPromotionEarned::GetTypeName() {
    /* XP2 assembly
    0x23a74b0: lea    rax,[rip+0xaf74a1]        # 2e9e958 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9228>
    0x23a74b7: ret
    */
    ::xp2::unimplemented(0x23a74b0);
}

// XP2 pending 0x23a74c0
void AdjustPlayerEraScorePerUnitPromotionEarned::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a74c0: ret
    */
    ::xp2::unimplemented(0x23a74c0);
}

// XP2 pending 0x2436250
void AdjustPlayerEraScorePerUnitPromotionEarned::Destruct() {
    /* XP2 assembly
    0x2436250: push   rbx
    0x2436251: mov    rbx,rdi
    0x2436254: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436259: mov    rdi,rbx
    0x243625c: pop    rbx
    0x243625d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2436250);
}

// XP2 pending 0x258d650
void AdjustPlayerEraScorePerUnitPromotionEarned::Construct() {
    /* XP2 assembly
    0x258d650: push   rbx
    0x258d651: mov    rbx,rdi
    0x258d654: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x258d659: mov    rax,QWORD PTR [rip+0x1585108]        # 3b12768 <vtable for GameEffects::Effects::AdjustPlayerEraScorePerUnitPromotionEarned+0xbf990>
    0x258d660: add    rax,0x10
    0x258d664: mov    QWORD PTR [rbx],rax
    0x258d667: pop    rbx
    0x258d668: ret
    */
    ::xp2::unimplemented(0x258d650);
}

} // namespace c6::eras
