#include "c6/production.hpp"
#include "c6/score.hpp"

#include <algorithm>
#include <limits>
#include <stdexcept>

namespace c6::score {
namespace {

Int Add(Int a, Int b) {
    return static_cast<Int>(std::int64_t{a} + b);
}

Int Weighted(Int raw, float multiplier) {
    // cvtsi2ss, mulss, cvttss2si. Invalid conversions produce integer indefinite.
    const float product = static_cast<float>(raw) * multiplier;
    return product >= -0x1p31f && product < 0x1p31f
        ? static_cast<Int>(product) : std::numeric_limits<Int>::min();
}

bool Valid(const auto& rows, Int index) {
    return static_cast<std::size_t>(index) < rows.size();
}

template<class T>
const T& Required(const T* input) {
    if (!input) throw std::invalid_argument("missing player score input");
    return *input;
}

} // namespace

std::span<const Category> StandardCategories() {
    static const Category categories[] = {
        {1, {{civics, 3}}},
        {1, {{cities, 5}, {districts, 2}, {population}, {buildings}}},
        {1, {{great_people, 5}}},
        {1, {{religion, 5}, {converted, 2}}},
        {1, {{techs, 2}}},
        {1, {{wonders, 15}}},
        {0}, {0}, {0}, {0}, {0}, {0}, // Inactive scenario categories.
        {1, {{era_score}}}
    };
    return categories;
}

// Linux XP2 RVA 0x2b7bdd0
Scoring::Scoring(const Player& owner) : player(owner), cached_turn(-1), cached_score(0) {}

// Linux XP2 RVA 0x2b7bf10
Int Scoring::CalculateScore(Int turn, bool force) {
    if (turn == cached_turn && !force) return cached_score;
    cached_score = 0;
    cached_turn = turn;
    for (std::size_t i = 0; i < player.categories.size(); ++i)
        cached_score = Add(cached_score, GetCategoryScore(i));
    return cached_score;
}

// Linux XP2 RVA 0x2b7c1d0
Int Scoring::GetScore(Int turn) const {
    if (turn == cached_turn) return cached_score;
    Int total = 0;
    for (std::size_t i = 0; i < player.categories.size(); ++i)
        total = Add(total, GetCategoryScore(i));
    return total;
}

// Linux XP2 RVA 0x2b7c0f0
Int Scoring::GetCategoryScore(std::size_t index) const {
    const auto& category = player.categories[index];
    Int total = 0;
    if (category.multiplier > 0) {
        for (const auto& item : category.items) {
            if (item.multiplier > 0)
                total = Add(total, Weighted(GetRawScore(item), item.multiplier));
        }
    }
    return Weighted(total, category.multiplier);
}

// Linux XP2 RVA 0x2b7c260
Int Scoring::GetRawScore(const LineItem& item) const {
    const auto flags = item.flags;
    if (flags & cities) return player.GetNumCities();
    if (flags & civics)
        return Required(player.culture).GetNumCivicsCompleted(Required(player.game_culture), true);
    if (flags & districts) return player.GetNumDistrictsCompleted(true, true);
    if (flags & great_people) return player.GetNumGreatPeopleEarned();
    if (flags & population) return player.GetPopulation();
    if (flags & religion) return player.GetNumBeliefsInReligion();
    if (flags & techs) return Required(player.techs).GetNumTechsResearched(true);
    if (flags & wonders) return player.GetNumWonders();
    if (flags & trade) return player.GetOutgoingRouteCapacity();
    if (flags & pillage) return player.GetNumtTilesPillaged();
    if (flags & gold_per_turn) {
        const auto& treasury = Required(player.treasury);
        const auto& inputs = Required(player.gold);
        const Int yield = treasury.GetGoldYield(inputs) >> 8;
        const Int maintenance = treasury.GetTotalMaintenance(inputs) >> 8;
        return yield - maintenance;
    }
    if (flags & scenario1) return player.GetScoringScenario1();
    if (flags & scenario2) return player.GetScoringScenario2();
    if (flags & scenario3) return player.GetScoringScenario3();
    if ((flags & era_score) && player.major)
        return player.eras ? player.eras->GetPlayerCurrentScore(player.id) : 0;
    if (flags & buildings) return player.GetNumBuildingsCompleted();
    if (flags & converted)
        return player.faith ? player.faith->GetNumForeignCitiesFollowingReligion(true) : 0;
    return 0;
}

// Linux XP2 RVA 0x2b80280
Int Player::GetNumCities() const {
    return static_cast<Int>(cities.size());
}

// Linux XP2 RVA 0x2b802a0
Int Player::GetPopulation() const {
    Int total = 0;
    for (const auto& view : cities) total = Add(total, view.city.GetPopulation());
    return total;
}

// Linux XP2 RVA 0x2a5b4b0
Int Player::GetNumBuildings(Int type) const {
    Int total = 0;
    for (const auto& view : cities) total += view.buildings.HasBuilding(type);
    return total;
}

// Linux XP2 RVA 0x2b80bb0
Int Player::GetNumBuildingsCompleted() const {
    Int total = 0;
    for (std::size_t i = 0; i < building_definitions.size(); ++i)
        total = Add(total, std::max<Int>(0, GetNumBuildings(static_cast<Int>(i))));
    return total;
}

// Linux XP2 RVA 0x2b80c40
Int Player::GetNumWonders() const {
    Int total = 0;
    for (const auto& view : cities) {
        for (std::size_t i = 0; i < building_definitions.size(); ++i) {
            if (view.buildings.HasBuilding(static_cast<Int>(i)) && building_definitions[i].wonder)
                total = Add(total, 1);
        }
    }
    return total;
}

std::size_t Player::DistrictDefinitionCount() const {
    return zoning ? zoning->definitions.size() : district_definitions.size();
}

// Linux XP2 RVA 0x2be36c0
bool Player::IsSpecialtyDistrict(Int type) const {
    if (zoning) return Valid(zoning->definitions, type) && zoning->definitions[type].present &&
                       zoning->definitions[type].requires_population;
    return Valid(district_definitions, type) && district_definitions[type].requires_population;
}

// Linux XP2 RVA 0x2ae2660
Int Player::GetBuildDistrict(Int type) const {
    if (zoning) return zoning->GetBuildDistrict(type);
    if (type < 0) return -1;
    if (build_districts.empty()) return type;
    return Valid(build_districts, type) ? build_districts[type] : -1;
}

// Linux XP2 RVA 0x2b82100
Int Player::GetNumDistrictsOfType(Int type, bool incomplete, bool replacements, bool pillaged) const {
    Int total = 0;
    if (zoning) {
        for (const auto& [id, district] : zoning->GetList()) {
            if (district->GetType() != type &&
                !(replacements && district->GetType() == GetBuildDistrict(type))) continue;
            if ((district->IsComplete() || incomplete) && (!district->IsPillaged() || pillaged)) ++total;
        }
        return total;
    }
    for (const auto& district : districts) {
        if (district.type != type && !(replacements && district.type == GetBuildDistrict(type)))
            continue;
        if ((district.complete || incomplete) && (!district.pillaged || pillaged)) ++total;
    }
    return total;
}

// Linux XP2 RVA 0x2b82250
Int Player::GetNumDistrictsCompleted(bool specialty, bool replacements) const {
    Int total = 0;
    for (std::size_t i = 0; i < DistrictDefinitionCount(); ++i) {
        const Int type = static_cast<Int>(i);
        if (specialty && !IsSpecialtyDistrict(type)) continue;
        const Int count = GetNumDistrictsOfType(type, false, replacements, true);
        total = Add(total, std::max<Int>(0, count));
    }
    return total;
}

// Linux XP2 RVA 0x2b82470
Int Player::GetNumUniqueDistrictsAvailable(bool specialty) const {
    const auto& player = Required(zoning);
    Int available = 0;
    for (std::size_t i = 0; i < player.definitions.size(); ++i) {
        const Int type = static_cast<Int>(i);
        if (!player.definitions[i].present || (specialty && !IsSpecialtyDistrict(type))) continue;
        if (player.HaveTechAndCivicToZone(type) && player.CanEverZone(type)) ++available;
    }
    return available;
}

// Linux XP2 RVA 0x2b82530
Int Player::GetAverageNumConstructableDistricts() const {
    const auto& player = Required(zoning);
    Int available = 0, completed = 0;
    for (std::size_t i = 0; i < player.definitions.size(); ++i) {
        const Int type = static_cast<Int>(i);
        if (!IsSpecialtyDistrict(type) || !player.HaveTechAndCivicToZone(type) ||
            !player.CanEverZone(type)) continue;
        ++available;
        completed = Add(completed, GetNumDistrictsOfType(type, false, false, true));
    }
    if (!available) return 0;
    // The roster has at most 65536 slots. Its nonnegative average fits in signed Q8.
    const float average = static_cast<float>(completed) / static_cast<float>(available);
    return static_cast<Int>(average * 256.0f);
}

// Linux XP2 RVA 0x29cec40
Int GetNumPeopleReceived(const plot_yield::GreatPeople& people, Int player) {
    return people.CountPeopleReceivedByPlayer(-1, player);
}

// Linux XP2 RVA 0x2b83210
Int Player::GetNumGreatPeopleEarned() const {
    return great_people ? GetNumPeopleReceived(*great_people, id) : 0;
}

// Linux XP2 RVA 0x2b60be0
const religion::ReligionData* Player::GetReligionCreated() const {
    return faith ? faith->game.GetReligionCreatedByPlayer(id) : nullptr;
}

// Linux XP2 RVA 0x2b82e60
Int Player::GetNumBeliefsInReligion() const {
    return GetReligionCreated() ? static_cast<Int>(beliefs.size()) : 0;
}

// Linux XP2 RVA 0x24274d0
Int Player::GetNumtTilesPillaged() const {
    return tiles_pillaged;
}

// Linux XP2 RVA 0x2b95dc0
Int Player::GetOutgoingRouteCapacity() const {
    return outgoing_route_capacity;
}

// Linux XP2 RVA 0x2b95e20
void Player::ChangeOutgoingRouteCapacity(Int delta) {
    if (!delta) return;
    outgoing_route_capacity = Add(outgoing_route_capacity, delta);
    if (report_capacity) report_capacity(id);
}

// Linux XP2 RVA 0x2b7c690
Int Player::GetScoringScenario1() const {
    return scenario1;
}

// Linux XP2 RVA 0x2b7c6b0
Int Player::GetScoringScenario2() const {
    return scenario2;
}

// Linux XP2 RVA 0x2b7c6d0
Int Player::GetScoringScenario3() const {
    return scenario3;
}

// Linux XP2 RVA 0x2cd60b0
void Player::ChangeScoringScenario1(Int delta) {
    scenario1 = Add(scenario1, delta);
}

// Linux XP2 RVA 0x2cd60d0
void Player::ChangeScoringScenario2(Int delta) {
    scenario2 = Add(scenario2, delta);
}

// Linux XP2 RVA 0x2cd60f0
void Player::ChangeScoringScenario3(Int delta) {
    scenario3 = Add(scenario3, delta);
}

// Linux XP2 RVA 0x29941d0
PlayerScores::PlayerScores() {
    Reset();
}

// Linux XP2 RVA 0x2994200
void PlayerScores::Reset() {
    points.assign(22, 0);
    modifiers.fill(0);
}

// Linux XP2 RVA 0x2994250
Int PlayerScores::GetTotalScore() const {
    Int total = 0;
    for (Int value : points) total = Add(total, value);
    return total;
}

// Linux XP2 RVA 0x2996880
Int Eras::GetPlayerCurrentScore(Int player) const {
    return Valid(current, player) ? current[player].GetTotalScore() : 0;
}

// Linux XP2 RVA 0x29968d0
Int Eras::GetPlayerPreviousScore(Int player) const {
    return Valid(previous, player) ? previous[player].GetTotalScore() : 0;
}

// Linux XP2 RVA 0x2998080
void Eras::ChangeEraScore(Int player, Int delta, Int score_type) {
    if (!Valid(current, player) || !Valid(current[player].points, score_type)) return;
    auto& value = current[player].points[score_type];
    value = Add(value, delta);
    if (report) report(player, delta);
    if (delta <= 0 || !is_human || !is_human(player)) return;

    // The switch at 0x299829c skips 7, 18 and 19 within the range 1..20.
    if (score_type >= 1 && score_type <= 20 && score_type != 7 &&
        score_type != 18 && score_type != 19 && quest_recorded)
        quest_recorded(player, score_type);
}

// Linux XP2 RVA 0x2996bb0
void Eras::ChangeExtraScorePerPrideMoment(Int player, Int delta) {
    if (Valid(extra_per_pride_moment, player))
        extra_per_pride_moment[player] = Add(extra_per_pride_moment[player], delta);
}

// Linux XP2 RVA 0x2996c00
Int Eras::GetExtraScorePerPrideMoment(Int player) const {
    return Valid(extra_per_pride_moment, player) ? extra_per_pride_moment[player] : 0;
}

// Linux XP2 RVA 0x2996c40
void Eras::SetMinScoreForExtraEraScore(Int player, Int minimum) {
    if (Valid(minimum_for_extra, player)) minimum_for_extra[player] = minimum;
}

// Linux XP2 RVA 0x2996c90
Int Eras::GetMinScoreForExtraEraScore(Int player) const {
    return Valid(minimum_for_extra, player) ? minimum_for_extra[player] : 0;
}

} // namespace c6::score

