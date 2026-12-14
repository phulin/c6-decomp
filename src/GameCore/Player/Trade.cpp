#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/City/Yields.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/Player/Stats/Score.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>

namespace GameCore::Trade {

// Linux XP2 RVA 0x2c116d0
Route::Route(Simulation::Trade::Int count) : origin_bonus(count), destination_bonus(count) {}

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

} // namespace GameCore::Trade

namespace Simulation::Trade {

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
    auto it = std::ranges::find(game.cities, key, &GameCore::City::Trade::key);
    return it == game.cities.end() ? nullptr : &*it;
}

template<class Game>
auto at_plot(Game& game, Int index) {
    auto it = std::ranges::find(game.cities, index, &GameCore::City::Trade::plot);
    return !game.map.IsPlot(index) || it == game.cities.end() ? nullptr : &*it;
}

void place(GameCore::Trade::Manager& game, GameCore::Unit::Trade& unit, Int plot, Int mode) {
    if (game.effects.placement) game.effects.placement(unit, plot, mode);
    else unit.plot = plot;
}
void offer_post(GameCore::Trade::Manager& game, GameCore::City::Trade& target, Int owner) {
    if (target.HasActiveTradingPost(owner, game) || target.HasInactiveTradingPost(owner, game)) return;
    if (game.game_signals) game.game_signals->trade_post_creating.Emit(&target, owner);
    else game.players.at(owner).OnTradePostToBeCreated(game, &target, owner);
    if (game.effects.creating_post) game.effects.creating_post(target.key, owner);
    target.SetHasConstructedTradingPost(owner, true, &game);
    if (game.effects.notify_post) game.effects.notify_post(target.key, owner);
}

} // namespace

}

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c485a0
Trade::Trade() { Reset(); }

// The local projection also carries the parent unit's plot and movement flags.
// Linux XP2 RVA 0x2c3e060
Trade& Trade::operator=(Trade&&) = default;

// Linux XP2 RVA 0x2c485f0
void Trade::Reset() {
    origin = Simulation::Trade::no_city;
    destination = Simulation::Trade::no_city;
    plunder_immunity.fill(0);
}

// Linux XP2 RVA 0x2c48630
void Trade::Initialize(Simulation::Trade::UnitID parent) {
    key = parent;
    Reset();
}

// Linux XP2 RVA 0x2809ce0
Simulation::Trade::CityID Trade::GetLastOriginTradeCity() const { return origin; }

} // namespace GameCore::Unit

namespace GameCore::Player {

GameCore::Unit::Trade* Trade::FindUnit(Simulation::Trade::UnitID key) {
    if (roster) {
        auto* member = roster->FindByID(key.id);
        if (!member || member->owner != key.owner) return nullptr;
        return &member->trade;
    }
    const auto it = std::ranges::find(units, key, &GameCore::Unit::Trade::key);
    return it == units.end() ? nullptr : &*it;
}

void Trade::ForEachUnit(const std::function<void(GameCore::Unit::Trade&)>& visit) {
    if (roster) {
        for (auto& [id, unit] : roster->units) visit(unit.trade);
    } else {
        for (auto& unit : units) visit(unit);
    }
}

bool Trade::AnyUnit(const std::function<bool(const GameCore::Unit::Trade&)>& predicate) const {
    if (!roster) return std::ranges::any_of(units, predicate);
    for (const auto& [id, unit] : roster->units)
        if (predicate(unit.GetTrade())) return true;
    return false;
}

} // namespace GameCore::Player

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c487d0
bool Trade::IsImmuneToPlunder(Simulation::Trade::Int domain) const {
    return plunder_immunity.at(domain) > 0;
}

// Linux XP2 RVA 0x2c487f0
void Trade::IncrementPlunderImmunity(Simulation::Trade::Int domain) {
    auto& count = plunder_immunity.at(domain);
    count = Simulation::Trade::add(count, 1);
}

// Linux XP2 RVA 0x2c48810
void Trade::DecrementPlunderImmunity(Simulation::Trade::Int domain) {
    auto& count = plunder_immunity.at(domain);
    count = std::max(0, Simulation::Trade::add(count, -1));
}

} // namespace GameCore::Unit

