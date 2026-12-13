#include "c6/trade.hpp"
#include "c6/player_events.hpp"
#include "c6/found_city.hpp"
#include "c6/city_yield.hpp"
#include "c6/production.hpp"
#include "c6/relations.hpp"
#include "c6/religion.hpp"
#include "c6/research_init.hpp"
#include "c6/score.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>

namespace c6::trade {

// Linux XP2 RVA 0x2c116d0
Route::Route(Int count) : origin_bonus(count), destination_bonus(count) {}

// Linux XP2 RVA 0x2c03d10
Route::Route(const Route&) = default;

// Linux XP2 RVA 0x2bfd630
Route& Route::operator=(const Route&) = default;

// Linux XP2 RVA 0x2bfd750
CityRouteInfo::CityRouteInfo() = default;

// Linux XP2 RVA 0x2c03ba0
CityRouteInfo::CityRouteInfo(const CityRouteInfo&) = default;

// Linux XP2 RVA 0x2c03d90
CityRouteInfo::CityRouteInfo(CityRouteInfo&&) = default;

// Linux XP2 RVA 0x2c03de0
CityRouteInfo& CityRouteInfo::operator=(const CityRouteInfo&) = default;

// Linux XP2 RVA 0x2c03f90
CityRouteInfo& CityRouteInfo::operator=(CityRouteInfo&&) = default;

namespace {

Int add(Int a, Int b) {
    return static_cast<Int>(static_cast<std::uint32_t>(a) + b);
}
Int whole(Int value) {
    return static_cast<Int>(static_cast<std::uint32_t>(value) << 8);
}
Int fixed(float value) {
    const auto integral = std::floor(value);
    const auto fraction = static_cast<Int>((value - integral) * 256.0f);
    return whole(static_cast<Int>(integral)) | (fraction & 255);
}
Int multiply(Int a, Int b) {
    return static_cast<Int>((std::int64_t{a} * b) >> 8);
}
void accumulate(Int& total, Int amount, Int count = 1) {
    total = add(total, multiply(amount, whole(count)));
}

template<class T>
const T& lookup(const std::map<Int, T>& table, Int index) {
    static const T empty{};
    auto it = table.find(index);
    return it == table.end() ? empty : it->second;
}
bool valid(CityID city) {
    return city.owner != -1 && city.id != 0xffffffffu;
}

template<class Game>
auto city(Game& game, CityID key) {
    auto it = std::ranges::find(game.cities, key, &CityTrade::key);
    return it == game.cities.end() ? nullptr : &*it;
}

template<class Game>
auto at_plot(Game& game, Int index) {
    auto it = std::ranges::find(game.cities, index, &CityTrade::plot);
    return !game.map.IsPlot(index) || it == game.cities.end() ? nullptr : &*it;
}

void place(Manager& game, Unit& unit, Int plot, Int mode) {
    if (game.effects.placement) game.effects.placement(unit, plot, mode);
    else unit.plot = plot;
}
void offer_post(Manager& game, CityTrade& target, Int owner) {
    if (target.HasActiveTradingPost(owner, game) || target.HasInactiveTradingPost(owner, game)) return;
    if (game.game_signals) game.game_signals->trade_post_creating.Emit(&target, owner);
    else game.players.at(owner).OnTradePostToBeCreated(game, &target, owner);
    if (game.effects.creating_post) game.effects.creating_post(target.key, owner);
    target.SetHasConstructedTradingPost(owner, true, &game);
    if (game.effects.notify_post) game.effects.notify_post(target.key, owner);
}

} // namespace

// Linux XP2 RVA 0x2c485a0
Unit::Unit() { Reset(); }

// The local projection also carries the parent unit's plot and movement flags.
// Linux XP2 RVA 0x2c3e060
Unit& Unit::operator=(Unit&&) = default;

// Linux XP2 RVA 0x2c485f0
void Unit::Reset() {
    origin = no_city;
    destination = no_city;
    plunder_immunity.fill(0);
}

// Linux XP2 RVA 0x2c48630
void Unit::Initialize(UnitID parent) {
    key = parent;
    Reset();
}

// Linux XP2 RVA 0x2809ce0
CityID Unit::GetLastOriginTradeCity() const { return origin; }

Unit* Player::FindUnit(UnitID key) {
    if (roster) {
        auto* member = roster->FindByID(key.id);
        if (!member || member->owner != key.owner) return nullptr;
        return &member->trade;
    }
    const auto it = std::ranges::find(units, key, &Unit::key);
    return it == units.end() ? nullptr : &*it;
}

void Player::ForEachUnit(const std::function<void(Unit&)>& visit) {
    if (roster) {
        for (auto& [id, unit] : roster->units) visit(unit.trade);
    } else {
        for (auto& unit : units) visit(unit);
    }
}

bool Player::AnyUnit(const std::function<bool(const Unit&)>& predicate) const {
    if (!roster) return std::ranges::any_of(units, predicate);
    for (const auto& [id, unit] : roster->units)
        if (predicate(unit.GetTrade())) return true;
    return false;
}

// Linux XP2 RVA 0x2c487d0
bool Unit::IsImmuneToPlunder(Int domain) const {
    return plunder_immunity.at(domain) > 0;
}

// Linux XP2 RVA 0x2c487f0
void Unit::IncrementPlunderImmunity(Int domain) {
    auto& count = plunder_immunity.at(domain);
    count = add(count, 1);
}

// Linux XP2 RVA 0x2c48810
void Unit::DecrementPlunderImmunity(Int domain) {
    auto& count = plunder_immunity.at(domain);
    count = std::max(0, add(count, -1));
}

// Linux XP2 RVA 0x2b93ea0
Player::Player() { Reset({}); }

// Linux XP2 RVA 0x2b93e00
void Player::Initialize(Int id, bool participant, DefinitionCounts counts) {
    owner = id;
    Reset(counts);
    archive_id = participant ? 0x230000u | static_cast<std::uint16_t>(GetPlayer()) : UINT32_MAX;
}

// Linux XP2 RVA 0x2b95270
void Player::Reset(DefinitionCounts counts) {
    capacity = last_capacity = extra_range = improved_level = immediate_post = 0;
    gain_radius = anyone_plunder_favor = anyone_trade_to_favor = 0;
    extra_land = extra_water = free_tech = free_civic = meeting_capacity = 0;
    forbid_domestic_land = forbid_international_land = 0;
    granted_civic.fill(false);
    granted_tech.fill(false);
    // Empty sparse rows represent zero Q8 bonuses and unit multipliers.
    definitions = counts;
    rates.clear();
    progress_divisor = 0;
    majors_disabled = minors_disabled = domestic_disabled = 0;
}

// Linux XP2 RVA 0x2b95c40
void Player::Uninitialize() { archive_id = UINT32_MAX; }

// Linux XP2 RVA 0x2b97f60
Int Player::GetPlayer() const { return owner; }

// Linux XP2 RVA 0x2b95dd0
Int Player::CountOutgoingRoutes(const Manager* game) const {
    return game ? game->CountOutgoingRoutes(GetPlayer()) : 0;
}

// Linux XP2 RVA 0x2b95f10
void Player::ChangeImprovedRouteLevel(Int delta) {
    if (delta) improved_level = add(improved_level, delta);
}

// Linux XP2 RVA 0x2b96040
bool Player::IsInternationalMajorsTradeDisabled() const { return majors_disabled > 0; }

// Linux XP2 RVA 0x2b96050
void Player::ChangeInternationalMajorsTradeDisabledCount(Manager& game, Int delta) {
    const bool before = IsInternationalMajorsTradeDisabled();
    majors_disabled = add(majors_disabled, delta);
    if (!before && IsInternationalMajorsTradeDisabled())
        game.DisableInternationalMajorsRoutesForPlayer(GetPlayer());
}

// Linux XP2 RVA 0x2b960c0
bool Player::IsInternationalMinorsTradeDisabled() const { return minors_disabled > 0; }

// Linux XP2 RVA 0x2b960d0
void Player::ChangeInternationalMinorsTradeDisabledCount(Manager& game, Int delta) {
    const bool before = IsInternationalMinorsTradeDisabled();
    minors_disabled = add(minors_disabled, delta);
    if (!before && IsInternationalMinorsTradeDisabled())
        game.DisableInternationalMinorsRoutesForPlayer(GetPlayer());
}

// Linux XP2 RVA 0x2b96140
bool Player::IsDomesticTradeDisabled() const { return domestic_disabled > 0; }

// Linux XP2 RVA 0x2b96150
void Player::ChangeDomesticTradeDisabledCount(Manager& game, Int delta) {
    const bool before = IsDomesticTradeDisabled();
    domestic_disabled = add(domestic_disabled, delta);
    if (!before && IsDomesticTradeDisabled()) game.DisableDomesticRoutesForPlayer(GetPlayer());
}

// Linux XP2 RVA 0x2b961c0
Int Player::CalcFavorPerTurnFromTradePartners(const Manager& game, Int rate) const {
    const auto count = game.CountOutgoingMajorTradingPartners(GetPlayer());
    return static_cast<Int>(static_cast<std::uint32_t>(count) * rate);
}

// Linux XP2 RVA 0x2421130
void Player::AddForbidLandRouteDomestic() {
    forbid_domestic_land = add(forbid_domestic_land, 1);
}

// Linux XP2 RVA 0x2421170
void Player::RemoveForbidLandRouteDomestic() {
    forbid_domestic_land = add(forbid_domestic_land, -1);
}

// Linux XP2 RVA 0x2421150
void Player::AddForbidLandRouteInternational() {
    forbid_international_land = add(forbid_international_land, 1);
}

// Linux XP2 RVA 0x2421190
void Player::RemoveForbidLandRouteInternational() {
    forbid_international_land = add(forbid_international_land, -1);
}

// Linux XP2 RVA 0x2428c30
void Player::SetGainTilesEnRouteRadius(Int radius) { gain_radius = radius; }

// Linux XP2 RVA 0x2c10d10
Int Player::GetGainTilesEnRouteRadius() const { return gain_radius; }

// Linux XP2 RVA 0x2c10d00
bool Player::IsGainTilesEnRoute() const { return gain_radius > 0; }

// Linux XP2 RVA 0x2428c80
void Player::ChangeImmediateTradingPost(Int delta) { immediate_post = add(immediate_post, delta); }

// Linux XP2 RVA 0x2c0d3a0
bool Player::IsImmediateTradingPost() const { return immediate_post > 0; }

// Linux XP2 RVA 0x242b020
void Player::ChangeAnyoneTradeToFavor(Int delta) {
    anyone_trade_to_favor = add(anyone_trade_to_favor, delta);
}

// Linux XP2 RVA 0x2dc6c80
Int Player::GetAnyoneTradeToFavor() const { return anyone_trade_to_favor; }

// Linux XP2 RVA 0x242aff0
void Player::ChangeAnyonePlunderFavor(Int delta) {
    anyone_plunder_favor = add(anyone_plunder_favor, delta);
}

// Linux XP2 RVA 0x2d940f0
Int Player::GetAnyonePlunderFavor() const { return anyone_plunder_favor; }

// Linux XP2 RVA 0x2d940e0
bool Player::IsAnyonePlunder() const { return anyone_plunder_favor > 0; }

namespace {
bool within(Int index, Int size) { return index >= 0 && index < size; }

const PlayerRates& read_rates(const Player& player, Int yield) {
    static const PlayerRates defaults{};
    return within(yield, player.definitions.yields) ? lookup(player.rates, yield) : defaults;
}

void change_rate(Player& player, Int yield, Int PlayerRates::*field, Int delta) {
    if (!within(yield, player.definitions.yields)) return;
    auto& value = player.rates[yield].*field;
    value = add(value, delta);
}
} // namespace

// Linux XP2 RVA 0x2b98640
Int Player::GetFreeTechBoostFirstTradingPostEachCiv() const { return free_tech; }

// Linux XP2 RVA 0x2421220
void Player::ChangeFreeTechBoostFirstTradingPostEachCiv(Int delta) {
    free_tech = add(free_tech, delta);
}

// Linux XP2 RVA 0x2b98650
Int Player::GetFreeCivicBoostFirstTradingPostEachCiv() const { return free_civic; }

// Linux XP2 RVA 0x24211c0
void Player::ChangeFreeCivicBoostFirstTradingPostEachCiv(Int delta) {
    free_civic = add(free_civic, delta);
}

// Linux XP2 RVA 0x2b98660
Int Player::GetTradeRouteCapacityIncreaseOnMeeting() const { return meeting_capacity; }

// Linux XP2 RVA 0x2422440
void Player::ChangeTradeRouteCapacityIncreaseOnMeeting(Int delta) {
    meeting_capacity = add(meeting_capacity, delta);
}

// Linux XP2 RVA 0x2b97ae0
void Player::OnPlayerEraChanged(const Manager& game, const Player* player, Int era) const {
    if (!player || player->GetPlayer() != GetPlayer()) return;
    for (std::size_t i = 0; i < game.route_prereq_eras.size(); ++i) {
        const auto prereq = game.route_prereq_eras[i];
        if (prereq == -1 || prereq != era || !game.effects.upgrade_routes) continue;
        game.effects.upgrade_routes(GetPlayer());
        if (game.effects.has_capability && game.effects.has_capability(0x1ea085e4u) &&
            game.effects.notify_upgrade)
            game.effects.notify_upgrade(GetPlayer(), static_cast<Int>(i));
        break;
    }
}

// Linux XP2 RVA 0x2b97cc0
void Player::OnTradePostToBeCreated(const Manager& game, const CityTrade* city, Int builder) {
    if (!city || builder != GetPlayer()) return;
    const Int other = city->key.owner;
    if (!within(other, 64) || other == builder || game.players.at(other).city_state) return;
    const auto recipient = [&] {
        if (!game.boosts || !game.boosts->player || !game.gameplay)
            throw std::logic_error("trading post boost needs research and gameplay RNG");
        return game.boosts->player(builder).value();
    };
    if (GetFreeTechBoostFirstTradingPostEachCiv() > 0 && !granted_tech[other]) {
        auto player = recipient();
        player.techs.GrantRandomBoostGoodyHut(game.boosts->techs,
            GetFreeTechBoostFirstTradingPostEachCiv(), *game.gameplay, 8, player.effects);
        granted_tech[other] = true;
    }
    if (GetFreeCivicBoostFirstTradingPostEachCiv() > 0 && !granted_civic[other]) {
        auto player = recipient();
        player.culture.GrantRandomBoostGoodyHut(game.boosts->culture,
            GetFreeCivicBoostFirstTradingPostEachCiv(), *game.gameplay, 8);
        granted_civic[other] = true;
    }
}

// Linux XP2 RVA 0x2b97e00
void Player::OnPlayersMet(const Manager& game, const Player* first, const Player* second) {
    if (!first || !second || !first->major || !second->major) return;
    if (first->GetPlayer() != GetPlayer() && second->GetPlayer() != GetPlayer()) return;
    if (GetTradeRouteCapacityIncreaseOnMeeting() <= 0) return;
    ChangeCapacity(game, GetTradeRouteCapacityIncreaseOnMeeting());
}

void Player::ChangeCapacity(const Manager& game, Int delta) {
    // Share the existing capacity implementation. Publish the write before its report.
    score::Player trade;
    trade.id = GetPlayer();
    trade.outgoing_route_capacity = capacity;
    trade.report_capacity = [&](Int id) {
        capacity = trade.GetOutgoingRouteCapacity();
        if (game.effects.report_capacity) game.effects.report_capacity(id);
    };
    trade.ChangeOutgoingRouteCapacity(delta);
}

// Linux XP2 RVA 0x2b97680
Int Player::GetYieldPerFollowerReligion() const {
    if (!religion) return founded_religion != -1 ? founded_religion : follower_religion;
    const auto& player = religion->owner;
    if (player.GetReligionTypeCreated(religion->game) != -1)
        return player.GetReligionTypeCreated(religion->game);
    if (player.GetReligionInMajorityOfCities(religion->game) != -1)
        return player.GetReligionInMajorityOfCities(religion->game);
    return -1;
}

// Linux XP2 RVA 0x2b96cb0
void Player::ChangeYieldBonusForProgressDifference(Int divisor) { progress_divisor = divisor; }

// Linux XP2 RVA 0x2b96210
Int Player::GetFlatYieldBonus(Int yield) const {
    return read_rates(*this, yield).flat;
}

// Linux XP2 RVA 0x2b96260
void Player::ChangeFlatYieldBonus(Int yield, Int delta) {
    change_rate(*this, yield, &PlayerRates::flat, delta);
}

// Linux XP2 RVA 0x2b962d0
Int Player::GetFlatYieldBonusForDomestic(Int yield, bool overseas) const {
    const auto& row = read_rates(*this, yield);
    return overseas ? row.domestic_overseas : row.domestic;
}

// Linux XP2 RVA 0x2b96330
void Player::ChangeFlatYieldBonusForDomestic(Int yield, bool overseas, Int delta) {
    change_rate(*this, yield, overseas ? &PlayerRates::domestic_overseas : &PlayerRates::domestic, delta);
}

// Linux XP2 RVA 0x2b963e0
Int Player::GetPerSpecialtyDistrictYieldBonusForDomestic(Int yield) const {
    return read_rates(*this, yield).domestic_specialty;
}

// Linux XP2 RVA 0x2b96430
void Player::ChangePerSpecialtyDistrictYieldBonusForDomestic(Int yield, Int delta) {
    change_rate(*this, yield, &PlayerRates::domestic_specialty, delta);
}

// Linux XP2 RVA 0x2b964a0
Int Player::GetPerSpecialtyDistrictYieldBonusForInternational(Int yield) const {
    return read_rates(*this, yield).international_specialty;
}

// Linux XP2 RVA 0x2b964f0
void Player::ChangePerSpecialtyDistrictYieldBonusForInternational(Int yield, Int delta) {
    change_rate(*this, yield, &PlayerRates::international_specialty, delta);
}

// Linux XP2 RVA 0x2b96560
Int Player::GetFlatYieldBonusForCulturalDominance(Int yield) const {
    return read_rates(*this, yield).cultural;
}

// Linux XP2 RVA 0x2b965b0
void Player::ChangeFlatYieldBonusForCulturalDominance(Int yield, Int delta) {
    change_rate(*this, yield, &PlayerRates::cultural, delta);
}

// Linux XP2 RVA 0x2b96620
Int Player::GetFlatYieldBonusForInternational(Int yield, bool overseas) const {
    const auto& row = read_rates(*this, yield);
    return overseas ? row.international_overseas : row.international;
}

// Linux XP2 RVA 0x2b96680
void Player::ChangeFlatYieldBonusForInternational(Int yield, bool overseas, Int delta) {
    const auto field = overseas ? &PlayerRates::international_overseas : &PlayerRates::international;
    change_rate(*this, yield, field, delta);
}

// Linux XP2 RVA 0x2b96730
Int Player::GetCityStateDistrictTradeRouteBonus(Int yield) const {
    return read_rates(*this, yield).city_state_district;
}

// Linux XP2 RVA 0x2b96780
void Player::ChangeCityStateDistrictTradeRouteBonus(Int yield, Int delta) {
    change_rate(*this, yield, &PlayerRates::city_state_district, delta);
}

// Linux XP2 RVA 0x2b967f0
Int Player::GetOriginYieldForAllyRoute(Int yield) const {
    return read_rates(*this, yield).ally_origin;
}

// Linux XP2 RVA 0x2b96840
void Player::ChangeOriginYieldForAllyRoute(Int yield, Int delta) {
    change_rate(*this, yield, &PlayerRates::ally_origin, delta);
}

// Linux XP2 RVA 0x2b968b0
Int Player::GetDestinationYieldForAllyRoute(Int yield) const {
    return read_rates(*this, yield).ally_destination;
}

// Linux XP2 RVA 0x2b96900
void Player::ChangeDestinationYieldForAllyRoute(Int yield, Int delta) {
    change_rate(*this, yield, &PlayerRates::ally_destination, delta);
}

// Linux XP2 RVA 0x2b96970
Int Player::GetOriginYieldForSuzerainRoute(Int yield) const {
    return read_rates(*this, yield).suzerain_origin;
}

// Linux XP2 RVA 0x2b969c0
void Player::ChangeOriginYieldForSuzerainRoute(Int yield, Int delta) {
    change_rate(*this, yield, &PlayerRates::suzerain_origin, delta);
}

// Linux XP2 RVA 0x2b96a30
Int Player::GetDestinationYieldForSuzerainRoute(Int yield) const {
    return read_rates(*this, yield).suzerain_destination;
}

// Linux XP2 RVA 0x2b96a80
void Player::ChangeDestinationYieldForSuzerainRoute(Int yield, Int delta) {
    change_rate(*this, yield, &PlayerRates::suzerain_destination, delta);
}

// Linux XP2 RVA 0x2b96af0
Int Player::GetFlatYieldBonusToOthers(Int yield) const {
    return read_rates(*this, yield).give_foreign;
}

// Linux XP2 RVA 0x2b96b40
void Player::ChangeFlatYieldBonusToOthers(Int yield, Int delta) {
    change_rate(*this, yield, &PlayerRates::give_foreign, delta);
}

// Linux XP2 RVA 0x2b96cd0
Int Player::GetYieldPerTradingPostInForeignCity(Int yield, const Manager& game) const {
    if (!within(yield, definitions.yields)) return 0;
    return add(lookup(rates, yield).foreign_post, yield == game.gold ? whole(game.foreign_post_gold) : 0);
}

// Linux XP2 RVA 0x2b96d50
void Player::ChangeYieldPerTradingPostInForeignCity(Int yield, Int delta) {
    change_rate(*this, yield, &PlayerRates::foreign_post, delta);
}

// Linux XP2 RVA 0x2b96da0
Int Player::GetYieldPerTradingPostInOwnCity(Int yield, const Manager& game) const {
    if (!within(yield, definitions.yields)) return 0;
    return add(lookup(rates, yield).own_post, yield == game.gold ? whole(game.own_post_gold) : 0);
}

// Linux XP2 RVA 0x2b96e20
void Player::ChangeYieldPerTradingPostInOwnCity(Int yield, Int delta) {
    change_rate(*this, yield, &PlayerRates::own_post, delta);
}

// Linux XP2 RVA 0x2b96e70
Int Player::GetInternationalYieldModifier(Int yield) const {
    return read_rates(*this, yield).international_multiplier;
}

// Linux XP2 RVA 0x2b96ec0
void Player::ChangeInternationalYieldModifier(Int yield, Int delta) {
    change_rate(*this, yield, &PlayerRates::international_multiplier, delta);
}

// Linux XP2 RVA 0x2b96f30
Int Player::GetOriginYieldModifier(Int yield) const {
    return read_rates(*this, yield).origin_multiplier;
}

// Linux XP2 RVA 0x2b96f80
void Player::ChangeOriginYieldModifier(Int yield, Int delta) {
    change_rate(*this, yield, &PlayerRates::origin_multiplier, delta);
}

// Linux XP2 RVA 0x2b96ff0
Int Player::GetDestinationYieldModifier(Int yield) const {
    return read_rates(*this, yield).destination_multiplier;
}

// Linux XP2 RVA 0x2b97040
void Player::ChangeDestinationYieldModifier(Int yield, Int delta) {
    change_rate(*this, yield, &PlayerRates::destination_multiplier, delta);
}

// Linux XP2 RVA 0x2b971d0
Int Player::GetYieldForPlayer(Int yield, Int player) const {
    if (!within(player, 64)) return 0;
    return lookup(read_rates(*this, yield).per_player, player);
}

// Linux XP2 RVA 0x2b97250
void Player::ChangeYieldForPlayer(Int yield, Int player, Int delta) {
    if (within(player, 64) && within(yield, definitions.yields)) {
        auto& value = rates[yield].per_player[player];
        value = add(value, delta);
    }
}

// Linux XP2 RVA 0x2b972c0
Int Player::GetOriginYieldPerImprovementAtDestination(Int yield, Int improvement) const {
    if (!within(improvement, definitions.improvements)) return 0;
    return lookup(read_rates(*this, yield).origin_improvement, improvement);
}

// Linux XP2 RVA 0x2b97340
void Player::ChangeOriginYieldPerImprovementAtDestination(Int yield, Int improvement, Int delta) {
    if (within(improvement, definitions.improvements) && within(yield, definitions.yields)) {
        auto& value = rates[yield].origin_improvement[improvement];
        value = add(value, delta);
    }
}

// Linux XP2 RVA 0x2b973b0
Int Player::GetDestinationYieldPerImprovementAtDestination(Int yield, Int improvement) const {
    if (!within(improvement, definitions.improvements)) return 0;
    return lookup(read_rates(*this, yield).destination_improvement, improvement);
}

// Linux XP2 RVA 0x2b97430
void Player::ChangeDestinationYieldPerImprovementAtDestination(Int yield, Int improvement, Int delta) {
    if (within(improvement, definitions.improvements) && within(yield, definitions.yields)) {
        auto& value = rates[yield].destination_improvement[improvement];
        value = add(value, delta);
    }
}

// Linux XP2 RVA 0x2b974a0
Int Player::GetInternationalYieldPerImprovementAtOrigin(Int yield, Int improvement) const {
    if (!within(improvement, definitions.improvements)) return 0;
    return lookup(read_rates(*this, yield).local_improvement, improvement);
}

// Linux XP2 RVA 0x2b97520
void Player::ChangeInternationalYieldPerImprovementAtOrigin(Int yield, Int improvement, Int delta) {
    if (within(improvement, definitions.improvements) && within(yield, definitions.yields)) {
        auto& value = rates[yield].local_improvement[improvement];
        value = add(value, delta);
    }
}

// Linux XP2 RVA 0x2b97590
Int Player::GetYieldPerPathTile(Int yield) const {
    return read_rates(*this, yield).path_tile;
}

// Linux XP2 RVA 0x2b975e0
void Player::ChangeYieldPerPathTile(Int yield, Int delta) {
    change_rate(*this, yield, &PlayerRates::path_tile, delta);
}

// Linux XP2 RVA 0x2b97630
Int Player::GetYieldPerFollower(Int yield) const {
    return read_rates(*this, yield).per_follower;
}

// Linux XP2 RVA 0x2b976d0
void Player::ChangeYieldPerFollower(Int yield, Int delta) {
    change_rate(*this, yield, &PlayerRates::per_follower, delta);
}

// Linux XP2 RVA 0x2b97720
Int Player::GetOriginYieldPerTerrainForDomestic(Int yield, Int terrain) const {
    if (!within(terrain, definitions.terrains)) return 0;
    return lookup(read_rates(*this, yield).origin_domestic_terrain, terrain);
}

// Linux XP2 RVA 0x2b977a0
void Player::ChangeOriginYieldPerTerrainForDomestic(Int yield, Int terrain, Int delta) {
    if (within(terrain, definitions.terrains) && within(yield, definitions.yields)) {
        auto& value = rates[yield].origin_domestic_terrain[terrain];
        value = add(value, delta);
    }
}

// Linux XP2 RVA 0x2b97810
Int Player::GetDestinationYieldPerTerrainForDomestic(Int yield, Int terrain) const {
    if (!within(terrain, definitions.terrains)) return 0;
    return lookup(read_rates(*this, yield).destination_domestic_terrain, terrain);
}

// Linux XP2 RVA 0x2b97890
void Player::ChangeDestinationYieldPerTerrainForDomestic(Int yield, Int terrain, Int delta) {
    if (within(terrain, definitions.terrains) && within(yield, definitions.yields)) {
        auto& value = rates[yield].destination_domestic_terrain[terrain];
        value = add(value, delta);
    }
}

// Linux XP2 RVA 0x2b97900
Int Player::GetOriginYieldPerTerrainForInternational(Int yield, Int terrain) const {
    if (!within(terrain, definitions.terrains)) return 0;
    return lookup(read_rates(*this, yield).origin_international_terrain, terrain);
}

// Linux XP2 RVA 0x2b97980
void Player::ChangeOriginYieldPerTerrainForInternational(Int yield, Int terrain, Int delta) {
    if (within(terrain, definitions.terrains) && within(yield, definitions.yields)) {
        auto& value = rates[yield].origin_international_terrain[terrain];
        value = add(value, delta);
    }
}

// Linux XP2 RVA 0x2b979f0
Int Player::GetDestinationYieldPerTerrainForInternational(Int yield, Int terrain) const {
    if (!within(terrain, definitions.terrains)) return 0;
    return lookup(read_rates(*this, yield).destination_international_terrain, terrain);
}

// Linux XP2 RVA 0x2b97a70
void Player::ChangeDestinationYieldPerTerrainForInternational(Int yield, Int terrain, Int delta) {
    if (within(terrain, definitions.terrains) && within(yield, definitions.yields)) {
        auto& value = rates[yield].destination_international_terrain[terrain];
        value = add(value, delta);
    }
}

// Linux XP2 RVA 0x2b97ea0
Int Player::GetFlatYieldBonusForCityState(Int yield) const {
    return read_rates(*this, yield).city_state;
}

// Linux XP2 RVA 0x2b97ef0
void Player::ChangeFlatYieldBonusForCityState(Int yield, Int delta) {
    change_rate(*this, yield, &PlayerRates::city_state, delta);
}

// Linux XP2 RVA 0x2429480
CityID Unit::GetLastDestinationTradeCity() const { return destination; }

// Linux XP2 RVA 0x2c48670
bool Unit::IsOnActiveRoute(const Manager* game) const {
    return key != UnitID{} && game && origin != no_city && destination != no_city &&
        game->HasOutgoingRoute(origin, destination, key);
}

// Linux XP2 RVA 0x2c48750
void Unit::SetActiveRoute(CityID from, CityID to, const std::function<void(UnitID)>& report) {
    if (!valid(from) || !valid(to)) return;
    origin = from;
    destination = to;
    if (report) report(key);
}

// Linux XP2 RVA 0x2c117c0
void Route::Initialize(Int number, Int start, UnitID unit, CityID from, CityID to, Int yields) {
    id = number;
    turn = start;
    trader = unit;
    origin = from;
    destination = to;
    origin_bonus.assign(yields, 0);
    destination_bonus.assign(yields, 0);
    finalizing = false;
}

// Linux XP2 RVA 0x2c0db10
Int Route::GetID() const { return id; }

// Linux XP2 RVA 0x2bfd7f0
UnitID Route::GetTraderUnit() const { return trader; }

// Linux XP2 RVA 0x2c11a20
Int Route::GetResourceTypeAttached() const { return resource; }

// Linux XP2 RVA 0x2c11a30
Int Route::GetResourceAmountAttached() const { return resource_amount; }

// Linux XP2 RVA 0x2c11a40
void Route::SetResourceAttached(Int type, Int amount) {
    resource = type;
    resource_amount = amount;
}

// Linux XP2 RVA 0x2c0d2b0
void Route::SetFinalizing() { finalizing = true; }

// Linux XP2 RVA 0x2c11860
void Route::AdjustOriginYieldAmount(Int yield, Int delta) {
    if (static_cast<unsigned>(yield) < origin_bonus.size())
        origin_bonus[yield] = add(origin_bonus[yield], delta);
}

// Linux XP2 RVA 0x2c118c0
void Route::AdjustDestinationYieldAmount(Int yield, Int delta) {
    if (static_cast<unsigned>(yield) < destination_bonus.size())
        destination_bonus[yield] = add(destination_bonus[yield], delta);
}

// Linux XP2 RVA 0x2c11cb0
Int Route::GetOriginYieldBonus(Int yield) const {
    return static_cast<unsigned>(yield) < origin_bonus.size() ? origin_bonus[yield] : 0;
}

// Linux XP2 RVA 0x2c11d00
Int Route::GetDestinationYieldBonus(Int yield) const {
    return static_cast<unsigned>(yield) < destination_bonus.size() ? destination_bonus[yield] : 0;
}

// Linux XP2 RVA 0x2c11920
Int Route::GetOriginYieldAmount(Manager& game, Int yield) const {
    return game.CalculateTradeRouteOriginYield(origin, destination, yield, resource, false);
}

// Linux XP2 RVA 0x2c119a0
Int Route::GetDestinationYieldAmount(Manager& game, Int yield) const {
    return game.CalculateTradeRouteDestinationYield(origin, destination, yield, resource, false);
}

// Linux XP2 RVA 0x2bf9350
void Edge::AddNewRoute(const Route& value) {
    if (active) return;
    route = value;
    active = true;
    cursor = 0;
    forward = true;
    starts = add(starts, 1);
}

// Linux XP2 RVA 0x2bf9400
void Edge::RemoveCurrentRoute() {
    if (!active) return;
    active = false;
    ends = add(ends, 1);
}

// Linux XP2 RVA 0x2bf94a0
void Edge::AddNewPathFromCacheResult(const Map& map, const std::vector<PlotCoord>& nodes) {
    path.clear();
    if (nodes.size() < 2) return;
    for (auto it = nodes.rbegin(); it != nodes.rend(); ++it) {
        if (map.IsPlot(*it)) path.push_back(map.GetPlotIndex(*it));
    }
}

// Linux XP2 RVA 0x2bf9210
Int Edge::AdvancePathToNextPlot() {
    if (!IsValid() || !active || path.empty() || cursor < 0) return -1;
    if (static_cast<unsigned>(cursor) == path.size() - 1) forward = false;
    if (cursor == 0) forward = true;
    cursor = add(cursor, forward ? 1 : -1);
    return path.at(cursor);
}

// Linux XP2 RVA 0x2bf8520
Vertex::Vertex() = default;

// Linux XP2 RVA 0x2bf85e0
Vertex::Vertex(Kind type) : kind(type) {}

// Linux XP2 RVA 0x2bf85f0
Vertex::Vertex(CityID key) : kind(Kind::city), city(key) {}

// Linux XP2 RVA 0x2bf8620
Vertex::Vertex(UnitID key) : kind(Kind::unit), city{key.owner, key.id} {}

// Linux XP2 RVA 0x2bf8650
Vertex::Vertex(PlotCoord p) : kind(Kind::plot), city{p.x, static_cast<std::uint32_t>(p.y)} {}

// Linux XP2 RVA 0x2bf8670
Vertex::Vertex(Kind type, Int first, Int second)
    : kind(type), city{first, static_cast<std::uint32_t>(second)} {}

// Linux XP2 RVA 0x2bf8530
bool Vertex::IsValid() const { return kind != Kind::invalid; }

// Linux XP2 RVA 0x2bfe340
bool Vertex::operator==(const Vertex& other) const {
    return kind == other.kind && city == other.city;
}

// The second word is sign extended before OR. The hash routine at 0x20ea2f0
// consumes all eight bytes in little-endian order using a 32-bit accumulator.
// Linux XP2 RVA 0x2bf8540
std::uint32_t Vertex::GetHash() const {
    auto packed = (static_cast<std::uint64_t>(kind) << 48) |
        (static_cast<std::uint64_t>(city.owner) << 32) |
        static_cast<std::uint64_t>(static_cast<Int>(city.id));
    std::uint32_t hash = 0x811c9dc5;
    for (unsigned i = 0; i < 8; ++i) {
        hash = (hash ^ static_cast<std::uint8_t>(packed)) * 0x1000193u;
        packed >>= 8;
    }
    return hash;
}

// Linux XP2 RVA 0x2bf8680
Int Vertex::GetPlayer(const Manager* game) const {
    if (kind == Kind::city || kind == Kind::unit) return city.owner;
    if (kind == Kind::plot && game) {
        const auto hex = AsPlotCoord();
        if (const auto* plot = game->map.GetPlotAtHex(hex.x, hex.y))
            return game->Tile(plot->location)->owner;
    }
    return -1;
}

// Linux XP2 RVA 0x2bf86d0
CityID Vertex::AsCityID() const {
    return {static_cast<std::int16_t>(city.owner), city.id};
}

// Linux XP2 RVA 0x2bf86f0
UnitID Vertex::AsUnitID() const {
    return {static_cast<std::int16_t>(city.owner), city.id};
}

// Linux XP2 RVA 0x2bf8710
PlotCoord Vertex::AsPlotCoord() const { return {city.owner, static_cast<Int>(city.id)}; }

// Linux XP2 RVA 0x2bf8730
bool Vertex::HasActiveTradingPost(Int player, const Manager& game) const {
    if (kind != Kind::city) return false;
    const auto* record = trade::city(game, AsCityID());
    return record && record->HasActiveTradingPost(player, game);
}

// Linux XP2 RVA 0x2bf8780
Edge::Edge() = default;

// Linux XP2 RVA 0x2bf8cc0
Edge::Edge(const Edge& other) { *this = other; }

// Linux XP2 RVA 0x2bf9100
Edge& Edge::operator=(const Edge& other) { return Assign(other); }

// Copy the logical fields written and read by XP2. The target keeps its
// archive binding, which is not among the transferred fields.
// Linux XP2 RVA 0x2bf9110
Edge& Edge::Assign(const Edge& other) {
    id = other.id;
    route = other.route;
    active = other.active;
    starts = other.starts;
    ends = other.ends;
    path = other.path;
    cursor = other.cursor;
    forward = other.forward;
    origin = other.origin;
    destination = other.destination;
    return *this;
}

// Linux XP2 RVA 0x2bf9570
std::optional<std::uint64_t>& Edge::GetAutoArchive() { return archive_id; }

// Linux XP2 RVA 0x2bf84e0
void Edge::AttachAutoArchive() {
    archive_id = NotificationTarget{-1, 13, static_cast<std::uint32_t>(id)}.GetBits();
}

// Linux XP2 RVA 0x2bf92f0
void Edge::Initialize(Int number, const Vertex& from, const Vertex& to) {
    id = number;
    origin = from;
    destination = to;
    AttachAutoArchive();
}

// Linux XP2 RVA 0x2bfcc80
Int Edge::GetID() const { return id; }

// Linux XP2 RVA 0x2bf91c0
bool Edge::IsValid() const { return id != -1 && origin.IsValid() && destination.IsValid(); }

// Linux XP2 RVA 0x2bf9460
void Edge::AddNewPath(const Path& value) {
    path.clear();
    path = value;
}

// Linux XP2 RVA 0x2bf9740
Graph::Graph() = default;

// Linux XP2 RVA 0x2bf99c0
void Graph::Clear() {
    edges.clear();
    by_id.clear();
    outgoing.clear();
    incoming.clear();
    next_id = 0;
}

// Linux XP2 RVA 0x2bf99a0
void Graph::Initialize() {
    Clear();
    jobs.emplace();
}

// Linux XP2 RVA 0x2bf9aa0
void Graph::Uninitialize() {
    Clear();
    jobs.reset();
}

namespace {
std::optional<std::size_t> position(const Graph::Adjacency& index, Vertex from, Vertex to) {
    const auto row = index.find(from);
    if (row == index.end()) return {};
    const auto found = row->second.find(to);
    if (found == row->second.end()) return {};
    return found->second;
}

// Preserve the supplied adjacency order when visiting a single vertex.
template<class Visit>
void visit_routes(const Graph& graph, const Graph::Adjacency& index, Vertex vertex, Visit&& visit) {
    const auto found = index.find(vertex);
    if (found == index.end()) return;
    std::vector<std::size_t> order;
    order.reserve(found->second.size());
    for (const auto& entry : found->second) order.push_back(entry.second);
    std::ranges::sort(order);
    for (const auto i : order) {
        const auto& edge = graph.edges.at(i);
        if (edge.active) visit(edge.route);
    }
}
} // namespace

// Linux XP2 RVA 0x2bfc690
bool Graph::Validate() const {
    if (by_id.size() != edges.size()) return false;
    for (std::size_t i = 0; i < edges.size(); ++i) {
        const auto& edge = edges[i];
        const auto found = by_id.find(edge.id);
        if (found == by_id.end() || found->second != i) return false;
        const auto& from = edge.origin;
        const auto& to = edge.destination;
        if (position(outgoing, from, to) != i || position(incoming, to, from) != i) return false;
    }
    auto count = [](const Adjacency& index) {
        std::size_t n = 0;
        for (const auto& row : index) n += row.second.size();
        return n;
    };
    return count(outgoing) == by_id.size() && count(incoming) == by_id.size();
}

// Linux XP2 RVA 0x2bfc5f0
Edge* Graph::EditEdge(Int id) {
    const auto found = by_id.find(id);
    return found == by_id.end() ? nullptr : &edges.at(found->second);
}

// Linux XP2 RVA 0x2bfc340
Edge* Graph::EditEdge(Vertex from, Vertex to) {
    const auto i = position(outgoing, from, to);
    return i ? &edges.at(*i) : nullptr;
}

// Linux XP2 RVA 0x2bfc2d0
Edge* Graph::EditEdge(CityID from, CityID to) {
    return EditEdge(Vertex(from), Vertex(to));
}

// Linux XP2 RVA 0x2bfc440
Edge* Graph::AddEdge(Vertex from, Vertex to) {
    if (GetEdge(from, to)) return nullptr;
    const auto i = edges.size();
    auto& edge = edges.emplace_back();
    edge.Initialize(next_id, from, to);
    next_id = add(next_id, 1);
    by_id[edge.GetID()] = i;
    outgoing[from][to] = i;
    incoming[to][from] = i;
    return &edge;
}

// Linux XP2 RVA 0x2bfc3d0
Edge* Graph::AddEdge(CityID from, CityID to) {
    return AddEdge(Vertex(from), Vertex(to));
}

// Linux XP2 RVA 0x2bfbe00
bool Graph::RemoveEdgeByID(Int id) {
    const auto found = by_id.find(id);
    if (found == by_id.end()) return false;
    const auto i = found->second;
    const auto& edge = edges.at(i);
    outgoing[edge.origin].erase(edge.destination);
    incoming[edge.destination].erase(edge.origin);
    by_id.erase(found);
    edges.erase(edges.begin() + i);
    for (auto j = i; j < edges.size(); ++j) {
        const auto& shifted = edges[j];
        by_id[shifted.id] = j;
        outgoing[shifted.origin][shifted.destination] = j;
        incoming[shifted.destination][shifted.origin] = j;
    }
    return true;
}

// Linux XP2 RVA 0x2bfbb70
void Graph::AddPath(CityID from, CityID to, const Path& path) {
    auto* edge = EditEdge(Vertex(from), Vertex(to));
    if (!edge) edge = AddEdge(Vertex(from), Vertex(to));
    if (edge) edge->AddNewPath(path);
}

// Linux XP2 RVA 0x2bfb680
void Graph::AddRouteToCity(CityID from, CityID to, const Route& route) {
    AddRoute(from, to, route);
}

// Linux XP2 RVA 0x2bfb700
void Graph::AddRoute(CityID from, CityID to, const Route& route) {
    auto* edge = EditEdge(from, to);
    if (edge && !edge->path.empty()) edge->AddNewRoute(route);
}

// Linux XP2 RVA 0x2bfb890
Route* Graph::EditRoute(CityID from, CityID to) {
    return EditRoute(Vertex(from), Vertex(to));
}

// Linux XP2 RVA 0x2bfb900
Route* Graph::EditRoute(Vertex from, Vertex to) {
    auto* edge = EditEdge(from, to);
    return edge && edge->active ? &edge->route : nullptr;
}

// Linux XP2 RVA 0x2bfc1d0
const Edge* Graph::GetEdge(CityID from, CityID to) const {
    return GetEdge(Vertex(from), Vertex(to));
}

// Linux XP2 RVA 0x2bfc240
const Edge* Graph::GetEdge(Vertex from, Vertex to) const {
    const auto i = position(outgoing, from, to);
    return i ? &edges.at(*i) : nullptr;
}

// Linux XP2 RVA 0x2bfb930
const Route* Graph::GetRoute(CityID from, CityID to) const {
    return GetRoute(Vertex(from), Vertex(to));
}

// Linux XP2 RVA 0x2bfb9a0
const Route* Graph::GetRoute(Vertex from, Vertex to) const {
    const auto* edge = GetEdge(from, to);
    return edge && edge->active ? &edge->route : nullptr;
}

// Linux XP2 RVA 0x2bfb9d0
Int Graph::CountRouteToCityStarts(CityID from, CityID to) const {
    return CountRouteStarts(Vertex(from), Vertex(to));
}

// Linux XP2 RVA 0x2bfba40
Int Graph::CountRouteStarts(Vertex from, Vertex to) const {
    const auto* edge = GetEdge(from, to);
    return edge ? edge->starts : 0;
}

// Linux XP2 RVA 0x2bfba60
Int Graph::CountRouteToCityCompletions(CityID from, CityID to) const {
    return CountRouteCompletions(Vertex(from), Vertex(to));
}

// Linux XP2 RVA 0x2bfbad0
Int Graph::CountRouteCompletions(Vertex from, Vertex to) const {
    const auto* edge = GetEdge(from, to);
    return edge ? edge->ends : 0;
}

// Linux XP2 RVA 0x2bfc680
bool Graph::HasPath(CityID from, CityID to) const {
    return GetPath(from, to) != nullptr;
}

// Linux XP2 RVA 0x2bfbc50
const Path* Graph::GetPath(CityID from, CityID to) const {
    const auto* edge = GetEdge(from, to);
    return edge && !edge->path.empty() ? &edge->path : nullptr;
}

// Linux XP2 RVA 0x2bfb740
bool Graph::HasRouteToCity(CityID from, CityID to) const {
    return HasRoute(from, to);
}

// Linux XP2 RVA 0x2bfb7c0
bool Graph::HasRouteToCity(CityID from, CityID to, UnitID trader) const {
    return HasRoute(from, to, trader);
}

// Linux XP2 RVA 0x2bfb7b0
bool Graph::HasRoute(CityID from, CityID to) const {
    return GetRoute(from, to) != nullptr;
}

// Linux XP2 RVA 0x2bfb850
bool Graph::HasRoute(CityID from, CityID to, UnitID trader) const {
    auto* route = GetRoute(from, to);
    return route && route->trader == trader;
}

// Linux XP2 RVA 0x2bf9ad0
bool Graph::RemoveRouteByCityPair(CityID from, CityID to, CityRouteInfo& removed) {
    auto* edge = EditEdge(from, to);
    if (!edge || !edge->active) return false;
    removed.route = edge->route;
    removed.origin = from;
    removed.destination = to;
    edge->RemoveCurrentRoute();
    return true;
}

namespace {
void copy_removed(Edge& edge, CityRouteInfo& removed) {
    removed.route = edge.route;
    removed.origin = edge.origin.AsCityID();
    removed.destination = edge.destination.AsCityID();
    edge.RemoveCurrentRoute();
}
} // namespace

// Linux XP2 RVA 0x2bf9dc0
void Graph::RemoveRouteByUnit(UnitID unit, CityRouteInfo& removed) {
    for (auto& edge : edges) {
        if (edge.active && edge.route.GetTraderUnit() == unit) {
            copy_removed(edge, removed);
            return;
        }
    }
}

// Linux XP2 RVA 0x2bf9f00
void Graph::RemoveRoutesByCity(CityID key, std::vector<CityRouteInfo>& removed) {
    for (auto& edge : edges)
        if (edge.active && (edge.origin == Vertex(key) || edge.destination == Vertex(key)))
            copy_removed(edge, removed.emplace_back());
}

// Linux XP2 RVA 0x2bfa0c0
void Graph::RemoveRoutesByPlayer(Int player, std::vector<CityRouteInfo>& removed) {
    for (auto& edge : edges)
        if (edge.active && (edge.origin.GetPlayer() == player || edge.destination.GetPlayer() == player))
            copy_removed(edge, removed.emplace_back());
}

// Linux XP2 RVA 0x2bf9c20
void Graph::RemoveRoutesByPlayerPair(Int from, Int to, std::vector<CityRouteInfo>& removed) {
    for (auto& edge : edges) {
        if (edge.origin.GetPlayer() != from || edge.destination.GetPlayer() != to || !edge.active) continue;
        copy_removed(edge, removed.emplace_back());
    }
}

// Linux XP2 RVA 0x20e3620
CityID Route::GetOriginCity() const { return origin; }

// Linux XP2 RVA 0x20e35b0
CityID Route::GetDestinationCity() const { return destination; }

// Linux XP2 RVA 0x2bfa270
bool Graph::HasActiveRoute(Int index) const {
    for (const auto& edge : edges)
        if (edge.active && std::ranges::find(edge.path, index) != edge.path.end()) return true;
    return false;
}

// Linux XP2 RVA 0x2c0bc00
bool Manager::HasActiveRoute(const Map::Plot& plot) const {
    return HasActiveRoute(plot.GetIndex(map));
}

// Linux XP2 RVA 0x2c0bc20
bool Manager::HasActiveRoute(Int index) const {
    return graph.HasActiveRoute(index);
}

// Linux XP2 RVA 0x2c0bc30
bool Manager::HasActiveRoute(PlotCoord plot) const {
    return HasActiveRoute(map.GetPlotIndex(plot));
}

// Linux XP2 RVA 0x2bfa340
std::uint64_t Graph::GetPlotRouteConnectivity(const Manager& game, PlotCoord plot) const {
    const auto& map = game.map;
    const Int index = map.GetPlotIndex(plot);
    std::uint64_t bits = 0;
    auto direction = [&](Int first, Int second) {
        Int neighbor = first == index ? second : first;
        if (game.effects.portal_source && map.GetPlotDistance(first, second) != 1 &&
            lookup(game.plots, first).portal && lookup(game.plots, second).portal) {
            if (const auto source = game.effects.portal_source(first, second)) neighbor = *source;
        }
        return map.GetDirectionToPlot(index, neighbor);
    };
    for (const auto& edge : edges) {
        if (edge.path.size() < 2) continue;
        for (std::size_t i = 0; i < edge.path.size(); ++i) {
            if (edge.path[i] != index) continue;
            if (edge.ends == 0 && (!edge.active || (edge.forward && i >= static_cast<unsigned>(edge.cursor))))
                continue;
            if (!i || i + 1 == edge.path.size()) {
                const auto neighbor = edge.path[i ? i - 1 : 1];
                const auto code = (map.GetDirectionToPlot(index, neighbor) + 1) & 7;
                bits |= std::uint64_t(code | (edge.active ? 8 : 0)) << 60;
                continue;
            }
            const Int before = direction(edge.path[i - 1], index);
            const Int after = direction(index, edge.path[i + 1]);
            if (before == after) continue;
            const Int shift = 10 * before + 2 * (after - (before < after));
            bits |= std::uint64_t(edge.active ? 1 : 3) << (shift & 63);
        }
    }
    return bits;
}

// Linux XP2 RVA 0x2c0bc60
std::uint64_t Manager::GetPlotRouteConnectivity(PlotCoord plot) const {
    return graph.GetPlotRouteConnectivity(*this, plot);
}

// Linux XP2 RVA 0x2bfa860
void Graph::IterateRoutes(const std::function<void(const Route&)>& visit) const {
    for (const auto& edge : edges)
        if (edge.active) visit(edge.route);
}

// Linux XP2 RVA 0x2c66d40
void Manager::IterateRoutes(const std::function<void(const Route&)>& visit) const {
    graph.IterateRoutes(visit);
}

// Linux XP2 RVA 0x2bfa910
void Graph::IterateOutgoingRoutes(CityID city, const std::function<void(const Route&)>& visit) const {
    visit_routes(*this, outgoing, Vertex(city), visit);
}

// Linux XP2 RVA 0x20e0820
void Manager::IterateOutgoingRoutes(CityID city, const std::function<void(const Route&)>& visit) const {
    graph.IterateOutgoingRoutes(city, visit);
}

// Linux XP2 RVA 0x28c79d0
CityTrade::CityTrade() : key(no_city), posts(64, false) {}

CityTrade::CityTrade(CityID parent, Int location, Int yields) : CityTrade() {
    plot = location;
    Initialize(parent, yields);
}

// Linux XP2 RVA 0x28c77e0
void CityTrade::InitializeLists(Int yields) {
    // All fourteen vectors resize together and retain their common prefix.
    rates.resize(yields);
}

// Linux XP2 RVA 0x28c7ce0
void CityTrade::Initialize(CityID parent, Int yields) {
    key = parent;
    InitializeLists(yields);
}

// Linux XP2 RVA 0x28c8b10
CityID CityTrade::GetCity() const { return key; }

// Linux XP2 RVA 0x2bfaa70
void Graph::IterateIncomingRoutes(CityID city, const std::function<void(const Route&)>& visit) const {
    visit_routes(*this, incoming, Vertex(city), visit);
}

// Linux XP2 RVA 0x20e07c0
void Manager::IterateIncomingRoutes(CityID city, const std::function<void(const Route&)>& visit) const {
    graph.IterateIncomingRoutes(city, visit);
}

// Linux XP2 RVA 0x28c7d80
void CityTrade::IterateIncomingRoutes(const Manager* game, const std::function<void(const Route&)>& visit) const {
    if (game) game->IterateIncomingRoutes(GetCity(), visit);
}

// Linux XP2 RVA 0x2c0b970
Int Manager::CountOutgoingRoutes(CityID city) const {
    return graph.CountOutgoingRoutes(city);
}

// Linux XP2 RVA 0x2c0ba90
Int Manager::CountIncomingRoutes(CityID city) const {
    return graph.CountIncomingRoutes(city);
}

// Linux XP2 RVA 0x28c7de0
Int CityTrade::CountOutgoingRoutes(const Manager* game) const {
    return game ? game->CountOutgoingRoutes(GetCity()) : 0;
}

// Linux XP2 RVA 0x28c7e30
Int CityTrade::CountIncomingRoutes(const Manager* game) const {
    return game ? game->CountIncomingRoutes(GetCity()) : 0;
}

namespace {
const CityRates& read_rates(const CityTrade& city, Int yield) {
    static const CityRates empty{};
    return static_cast<unsigned>(yield) < city.rates.size() ? city.rates[yield] : empty;
}

void change_rate(CityTrade& city, Int yield, Int CityRates::*field, Int delta) {
    if (static_cast<unsigned>(yield) >= city.rates.size()) return;
    auto& value = city.rates[yield].*field;
    value = add(value, delta);
}
} // namespace

// Linux XP2 RVA 0x28c7e80
Int CityTrade::GetFlatYieldBonusToOthersForDomestic(Int yield) const {
    return read_rates(*this, yield).give_domestic;
}

// Linux XP2 RVA 0x28c7ed0
void CityTrade::ChangeFlatYieldBonusToOthersForDomestic(Int yield, Int delta) {
    change_rate(*this, yield, &CityRates::give_domestic, delta);
}

// Linux XP2 RVA 0x28c7f10
Int CityTrade::GetFlatYieldBonusToOthers(Int yield) const {
    return read_rates(*this, yield).give_foreign;
}

// Linux XP2 RVA 0x28c7f60
void CityTrade::ChangeFlatYieldBonusToOthers(Int yield, Int delta) {
    change_rate(*this, yield, &CityRates::give_foreign, delta);
}

// Linux XP2 RVA 0x28c7fa0
Int CityTrade::GetFlatYieldBonusFromOthers(Int yield) const {
    return read_rates(*this, yield).receive_foreign;
}

// Linux XP2 RVA 0x28c7ff0
void CityTrade::ChangeFlatYieldBonusFromOthers(Int yield, Int delta) {
    change_rate(*this, yield, &CityRates::receive_foreign, delta);
}

// Linux XP2 RVA 0x28c8030
Int CityTrade::GetFlatYieldBonusForDomestic(Int yield) const {
    return read_rates(*this, yield).domestic;
}

// Linux XP2 RVA 0x28c8080
void CityTrade::ChangeFlatYieldBonusForDomestic(Int yield, Int delta) {
    change_rate(*this, yield, &CityRates::domestic, delta);
}

// Linux XP2 RVA 0x28c80c0
Int CityTrade::GetFlatYieldBonusForInternational(Int yield) const {
    return read_rates(*this, yield).international;
}

// Linux XP2 RVA 0x28c8110
void CityTrade::ChangeFlatYieldBonusForInternational(Int yield, Int delta) {
    change_rate(*this, yield, &CityRates::international, delta);
}

// Linux XP2 RVA 0x28c8150
Int CityTrade::GetYieldPerLocalBonusResourceForDomestic(Int yield) const {
    return read_rates(*this, yield).domestic_bonus;
}

// Linux XP2 RVA 0x28c81a0
void CityTrade::ChangeYieldPerLocalBonusResourceForDomestic(Int yield, Int delta) {
    change_rate(*this, yield, &CityRates::domestic_bonus, delta);
}

// Linux XP2 RVA 0x28c81e0
Int CityTrade::GetYieldPerLocalBonusResourceForInternational(Int yield) const {
    return read_rates(*this, yield).foreign_bonus;
}

// Linux XP2 RVA 0x28c8230
void CityTrade::ChangeYieldPerLocalBonusResourceForInternational(Int yield, Int delta) {
    change_rate(*this, yield, &CityRates::foreign_bonus, delta);
}

// Linux XP2 RVA 0x28c8270
Int CityTrade::GetYieldPerDestinationLuxuryResourceForInternational(Int yield) const {
    return read_rates(*this, yield).foreign_destination_luxury;
}

// Linux XP2 RVA 0x28c82c0
void CityTrade::ChangeYieldPerDestinationLuxuryResourceForInternational(Int yield, Int delta) {
    change_rate(*this, yield, &CityRates::foreign_destination_luxury, delta);
}

// Linux XP2 RVA 0x28c8300
Int CityTrade::GetYieldPerLocalLuxuryResourceForInternational(Int yield) const {
    return read_rates(*this, yield).foreign_luxury;
}

// Linux XP2 RVA 0x28c8350
void CityTrade::ChangeYieldPerLocalLuxuryResourceForInternational(Int yield, Int delta) {
    change_rate(*this, yield, &CityRates::foreign_luxury, delta);
}

// Linux XP2 RVA 0x28c8390
Int CityTrade::GetYieldPerDestinationStrategicResourceForDomestic(Int yield) const {
    return read_rates(*this, yield).domestic_destination_strategic;
}

// Linux XP2 RVA 0x28c83e0
void CityTrade::ChangeYieldPerDestinationStrategicResourceForDomestic(Int yield, Int delta) {
    change_rate(*this, yield, &CityRates::domestic_destination_strategic, delta);
}

// Linux XP2 RVA 0x28c8420
Int CityTrade::GetYieldPerDestinationStrategicResourceForInternational(Int yield) const {
    return read_rates(*this, yield).foreign_destination_strategic;
}

// Linux XP2 RVA 0x28c8470
void CityTrade::ChangeYieldPerDestinationStrategicResourceForInternational(Int yield, Int delta) {
    change_rate(*this, yield, &CityRates::foreign_destination_strategic, delta);
}

// Linux XP2 RVA 0x28c84b0
Int CityTrade::GetYieldPerLocalStrategicResourceForInternational(Int yield) const {
    return read_rates(*this, yield).foreign_strategic;
}

// Linux XP2 RVA 0x28c8500
void CityTrade::ChangeYieldPerLocalStrategicResourceForInternational(Int yield, Int delta) {
    change_rate(*this, yield, &CityRates::foreign_strategic, delta);
}

// Linux XP2 RVA 0x28c8540
Int CityTrade::GetYieldPerMajorTradePartner(Int yield) const {
    return read_rates(*this, yield).per_major_partner;
}

// Linux XP2 RVA 0x28c8590
void CityTrade::ChangeYieldPerMajorTradePartner(Int yield, Int delta) {
    change_rate(*this, yield, &CityRates::per_major_partner, delta);
}

// Linux XP2 RVA 0x28c87e0
Int CityTrade::GetNumForeignRoutesPassingThrough() const { return foreign_routes; }

// Linux XP2 RVA 0x28c87f0
void CityTrade::ChangeYieldFromForeignRoutesPassingThrough(Int yield, Int delta) {
    change_rate(*this, yield, &CityRates::per_foreign_route, delta);
}

// Linux XP2 RVA 0x28c7d20
void CityTrade::IterateOutgoingRoutes(const Manager* game, const std::function<void(const Route&)>& visit) const {
    if (game) game->IterateOutgoingRoutes(GetCity(), visit);
}

// Linux XP2 RVA 0x2427e40
Int Manager::CountTempRoutes() const { return static_cast<Int>(temporary.size()); }

// Linux XP2 RVA 0x2c0c890
void Manager::IterateTempRoutes(const std::function<void(const Route&)>& visit) const {
    for (const auto& route : temporary) visit(route);
}

// Linux XP2 RVA 0x2bfabd0
Int Graph::CountOutgoingRoutes(CityID city) const {
    return CountOutgoingRoutes(Vertex(city));
}

// Linux XP2 RVA 0x2bfac10
Int Graph::CountOutgoingRoutes(Vertex v) const {
    const auto row = outgoing.find(v);
    if (row == outgoing.end()) return 0;
    Int n = 0;
    for (const auto& entry : row->second) if (edges.at(entry.second).active) ++n;
    return n;
}

// Linux XP2 RVA 0x2bfad00
Int Graph::CountIncomingRoutes(CityID city) const {
    return CountIncomingRoutes(Vertex(city));
}

// Linux XP2 RVA 0x2bfad40
Int Graph::CountIncomingRoutes(Vertex v) const {
    const auto row = incoming.find(v);
    if (row == incoming.end()) return 0;
    Int n = 0;
    for (const auto& entry : row->second) if (edges.at(entry.second).active) ++n;
    return n;
}

// Linux XP2 RVA 0x2bfae30
Int Graph::CountOutgoingRoutesYield(Manager& game, CityID city, Int yield) const {
    return CountOutgoingRoutesYield(game, Vertex(city), yield);
}

// Linux XP2 RVA 0x2bfae90
Int Graph::CountOutgoingRoutesYield(Manager& game, Vertex v, Int yield) const {
    Int total = 0;
    visit_routes(*this, outgoing, v, [&](const Route& route) {
        total = add(total, route.GetOriginYieldAmount(game, yield));
    });
    return total;
}

// Linux XP2 RVA 0x2bfafb0
Int Graph::CountIncomingRoutesYield(Manager& game, CityID city, Int yield) const {
    return CountIncomingRoutesYield(game, Vertex(city), yield);
}

// Linux XP2 RVA 0x2bfb010
Int Graph::CountIncomingRoutesYield(Manager& game, Vertex v, Int yield) const {
    Int total = 0;
    visit_routes(*this, incoming, v, [&](const Route& route) {
        total = add(total, route.GetDestinationYieldAmount(game, yield));
    });
    return total;
}

// Linux XP2 RVA 0x2bfb130
void Graph::UpdatePathsFromCity(Manager& game, CityID from) {
    UpdatePaths(game, from, from.owner);
}

// Linux XP2 RVA 0x28c85d0
bool CityTrade::HasActiveTradingPost(Int owner, const Manager& game) const {
    return static_cast<unsigned>(owner) < posts.size() && game.players.contains(key.owner) &&
        !game.players.at(key.owner).war.contains(owner) && posts[owner];
}

// Linux XP2 RVA 0x28c8680
bool CityTrade::HasInactiveTradingPost(Int owner, const Manager& game) const {
    return static_cast<unsigned>(owner) < posts.size() && !HasActiveTradingPost(owner, game) && posts[owner];
}

// Linux XP2 RVA 0x28c86d0
void CityTrade::SetHasConstructedTradingPost(Int owner, bool value, Manager* game) {
    if (static_cast<unsigned>(owner) >= posts.size() || posts[owner] == value) return;
    posts[owner] = value;
    // A found-city record and the manager can expose two views of one native city.
    if (game) {
        if (auto* view = city(*game, GetCity()); view && view != this)
            view->SetHasConstructedTradingPost(owner, value, nullptr);
    }
    if (game && game->game_signals) game->game_signals->trading_post_changed.Emit(GetCity(), owner, value);
    if (game && game->effects.post_changed) game->effects.post_changed(GetCity(), owner, value);
}

// Linux XP2 RVA 0x28c8830
void CityTrade::ChangeNumForeignRoutesPassingThrough(Int delta) {
    foreign_routes = std::max(0, add(foreign_routes, delta));
}

// Linux XP2 RVA 0x2c05300
Manager::Manager(const Map& world) : map(world) {}

// Linux XP2 RVA 0x2c054f0
Manager::~Manager() {
    for (auto it = subscriptions.rbegin(); it != subscriptions.rend(); ++it)
        if (*it) (*it)();
}

// Linux XP2 RVA 0x2c05590
void Manager::Initialize(Signals* game) {
    if (signals) UnsubscribeFromSignals();
    signals = game;
    next_id = 0;
    graph.Initialize();
    SubscribeToSignals();
}

// Linux XP2 RVA 0x2c05670
void Manager::SubscribeToSignals() {
    if (!signals || subscriptions.front()) return;
    subscriptions[0] = signals->unit_destroyed.Subscribe([this](const Unit* u) { OnUnitDestroyed(u); });
    subscriptions[1] = signals->city_destroyed.Subscribe([this](const CityTrade* c) { OnCityDestroyed(c); });
    subscriptions[2] = signals->player_destroyed.Subscribe([this](const Player* p) { OnPlayerDestroyed(p); });
    subscriptions[3] = signals->war_declared.Subscribe(
        [this](const Player* a, const Player* b, Int type, bool flag) { OnWarDeclared(a, b, type, flag); });
}

// Linux XP2 RVA 0x2c058a0
void Manager::Uninitialize() {
    next_id = 0;
    graph.Uninitialize();
    UnsubscribeFromSignals();
}

// Linux XP2 RVA 0x2c058e0
void Manager::UnsubscribeFromSignals() {
    if (!signals) return;
    for (auto& unsubscribe : subscriptions) {
        if (unsubscribe) unsubscribe();
        unsubscribe = {};
    }
}

// Linux XP2 RVA 0x2c05930
void Manager::Reset() {
    auto* game = signals;
    Uninitialize();
    Initialize(game);
}

// Linux XP2 RVA 0x2c0c1d0
void Manager::OnUnitDestroyed(const Unit* unit) {
    if (!unit || !signals || signals->uninitializing) return;
    const auto& player = players.at(unit->key.owner);
    if (player.scratch || player.observer || !unit->definition || !unit->trader) return;
    CityRouteInfo removed;
    graph.RemoveRouteByUnit(unit->key, removed);
    CleanupRemovedRoute(removed, false, 3);
}

// Linux XP2 RVA 0x2c0c2d0
void Manager::OnCityDestroyed(const CityTrade* destroyed) {
    if (!destroyed || !signals || signals->uninitializing) return;
    std::vector<CityRouteInfo> removed;
    graph.RemoveRoutesByCity(destroyed->key, removed);
    CleanupRemovedRoutes(removed, true, 4);

    Int best = std::numeric_limits<Int>::max(), target = -1;
    for (const auto& candidate : cities) {
        if (candidate.key.owner != destroyed->key.owner || candidate.key == destroyed->key ||
            candidate.delayed_death) continue;
        const auto distance = map.GetPlotDistance(destroyed->plot, candidate.plot);
        if (distance < best) {
            best = distance;
            target = candidate.plot;
        }
    }
    if (!map.IsPlot(target)) return;
    players.at(destroyed->key.owner).ForEachUnit([&](Unit& unit) {
        if (unit.plot != destroyed->plot || !unit.definition || !unit.trader || unit.IsOnActiveRoute(this))
            return;
        place(*this, unit, target, 0);
        if (effects.reset_operations) effects.reset_operations(unit.key);
        unit.can_move = false;
    });
}

// Linux XP2 RVA 0x2c0c600
void Manager::OnPlayerDestroyed(const Player* player) {
    if (!player || !signals || signals->uninitializing) return;
    std::vector<CityRouteInfo> removed;
    graph.RemoveRoutesByPlayer(player->GetPlayer(), removed);
    CleanupRemovedRoutes(removed, true, 5);
}

// Linux XP2 RVA 0x2c0c690
void Manager::OnWarDeclared(const Player* first, const Player* second, Int, bool) {
    if (!first || !second) return;
    std::vector<CityRouteInfo> removed;
    graph.RemoveRoutesByPlayerPair(first->GetPlayer(), second->GetPlayer(), removed);
    graph.RemoveRoutesByPlayerPair(second->GetPlayer(), first->GetPlayer(), removed);
    CleanupRemovedRoutes(removed, true, 6);
}

// Linux XP2 RVA 0x2b95c50
void Manager::DoTurnActivate(Int owner) {
    players.at(owner).ForEachUnit([&](const Unit& unit) {
        if (!unit.delayed_death && unit.definition && unit.trader && !unit.IsOnActiveRoute(this))
            UpdatePathsForIdleTrader(unit);
    });
}

// Linux XP2 RVA 0x2c07d30
void Manager::UpdatePathsForIdleTrader(const Unit& unit) {
    if (unit.delayed_death || !unit.definition || !unit.trader || unit.IsOnActiveRoute(this)) return;
    const auto* here = at_plot(*this, unit.plot);
    if (here && here->key.owner == unit.key.owner) graph.UpdatePathsFromCity(*this, here->key);
}

// Linux XP2 RVA 0x2b95d30
void Manager::CheckCapacityNotification(Int owner) {
    auto& player = players.at(owner);
    const Int capacity = player.capacity;
    if (capacity == player.last_capacity) return;
    if (capacity > 0 && capacity > player.last_capacity) {
        const auto used = player.GetPlayer() == owner ? player.CountOutgoingRoutes(this)
                                                     : CountOutgoingRoutes(owner);
        if (capacity > used && effects.available_capacity) effects.available_capacity(owner);
    }
    player.last_capacity = player.capacity;
}

// Linux XP2 RVA 0x2c08190
Int Manager::CountOutgoingRoutes(Int owner) const {
    Int n = 0;
    for (const auto& c : cities) if (c.key.owner == owner) n = add(n, graph.CountOutgoingRoutes(c.key));
    return n;
}

// Linux XP2 RVA 0x2c0b9a0
Int Manager::CountOutgoingRoutesTo(CityID from, Int other) const {
    Int n = 0;
    for (const auto& c : cities) if (c.key.owner == other && HasOutgoingRoute(from, c.key)) ++n;
    return n;
}

// Linux XP2 RVA 0x2c0bac0
Int Manager::CountOutgoingMajorTradingPartners(CityID key) const {
    if (!valid(key)) return 0;
    Int n = 0;
    for (const auto& [owner, player] : players) {
        if (owner != key.owner && player.alive && player.major && CountOutgoingRoutesTo(key, owner) > 0)
            ++n;
    }
    return n;
}

// Linux XP2 RVA 0x2c0bb80
Int Manager::CountOutgoingMajorTradingPartners(Int owner) const {
    if (owner == -1) return 0;
    Int n = 0;
    for (const auto& [other, player] : players) {
        if (other != owner && player.alive && player.major &&
            diplomacy::CountOutgoingRoutesTo(*this, owner, other) > 0) ++n;
    }
    return n;
}

// Linux XP2 RVA 0x2c06c10
bool Manager::HasOutgoingRoute(CityID from, CityID to) const {
    return graph.HasRouteToCity(from, to);
}

// Linux XP2 RVA 0x2c0b900
bool Manager::HasOutgoingRoute(CityID from, CityID to, UnitID unit) const {
    return graph.HasRouteToCity(from, to, unit);
}

// Linux XP2 RVA 0x2c07e90
bool Manager::IsRouteAllowed(CityID from, CityID to, bool ignore_capacity) const {
    if (from == to) return false;
    const auto* a = city(*this, from);
    const auto* b = city(*this, to);
    if (!a || !b) return false;
    const auto& source = players.at(from.owner);
    const auto& target = players.at(to.owner);
    if (from.owner == to.owner) {
        if (source.IsDomesticTradeDisabled()) return false;
    } else {
        if (!source.met.contains(to.owner) || source.war.contains(to.owner)) return false;
        if ((source.major || target.major) &&
            (source.IsInternationalMajorsTradeDisabled() || target.IsInternationalMajorsTradeDisabled()))
            return false;
        if ((!source.major || !target.major) &&
            (source.IsInternationalMinorsTradeDisabled() || target.IsInternationalMinorsTradeDisabled()))
            return false;
    }
    if (!source.revealed.contains(a->plot) || (source.major && !source.revealed.contains(b->plot)))
        return false;
    if (HasOutgoingRoute(from, to)) return false;
    return ignore_capacity || CountOutgoingRoutes(from.owner) < source.capacity;
}

// Linux XP2 RVA 0x2c08110
bool Manager::HasAnyPath(CityID from, CityID to) const {
    return HasExistingPath(from, to) || HasNewPath(from, to);
}

// Linux XP2 RVA 0x2c07e00
bool Manager::CanStartRoute(CityID from, CityID to, bool ignore_capacity) const {
    return IsRouteAllowed(from, to, ignore_capacity) && HasAnyPath(from, to);
}

// Linux XP2 RVA 0x2c08270
bool Manager::FindPotentialRouteDestinations(const Unit& unit, std::vector<std::uint32_t>* out) const {
    if (out) out->clear();
    if (!unit.definition || !unit.trader) return false;
    const auto* origin = at_plot(*this, unit.plot);
    if (!origin || origin->key.owner != unit.key.owner) return false;
    for (const auto& destination : cities) {
        const auto& player = players.at(destination.key.owner);
        if (!player.alive || player.barbarian ||
            !CanStartRoute(origin->key, destination.key, false) || !map.IsPlot(destination.plot)) continue;
        if (!out) return true;
        out->push_back(destination.plot);
    }
    // Only the early exit at 0x2c08495 returns true, even for a populated list.
    return false;
}

// Linux XP2 RVA 0x2c06120
bool Manager::CanStartRouteWithResource(CityID from, CityID to, Int resource) const {
    return CanStartRoute(from, to, false) && city(*this, from) && resource == -1;
}

// Linux XP2 RVA 0x2430020
Route* Manager::EditRoute(CityID from, CityID to) {
    return graph.EditRoute(from, to);
}

// Linux XP2 RVA 0x2430070
const Route* Manager::GetRoute(CityID from, CityID to) const {
    return graph.GetRoute(from, to);
}

// Linux XP2 RVA 0x2c0c8d0
const Route* Manager::GetTempRoute(CityID from, CityID to) const {
    for (const auto& route : temporary)
        if (route.GetOriginCity() == from && route.GetDestinationCity() == to) return &route;
    return nullptr;
}

// Linux XP2 RVA 0x2c064a0
Route* Manager::EditTempRoute(CityID from, CityID to) {
    for (auto& r : temporary) if (r.origin == from && r.destination == to) return &r;
    return nullptr;
}

// Linux XP2 RVA 0x2c0ab70
Route& Manager::CreateTempRoute(CityID from, CityID to, Int) {
    auto& route = temporary.emplace_back(yield_count);
    route.Initialize(-1, turn, {}, from, to, yield_count);
    return route;
}

// Linux XP2 RVA 0x2c06540
void Manager::DestroyTempRoute(const Route& route) {
    for (auto& current : temporary) {
        if (current.GetID() == route.GetID()) {
            current = temporary.back();
            temporary.pop_back();
            return;
        }
    }
}

// Linux XP2 RVA 0x2c05a00
bool Manager::StartRoute(Unit& unit, CityID from, CityID to, Int resource) {
    auto* destination = city(*this, to);
    if (!city(*this, from) || !destination || !CanStartRouteWithResource(from, to, resource)) return false;
    if (!HasExistingPath(from, to)) {
        Path path;
        FindNewPath(from, to, path);
        graph.AddPathToCity(from, to, path);
    }
    Route route(yield_count);
    const Int id = next_id;
    next_id = add(next_id, 1);
    route.Initialize(id, turn, unit.key, from, to, yield_count);
    unit.SetActiveRoute(from, to, effects.active_route);
    // The stock admission check above currently rejects all attached types.
    if (resource != -1) route.SetResourceAttached(resource, 1);
    graph.AddRouteToCity(from, to, route);
    if (game_signals) game_signals->resource_traded.Emit(resource, from, to);
    if (effects.resource) effects.resource(resource, from, to);
    if (auto* temp = EditTempRoute(from, to)) {
        temp->SetFinalizing();
        if (effects.finalizing) effects.finalizing(*temp);
        DestroyTempRoute(*temp);
    }
    if (auto* path = graph.GetPathToCity(from, to)) UpdateCitiesAlongPath(*path, from.owner, 1);
    if (players.at(from.owner).IsImmediateTradingPost()) offer_post(*this, *destination, from.owner);
    if (game_signals) game_signals->route_started.Emit(from, to);
    if (effects.started) effects.started(route);
    return true;
}

// Linux XP2 RVA 0x2c065d0
void Manager::UpdateCitiesAlongPath(const Path& path, Int owner, Int delta) {
    delta = std::clamp(delta, -1, 1);
    for (const auto plot : path) {
        auto* target = at_plot(*this, plot);
        if (target && target->key.owner != owner) target->ChangeNumForeignRoutesPassingThrough(delta);
    }
}

// Linux XP2 RVA 0x2c06870
void Manager::ExpireRoute(CityID from, CityID to) {
    if (!HasOutgoingRoute(from, to)) return;
    CityRouteInfo removed;
    graph.RemoveRouteByCityPair(from, to, removed);
    auto* a = city(*this, from);
    auto* b = city(*this, to);
    if (!a || !b) return;
    offer_post(*this, *a, from.owner);
    offer_post(*this, *b, from.owner);
    CleanupRemovedRoute(removed, true, 0);
}

// Linux XP2 RVA 0x2c070d0
void Manager::CancelRoute(CityID from, CityID to) {
    if (!HasOutgoingRoute(from, to)) return;
    CityRouteInfo removed;
    graph.RemoveRouteByCityPair(from, to, removed);
    CleanupRemovedRoute(removed, true, 1);
}

// Linux XP2 RVA 0x2c071a0
void Manager::PlunderTrader(UnitID actor, Unit& trader, Int recipient) {
    Int amount = 0;
    if (trader.IsOnActiveRoute(this)) {
        const Int plot = trader.plot;
        const auto from = trader.GetLastOriginTradeCity(), to = trader.GetLastDestinationTradeCity();
        if (!HasOutgoingRoute(from, to)) return;
        CityRouteInfo removed;
        graph.RemoveRouteByCityPair(from, to, removed);
        for (Int i = 0; i < yield_count; ++i) {
            const Int origin = removed.route.GetOriginYieldAmount(*this, i);
            const Int destination = removed.route.GetDestinationYieldAmount(*this, i);
            accumulate(amount, add(origin, destination), i == gold ? 1 : gold_equivalent_other_yields);
        }
        amount = multiply(amount, whole(AdjustWholeForGameSpeed(economic, base_duration) / 2));
        CleanupRemovedRoute(removed, false, 2);
        if (effects.notify_plunder) effects.notify_plunder(trader.key, plot, removed.route);
        if (effects.plundered) effects.plundered(actor, trader.key, plot);
    }
    amount = whole(std::max(50, amount >> 8));
    const Int modifier = whole(effects.plunder_modifier ? effects.plunder_modifier(actor) : 0);
    if (modifier > 0) amount = add(amount, multiply(amount, modifier) / 100);
    effects.grant_yield(recipient, gold, whole(amount >> 8));
}

namespace {
void remove_international(Manager& game, Int owner, bool majors) {
    if (static_cast<unsigned>(owner) >= 65 || !game.players.contains(owner)) return;
    std::vector<CityRouteInfo> removed;
    const auto remove = [&](Int other) {
        const auto it = game.players.find(other);
        if (other == owner || it == game.players.end() || it->second.major != majors) return;
        game.graph.RemoveRoutesByPlayerPair(owner, other, removed);
        game.graph.RemoveRoutesByPlayerPair(other, owner, removed);
    };
    if (game.ever_alive) {
        for (Int other : *game.ever_alive) remove(other);
    } else {
        for (const auto& [other, player] : game.players) remove(other);
    }
    game.CleanupRemovedRoutes(removed, true, 7);
}
} // namespace

// Linux XP2 RVA 0x2c079e0
void Manager::DisableInternationalMajorsRoutesForPlayer(Int owner) {
    remove_international(*this, owner, true);
}

// Linux XP2 RVA 0x2c07b80
void Manager::DisableInternationalMinorsRoutesForPlayer(Int owner) {
    remove_international(*this, owner, false);
}

// Linux XP2 RVA 0x2c07cb0
void Manager::DisableDomesticRoutesForPlayer(Int owner) {
    if (static_cast<unsigned>(owner) >= 65 || !players.contains(owner)) return;
    std::vector<CityRouteInfo> removed;
    graph.RemoveRoutesByPlayerPair(owner, owner, removed);
    CleanupRemovedRoutes(removed, true, 7);
}

// Linux XP2 RVA 0x2c07b10
void Manager::CleanupRemovedRoutes(const std::vector<CityRouteInfo>& routes, bool relocate, Int reason) {
    for (const auto& route : routes) CleanupRemovedRoute(route, relocate, reason);
}

// Linux XP2 RVA 0x2c06c60
void Manager::CleanupRemovedRoute(const CityRouteInfo& info, bool relocate, Int reason) {
    const auto& route = info.route;
    const auto from = info.origin, to = info.destination;
    if (!valid(from) || !valid(to)) return;
    auto& player = players.at(from.owner);
    const auto* path = graph.GetPathToCity(from, to);
    if (path) UpdateCitiesAlongPath(*path, from.owner, -1);
    if (game_signals) game_signals->resource_traded.Emit(route.GetResourceTypeAttached(), to, from);
    if (effects.resource) effects.resource(route.GetResourceTypeAttached(), to, from);
    auto* trader = player.FindUnit({from.owner, route.GetTraderUnit().id});
    if (trader && relocate && map.IsPlot(trader->plot) && !trader->dead && !trader->delayed_death) {
        const auto* origin = city(*this, from);
        RelocateTrader(trader, origin && !origin->delayed_death ? origin->plot : -1);
    }
    if (game_signals) game_signals->route_ended.Emit(from.owner, to.owner);
    if (effects.ended) effects.ended(route, reason == 0);
    if (path && effects.connectivity) {
        for (auto index : *path) {
            if (map.IsPlot(index) && lookup(plots, index).road != -1) effects.connectivity(index);
        }
    }
}

// Linux XP2 RVA 0x2c07800
void Manager::RelocateTrader(Unit* unit, Int preferred) {
    if (!unit || unit->IsOnActiveRoute(this)) return;
    Int best = std::numeric_limits<Int>::max(), target = -1;
    for (const auto& c : cities) {
        if (c.key.owner != unit->key.owner || c.delayed_death) continue;
        if (preferred != unit->plot && map.IsPlot(preferred) && c.plot == preferred) {
            target = c.plot;
            break;
        }
        const auto distance = map.GetPlotDistance(unit->plot, c.plot);
        if (distance < best) {
            best = distance;
            target = c.plot;
        }
    }
    if (!map.IsPlot(target) || target == unit->plot) return;
    place(*this, *unit, target, 0);
    if (effects.reset_operations) effects.reset_operations(unit->key);
    unit->can_move = false;
}

// Linux XP2 RVA 0x2c066b0
bool Manager::IsInstantRoadPlacement(Int) const { return false; }

// Linux XP2 RVA 0x2c0bd40
Int Manager::CheckRoadAlongPath(const Path& path) const {
    std::optional<Int> minimum;
    for (const auto index : path) {
        if (!map.IsPlot(index)) return 0;
        const auto road = lookup(plots, index).road;
        if (road == -1) return 0;
        const auto found = road_placement.find(road);
        if (found != road_placement.end() && (!minimum || found->second < *minimum))
            minimum = found->second;
    }
    return minimum.value_or(0);
}

// Linux XP2 RVA 0x2c0bc90
Int Manager::BestPathConnectingValue(CityID from, CityID to) const {
    if (!HasExistingPath(from, to)) return 0;
    const auto* path = graph.GetPathToCity(from, to);
    return path ? CheckRoadAlongPath(*path) : 0;
}

// Linux XP2 RVA 0x2c0be40
Int Manager::GetEarliestEndTurnForRoute(Int start) const {
    const auto scale = [&](Int n) { return economic.AdjustForGameSpeed(whole(n)) >> 8; };
    Int end = add(start, scale(base_duration));
    if (era_change) end = add(end, scale(*era_change));
    return end > start ? end : add(start, 1);
}

// Linux XP2 RVA 0x2c10500
CityTrade* Manager::GetNearestPlayerCity(Int owner, Int plot, Int radius) {
    if (!players.contains(owner)) return nullptr;
    CityTrade* target = nullptr;
    Int best = add(radius, 1);
    for (auto& c : cities) {
        if (c.key.owner != owner) continue;
        const Int distance = map.GetPlotDistance(c.plot, plot);
        if (distance < best) {
            best = distance;
            target = &c;
        }
    }
    return target;
}

// Linux XP2 RVA 0x2c10290
void Manager::MoveTo(Unit& unit, Int destination, const std::function<void()>& finish_formation) {
    if (!map.IsPlot(destination) || !unit.can_move) return;
    place(*this, unit, destination, 2);
    if (finish_formation) finish_formation();
    unit.can_move = false;
    auto& tile = plots[destination];
    if (place_roads) {
        if (tile.buildable_road != -1 && (tile.road != tile.buildable_road || tile.pillaged)) {
            if (effects.set_road) effects.set_road(destination, tile.buildable_road, unit.key.owner);
            else {
                tile.road = tile.buildable_road;
                tile.pillaged = false;
            }
        }
        if (tile.road != -1 && effects.connectivity) effects.connectivity(destination);
    }
    const auto& player = players.at(unit.key.owner);
    if (player.IsGainTilesEnRoute() && tile.owner == -1) {
        auto* target = GetNearestPlayerCity(unit.key.owner, destination, player.GetGainTilesEnRouteRadius());
        if (target && effects.annex) effects.annex(target->key, destination);
    }
}

// Linux XP2 RVA 0x2da0ae0
Int MakeTradeRoute::Update(Manager& game, Unit& unit, const std::function<void()>& finish_formation) const {
    auto* a = at_plot(game, origin_plot);
    auto* b = at_plot(game, destination_plot);
    if (!a || !b || !unit.formation) return 0;
    auto* edge = game.graph.EditEdge(a->key, b->key);
    if (!edge) return 0;
    const auto* plot = game.map.GetPlot(edge->AdvancePathToNextPlot());
    if (plot && plot->location.IsValid()) game.MoveTo(unit, plot->index, finish_formation);
    return 0;
}

// Linux XP2 RVA 0x2da0c30
Int MakeTradeRoute::CheckComplete(Manager& game, const Unit& unit, bool& complete) const {
    auto* a = at_plot(game, origin_plot);
    auto* b = at_plot(game, destination_plot);
    if (a && b && game.HasOutgoingRoute(a->key, b->key, unit.key)) {
        if (unit.plot != origin_plot || game.turn < game.GetEarliestEndTurnForRoute(start_turn)) return 0;
        game.ExpireRoute(a->key, b->key);
    }
    complete = true;
    return 0;
}

// Linux XP2 RVA 0x2c05140
Int Features::CalculateTransportationEfficiencyScore(const Efficiency* parameters) const {
    if (!parameters) return 0;
    std::uint32_t score = static_cast<std::uint32_t>(domains) * parameters->domains;
    score += static_cast<std::uint32_t>(portals) * parameters->portals;
    score += static_cast<std::uint32_t>(best_route) * parameters->best_route;
    score += static_cast<std::uint32_t>(water) * parameters->water;
    return static_cast<Int>(score);
}

// Linux XP2 RVA 0x2c08f00
void Manager::CountTransportationFeaturesAlongPath(const Path& path, Int owner,
                                                    Features& counts, bool include_start) const {
    for (std::size_t i = include_start ? 0 : 1; i < path.size(); ++i) {
        const Int index = path[i];
        if (!map.IsPlot(index)) continue;
        const auto& tile = lookup(plots, index);
        if (const auto* c = at_plot(*this, index)) {
            if (c->HasActiveTradingPost(owner, *this)) {
                if (c->key.owner == owner) ++counts.own_posts;
                else ++counts.foreign_posts;
            }
        } else if (tile.multiple_domains) ++counts.domains;
        if (i && map.IsPlot(path[i - 1]) && map.GetPlotDistance(path[i - 1], index) >= 2)
            ++counts.portals;
        if (!tile.pillaged && best_road != -1 && tile.road == best_road) ++counts.best_route;
        if (tile.water) ++counts.water;
    }
}

namespace {
Int path_yield(const Manager& game, CityID from, CityID to, const Features& f, Int length, Int yield) {
    const auto& player = game.players.at(from.owner);
    Int total = 0;
    accumulate(total, player.GetYieldPerTradingPostInForeignCity(yield, game), f.foreign_posts);
    accumulate(total, player.GetYieldPerTradingPostInOwnCity(yield, game), f.own_posts);
    const Int tile_rate = player.GetYieldPerPathTile(yield);
    const Int tile_amount = add(multiply(tile_rate, whole(length)), tile_rate / 2);
    total = add(total, whole(tile_amount >> 8));
    if (length > 0 && yield == game.gold) {
        const auto score = f.CalculateTransportationEfficiencyScore(&game.efficiency);
        const auto ratio = std::min(whole(score) / length, game.efficiency.max_ratio_q8);
        if (ratio > 0)
            total = add(total, multiply(game.CalculateOriginYieldFromPotentialRoute(from, to, yield), ratio));
    }
    return total;
}

} // namespace

// Linux XP2 RVA 0x2c08a80
Int Manager::CalculateOriginYieldFromPath(CityID from, CityID to, Int yield) const {
    if (from.owner == -1 || to.owner == -1) return 0;
    Path found;
    auto* path = GetExistingPath(from, to);
    if (!path && FindNewPath(from, to, found)) path = &found;
    Features f;
    if (path) CountTransportationFeaturesAlongPath(*path, from.owner, f, false);
    return path_yield(*this, from, to, f, path ? static_cast<Int>(path->size()) : 0, yield);
}

// Linux XP2 RVA 0x2c09140
Amounts Manager::CalculateOriginYieldsFromPath(CityID from, CityID to) const {
    Amounts result(yield_count);
    if (from.owner == -1 || to.owner == -1) return result;
    Path found;
    auto* path = GetExistingPath(from, to);
    if (!path && FindNewPath(from, to, found)) path = &found;
    Features features;
    if (path) CountTransportationFeaturesAlongPath(*path, from.owner, features, false);
    const auto length = path ? static_cast<Int>(path->size()) : 0;
    for (Int i = 0; i < yield_count; ++i)
        result[i] = path_yield(*this, from, to, features, length, i);
    return result;
}

// Linux XP2 RVA 0x2c095c0
Amounts Manager::CalculateDestinationYieldsFromPath(CityID, CityID) const {
    return Amounts(yield_count);
}

// Linux XP2 RVA 0x2c095b0
Int Manager::CalculateDestinationYieldFromPath(CityID, CityID, Int) const {
    return 0;
}

// Linux XP2 RVA 0x2c085c0
Int Manager::CalculateOriginYieldFromPotentialRoute(CityID from, CityID to, Int yield) const {
    const auto* a = city(*this, from);
    const auto* b = city(*this, to);
    if (!a || !b) return 0;
    Int total = 0;
    for (const auto& row : district_rows) {
        if (row.yield != yield) continue;
        const auto change = from.owner == to.owner ? row.domestic_destination : row.international_destination;
        total = add(total, fixed(row.origin * lookup(a->districts, row.district)));
        total = add(total, fixed(change * lookup(b->districts, row.district)));
    }
    return total;
}

// Linux XP2 RVA 0x2c08780
Amounts Manager::CalculateOriginYieldsFromPotentialRoute(CityID from, CityID to) const {
    Amounts values(yield_count);
    const auto* a = city(*this, from);
    const auto* b = city(*this, to);
    if (!a || !b) return values;
    for (const auto& row : district_rows) {
        if (!within(row.yield, yield_count)) continue;
        auto& value = values[row.yield];
        value = add(value, fixed(row.origin * lookup(a->districts, row.district)));
        const auto change = from.owner == to.owner ? row.domestic_destination : row.international_destination;
        value = add(value, fixed(change * lookup(b->districts, row.district)));
    }
    return values;
}

// Linux XP2 RVA 0x2c089a0
Amounts Manager::CalculateDestinationYieldsFromPotentialRoute(CityID, CityID) const {
    return Amounts(yield_count);
}

// Linux XP2 RVA 0x2c089f0
Amounts Manager::CalculateOriginYieldsFromAttachingResource(CityID, CityID, Int) const {
    return Amounts(yield_count);
}

// Linux XP2 RVA 0x2c08a40
Amounts Manager::CalculateDestinationYieldsFromAttachingResource(CityID, CityID, Int) const {
    return Amounts(yield_count);
}

// Linux XP2 RVA 0x2c08990
Int Manager::CalculateDestinationYieldFromPotentialRoute(CityID, CityID, Int) const {
    return 0;
}

// Linux XP2 RVA 0x2c089e0
Int Manager::CalculateOriginYieldFromAttachingResource(CityID, CityID, Int, Int) const {
    return 0;
}

// Linux XP2 RVA 0x2c08a30
Int Manager::CalculateDestinationYieldFromAttachingResource(CityID, CityID, Int, Int) const {
    return 0;
}

namespace {
const Route* resolve_route(Manager& game, CityID from, CityID to, Int resource) {
    if (auto* route = game.EditRoute(from, to)) return route;
    if (auto* route = game.EditTempRoute(from, to)) return route;
    auto& route = game.CreateTempRoute(from, to, resource);
    if (game.effects.preview) game.effects.preview(route);
    return &route;
}

using PlotRate = Int (Player::*)(Int, Int) const;

void add_local(Int& total, const CityTrade& a, const CityTrade& b, const Player& player, Int yield,
               PlotRate improvements, PlotRate terrain) {
    for (std::size_t i = 0; i < std::max(a.hexspace.size(), b.hexspace.size()); ++i) {
        if (i < b.hexspace.size()) {
            const auto& p = b.hexspace[i];
            if (p.owner == b.key && p.improvement != -1)
                accumulate(total, (player.*improvements)(yield, p.improvement));
        }
        if (i < a.hexspace.size()) {
            const auto& p = a.hexspace[i];
            if (p.owner == a.key && p.terrain != -1)
                accumulate(total, (player.*terrain)(yield, p.terrain));
        }
    }
}
// Native InitializeOnUse<int> objects last for a single modifier calculation.
auto on_demand(const ModifierCounts& counts, Int (ModifierCounts::*query)() const) {
    return [&counts, query, value = std::optional<Int>{}]() mutable {
        if (!value) value = (counts.*query)();
        return *value;
    };
}

template<class Count>
void add_resource(Int& total, Int rate, Count& count) {
    if (rate > 0) accumulate(total, rate, count());
}
} // namespace

// Linux XP2 RVA 0x2b96bb0
Int Manager::GetYieldBonusForProgressDifference(Int owner, Int yield, Int other) const {
    const auto& target = players.at(other);
    if (!target.major) return 0;
    const auto& source = players.at(owner);
    Int gap = 0;
    if (culture != -1 && yield == culture) gap = target.civics - source.civics;
    else if (science != -1 && yield == science) gap = target.technologies - source.technologies;
    const auto divisor = source.progress_divisor;
    if (gap <= 0 || divisor == 0) return 0;
    return whole(add(add(gap, divisor), -1) / divisor);
}

// Linux XP2 RVA 0x2c0ca40
Int ModifierCounts::DestinationSpecialties() const { return destination.specialties; }

// Linux XP2 RVA 0x2c0cb40
Int ModifierCounts::DestinationStrategic() const {
    return destination.resources ? destination.resources->CountLocalResources(0xc163880a) : destination.strategic;
}

// Linux XP2 RVA 0x2c0cc30
Int ModifierCounts::DestinationLuxury() const {
    return destination.resources ? destination.resources->CountLocalResources(0xa9f06a65) : destination.luxury;
}

// Linux XP2 RVA 0x2c0cd20
Int ModifierCounts::OriginSpecialties() const { return origin.specialties; }

// Linux XP2 RVA 0x2c0ce20
Int ModifierCounts::OriginBonus() const {
    return origin.resources ? origin.resources->CountLocalResources(0xa3fcd07b) : origin.bonus;
}

// Linux XP2 RVA 0x2c0cf10
Int ModifierCounts::OriginLuxury() const {
    return origin.resources ? origin.resources->CountLocalResources(0xa9f06a65) : origin.luxury;
}

// Linux XP2 RVA 0x2c0d000
Int ModifierCounts::OriginStrategic() const {
    return origin.resources ? origin.resources->CountLocalResources(0xc163880a) : origin.strategic;
}

// Linux XP2 RVA 0x2c096f0
Amounts Manager::CalculateOriginYieldsFromModifiers(CityID from, CityID to, Int resource,
                                                     bool use_route, Int filter) {
    Amounts values(yield_count);
    const auto* a = city(*this, from);
    const auto* b = city(*this, to);
    if (!a || !b || !map.IsPlot(a->plot) || !map.IsPlot(b->plot)) {
        if (players.contains(from.owner)) {
            for (Int i = 0; i < yield_count; ++i)
                if (filter == -1 || filter == i) values[i] = players.at(from.owner).GetFlatYieldBonus(i);
        }
        return values;
    }
    const auto& source = players.at(from.owner);
    const auto& target = players.at(to.owner);
    const bool allied = target.allied.contains(from.owner);
    const bool suzerain = target.suzerain == from.owner || source.suzerain == to.owner;
    const ModifierCounts counts{*a, *b};
    auto destination_specialties = on_demand(counts, &ModifierCounts::DestinationSpecialties);
    auto destination_strategic = on_demand(counts, &ModifierCounts::DestinationStrategic);
    auto destination_luxury = on_demand(counts, &ModifierCounts::DestinationLuxury);
    auto origin_specialties = on_demand(counts, &ModifierCounts::OriginSpecialties);
    auto origin_bonus = on_demand(counts, &ModifierCounts::OriginBonus);
    auto origin_luxury = on_demand(counts, &ModifierCounts::OriginLuxury);
    auto origin_strategic = on_demand(counts, &ModifierCounts::OriginStrategic);
    const bool overseas = a->continent != b->continent;
    const auto* route = use_route ? resolve_route(*this, from, to, resource) : nullptr;
    for (Int i = 0; i < yield_count; ++i) {
        if (filter != -1 && filter != i) continue;
        Int total = source.GetFlatYieldBonus(i);
        if (from.owner == to.owner) {
            accumulate(total, source.GetFlatYieldBonusForDomestic(i, false));
            accumulate(total, source.GetPerSpecialtyDistrictYieldBonusForDomestic(i), destination_specialties());
            if (overseas) accumulate(total, source.GetFlatYieldBonusForDomestic(i, true));
            accumulate(total, a->GetFlatYieldBonusForDomestic(i));
            accumulate(total, b->GetFlatYieldBonusToOthersForDomestic(i));
            add_resource(total, a->GetYieldPerLocalBonusResourceForDomestic(i), origin_bonus);
            add_resource(total, a->GetYieldPerDestinationStrategicResourceForDomestic(i), destination_strategic);
        } else {
            accumulate(total, source.GetFlatYieldBonusForInternational(i, false));
            accumulate(total, source.GetPerSpecialtyDistrictYieldBonusForInternational(i), destination_specialties());
            accumulate(total, GetYieldBonusForProgressDifference(from.owner, i, to.owner));
            accumulate(total, target.GetFlatYieldBonusToOthers(i));
            const Int city_bonus = b->GetFlatYieldBonusToOthers(i);
            if (target.city_state && target.minor_bonus) {
                const auto pct = lookup(source.congress_percent, *target.minor_bonus);
                if (pct > 0 && city_bonus > 0)
                    accumulate(total, multiply(city_bonus, whole(add(100, pct))) / 100);
            } else {
                accumulate(total, city_bonus);
            }
            if (overseas) accumulate(total, source.GetFlatYieldBonusForInternational(i, true));
            if (source.dominant.contains(to.owner)) {
                if (i == gold) accumulate(total, whole(dominance_gold));
                accumulate(total, source.GetFlatYieldBonusForCulturalDominance(i));
            }
            accumulate(total, a->GetFlatYieldBonusForInternational(i));
            add_resource(total, a->GetYieldPerLocalBonusResourceForInternational(i), origin_bonus);
            add_resource(total, a->GetYieldPerDestinationLuxuryResourceForInternational(i), destination_luxury);
            add_resource(total, a->GetYieldPerDestinationStrategicResourceForInternational(i), destination_strategic);
            add_resource(total, a->GetYieldPerLocalLuxuryResourceForInternational(i), origin_luxury);
            add_resource(total, a->GetYieldPerLocalStrategicResourceForInternational(i), origin_strategic);
            if (target.city_state) {
                accumulate(total, source.GetCityStateDistrictTradeRouteBonus(i), origin_specialties());
                accumulate(total, source.GetFlatYieldBonusForCityState(i));
            }
        }
        const Int per_follower = source.GetYieldPerFollower(i);
        if (per_follower > 0) {
            const Int religion = source.GetYieldPerFollowerReligion();
            if (religion != -1) accumulate(total, per_follower, lookup(a->followers, religion));
        }
        if (from.owner == to.owner) {
            add_local(total, *a, *b, source, i, &Player::GetOriginYieldPerImprovementAtDestination,
                      &Player::GetOriginYieldPerTerrainForDomestic);
        } else {
            if (allied) accumulate(total, source.GetOriginYieldForAllyRoute(i));
            if (suzerain) accumulate(total, source.GetOriginYieldForSuzerainRoute(i));
            add_local(total, *a, *b, source, i, &Player::GetOriginYieldPerImprovementAtDestination,
                      &Player::GetOriginYieldPerTerrainForInternational);
            for (const auto& p : a->hexspace) {
                if (p.improvement != -1)
                    accumulate(total, source.GetInternationalYieldPerImprovementAtOrigin(i, p.improvement));
            }
        }
        if (route) accumulate(total, route->GetOriginYieldBonus(i));
        values[i] = total;
    }
    return values;
}

// Linux XP2 RVA 0x2c0ad70
Amounts Manager::CalculateDestinationYieldsFromModifiers(CityID from, CityID to, Int resource,
                                                          bool use_route, Int filter) {
    Amounts values(yield_count);
    const auto* a = city(*this, from);
    const auto* b = city(*this, to);
    if (!a || !b) return values;
    const auto& source = players.at(from.owner);
    const auto& target = players.at(to.owner);
    const bool allied = target.allied.contains(from.owner);
    const bool suzerain = target.suzerain == from.owner || source.suzerain == to.owner;
    const auto* route = use_route ? resolve_route(*this, from, to, resource) : nullptr;
    for (Int i = 0; i < yield_count; ++i) {
        if (filter != -1 && filter != i) continue;
        Int total = 0;
        if (from.owner == to.owner) {
            add_local(total, *a, *b, target, i, &Player::GetDestinationYieldPerImprovementAtDestination,
                      &Player::GetDestinationYieldPerTerrainForDomestic);
        } else {
            accumulate(total, b->GetFlatYieldBonusFromOthers(i));
            if (allied) accumulate(total, source.GetDestinationYieldForAllyRoute(i));
            if (suzerain) accumulate(total, source.GetDestinationYieldForSuzerainRoute(i));
            add_local(total, *a, *b, target, i, &Player::GetDestinationYieldPerImprovementAtDestination,
                      &Player::GetDestinationYieldPerTerrainForInternational);
        }
        // The destination calculation also calls GetOriginYieldBonus at 0x2c0b40f.
        if (route) accumulate(total, route->GetOriginYieldBonus(i));
        values[i] = total;
    }
    return values;
}

// Linux XP2 RVA 0x2c09600
Int Manager::CalculateOriginYieldFromModifiers(CityID from, CityID to, Int yield,
                                               Int resource, bool use_route) {
    if (yield == -1) return 0;
    return CalculateOriginYieldsFromModifiers(from, to, resource, use_route, yield).at(yield);
}

// Linux XP2 RVA 0x2c0ac80
Int Manager::CalculateDestinationYieldFromModifiers(CityID from, CityID to, Int yield,
                                                    Int resource, bool use_route) {
    if (yield == -1) return 0;
    return CalculateDestinationYieldsFromModifiers(from, to, resource, use_route, yield).at(yield);
}

// Linux XP2 RVA 0x2be3b70
Int Manager::CalculateTradeRouteOriginYield(CityID from, CityID to, Int yield, Int resource, bool skip_path) {
    if (from.owner == -1 || to.owner == -1) return 0;
    Int total = CalculateOriginYieldFromPotentialRoute(from, to, yield);
    total = add(total, CalculateOriginYieldFromAttachingResource(from, to, yield, resource));
    if (!skip_path) total = add(total, CalculateOriginYieldFromPath(from, to, yield));
    total = add(total, CalculateOriginYieldFromModifiers(from, to, yield, resource, !skip_path));
    const auto& player = players.at(from.owner);
    total = multiply(total, player.GetOriginYieldModifier(yield));
    if (from.owner != to.owner) total = multiply(total, player.GetInternationalYieldModifier(yield));
    return total;
}

// Linux XP2 RVA 0x2be4120
Int Manager::CalculateTradeRouteDestinationYield(CityID from, CityID to, Int yield,
                                                 Int resource, bool skip_path) {
    if (from.owner == -1 || to.owner == -1) return 0;
    Int total = CalculateDestinationYieldFromPotentialRoute(from, to, yield);
    total = add(total, CalculateDestinationYieldFromAttachingResource(from, to, yield, resource));
    if (!skip_path) total = add(total, CalculateDestinationYieldFromPath(from, to, yield));
    total = add(total, CalculateDestinationYieldFromModifiers(from, to, yield, resource, !skip_path));
    const auto& player = players.at(to.owner);
    // This branch compares complete city IDs, including on domestic routes.
    if (from != to) total = multiply(total, player.GetInternationalYieldModifier(yield));
    return multiply(total, player.GetDestinationYieldModifier(yield));
}

// Linux XP2 RVA 0x2bf5770
void Add(Amounts& total, const Amounts& other) {
    for (std::size_t i = 0; i < std::min(total.size(), other.size()); ++i)
        total[i] = add(total[i], other[i]);
}

// Linux XP2 RVA 0x2be3de0
Amounts Manager::CalculateTradeRouteOriginYields(CityID from, CityID to, Int resource, bool skip_path) {
    // The native invalid-owner clear falls through to this full buffer assignment.
    auto total = CalculateOriginYieldsFromPotentialRoute(from, to);
    Add(total, CalculateOriginYieldsFromAttachingResource(from, to, resource));
    if (!skip_path) Add(total, CalculateOriginYieldsFromPath(from, to));
    Add(total, CalculateOriginYieldsFromModifiers(from, to, resource, !skip_path, -1));
    if (!players.contains(from.owner)) return total;
    const auto& player = players.at(from.owner);
    for (Int i = 0; i < yield_count; ++i) {
        total[i] = multiply(total[i], player.GetOriginYieldModifier(i));
        if (from.owner != to.owner) total[i] = multiply(total[i], player.GetInternationalYieldModifier(i));
    }
    return total;
}

// Linux XP2 RVA 0x2be4380
Amounts Manager::CalculateTradeRouteDestinationYields(CityID from, CityID to, Int resource, bool skip_path) {
    // The native invalid-owner clear falls through to this full buffer assignment.
    auto total = CalculateDestinationYieldsFromPotentialRoute(from, to);
    Add(total, CalculateDestinationYieldsFromAttachingResource(from, to, resource));
    if (!skip_path) Add(total, CalculateDestinationYieldsFromPath(from, to));
    Add(total, CalculateDestinationYieldsFromModifiers(from, to, resource, !skip_path, -1));
    if (!players.contains(to.owner)) return total;
    const auto& player = players.at(to.owner);
    // Unlike the scalar destination calculation, this checks owners and scales destination first.
    for (Int i = 0; i < yield_count; ++i) {
        total[i] = multiply(total[i], player.GetDestinationYieldModifier(i));
        if (from.owner != to.owner) total[i] = multiply(total[i], player.GetInternationalYieldModifier(i));
    }
    return total;
}

// Linux XP2 RVA 0x2c0b460
Int Manager::CalculateOriginReligiousPressureFromPotentialRoute(CityID from, CityID to, Int type) const {
    const auto* source = city(*this, to);
    if (!source || !source->religion || source->religion->GetMajorityReligion() != type) return 0;
    const auto base = fixed(pressure_origin);
    if (from.owner == -1) return base;
    return add(base, multiply(base, whole(players.at(from.owner).pressure_origin_modifier)) / 100);
}

// Linux XP2 RVA 0x2c0b570
Int Manager::CalculateDestinationReligiousPressureFromPotentialRoute(CityID from, CityID, Int type) const {
    const auto* source = city(*this, from);
    if (!source || !source->religion || source->religion->GetMajorityReligion() != type) return 0;
    const auto base = fixed(pressure_destination);
    if (from.owner == -1) return base;
    return add(base, multiply(base, whole(players.at(from.owner).pressure_destination_modifier)) / 100);
}

Int Manager::TradePressure(const religion::CityReligion& source, const religion::CityReligion& target,
                           Int type, bool reverse) const {
    auto a = std::ranges::find(cities, &source, &CityTrade::religion);
    auto b = std::ranges::find(cities, &target, &CityTrade::religion);
    if (a == cities.end() || b == cities.end()) return 0;
    if (reverse) std::swap(a, b);
    if (!HasOutgoingRoute(a->key, b->key)) return 0;
    return reverse ? CalculateOriginReligiousPressureFromPotentialRoute(a->key, b->key, type)
                   : CalculateDestinationReligiousPressureFromPotentialRoute(a->key, b->key, type);
}

// Linux XP2 RVA 0x2c0b670
Int Manager::CalculateYieldFromOutgoingRoutes(CityID key, Int yield) {
    return graph.CountOutgoingRoutesYield(*this, key, yield);
}

// Linux XP2 RVA 0x2c0b6c0
Int Manager::CalculateYieldFromIncomingRoutes(CityID key, Int yield) {
    return graph.CountIncomingRoutesYield(*this, key, yield);
}

void Manager::Bind(CityYields& yields) {
    const auto key = yields.state.key;
    yields.major_partners = CountOutgoingMajorTradingPartners(key);
    const auto* source = city(*this, key);
    yields.foreign_routes = source ? source->GetNumForeignRoutesPassingThrough() : 0;
    for (std::size_t i = 0; i < yields.effects.size(); ++i) {
        const auto yield = static_cast<Int>(i);
        auto& effect = yields.effects[i];
        effect.per_major_partner_q8 = source ? source->GetYieldPerMajorTradePartner(yield) : 0;
        effect.per_foreign_route_q8 = source ? read_rates(*source, yield).per_foreign_route : 0;
    }
    yields.outgoing_q8 = [this](CityID id, Int yield) { return CalculateYieldFromOutgoingRoutes(id, yield); };
    yields.incoming_q8 = [this](CityID id, Int yield) { return CalculateYieldFromIncomingRoutes(id, yield); };
}

} // namespace c6::trade