#if 0 // XP2 scaffold
// GameCore::Game::Eras::PlayerScores
// XP2 pending 0x299e170
c6::score::PlayerScores::~PlayerScores() {
    throw "TODO: reconstruct 0x299e170";
}
// XP2 pending 0x299faa0
GameCore::Game::Eras::PlayerScores & c6::score::PlayerScores::operator=(const GameCore::Game::Eras::PlayerScores &) {
    throw "TODO: reconstruct 0x299faa0";
}
// XP2 pending 0x299fbe0
c6::score::PlayerScores::PlayerScores(const GameCore::Game::Eras::PlayerScores &) {
    throw "TODO: reconstruct 0x299fbe0";
}
// XP2 pending 0x299ff10
c6::score::PlayerScores::PlayerScores(GameCore::Game::Eras::PlayerScores &&) {
    throw "TODO: reconstruct 0x299ff10";
}
// XP2 pending 0x29a0090
GameCore::Game::Eras::PlayerScores & c6::score::PlayerScores::operator=(GameCore::Game::Eras::PlayerScores &&) {
    throw "TODO: reconstruct 0x29a0090";
}
// XP2 pending 0x2994290
String::Basic c6::score::PlayerScores::GetLogString() const {
    throw "TODO: reconstruct 0x2994290";
}
// XP2 pending 0x29943c0
AutoVariableString c6::score::PlayerScores::toString() const {
    throw "TODO: reconstruct 0x29943c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Scoring
// XP2 pending 0x2b7bf00
c6::score::Scoring::~Scoring() {
    throw "TODO: reconstruct 0x2b7bf00";
}
#endif // XP2 scaffold