namespace GameCore::Player {

// Linux XP2 RVA 0x2b93ea0
Trade::Trade() { Reset({}); }

// Linux XP2 RVA 0x2b93e00
void Trade::Initialize(Simulation::Trade::Int id, bool participant, Simulation::Trade::DefinitionCounts counts) {
    owner = id;
    Reset(counts);
    archive_id = participant ? 0x230000u | static_cast<std::uint16_t>(GetPlayer()) : UINT32_MAX;
}

// Linux XP2 RVA 0x2b95270
void Trade::Reset(Simulation::Trade::DefinitionCounts counts) {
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
void Trade::Uninitialize() { archive_id = UINT32_MAX; }

// Linux XP2 RVA 0x2b97f60
Simulation::Trade::Int Trade::GetPlayer() const { return owner; }

// Linux XP2 RVA 0x2b95dd0
Simulation::Trade::Int Trade::CountOutgoingRoutes(const GameCore::Trade::Manager* game) const {
    return game ? game->CountOutgoingRoutes(GetPlayer()) : 0;
}

// Linux XP2 RVA 0x2b95f10
void Trade::ChangeImprovedRouteLevel(Simulation::Trade::Int delta) {
    if (delta) improved_level = Simulation::Trade::add(improved_level, delta);
}

// Linux XP2 RVA 0x2b95f00
Simulation::Trade::Int Trade::GetImprovedRouteLevel() const { return improved_level; }

// Linux XP2 RVA 0x2b96040
bool Trade::IsInternationalMajorsTradeDisabled() const { return majors_disabled > 0; }

// Linux XP2 RVA 0x2b96050
void Trade::ChangeInternationalMajorsTradeDisabledCount(GameCore::Trade::Manager& game, Simulation::Trade::Int delta) {
    const bool before = IsInternationalMajorsTradeDisabled();
    majors_disabled = Simulation::Trade::add(majors_disabled, delta);
    if (!before && IsInternationalMajorsTradeDisabled())
        game.DisableInternationalMajorsRoutesForPlayer(GetPlayer());
}

// Linux XP2 RVA 0x2b960c0
bool Trade::IsInternationalMinorsTradeDisabled() const { return minors_disabled > 0; }

// Linux XP2 RVA 0x2b960d0
void Trade::ChangeInternationalMinorsTradeDisabledCount(GameCore::Trade::Manager& game, Simulation::Trade::Int delta) {
    const bool before = IsInternationalMinorsTradeDisabled();
    minors_disabled = Simulation::Trade::add(minors_disabled, delta);
    if (!before && IsInternationalMinorsTradeDisabled())
        game.DisableInternationalMinorsRoutesForPlayer(GetPlayer());
}

// Linux XP2 RVA 0x2b96140
bool Trade::IsDomesticTradeDisabled() const { return domestic_disabled > 0; }

// Linux XP2 RVA 0x2b96150
void Trade::ChangeDomesticTradeDisabledCount(GameCore::Trade::Manager& game, Simulation::Trade::Int delta) {
    const bool before = IsDomesticTradeDisabled();
    domestic_disabled = Simulation::Trade::add(domestic_disabled, delta);
    if (!before && IsDomesticTradeDisabled()) game.DisableDomesticRoutesForPlayer(GetPlayer());
}

// Linux XP2 RVA 0x2b961c0
Simulation::Trade::Int Trade::CalcFavorPerTurnFromTradePartners(const GameCore::Trade::Manager& game, Simulation::Trade::Int rate) const {
    const auto count = game.CountOutgoingMajorTradingPartners(GetPlayer());
    return static_cast<Simulation::Trade::Int>(static_cast<std::uint32_t>(count) * rate);
}

// Linux XP2 RVA 0x2421130
void Trade::AddForbidLandRouteDomestic() {
    forbid_domestic_land = Simulation::Trade::add(forbid_domestic_land, 1);
}

// Linux XP2 RVA 0x2421170
void Trade::RemoveForbidLandRouteDomestic() {
    forbid_domestic_land = Simulation::Trade::add(forbid_domestic_land, -1);
}

// Linux XP2 RVA 0x2421150
void Trade::AddForbidLandRouteInternational() {
    forbid_international_land = Simulation::Trade::add(forbid_international_land, 1);
}

// Linux XP2 RVA 0x2421190
void Trade::RemoveForbidLandRouteInternational() {
    forbid_international_land = Simulation::Trade::add(forbid_international_land, -1);
}

// Linux XP2 RVA 0x2428c30
void Trade::SetGainTilesEnRouteRadius(Simulation::Trade::Int radius) { gain_radius = radius; }

// Linux XP2 RVA 0x2c10d10
Simulation::Trade::Int Trade::GetGainTilesEnRouteRadius() const { return gain_radius; }

// Linux XP2 RVA 0x2c10d00
bool Trade::IsGainTilesEnRoute() const { return gain_radius > 0; }

// Linux XP2 RVA 0x2428c80
void Trade::ChangeImmediateTradingPost(Simulation::Trade::Int delta) { immediate_post = Simulation::Trade::add(immediate_post, delta); }

// Linux XP2 RVA 0x2c0d3a0
bool Trade::IsImmediateTradingPost() const { return immediate_post > 0; }

// Linux XP2 RVA 0x242b020
void Trade::ChangeAnyoneTradeToFavor(Simulation::Trade::Int delta) {
    anyone_trade_to_favor = Simulation::Trade::add(anyone_trade_to_favor, delta);
}

// Linux XP2 RVA 0x2dc6c80
Simulation::Trade::Int Trade::GetAnyoneTradeToFavor() const { return anyone_trade_to_favor; }

// Linux XP2 RVA 0x242aff0
void Trade::ChangeAnyonePlunderFavor(Simulation::Trade::Int delta) {
    anyone_plunder_favor = Simulation::Trade::add(anyone_plunder_favor, delta);
}

// Linux XP2 RVA 0x2d940f0
Simulation::Trade::Int Trade::GetAnyonePlunderFavor() const { return anyone_plunder_favor; }

// Linux XP2 RVA 0x2d940e0
bool Trade::IsAnyonePlunder() const { return anyone_plunder_favor > 0; }

} // namespace GameCore::Player

namespace Simulation::Trade {

namespace {
bool within(Int index, Int size) { return index >= 0 && index < size; }

const PlayerRates& read_rates(const GameCore::Player::Trade& player, Int yield) {
    static const PlayerRates defaults{};
    return within(yield, player.definitions.yields) ? lookup(player.rates, yield) : defaults;
}

void change_rate(GameCore::Player::Trade& player, Int yield, Int PlayerRates::*field, Int delta) {
    if (!within(yield, player.definitions.yields)) return;
    auto& value = player.rates[yield].*field;
    value = add(value, delta);
}
} // namespace

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2b98640
Simulation::Trade::Int Trade::GetFreeTechBoostFirstTradingPostEachCiv() const { return free_tech; }

// Linux XP2 RVA 0x2421220
void Trade::ChangeFreeTechBoostFirstTradingPostEachCiv(Simulation::Trade::Int delta) {
    free_tech = Simulation::Trade::add(free_tech, delta);
}

// Linux XP2 RVA 0x2b98650
Simulation::Trade::Int Trade::GetFreeCivicBoostFirstTradingPostEachCiv() const { return free_civic; }

// Linux XP2 RVA 0x24211c0
void Trade::ChangeFreeCivicBoostFirstTradingPostEachCiv(Simulation::Trade::Int delta) {
    free_civic = Simulation::Trade::add(free_civic, delta);
}

// Linux XP2 RVA 0x2b98660
Simulation::Trade::Int Trade::GetTradeRouteCapacityIncreaseOnMeeting() const { return meeting_capacity; }

// Linux XP2 RVA 0x2422440
void Trade::ChangeTradeRouteCapacityIncreaseOnMeeting(Simulation::Trade::Int delta) {
    meeting_capacity = Simulation::Trade::add(meeting_capacity, delta);
}

// Linux XP2 RVA 0x2b97ae0
void Trade::OnPlayerEraChanged(const GameCore::Trade::Manager& game, const Trade* player, Simulation::Trade::Int era) const {
    if (!player || player->GetPlayer() != GetPlayer()) return;
    for (std::size_t i = 0; i < game.route_prereq_eras.size(); ++i) {
        const auto prereq = game.route_prereq_eras[i];
        if (prereq == -1 || prereq != era || !game.effects.upgrade_routes) continue;
        game.effects.upgrade_routes(GetPlayer());
        if (game.effects.has_capability && game.effects.has_capability(0x1ea085e4u) &&
            game.effects.notify_upgrade)
            game.effects.notify_upgrade(GetPlayer(), static_cast<Simulation::Trade::Int>(i));
        break;
    }
}

// Linux XP2 RVA 0x2b97cc0
void Trade::OnTradePostToBeCreated(const GameCore::Trade::Manager& game, const GameCore::City::Trade* city, Simulation::Trade::Int builder) {
    if (!city || builder != GetPlayer()) return;
    const Simulation::Trade::Int other = city->key.owner;
    if (!Simulation::Trade::within(other, 64) || other == builder || game.players.at(other).city_state) return;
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
void Trade::OnPlayersMet(const GameCore::Trade::Manager& game, const Trade* first, const Trade* second) {
    if (!first || !second || !first->major || !second->major) return;
    if (first->GetPlayer() != GetPlayer() && second->GetPlayer() != GetPlayer()) return;
    if (GetTradeRouteCapacityIncreaseOnMeeting() <= 0) return;
    ChangeCapacity(game, GetTradeRouteCapacityIncreaseOnMeeting());
}

void Trade::ChangeCapacity(const GameCore::Trade::Manager& game, Simulation::Trade::Int delta) {
    // Share the existing capacity implementation. Publish the write before its report.
    Simulation::Score::Player trade;
    trade.id = GetPlayer();
    trade.outgoing_route_capacity = capacity;
    trade.report_capacity = [&](Simulation::Trade::Int id) {
        capacity = trade.GetOutgoingRouteCapacity();
        if (game.effects.report_capacity) game.effects.report_capacity(id);
    };
    trade.ChangeOutgoingRouteCapacity(delta);
}

// Linux XP2 RVA 0x2b97680
Simulation::Trade::Int Trade::GetYieldPerFollowerReligion() const {
    if (!religion) return founded_religion != -1 ? founded_religion : follower_religion;
    const auto& player = religion->owner;
    if (player.GetReligionTypeCreated(religion->game) != -1)
        return player.GetReligionTypeCreated(religion->game);
    if (player.GetReligionInMajorityOfCities(religion->game) != -1)
        return player.GetReligionInMajorityOfCities(religion->game);
    return -1;
}

// Linux XP2 RVA 0x2b96cb0
void Trade::ChangeYieldBonusForProgressDifference(Simulation::Trade::Int divisor) { progress_divisor = divisor; }

// Linux XP2 RVA 0x2b96210
Simulation::Trade::Int Trade::GetFlatYieldBonus(Simulation::Trade::Int yield) const {
    return Simulation::Trade::read_rates(*this, yield).flat;
}

// Linux XP2 RVA 0x2b96260
void Trade::ChangeFlatYieldBonus(Simulation::Trade::Int yield, Simulation::Trade::Int delta) {
    Simulation::Trade::change_rate(*this, yield, &Simulation::Trade::PlayerRates::flat, delta);
}

// Linux XP2 RVA 0x2b962d0
Simulation::Trade::Int Trade::GetFlatYieldBonusForDomestic(Simulation::Trade::Int yield, bool overseas) const {
    const auto& row = Simulation::Trade::read_rates(*this, yield);
    return overseas ? row.domestic_overseas : row.domestic;
}

// Linux XP2 RVA 0x2b96330
void Trade::ChangeFlatYieldBonusForDomestic(Simulation::Trade::Int yield, bool overseas, Simulation::Trade::Int delta) {
    Simulation::Trade::change_rate(*this, yield, overseas ? &Simulation::Trade::PlayerRates::domestic_overseas : &Simulation::Trade::PlayerRates::domestic, delta);
}

// Linux XP2 RVA 0x2b963e0
Simulation::Trade::Int Trade::GetPerSpecialtyDistrictYieldBonusForDomestic(Simulation::Trade::Int yield) const {
    return Simulation::Trade::read_rates(*this, yield).domestic_specialty;
}

// Linux XP2 RVA 0x2b96430
void Trade::ChangePerSpecialtyDistrictYieldBonusForDomestic(Simulation::Trade::Int yield, Simulation::Trade::Int delta) {
    Simulation::Trade::change_rate(*this, yield, &Simulation::Trade::PlayerRates::domestic_specialty, delta);
}

// Linux XP2 RVA 0x2b964a0
Simulation::Trade::Int Trade::GetPerSpecialtyDistrictYieldBonusForInternational(Simulation::Trade::Int yield) const {
    return Simulation::Trade::read_rates(*this, yield).international_specialty;
}

// Linux XP2 RVA 0x2b964f0
void Trade::ChangePerSpecialtyDistrictYieldBonusForInternational(Simulation::Trade::Int yield, Simulation::Trade::Int delta) {
    Simulation::Trade::change_rate(*this, yield, &Simulation::Trade::PlayerRates::international_specialty, delta);
}

// Linux XP2 RVA 0x2b96560
Simulation::Trade::Int Trade::GetFlatYieldBonusForCulturalDominance(Simulation::Trade::Int yield) const {
    return Simulation::Trade::read_rates(*this, yield).cultural;
}

// Linux XP2 RVA 0x2b965b0
void Trade::ChangeFlatYieldBonusForCulturalDominance(Simulation::Trade::Int yield, Simulation::Trade::Int delta) {
    Simulation::Trade::change_rate(*this, yield, &Simulation::Trade::PlayerRates::cultural, delta);
}

// Linux XP2 RVA 0x2b96620
Simulation::Trade::Int Trade::GetFlatYieldBonusForInternational(Simulation::Trade::Int yield, bool overseas) const {
    const auto& row = Simulation::Trade::read_rates(*this, yield);
    return overseas ? row.international_overseas : row.international;
}

// Linux XP2 RVA 0x2b96680
void Trade::ChangeFlatYieldBonusForInternational(Simulation::Trade::Int yield, bool overseas, Simulation::Trade::Int delta) {
    const auto field = overseas ? &Simulation::Trade::PlayerRates::international_overseas : &Simulation::Trade::PlayerRates::international;
    Simulation::Trade::change_rate(*this, yield, field, delta);
}

// Linux XP2 RVA 0x2b96730
Simulation::Trade::Int Trade::GetCityStateDistrictTradeRouteBonus(Simulation::Trade::Int yield) const {
    return Simulation::Trade::read_rates(*this, yield).city_state_district;
}

// Linux XP2 RVA 0x2b96780
void Trade::ChangeCityStateDistrictTradeRouteBonus(Simulation::Trade::Int yield, Simulation::Trade::Int delta) {
    Simulation::Trade::change_rate(*this, yield, &Simulation::Trade::PlayerRates::city_state_district, delta);
}

// Linux XP2 RVA 0x2b967f0
Simulation::Trade::Int Trade::GetOriginYieldForAllyRoute(Simulation::Trade::Int yield) const {
    return Simulation::Trade::read_rates(*this, yield).ally_origin;
}

// Linux XP2 RVA 0x2b96840
void Trade::ChangeOriginYieldForAllyRoute(Simulation::Trade::Int yield, Simulation::Trade::Int delta) {
    Simulation::Trade::change_rate(*this, yield, &Simulation::Trade::PlayerRates::ally_origin, delta);
}

// Linux XP2 RVA 0x2b968b0
Simulation::Trade::Int Trade::GetDestinationYieldForAllyRoute(Simulation::Trade::Int yield) const {
    return Simulation::Trade::read_rates(*this, yield).ally_destination;
}

// Linux XP2 RVA 0x2b96900
void Trade::ChangeDestinationYieldForAllyRoute(Simulation::Trade::Int yield, Simulation::Trade::Int delta) {
    Simulation::Trade::change_rate(*this, yield, &Simulation::Trade::PlayerRates::ally_destination, delta);
}

// Linux XP2 RVA 0x2b96970
Simulation::Trade::Int Trade::GetOriginYieldForSuzerainRoute(Simulation::Trade::Int yield) const {
    return Simulation::Trade::read_rates(*this, yield).suzerain_origin;
}

// Linux XP2 RVA 0x2b969c0
void Trade::ChangeOriginYieldForSuzerainRoute(Simulation::Trade::Int yield, Simulation::Trade::Int delta) {
    Simulation::Trade::change_rate(*this, yield, &Simulation::Trade::PlayerRates::suzerain_origin, delta);
}

// Linux XP2 RVA 0x2b96a30
Simulation::Trade::Int Trade::GetDestinationYieldForSuzerainRoute(Simulation::Trade::Int yield) const {
    return Simulation::Trade::read_rates(*this, yield).suzerain_destination;
}

// Linux XP2 RVA 0x2b96a80
void Trade::ChangeDestinationYieldForSuzerainRoute(Simulation::Trade::Int yield, Simulation::Trade::Int delta) {
    Simulation::Trade::change_rate(*this, yield, &Simulation::Trade::PlayerRates::suzerain_destination, delta);
}

// Linux XP2 RVA 0x2b96af0
Simulation::Trade::Int Trade::GetFlatYieldBonusToOthers(Simulation::Trade::Int yield) const {
    return Simulation::Trade::read_rates(*this, yield).give_foreign;
}

// Linux XP2 RVA 0x2b96b40
void Trade::ChangeFlatYieldBonusToOthers(Simulation::Trade::Int yield, Simulation::Trade::Int delta) {
    Simulation::Trade::change_rate(*this, yield, &Simulation::Trade::PlayerRates::give_foreign, delta);
}

// Linux XP2 RVA 0x2b96cd0
Simulation::Trade::Int Trade::GetYieldPerTradingPostInForeignCity(Simulation::Trade::Int yield, const GameCore::Trade::Manager& game) const {
    if (!Simulation::Trade::within(yield, definitions.yields)) return 0;
    return Simulation::Trade::add(Simulation::Trade::lookup(rates, yield).foreign_post, yield == game.gold ? Simulation::Trade::whole(game.foreign_post_gold) : 0);
}

// Linux XP2 RVA 0x2b96d50
void Trade::ChangeYieldPerTradingPostInForeignCity(Simulation::Trade::Int yield, Simulation::Trade::Int delta) {
    Simulation::Trade::change_rate(*this, yield, &Simulation::Trade::PlayerRates::foreign_post, delta);
}

// Linux XP2 RVA 0x2b96da0
Simulation::Trade::Int Trade::GetYieldPerTradingPostInOwnCity(Simulation::Trade::Int yield, const GameCore::Trade::Manager& game) const {
    if (!Simulation::Trade::within(yield, definitions.yields)) return 0;
    return Simulation::Trade::add(Simulation::Trade::lookup(rates, yield).own_post, yield == game.gold ? Simulation::Trade::whole(game.own_post_gold) : 0);
}

// Linux XP2 RVA 0x2b96e20
void Trade::ChangeYieldPerTradingPostInOwnCity(Simulation::Trade::Int yield, Simulation::Trade::Int delta) {
    Simulation::Trade::change_rate(*this, yield, &Simulation::Trade::PlayerRates::own_post, delta);
}

// Linux XP2 RVA 0x2b96e70
Simulation::Trade::Int Trade::GetInternationalYieldModifier(Simulation::Trade::Int yield) const {
    return Simulation::Trade::read_rates(*this, yield).international_multiplier;
}

// Linux XP2 RVA 0x2b96ec0
void Trade::ChangeInternationalYieldModifier(Simulation::Trade::Int yield, Simulation::Trade::Int delta) {
    Simulation::Trade::change_rate(*this, yield, &Simulation::Trade::PlayerRates::international_multiplier, delta);
}

// Linux XP2 RVA 0x2b96f30
Simulation::Trade::Int Trade::GetOriginYieldModifier(Simulation::Trade::Int yield) const {
    return Simulation::Trade::read_rates(*this, yield).origin_multiplier;
}

// Linux XP2 RVA 0x2b96f80
void Trade::ChangeOriginYieldModifier(Simulation::Trade::Int yield, Simulation::Trade::Int delta) {
    Simulation::Trade::change_rate(*this, yield, &Simulation::Trade::PlayerRates::origin_multiplier, delta);
}

// Linux XP2 RVA 0x2b96ff0
Simulation::Trade::Int Trade::GetDestinationYieldModifier(Simulation::Trade::Int yield) const {
    return Simulation::Trade::read_rates(*this, yield).destination_multiplier;
}

// Linux XP2 RVA 0x2b97040
void Trade::ChangeDestinationYieldModifier(Simulation::Trade::Int yield, Simulation::Trade::Int delta) {
    Simulation::Trade::change_rate(*this, yield, &Simulation::Trade::PlayerRates::destination_multiplier, delta);
}

// Linux XP2 RVA 0x2b971d0
Simulation::Trade::Int Trade::GetYieldForPlayer(Simulation::Trade::Int yield, Simulation::Trade::Int player) const {
    if (!Simulation::Trade::within(player, 64)) return 0;
    return Simulation::Trade::lookup(Simulation::Trade::read_rates(*this, yield).per_player, player);
}

// Linux XP2 RVA 0x2b97250
void Trade::ChangeYieldForPlayer(Simulation::Trade::Int yield, Simulation::Trade::Int player, Simulation::Trade::Int delta) {
    if (Simulation::Trade::within(player, 64) && Simulation::Trade::within(yield, definitions.yields)) {
        auto& value = rates[yield].per_player[player];
        value = Simulation::Trade::add(value, delta);
    }
}

// Linux XP2 RVA 0x2b972c0
Simulation::Trade::Int Trade::GetOriginYieldPerImprovementAtDestination(Simulation::Trade::Int yield, Simulation::Trade::Int improvement) const {
    if (!Simulation::Trade::within(improvement, definitions.improvements)) return 0;
    return Simulation::Trade::lookup(Simulation::Trade::read_rates(*this, yield).origin_improvement, improvement);
}

// Linux XP2 RVA 0x2b97340
void Trade::ChangeOriginYieldPerImprovementAtDestination(Simulation::Trade::Int yield, Simulation::Trade::Int improvement, Simulation::Trade::Int delta) {
    if (Simulation::Trade::within(improvement, definitions.improvements) && Simulation::Trade::within(yield, definitions.yields)) {
        auto& value = rates[yield].origin_improvement[improvement];
        value = Simulation::Trade::add(value, delta);
    }
}

// Linux XP2 RVA 0x2b973b0
Simulation::Trade::Int Trade::GetDestinationYieldPerImprovementAtDestination(Simulation::Trade::Int yield, Simulation::Trade::Int improvement) const {
    if (!Simulation::Trade::within(improvement, definitions.improvements)) return 0;
    return Simulation::Trade::lookup(Simulation::Trade::read_rates(*this, yield).destination_improvement, improvement);
}

// Linux XP2 RVA 0x2b97430
void Trade::ChangeDestinationYieldPerImprovementAtDestination(Simulation::Trade::Int yield, Simulation::Trade::Int improvement, Simulation::Trade::Int delta) {
    if (Simulation::Trade::within(improvement, definitions.improvements) && Simulation::Trade::within(yield, definitions.yields)) {
        auto& value = rates[yield].destination_improvement[improvement];
        value = Simulation::Trade::add(value, delta);
    }
}

// Linux XP2 RVA 0x2b974a0
Simulation::Trade::Int Trade::GetInternationalYieldPerImprovementAtOrigin(Simulation::Trade::Int yield, Simulation::Trade::Int improvement) const {
    if (!Simulation::Trade::within(improvement, definitions.improvements)) return 0;
    return Simulation::Trade::lookup(Simulation::Trade::read_rates(*this, yield).local_improvement, improvement);
}

// Linux XP2 RVA 0x2b97520
void Trade::ChangeInternationalYieldPerImprovementAtOrigin(Simulation::Trade::Int yield, Simulation::Trade::Int improvement, Simulation::Trade::Int delta) {
    if (Simulation::Trade::within(improvement, definitions.improvements) && Simulation::Trade::within(yield, definitions.yields)) {
        auto& value = rates[yield].local_improvement[improvement];
        value = Simulation::Trade::add(value, delta);
    }
}

// Linux XP2 RVA 0x2b97590
Simulation::Trade::Int Trade::GetYieldPerPathTile(Simulation::Trade::Int yield) const {
    return Simulation::Trade::read_rates(*this, yield).path_tile;
}

// Linux XP2 RVA 0x2b975e0
void Trade::ChangeYieldPerPathTile(Simulation::Trade::Int yield, Simulation::Trade::Int delta) {
    Simulation::Trade::change_rate(*this, yield, &Simulation::Trade::PlayerRates::path_tile, delta);
}

// Linux XP2 RVA 0x2b97630
Simulation::Trade::Int Trade::GetYieldPerFollower(Simulation::Trade::Int yield) const {
    return Simulation::Trade::read_rates(*this, yield).per_follower;
}

// Linux XP2 RVA 0x2b976d0
void Trade::ChangeYieldPerFollower(Simulation::Trade::Int yield, Simulation::Trade::Int delta) {
    Simulation::Trade::change_rate(*this, yield, &Simulation::Trade::PlayerRates::per_follower, delta);
}

// Linux XP2 RVA 0x2b97720
Simulation::Trade::Int Trade::GetOriginYieldPerTerrainForDomestic(Simulation::Trade::Int yield, Simulation::Trade::Int terrain) const {
    if (!Simulation::Trade::within(terrain, definitions.terrains)) return 0;
    return Simulation::Trade::lookup(Simulation::Trade::read_rates(*this, yield).origin_domestic_terrain, terrain);
}

// Linux XP2 RVA 0x2b977a0
void Trade::ChangeOriginYieldPerTerrainForDomestic(Simulation::Trade::Int yield, Simulation::Trade::Int terrain, Simulation::Trade::Int delta) {
    if (Simulation::Trade::within(terrain, definitions.terrains) && Simulation::Trade::within(yield, definitions.yields)) {
        auto& value = rates[yield].origin_domestic_terrain[terrain];
        value = Simulation::Trade::add(value, delta);
    }
}

// Linux XP2 RVA 0x2b97810
Simulation::Trade::Int Trade::GetDestinationYieldPerTerrainForDomestic(Simulation::Trade::Int yield, Simulation::Trade::Int terrain) const {
    if (!Simulation::Trade::within(terrain, definitions.terrains)) return 0;
    return Simulation::Trade::lookup(Simulation::Trade::read_rates(*this, yield).destination_domestic_terrain, terrain);
}

// Linux XP2 RVA 0x2b97890
void Trade::ChangeDestinationYieldPerTerrainForDomestic(Simulation::Trade::Int yield, Simulation::Trade::Int terrain, Simulation::Trade::Int delta) {
    if (Simulation::Trade::within(terrain, definitions.terrains) && Simulation::Trade::within(yield, definitions.yields)) {
        auto& value = rates[yield].destination_domestic_terrain[terrain];
        value = Simulation::Trade::add(value, delta);
    }
}

// Linux XP2 RVA 0x2b97900
Simulation::Trade::Int Trade::GetOriginYieldPerTerrainForInternational(Simulation::Trade::Int yield, Simulation::Trade::Int terrain) const {
    if (!Simulation::Trade::within(terrain, definitions.terrains)) return 0;
    return Simulation::Trade::lookup(Simulation::Trade::read_rates(*this, yield).origin_international_terrain, terrain);
}

// Linux XP2 RVA 0x2b97980
void Trade::ChangeOriginYieldPerTerrainForInternational(Simulation::Trade::Int yield, Simulation::Trade::Int terrain, Simulation::Trade::Int delta) {
    if (Simulation::Trade::within(terrain, definitions.terrains) && Simulation::Trade::within(yield, definitions.yields)) {
        auto& value = rates[yield].origin_international_terrain[terrain];
        value = Simulation::Trade::add(value, delta);
    }
}

// Linux XP2 RVA 0x2b979f0
Simulation::Trade::Int Trade::GetDestinationYieldPerTerrainForInternational(Simulation::Trade::Int yield, Simulation::Trade::Int terrain) const {
    if (!Simulation::Trade::within(terrain, definitions.terrains)) return 0;
    return Simulation::Trade::lookup(Simulation::Trade::read_rates(*this, yield).destination_international_terrain, terrain);
}

// Linux XP2 RVA 0x2b97a70
void Trade::ChangeDestinationYieldPerTerrainForInternational(Simulation::Trade::Int yield, Simulation::Trade::Int terrain, Simulation::Trade::Int delta) {
    if (Simulation::Trade::within(terrain, definitions.terrains) && Simulation::Trade::within(yield, definitions.yields)) {
        auto& value = rates[yield].destination_international_terrain[terrain];
        value = Simulation::Trade::add(value, delta);
    }
}

// Linux XP2 RVA 0x2b97ea0
Simulation::Trade::Int Trade::GetFlatYieldBonusForCityState(Simulation::Trade::Int yield) const {
    return Simulation::Trade::read_rates(*this, yield).city_state;
}

// Linux XP2 RVA 0x2b97ef0
void Trade::ChangeFlatYieldBonusForCityState(Simulation::Trade::Int yield, Simulation::Trade::Int delta) {
    Simulation::Trade::change_rate(*this, yield, &Simulation::Trade::PlayerRates::city_state, delta);
}

} // namespace GameCore::Player

namespace GameCore::Unit {

// Linux XP2 RVA 0x2429480
Simulation::Trade::CityID Trade::GetLastDestinationTradeCity() const { return destination; }

// Linux XP2 RVA 0x2c48670
bool Trade::IsOnActiveRoute(const GameCore::Trade::Manager* game) const {
    return key != Simulation::Trade::UnitID{} && game && origin != Simulation::Trade::no_city && destination != Simulation::Trade::no_city &&
        game->HasOutgoingRoute(origin, destination, key);
}

// Linux XP2 RVA 0x2c48750
void Trade::SetActiveRoute(Simulation::Trade::CityID from, Simulation::Trade::CityID to, const std::function<void(Simulation::Trade::UnitID)>& report) {
    if (!Simulation::Trade::valid(from) || !Simulation::Trade::valid(to)) return;
    origin = from;
    destination = to;
    if (report) report(key);
}

} // namespace GameCore::Unit

namespace GameCore::Trade {

// Linux XP2 RVA 0x2c117c0
void Route::Initialize(Simulation::Trade::Int number, Simulation::Trade::Int start, Simulation::Trade::UnitID unit, Simulation::Trade::CityID from, Simulation::Trade::CityID to, Simulation::Trade::Int yields) {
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
Simulation::Trade::Int Route::GetID() const { return id; }

// Linux XP2 RVA 0x2bfd7f0
Simulation::Trade::UnitID Route::GetTraderUnit() const { return trader; }

// Linux XP2 RVA 0x2c11a20
Simulation::Trade::Int Route::GetResourceTypeAttached() const { return resource; }

// Linux XP2 RVA 0x2c11a30
Simulation::Trade::Int Route::GetResourceAmountAttached() const { return resource_amount; }

// Linux XP2 RVA 0x2c11a40
void Route::SetResourceAttached(Simulation::Trade::Int type, Simulation::Trade::Int amount) {
    resource = type;
    resource_amount = amount;
}

// Linux XP2 RVA 0x2c0d2b0
void Route::SetFinalizing() { finalizing = true; }

// Linux XP2 RVA 0x2c11860
void Route::AdjustOriginYieldAmount(Simulation::Trade::Int yield, Simulation::Trade::Int delta) {
    if (static_cast<unsigned>(yield) < origin_bonus.size())
        origin_bonus[yield] = Simulation::Trade::add(origin_bonus[yield], delta);
}

// Linux XP2 RVA 0x2c118c0
void Route::AdjustDestinationYieldAmount(Simulation::Trade::Int yield, Simulation::Trade::Int delta) {
    if (static_cast<unsigned>(yield) < destination_bonus.size())
        destination_bonus[yield] = Simulation::Trade::add(destination_bonus[yield], delta);
}

// Linux XP2 RVA 0x2c11cb0
Simulation::Trade::Int Route::GetOriginYieldBonus(Simulation::Trade::Int yield) const {
    return static_cast<unsigned>(yield) < origin_bonus.size() ? origin_bonus[yield] : 0;
}

// Linux XP2 RVA 0x2c11d00
Simulation::Trade::Int Route::GetDestinationYieldBonus(Simulation::Trade::Int yield) const {
    return static_cast<unsigned>(yield) < destination_bonus.size() ? destination_bonus[yield] : 0;
}

// Linux XP2 RVA 0x2c11920
Simulation::Trade::Int Route::GetOriginYieldAmount(Manager& game, Simulation::Trade::Int yield) const {
    return game.CalculateTradeRouteOriginYield(origin, destination, yield, resource, false);
}

// Linux XP2 RVA 0x2c119a0
Simulation::Trade::Int Route::GetDestinationYieldAmount(Manager& game, Simulation::Trade::Int yield) const {
    return game.CalculateTradeRouteDestinationYield(origin, destination, yield, resource, false);
}

// Linux XP2 RVA 0x2bf9350
void Edge::AddNewRoute(const Route& value) {
    if (active) return;
    route = value;
    active = true;
    cursor = 0;
    forward = true;
    starts = Simulation::Trade::add(starts, 1);
}

// Linux XP2 RVA 0x2bf9400
void Edge::RemoveCurrentRoute() {
    if (!active) return;
    active = false;
    ends = Simulation::Trade::add(ends, 1);
}

// Linux XP2 RVA 0x2bf94a0
void Edge::AddNewPathFromCacheResult(const GameCore::Map::IInstance& map, const std::vector<Simulation::PlotCoord>& nodes) {
    path.clear();
    if (nodes.size() < 2) return;
    for (auto it = nodes.rbegin(); it != nodes.rend(); ++it) {
        if (map.IsPlot(*it)) path.push_back(map.GetPlotIndex(*it));
    }
}

// Linux XP2 RVA 0x2bf9210
Simulation::Trade::Int Edge::AdvancePathToNextPlot() {
    if (!IsValid() || !active || path.empty() || cursor < 0) return -1;
    if (static_cast<unsigned>(cursor) == path.size() - 1) forward = false;
    if (cursor == 0) forward = true;
    cursor = Simulation::Trade::add(cursor, forward ? 1 : -1);
    return path.at(cursor);
}

// Linux XP2 RVA 0x2bf8520
Vertex::Vertex() = default;

// Linux XP2 RVA 0x2bf85e0
Vertex::Vertex(Kind type) : kind(type) {}

// Linux XP2 RVA 0x2bf85f0
Vertex::Vertex(Simulation::Trade::CityID key) : kind(Kind::city), city(key) {}

// Linux XP2 RVA 0x2bf8620
Vertex::Vertex(Simulation::Trade::UnitID key) : kind(Kind::unit), city{key.owner, key.id} {}

// Linux XP2 RVA 0x2bf8650
Vertex::Vertex(Simulation::PlotCoord p) : kind(Kind::plot), city{p.x, static_cast<std::uint32_t>(p.y)} {}

// Linux XP2 RVA 0x2bf8670
Vertex::Vertex(Kind type, Simulation::Trade::Int first, Simulation::Trade::Int second)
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
        static_cast<std::uint64_t>(static_cast<Simulation::Trade::Int>(city.id));
    std::uint32_t hash = 0x811c9dc5;
    for (unsigned i = 0; i < 8; ++i) {
        hash = (hash ^ static_cast<std::uint8_t>(packed)) * 0x1000193u;
        packed >>= 8;
    }
    return hash;
}

// Linux XP2 RVA 0x2bf8680
Simulation::Trade::Int Vertex::GetPlayer(const Manager* game) const {
    if (kind == Kind::city || kind == Kind::unit) return city.owner;
    if (kind == Kind::plot && game) {
        const auto hex = AsPlotCoord();
        if (const auto* plot = game->map.GetPlotAtHex(hex.x, hex.y))
            return game->Tile(plot->location)->owner;
    }
    return -1;
}

// Linux XP2 RVA 0x2bf86d0
Simulation::Trade::CityID Vertex::AsCityID() const {
    return {static_cast<std::int16_t>(city.owner), city.id};
}

// Linux XP2 RVA 0x2bf86f0
Simulation::Trade::UnitID Vertex::AsUnitID() const {
    return {static_cast<std::int16_t>(city.owner), city.id};
}

// Linux XP2 RVA 0x2bf8710
Simulation::PlotCoord Vertex::AsPlotCoord() const { return {city.owner, static_cast<Simulation::Trade::Int>(city.id)}; }

// Linux XP2 RVA 0x2bf8730
bool Vertex::HasActiveTradingPost(Simulation::Trade::Int player, const Manager& game) const {
    if (kind != Kind::city) return false;
    const auto* record = Simulation::Trade::city(game, AsCityID());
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
    archive_id = GameCore::Player::ComponentID{-1, 13, static_cast<std::uint32_t>(id)}.GetBits();
}

// Linux XP2 RVA 0x2bf92f0
void Edge::Initialize(Simulation::Trade::Int number, const Vertex& from, const Vertex& to) {
    id = number;
    origin = from;
    destination = to;
    AttachAutoArchive();
}

// Linux XP2 RVA 0x2bfcc80
Simulation::Trade::Int Edge::GetID() const { return id; }

// Linux XP2 RVA 0x2bf91c0
bool Edge::IsValid() const { return id != -1 && origin.IsValid() && destination.IsValid(); }

// Linux XP2 RVA 0x2bf9460
void Edge::AddNewPath(const Simulation::Trade::Path& value) {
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

} // namespace GameCore::Trade

namespace Simulation::Trade {

namespace {
std::optional<std::size_t> position(const GameCore::Trade::Graph::Adjacency& index, GameCore::Trade::Vertex from, GameCore::Trade::Vertex to) {
    const auto row = index.find(from);
    if (row == index.end()) return {};
    const auto found = row->second.find(to);
    if (found == row->second.end()) return {};
    return found->second;
}

// Preserve the supplied adjacency order when visiting a single vertex.
template<class Visit>
void visit_routes(const GameCore::Trade::Graph& graph, const GameCore::Trade::Graph::Adjacency& index, GameCore::Trade::Vertex vertex, Visit&& visit) {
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

}

namespace GameCore::Trade {

// Linux XP2 RVA 0x2bfc690
bool Graph::Validate() const {
    if (by_id.size() != edges.size()) return false;
    for (std::size_t i = 0; i < edges.size(); ++i) {
        const auto& edge = edges[i];
        const auto found = by_id.find(edge.id);
        if (found == by_id.end() || found->second != i) return false;
        const auto& from = edge.origin;
        const auto& to = edge.destination;
        if (Simulation::Trade::position(outgoing, from, to) != i || Simulation::Trade::position(incoming, to, from) != i) return false;
    }
    auto count = [](const Adjacency& index) {
        std::size_t n = 0;
        for (const auto& row : index) n += row.second.size();
        return n;
    };
    return count(outgoing) == by_id.size() && count(incoming) == by_id.size();
}

// Linux XP2 RVA 0x2bfc5f0
Edge* Graph::EditEdge(Simulation::Trade::Int id) {
    const auto found = by_id.find(id);
    return found == by_id.end() ? nullptr : &edges.at(found->second);
}

// Linux XP2 RVA 0x2bfc340
Edge* Graph::EditEdge(Vertex from, Vertex to) {
    const auto i = Simulation::Trade::position(outgoing, from, to);
    return i ? &edges.at(*i) : nullptr;
}

// Linux XP2 RVA 0x2bfc2d0
Edge* Graph::EditEdge(Simulation::Trade::CityID from, Simulation::Trade::CityID to) {
    return EditEdge(Vertex(from), Vertex(to));
}

// Linux XP2 RVA 0x2bfc440
Edge* Graph::AddEdge(Vertex from, Vertex to) {
    if (GetEdge(from, to)) return nullptr;
    const auto i = edges.size();
    auto& edge = edges.emplace_back();
    edge.Initialize(next_id, from, to);
    next_id = Simulation::Trade::add(next_id, 1);
    by_id[edge.GetID()] = i;
    outgoing[from][to] = i;
    incoming[to][from] = i;
    return &edge;
}

// Linux XP2 RVA 0x2bfc3d0
Edge* Graph::AddEdge(Simulation::Trade::CityID from, Simulation::Trade::CityID to) {
    return AddEdge(Vertex(from), Vertex(to));
}

// Linux XP2 RVA 0x2bfbe00
bool Graph::RemoveEdgeByID(Simulation::Trade::Int id) {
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
void Graph::AddPath(Simulation::Trade::CityID from, Simulation::Trade::CityID to, const Simulation::Trade::Path& path) {
    auto* edge = EditEdge(Vertex(from), Vertex(to));
    if (!edge) edge = AddEdge(Vertex(from), Vertex(to));
    if (edge) edge->AddNewPath(path);
}

// Linux XP2 RVA 0x2bfb680
void Graph::AddRouteToCity(Simulation::Trade::CityID from, Simulation::Trade::CityID to, const Route& route) {
    AddRoute(from, to, route);
}

// Linux XP2 RVA 0x2bfb700
void Graph::AddRoute(Simulation::Trade::CityID from, Simulation::Trade::CityID to, const Route& route) {
    auto* edge = EditEdge(from, to);
    if (edge && !edge->path.empty()) edge->AddNewRoute(route);
}

// Linux XP2 RVA 0x2bfb890
Route* Graph::EditRoute(Simulation::Trade::CityID from, Simulation::Trade::CityID to) {
    return EditRoute(Vertex(from), Vertex(to));
}

// Linux XP2 RVA 0x2bfb900
Route* Graph::EditRoute(Vertex from, Vertex to) {
    auto* edge = EditEdge(from, to);
    return edge && edge->active ? &edge->route : nullptr;
}

// Linux XP2 RVA 0x2bfc1d0
const Edge* Graph::GetEdge(Simulation::Trade::CityID from, Simulation::Trade::CityID to) const {
    return GetEdge(Vertex(from), Vertex(to));
}

// Linux XP2 RVA 0x2bfc240
const Edge* Graph::GetEdge(Vertex from, Vertex to) const {
    const auto i = Simulation::Trade::position(outgoing, from, to);
    return i ? &edges.at(*i) : nullptr;
}

// Linux XP2 RVA 0x2bfb930
const Route* Graph::GetRoute(Simulation::Trade::CityID from, Simulation::Trade::CityID to) const {
    return GetRoute(Vertex(from), Vertex(to));
}

// Linux XP2 RVA 0x2bfb9a0
const Route* Graph::GetRoute(Vertex from, Vertex to) const {
    const auto* edge = GetEdge(from, to);
    return edge && edge->active ? &edge->route : nullptr;
}

// Linux XP2 RVA 0x2bfb9d0
Simulation::Trade::Int Graph::CountRouteToCityStarts(Simulation::Trade::CityID from, Simulation::Trade::CityID to) const {
    return CountRouteStarts(Vertex(from), Vertex(to));
}

// Linux XP2 RVA 0x2bfba40
Simulation::Trade::Int Graph::CountRouteStarts(Vertex from, Vertex to) const {
    const auto* edge = GetEdge(from, to);
    return edge ? edge->starts : 0;
}

// Linux XP2 RVA 0x2bfba60
Simulation::Trade::Int Graph::CountRouteToCityCompletions(Simulation::Trade::CityID from, Simulation::Trade::CityID to) const {
    return CountRouteCompletions(Vertex(from), Vertex(to));
}

// Linux XP2 RVA 0x2bfbad0
Simulation::Trade::Int Graph::CountRouteCompletions(Vertex from, Vertex to) const {
    const auto* edge = GetEdge(from, to);
    return edge ? edge->ends : 0;
}

// Linux XP2 RVA 0x2bfc680
bool Graph::HasPath(Simulation::Trade::CityID from, Simulation::Trade::CityID to) const {
    return GetPath(from, to) != nullptr;
}

// Linux XP2 RVA 0x2bfbc50
const Simulation::Trade::Path* Graph::GetPath(Simulation::Trade::CityID from, Simulation::Trade::CityID to) const {
    const auto* edge = GetEdge(from, to);
    return edge && !edge->path.empty() ? &edge->path : nullptr;
}

// Linux XP2 RVA 0x2bfb740
bool Graph::HasRouteToCity(Simulation::Trade::CityID from, Simulation::Trade::CityID to) const {
    return HasRoute(from, to);
}

// Linux XP2 RVA 0x2bfb7c0
bool Graph::HasRouteToCity(Simulation::Trade::CityID from, Simulation::Trade::CityID to, Simulation::Trade::UnitID trader) const {
    return HasRoute(from, to, trader);
}

// Linux XP2 RVA 0x2bfb7b0
bool Graph::HasRoute(Simulation::Trade::CityID from, Simulation::Trade::CityID to) const {
    return GetRoute(from, to) != nullptr;
}

// Linux XP2 RVA 0x2bfb850
bool Graph::HasRoute(Simulation::Trade::CityID from, Simulation::Trade::CityID to, Simulation::Trade::UnitID trader) const {
    auto* route = GetRoute(from, to);
    return route && route->trader == trader;
}

// Linux XP2 RVA 0x2bf9ad0
bool Graph::RemoveRouteByCityPair(Simulation::Trade::CityID from, Simulation::Trade::CityID to, CityRouteInfo& removed) {
    auto* edge = EditEdge(from, to);
    if (!edge || !edge->active) return false;
    removed.route = edge->route;
    removed.origin = from;
    removed.destination = to;
    edge->RemoveCurrentRoute();
    return true;
}

} // namespace GameCore::Trade

namespace Simulation::Trade {

namespace {
void copy_removed(GameCore::Trade::Edge& edge, GameCore::Trade::CityRouteInfo& removed) {
    removed.route = edge.route;
    removed.origin = edge.origin.AsCityID();
    removed.destination = edge.destination.AsCityID();
    edge.RemoveCurrentRoute();
}
} // namespace

}

namespace GameCore::Trade {

// Linux XP2 RVA 0x2bf9dc0
void Graph::RemoveRouteByUnit(Simulation::Trade::UnitID unit, CityRouteInfo& removed) {
    for (auto& edge : edges) {
        if (edge.active && edge.route.GetTraderUnit() == unit) {
            Simulation::Trade::copy_removed(edge, removed);
            return;
        }
    }
}

// Linux XP2 RVA 0x2bf9f00
void Graph::RemoveRoutesByCity(Simulation::Trade::CityID key, std::vector<CityRouteInfo>& removed) {
    for (auto& edge : edges)
        if (edge.active && (edge.origin == Vertex(key) || edge.destination == Vertex(key)))
            Simulation::Trade::copy_removed(edge, removed.emplace_back());
}

// Linux XP2 RVA 0x2bfa0c0
void Graph::RemoveRoutesByPlayer(Simulation::Trade::Int player, std::vector<CityRouteInfo>& removed) {
    for (auto& edge : edges)
        if (edge.active && (edge.origin.GetPlayer() == player || edge.destination.GetPlayer() == player))
            Simulation::Trade::copy_removed(edge, removed.emplace_back());
}

// Linux XP2 RVA 0x2bf9c20
void Graph::RemoveRoutesByPlayerPair(Simulation::Trade::Int from, Simulation::Trade::Int to, std::vector<CityRouteInfo>& removed) {
    for (auto& edge : edges) {
        if (edge.origin.GetPlayer() != from || edge.destination.GetPlayer() != to || !edge.active) continue;
        Simulation::Trade::copy_removed(edge, removed.emplace_back());
    }
}

// Linux XP2 RVA 0x20e3620
Simulation::Trade::CityID Route::GetOriginCity() const { return origin; }

// Linux XP2 RVA 0x20e35b0
Simulation::Trade::CityID Route::GetDestinationCity() const { return destination; }

// Linux XP2 RVA 0x2bfa270
bool Graph::HasActiveRoute(Simulation::Trade::Int index) const {
    for (const auto& edge : edges)
        if (edge.active && std::ranges::find(edge.path, index) != edge.path.end()) return true;
    return false;
}

// Linux XP2 RVA 0x2c0bc00
bool Manager::HasActiveRoute(const GameCore::Map::IInstance::Plot& plot) const {
    return HasActiveRoute(plot.GetIndex(map));
}

// Linux XP2 RVA 0x2c0bc20
bool Manager::HasActiveRoute(Simulation::Trade::Int index) const {
    return graph.HasActiveRoute(index);
}

// Linux XP2 RVA 0x2c0bc30
bool Manager::HasActiveRoute(Simulation::PlotCoord plot) const {
    return HasActiveRoute(map.GetPlotIndex(plot));
}

// Linux XP2 RVA 0x2bfa340
std::uint64_t Graph::GetPlotRouteConnectivity(const Manager& game, Simulation::PlotCoord plot) const {
    const auto& map = game.map;
    const Simulation::Trade::Int index = map.GetPlotIndex(plot);
    std::uint64_t bits = 0;
    auto direction = [&](Simulation::Trade::Int first, Simulation::Trade::Int second) {
        Simulation::Trade::Int neighbor = first == index ? second : first;
        if (game.effects.portal_source && map.GetPlotDistance(first, second) != 1 &&
            Simulation::Trade::lookup(game.plots, first).portal && Simulation::Trade::lookup(game.plots, second).portal) {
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
            const Simulation::Trade::Int before = direction(edge.path[i - 1], index);
            const Simulation::Trade::Int after = direction(index, edge.path[i + 1]);
            if (before == after) continue;
            const Simulation::Trade::Int shift = 10 * before + 2 * (after - (before < after));
            bits |= std::uint64_t(edge.active ? 1 : 3) << (shift & 63);
        }
    }
    return bits;
}

// Linux XP2 RVA 0x2c0bc60
std::uint64_t Manager::GetPlotRouteConnectivity(Simulation::PlotCoord plot) const {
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
void Graph::IterateOutgoingRoutes(Simulation::Trade::CityID city, const std::function<void(const Route&)>& visit) const {
    Simulation::Trade::visit_routes(*this, outgoing, Vertex(city), visit);
}

// Linux XP2 RVA 0x20e0820
void Manager::IterateOutgoingRoutes(Simulation::Trade::CityID city, const std::function<void(const Route&)>& visit) const {
    graph.IterateOutgoingRoutes(city, visit);
}

} // namespace GameCore::Trade

namespace GameCore::City {

// Linux XP2 RVA 0x28c79d0
Trade::Trade() : key(Simulation::Trade::no_city), posts(64, false) {}

Trade::Trade(Simulation::Trade::CityID parent, Simulation::Trade::Int location, Simulation::Trade::Int yields) : Trade() {
    plot = location;
    Initialize(parent, yields);
}

// Linux XP2 RVA 0x28c77e0
void Trade::InitializeLists(Simulation::Trade::Int yields) {
    // All fourteen vectors resize together and retain their common prefix.
    rates.resize(yields);
}

// Linux XP2 RVA 0x28c7ce0
void Trade::Initialize(Simulation::Trade::CityID parent, Simulation::Trade::Int yields) {
    key = parent;
    InitializeLists(yields);
}

// Linux XP2 RVA 0x28c8b10
Simulation::Trade::CityID Trade::GetCity() const { return key; }

} // namespace GameCore::City

namespace GameCore::Trade {

// Linux XP2 RVA 0x2bfaa70
void Graph::IterateIncomingRoutes(Simulation::Trade::CityID city, const std::function<void(const Route&)>& visit) const {
    Simulation::Trade::visit_routes(*this, incoming, Vertex(city), visit);
}

// Linux XP2 RVA 0x20e07c0
void Manager::IterateIncomingRoutes(Simulation::Trade::CityID city, const std::function<void(const Route&)>& visit) const {
    graph.IterateIncomingRoutes(city, visit);
}

} // namespace GameCore::Trade

namespace GameCore::City {

// Linux XP2 RVA 0x28c7d80
void Trade::IterateIncomingRoutes(const GameCore::Trade::Manager* game, const std::function<void(const GameCore::Trade::Route&)>& visit) const {
    if (game) game->IterateIncomingRoutes(GetCity(), visit);
}

} // namespace GameCore::City

namespace GameCore::Trade {

// Linux XP2 RVA 0x2c0b970
Simulation::Trade::Int Manager::CountOutgoingRoutes(Simulation::Trade::CityID city) const {
    return graph.CountOutgoingRoutes(city);
}

// Linux XP2 RVA 0x2c0ba90
Simulation::Trade::Int Manager::CountIncomingRoutes(Simulation::Trade::CityID city) const {
    return graph.CountIncomingRoutes(city);
}

} // namespace GameCore::Trade

namespace GameCore::City {

// Linux XP2 RVA 0x28c7de0
Simulation::Trade::Int Trade::CountOutgoingRoutes(const GameCore::Trade::Manager* game) const {
    return game ? game->CountOutgoingRoutes(GetCity()) : 0;
}

// Linux XP2 RVA 0x28c7e30
Simulation::Trade::Int Trade::CountIncomingRoutes(const GameCore::Trade::Manager* game) const {
    return game ? game->CountIncomingRoutes(GetCity()) : 0;
}

} // namespace GameCore::City

namespace Simulation::Trade {

namespace {
const CityRates& read_rates(const GameCore::City::Trade& city, Int yield) {
    static const CityRates empty{};
    return static_cast<unsigned>(yield) < city.rates.size() ? city.rates[yield] : empty;
}

void change_rate(GameCore::City::Trade& city, Int yield, Int CityRates::*field, Int delta) {
    if (static_cast<unsigned>(yield) >= city.rates.size()) return;
    auto& value = city.rates[yield].*field;
    value = add(value, delta);
}
} // namespace

}

namespace GameCore::City {

// Linux XP2 RVA 0x28c7e80
Simulation::Trade::Int Trade::GetFlatYieldBonusToOthersForDomestic(Simulation::Trade::Int yield) const {
    return Simulation::Trade::read_rates(*this, yield).give_domestic;
}

// Linux XP2 RVA 0x28c7ed0
void Trade::ChangeFlatYieldBonusToOthersForDomestic(Simulation::Trade::Int yield, Simulation::Trade::Int delta) {
    Simulation::Trade::change_rate(*this, yield, &Simulation::Trade::CityRates::give_domestic, delta);
}

// Linux XP2 RVA 0x28c7f10
Simulation::Trade::Int Trade::GetFlatYieldBonusToOthers(Simulation::Trade::Int yield) const {
    return Simulation::Trade::read_rates(*this, yield).give_foreign;
}

// Linux XP2 RVA 0x28c7f60
void Trade::ChangeFlatYieldBonusToOthers(Simulation::Trade::Int yield, Simulation::Trade::Int delta) {
    Simulation::Trade::change_rate(*this, yield, &Simulation::Trade::CityRates::give_foreign, delta);
}

// Linux XP2 RVA 0x28c7fa0
Simulation::Trade::Int Trade::GetFlatYieldBonusFromOthers(Simulation::Trade::Int yield) const {
    return Simulation::Trade::read_rates(*this, yield).receive_foreign;
}

// Linux XP2 RVA 0x28c7ff0
void Trade::ChangeFlatYieldBonusFromOthers(Simulation::Trade::Int yield, Simulation::Trade::Int delta) {
    Simulation::Trade::change_rate(*this, yield, &Simulation::Trade::CityRates::receive_foreign, delta);
}

// Linux XP2 RVA 0x28c8030
Simulation::Trade::Int Trade::GetFlatYieldBonusForDomestic(Simulation::Trade::Int yield) const {
    return Simulation::Trade::read_rates(*this, yield).domestic;
}

// Linux XP2 RVA 0x28c8080
void Trade::ChangeFlatYieldBonusForDomestic(Simulation::Trade::Int yield, Simulation::Trade::Int delta) {
    Simulation::Trade::change_rate(*this, yield, &Simulation::Trade::CityRates::domestic, delta);
}

// Linux XP2 RVA 0x28c80c0
Simulation::Trade::Int Trade::GetFlatYieldBonusForInternational(Simulation::Trade::Int yield) const {
    return Simulation::Trade::read_rates(*this, yield).international;
}

// Linux XP2 RVA 0x28c8110
void Trade::ChangeFlatYieldBonusForInternational(Simulation::Trade::Int yield, Simulation::Trade::Int delta) {
    Simulation::Trade::change_rate(*this, yield, &Simulation::Trade::CityRates::international, delta);
}

// Linux XP2 RVA 0x28c8150
Simulation::Trade::Int Trade::GetYieldPerLocalBonusResourceForDomestic(Simulation::Trade::Int yield) const {
    return Simulation::Trade::read_rates(*this, yield).domestic_bonus;
}

// Linux XP2 RVA 0x28c81a0
void Trade::ChangeYieldPerLocalBonusResourceForDomestic(Simulation::Trade::Int yield, Simulation::Trade::Int delta) {
    Simulation::Trade::change_rate(*this, yield, &Simulation::Trade::CityRates::domestic_bonus, delta);
}

// Linux XP2 RVA 0x28c81e0
Simulation::Trade::Int Trade::GetYieldPerLocalBonusResourceForInternational(Simulation::Trade::Int yield) const {
    return Simulation::Trade::read_rates(*this, yield).foreign_bonus;
}

// Linux XP2 RVA 0x28c8230
void Trade::ChangeYieldPerLocalBonusResourceForInternational(Simulation::Trade::Int yield, Simulation::Trade::Int delta) {
    Simulation::Trade::change_rate(*this, yield, &Simulation::Trade::CityRates::foreign_bonus, delta);
}

// Linux XP2 RVA 0x28c8270
Simulation::Trade::Int Trade::GetYieldPerDestinationLuxuryResourceForInternational(Simulation::Trade::Int yield) const {
    return Simulation::Trade::read_rates(*this, yield).foreign_destination_luxury;
}

// Linux XP2 RVA 0x28c82c0
void Trade::ChangeYieldPerDestinationLuxuryResourceForInternational(Simulation::Trade::Int yield, Simulation::Trade::Int delta) {
    Simulation::Trade::change_rate(*this, yield, &Simulation::Trade::CityRates::foreign_destination_luxury, delta);
}

// Linux XP2 RVA 0x28c8300
Simulation::Trade::Int Trade::GetYieldPerLocalLuxuryResourceForInternational(Simulation::Trade::Int yield) const {
    return Simulation::Trade::read_rates(*this, yield).foreign_luxury;
}

// Linux XP2 RVA 0x28c8350
void Trade::ChangeYieldPerLocalLuxuryResourceForInternational(Simulation::Trade::Int yield, Simulation::Trade::Int delta) {
    Simulation::Trade::change_rate(*this, yield, &Simulation::Trade::CityRates::foreign_luxury, delta);
}

// Linux XP2 RVA 0x28c8390
Simulation::Trade::Int Trade::GetYieldPerDestinationStrategicResourceForDomestic(Simulation::Trade::Int yield) const {
    return Simulation::Trade::read_rates(*this, yield).domestic_destination_strategic;
}

// Linux XP2 RVA 0x28c83e0
void Trade::ChangeYieldPerDestinationStrategicResourceForDomestic(Simulation::Trade::Int yield, Simulation::Trade::Int delta) {
    Simulation::Trade::change_rate(*this, yield, &Simulation::Trade::CityRates::domestic_destination_strategic, delta);
}

// Linux XP2 RVA 0x28c8420
Simulation::Trade::Int Trade::GetYieldPerDestinationStrategicResourceForInternational(Simulation::Trade::Int yield) const {
    return Simulation::Trade::read_rates(*this, yield).foreign_destination_strategic;
}

// Linux XP2 RVA 0x28c8470
void Trade::ChangeYieldPerDestinationStrategicResourceForInternational(Simulation::Trade::Int yield, Simulation::Trade::Int delta) {
    Simulation::Trade::change_rate(*this, yield, &Simulation::Trade::CityRates::foreign_destination_strategic, delta);
}

// Linux XP2 RVA 0x28c84b0
Simulation::Trade::Int Trade::GetYieldPerLocalStrategicResourceForInternational(Simulation::Trade::Int yield) const {
    return Simulation::Trade::read_rates(*this, yield).foreign_strategic;
}

// Linux XP2 RVA 0x28c8500
void Trade::ChangeYieldPerLocalStrategicResourceForInternational(Simulation::Trade::Int yield, Simulation::Trade::Int delta) {
    Simulation::Trade::change_rate(*this, yield, &Simulation::Trade::CityRates::foreign_strategic, delta);
}

// Linux XP2 RVA 0x28c8540
Simulation::Trade::Int Trade::GetYieldPerMajorTradePartner(Simulation::Trade::Int yield) const {
    return Simulation::Trade::read_rates(*this, yield).per_major_partner;
}

// Linux XP2 RVA 0x28c8590
void Trade::ChangeYieldPerMajorTradePartner(Simulation::Trade::Int yield, Simulation::Trade::Int delta) {
    Simulation::Trade::change_rate(*this, yield, &Simulation::Trade::CityRates::per_major_partner, delta);
}

// Linux XP2 RVA 0x28c87e0
Simulation::Trade::Int Trade::GetNumForeignRoutesPassingThrough() const { return foreign_routes; }

// Linux XP2 RVA 0x28c87f0
void Trade::ChangeYieldFromForeignRoutesPassingThrough(Simulation::Trade::Int yield, Simulation::Trade::Int delta) {
    Simulation::Trade::change_rate(*this, yield, &Simulation::Trade::CityRates::per_foreign_route, delta);
}

// Linux XP2 RVA 0x28c7d20
void Trade::IterateOutgoingRoutes(const GameCore::Trade::Manager* game, const std::function<void(const GameCore::Trade::Route&)>& visit) const {
    if (game) game->IterateOutgoingRoutes(GetCity(), visit);
}

} // namespace GameCore::City

namespace GameCore::Trade {

// Linux XP2 RVA 0x2427e40
Simulation::Trade::Int Manager::CountTempRoutes() const { return static_cast<Simulation::Trade::Int>(temporary.size()); }

// Linux XP2 RVA 0x2c0c890
void Manager::IterateTempRoutes(const std::function<void(const Route&)>& visit) const {
    for (const auto& route : temporary) visit(route);
}

// Linux XP2 RVA 0x2bfabd0
Simulation::Trade::Int Graph::CountOutgoingRoutes(Simulation::Trade::CityID city) const {
    return CountOutgoingRoutes(Vertex(city));
}

// Linux XP2 RVA 0x2bfac10
Simulation::Trade::Int Graph::CountOutgoingRoutes(Vertex v) const {
    const auto row = outgoing.find(v);
    if (row == outgoing.end()) return 0;
    Simulation::Trade::Int n = 0;
    for (const auto& entry : row->second) if (edges.at(entry.second).active) ++n;
    return n;
}

// Linux XP2 RVA 0x2bfad00
Simulation::Trade::Int Graph::CountIncomingRoutes(Simulation::Trade::CityID city) const {
    return CountIncomingRoutes(Vertex(city));
}

// Linux XP2 RVA 0x2bfad40
Simulation::Trade::Int Graph::CountIncomingRoutes(Vertex v) const {
    const auto row = incoming.find(v);
    if (row == incoming.end()) return 0;
    Simulation::Trade::Int n = 0;
    for (const auto& entry : row->second) if (edges.at(entry.second).active) ++n;
    return n;
}

// Linux XP2 RVA 0x2bfae30
Simulation::Trade::Int Graph::CountOutgoingRoutesYield(Manager& game, Simulation::Trade::CityID city, Simulation::Trade::Int yield) const {
    return CountOutgoingRoutesYield(game, Vertex(city), yield);
}

// Linux XP2 RVA 0x2bfae90
Simulation::Trade::Int Graph::CountOutgoingRoutesYield(Manager& game, Vertex v, Simulation::Trade::Int yield) const {
    Simulation::Trade::Int total = 0;
    Simulation::Trade::visit_routes(*this, outgoing, v, [&](const Route& route) {
        total = Simulation::Trade::add(total, route.GetOriginYieldAmount(game, yield));
    });
    return total;
}

// Linux XP2 RVA 0x2bfafb0
Simulation::Trade::Int Graph::CountIncomingRoutesYield(Manager& game, Simulation::Trade::CityID city, Simulation::Trade::Int yield) const {
    return CountIncomingRoutesYield(game, Vertex(city), yield);
}

// Linux XP2 RVA 0x2bfb010
Simulation::Trade::Int Graph::CountIncomingRoutesYield(Manager& game, Vertex v, Simulation::Trade::Int yield) const {
    Simulation::Trade::Int total = 0;
    Simulation::Trade::visit_routes(*this, incoming, v, [&](const Route& route) {
        total = Simulation::Trade::add(total, route.GetDestinationYieldAmount(game, yield));
    });
    return total;
}

// Linux XP2 RVA 0x2bfb130
void Graph::UpdatePathsFromCity(Manager& game, Simulation::Trade::CityID from) {
    UpdatePaths(game, from, from.owner);
}

} // namespace GameCore::Trade

namespace GameCore::City {

// Linux XP2 RVA 0x28c85d0
bool Trade::HasActiveTradingPost(Simulation::Trade::Int owner, const GameCore::Trade::Manager& game) const {
    return static_cast<unsigned>(owner) < posts.size() && game.players.contains(key.owner) &&
        !game.players.at(key.owner).war.contains(owner) && posts[owner];
}

// Linux XP2 RVA 0x28c8680
bool Trade::HasInactiveTradingPost(Simulation::Trade::Int owner, const GameCore::Trade::Manager& game) const {
    return static_cast<unsigned>(owner) < posts.size() && !HasActiveTradingPost(owner, game) && posts[owner];
}

// Linux XP2 RVA 0x28c86d0
void Trade::SetHasConstructedTradingPost(Simulation::Trade::Int owner, bool value, GameCore::Trade::Manager* game) {
    if (static_cast<unsigned>(owner) >= posts.size() || posts[owner] == value) return;
    posts[owner] = value;
    // A found-city record and the manager can expose two views of one native city.
    if (game) {
        if (auto* view = Simulation::Trade::city(*game, GetCity()); view && view != this)
            view->SetHasConstructedTradingPost(owner, value, nullptr);
    }
    if (game && game->game_signals) game->game_signals->trading_post_changed.Emit(GetCity(), owner, value);
    if (game && game->effects.post_changed) game->effects.post_changed(GetCity(), owner, value);
}

// Linux XP2 RVA 0x28c8830
void Trade::ChangeNumForeignRoutesPassingThrough(Simulation::Trade::Int delta) {
    foreign_routes = std::max(0, Simulation::Trade::add(foreign_routes, delta));
}

} // namespace GameCore::City

namespace GameCore::Trade {

// Linux XP2 RVA 0x2c05300
Manager::Manager(const GameCore::Map::IInstance& world) : map(world) {}

// Linux XP2 RVA 0x2c054f0
Manager::~Manager() {
    for (auto it = subscriptions.rbegin(); it != subscriptions.rend(); ++it)
        if (*it) (*it)();
}

// Linux XP2 RVA 0x2c05590
void Manager::Initialize(Simulation::Trade::Signals* game) {
    if (signals) UnsubscribeFromSignals();
    signals = game;
    next_id = 0;
    graph.Initialize();
    SubscribeToSignals();
}

// Linux XP2 RVA 0x2c05670
void Manager::SubscribeToSignals() {
    if (!signals || subscriptions.front()) return;
    subscriptions[0] = signals->unit_destroyed.Subscribe([this](const GameCore::Unit::Trade* u) { OnUnitDestroyed(u); });
    subscriptions[1] = signals->city_destroyed.Subscribe([this](const GameCore::City::Trade* c) { OnCityDestroyed(c); });
    subscriptions[2] = signals->player_destroyed.Subscribe([this](const GameCore::Player::Trade* p) { OnPlayerDestroyed(p); });
    subscriptions[3] = signals->war_declared.Subscribe(
        [this](const GameCore::Player::Trade* a, const GameCore::Player::Trade* b, Simulation::Trade::Int type, bool flag) { OnWarDeclared(a, b, type, flag); });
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
void Manager::OnUnitDestroyed(const GameCore::Unit::Trade* unit) {
    if (!unit || !signals || signals->uninitializing) return;
    const auto& player = players.at(unit->key.owner);
    if (player.scratch || player.observer || !unit->definition || !unit->trader) return;
    CityRouteInfo removed;
    graph.RemoveRouteByUnit(unit->key, removed);
    CleanupRemovedRoute(removed, false, 3);
}

// Linux XP2 RVA 0x2c0c2d0
void Manager::OnCityDestroyed(const GameCore::City::Trade* destroyed) {
    if (!destroyed || !signals || signals->uninitializing) return;
    std::vector<CityRouteInfo> removed;
    graph.RemoveRoutesByCity(destroyed->key, removed);
    CleanupRemovedRoutes(removed, true, 4);

    Simulation::Trade::Int best = std::numeric_limits<Simulation::Trade::Int>::max(), target = -1;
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
    players.at(destroyed->key.owner).ForEachUnit([&](GameCore::Unit::Trade& unit) {
        if (unit.plot != destroyed->plot || !unit.definition || !unit.trader || unit.IsOnActiveRoute(this))
            return;
        Simulation::Trade::place(*this, unit, target, 0);
        if (effects.reset_operations) effects.reset_operations(unit.key);
        unit.can_move = false;
    });
}

// Linux XP2 RVA 0x2c0c600
void Manager::OnPlayerDestroyed(const GameCore::Player::Trade* player) {
    if (!player || !signals || signals->uninitializing) return;
    std::vector<CityRouteInfo> removed;
    graph.RemoveRoutesByPlayer(player->GetPlayer(), removed);
    CleanupRemovedRoutes(removed, true, 5);
}

// Linux XP2 RVA 0x2c0c690
void Manager::OnWarDeclared(const GameCore::Player::Trade* first, const GameCore::Player::Trade* second, Simulation::Trade::Int, bool) {
    if (!first || !second) return;
    std::vector<CityRouteInfo> removed;
    graph.RemoveRoutesByPlayerPair(first->GetPlayer(), second->GetPlayer(), removed);
    graph.RemoveRoutesByPlayerPair(second->GetPlayer(), first->GetPlayer(), removed);
    CleanupRemovedRoutes(removed, true, 6);
}

// Linux XP2 RVA 0x2b95c50
void Manager::DoTurnActivate(Simulation::Trade::Int owner) {
    players.at(owner).ForEachUnit([&](const GameCore::Unit::Trade& unit) {
        if (!unit.delayed_death && unit.definition && unit.trader && !unit.IsOnActiveRoute(this))
            UpdatePathsForIdleTrader(unit);
    });
}

// Linux XP2 RVA 0x2c07d30
void Manager::UpdatePathsForIdleTrader(const GameCore::Unit::Trade& unit) {
    if (unit.delayed_death || !unit.definition || !unit.trader || unit.IsOnActiveRoute(this)) return;
    const auto* here = Simulation::Trade::at_plot(*this, unit.plot);
    if (here && here->key.owner == unit.key.owner) graph.UpdatePathsFromCity(*this, here->key);
}

// Linux XP2 RVA 0x2b95d30
void Manager::CheckCapacityNotification(Simulation::Trade::Int owner) {
    auto& player = players.at(owner);
    const Simulation::Trade::Int capacity = player.capacity;
    if (capacity == player.last_capacity) return;
    if (capacity > 0 && capacity > player.last_capacity) {
        const auto used = player.GetPlayer() == owner ? player.CountOutgoingRoutes(this)
                                                     : CountOutgoingRoutes(owner);
        if (capacity > used && effects.available_capacity) effects.available_capacity(owner);
    }
    player.last_capacity = player.capacity;
}

// Linux XP2 RVA 0x2c08190
Simulation::Trade::Int Manager::CountOutgoingRoutes(Simulation::Trade::Int owner) const {
    Simulation::Trade::Int n = 0;
    for (const auto& c : cities) if (c.key.owner == owner) n = Simulation::Trade::add(n, graph.CountOutgoingRoutes(c.key));
    return n;
}

// Linux XP2 RVA 0x2c0b9a0
Simulation::Trade::Int Manager::CountOutgoingRoutesTo(Simulation::Trade::CityID from, Simulation::Trade::Int other) const {
    Simulation::Trade::Int n = 0;
    for (const auto& c : cities) if (c.key.owner == other && HasOutgoingRoute(from, c.key)) ++n;
    return n;
}

// Linux XP2 RVA 0x2c0bac0
Simulation::Trade::Int Manager::CountOutgoingMajorTradingPartners(Simulation::Trade::CityID key) const {
    if (!Simulation::Trade::valid(key)) return 0;
    Simulation::Trade::Int n = 0;
    for (const auto& [owner, player] : players) {
        if (owner != key.owner && player.alive && player.major && CountOutgoingRoutesTo(key, owner) > 0)
            ++n;
    }
    return n;
}

// Linux XP2 RVA 0x2c0bb80
Simulation::Trade::Int Manager::CountOutgoingMajorTradingPartners(Simulation::Trade::Int owner) const {
    if (owner == -1) return 0;
    Simulation::Trade::Int n = 0;
    for (const auto& [other, player] : players) {
        if (other != owner && player.alive && player.major &&
            Simulation::Diplomacy::CountOutgoingRoutesTo(*this, owner, other) > 0) ++n;
    }
    return n;
}

// Linux XP2 RVA 0x2c06c10
bool Manager::HasOutgoingRoute(Simulation::Trade::CityID from, Simulation::Trade::CityID to) const {
    return graph.HasRouteToCity(from, to);
}

// Linux XP2 RVA 0x2c0b900
bool Manager::HasOutgoingRoute(Simulation::Trade::CityID from, Simulation::Trade::CityID to, Simulation::Trade::UnitID unit) const {
    return graph.HasRouteToCity(from, to, unit);
}

// Linux XP2 RVA 0x2c07e90
bool Manager::IsRouteAllowed(Simulation::Trade::CityID from, Simulation::Trade::CityID to, bool ignore_capacity) const {
    if (from == to) return false;
    const auto* a = Simulation::Trade::city(*this, from);
    const auto* b = Simulation::Trade::city(*this, to);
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
bool Manager::HasAnyPath(Simulation::Trade::CityID from, Simulation::Trade::CityID to) const {
    return HasExistingPath(from, to) || HasNewPath(from, to);
}

// Linux XP2 RVA 0x2c07e00
bool Manager::CanStartRoute(Simulation::Trade::CityID from, Simulation::Trade::CityID to, bool ignore_capacity) const {
    return IsRouteAllowed(from, to, ignore_capacity) && HasAnyPath(from, to);
}

// Linux XP2 RVA 0x2c08270
bool Manager::FindPotentialRouteDestinations(const GameCore::Unit::Trade& unit, std::vector<std::uint32_t>* out) const {
    if (out) out->clear();
    if (!unit.definition || !unit.trader) return false;
    const auto* origin = Simulation::Trade::at_plot(*this, unit.plot);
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
bool Manager::CanStartRouteWithResource(Simulation::Trade::CityID from, Simulation::Trade::CityID to, Simulation::Trade::Int resource) const {
    return CanStartRoute(from, to, false) && Simulation::Trade::city(*this, from) && resource == -1;
}

// Linux XP2 RVA 0x2430020
Route* Manager::EditRoute(Simulation::Trade::CityID from, Simulation::Trade::CityID to) {
    return graph.EditRoute(from, to);
}

// Linux XP2 RVA 0x2430070
const Route* Manager::GetRoute(Simulation::Trade::CityID from, Simulation::Trade::CityID to) const {
    return graph.GetRoute(from, to);
}

// Linux XP2 RVA 0x2c0c8d0
const Route* Manager::GetTempRoute(Simulation::Trade::CityID from, Simulation::Trade::CityID to) const {
    for (const auto& route : temporary)
        if (route.GetOriginCity() == from && route.GetDestinationCity() == to) return &route;
    return nullptr;
}

// Linux XP2 RVA 0x2c064a0
Route* Manager::EditTempRoute(Simulation::Trade::CityID from, Simulation::Trade::CityID to) {
    for (auto& r : temporary) if (r.origin == from && r.destination == to) return &r;
    return nullptr;
}

// Linux XP2 RVA 0x2c0ab70
Route& Manager::CreateTempRoute(Simulation::Trade::CityID from, Simulation::Trade::CityID to, Simulation::Trade::Int) {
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
bool Manager::StartRoute(GameCore::Unit::Trade& unit, Simulation::Trade::CityID from, Simulation::Trade::CityID to, Simulation::Trade::Int resource) {
    auto* destination = Simulation::Trade::city(*this, to);
    if (!Simulation::Trade::city(*this, from) || !destination || !CanStartRouteWithResource(from, to, resource)) return false;
    if (!HasExistingPath(from, to)) {
        Simulation::Trade::Path path;
        FindNewPath(from, to, path);
        graph.AddPathToCity(from, to, path);
    }
    Route route(yield_count);
    const Simulation::Trade::Int id = next_id;
    next_id = Simulation::Trade::add(next_id, 1);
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
    if (players.at(from.owner).IsImmediateTradingPost()) Simulation::Trade::offer_post(*this, *destination, from.owner);
    if (game_signals) game_signals->route_started.Emit(from, to);
    if (effects.started) effects.started(route);
    return true;
}

// Linux XP2 RVA 0x2c065d0
void Manager::UpdateCitiesAlongPath(const Simulation::Trade::Path& path, Simulation::Trade::Int owner, Simulation::Trade::Int delta) {
    delta = std::clamp(delta, -1, 1);
    for (const auto plot : path) {
        auto* target = Simulation::Trade::at_plot(*this, plot);
        if (target && target->key.owner != owner) target->ChangeNumForeignRoutesPassingThrough(delta);
    }
}

// Linux XP2 RVA 0x2c06870
void Manager::ExpireRoute(Simulation::Trade::CityID from, Simulation::Trade::CityID to) {
    if (!HasOutgoingRoute(from, to)) return;
    CityRouteInfo removed;
    graph.RemoveRouteByCityPair(from, to, removed);
    auto* a = Simulation::Trade::city(*this, from);
    auto* b = Simulation::Trade::city(*this, to);
    if (!a || !b) return;
    Simulation::Trade::offer_post(*this, *a, from.owner);
    Simulation::Trade::offer_post(*this, *b, from.owner);
    CleanupRemovedRoute(removed, true, 0);
}

// Linux XP2 RVA 0x2c070d0
void Manager::CancelRoute(Simulation::Trade::CityID from, Simulation::Trade::CityID to) {
    if (!HasOutgoingRoute(from, to)) return;
    CityRouteInfo removed;
    graph.RemoveRouteByCityPair(from, to, removed);
    CleanupRemovedRoute(removed, true, 1);
}

// Linux XP2 RVA 0x2c071a0
void Manager::PlunderTrader(Simulation::Trade::UnitID actor, GameCore::Unit::Trade& trader, Simulation::Trade::Int recipient) {
    Simulation::Trade::Int amount = 0;
    if (trader.IsOnActiveRoute(this)) {
        const Simulation::Trade::Int plot = trader.plot;
        const auto from = trader.GetLastOriginTradeCity(), to = trader.GetLastDestinationTradeCity();
        if (!HasOutgoingRoute(from, to)) return;
        CityRouteInfo removed;
        graph.RemoveRouteByCityPair(from, to, removed);
        for (Simulation::Trade::Int i = 0; i < yield_count; ++i) {
            const Simulation::Trade::Int origin = removed.route.GetOriginYieldAmount(*this, i);
            const Simulation::Trade::Int destination = removed.route.GetDestinationYieldAmount(*this, i);
            Simulation::Trade::accumulate(amount, Simulation::Trade::add(origin, destination), i == gold ? 1 : gold_equivalent_other_yields);
        }
        amount = Simulation::Trade::multiply(amount, Simulation::Trade::whole(Simulation::AdjustWholeForGameSpeed(economic, base_duration) / 2));
        CleanupRemovedRoute(removed, false, 2);
        if (effects.notify_plunder) effects.notify_plunder(trader.key, plot, removed.route);
        if (effects.plundered) effects.plundered(actor, trader.key, plot);
    }
    amount = Simulation::Trade::whole(std::max(50, amount >> 8));
    const Simulation::Trade::Int modifier = Simulation::Trade::whole(effects.plunder_modifier ? effects.plunder_modifier(actor) : 0);
    if (modifier > 0) amount = Simulation::Trade::add(amount, Simulation::Trade::multiply(amount, modifier) / 100);
    effects.grant_yield(recipient, gold, Simulation::Trade::whole(amount >> 8));
}

} // namespace GameCore::Trade

namespace Simulation::Trade {

namespace {
void remove_international(GameCore::Trade::Manager& game, Int owner, bool majors) {
    if (static_cast<unsigned>(owner) >= 65 || !game.players.contains(owner)) return;
    std::vector<GameCore::Trade::CityRouteInfo> removed;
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

}

namespace GameCore::Trade {

// Linux XP2 RVA 0x2c079e0
void Manager::DisableInternationalMajorsRoutesForPlayer(Simulation::Trade::Int owner) {
    Simulation::Trade::remove_international(*this, owner, true);
}

// Linux XP2 RVA 0x2c07b80
void Manager::DisableInternationalMinorsRoutesForPlayer(Simulation::Trade::Int owner) {
    Simulation::Trade::remove_international(*this, owner, false);
}

// Linux XP2 RVA 0x2c07cb0
void Manager::DisableDomesticRoutesForPlayer(Simulation::Trade::Int owner) {
    if (static_cast<unsigned>(owner) >= 65 || !players.contains(owner)) return;
    std::vector<CityRouteInfo> removed;
    graph.RemoveRoutesByPlayerPair(owner, owner, removed);
    CleanupRemovedRoutes(removed, true, 7);
}

// Linux XP2 RVA 0x2c07b10
void Manager::CleanupRemovedRoutes(const std::vector<CityRouteInfo>& routes, bool relocate, Simulation::Trade::Int reason) {
    for (const auto& route : routes) CleanupRemovedRoute(route, relocate, reason);
}

// Linux XP2 RVA 0x2c06c60
void Manager::CleanupRemovedRoute(const CityRouteInfo& info, bool relocate, Simulation::Trade::Int reason) {
    const auto& route = info.route;
    const auto from = info.origin, to = info.destination;
    if (!Simulation::Trade::valid(from) || !Simulation::Trade::valid(to)) return;
    auto& player = players.at(from.owner);
    const auto* path = graph.GetPathToCity(from, to);
    if (path) UpdateCitiesAlongPath(*path, from.owner, -1);
    if (game_signals) game_signals->resource_traded.Emit(route.GetResourceTypeAttached(), to, from);
    if (effects.resource) effects.resource(route.GetResourceTypeAttached(), to, from);
    auto* trader = player.FindUnit({from.owner, route.GetTraderUnit().id});
    if (trader && relocate && map.IsPlot(trader->plot) && !trader->dead && !trader->delayed_death) {
        const auto* origin = Simulation::Trade::city(*this, from);
        RelocateTrader(trader, origin && !origin->delayed_death ? origin->plot : -1);
    }
    if (game_signals) game_signals->route_ended.Emit(from.owner, to.owner);
    if (effects.ended) effects.ended(route, reason == 0);
    if (path && effects.connectivity) {
        for (auto index : *path) {
            if (map.IsPlot(index) && Simulation::Trade::lookup(plots, index).road != -1) effects.connectivity(index);
        }
    }
}

// Linux XP2 RVA 0x2c07800
void Manager::RelocateTrader(GameCore::Unit::Trade* unit, Simulation::Trade::Int preferred) {
    if (!unit || unit->IsOnActiveRoute(this)) return;
    Simulation::Trade::Int best = std::numeric_limits<Simulation::Trade::Int>::max(), target = -1;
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
    Simulation::Trade::place(*this, *unit, target, 0);
    if (effects.reset_operations) effects.reset_operations(unit->key);
    unit->can_move = false;
}

// Linux XP2 RVA 0x2c066b0
bool Manager::IsInstantRoadPlacement(Simulation::Trade::Int) const { return false; }

// Linux XP2 RVA 0x2c0bd40
Simulation::Trade::Int Manager::CheckRoadAlongPath(const Simulation::Trade::Path& path) const {
    std::optional<Simulation::Trade::Int> minimum;
    for (const auto index : path) {
        if (!map.IsPlot(index)) return 0;
        const auto road = Simulation::Trade::lookup(plots, index).road;
        if (road == -1) return 0;
        const auto found = road_placement.find(road);
        if (found != road_placement.end() && (!minimum || found->second < *minimum))
            minimum = found->second;
    }
    return minimum.value_or(0);
}

// Linux XP2 RVA 0x2c0bc90
Simulation::Trade::Int Manager::BestPathConnectingValue(Simulation::Trade::CityID from, Simulation::Trade::CityID to) const {
    if (!HasExistingPath(from, to)) return 0;
    const auto* path = graph.GetPathToCity(from, to);
    return path ? CheckRoadAlongPath(*path) : 0;
}

// Linux XP2 RVA 0x2c0be40
Simulation::Trade::Int Manager::GetEarliestEndTurnForRoute(Simulation::Trade::Int start) const {
    const auto scale = [&](Simulation::Trade::Int n) { return economic.AdjustForGameSpeed(Simulation::Trade::whole(n)) >> 8; };
    Simulation::Trade::Int end = Simulation::Trade::add(start, scale(base_duration));
    if (era_change) end = Simulation::Trade::add(end, scale(*era_change));
    return end > start ? end : Simulation::Trade::add(start, 1);
}

// Linux XP2 RVA 0x2c10500
GameCore::City::Trade* Manager::GetNearestPlayerCity(Simulation::Trade::Int owner, Simulation::Trade::Int plot, Simulation::Trade::Int radius) {
    if (!players.contains(owner)) return nullptr;
    GameCore::City::Trade* target = nullptr;
    Simulation::Trade::Int best = Simulation::Trade::add(radius, 1);
    for (auto& c : cities) {
        if (c.key.owner != owner) continue;
        const Simulation::Trade::Int distance = map.GetPlotDistance(c.plot, plot);
        if (distance < best) {
            best = distance;
            target = &c;
        }
    }
    return target;
}

// Linux XP2 RVA 0x2c10290
void Manager::MoveTo(GameCore::Unit::Trade& unit, Simulation::Trade::Int destination, const std::function<void()>& finish_formation) {
    if (!map.IsPlot(destination) || !unit.can_move) return;
    Simulation::Trade::place(*this, unit, destination, 2);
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

} // namespace GameCore::Trade

namespace Simulation::Trade {

// Linux XP2 RVA 0x2da0ae0
Int MakeTradeRoute::Update(GameCore::Trade::Manager& game, GameCore::Unit::Trade& unit, const std::function<void()>& finish_formation) const {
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
Int MakeTradeRoute::CheckComplete(GameCore::Trade::Manager& game, const GameCore::Unit::Trade& unit, bool& complete) const {
    auto* a = at_plot(game, origin_plot);
    auto* b = at_plot(game, destination_plot);
    if (a && b && game.HasOutgoingRoute(a->key, b->key, unit.key)) {
        if (unit.plot != origin_plot || game.turn < game.GetEarliestEndTurnForRoute(start_turn)) return 0;
        game.ExpireRoute(a->key, b->key);
    }
    complete = true;
    return 0;
}

}

namespace GameCore::Trade {

// Linux XP2 RVA 0x2c05140
Simulation::Trade::Int PathTransportationFeatures::CalculateTransportationEfficiencyScore(const Simulation::Trade::Efficiency* parameters) const {
    if (!parameters) return 0;
    std::uint32_t score = static_cast<std::uint32_t>(domains) * parameters->domains;
    score += static_cast<std::uint32_t>(portals) * parameters->portals;
    score += static_cast<std::uint32_t>(best_route) * parameters->best_route;
    score += static_cast<std::uint32_t>(water) * parameters->water;
    return static_cast<Simulation::Trade::Int>(score);
}

// Linux XP2 RVA 0x2c08f00
void Manager::CountTransportationFeaturesAlongPath(const Simulation::Trade::Path& path, Simulation::Trade::Int owner,
                                                    PathTransportationFeatures& counts, bool include_start) const {
    for (std::size_t i = include_start ? 0 : 1; i < path.size(); ++i) {
        const Simulation::Trade::Int index = path[i];
        if (!map.IsPlot(index)) continue;
        const auto& tile = Simulation::Trade::lookup(plots, index);
        if (const auto* c = Simulation::Trade::at_plot(*this, index)) {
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

} // namespace GameCore::Trade

namespace Simulation::Trade {

namespace {
Int path_yield(const GameCore::Trade::Manager& game, CityID from, CityID to, const GameCore::Trade::PathTransportationFeatures& f, Int length, Int yield) {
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

}

namespace GameCore::Trade {

// Linux XP2 RVA 0x2c08a80
Simulation::Trade::Int Manager::CalculateOriginYieldFromPath(Simulation::Trade::CityID from, Simulation::Trade::CityID to, Simulation::Trade::Int yield) const {
    if (from.owner == -1 || to.owner == -1) return 0;
    Simulation::Trade::Path found;
    auto* path = GetExistingPath(from, to);
    if (!path && FindNewPath(from, to, found)) path = &found;
    PathTransportationFeatures f;
    if (path) CountTransportationFeaturesAlongPath(*path, from.owner, f, false);
    return Simulation::Trade::path_yield(*this, from, to, f, path ? static_cast<Simulation::Trade::Int>(path->size()) : 0, yield);
}

// Linux XP2 RVA 0x2c09140
Simulation::Trade::Amounts Manager::CalculateOriginYieldsFromPath(Simulation::Trade::CityID from, Simulation::Trade::CityID to) const {
    Simulation::Trade::Amounts result(yield_count);
    if (from.owner == -1 || to.owner == -1) return result;
    Simulation::Trade::Path found;
    auto* path = GetExistingPath(from, to);
    if (!path && FindNewPath(from, to, found)) path = &found;
    PathTransportationFeatures features;
    if (path) CountTransportationFeaturesAlongPath(*path, from.owner, features, false);
    const auto length = path ? static_cast<Simulation::Trade::Int>(path->size()) : 0;
    for (Simulation::Trade::Int i = 0; i < yield_count; ++i)
        result[i] = Simulation::Trade::path_yield(*this, from, to, features, length, i);
    return result;
}

// Linux XP2 RVA 0x2c095c0
Simulation::Trade::Amounts Manager::CalculateDestinationYieldsFromPath(Simulation::Trade::CityID, Simulation::Trade::CityID) const {
    return Simulation::Trade::Amounts(yield_count);
}

// Linux XP2 RVA 0x2c095b0
Simulation::Trade::Int Manager::CalculateDestinationYieldFromPath(Simulation::Trade::CityID, Simulation::Trade::CityID, Simulation::Trade::Int) const {
    return 0;
}

// Linux XP2 RVA 0x2c085c0
Simulation::Trade::Int Manager::CalculateOriginYieldFromPotentialRoute(Simulation::Trade::CityID from, Simulation::Trade::CityID to, Simulation::Trade::Int yield) const {
    const auto* a = Simulation::Trade::city(*this, from);
    const auto* b = Simulation::Trade::city(*this, to);
    if (!a || !b) return 0;
    Simulation::Trade::Int total = 0;
    for (const auto& row : district_rows) {
        if (row.yield != yield) continue;
        const auto change = from.owner == to.owner ? row.domestic_destination : row.international_destination;
        total = Simulation::Trade::add(total, Simulation::Trade::fixed(row.origin * Simulation::Trade::lookup(a->districts, row.district)));
        total = Simulation::Trade::add(total, Simulation::Trade::fixed(change * Simulation::Trade::lookup(b->districts, row.district)));
    }
    return total;
}

// Linux XP2 RVA 0x2c08780
Simulation::Trade::Amounts Manager::CalculateOriginYieldsFromPotentialRoute(Simulation::Trade::CityID from, Simulation::Trade::CityID to) const {
    Simulation::Trade::Amounts values(yield_count);
    const auto* a = Simulation::Trade::city(*this, from);
    const auto* b = Simulation::Trade::city(*this, to);
    if (!a || !b) return values;
    for (const auto& row : district_rows) {
        if (!Simulation::Trade::within(row.yield, yield_count)) continue;
        auto& value = values[row.yield];
        value = Simulation::Trade::add(value, Simulation::Trade::fixed(row.origin * Simulation::Trade::lookup(a->districts, row.district)));
        const auto change = from.owner == to.owner ? row.domestic_destination : row.international_destination;
        value = Simulation::Trade::add(value, Simulation::Trade::fixed(change * Simulation::Trade::lookup(b->districts, row.district)));
    }
    return values;
}

// Linux XP2 RVA 0x2c089a0
Simulation::Trade::Amounts Manager::CalculateDestinationYieldsFromPotentialRoute(Simulation::Trade::CityID, Simulation::Trade::CityID) const {
    return Simulation::Trade::Amounts(yield_count);
}

// Linux XP2 RVA 0x2c089f0
Simulation::Trade::Amounts Manager::CalculateOriginYieldsFromAttachingResource(Simulation::Trade::CityID, Simulation::Trade::CityID, Simulation::Trade::Int) const {
    return Simulation::Trade::Amounts(yield_count);
}

// Linux XP2 RVA 0x2c08a40
Simulation::Trade::Amounts Manager::CalculateDestinationYieldsFromAttachingResource(Simulation::Trade::CityID, Simulation::Trade::CityID, Simulation::Trade::Int) const {
    return Simulation::Trade::Amounts(yield_count);
}

// Linux XP2 RVA 0x2c08990
Simulation::Trade::Int Manager::CalculateDestinationYieldFromPotentialRoute(Simulation::Trade::CityID, Simulation::Trade::CityID, Simulation::Trade::Int) const {
    return 0;
}

// Linux XP2 RVA 0x2c089e0
Simulation::Trade::Int Manager::CalculateOriginYieldFromAttachingResource(Simulation::Trade::CityID, Simulation::Trade::CityID, Simulation::Trade::Int, Simulation::Trade::Int) const {
    return 0;
}

// Linux XP2 RVA 0x2c08a30
Simulation::Trade::Int Manager::CalculateDestinationYieldFromAttachingResource(Simulation::Trade::CityID, Simulation::Trade::CityID, Simulation::Trade::Int, Simulation::Trade::Int) const {
    return 0;
}

} // namespace GameCore::Trade

namespace Simulation::Trade {

namespace {
const GameCore::Trade::Route* resolve_route(GameCore::Trade::Manager& game, CityID from, CityID to, Int resource) {
    if (auto* route = game.EditRoute(from, to)) return route;
    if (auto* route = game.EditTempRoute(from, to)) return route;
    auto& route = game.CreateTempRoute(from, to, resource);
    if (game.effects.preview) game.effects.preview(route);
    return &route;
}

using PlotRate = Int (GameCore::Player::Trade::*)(Int, Int) const;

void add_local(Int& total, const GameCore::City::Trade& a, const GameCore::City::Trade& b, const GameCore::Player::Trade& player, Int yield,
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

}

namespace GameCore::Trade {

// Linux XP2 RVA 0x2b96bb0
Simulation::Trade::Int Manager::GetYieldBonusForProgressDifference(Simulation::Trade::Int owner, Simulation::Trade::Int yield, Simulation::Trade::Int other) const {
    const auto& target = players.at(other);
    if (!target.major) return 0;
    const auto& source = players.at(owner);
    Simulation::Trade::Int gap = 0;
    if (culture != -1 && yield == culture) gap = target.civics - source.civics;
    else if (science != -1 && yield == science) gap = target.technologies - source.technologies;
    const auto divisor = source.progress_divisor;
    if (gap <= 0 || divisor == 0) return 0;
    return Simulation::Trade::whole(Simulation::Trade::add(Simulation::Trade::add(gap, divisor), -1) / divisor);
}

} // namespace GameCore::Trade

namespace Simulation::Trade {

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

}

namespace GameCore::Trade {

// Linux XP2 RVA 0x2c096f0
Simulation::Trade::Amounts Manager::CalculateOriginYieldsFromModifiers(Simulation::Trade::CityID from, Simulation::Trade::CityID to, Simulation::Trade::Int resource,
                                                     bool use_route, Simulation::Trade::Int filter) {
    Simulation::Trade::Amounts values(yield_count);
    const auto* a = Simulation::Trade::city(*this, from);
    const auto* b = Simulation::Trade::city(*this, to);
    if (!a || !b || !map.IsPlot(a->plot) || !map.IsPlot(b->plot)) {
        if (players.contains(from.owner)) {
            for (Simulation::Trade::Int i = 0; i < yield_count; ++i)
                if (filter == -1 || filter == i) values[i] = players.at(from.owner).GetFlatYieldBonus(i);
        }
        return values;
    }
    const auto& source = players.at(from.owner);
    const auto& target = players.at(to.owner);
    const bool allied = target.allied.contains(from.owner);
    const bool suzerain = target.suzerain == from.owner || source.suzerain == to.owner;
    const Simulation::Trade::ModifierCounts counts{*a, *b};
    auto destination_specialties = Simulation::Trade::on_demand(counts, &Simulation::Trade::ModifierCounts::DestinationSpecialties);
    auto destination_strategic = Simulation::Trade::on_demand(counts, &Simulation::Trade::ModifierCounts::DestinationStrategic);
    auto destination_luxury = Simulation::Trade::on_demand(counts, &Simulation::Trade::ModifierCounts::DestinationLuxury);
    auto origin_specialties = Simulation::Trade::on_demand(counts, &Simulation::Trade::ModifierCounts::OriginSpecialties);
    auto origin_bonus = Simulation::Trade::on_demand(counts, &Simulation::Trade::ModifierCounts::OriginBonus);
    auto origin_luxury = Simulation::Trade::on_demand(counts, &Simulation::Trade::ModifierCounts::OriginLuxury);
    auto origin_strategic = Simulation::Trade::on_demand(counts, &Simulation::Trade::ModifierCounts::OriginStrategic);
    const bool overseas = a->continent != b->continent;
    const auto* route = use_route ? Simulation::Trade::resolve_route(*this, from, to, resource) : nullptr;
    for (Simulation::Trade::Int i = 0; i < yield_count; ++i) {
        if (filter != -1 && filter != i) continue;
        Simulation::Trade::Int total = source.GetFlatYieldBonus(i);
        if (from.owner == to.owner) {
            Simulation::Trade::accumulate(total, source.GetFlatYieldBonusForDomestic(i, false));
            Simulation::Trade::accumulate(total, source.GetPerSpecialtyDistrictYieldBonusForDomestic(i), destination_specialties());
            if (overseas) Simulation::Trade::accumulate(total, source.GetFlatYieldBonusForDomestic(i, true));
            Simulation::Trade::accumulate(total, a->GetFlatYieldBonusForDomestic(i));
            Simulation::Trade::accumulate(total, b->GetFlatYieldBonusToOthersForDomestic(i));
            Simulation::Trade::add_resource(total, a->GetYieldPerLocalBonusResourceForDomestic(i), origin_bonus);
            Simulation::Trade::add_resource(total, a->GetYieldPerDestinationStrategicResourceForDomestic(i), destination_strategic);
        } else {
            Simulation::Trade::accumulate(total, source.GetFlatYieldBonusForInternational(i, false));
            Simulation::Trade::accumulate(total, source.GetPerSpecialtyDistrictYieldBonusForInternational(i), destination_specialties());
            Simulation::Trade::accumulate(total, GetYieldBonusForProgressDifference(from.owner, i, to.owner));
            Simulation::Trade::accumulate(total, target.GetFlatYieldBonusToOthers(i));
            const Simulation::Trade::Int city_bonus = b->GetFlatYieldBonusToOthers(i);
            if (target.city_state && target.minor_bonus) {
                const auto pct = Simulation::Trade::lookup(source.congress_percent, *target.minor_bonus);
                if (pct > 0 && city_bonus > 0)
                    Simulation::Trade::accumulate(total, Simulation::Trade::multiply(city_bonus, Simulation::Trade::whole(Simulation::Trade::add(100, pct))) / 100);
            } else {
                Simulation::Trade::accumulate(total, city_bonus);
            }
            if (overseas) Simulation::Trade::accumulate(total, source.GetFlatYieldBonusForInternational(i, true));
            if (source.dominant.contains(to.owner)) {
                if (i == gold) Simulation::Trade::accumulate(total, Simulation::Trade::whole(dominance_gold));
                Simulation::Trade::accumulate(total, source.GetFlatYieldBonusForCulturalDominance(i));
            }
            Simulation::Trade::accumulate(total, a->GetFlatYieldBonusForInternational(i));
            Simulation::Trade::add_resource(total, a->GetYieldPerLocalBonusResourceForInternational(i), origin_bonus);
            Simulation::Trade::add_resource(total, a->GetYieldPerDestinationLuxuryResourceForInternational(i), destination_luxury);
            Simulation::Trade::add_resource(total, a->GetYieldPerDestinationStrategicResourceForInternational(i), destination_strategic);
            Simulation::Trade::add_resource(total, a->GetYieldPerLocalLuxuryResourceForInternational(i), origin_luxury);
            Simulation::Trade::add_resource(total, a->GetYieldPerLocalStrategicResourceForInternational(i), origin_strategic);
            if (target.city_state) {
                Simulation::Trade::accumulate(total, source.GetCityStateDistrictTradeRouteBonus(i), origin_specialties());
                Simulation::Trade::accumulate(total, source.GetFlatYieldBonusForCityState(i));
            }
        }
        const Simulation::Trade::Int per_follower = source.GetYieldPerFollower(i);
        if (per_follower > 0) {
            const Simulation::Trade::Int religion = source.GetYieldPerFollowerReligion();
            if (religion != -1) Simulation::Trade::accumulate(total, per_follower, Simulation::Trade::lookup(a->followers, religion));
        }
        if (from.owner == to.owner) {
            Simulation::Trade::add_local(total, *a, *b, source, i, &GameCore::Player::Trade::GetOriginYieldPerImprovementAtDestination,
                      &GameCore::Player::Trade::GetOriginYieldPerTerrainForDomestic);
        } else {
            if (allied) Simulation::Trade::accumulate(total, source.GetOriginYieldForAllyRoute(i));
            if (suzerain) Simulation::Trade::accumulate(total, source.GetOriginYieldForSuzerainRoute(i));
            Simulation::Trade::add_local(total, *a, *b, source, i, &GameCore::Player::Trade::GetOriginYieldPerImprovementAtDestination,
                      &GameCore::Player::Trade::GetOriginYieldPerTerrainForInternational);
            for (const auto& p : a->hexspace) {
                if (p.improvement != -1)
                    Simulation::Trade::accumulate(total, source.GetInternationalYieldPerImprovementAtOrigin(i, p.improvement));
            }
        }
        if (route) Simulation::Trade::accumulate(total, route->GetOriginYieldBonus(i));
        values[i] = total;
    }
    return values;
}

// Linux XP2 RVA 0x2c0ad70
Simulation::Trade::Amounts Manager::CalculateDestinationYieldsFromModifiers(Simulation::Trade::CityID from, Simulation::Trade::CityID to, Simulation::Trade::Int resource,
                                                          bool use_route, Simulation::Trade::Int filter) {
    Simulation::Trade::Amounts values(yield_count);
    const auto* a = Simulation::Trade::city(*this, from);
    const auto* b = Simulation::Trade::city(*this, to);
    if (!a || !b) return values;
    const auto& source = players.at(from.owner);
    const auto& target = players.at(to.owner);
    const bool allied = target.allied.contains(from.owner);
    const bool suzerain = target.suzerain == from.owner || source.suzerain == to.owner;
    const auto* route = use_route ? Simulation::Trade::resolve_route(*this, from, to, resource) : nullptr;
    for (Simulation::Trade::Int i = 0; i < yield_count; ++i) {
        if (filter != -1 && filter != i) continue;
        Simulation::Trade::Int total = 0;
        if (from.owner == to.owner) {
            Simulation::Trade::add_local(total, *a, *b, target, i, &GameCore::Player::Trade::GetDestinationYieldPerImprovementAtDestination,
                      &GameCore::Player::Trade::GetDestinationYieldPerTerrainForDomestic);
        } else {
            Simulation::Trade::accumulate(total, b->GetFlatYieldBonusFromOthers(i));
            if (allied) Simulation::Trade::accumulate(total, source.GetDestinationYieldForAllyRoute(i));
            if (suzerain) Simulation::Trade::accumulate(total, source.GetDestinationYieldForSuzerainRoute(i));
            Simulation::Trade::add_local(total, *a, *b, target, i, &GameCore::Player::Trade::GetDestinationYieldPerImprovementAtDestination,
                      &GameCore::Player::Trade::GetDestinationYieldPerTerrainForInternational);
        }
        // The destination calculation also calls GetOriginYieldBonus at 0x2c0b40f.
        if (route) Simulation::Trade::accumulate(total, route->GetOriginYieldBonus(i));
        values[i] = total;
    }
    return values;
}

// Linux XP2 RVA 0x2c09600
Simulation::Trade::Int Manager::CalculateOriginYieldFromModifiers(Simulation::Trade::CityID from, Simulation::Trade::CityID to, Simulation::Trade::Int yield,
                                               Simulation::Trade::Int resource, bool use_route) {
    if (yield == -1) return 0;
    return CalculateOriginYieldsFromModifiers(from, to, resource, use_route, yield).at(yield);
}

// Linux XP2 RVA 0x2c0ac80
Simulation::Trade::Int Manager::CalculateDestinationYieldFromModifiers(Simulation::Trade::CityID from, Simulation::Trade::CityID to, Simulation::Trade::Int yield,
                                                    Simulation::Trade::Int resource, bool use_route) {
    if (yield == -1) return 0;
    return CalculateDestinationYieldsFromModifiers(from, to, resource, use_route, yield).at(yield);
}

// Linux XP2 RVA 0x2be3b70
Simulation::Trade::Int Manager::CalculateTradeRouteOriginYield(Simulation::Trade::CityID from, Simulation::Trade::CityID to, Simulation::Trade::Int yield, Simulation::Trade::Int resource, bool skip_path) {
    if (from.owner == -1 || to.owner == -1) return 0;
    Simulation::Trade::Int total = CalculateOriginYieldFromPotentialRoute(from, to, yield);
    total = Simulation::Trade::add(total, CalculateOriginYieldFromAttachingResource(from, to, yield, resource));
    if (!skip_path) total = Simulation::Trade::add(total, CalculateOriginYieldFromPath(from, to, yield));
    total = Simulation::Trade::add(total, CalculateOriginYieldFromModifiers(from, to, yield, resource, !skip_path));
    const auto& player = players.at(from.owner);
    total = Simulation::Trade::multiply(total, player.GetOriginYieldModifier(yield));
    if (from.owner != to.owner) total = Simulation::Trade::multiply(total, player.GetInternationalYieldModifier(yield));
    return total;
}

// Linux XP2 RVA 0x2be4120
Simulation::Trade::Int Manager::CalculateTradeRouteDestinationYield(Simulation::Trade::CityID from, Simulation::Trade::CityID to, Simulation::Trade::Int yield,
                                                 Simulation::Trade::Int resource, bool skip_path) {
    if (from.owner == -1 || to.owner == -1) return 0;
    Simulation::Trade::Int total = CalculateDestinationYieldFromPotentialRoute(from, to, yield);
    total = Simulation::Trade::add(total, CalculateDestinationYieldFromAttachingResource(from, to, yield, resource));
    if (!skip_path) total = Simulation::Trade::add(total, CalculateDestinationYieldFromPath(from, to, yield));
    total = Simulation::Trade::add(total, CalculateDestinationYieldFromModifiers(from, to, yield, resource, !skip_path));
    const auto& player = players.at(to.owner);
    // This branch compares complete city IDs, including on domestic routes.
    if (from != to) total = Simulation::Trade::multiply(total, player.GetInternationalYieldModifier(yield));
    return Simulation::Trade::multiply(total, player.GetDestinationYieldModifier(yield));
}

} // namespace GameCore::Trade

namespace Simulation::Trade {

// Linux XP2 RVA 0x2bf5770
void Add(Amounts& total, const Amounts& other) {
    for (std::size_t i = 0; i < std::min(total.size(), other.size()); ++i)
        total[i] = add(total[i], other[i]);
}

}

namespace GameCore::Trade {

// Linux XP2 RVA 0x2be3de0
Simulation::Trade::Amounts Manager::CalculateTradeRouteOriginYields(Simulation::Trade::CityID from, Simulation::Trade::CityID to, Simulation::Trade::Int resource, bool skip_path) {
    // The native invalid-owner clear falls through to this full buffer assignment.
    auto total = CalculateOriginYieldsFromPotentialRoute(from, to);
    Simulation::Trade::Add(total, CalculateOriginYieldsFromAttachingResource(from, to, resource));
    if (!skip_path) Simulation::Trade::Add(total, CalculateOriginYieldsFromPath(from, to));
    Simulation::Trade::Add(total, CalculateOriginYieldsFromModifiers(from, to, resource, !skip_path, -1));
    if (!players.contains(from.owner)) return total;
    const auto& player = players.at(from.owner);
    for (Simulation::Trade::Int i = 0; i < yield_count; ++i) {
        total[i] = Simulation::Trade::multiply(total[i], player.GetOriginYieldModifier(i));
        if (from.owner != to.owner) total[i] = Simulation::Trade::multiply(total[i], player.GetInternationalYieldModifier(i));
    }
    return total;
}

// Linux XP2 RVA 0x2be4380
Simulation::Trade::Amounts Manager::CalculateTradeRouteDestinationYields(Simulation::Trade::CityID from, Simulation::Trade::CityID to, Simulation::Trade::Int resource, bool skip_path) {
    // The native invalid-owner clear falls through to this full buffer assignment.
    auto total = CalculateDestinationYieldsFromPotentialRoute(from, to);
    Simulation::Trade::Add(total, CalculateDestinationYieldsFromAttachingResource(from, to, resource));
    if (!skip_path) Simulation::Trade::Add(total, CalculateDestinationYieldsFromPath(from, to));
    Simulation::Trade::Add(total, CalculateDestinationYieldsFromModifiers(from, to, resource, !skip_path, -1));
    if (!players.contains(to.owner)) return total;
    const auto& player = players.at(to.owner);
    // Unlike the scalar destination calculation, this checks owners and scales destination first.
    for (Simulation::Trade::Int i = 0; i < yield_count; ++i) {
        total[i] = Simulation::Trade::multiply(total[i], player.GetDestinationYieldModifier(i));
        if (from.owner != to.owner) total[i] = Simulation::Trade::multiply(total[i], player.GetInternationalYieldModifier(i));
    }
    return total;
}

// Linux XP2 RVA 0x2c0b460
Simulation::Trade::Int Manager::CalculateOriginReligiousPressureFromPotentialRoute(Simulation::Trade::CityID from, Simulation::Trade::CityID to, Simulation::Trade::Int type) const {
    const auto* source = Simulation::Trade::city(*this, to);
    if (!source || !source->religion || source->religion->GetMajorityReligion() != type) return 0;
    const auto base = Simulation::Trade::fixed(pressure_origin);
    if (from.owner == -1) return base;
    return Simulation::Trade::add(base, Simulation::Trade::multiply(base, Simulation::Trade::whole(players.at(from.owner).pressure_origin_modifier)) / 100);
}

// Linux XP2 RVA 0x2c0b570
Simulation::Trade::Int Manager::CalculateDestinationReligiousPressureFromPotentialRoute(Simulation::Trade::CityID from, Simulation::Trade::CityID, Simulation::Trade::Int type) const {
    const auto* source = Simulation::Trade::city(*this, from);
    if (!source || !source->religion || source->religion->GetMajorityReligion() != type) return 0;
    const auto base = Simulation::Trade::fixed(pressure_destination);
    if (from.owner == -1) return base;
    return Simulation::Trade::add(base, Simulation::Trade::multiply(base, Simulation::Trade::whole(players.at(from.owner).pressure_destination_modifier)) / 100);
}

Simulation::Trade::Int Manager::TradePressure(const GameCore::City::Religion& source, const GameCore::City::Religion& target,
                           Simulation::Trade::Int type, bool reverse) const {
    auto a = std::ranges::find(cities, &source, &GameCore::City::Trade::religion);
    auto b = std::ranges::find(cities, &target, &GameCore::City::Trade::religion);
    if (a == cities.end() || b == cities.end()) return 0;
    if (reverse) std::swap(a, b);
    if (!HasOutgoingRoute(a->key, b->key)) return 0;
    return reverse ? CalculateOriginReligiousPressureFromPotentialRoute(a->key, b->key, type)
                   : CalculateDestinationReligiousPressureFromPotentialRoute(a->key, b->key, type);
}

// Linux XP2 RVA 0x2c0b670
Simulation::Trade::Int Manager::CalculateYieldFromOutgoingRoutes(Simulation::Trade::CityID key, Simulation::Trade::Int yield) {
    return graph.CountOutgoingRoutesYield(*this, key, yield);
}

// Linux XP2 RVA 0x2c0b6c0
Simulation::Trade::Int Manager::CalculateYieldFromIncomingRoutes(Simulation::Trade::CityID key, Simulation::Trade::Int yield) {
    return graph.CountIncomingRoutesYield(*this, key, yield);
}

void Manager::Bind(Simulation::CityYields& yields) {
    const auto key = yields.state.key;
    yields.major_partners = CountOutgoingMajorTradingPartners(key);
    const auto* source = Simulation::Trade::city(*this, key);
    yields.foreign_routes = source ? source->GetNumForeignRoutesPassingThrough() : 0;
    for (std::size_t i = 0; i < yields.effects.size(); ++i) {
        const auto yield = static_cast<Simulation::Trade::Int>(i);
        auto& effect = yields.effects[i];
        effect.per_major_partner_q8 = source ? source->GetYieldPerMajorTradePartner(yield) : 0;
        effect.per_foreign_route_q8 = source ? Simulation::Trade::read_rates(*source, yield).per_foreign_route : 0;
    }
    yields.trade_manager = this;
}

} // namespace GameCore::Trade

namespace GameCore::City {

// XP2 pending 0x20e0370
void Trade::Construct(const GameCore::City::Trade &) {
    /* XP2 assembly
    0x20e0370: push   rbp
    0x20e0371: push   r15
    0x20e0373: push   r14
    0x20e0375: push   r13
    0x20e0377: push   r12
    0x20e0379: push   rbx
    0x20e037a: sub    rsp,0x58
    0x20e037e: mov    r12,rsi
    0x20e0381: mov    rbx,rdi
    0x20e0384: call   1e82dd0 <GameCore::ParentPtr<GameCore::City::Instance>::ParentPtr(GameCore::ParentPtr<GameCore::City::Instance> const&)@plt>
    0x20e0389: lea    r15,[rbx+0x8]
    0x20e038d: lea    rsi,[r12+0x8]
    0x20e0392: mov    rdi,r15
    0x20e0395: call   1f07c90 <eastl::vector<FixedPointT<8u>, eastl::allocator>::vector(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x20e039a: lea    rbp,[rbx+0x28]
    0x20e039e: lea    rsi,[r12+0x28]
    0x20e03a3: mov    rdi,rbp
    0x20e03a6: mov    QWORD PTR [rsp+0x50],r15
    0x20e03ab: call   1f07c90 <eastl::vector<FixedPointT<8u>, eastl::allocator>::vector(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x20e03b0: lea    r13,[rbx+0x48]
    0x20e03b4: lea    rsi,[r12+0x48]
    0x20e03b9: mov    rdi,r13
    0x20e03bc: mov    QWORD PTR [rsp+0x48],rbp
    0x20e03c1: call   1f07c90 <eastl::vector<FixedPointT<8u>, eastl::allocator>::vector(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x20e03c6: lea    r14,[rbx+0x68]
    0x20e03ca: lea    rsi,[r12+0x68]
    0x20e03cf: mov    rdi,r14
    0x20e03d2: mov    QWORD PTR [rsp+0x40],r13
    0x20e03d7: call   1f07c90 <eastl::vector<FixedPointT<8u>, eastl::allocator>::vector(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x20e03dc: lea    rdi,[rbx+0x88]
    0x20e03e3: lea    rsi,[r12+0x88]
    0x20e03eb: mov    QWORD PTR [rsp+0x30],rdi
    0x20e03f0: mov    QWORD PTR [rsp+0x38],r14
    0x20e03f5: call   1f07c90 <eastl::vector<FixedPointT<8u>, eastl::allocator>::vector(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x20e03fa: lea    rdi,[rbx+0xa8]
    0x20e0401: lea    rsi,[r12+0xa8]
    0x20e0409: mov    QWORD PTR [rsp+0x28],rdi
    0x20e040e: call   1f07c90 <eastl::vector<FixedPointT<8u>, eastl::allocator>::vector(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x20e0413: lea    rdi,[rbx+0xc8]
    0x20e041a: lea    rsi,[r12+0xc8]
    0x20e0422: mov    QWORD PTR [rsp+0x20],rdi
    0x20e0427: call   1f07c90 <eastl::vector<FixedPointT<8u>, eastl::allocator>::vector(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x20e042c: lea    rdi,[rbx+0xe8]
    0x20e0433: lea    rsi,[r12+0xe8]
    0x20e043b: mov    QWORD PTR [rsp+0x18],rdi
    0x20e0440: call   1f07c90 <eastl::vector<FixedPointT<8u>, eastl::allocator>::vector(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x20e0445: lea    rdi,[rbx+0x108]
    0x20e044c: lea    rsi,[r12+0x108]
    0x20e0454: mov    QWORD PTR [rsp+0x10],rdi
    0x20e0459: call   1f07c90 <eastl::vector<FixedPointT<8u>, eastl::allocator>::vector(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x20e045e: lea    rbp,[rbx+0x128]
    0x20e0465: lea    rsi,[r12+0x128]
    0x20e046d: mov    rdi,rbp
    0x20e0470: call   1f07c90 <eastl::vector<FixedPointT<8u>, eastl::allocator>::vector(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x20e0475: mov    QWORD PTR [rsp+0x8],rbp
    0x20e047a: lea    rbp,[rbx+0x148]
    0x20e0481: lea    rsi,[r12+0x148]
    0x20e0489: mov    rdi,rbp
    0x20e048c: call   1f07c90 <eastl::vector<FixedPointT<8u>, eastl::allocator>::vector(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x20e0491: lea    r13,[rbx+0x168]
    0x20e0498: lea    rsi,[r12+0x168]
    0x20e04a0: mov    rdi,r13
    0x20e04a3: mov    QWORD PTR [rsp],rbp
    0x20e04a7: call   1f07c90 <eastl::vector<FixedPointT<8u>, eastl::allocator>::vector(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x20e04ac: lea    rbp,[rbx+0x188]
    0x20e04b3: lea    rsi,[r12+0x188]
    0x20e04bb: mov    rdi,rbp
    0x20e04be: call   1f07c90 <eastl::vector<FixedPointT<8u>, eastl::allocator>::vector(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x20e04c3: lea    r14,[rbx+0x1a8]
    0x20e04ca: lea    rsi,[r12+0x1a8]
    0x20e04d2: mov    rdi,r14
    0x20e04d5: call   1f07c90 <eastl::vector<FixedPointT<8u>, eastl::allocator>::vector(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x20e04da: lea    rdi,[rbx+0x1c8]
    0x20e04e1: lea    rsi,[r12+0x1c8]
    0x20e04e9: call   1e83490 <Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64u, 51u, 0u> >::Vector(Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64u, 51u, 0u> > const&)@plt>
    0x20e04ee: mov    eax,DWORD PTR [r12+0x230]
    0x20e04f6: mov    DWORD PTR [rbx+0x230],eax
    0x20e04fc: add    rsp,0x58
    0x20e0500: pop    rbx
    0x20e0501: pop    r12
    0x20e0503: pop    r13
    0x20e0505: pop    r14
    0x20e0507: pop    r15
    0x20e0509: pop    rbp
    0x20e050a: ret
    0x20e050b: mov    r12,rax
    0x20e050e: mov    rdi,r14
    0x20e0511: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x20e0516: jmp    20e051b
    0x20e0518: mov    r12,rax
    0x20e051b: mov    rdi,rbp
    0x20e051e: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x20e0523: jmp    20e0528
    0x20e0525: mov    r12,rax
    0x20e0528: mov    rdi,r13
    0x20e052b: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x20e0530: jmp    20e0535
    0x20e0532: mov    r12,rax
    0x20e0535: mov    rdi,QWORD PTR [rsp]
    0x20e0539: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x20e053e: jmp    20e0543
    0x20e0540: mov    r12,rax
    0x20e0543: mov    rdi,QWORD PTR [rsp+0x8]
    0x20e0548: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x20e054d: mov    rdi,QWORD PTR [rsp+0x10]
    0x20e0552: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x20e0557: mov    rdi,QWORD PTR [rsp+0x18]
    0x20e055c: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x20e0561: mov    rdi,QWORD PTR [rsp+0x20]
    0x20e0566: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x20e056b: mov    rdi,QWORD PTR [rsp+0x28]
    0x20e0570: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x20e0575: mov    rdi,QWORD PTR [rsp+0x30]
    0x20e057a: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x20e057f: mov    rdi,QWORD PTR [rsp+0x38]
    0x20e0584: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x20e0589: mov    rdi,QWORD PTR [rsp+0x40]
    0x20e058e: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x20e0593: mov    rdi,QWORD PTR [rsp+0x48]
    0x20e0598: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x20e059d: mov    rdi,QWORD PTR [rsp+0x50]
    0x20e05a2: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x20e05a7: mov    rdi,rbx
    0x20e05aa: call   1f07330 <GameCore::ParentPtr<GameCore::City::Instance>::~ParentPtr()@plt>
    0x20e05af: mov    rdi,r12
    0x20e05b2: call   1f76d40 <_Unwind_Resume@plt>
    0x20e05b7: mov    r12,rax
    0x20e05ba: jmp    20e054d
    0x20e05bc: mov    r12,rax
    0x20e05bf: jmp    20e0557
    0x20e05c1: mov    r12,rax
    0x20e05c4: jmp    20e0561
    0x20e05c6: mov    r12,rax
    0x20e05c9: jmp    20e056b
    0x20e05cb: mov    r12,rax
    0x20e05ce: jmp    20e0575
    0x20e05d0: mov    r12,rax
    0x20e05d3: jmp    20e057f
    0x20e05d5: mov    r12,rax
    0x20e05d8: jmp    20e0589
    0x20e05da: mov    r12,rax
    0x20e05dd: jmp    20e0593
    0x20e05df: mov    r12,rax
    0x20e05e2: jmp    20e059d
    0x20e05e4: mov    r12,rax
    0x20e05e7: jmp    20e05a7
    */
    ::xp2::unimplemented(0x20e0370);
}

// XP2 pending 0x28b3840
GameCore::City::Trade & Trade::Assign(const GameCore::City::Trade &) {
    /* XP2 assembly
    0x28b3840: push   r14
    0x28b3842: push   rbx
    0x28b3843: push   rax
    0x28b3844: mov    r14,rsi
    0x28b3847: mov    rbx,rdi
    0x28b384a: call   1fb69a0 <GameCore::ParentPtr<GameCore::City::Instance>::operator=(GameCore::ParentPtr<GameCore::City::Instance> const&)@plt>
    0x28b384f: lea    rdi,[rbx+0x8]
    0x28b3853: lea    rsi,[r14+0x8]
    0x28b3857: call   1f1c820 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator=(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x28b385c: lea    rdi,[rbx+0x28]
    0x28b3860: lea    rsi,[r14+0x28]
    0x28b3864: call   1f1c820 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator=(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x28b3869: lea    rdi,[rbx+0x48]
    0x28b386d: lea    rsi,[r14+0x48]
    0x28b3871: call   1f1c820 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator=(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x28b3876: lea    rdi,[rbx+0x68]
    0x28b387a: lea    rsi,[r14+0x68]
    0x28b387e: call   1f1c820 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator=(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x28b3883: lea    rdi,[rbx+0x88]
    0x28b388a: lea    rsi,[r14+0x88]
    0x28b3891: call   1f1c820 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator=(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x28b3896: lea    rdi,[rbx+0xa8]
    0x28b389d: lea    rsi,[r14+0xa8]
    0x28b38a4: call   1f1c820 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator=(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x28b38a9: lea    rdi,[rbx+0xc8]
    0x28b38b0: lea    rsi,[r14+0xc8]
    0x28b38b7: call   1f1c820 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator=(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x28b38bc: lea    rdi,[rbx+0xe8]
    0x28b38c3: lea    rsi,[r14+0xe8]
    0x28b38ca: call   1f1c820 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator=(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x28b38cf: lea    rdi,[rbx+0x108]
    0x28b38d6: lea    rsi,[r14+0x108]
    0x28b38dd: call   1f1c820 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator=(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x28b38e2: lea    rdi,[rbx+0x128]
    0x28b38e9: lea    rsi,[r14+0x128]
    0x28b38f0: call   1f1c820 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator=(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x28b38f5: lea    rdi,[rbx+0x148]
    0x28b38fc: lea    rsi,[r14+0x148]
    0x28b3903: call   1f1c820 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator=(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x28b3908: lea    rdi,[rbx+0x168]
    0x28b390f: lea    rsi,[r14+0x168]
    0x28b3916: call   1f1c820 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator=(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x28b391b: lea    rdi,[rbx+0x188]
    0x28b3922: lea    rsi,[r14+0x188]
    0x28b3929: call   1f1c820 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator=(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x28b392e: lea    rdi,[rbx+0x1a8]
    0x28b3935: lea    rsi,[r14+0x1a8]
    0x28b393c: call   1f1c820 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator=(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x28b3941: lea    rdi,[rbx+0x1c8]
    0x28b3948: lea    rsi,[r14+0x1c8]
    0x28b394f: call   1f223e0 <Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64u, 51u, 0u> >::operator=(Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64u, 51u, 0u> > const&)@plt>
    0x28b3954: mov    eax,DWORD PTR [r14+0x230]
    0x28b395b: mov    DWORD PTR [rbx+0x230],eax
    0x28b3961: mov    rax,rbx
    0x28b3964: add    rsp,0x8
    0x28b3968: pop    rbx
    0x28b3969: pop    r14
    0x28b396b: ret
    */
    ::xp2::unimplemented(0x28b3840);
}

// XP2 pending 0x28c7c20
void Trade::Destruct() {
    /* XP2 assembly
    0x28c7c20: push   rbx
    0x28c7c21: mov    rbx,rdi
    0x28c7c24: lea    rdi,[rbx+0x1c8]
    0x28c7c2b: call   1f38830 <Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64u, 51u, 0u> >::~Vector()@plt>
    0x28c7c30: lea    rdi,[rbx+0x1a8]
    0x28c7c37: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x28c7c3c: lea    rdi,[rbx+0x188]
    0x28c7c43: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x28c7c48: lea    rdi,[rbx+0x168]
    0x28c7c4f: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x28c7c54: lea    rdi,[rbx+0x148]
    0x28c7c5b: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x28c7c60: lea    rdi,[rbx+0x128]
    0x28c7c67: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x28c7c6c: lea    rdi,[rbx+0x108]
    0x28c7c73: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x28c7c78: lea    rdi,[rbx+0xe8]
    0x28c7c7f: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x28c7c84: lea    rdi,[rbx+0xc8]
    0x28c7c8b: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x28c7c90: lea    rdi,[rbx+0xa8]
    0x28c7c97: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x28c7c9c: lea    rdi,[rbx+0x88]
    0x28c7ca3: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x28c7ca8: lea    rdi,[rbx+0x68]
    0x28c7cac: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x28c7cb1: lea    rdi,[rbx+0x48]
    0x28c7cb5: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x28c7cba: lea    rdi,[rbx+0x28]
    0x28c7cbe: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x28c7cc3: lea    rdi,[rbx+0x8]
    0x28c7cc7: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x28c7ccc: mov    rdi,rbx
    0x28c7ccf: pop    rbx
    0x28c7cd0: jmp    1f07330 <GameCore::ParentPtr<GameCore::City::Instance>::~ParentPtr()@plt>
    */
    ::xp2::unimplemented(0x28c7c20);
}

// XP2 pending 0x28c8850
AutoVariableString Trade::toString() const {
    /* XP2 assembly
    0x28c8850: push   r14
    0x28c8852: push   rbx
    0x28c8853: push   rax
    0x28c8854: mov    r14,rsi
    0x28c8857: mov    rbx,rdi
    0x28c885a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x28c885f: mov    esi,0x200
    0x28c8864: mov    rdi,rbx
    0x28c8867: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x28c886c: mov    edx,DWORD PTR [r14+0x230]
    0x28c8873: lea    rsi,[rip+0x65c152]        # 2f249cc <Serialization::CurrentVersion+0x4>
    0x28c887a: xor    eax,eax
    0x28c887c: mov    rdi,rbx
    0x28c887f: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x28c8884: add    r14,0x1c8
    0x28c888b: mov    rdi,rbx
    0x28c888e: mov    rsi,r14
    0x28c8891: call   1f4b440 <AutoVariableString& AutoVariable::toStringVec<Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64u, 51u, 0u> > >(AutoVariableString&, Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64u, 51u, 0u> > const&)@plt>
    0x28c8896: mov    rax,rbx
    0x28c8899: add    rsp,0x8
    0x28c889d: pop    rbx
    0x28c889e: pop    r14
    0x28c88a0: ret
    0x28c88a1: mov    r14,rax
    0x28c88a4: mov    rdi,rbx
    0x28c88a7: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x28c88ac: mov    rdi,r14
    0x28c88af: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x28c8850);
}

} // namespace GameCore::City

namespace GameCore::Player {

// XP2 pending 0x2b33cd0
void Trade::Destruct() {
    /* XP2 assembly
    0x2b33cd0: push   rbx
    0x2b33cd1: mov    rbx,rdi
    0x2b33cd4: lea    rdi,[rbx+0x860]
    0x2b33cdb: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2b33ce0: lea    rdi,[rbx+0x848]
    0x2b33ce7: call   1f73d80 <FAutoVariable<int, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33cec: lea    rdi,[rbx+0x830]
    0x2b33cf3: call   1f73d80 <FAutoVariable<int, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33cf8: lea    rdi,[rbx+0x818]
    0x2b33cff: call   1f73d80 <FAutoVariable<int, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33d04: lea    rdi,[rbx+0x800]
    0x2b33d0b: call   1f73d80 <FAutoVariable<int, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33d10: lea    rdi,[rbx+0x7e8]
    0x2b33d17: call   1f73d80 <FAutoVariable<int, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33d1c: lea    rdi,[rbx+0x7d0]
    0x2b33d23: call   1f73d80 <FAutoVariable<int, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33d28: lea    rdi,[rbx+0x7a0]
    0x2b33d2f: call   1f7f340 <FAutoVariable<eastl::vector<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33d34: lea    rdi,[rbx+0x770]
    0x2b33d3b: call   1f7f340 <FAutoVariable<eastl::vector<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33d40: lea    rdi,[rbx+0x740]
    0x2b33d47: call   1f7f340 <FAutoVariable<eastl::vector<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33d4c: lea    rdi,[rbx+0x710]
    0x2b33d53: call   1f7f340 <FAutoVariable<eastl::vector<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33d58: lea    rdi,[rbx+0x6e0]
    0x2b33d5f: call   1f7f340 <FAutoVariable<eastl::vector<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33d64: lea    rdi,[rbx+0x6b0]
    0x2b33d6b: call   1f7f340 <FAutoVariable<eastl::vector<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33d70: lea    rdi,[rbx+0x680]
    0x2b33d77: call   1f7f340 <FAutoVariable<eastl::vector<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33d7c: lea    rdi,[rbx+0x650]
    0x2b33d83: call   1f7f340 <FAutoVariable<eastl::vector<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33d88: lea    rdi,[rbx+0x620]
    0x2b33d8f: call   1f2da30 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33d94: lea    rdi,[rbx+0x5f0]
    0x2b33d9b: call   1f2da30 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33da0: lea    rdi,[rbx+0x5c0]
    0x2b33da7: call   1f2da30 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33dac: lea    rdi,[rbx+0x590]
    0x2b33db3: call   1f2da30 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33db8: lea    rdi,[rbx+0x560]
    0x2b33dbf: call   1f2da30 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33dc4: lea    rdi,[rbx+0x530]
    0x2b33dcb: call   1f2da30 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33dd0: lea    rdi,[rbx+0x500]
    0x2b33dd7: call   1f2da30 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33ddc: lea    rdi,[rbx+0x4e8]
    0x2b33de3: call   1f73d80 <FAutoVariable<int, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33de8: lea    rdi,[rbx+0x4b8]
    0x2b33def: call   1f2da30 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33df4: lea    rdi,[rbx+0x488]
    0x2b33dfb: call   1f2da30 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33e00: lea    rdi,[rbx+0x458]
    0x2b33e07: call   1f2da30 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33e0c: lea    rdi,[rbx+0x428]
    0x2b33e13: call   1f2da30 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33e18: lea    rdi,[rbx+0x3f8]
    0x2b33e1f: call   1f2da30 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33e24: lea    rdi,[rbx+0x3c8]
    0x2b33e2b: call   1f2da30 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33e30: lea    rdi,[rbx+0x398]
    0x2b33e37: call   1f2da30 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33e3c: lea    rdi,[rbx+0x368]
    0x2b33e43: call   1f2da30 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33e48: lea    rdi,[rbx+0x338]
    0x2b33e4f: call   1f2da30 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33e54: lea    rdi,[rbx+0x308]
    0x2b33e5b: call   1f2da30 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33e60: lea    rdi,[rbx+0x2d8]
    0x2b33e67: call   1f2da30 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33e6c: lea    rdi,[rbx+0x2a8]
    0x2b33e73: call   1f2da30 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33e78: lea    rdi,[rbx+0x278]
    0x2b33e7f: call   1f2da30 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33e84: lea    rdi,[rbx+0x248]
    0x2b33e8b: call   1f2da30 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33e90: lea    rdi,[rbx+0x218]
    0x2b33e97: call   1f2da30 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33e9c: lea    rdi,[rbx+0x1e8]
    0x2b33ea3: call   1e7d380 <FAutoVariable<eastl::vector<bool, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33ea8: lea    rdi,[rbx+0x1b8]
    0x2b33eaf: call   1e7d380 <FAutoVariable<eastl::vector<bool, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33eb4: lea    rdi,[rbx+0x1a0]
    0x2b33ebb: call   1f73d80 <FAutoVariable<int, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33ec0: lea    rdi,[rbx+0x188]
    0x2b33ec7: call   1f73d80 <FAutoVariable<int, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33ecc: lea    rdi,[rbx+0x170]
    0x2b33ed3: call   1f73d80 <FAutoVariable<int, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33ed8: lea    rdi,[rbx+0x158]
    0x2b33edf: call   1f73d80 <FAutoVariable<int, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33ee4: lea    rdi,[rbx+0x140]
    0x2b33eeb: call   1f73d80 <FAutoVariable<int, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33ef0: lea    rdi,[rbx+0x128]
    0x2b33ef7: call   1f73d80 <FAutoVariable<int, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33efc: lea    rdi,[rbx+0x110]
    0x2b33f03: call   1f73d80 <FAutoVariable<int, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33f08: lea    rdi,[rbx+0xf8]
    0x2b33f0f: call   1f73d80 <FAutoVariable<int, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33f14: lea    rdi,[rbx+0xe0]
    0x2b33f1b: call   1f73d80 <FAutoVariable<int, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33f20: lea    rdi,[rbx+0xc8]
    0x2b33f27: call   1f73d80 <FAutoVariable<int, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33f2c: lea    rdi,[rbx+0xb0]
    0x2b33f33: call   1f73d80 <FAutoVariable<int, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33f38: lea    rdi,[rbx+0x98]
    0x2b33f3f: call   1f73d80 <FAutoVariable<int, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33f44: mov    rdi,rbx
    0x2b33f47: pop    rbx
    0x2b33f48: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
    ::xp2::unimplemented(0x2b33cd0);
}

} // namespace GameCore::Player

namespace GameCore::Trade {

// XP2 pending 0x2bfd7c0
void CityRouteInfo::Destruct() {
    /* XP2 assembly
    0x2bfd7c0: jmp    1f980f0 <GameCore::Trade::Route::~Route()@plt>
    */
    ::xp2::unimplemented(0x2bfd7c0);
}

// XP2 pending 0x2bf8150
void Edge::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2bf8150: push   r14
    0x2bf8152: push   rbx
    0x2bf8153: push   rax
    0x2bf8154: mov    rbx,rsi
    0x2bf8157: mov    r14,rdi
    0x2bf815a: mov    DWORD PTR [rsp+0x4],0x3
    0x2bf8162: lea    rsi,[rsp+0x4]
    0x2bf8167: mov    rdi,rbx
    0x2bf816a: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2bf816f: lea    rsi,[r14+0x98]
    0x2bf8176: mov    rdi,rbx
    0x2bf8179: call   1e1c9c0 <Serialization::OStream& operator<< <int, GameCore::Trade::Edge>(Serialization::OStream&, FAutoVariable<int, GameCore::Trade::Edge> const&)@plt>
    0x2bf817e: lea    rsi,[r14+0xb0]
    0x2bf8185: mov    rdi,rbx
    0x2bf8188: call   1f8bef0 <Serialization::OStream& operator<< <GameCore::Trade::Route, GameCore::Trade::Edge>(Serialization::OStream&, FAutoVariable<GameCore::Trade::Route, GameCore::Trade::Edge> const&)@plt>
    0x2bf818d: lea    rsi,[r14+0x130]
    0x2bf8194: mov    rdi,rbx
    0x2bf8197: call   1e559a0 <Serialization::OStream& operator<< <bool, GameCore::Trade::Edge>(Serialization::OStream&, FAutoVariable<bool, GameCore::Trade::Edge> const&)@plt>
    0x2bf819c: lea    rsi,[r14+0x148]
    0x2bf81a3: mov    rdi,rbx
    0x2bf81a6: call   1e1c9c0 <Serialization::OStream& operator<< <int, GameCore::Trade::Edge>(Serialization::OStream&, FAutoVariable<int, GameCore::Trade::Edge> const&)@plt>
    0x2bf81ab: lea    rsi,[r14+0x160]
    0x2bf81b2: mov    rdi,rbx
    0x2bf81b5: call   1e1c9c0 <Serialization::OStream& operator<< <int, GameCore::Trade::Edge>(Serialization::OStream&, FAutoVariable<int, GameCore::Trade::Edge> const&)@plt>
    0x2bf81ba: lea    rsi,[r14+0x178]
    0x2bf81c1: mov    rdi,rbx
    0x2bf81c4: call   1ec5a90 <Serialization::OStream& operator<< <eastl::vector<int, eastl::allocator>, GameCore::Trade::Edge>(Serialization::OStream&, FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Trade::Edge> const&)@plt>
    0x2bf81c9: lea    rsi,[r14+0x1a8]
    0x2bf81d0: mov    rdi,rbx
    0x2bf81d3: call   1e1c9c0 <Serialization::OStream& operator<< <int, GameCore::Trade::Edge>(Serialization::OStream&, FAutoVariable<int, GameCore::Trade::Edge> const&)@plt>
    0x2bf81d8: lea    rsi,[r14+0x1c0]
    0x2bf81df: mov    rdi,rbx
    0x2bf81e2: call   1e559a0 <Serialization::OStream& operator<< <bool, GameCore::Trade::Edge>(Serialization::OStream&, FAutoVariable<bool, GameCore::Trade::Edge> const&)@plt>
    0x2bf81e7: lea    rsi,[r14+0x1d8]
    0x2bf81ee: mov    rdi,rbx
    0x2bf81f1: call   1f22eb0 <Serialization::OStream& operator<< <GameCore::Trade::Vertex, GameCore::Trade::Edge>(Serialization::OStream&, FAutoVariable<GameCore::Trade::Vertex, GameCore::Trade::Edge> const&)@plt>
    0x2bf81f6: lea    rsi,[r14+0x1f8]
    0x2bf81fd: mov    rdi,rbx
    0x2bf8200: call   1f22eb0 <Serialization::OStream& operator<< <GameCore::Trade::Vertex, GameCore::Trade::Edge>(Serialization::OStream&, FAutoVariable<GameCore::Trade::Vertex, GameCore::Trade::Edge> const&)@plt>
    0x2bf8205: add    rsp,0x8
    0x2bf8209: pop    rbx
    0x2bf820a: pop    r14
    0x2bf820c: ret
    */
    ::xp2::unimplemented(0x2bf8150);
}

// XP2 pending 0x2bf83c0
void Edge::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2bf83c0: push   r15
    0x2bf83c2: push   r14
    0x2bf83c4: push   rbx
    0x2bf83c5: sub    rsp,0x230
    0x2bf83cc: mov    r14,rsi
    0x2bf83cf: mov    rbx,rdi
    0x2bf83d2: mov    rsi,rsp
    0x2bf83d5: mov    rdi,r14
    0x2bf83d8: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2bf83dd: lea    rsi,[rbx+0x98]
    0x2bf83e4: mov    rdi,r14
    0x2bf83e7: call   1f73c30 <Serialization::IStream& operator>><int, GameCore::Trade::Edge>(Serialization::IStream&, FAutoVariable<int, GameCore::Trade::Edge>&)@plt>
    0x2bf83ec: lea    rsi,[rbx+0xb0]
    0x2bf83f3: mov    rdi,r14
    0x2bf83f6: call   1f31430 <Serialization::IStream& operator>><GameCore::Trade::Route, GameCore::Trade::Edge>(Serialization::IStream&, FAutoVariable<GameCore::Trade::Route, GameCore::Trade::Edge>&)@plt>
    0x2bf83fb: lea    rsi,[rbx+0x130]
    0x2bf8402: mov    rdi,r14
    0x2bf8405: call   1e9a240 <Serialization::IStream& operator>><bool, GameCore::Trade::Edge>(Serialization::IStream&, FAutoVariable<bool, GameCore::Trade::Edge>&)@plt>
    0x2bf840a: lea    rsi,[rbx+0x148]
    0x2bf8411: mov    rdi,r14
    0x2bf8414: call   1f73c30 <Serialization::IStream& operator>><int, GameCore::Trade::Edge>(Serialization::IStream&, FAutoVariable<int, GameCore::Trade::Edge>&)@plt>
    0x2bf8419: lea    rsi,[rbx+0x160]
    0x2bf8420: mov    rdi,r14
    0x2bf8423: call   1f73c30 <Serialization::IStream& operator>><int, GameCore::Trade::Edge>(Serialization::IStream&, FAutoVariable<int, GameCore::Trade::Edge>&)@plt>
    0x2bf8428: lea    rsi,[rbx+0x178]
    0x2bf842f: mov    rdi,r14
    0x2bf8432: call   1e2d300 <Serialization::IStream& operator>><eastl::vector<int, eastl::allocator>, GameCore::Trade::Edge>(Serialization::IStream&, FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Trade::Edge>&)@plt>
    0x2bf8437: cmp    DWORD PTR [rsp],0x2
    0x2bf843b: jne    2bf8472
    0x2bf843d: lea    r15,[rsp+0x8]
    0x2bf8442: mov    rdi,r15
    0x2bf8445: call   1ec33b0 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 128u, 51u, 0u> >::Vector()@plt>
    0x2bf844a: mov    edx,DWORD PTR [rsp]
    0x2bf844d: mov    DWORD PTR [rsp+0x4],0x2
    0x2bf8455: lea    rcx,[rsp+0x4]
    0x2bf845a: mov    rdi,r14
    0x2bf845d: mov    rsi,r15
    0x2bf8460: mov    r8,r15
    0x2bf8463: call   1f4d5a0 <Serialization::IStream& Serialization::ReadVersioned<Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 128u, 51u, 0u> >, Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 128u, 51u, 0u> >&>(Serialization::IStream&, Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 128u, 51u, 0u> >&, int, int&&, Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 128u, 51u, 0u> >&)@plt>
    0x2bf8468: lea    rdi,[rsp+0x8]
    0x2bf846d: call   1e157c0 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 128u, 51u, 0u> >::~Vector()@plt>
    0x2bf8472: lea    rsi,[rbx+0x1a8]
    0x2bf8479: mov    rdi,r14
    0x2bf847c: call   1f73c30 <Serialization::IStream& operator>><int, GameCore::Trade::Edge>(Serialization::IStream&, FAutoVariable<int, GameCore::Trade::Edge>&)@plt>
    0x2bf8481: lea    rsi,[rbx+0x1c0]
    0x2bf8488: mov    rdi,r14
    0x2bf848b: call   1e9a240 <Serialization::IStream& operator>><bool, GameCore::Trade::Edge>(Serialization::IStream&, FAutoVariable<bool, GameCore::Trade::Edge>&)@plt>
    0x2bf8490: lea    rsi,[rbx+0x1d8]
    0x2bf8497: mov    rdi,r14
    0x2bf849a: call   1fa7fc0 <Serialization::IStream& operator>><GameCore::Trade::Vertex, GameCore::Trade::Edge>(Serialization::IStream&, FAutoVariable<GameCore::Trade::Vertex, GameCore::Trade::Edge>&)@plt>
    0x2bf849f: add    rbx,0x1f8
    0x2bf84a6: mov    rdi,r14
    0x2bf84a9: mov    rsi,rbx
    0x2bf84ac: call   1fa7fc0 <Serialization::IStream& operator>><GameCore::Trade::Vertex, GameCore::Trade::Edge>(Serialization::IStream&, FAutoVariable<GameCore::Trade::Vertex, GameCore::Trade::Edge>&)@plt>
    0x2bf84b1: add    rsp,0x230
    0x2bf84b8: pop    rbx
    0x2bf84b9: pop    r14
    0x2bf84bb: pop    r15
    0x2bf84bd: ret
    0x2bf84be: mov    rbx,rax
    0x2bf84c1: lea    rdi,[rsp+0x8]
    0x2bf84c6: call   1e157c0 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 128u, 51u, 0u> >::~Vector()@plt>
    0x2bf84cb: mov    rdi,rbx
    0x2bf84ce: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2bf83c0);
}

// XP2 pending 0x2bf8c30
void Edge::Destruct() {
    /* XP2 assembly
    0x2bf8c30: push   rbx
    0x2bf8c31: mov    rbx,rdi
    0x2bf8c34: lea    rdi,[rbx+0x1f8]
    0x2bf8c3b: call   1f7c4d0 <FAutoVariable<GameCore::Trade::Vertex, GameCore::Trade::Edge>::~FAutoVariable()@plt>
    0x2bf8c40: lea    rdi,[rbx+0x1d8]
    0x2bf8c47: call   1f7c4d0 <FAutoVariable<GameCore::Trade::Vertex, GameCore::Trade::Edge>::~FAutoVariable()@plt>
    0x2bf8c4c: lea    rdi,[rbx+0x1c0]
    0x2bf8c53: call   1f670e0 <FAutoVariable<bool, GameCore::Trade::Edge>::~FAutoVariable()@plt>
    0x2bf8c58: lea    rdi,[rbx+0x1a8]
    0x2bf8c5f: call   1e48d50 <FAutoVariable<int, GameCore::Trade::Edge>::~FAutoVariable()@plt>
    0x2bf8c64: lea    rdi,[rbx+0x178]
    0x2bf8c6b: call   1e3c650 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Trade::Edge>::~FAutoVariable()@plt>
    0x2bf8c70: lea    rdi,[rbx+0x160]
    0x2bf8c77: call   1e48d50 <FAutoVariable<int, GameCore::Trade::Edge>::~FAutoVariable()@plt>
    0x2bf8c7c: lea    rdi,[rbx+0x148]
    0x2bf8c83: call   1e48d50 <FAutoVariable<int, GameCore::Trade::Edge>::~FAutoVariable()@plt>
    0x2bf8c88: lea    rdi,[rbx+0x130]
    0x2bf8c8f: call   1f670e0 <FAutoVariable<bool, GameCore::Trade::Edge>::~FAutoVariable()@plt>
    0x2bf8c94: lea    rdi,[rbx+0xb0]
    0x2bf8c9b: call   1e79f90 <FAutoVariable<GameCore::Trade::Route, GameCore::Trade::Edge>::~FAutoVariable()@plt>
    0x2bf8ca0: lea    rdi,[rbx+0x98]
    0x2bf8ca7: call   1e48d50 <FAutoVariable<int, GameCore::Trade::Edge>::~FAutoVariable()@plt>
    0x2bf8cac: mov    rdi,rbx
    0x2bf8caf: pop    rbx
    0x2bf8cb0: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
    ::xp2::unimplemented(0x2bf8c30);
}

// XP2 pending 0x2bf9940
void Graph::Destruct() {
    /* XP2 assembly
    0x2bf9940: push   rbx
    0x2bf9941: mov    rbx,rdi
    0x2bf9944: lea    rdi,[rbx+0x148]
    0x2bf994b: call   1e11760 <Platform::JobSet::~JobSet()@plt>
    0x2bf9950: lea    rdi,[rbx+0x120]
    0x2bf9957: call   1f6b760 <eastl::hashtable<GameCore::Trade::Vertex, eastl::pair<GameCore::Trade::Vertex const, Types::HashMap<GameCore::Trade::Vertex, GameCore::Trade::Edge*, VertexToIndex, 51, 0u> >, eastl::allocator, eastl::use_first<eastl::pair<GameCore::Trade::Vertex const, Types::HashMap<GameCore::Trade::Vertex, GameCore::Trade::Edge*, VertexToIndex, 51, 0u> > >, eastl::equal_to<GameCore::Trade::Vertex>, eastl::hash<GameCore::Trade::Vertex>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::~hashtable()@plt>
    0x2bf995c: lea    rdi,[rbx+0xf8]
    0x2bf9963: call   1f6b760 <eastl::hashtable<GameCore::Trade::Vertex, eastl::pair<GameCore::Trade::Vertex const, Types::HashMap<GameCore::Trade::Vertex, GameCore::Trade::Edge*, VertexToIndex, 51, 0u> >, eastl::allocator, eastl::use_first<eastl::pair<GameCore::Trade::Vertex const, Types::HashMap<GameCore::Trade::Vertex, GameCore::Trade::Edge*, VertexToIndex, 51, 0u> > >, eastl::equal_to<GameCore::Trade::Vertex>, eastl::hash<GameCore::Trade::Vertex>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::~hashtable()@plt>
    0x2bf9968: lea    rdi,[rbx+0xd0]
    0x2bf996f: call   1e88860 <Types::HashTable<GameCore::Trade::Edge*, 51u, 0u>::~HashTable()@plt>
    0x2bf9974: lea    rdi,[rbx+0xb0]
    0x2bf997b: call   1e73770 <Types::CustomBlockAllocator<Types::DefaultBlockAllocatorElement<GameCore::Trade::Edge>, 4096, Platform::StaticHeapAllocator<51, 0>, 8>::~CustomBlockAllocator()@plt>
    0x2bf9980: lea    rdi,[rbx+0x98]
    0x2bf9987: call   1e6c7d0 <FAutoVariable<int, GameCore::Trade::Graph>::~FAutoVariable()@plt>
    0x2bf998c: mov    rdi,rbx
    0x2bf998f: pop    rbx
    0x2bf9990: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
    ::xp2::unimplemented(0x2bf9940);
}

// XP2 pending 0x2bfbc80
FAutoArchive * Graph::CreateEdge(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData) {
    /* XP2 assembly
    0x2bfbc80: push   r15
    0x2bfbc82: push   r14
    0x2bfbc84: push   r12
    0x2bfbc86: push   rbx
    0x2bfbc87: sub    rsp,0x238
    0x2bfbc8e: mov    rbx,rdx
    0x2bfbc91: mov    r12,rdi
    0x2bfbc94: lea    r14,[rsp+0x20]
    0x2bfbc99: mov    rdi,r14
    0x2bfbc9c: call   1ed3320 <GameCore::Trade::Edge::Edge()@plt>
    0x2bfbca1: mov    rdi,r14
    0x2bfbca4: call   1f814d0 <GameCore::Trade::Edge::GetAutoArchive()@plt>
    0x2bfbca9: mov    rdi,rax
    0x2bfbcac: mov    rsi,rbx
    0x2bfbcaf: call   1f9a130 <FAutoArchive::load(Serialization::IStream&)@plt>
    0x2bfbcb4: mov    eax,DWORD PTR [rsp+0x210]
    0x2bfbcbb: mov    DWORD PTR [rsp+0x18],eax
    0x2bfbcbf: mov    rax,QWORD PTR [rsp+0x208]
    0x2bfbcc7: mov    QWORD PTR [rsp+0x10],rax
    0x2bfbccc: mov    eax,DWORD PTR [rsp+0x230]
    0x2bfbcd3: mov    DWORD PTR [rsp+0x8],eax
    0x2bfbcd7: mov    rax,QWORD PTR [rsp+0x228]
    0x2bfbcdf: mov    QWORD PTR [rsp],rax
    0x2bfbce3: lea    rdi,[r12+0xf8]
    0x2bfbceb: lea    rsi,[rsp+0x10]
    0x2bfbcf0: call   1e27e70 <eastl::hash_map<GameCore::Trade::Vertex, Types::HashMap<GameCore::Trade::Vertex, GameCore::Trade::Edge*, VertexToIndex, 51, 0u>, eastl::hash<GameCore::Trade::Vertex>, eastl::equal_to<GameCore::Trade::Vertex>, eastl::allocator, false>::operator[](GameCore::Trade::Vertex const&)@plt>
    0x2bfbcf5: mov    r14,rax
    0x2bfbcf8: lea    rdi,[r12+0x120]
    0x2bfbd00: mov    rsi,rsp
    0x2bfbd03: call   1e27e70 <eastl::hash_map<GameCore::Trade::Vertex, Types::HashMap<GameCore::Trade::Vertex, GameCore::Trade::Edge*, VertexToIndex, 51, 0u>, eastl::hash<GameCore::Trade::Vertex>, eastl::equal_to<GameCore::Trade::Vertex>, eastl::allocator, false>::operator[](GameCore::Trade::Vertex const&)@plt>
    0x2bfbd08: mov    r15,rax
    0x2bfbd0b: mov    rsi,rsp
    0x2bfbd0e: mov    rdi,r14
    0x2bfbd11: call   1ef11b0 <Types::HashMap<GameCore::Trade::Vertex, GameCore::Trade::Edge*, VertexToIndex, 51, 0u>::Find(GameCore::Trade::Vertex const&) const@plt>
    0x2bfbd16: lea    rsi,[rsp+0x10]
    0x2bfbd1b: mov    rdi,r15
    0x2bfbd1e: call   1ef11b0 <Types::HashMap<GameCore::Trade::Vertex, GameCore::Trade::Edge*, VertexToIndex, 51, 0u>::Find(GameCore::Trade::Vertex const&) const@plt>
    0x2bfbd23: lea    rdi,[r12+0xb0]
    0x2bfbd2b: call   1eda740 <Types::BlockAllocator<GameCore::Trade::Edge, 4096, Platform::StaticHeapAllocator<51, 0>, 8>::Alloc()@plt>
    0x2bfbd30: mov    rbx,rax
    0x2bfbd33: lea    rsi,[rsp+0x20]
    0x2bfbd38: mov    rdi,rbx
    0x2bfbd3b: call   1e6e9b0 <GameCore::Trade::Edge::Assign(GameCore::Trade::Edge const&)@plt>
    0x2bfbd40: mov    rsi,rsp
    0x2bfbd43: mov    rdi,r14
    0x2bfbd46: mov    rdx,rbx
    0x2bfbd49: call   1f4f6f0 <Types::HashMap<GameCore::Trade::Vertex, GameCore::Trade::Edge*, VertexToIndex, 51, 0u>::Set(GameCore::Trade::Vertex const&, GameCore::Trade::Edge*)@plt>
    0x2bfbd4e: lea    rsi,[rsp+0x10]
    0x2bfbd53: mov    rdi,r15
    0x2bfbd56: mov    rdx,rbx
    0x2bfbd59: call   1f4f6f0 <Types::HashMap<GameCore::Trade::Vertex, GameCore::Trade::Edge*, VertexToIndex, 51, 0u>::Set(GameCore::Trade::Vertex const&, GameCore::Trade::Edge*)@plt>
    0x2bfbd5e: mov    rdi,rbx
    0x2bfbd61: call   1e9a600 <GameCore::Trade::Edge::GetID()@plt>
    0x2bfbd66: add    r12,0xd0
    0x2bfbd6d: mov    rdi,r12
    0x2bfbd70: mov    esi,eax
    0x2bfbd72: mov    rdx,rbx
    0x2bfbd75: call   1e85660 <Types::HashTable<GameCore::Trade::Edge*, 51u, 0u>::Set(unsigned int, GameCore::Trade::Edge*)@plt>
    0x2bfbd7a: mov    rdi,rbx
    0x2bfbd7d: call   1f814d0 <GameCore::Trade::Edge::GetAutoArchive()@plt>
    0x2bfbd82: mov    rbx,rax
    0x2bfbd85: lea    rdi,[rsp+0x20]
    0x2bfbd8a: call   1f8e820 <GameCore::Trade::Edge::~Edge()@plt>
    0x2bfbd8f: mov    rax,rbx
    0x2bfbd92: add    rsp,0x238
    0x2bfbd99: pop    rbx
    0x2bfbd9a: pop    r12
    0x2bfbd9c: pop    r14
    0x2bfbd9e: pop    r15
    0x2bfbda0: ret
    0x2bfbda1: jmp    2bfbda7
    0x2bfbda3: jmp    2bfbda7
    0x2bfbda5: jmp    2bfbda7
    0x2bfbda7: mov    rbx,rax
    0x2bfbdaa: lea    rdi,[rsp+0x20]
    0x2bfbdaf: call   1f8e820 <GameCore::Trade::Edge::~Edge()@plt>
    0x2bfbdb4: mov    rdi,rbx
    0x2bfbdb7: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2bfbc80);
}

// XP2 pending 0x2bfbdc0
bool Graph::DestroyEdge(FAutoArchiveHeader & destroyArchive) {
    /* XP2 assembly
    0x2bfbdc0: push   r14
    0x2bfbdc2: push   rbx
    0x2bfbdc3: push   rax
    0x2bfbdc4: mov    r14,rdi
    0x2bfbdc7: mov    rdi,rsi
    0x2bfbdca: call   1eb8360 <FAutoArchiveHeader::GetID() const@plt>
    0x2bfbdcf: mov    rbx,rsp
    0x2bfbdd2: mov    rdi,rbx
    0x2bfbdd5: mov    rsi,rax
    0x2bfbdd8: call   1f0ade0 <GameCore::Player::ComponentID::ComponentID(unsigned long)@plt>
    0x2bfbddd: mov    rdi,rbx
    0x2bfbde0: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2bfbde5: mov    rdi,r14
    0x2bfbde8: mov    esi,eax
    0x2bfbdea: call   1e91300 <GameCore::Trade::Graph::RemoveEdgeByID(int)@plt>
    0x2bfbdef: add    rsp,0x8
    0x2bfbdf3: pop    rbx
    0x2bfbdf4: pop    r14
    0x2bfbdf6: ret
    */
    ::xp2::unimplemented(0x2bfbdc0);
}

// XP2 pending 0x2bfbec0
void Graph::EdgeVertexesChanged(FAutoVariableBase * desyncedVariableBase) {
    /* XP2 assembly
    0x2bfbec0: push   rbp
    0x2bfbec1: push   r15
    0x2bfbec3: push   r14
    0x2bfbec5: push   r13
    0x2bfbec7: push   r12
    0x2bfbec9: push   rbx
    0x2bfbeca: sub    rsp,0x258
    0x2bfbed1: mov    rbx,rdi
    0x2bfbed4: mov    rax,QWORD PTR [rsi]
    0x2bfbed7: mov    rdi,rsi
    0x2bfbeda: call   QWORD PTR [rax+0x58]
    0x2bfbedd: mov    rdi,rsp
    0x2bfbee0: mov    rsi,rax
    0x2bfbee3: call   1f0ade0 <GameCore::Player::ComponentID::ComponentID(unsigned long)@plt>
    0x2bfbee8: lea    r14,[rbx+0xf8]
    0x2bfbeef: mov    rdi,r14
    0x2bfbef2: call   1ebdc80 <eastl::hashtable<GameCore::Trade::Vertex, eastl::pair<GameCore::Trade::Vertex const, Types::HashMap<GameCore::Trade::Vertex, GameCore::Trade::Edge*, VertexToIndex, 51, 0u> >, eastl::allocator, eastl::use_first<eastl::pair<GameCore::Trade::Vertex const, Types::HashMap<GameCore::Trade::Vertex, GameCore::Trade::Edge*, VertexToIndex, 51, 0u> > >, eastl::equal_to<GameCore::Trade::Vertex>, eastl::hash<GameCore::Trade::Vertex>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::clear()@plt>
    0x2bfbef7: lea    r15,[rbx+0x120]
    0x2bfbefe: mov    rdi,r15
    0x2bfbf01: call   1ebdc80 <eastl::hashtable<GameCore::Trade::Vertex, eastl::pair<GameCore::Trade::Vertex const, Types::HashMap<GameCore::Trade::Vertex, GameCore::Trade::Edge*, VertexToIndex, 51, 0u> >, eastl::allocator, eastl::use_first<eastl::pair<GameCore::Trade::Vertex const, Types::HashMap<GameCore::Trade::Vertex, GameCore::Trade::Edge*, VertexToIndex, 51, 0u> > >, eastl::equal_to<GameCore::Trade::Vertex>, eastl::hash<GameCore::Trade::Vertex>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::clear()@plt>
    0x2bfbf06: add    rbx,0xd0
    0x2bfbf0d: lea    r12,[rsp+0x30]
    0x2bfbf12: mov    rdi,r12
    0x2bfbf15: mov    rsi,rbx
    0x2bfbf18: call   1f5bc80 <Types::HashTable_Base<GameCore::Trade::Edge*>::begin()@plt>
    0x2bfbf1d: lea    r13,[rsp+0x150]
    0x2bfbf25: mov    rdi,r13
    0x2bfbf28: mov    rsi,rbx
    0x2bfbf2b: call   1e0ada0 <Types::HashTable_Base<GameCore::Trade::Edge*>::end()@plt>
    0x2bfbf30: mov    rdi,r12
    0x2bfbf33: mov    rsi,r13
    0x2bfbf36: call   1ed47f0 <Types::HashTableForwardIterator<GameCore::Trade::Edge*>::operator!=(Types::HashTableForwardIterator<GameCore::Trade::Edge*> const&) const@plt>
    0x2bfbf3b: test   al,al
    0x2bfbf3d: je     2bfbfb7
    0x2bfbf3f: lea    r13,[rsp+0x30]
    0x2bfbf44: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2bfbf50: mov    rdi,r13
    0x2bfbf53: call   1effba0 <Types::HashTableForwardIterator<GameCore::Trade::Edge*>::operator*() const@plt>
    0x2bfbf58: mov    rbx,QWORD PTR [rax]
    0x2bfbf5b: lea    rbp,[rbx+0x1e8]
    0x2bfbf62: mov    rdi,r14
    0x2bfbf65: mov    rsi,rbp
    0x2bfbf68: call   1e27e70 <eastl::hash_map<GameCore::Trade::Vertex, Types::HashMap<GameCore::Trade::Vertex, GameCore::Trade::Edge*, VertexToIndex, 51, 0u>, eastl::hash<GameCore::Trade::Vertex>, eastl::equal_to<GameCore::Trade::Vertex>, eastl::allocator, false>::operator[](GameCore::Trade::Vertex const&)@plt>
    0x2bfbf6d: lea    r12,[rbx+0x208]
    0x2bfbf74: mov    rdi,rax
    0x2bfbf77: mov    rsi,r12
    0x2bfbf7a: mov    rdx,rbx
    0x2bfbf7d: call   1f4f6f0 <Types::HashMap<GameCore::Trade::Vertex, GameCore::Trade::Edge*, VertexToIndex, 51, 0u>::Set(GameCore::Trade::Vertex const&, GameCore::Trade::Edge*)@plt>
    0x2bfbf82: mov    rdi,r15
    0x2bfbf85: mov    rsi,r12
    0x2bfbf88: call   1e27e70 <eastl::hash_map<GameCore::Trade::Vertex, Types::HashMap<GameCore::Trade::Vertex, GameCore::Trade::Edge*, VertexToIndex, 51, 0u>, eastl::hash<GameCore::Trade::Vertex>, eastl::equal_to<GameCore::Trade::Vertex>, eastl::allocator, false>::operator[](GameCore::Trade::Vertex const&)@plt>
    0x2bfbf8d: mov    rdi,rax
    0x2bfbf90: mov    rsi,rbp
    0x2bfbf93: mov    rdx,rbx
    0x2bfbf96: call   1f4f6f0 <Types::HashMap<GameCore::Trade::Vertex, GameCore::Trade::Edge*, VertexToIndex, 51, 0u>::Set(GameCore::Trade::Vertex const&, GameCore::Trade::Edge*)@plt>
    0x2bfbf9b: mov    rdi,r13
    0x2bfbf9e: call   1fa99e0 <Types::HashTableForwardIterator<GameCore::Trade::Edge*>::operator++()@plt>
    0x2bfbfa3: mov    rdi,r13
    0x2bfbfa6: lea    rsi,[rsp+0x150]
    0x2bfbfae: call   1ed47f0 <Types::HashTableForwardIterator<GameCore::Trade::Edge*>::operator!=(Types::HashTableForwardIterator<GameCore::Trade::Edge*> const&) const@plt>
    0x2bfbfb3: test   al,al
    0x2bfbfb5: jne    2bfbf50
    0x2bfbfb7: mov    QWORD PTR [rsp+0x8],0x1
    0x2bfbfc0: mov    QWORD PTR [rsp+0x28],0x1
    0x2bfbfc9: lea    rdi,[rsp+0x8]
    0x2bfbfce: lea    rsi,[rsp+0x28]
    0x2bfbfd3: call   1e786c0 <Platform::GetLoggingOptions(unsigned long&, unsigned long&)@plt>
    0x2bfbfd8: cmp    QWORD PTR [rsp+0x8],0x0
    0x2bfbfde: je     2bfc12b
    0x2bfbfe4: call   1f3f790 <Platform::GetSecondsSinceEpoch()@plt>
    0x2bfbfe9: lea    rdi,[rsp+0x10]
    0x2bfbfee: mov    rsi,rax
    0x2bfbff1: call   1e78190 <Platform::LocalTimeFromEpoch(Platform::DateTime*, long)@plt>
    0x2bfbff6: mov    rdi,rsp
    0x2bfbff9: call   1ef35d0 <GameCore::Player::ComponentID::GetBits() const@plt>
    0x2bfbffe: mov    rcx,rax
    0x2bfc001: lea    rdi,[rip+0x372fab]        # 2f6efb3 <typeinfo name for GameCore::Trade::PathfinderCachingJob+0x123>
    0x2bfc008: xor    eax,eax
    0x2bfc00a: mov    rsi,rcx
    0x2bfc00d: call   1e4df20 <Platform::vscprintf_dargs(char const*, ...)@plt>
    0x2bfc012: mov    r15d,eax
    0x2bfc015: mov    ecx,DWORD PTR [rsp+0x10]
    0x2bfc019: mov    r8d,DWORD PTR [rsp+0x14]
    0x2bfc01e: mov    r9d,DWORD PTR [rsp+0x18]
    0x2bfc023: mov    r10d,DWORD PTR [rsp+0x1c]
    0x2bfc028: mov    ebx,DWORD PTR [rsp+0x20]
    0x2bfc02c: mov    ebp,DWORD PTR [rsp+0x24]
    0x2bfc030: sub    rsp,0x8
    0x2bfc034: lea    rdx,[rip+0x200cf7]        # 2dfcd32 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x562>
    0x2bfc03b: lea    rdi,[rsp+0x38]
    0x2bfc040: mov    esi,0x17
    0x2bfc045: mov    eax,0x0
    0x2bfc04a: push   rbp
    0x2bfc04b: push   rbx
    0x2bfc04c: push   r10
    0x2bfc04e: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x2bfc053: add    rsp,0x20
    0x2bfc057: mov    ebx,eax
    0x2bfc059: add    r15d,ebx
    0x2bfc05c: cmp    r15d,0x118
    0x2bfc063: jb     2bfc15f
    0x2bfc069: lea    ebx,[r15+0x1]
    0x2bfc06d: lea    rbp,[rip+0x372f6f]        # 2f6efe3 <typeinfo name for GameCore::Trade::PathfinderCachingJob+0x153>
    0x2bfc074: mov    edx,0x3e3
    0x2bfc079: mov    ecx,0x3
    0x2bfc07e: xor    r8d,r8d
    0x2bfc081: mov    rdi,rbx
    0x2bfc084: mov    rsi,rbp
    0x2bfc087: call   1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    0x2bfc08c: mov    r14,rax
    0x2bfc08f: mov    edx,0x3e3
    0x2bfc094: mov    ecx,0x3
    0x2bfc099: xor    r8d,r8d
    0x2bfc09c: mov    rdi,rbx
    0x2bfc09f: mov    rsi,rbp
    0x2bfc0a2: call   1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    0x2bfc0a7: mov    r12,rax
    0x2bfc0aa: xor    esi,esi
    0x2bfc0ac: mov    rdi,r14
    0x2bfc0af: mov    rdx,rbx
    0x2bfc0b2: call   1fa8b40 <Platform::memset(void*, int, unsigned long)@plt>
    0x2bfc0b7: xor    esi,esi
    0x2bfc0b9: mov    rdi,r12
    0x2bfc0bc: mov    rdx,rbx
    0x2bfc0bf: call   1fa8b40 <Platform::memset(void*, int, unsigned long)@plt>
    0x2bfc0c4: mov    ebx,r15d
    0x2bfc0c7: mov    rdi,rsp
    0x2bfc0ca: call   1ef35d0 <GameCore::Player::ComponentID::GetBits() const@plt>
    0x2bfc0cf: mov    rcx,rax
    0x2bfc0d2: lea    rdx,[rip+0x372eda]        # 2f6efb3 <typeinfo name for GameCore::Trade::PathfinderCachingJob+0x123>
    0x2bfc0d9: xor    eax,eax
    0x2bfc0db: mov    rdi,r14
    0x2bfc0de: mov    rsi,rbx
    0x2bfc0e1: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x2bfc0e6: lea    rsi,[rsp+0x30]
    0x2bfc0eb: mov    rdi,r12
    0x2bfc0ee: mov    rdx,rbx
    0x2bfc0f1: call   1fab100 <Platform::strncat(char*, char const*, unsigned long)@plt>
    0x2bfc0f6: mov    rdi,r12
    0x2bfc0f9: mov    rsi,r14
    0x2bfc0fc: mov    rdx,rbx
    0x2bfc0ff: call   1fab100 <Platform::strncat(char*, char const*, unsigned long)@plt>
    0x2bfc104: lea    rdi,[rip+0x200ce1]        # 2dfcdec <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x61c>
    0x2bfc10b: mov    rsi,r12
    0x2bfc10e: mov    edx,r15d
    0x2bfc111: call   1f33250 <Platform::LogEvent(wchar_t const*, char const*, unsigned int)@plt>
    0x2bfc116: mov    rdi,r14
    0x2bfc119: call   1ecaec0 <Platform::Free(void*)@plt>
    0x2bfc11e: mov    rdi,r12
    0x2bfc121: call   1ecaec0 <Platform::Free(void*)@plt>
    0x2bfc126: jmp    2bfc1b1
    0x2bfc12b: mov    rdi,rsp
    0x2bfc12e: call   1ef35d0 <GameCore::Player::ComponentID::GetBits() const@plt>
    0x2bfc133: mov    rcx,rax
    0x2bfc136: lea    rdx,[rip+0x372e76]        # 2f6efb3 <typeinfo name for GameCore::Trade::PathfinderCachingJob+0x123>
    0x2bfc13d: lea    rbx,[rsp+0x30]
    0x2bfc142: mov    esi,0x117
    0x2bfc147: xor    eax,eax
    0x2bfc149: mov    rdi,rbx
    0x2bfc14c: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x2bfc151: lea    rdi,[rip+0x200c94]        # 2dfcdec <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x61c>
    0x2bfc158: mov    rsi,rbx
    0x2bfc15b: mov    edx,eax
    0x2bfc15d: jmp    2bfc1ac
    0x2bfc15f: mov    rdi,rsp
    0x2bfc162: call   1ef35d0 <GameCore::Player::ComponentID::GetBits() const@plt>
    0x2bfc167: mov    rcx,rax
    0x2bfc16a: lea    rdx,[rip+0x372e42]        # 2f6efb3 <typeinfo name for GameCore::Trade::PathfinderCachingJob+0x123>
    0x2bfc171: lea    rbp,[rsp+0x150]
    0x2bfc179: mov    esi,0x100
    0x2bfc17e: xor    eax,eax
    0x2bfc180: mov    rdi,rbp
    0x2bfc183: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x2bfc188: mov    edx,0x117
    0x2bfc18d: sub    edx,ebx
    0x2bfc18f: lea    rbx,[rsp+0x30]
    0x2bfc194: mov    rdi,rbx
    0x2bfc197: mov    rsi,rbp
    0x2bfc19a: call   1fab100 <Platform::strncat(char*, char const*, unsigned long)@plt>
    0x2bfc19f: lea    rdi,[rip+0x200c46]        # 2dfcdec <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x61c>
    0x2bfc1a6: mov    rsi,rbx
    0x2bfc1a9: mov    edx,r15d
    0x2bfc1ac: call   1f33250 <Platform::LogEvent(wchar_t const*, char const*, unsigned int)@plt>
    0x2bfc1b1: add    rsp,0x258
    0x2bfc1b8: pop    rbx
    0x2bfc1b9: pop    r12
    0x2bfc1bb: pop    r13
    0x2bfc1bd: pop    r14
    0x2bfc1bf: pop    r15
    0x2bfc1c1: pop    rbp
    0x2bfc1c2: ret
    */
    ::xp2::unimplemented(0x2bfbec0);
}

// XP2 pending 0x2c05290
GameCore::Trade::Manager * Manager::CreateComponent() {
    /* XP2 assembly
    0x2c05290: push   rbp
    0x2c05291: push   r14
    0x2c05293: push   rbx
    0x2c05294: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2c05299: mov    ebp,eax
    0x2c0529b: lea    rdx,[rip+0x36abb7]        # 2f6fe59 <typeinfo name for GameCore::Trade::Manager::CalculateOriginYieldsFromModifiers(GameCore::Player::CityID, GameCore::Player::CityID, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes, bool, GameCore::YieldTypes)::$_6+0xa9>
    0x2c052a2: mov    edi,0x280
    0x2c052a7: mov    ecx,0x61
    0x2c052ac: mov    r8d,0x33
    0x2c052b2: xor    r9d,r9d
    0x2c052b5: mov    esi,ebp
    0x2c052b7: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2c052bc: mov    rbx,rax
    0x2c052bf: mov    rdi,rbx
    0x2c052c2: call   1e97b00 <GameCore::Trade::Manager::Manager()@plt>
    0x2c052c7: mov    rax,rbx
    0x2c052ca: pop    rbx
    0x2c052cb: pop    r14
    0x2c052cd: pop    rbp
    0x2c052ce: ret
    0x2c052cf: mov    r14,rax
    0x2c052d2: lea    rdx,[rip+0x36ab80]        # 2f6fe59 <typeinfo name for GameCore::Trade::Manager::CalculateOriginYieldsFromModifiers(GameCore::Player::CityID, GameCore::Player::CityID, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes, bool, GameCore::YieldTypes)::$_6+0xa9>
    0x2c052d9: mov    ecx,0x61
    0x2c052de: mov    r8d,0x33
    0x2c052e4: xor    r9d,r9d
    0x2c052e7: mov    rdi,rbx
    0x2c052ea: mov    esi,ebp
    0x2c052ec: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2c052f1: mov    rdi,r14
    0x2c052f4: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2c05290);
}

// XP2 pending 0x2c05570
void Manager::Destruct() {
    /* XP2 assembly
    0x2c05570: push   rbx
    0x2c05571: mov    rbx,rdi
    0x2c05574: call   1f36250 <GameCore::Trade::Manager::~Manager()@plt>
    0x2c05579: mov    rdi,rbx
    0x2c0557c: pop    rbx
    0x2c0557d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2c05570);
}

// XP2 pending 0x2c055e0
void Manager::InitializeLogging() const {
    /* XP2 assembly
    0x2c055e0: push   r15
    0x2c055e2: push   r14
    0x2c055e4: push   rbx
    0x2c055e5: sub    rsp,0x10
    0x2c055e9: lea    rsi,[rip+0x36aa10]        # 2f70000 <typeinfo name for GameCore::Trade::Manager::CalculateOriginYieldsFromModifiers(GameCore::Player::CityID, GameCore::Player::CityID, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes, bool, GameCore::YieldTypes)::$_6+0x250>
    0x2c055f0: lea    r14,[rsp+0x8]
    0x2c055f5: mov    rdi,r14
    0x2c055f8: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c055fd: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2c05602: mov    rbx,rax
    0x2c05605: mov    rax,QWORD PTR [rbx]
    0x2c05608: mov    r15,QWORD PTR [rax+0x40]
    0x2c0560c: mov    rdi,r14
    0x2c0560f: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2c05614: lea    rdx,[rip+0x36aac1]        # 2f700dc <typeinfo name for GameCore::Trade::Manager::CalculateOriginYieldsFromModifiers(GameCore::Player::CityID, GameCore::Player::CityID, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes, bool, GameCore::YieldTypes)::$_6+0x32c>
    0x2c0561b: mov    esi,0x8fb4f0c7
    0x2c05620: xor    ecx,ecx
    0x2c05622: mov    rdi,rbx
    0x2c05625: mov    r8,rax
    0x2c05628: call   r15
    0x2c0562b: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2c05630: mov    rcx,QWORD PTR [rax]
    0x2c05633: mov    esi,0x8fb4f0c7
    0x2c05638: mov    edx,0x1
    0x2c0563d: mov    rdi,rax
    0x2c05640: call   QWORD PTR [rcx+0x28]
    0x2c05643: lea    rdi,[rsp+0x8]
    0x2c05648: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c0564d: add    rsp,0x10
    0x2c05651: pop    rbx
    0x2c05652: pop    r14
    0x2c05654: pop    r15
    0x2c05656: ret
    0x2c05657: mov    rbx,rax
    0x2c0565a: lea    rdi,[rsp+0x8]
    0x2c0565f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c05664: mov    rdi,rbx
    0x2c05667: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2c055e0);
}

// XP2 pending 0x2c06420
void Manager::LogRouteStarted(GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, const GameCore::Trade::Route & route) const {
    /* XP2 assembly
    0x2c06420: push   r14
    0x2c06422: push   rbx
    0x2c06423: sub    rsp,0x18
    0x2c06427: mov    r14,rcx
    0x2c0642a: mov    rbx,rdx
    0x2c0642d: lea    rdi,[rsp+0x10]
    0x2c06432: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2c06437: lea    rdi,[rsp+0x8]
    0x2c0643c: mov    rsi,rbx
    0x2c0643f: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2c06444: mov    rbx,rsp
    0x2c06447: mov    rdi,rbx
    0x2c0644a: mov    rsi,r14
    0x2c0644d: call   1f9acf0 <GameCore::Trade::Route::toLogString() const@plt>
    0x2c06452: mov    rdi,rbx
    0x2c06455: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2c0645a: lea    rsi,[rip+0x369bec]        # 2f7004d <typeinfo name for GameCore::Trade::Manager::CalculateOriginYieldsFromModifiers(GameCore::Player::CityID, GameCore::Player::CityID, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes, bool, GameCore::YieldTypes)::$_6+0x29d>
    0x2c06461: lea    rdx,[rsp+0x10]
    0x2c06466: lea    rcx,[rsp+0x8]
    0x2c0646b: mov    r8,rax
    0x2c0646e: call   1e54b80 <GameCore::Trade::Manager::LogEvent(char const*, GameCore::Player::CityID, GameCore::Player::CityID, char const*) const@plt>
    0x2c06473: mov    rdi,rsp
    0x2c06476: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c0647b: add    rsp,0x18
    0x2c0647f: pop    rbx
    0x2c06480: pop    r14
    0x2c06482: ret
    0x2c06483: mov    rbx,rax
    0x2c06486: mov    rdi,rsp
    0x2c06489: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c0648e: mov    rdi,rbx
    0x2c06491: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2c06420);
}

// XP2 pending 0x2c0bf20
FAutoArchive * Manager::CreateEdge(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData) {
    /* XP2 assembly
    0x2c0bf20: push   r14
    0x2c0bf22: push   rbx
    0x2c0bf23: push   rax
    0x2c0bf24: mov    r14,rsi
    0x2c0bf27: mov    rbx,rdi
    0x2c0bf2a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2c0bf2f: call   1fa2840 <GameCore::Trade::Manager::Edit()@plt>
    0x2c0bf34: lea    rdi,[rax+0xc8]
    0x2c0bf3b: mov    rsi,rbx
    0x2c0bf3e: mov    rdx,r14
    0x2c0bf41: add    rsp,0x8
    0x2c0bf45: pop    rbx
    0x2c0bf46: pop    r14
    0x2c0bf48: jmp    1e620f0 <GameCore::Trade::Graph::CreateEdge(FAutoArchiveHeader&, Serialization::IStream&)@plt>
    */
    ::xp2::unimplemented(0x2c0bf20);
}

// XP2 pending 0x2c0bf50
bool Manager::DestroyEdge(FAutoArchiveHeader & destroyArchive) {
    /* XP2 assembly
    0x2c0bf50: push   rbx
    0x2c0bf51: mov    rbx,rdi
    0x2c0bf54: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2c0bf59: call   1fa2840 <GameCore::Trade::Manager::Edit()@plt>
    0x2c0bf5e: lea    rdi,[rax+0xc8]
    0x2c0bf65: mov    rsi,rbx
    0x2c0bf68: pop    rbx
    0x2c0bf69: jmp    1ec27a0 <GameCore::Trade::Graph::DestroyEdge(FAutoArchiveHeader&)@plt>
    */
    ::xp2::unimplemented(0x2c0bf50);
}

// XP2 pending 0x2c0bf70
void Manager::EdgeVertexesChanged(FAutoVariableBase * desyncedVariableBase) {
    /* XP2 assembly
    0x2c0bf70: push   rbx
    0x2c0bf71: mov    rbx,rdi
    0x2c0bf74: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2c0bf79: call   1fa2840 <GameCore::Trade::Manager::Edit()@plt>
    0x2c0bf7e: lea    rdi,[rax+0xc8]
    0x2c0bf85: mov    rsi,rbx
    0x2c0bf88: pop    rbx
    0x2c0bf89: jmp    1e3cf30 <GameCore::Trade::Graph::EdgeVertexesChanged(FAutoVariableBase*)@plt>
    */
    ::xp2::unimplemented(0x2c0bf70);
}

// XP2 pending 0x2c0bf90
void Manager::LogRouteEnded(GameCore::Trade::RouteEndedReason reason, GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, const GameCore::Trade::Route & route) const {
    /* XP2 assembly
    0x2c0bf90: push   r15
    0x2c0bf92: push   r14
    0x2c0bf94: push   r12
    0x2c0bf96: push   rbx
    0x2c0bf97: sub    rsp,0x28
    0x2c0bf9b: mov    r14,r8
    0x2c0bf9e: mov    r15,rcx
    0x2c0bfa1: mov    r12,rdx
    0x2c0bfa4: mov    ebx,esi
    0x2c0bfa6: lea    rsi,[rip+0x1f0da5]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c0bfad: mov    rdi,rsp
    0x2c0bfb0: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c0bfb5: cmp    ebx,0x7
    0x2c0bfb8: ja     2c0bfe0
    0x2c0bfba: mov    eax,ebx
    0x2c0bfbc: lea    rcx,[rip+0x36335d]        # 2f6f320 <typeinfo name for FAutoVariable<int, GameCore::Trade::Graph>+0x30>
    0x2c0bfc3: movsxd rax,DWORD PTR [rcx+rax*4]
    0x2c0bfc7: add    rax,rcx
    0x2c0bfca: jmp    rax
    0x2c0bfcc: lea    rsi,[rip+0x36fbab]        # 2f7bb7e <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x30e>
    0x2c0bfd3: mov    rdi,rsp
    0x2c0bfd6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c0bfdb: jmp    2c0c066
    0x2c0bfe0: lea    rsi,[rip+0x302b9a]        # 2f0eb81 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x291>
    0x2c0bfe7: mov    rdi,rsp
    0x2c0bfea: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c0bfef: jmp    2c0c066
    0x2c0bff1: lea    rsi,[rip+0x364063]        # 2f7005b <typeinfo name for GameCore::Trade::Manager::CalculateOriginYieldsFromModifiers(GameCore::Player::CityID, GameCore::Player::CityID, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes, bool, GameCore::YieldTypes)::$_6+0x2ab>
    0x2c0bff8: mov    rdi,rsp
    0x2c0bffb: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c0c000: jmp    2c0c066
    0x2c0c002: lea    rsi,[rip+0x36d4b9]        # 2f794c2 <Serialization::CurrentVersion+0x2b2>
    0x2c0c009: mov    rdi,rsp
    0x2c0c00c: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c0c011: jmp    2c0c066
    0x2c0c013: lea    rsi,[rip+0x36404a]        # 2f70064 <typeinfo name for GameCore::Trade::Manager::CalculateOriginYieldsFromModifiers(GameCore::Player::CityID, GameCore::Player::CityID, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes, bool, GameCore::YieldTypes)::$_6+0x2b4>
    0x2c0c01a: mov    rdi,rsp
    0x2c0c01d: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c0c022: jmp    2c0c066
    0x2c0c024: lea    rsi,[rip+0x364048]        # 2f70073 <typeinfo name for GameCore::Trade::Manager::CalculateOriginYieldsFromModifiers(GameCore::Player::CityID, GameCore::Player::CityID, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes, bool, GameCore::YieldTypes)::$_6+0x2c3>
    0x2c0c02b: mov    rdi,rsp
    0x2c0c02e: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c0c033: jmp    2c0c066
    0x2c0c035: lea    rsi,[rip+0x20abe0]        # 2e16c1c <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x1ac>
    0x2c0c03c: mov    rdi,rsp
    0x2c0c03f: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c0c044: jmp    2c0c066
    0x2c0c046: lea    rsi,[rip+0x364035]        # 2f70082 <typeinfo name for GameCore::Trade::Manager::CalculateOriginYieldsFromModifiers(GameCore::Player::CityID, GameCore::Player::CityID, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes, bool, GameCore::YieldTypes)::$_6+0x2d2>
    0x2c0c04d: mov    rdi,rsp
    0x2c0c050: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c0c055: jmp    2c0c066
    0x2c0c057: lea    rsi,[rip+0x364031]        # 2f7008f <typeinfo name for GameCore::Trade::Manager::CalculateOriginYieldsFromModifiers(GameCore::Player::CityID, GameCore::Player::CityID, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes, bool, GameCore::YieldTypes)::$_6+0x2df>
    0x2c0c05e: mov    rdi,rsp
    0x2c0c061: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c0c066: lea    rsi,[rip+0x1f0ce5]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c0c06d: lea    rdi,[rsp+0x8]
    0x2c0c072: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c0c077: mov    rdi,rsp
    0x2c0c07a: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2c0c07f: mov    rcx,rax
    0x2c0c082: lea    rsi,[rip+0x364019]        # 2f700a2 <typeinfo name for GameCore::Trade::Manager::CalculateOriginYieldsFromModifiers(GameCore::Player::CityID, GameCore::Player::CityID, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes, bool, GameCore::YieldTypes)::$_6+0x2f2>
    0x2c0c089: lea    rdi,[rsp+0x8]
    0x2c0c08e: xor    eax,eax
    0x2c0c090: mov    rdx,rcx
    0x2c0c093: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2c0c098: lea    rdi,[rsp+0x8]
    0x2c0c09d: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2c0c0a2: mov    rbx,rax
    0x2c0c0a5: lea    rdi,[rsp+0x20]
    0x2c0c0aa: mov    rsi,r12
    0x2c0c0ad: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2c0c0b2: lea    rdi,[rsp+0x18]
    0x2c0c0b7: mov    rsi,r15
    0x2c0c0ba: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2c0c0bf: lea    rdi,[rsp+0x10]
    0x2c0c0c4: mov    rsi,r14
    0x2c0c0c7: call   1f9acf0 <GameCore::Trade::Route::toLogString() const@plt>
    0x2c0c0cc: lea    rdi,[rsp+0x10]
    0x2c0c0d1: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2c0c0d6: lea    rdx,[rsp+0x20]
    0x2c0c0db: lea    rcx,[rsp+0x18]
    0x2c0c0e0: mov    rsi,rbx
    0x2c0c0e3: mov    r8,rax
    0x2c0c0e6: call   1e54b80 <GameCore::Trade::Manager::LogEvent(char const*, GameCore::Player::CityID, GameCore::Player::CityID, char const*) const@plt>
    0x2c0c0eb: lea    rdi,[rsp+0x10]
    0x2c0c0f0: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c0c0f5: lea    rdi,[rsp+0x8]
    0x2c0c0fa: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c0c0ff: mov    rdi,rsp
    0x2c0c102: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c0c107: add    rsp,0x28
    0x2c0c10b: pop    rbx
    0x2c0c10c: pop    r12
    0x2c0c10e: pop    r14
    0x2c0c110: pop    r15
    0x2c0c112: ret
    0x2c0c113: jmp    2c0c12e
    0x2c0c115: mov    rbx,rax
    0x2c0c118: jmp    2c0c13b
    0x2c0c11a: mov    rbx,rax
    0x2c0c11d: jmp    2c0c13b
    0x2c0c11f: mov    rbx,rax
    0x2c0c122: lea    rdi,[rsp+0x10]
    0x2c0c127: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c0c12c: jmp    2c0c131
    0x2c0c12e: mov    rbx,rax
    0x2c0c131: lea    rdi,[rsp+0x8]
    0x2c0c136: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c0c13b: mov    rdi,rsp
    0x2c0c13e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c0c143: mov    rdi,rbx
    0x2c0c146: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2c0bf90);
}

// XP2 pending 0x2c0c740
void Manager::LogEvent(const char * sEvent, GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, const char * sOtherInfo) const {
    /* XP2 assembly
    0x2c0c740: push   rbp
    0x2c0c741: push   r15
    0x2c0c743: push   r14
    0x2c0c745: push   r13
    0x2c0c747: push   r12
    0x2c0c749: push   rbx
    0x2c0c74a: sub    rsp,0x18
    0x2c0c74e: mov    r14,r8
    0x2c0c751: mov    r13,rcx
    0x2c0c754: mov    rbp,rdx
    0x2c0c757: mov    r15,rsi
    0x2c0c75a: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2c0c75f: mov    rcx,QWORD PTR [rax]
    0x2c0c762: mov    esi,0x8fb4f0c7
    0x2c0c767: mov    rdi,rax
    0x2c0c76a: call   QWORD PTR [rcx+0x48]
    0x2c0c76d: mov    rbx,rax
    0x2c0c770: test   rbx,rbx
    0x2c0c773: je     2c0c863
    0x2c0c779: mov    rax,QWORD PTR [rbx]
    0x2c0c77c: mov    rdi,rbx
    0x2c0c77f: call   QWORD PTR [rax+0x38]
    0x2c0c782: test   al,al
    0x2c0c784: je     2c0c863
    0x2c0c78a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2c0c78f: mov    rdi,rax
    0x2c0c792: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2c0c797: mov    DWORD PTR [rsp+0x14],eax
    0x2c0c79b: mov    rdi,rbp
    0x2c0c79e: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2c0c7a3: mov    r12,rax
    0x2c0c7a6: mov    rdi,r13
    0x2c0c7a9: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2c0c7ae: mov    rbp,rax
    0x2c0c7b1: lea    rsi,[rip+0x1f059a]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c0c7b8: lea    rdi,[rsp+0x8]
    0x2c0c7bd: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c0c7c2: test   r12,r12
    0x2c0c7c5: je     2c0c7e8
    0x2c0c7c7: mov    rax,QWORD PTR [r12]
    0x2c0c7cb: mov    rdi,r12
    0x2c0c7ce: call   QWORD PTR [rax+0x30]
    0x2c0c7d1: mov    r13,rax
    0x2c0c7d4: test   rbp,rbp
    0x2c0c7d7: je     2c0c7f4
    0x2c0c7d9: mov    rax,QWORD PTR [rbp+0x0]
    0x2c0c7dd: mov    rdi,rbp
    0x2c0c7e0: call   QWORD PTR [rax+0x30]
    0x2c0c7e3: mov    r9,rax
    0x2c0c7e6: jmp    2c0c7fb
    0x2c0c7e8: lea    r13,[rip+0x3638c4]        # 2f700b3 <typeinfo name for GameCore::Trade::Manager::CalculateOriginYieldsFromModifiers(GameCore::Player::CityID, GameCore::Player::CityID, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes, bool, GameCore::YieldTypes)::$_6+0x303>
    0x2c0c7ef: test   rbp,rbp
    0x2c0c7f2: jne    2c0c7d9
    0x2c0c7f4: lea    r9,[rip+0x3638cc]        # 2f700c7 <typeinfo name for GameCore::Trade::Manager::CalculateOriginYieldsFromModifiers(GameCore::Player::CityID, GameCore::Player::CityID, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes, bool, GameCore::YieldTypes)::$_6+0x317>
    0x2c0c7fb: lea    rsi,[rip+0x22304d]        # 2e2f84f <typeinfo name for GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x1bf>
    0x2c0c802: lea    rdi,[rsp+0x8]
    0x2c0c807: xor    eax,eax
    0x2c0c809: mov    edx,DWORD PTR [rsp+0x14]
    0x2c0c80d: mov    rcx,r15
    0x2c0c810: mov    r8,r13
    0x2c0c813: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2c0c818: test   r14,r14
    0x2c0c81b: je     2c0c83b
    0x2c0c81d: lea    rsi,[rip+0x1f7929]        # 2e0414d <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x5ad>
    0x2c0c824: lea    rdi,[rsp+0x8]
    0x2c0c829: call   1e9bda0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Append(char const*)@plt>
    0x2c0c82e: lea    rdi,[rsp+0x8]
    0x2c0c833: mov    rsi,r14
    0x2c0c836: call   1e9bda0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Append(char const*)@plt>
    0x2c0c83b: mov    rax,QWORD PTR [rbx]
    0x2c0c83e: mov    rbp,QWORD PTR [rax+0x10]
    0x2c0c842: lea    rdi,[rsp+0x8]
    0x2c0c847: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2c0c84c: mov    rcx,rax
    0x2c0c84f: xor    eax,eax
    0x2c0c851: mov    rdi,rbx
    0x2c0c854: mov    rsi,rcx
    0x2c0c857: call   rbp
    0x2c0c859: lea    rdi,[rsp+0x8]
    0x2c0c85e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c0c863: add    rsp,0x18
    0x2c0c867: pop    rbx
    0x2c0c868: pop    r12
    0x2c0c86a: pop    r13
    0x2c0c86c: pop    r14
    0x2c0c86e: pop    r15
    0x2c0c870: pop    rbp
    0x2c0c871: ret
    0x2c0c872: mov    rbx,rax
    0x2c0c875: lea    rdi,[rsp+0x8]
    0x2c0c87a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c0c87f: mov    rdi,rbx
    0x2c0c882: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2c0c740);
}

// XP2 pending 0x2c0d710
void PathTransportationFeatures::Construct() {
    /* XP2 assembly
    0x2c0d710: xorps  xmm0,xmm0
    0x2c0d713: movups XMMWORD PTR [rdi],xmm0
    0x2c0d716: mov    QWORD PTR [rdi+0x10],0x0
    0x2c0d71e: ret
    */
    ::xp2::unimplemented(0x2c0d710);
}

// XP2 pending 0x2c117a0
void Route::Destruct() {
    /* XP2 assembly
    0x2c117a0: push   rbx
    0x2c117a1: mov    rbx,rdi
    0x2c117a4: lea    rdi,[rbx+0x48]
    0x2c117a8: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x2c117ad: add    rbx,0x28
    0x2c117b1: mov    rdi,rbx
    0x2c117b4: pop    rbx
    0x2c117b5: jmp    1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    */
    ::xp2::unimplemented(0x2c117a0);
}

// XP2 pending 0x2c11a50
AutoVariableString Route::toString() const {
    /* XP2 assembly
    0x2c11a50: push   rbp
    0x2c11a51: push   r15
    0x2c11a53: push   r14
    0x2c11a55: push   r13
    0x2c11a57: push   r12
    0x2c11a59: push   rbx
    0x2c11a5a: sub    rsp,0x28
    0x2c11a5e: mov    rbp,rsi
    0x2c11a61: mov    r15,rdi
    0x2c11a64: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2c11a69: mov    esi,0x100
    0x2c11a6e: mov    rdi,r15
    0x2c11a71: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2c11a76: mov    eax,DWORD PTR [rbp+0x0]
    0x2c11a79: mov    DWORD PTR [rsp+0x14],eax
    0x2c11a7d: mov    eax,DWORD PTR [rbp+0x4]
    0x2c11a80: mov    DWORD PTR [rsp+0x10],eax
    0x2c11a84: lea    rbx,[rbp+0x8]
    0x2c11a88: mov    rdi,rbx
    0x2c11a8b: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2c11a90: mov    DWORD PTR [rsp+0xc],eax
    0x2c11a94: mov    rdi,rbx
    0x2c11a97: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2c11a9c: mov    r14d,eax
    0x2c11a9f: mov    eax,DWORD PTR [rbp+0x20]
    0x2c11aa2: mov    QWORD PTR [rsp+0x20],rax
    0x2c11aa7: mov    eax,DWORD PTR [rbp+0x24]
    0x2c11aaa: mov    QWORD PTR [rsp+0x18],rax
    0x2c11aaf: lea    rbx,[rbp+0x10]
    0x2c11ab3: mov    rdi,rbx
    0x2c11ab6: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2c11abb: mov    r13d,eax
    0x2c11abe: mov    rdi,rbx
    0x2c11ac1: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2c11ac6: mov    ebx,eax
    0x2c11ac8: add    rbp,0x18
    0x2c11acc: mov    rdi,rbp
    0x2c11acf: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2c11ad4: mov    r12d,eax
    0x2c11ad7: mov    rdi,rbp
    0x2c11ada: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2c11adf: mov    ebp,eax
    0x2c11ae1: lea    rsi,[rip+0x35ec48]        # 2f70730 <Serialization::CurrentVersion+0x4>
    0x2c11ae8: mov    eax,0x0
    0x2c11aed: mov    rdi,r15
    0x2c11af0: mov    edx,DWORD PTR [rsp+0x14]
    0x2c11af4: mov    ecx,DWORD PTR [rsp+0x10]
    0x2c11af8: mov    r8d,DWORD PTR [rsp+0xc]
    0x2c11afd: mov    r9d,r14d
    0x2c11b00: push   rbp
    0x2c11b01: push   r12
    0x2c11b03: push   rbx
    0x2c11b04: push   r13
    0x2c11b06: push   QWORD PTR [rsp+0x38]
    0x2c11b0a: push   QWORD PTR [rsp+0x48]
    0x2c11b0e: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2c11b13: add    rsp,0x30
    0x2c11b17: mov    rax,r15
    0x2c11b1a: add    rsp,0x28
    0x2c11b1e: pop    rbx
    0x2c11b1f: pop    r12
    0x2c11b21: pop    r13
    0x2c11b23: pop    r14
    0x2c11b25: pop    r15
    0x2c11b27: pop    rbp
    0x2c11b28: ret
    0x2c11b29: mov    rbx,rax
    0x2c11b2c: mov    rdi,r15
    0x2c11b2f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2c11b34: mov    rdi,rbx
    0x2c11b37: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2c11a50);
}

// XP2 pending 0x2c11b40
String::Basic Route::toLogString() const {
    /* XP2 assembly
    0x2c11b40: push   rbp
    0x2c11b41: push   r15
    0x2c11b43: push   r14
    0x2c11b45: push   r13
    0x2c11b47: push   r12
    0x2c11b49: push   rbx
    0x2c11b4a: sub    rsp,0x18
    0x2c11b4e: mov    r15,rsi
    0x2c11b51: mov    r14,rdi
    0x2c11b54: lea    rbx,[rip+0x1eb1f7]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c11b5b: mov    rsi,rbx
    0x2c11b5e: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c11b63: lea    rdi,[rsp+0x8]
    0x2c11b68: mov    rsi,rbx
    0x2c11b6b: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c11b70: mov    edx,DWORD PTR [r15+0x20]
    0x2c11b74: mov    ecx,DWORD PTR [r15+0x24]
    0x2c11b78: lea    rsi,[rip+0x35eca6]        # 2f70825 <Serialization::CurrentVersion+0xf9>
    0x2c11b7f: xor    eax,eax
    0x2c11b81: mov    rdi,r14
    0x2c11b84: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2c11b89: lea    rsi,[rip+0x35eca7]        # 2f70837 <Serialization::CurrentVersion+0x10b>
    0x2c11b90: mov    rdi,r14
    0x2c11b93: call   1e9bda0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Append(char const*)@plt>
    0x2c11b98: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x2c11b9d: mov    rdi,rax
    0x2c11ba0: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x2c11ba5: mov    r12d,eax
    0x2c11ba8: test   r12d,r12d
    0x2c11bab: je     2c11bfd
    0x2c11bad: xor    ebx,ebx
    0x2c11baf: lea    rbp,[rsp+0x10]
    0x2c11bb4: lea    r13,[rsp+0x8]
    0x2c11bb9: nop    DWORD PTR [rax+0x0]
    0x2c11bc0: mov    rdi,rbp
    0x2c11bc3: mov    rsi,r15
    0x2c11bc6: mov    edx,ebx
    0x2c11bc8: call   1f6c3b0 <GameCore::Trade::Route::GetOriginYieldAmount(GameCore::YieldTypes) const@plt>
    0x2c11bcd: mov    rdi,rbp
    0x2c11bd0: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2c11bd5: cvtss2sd xmm0,xmm0
    0x2c11bd9: mov    al,0x1
    0x2c11bdb: mov    rdi,r13
    0x2c11bde: lea    rsi,[rip+0x223608]        # 2e351ed <typeinfo name for GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))::{lambda(GameCore::Player::Instance const&, int, char const*)#1}+0x1cd>
    0x2c11be5: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2c11bea: mov    rdi,r14
    0x2c11bed: mov    rsi,r13
    0x2c11bf0: call   1eb3bd0 <void String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Append<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2c11bf5: add    ebx,0x1
    0x2c11bf8: cmp    ebx,r12d
    0x2c11bfb: jb     2c11bc0
    0x2c11bfd: lea    rsi,[rip+0x35ec42]        # 2f70846 <Serialization::CurrentVersion+0x11a>
    0x2c11c04: mov    rdi,r14
    0x2c11c07: call   1e9bda0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Append(char const*)@plt>
    0x2c11c0c: test   r12d,r12d
    0x2c11c0f: je     2c11c5d
    0x2c11c11: xor    ebx,ebx
    0x2c11c13: lea    rbp,[rsp+0x10]
    0x2c11c18: lea    r13,[rsp+0x8]
    0x2c11c1d: nop    DWORD PTR [rax]
    0x2c11c20: mov    rdi,rbp
    0x2c11c23: mov    rsi,r15
    0x2c11c26: mov    edx,ebx
    0x2c11c28: call   1e61cd0 <GameCore::Trade::Route::GetDestinationYieldAmount(GameCore::YieldTypes) const@plt>
    0x2c11c2d: mov    rdi,rbp
    0x2c11c30: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2c11c35: cvtss2sd xmm0,xmm0
    0x2c11c39: mov    al,0x1
    0x2c11c3b: mov    rdi,r13
    0x2c11c3e: lea    rsi,[rip+0x2235a8]        # 2e351ed <typeinfo name for GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))::{lambda(GameCore::Player::Instance const&, int, char const*)#1}+0x1cd>
    0x2c11c45: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2c11c4a: mov    rdi,r14
    0x2c11c4d: mov    rsi,r13
    0x2c11c50: call   1eb3bd0 <void String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Append<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2c11c55: add    ebx,0x1
    0x2c11c58: cmp    ebx,r12d
    0x2c11c5b: jb     2c11c20
    0x2c11c5d: lea    rdi,[rsp+0x8]
    0x2c11c62: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c11c67: mov    rax,r14
    0x2c11c6a: add    rsp,0x18
    0x2c11c6e: pop    rbx
    0x2c11c6f: pop    r12
    0x2c11c71: pop    r13
    0x2c11c73: pop    r14
    0x2c11c75: pop    r15
    0x2c11c77: pop    rbp
    0x2c11c78: ret
    0x2c11c79: mov    rbx,rax
    0x2c11c7c: jmp    2c11c95
    0x2c11c7e: jmp    2c11c88
    0x2c11c80: jmp    2c11c88
    0x2c11c82: jmp    2c11c88
    0x2c11c84: jmp    2c11c88
    0x2c11c86: jmp    2c11c88
    0x2c11c88: mov    rbx,rax
    0x2c11c8b: lea    rdi,[rsp+0x8]
    0x2c11c90: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c11c95: mov    rdi,r14
    0x2c11c98: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c11c9d: mov    rdi,rbx
    0x2c11ca0: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2c11b40);
}

// XP2 pending 0x2bf7f10
void Vertex::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2bf7f10: push   r14
    0x2bf7f12: push   rbx
    0x2bf7f13: push   rax
    0x2bf7f14: mov    rbx,rsi
    0x2bf7f17: mov    r14,rdi
    0x2bf7f1a: mov    DWORD PTR [rsp+0x4],0x1
    0x2bf7f22: lea    rsi,[rsp+0x4]
    0x2bf7f27: mov    rdi,rbx
    0x2bf7f2a: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2bf7f2f: movsx  eax,WORD PTR [r14]
    0x2bf7f33: mov    DWORD PTR [rsp],eax
    0x2bf7f36: mov    rsi,rsp
    0x2bf7f39: mov    rdi,rbx
    0x2bf7f3c: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2bf7f41: lea    rsi,[r14+0x4]
    0x2bf7f45: mov    rdi,rbx
    0x2bf7f48: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2bf7f4d: lea    rsi,[r14+0x8]
    0x2bf7f51: mov    rdi,rbx
    0x2bf7f54: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2bf7f59: add    rsp,0x8
    0x2bf7f5d: pop    rbx
    0x2bf7f5e: pop    r14
    0x2bf7f60: ret
    */
    ::xp2::unimplemented(0x2bf7f10);
}

// XP2 pending 0x2bf7f90
void Vertex::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2bf7f90: push   r14
    0x2bf7f92: push   rbx
    0x2bf7f93: push   rax
    0x2bf7f94: mov    rbx,rsi
    0x2bf7f97: mov    r14,rdi
    0x2bf7f9a: lea    rsi,[rsp+0x4]
    0x2bf7f9f: mov    rdi,rbx
    0x2bf7fa2: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2bf7fa7: mov    rsi,rsp
    0x2bf7faa: mov    rdi,rbx
    0x2bf7fad: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2bf7fb2: movzx  eax,WORD PTR [rsp]
    0x2bf7fb6: mov    WORD PTR [r14],ax
    0x2bf7fba: lea    rsi,[r14+0x4]
    0x2bf7fbe: mov    rdi,rbx
    0x2bf7fc1: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2bf7fc6: lea    rsi,[r14+0x8]
    0x2bf7fca: mov    rdi,rbx
    0x2bf7fcd: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2bf7fd2: add    rsp,0x8
    0x2bf7fd6: pop    rbx
    0x2bf7fd7: pop    r14
    0x2bf7fd9: ret
    */
    ::xp2::unimplemented(0x2bf7f90);
}

// XP2 pending 0x2bf8580
AutoVariableString Vertex::toString() const {
    /* XP2 assembly
    0x2bf8580: push   r14
    0x2bf8582: push   rbx
    0x2bf8583: push   rax
    0x2bf8584: mov    rbx,rsi
    0x2bf8587: mov    r14,rdi
    0x2bf858a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2bf858f: mov    esi,0x100
    0x2bf8594: mov    rdi,r14
    0x2bf8597: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2bf859c: movsx  edx,WORD PTR [rbx]
    0x2bf859f: mov    ecx,DWORD PTR [rbx+0x4]
    0x2bf85a2: mov    r8d,DWORD PTR [rbx+0x8]
    0x2bf85a6: lea    rsi,[rip+0x37690b]        # 2f6eeb8 <typeinfo name for GameCore::Trade::PathfinderCachingJob+0x28>
    0x2bf85ad: xor    eax,eax
    0x2bf85af: mov    rdi,r14
    0x2bf85b2: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2bf85b7: mov    rax,r14
    0x2bf85ba: add    rsp,0x8
    0x2bf85be: pop    rbx
    0x2bf85bf: pop    r14
    0x2bf85c1: ret
    0x2bf85c2: mov    rbx,rax
    0x2bf85c5: mov    rdi,r14
    0x2bf85c8: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2bf85cd: mov    rdi,rbx
    0x2bf85d0: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2bf8580);
}

} // namespace GameCore::Trade