#if 0 // XP2 scaffold
// GameCore::City::Trade
// XP2 pending 0x20e0370
c6::trade::CityTrade::CityTrade(const GameCore::City::Trade &) {
    throw "TODO: reconstruct 0x20e0370";
}
// XP2 pending 0x28b3840
GameCore::City::Trade & c6::trade::CityTrade::operator=(const GameCore::City::Trade &) {
    throw "TODO: reconstruct 0x28b3840";
}
// XP2 pending 0x28c7c20
c6::trade::CityTrade::~CityTrade() {
    throw "TODO: reconstruct 0x28c7c20";
}
// XP2 pending 0x28c8850
AutoVariableString c6::trade::CityTrade::toString() const {
    throw "TODO: reconstruct 0x28c8850";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Trade
// XP2 pending 0x2b33cd0
c6::trade::Player::~Player() {
    throw "TODO: reconstruct 0x2b33cd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Trade::Edge
// XP2 pending 0x2bf8c30
c6::trade::Edge::~Edge() {
    throw "TODO: reconstruct 0x2bf8c30";
}
// XP2 pending 0x2bf8150
void c6::trade::Edge::Write(Serialization::OStream & saveTo) const {
    throw "TODO: reconstruct 0x2bf8150";
}
// XP2 pending 0x2bf83c0
void c6::trade::Edge::Read(Serialization::IStream & loadFrom) {
    throw "TODO: reconstruct 0x2bf83c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Trade::Graph
// XP2 pending 0x2bf9940
c6::trade::Graph::~Graph() {
    throw "TODO: reconstruct 0x2bf9940";
}
// XP2 pending 0x2bfbc80
FAutoArchive * c6::trade::Graph::CreateEdge(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData) {
    throw "TODO: reconstruct 0x2bfbc80";
}
// XP2 pending 0x2bfbdc0
bool c6::trade::Graph::DestroyEdge(FAutoArchiveHeader & destroyArchive) {
    throw "TODO: reconstruct 0x2bfbdc0";
}
// XP2 pending 0x2bfbec0
void c6::trade::Graph::EdgeVertexesChanged(FAutoVariableBase * desyncedVariableBase) {
    throw "TODO: reconstruct 0x2bfbec0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Trade::Manager
// XP2 pending 0x2c05290
GameCore::Trade::Manager * c6::trade::Manager::CreateComponent() {
    throw "TODO: reconstruct 0x2c05290";
}
// XP2 pending 0x2c05570
c6::trade::Manager::~Manager() {
    throw "TODO: reconstruct 0x2c05570";
}
// XP2 pending 0x2c0bf20
FAutoArchive * c6::trade::Manager::CreateEdge(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData) {
    throw "TODO: reconstruct 0x2c0bf20";
}
// XP2 pending 0x2c0bf50
bool c6::trade::Manager::DestroyEdge(FAutoArchiveHeader & destroyArchive) {
    throw "TODO: reconstruct 0x2c0bf50";
}
// XP2 pending 0x2c0bf70
void c6::trade::Manager::EdgeVertexesChanged(FAutoVariableBase * desyncedVariableBase) {
    throw "TODO: reconstruct 0x2c0bf70";
}
// XP2 pending 0x2c055e0
void c6::trade::Manager::InitializeLogging() const {
    throw "TODO: reconstruct 0x2c055e0";
}
// XP2 pending 0x2c06420
void c6::trade::Manager::LogRouteStarted(GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, const GameCore::Trade::Route & route) const {
    throw "TODO: reconstruct 0x2c06420";
}
// XP2 pending 0x2c0bf90
void c6::trade::Manager::LogRouteEnded(GameCore::Trade::RouteEndedReason reason, GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, const GameCore::Trade::Route & route) const {
    throw "TODO: reconstruct 0x2c0bf90";
}
// XP2 pending 0x2c0c740
void c6::trade::Manager::LogEvent(const char * sEvent, GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, const char * sOtherInfo) const {
    throw "TODO: reconstruct 0x2c0c740";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Trade::PathTransportationFeatures
// XP2 pending 0x2c0d710
c6::trade::Features::Features() {
    throw "TODO: reconstruct 0x2c0d710";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Trade::Route
// XP2 pending 0x2c117a0
c6::trade::Route::~Route() {
    throw "TODO: reconstruct 0x2c117a0";
}
// XP2 pending 0x2c11a50
AutoVariableString c6::trade::Route::toString() const {
    throw "TODO: reconstruct 0x2c11a50";
}
// XP2 pending 0x2c11b40
String::Basic c6::trade::Route::toLogString() const {
    throw "TODO: reconstruct 0x2c11b40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Trade::Vertex
// XP2 pending 0x2bf7f10
void c6::trade::Vertex::Write(Serialization::OStream & saveTo) const {
    throw "TODO: reconstruct 0x2bf7f10";
}
// XP2 pending 0x2bf7f90
void c6::trade::Vertex::Read(Serialization::IStream & loadFrom) {
    throw "TODO: reconstruct 0x2bf7f90";
}
// XP2 pending 0x2bf8580
AutoVariableString c6::trade::Vertex::toString() const {
    throw "TODO: reconstruct 0x2bf8580";
}
#endif // XP2 scaffold
