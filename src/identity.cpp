#include "c6/identity.hpp"

#include "c6/civics.hpp"
#include "c6/initialization.hpp"
#include "c6/trade.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace c6::identity {
namespace {

Int q8(Int whole) { return static_cast<Int>(static_cast<std::uint32_t>(whole) << 8); }

Int add(Int a, Int b) {
    return static_cast<Int>(static_cast<std::uint32_t>(a) + static_cast<std::uint32_t>(b));
}

Int fixed(float value) {
    const float whole = std::floor(value);
    return q8(static_cast<Int>(whole)) | (static_cast<Int>((value - whole) * 256) & 255);
}

Int multiply(Int a, Int b) { return static_cast<Int>((std::int64_t{a} * b) >> 8); }
Int divide(Int a, Int b) { return static_cast<Int>((std::int64_t{a} * 256) / b); }

bool contains(const std::vector<Int>& ids, Int id) {
    return std::ranges::find(ids, id) != ids.end();
}

Int distance(const Map& map, PlotCoord from, PlotCoord to) {
    return map.GetPlotDistance(map.GetPlotIndex(from), map.GetPlotIndex(to));
}

PressureQuery query(const Context& w, const CulturalIdentity& c) {
    return {w, c.owner, c.location, c.liberator};
}

}  // namespace

const Player* Context::find(Int id) const {
    const auto it = std::ranges::find(alive, id, &Player::id);
    return it == alive.end() ? nullptr : &*it;
}

const Player& Context::player(Int id) const {
    if (const auto* p = find(id)) return *p;
    const auto it = std::ranges::find(inactive, id, &Player::id);
    if (it != inactive.end()) return *it;
    throw std::invalid_argument("Missing identity player");
}

const CulturalIdentity* Context::at(PlotCoord location) const {
    for (const auto* c : cities)
        if (c && c->location == location) return c;
    return nullptr;
}

// Linux XP2 RVA 0x2713020
const City& CulturalIdentity::GetCity() const { return city; }

// Linux XP2 RVA 0x2a6b840
PlayerCulturalIdentity::PlayerCulturalIdentity() = default;

void CulturalIdentity::BindArchive(ArchiveSync* sync) {
    archive.Close();
    if (sync) sync->Attach(archive);
    archive.sync = sync;
    archive.variables.reserve(14);
    archive.Register("m_xLoyalty", &loyalty_q8);
    archive.Register("m_xLastLoyaltyChange", &last_change_q8);
    archive.Register("m_aIdentitiesPresent", &accumulated);
    archive.Register("m_xIdentityPressureFromAges", &age_q8);
    archive.Register("m_xIdentityPressureFromGovernorOnDomestic", &governor_domestic_q8);
    archive.Register("m_xIdentityPressureFromGovernorOnForeign", &governor_foreign_q8);
    archive.Register("m_xIdentityPressureFromModifiers", &pressure_modifier_q8);
    archive.Register("m_iTurnLastNotifiedLosingCulturalIdentity", &last_loss_notification);
    archive.Register("m_eTransferTo", &transfer_player);
    archive.Register("m_eMartialLawTarget", &martial_law_target);
    archive.Register("m_iAlwaysLoyalFlagCount", &always_loyal);
    archive.Register("m_xIdentityPerTurnFromModifiers", &per_turn_q8);
    archive.Register("m_eLoyaltyLevel", &cached_level);
    archive.Register("m_xExtraIdentityPerTurnPerCitizen", &extra_citizen_q8);
}

// Local pressure and requirement snapshots borrow the same population, but
// get their own field addresses without joining the live sync manager.
CulturalIdentity::CulturalIdentity(const CulturalIdentity& source)
    : CulturalIdentityState(source), archive(this, "City::CulturalIdentity") {
    BindArchive(nullptr);
}

// Linux XP2 RVA 0x2872620
CulturalIdentity::CulturalIdentity(const City& source, Int id, PlotCoord at, Int original,
                                   Int previous, Int liberated_by, Int starting_loyalty, ArchiveSync* sync)
    : CulturalIdentityState{source, id, at, original, previous, liberated_by},
      archive(this, "City::CulturalIdentity") {
    BindArchive(sync);
    Initialize(starting_loyalty);
}

// Linux XP2 RVA 0x2872de0
CulturalIdentity::~CulturalIdentity() { archive.Close(); }

// Linux XP2 RVA 0x287ecf0
CityIdentityPressure::CityIdentityPressure(const CityIdentityPressure&) = default;

// Linux XP2 RVA 0x287ee60
CityIdentityPressure::CityIdentityPressure(CityIdentityPressure&&) noexcept = default;

// Linux XP2 RVA 0x2872bb0
void CulturalIdentity::Initialize(Int starting_loyalty) {
    // Every registered field is assigned or opened for editing.
    for (auto& variable : archive.variables) variable.dirty = true;
    // The owning record supplies the immutable city reference at construction.
    loyalty_q8 = q8(starting_loyalty);
    last_change_q8 = 0;
    accumulated.clear();
    age_q8 = governor_domestic_q8 = governor_foreign_q8 = pressure_modifier_q8 = 0;
    last_loss_notification = INT32_MIN;
    transfer_player = martial_law_target = -1;
    always_loyal = per_turn_q8 = 0;
    cached_level = -1;
    extra_citizen_q8 = 0;
}

// Linux XP2 RVA 0x2872ea0
void CulturalIdentity::Uninitialize() {
    transfer_player = martial_law_target = cached_level = -1;
}

// Linux XP2 RVA 0x2713290
Int CulturalIdentity::GetMartialLawTarget() const {
    return martial_law_target;
}

// Linux XP2 RVA 0x2878da0
bool CulturalIdentity::IsMartialLaw() const {
    return GetMartialLawTarget() != -1;
}

// Linux XP2 RVA 0x28734e0
void CulturalIdentity::BeginMartialLaw(const initialization::Initializer& game, Int previous) {
    if (previous != -1 && previous != owner && game.processor.players.at(previous).major)
        martial_law_target = previous;
}

// Linux XP2 RVA 0x2873540
void CulturalIdentity::EndMartialLaw() {
    martial_law_target = -1;
}

// Linux XP2 RVA 0x2002a90
Int CulturalIdentity::GetLoyalty() const {
    return loyalty_q8;
}

// Linux XP2 RVA 0x1fe5bf0
Int CulturalIdentity::GetLastLoyaltyChnage() const {
    return last_change_q8;
}

// Linux XP2 RVA 0x29077b0
Int CulturalIdentity::GetTransferPlayer() const {
    return transfer_player;
}

// Linux XP2 RVA 0x2878fd0
Int CulturalIdentity::GetExtraIdentityPerTurnPerCitizen() const {
    return extra_citizen_q8;
}

// Linux XP2 RVA 0x2876320
void CulturalIdentity::ChangeExtraIdentityPerTurnPerCitizen(Int delta_q8) {
    extra_citizen_q8 = add(extra_citizen_q8, delta_q8);
}

// Linux XP2 RVA 0x2713270
Int CulturalIdentity::GetIdentityPerTurnFromModifiers() const {
    return per_turn_q8;
}

// Linux XP2 RVA 0x28763c0
void CulturalIdentity::ChangeIdentityPerTurnFromModifiers(const Context& w, Int delta_q8) {
    per_turn_q8 = add(per_turn_q8, delta_q8);
    if (w.event) w.event(*this, 0x312df0f6, static_cast<Int>(trend));
}

// Linux XP2 RVA 0x2877580
Int CulturalIdentity::GetIdentityPressureFromAges(Int target) const {
    return target == -1 ? 0 : std::max(0, age_q8);
}

// Linux XP2 RVA 0x28775e0
void CulturalIdentity::ChangeIdentityPressureFromAges(Int delta_q8) {
    age_q8 = add(age_q8, delta_q8);
}

// Linux XP2 RVA 0x2877620
Int CulturalIdentity::GetIdentityPressureFromModifiers(Int target) const {
    return target == -1 ? 0 : pressure_modifier_q8;
}

// Linux XP2 RVA 0x2877650
void CulturalIdentity::ChangeIdentityPressureFromModifiers(Int delta_q8) {
    pressure_modifier_q8 = add(pressure_modifier_q8, delta_q8);
}

// Linux XP2 RVA 0x2a6c640
const initialization::Player& Player::GetPlayer() const {
    if (!parent) throw std::logic_error("Missing cultural identity parent");
    return *parent;
}

// Linux XP2 RVA 0x2a6be70
void Player::Initialize(const initialization::Player& owner) {
    parent = &owner;
    id = GetPlayer().GetID();
    archive_id = NotificationTarget{static_cast<std::int16_t>(id), 0x2b, 0}.GetBits();
    Reset();
}

// Linux XP2 RVA 0x2a6bee0
void Player::Reset() {
    extra_capital_radius = 0;
    domestic_route_q8 = 0;
    martial_law_modifier = 0;
    combat_foreign = 0;
    combat_local = 0;
    combat_golden = 0;
    pillage_foreign = 0;
    pillage_local = 0;
    skip_free_city = 0;
    foreign_work_q8 = 0;
    domestic_work_q8 = 0;
    foreign_wonder_q8 = 0;
    domestic_wonder_q8 = 0;
    loyal_coast = 0;
}

// Linux XP2 RVA 0x2a6c050
void Player::Uninitialize() {
    archive_id = UINT32_MAX;
}

// Linux XP2 RVA 0x2a6c1d0
void Player::ChangeExtraCapitalPressureRadius(Int delta) {
    extra_capital_radius = add(extra_capital_radius, delta);
}

// Linux XP2 RVA 0x2a6c1f0
Int Player::GetIdentityPerTurnForDomesticTradeRouteOrigin() const {
    return domestic_route_q8;
}

// Linux XP2 RVA 0x2a6c210
void Player::ChangeIdentityPerTurnForTradeRouteOrigin(Int delta_q8) {
    domestic_route_q8 = add(domestic_route_q8, delta_q8);
}

// Linux XP2 RVA 0x2879010
Int Player::GetMartialLawModifier() const {
    return martial_law_modifier;
}

// Linux XP2 RVA 0x2428cb0
void Player::ChangeMartialLawModifier(Int delta) {
    martial_law_modifier = add(martial_law_modifier, delta);
}

// Linux XP2 RVA 0x28e11d0
Int Player::GetPostCombatLocalLoyalty() const {
    return combat_local;
}

// Linux XP2 RVA 0x2428ce0
void Player::ChangePostCombatLocalLoyalty(Int delta) {
    combat_local = add(combat_local, delta);
}

// Linux XP2 RVA 0x28e11e0
Int Player::GetPostCombatForeignLoyalty() const {
    return combat_foreign;
}

// Linux XP2 RVA 0x2428d00
void Player::ChangePostCombatForeignLoyalty(Int delta) {
    combat_foreign = add(combat_foreign, delta);
}

// Linux XP2 RVA 0x28e11f0
Int Player::GetAdditionalGoldenAgePostCombatLoyalty() const {
    return combat_golden;
}

// Linux XP2 RVA 0x2428d20
void Player::ChangeAdditionalGoldenAgePostCombatLoyalty(Int delta) {
    combat_golden = add(combat_golden, delta);
}

// Linux XP2 RVA 0x28e0b80
Int Player::GetPostPillageLocalLoyalty() const {
    return pillage_local;
}

// Linux XP2 RVA 0x2428d50
void Player::ChangePostPillageLocalLoyalty(Int delta) {
    pillage_local = add(pillage_local, delta);
}

// Linux XP2 RVA 0x28e0b90
Int Player::GetPostPillageForeignLoyalty() const {
    return pillage_foreign;
}

// Linux XP2 RVA 0x2428d70
void Player::ChangePostPillageForeignLoyalty(Int delta) {
    pillage_foreign = add(pillage_foreign, delta);
}

// Linux XP2 RVA 0x2879300
bool Player::GetSkipFreeCityStep() const {
    return skip_free_city > 0;
}

// Linux XP2 RVA 0x242c8b0
void Player::ChangeGetSkipFreeCityStep(Int delta) {
    skip_free_city = add(skip_free_city, delta);
}

// Linux XP2 RVA 0x2879930
Int Player::GetDomesticIdentityPerTurnFromNearbyGreatWorks() const {
    return domestic_work_q8;
}

// Linux XP2 RVA 0x242bde0
void Player::ChangeDomesticIdentityPerTurnFromNearbyGreatWorks(Int delta_q8) {
    domestic_work_q8 = add(domestic_work_q8, delta_q8);
}

// Linux XP2 RVA 0x2879950
Int Player::GetForeignIdentityPerTurnFromNearbyGreatWorks() const {
    return foreign_work_q8;
}

// Linux XP2 RVA 0x242be20
void Player::ChangeForeignIdentityPerTurnFromNearbyGreatWorks(Int delta_q8) {
    foreign_work_q8 = add(foreign_work_q8, delta_q8);
}

// Linux XP2 RVA 0x2879e20
Int Player::GetDomesticIdentityPerTurnFromNearbyWonders() const {
    return domestic_wonder_q8;
}

// Linux XP2 RVA 0x242be70
void Player::ChangeDomesticIdentityPerTurnFromNearbyWonders(Int delta_q8) {
    domestic_wonder_q8 = add(domestic_wonder_q8, delta_q8);
}

// Linux XP2 RVA 0x2879e40
Int Player::GetForeignIdentityPerTurnFromNearbyWonders() const {
    return foreign_wonder_q8;
}

// Linux XP2 RVA 0x242beb0
void Player::ChangeForeignIdentityPerTurnFromNearbyWonders(Int delta_q8) {
    foreign_wonder_q8 = add(foreign_wonder_q8, delta_q8);
}

// Linux XP2 RVA 0x28793b0
bool Player::IsAlwaysLoyalCoastalHomeContinent() const {
    return loyal_coast > 0;
}

// Linux XP2 RVA 0x242c040
void Player::ChangeAlwaysLoyalCoastalHomeContinentCount(Int delta) {
    loyal_coast = add(loyal_coast, delta);
}

// Linux XP2 RVA 0x2879190
Int CulturalIdentity::GetLoyaltyFromGreatWorksCitizen() const {
    return culture_citizens_per_work ? *culture_citizens_per_work : citizens_per_work;
}

// Linux XP2 RVA 0x242bf30
void CulturalIdentity::ChangeLoyaltyFromGreatWorksCitizen(Int delta) {
    auto& value = culture_citizens_per_work ? *culture_citizens_per_work : citizens_per_work;
    value = add(value, delta);
}

// Linux XP2 RVA 0x2a6c1b0
Int Player::GetCapitalPressureRadius(const Rules& r) const {
    return std::max(0, add(r.capital_radius, extra_capital_radius));
}

// Linux XP2 RVA 0x2a6c250
Int Player::GetCivWideLoyaltyPerCivilian(const Rules& r, bool has_parent) const {
    Int result = q8(r.pressure_base);
    if (!has_parent) return result;
    if (capital) result += capital->GetExtraIdentityPerTurnPerCitizen();
    Int excess = excess_score;
    if (parent) {
        const auto& properties = GetPlayer().GetDynamicProperties();
        const auto it = properties.find(0xdee04aee);
        excess = it == properties.end() ? 0 : it->second.AsInt();
    }
    float score = static_cast<float>(excess);
    if (excess > 10) score = std::sqrt(score - 9.75f) + 9.5f;
    return result + fixed(score * r.excess_score_multiplier);
}

// Linux XP2 RVA 0x28761b0
Int CulturalIdentity::GetIdentityPerTurnPerCitizen(const Context& w) const {
    const auto& p = w.player(owner);
    Int result = p.GetCivWideLoyaltyPerCivilian(w.rules);
    if (p.capital) {
        result -= p.capital->GetExtraIdentityPerTurnPerCitizen();
        result += extra_citizen_q8;
    }
    if (capital) result += q8(w.rules.pressure_capital);
    if (project_per_citizen && *project_per_citizen != 0) result += fixed(*project_per_citizen);
    return result;
}

// Linux XP2 RVA 0x28771b0
Int CulturalIdentity::GetIdentityPressureFromOwnership(const Rules& r, Int target) const {
    if (target == -1) return 0;
    const Int pressure = owner == target ? (capital ? r.domestic_capital : r.domestic_city)
                                        : (capital ? r.foreign_capital : r.foreign_city);
    return std::max(0, q8(pressure));
}

// Linux XP2 RVA 0x28772b0
Int CulturalIdentity::GetIdentityPressureFromPopulation(const Context& w, PlotCoord target) const {
    if (!target.IsValid() || !w.map || GetCity().GetPopulation() <= 0) return 0;
    const Int bonus = std::max(0, GetLoyaltyFromGreatWorksCitizen());
    const Int count = add(GetCity().GetPopulation(), static_cast<Int>(std::int64_t{great_works} * bonus));
    Int amount = multiply(GetIdentityPerTurnPerCitizen(w), q8(count));
    if (w.map->GetPlot(target)) {
        const auto* c = w.at(target);
        const Int other = w.plot_owner ? w.plot_owner(target) : (c ? c->owner : -1);
        const auto* culture = w.player(owner).culture;
        if (other != -1 && other != owner && culture && culture->IsDominantOver(other)) {
            amount = static_cast<Int>(std::int64_t{amount} * (100 + w.rules.dominance_percent) / 100);
        }
    }
    if (amount <= 0) return 0;
    const Int d = distance(*w.map, location, target);
    const Int radius = w.rules.radius;
    if (d > radius || radius == 0) return 0;
    return std::max(0, multiply(amount, divide(radius - d, radius)));
}

// Linux XP2 RVA 0x27130a0
Int CityIdentityPressure::GetIdentityPressureTotal() const {
    return ownership_q8 + population_q8 + age_q8 + modifiers_q8;
}

// Linux XP2 RVA 0x28770a0
bool PressureQuery::CanIgnoreIdentityPressureFromPlayer(Int source) const {
    if (source == owner || owner == -1 || source == -1) return false;
    const auto& p = world.player(owner);
    if (p.cultural_ally == source) return true;
    for (const auto& governor : p.governors)
        if (governor.ignore_pressure && governor.assigned && governor.assigned->owner == source)
            return true;
    return false;
}

// Linux XP2 RVA 0x2878190
void PressureQuery::VisitPlot(const Map::Plot* plot, Int& domestic_q8, Int& foreign_q8,
                              std::vector<CityIdentityPressure>* details) const {
    if (!plot) return;
    const auto* source = world.at(plot->location);
    if (!source) {
        if (plot->location != location) return;
        const auto& p = world.player(owner);
        Int population = p.capital ? world.starting_other_population : world.starting_capital_population;
        const Int land = world.continent ? world.continent(location) : -1;
        if (land != -1 && p.home_continent != -1 && land != p.home_continent)
            population += p.extra_starting_population_off_continent;
        const Int rate = p.capital ? q8(world.rules.pressure_base)
                                    + p.capital->GetIdentityPressureFromModifiers(owner)
                                   : q8(world.rules.pressure_capital);
        domestic_q8 += multiply(rate, q8(population));
        return;
    }

    const Int id = assume_owner && plot->location == location ? owner : source->owner;
    const auto& p = world.player(id);
    const auto* target = world.at(location);
    if (CanIgnoreIdentityPressureFromPlayer(id) || liberator == id ||
        (target && target->HasBeenRejectedByPlayer(id))) return;
    if (owner != id && (contains(p.teammates, owner) ||
        (!(contains(p.met, owner) && p.major) && !p.free_cities))) return;

    CityIdentityPressure record{source};
    record.ownership_q8 = source->GetIdentityPressureFromOwnership(world.rules, owner);
    if (id != owner && p.free_cities) {
        const auto& receiver = world.player(owner);
        if (receiver.major && receiver.free_city_factor) {
            record.population_q8 = multiply(source->GetIdentityPressureFromPopulation(world, location),
                                            fixed(*receiver.free_city_factor));
        }
    } else {
        record.population_q8 = source->GetIdentityPressureFromPopulation(world, location);
    }
    record.age_q8 = source->GetIdentityPressureFromAges(owner);
    record.modifiers_q8 = source->GetIdentityPressureFromModifiers(owner);
    (id == owner ? domestic_q8 : foreign_q8) += record.GetIdentityPressureTotal();
    if (details) details->push_back(record);
}

// Linux XP2 RVA 0x2873e20
Int PressureQuery::GetLoyaltyPerTurnFromIdentityPressureRatio(
    std::vector<CityIdentityPressure>* details, bool raw) const {
    if (owner == -1) return 0;
    Int domestic = 0, foreign = 0;
    const auto& r = world.rules;
    if (world.map && location.IsValid()) {
        world.map->IterateNeighbors(location.x, location.y, r.radius, [&](const Map::Plot* plot) {
            VisitPlot(plot, domestic, foreign, details);
        });
    }
    if (raw) return domestic - foreign;
    if (!domestic && !foreign) return 0;
    const Int maximum = q8(r.max_loyalty), neutral = q8(r.neutral_loyalty);
    if (!domestic) return -maximum;
    if (!foreign) return maximum;
    const Int high = fixed(r.max_ratio), low = fixed(r.neutral_ratio);
    if (high == low) return 0;
    const Int ratio = divide(std::max(domestic, foreign), std::min(domestic, foreign));
    const Int capped = std::min(high, std::max(low, ratio));
    const Int fraction = divide(capped - low, high - low);
    const Int value = neutral + multiply(fraction, maximum - neutral);
    const Int result = std::min(maximum, std::max(neutral, value));
    return foreign > domestic ? -result : result;
}

// Linux XP2 RVA 0x28757c0
Int CulturalIdentity::GetIdentityPerTurnFromOwnership(const Context& w) const {
    const auto* c = w.at(location);
    return q8(c && c->owner == owner && c->capital ? w.rules.domestic_capital : w.rules.domestic_city);
}

// Linux XP2 RVA 0x2875860
Int CulturalIdentity::GetIdentityPerTurnFromMartialLaw(const Context& w) const {
    if (occupied) {
        for (const auto& d : districts)
            if (d.defensible && d.garrisoned)
                return add(q8(w.rules.martial_law), q8(w.player(owner).GetMartialLawModifier()));
    }
    return 0;
}

// Linux XP2 RVA 0x2875980
Int CulturalIdentity::GetIdentityPerTurnFromOccupation(const Context& w) const {
    if (owner == original_owner || !w.find(original_owner)) return 0;
    const auto& r = w.rules;
    const Int scale = fixed(r.occupation_multiplier / 1000.0f);
    const Int penalty = multiply(q8(grievances), scale);
    return -std::min(q8(r.occupation_max), std::max(q8(r.occupation_min), penalty));
}

// Linux XP2 RVA 0x2875ae0
Int CulturalIdentity::GetIdentityPerTurnFromStarvation(const Context& w) const {
    if (w.player(owner).free_cities || !w.food_yield_q8) return 0;
    const Int turns_left = CityGrowth::GetTurnsUntilStarvation(GetCity(), w.food_yield_q8(*this), w.economic);
    return turns_left == -1 ? 0 : q8(w.rules.starvation);
}

// Linux XP2 RVA 0x2878760
void CulturalIdentity::VisitOutgoingRoute(const trade::Route& route, Int rate_q8, Int& total_q8) const {
    if (route.GetDestinationCity().owner == owner) total_q8 = add(total_q8, rate_q8);
}

// Linux XP2 RVA 0x2875b90
Int CulturalIdentity::GetIdentityPerTurnFromTradeRoutes(const Context& w) const {
    const Int per_route = w.player(owner).GetIdentityPerTurnForDomesticTradeRouteOrigin();
    if (!per_route) return 0;
    Int result = 0;
    if (w.routes && trade_city) {
        trade_city->IterateOutgoingRoutes(w.routes, [&](const trade::Route& route) {
            VisitOutgoingRoute(route, per_route, result);
        });
    } else {
        for (Int destination : outgoing_destinations)
            if (destination == owner) result = add(result, per_route);
    }
    return result;
}

// Linux XP2 RVA 0x2875c80
Int CulturalIdentity::GetIdentityPerTurnFromGovernor() const {
    return q8(assigned_governor_pressure.value_or(0));
}

// Linux XP2 RVA 0x2be3680
Int Rules::GetHappinessIdentityPerTurnChange(Happiness level) const {
    const auto index = static_cast<std::size_t>(level);
    return index < happiness.size() ? happiness[index].value_or(0) : 0;
}

// Linux XP2 RVA 0x2875ce0
Int CulturalIdentity::GetIdentityPerTurnFromHappiness(const Context& w) const {
    if (w.player(owner).free_cities) return 0;
    const auto level = w.amenities ? CityGrowth::GetHappiness(city, w.amenities(*this), w.economic)
                                   : Happiness::Content;
    return q8(w.rules.GetHappinessIdentityPerTurnChange(level));
}

// Linux XP2 RVA 0x2875d60
Int CulturalIdentity::GetIdentityPerTurnFromReligion(const Context& w) const {
    const Int founded = w.player(owner).founded_religion;
    if (founded == -1 || founded == 0 || majority_religion == -1 || majority_religion == 0)
        return 0;
    return q8(founded == majority_religion ? w.rules.matching_religion : w.rules.mismatching_religion);
}

// Linux XP2 RVA 0x2875e20
Int CulturalIdentity::GetIdentityPerTurnFromInfluenceTokens(const Context& w) const {
    if (!city_state || !w.rules.per_token) return 0;
    return q8(w.rules.per_token * w.player(owner).most_tokens);
}

// Linux XP2 RVA 0x2875eb0
Int CulturalIdentity::GetIdentityPerTurnFromFreeCities(const Context& w) const {
    return w.player(owner).free_cities ? q8(w.rules.free_city) : 0;
}

// Linux XP2 RVA 0x2875ef0
Int CulturalIdentity::GetIdentityPerTurnFromCityStates(const Context& w) const {
    return w.player(owner).minor ? q8(w.rules.city_state) : 0;
}

// Linux XP2 RVA 0x2875f30
Int CulturalIdentity::GetIdentityPerTurnFromOriginalOwnership(const Context& w) const {
    return w.player(owner).free_cities ? q8(w.rules.original_owner) : 0;
}

// Linux XP2 RVA 0x2875f80
Int CulturalIdentity::GetIdentityPerTurnFromOwnershipBeforeOccupation(const Context& w) const {
    return w.player(owner).free_cities ? q8(w.rules.before_occupation) : 0;
}

// Linux XP2 RVA 0x2875fd0
Int CulturalIdentity::GetIdentityPerTurnFromCapitalRadius(const Context& w, Int source) const {
    const auto& p = w.player(source);
    if (!w.map || !p.capital || !location.IsValid()) return 0;
    const Int d = distance(*w.map, location, p.capital->location);
    const Int radius = p.GetCapitalPressureRadius(w.rules);
    if (d <= w.rules.minimum_radius) return q8(w.rules.capital_max);
    if (d > radius || radius <= 0) return 0;
    const Int pressure = multiply(256 - divide(d, radius), q8(w.rules.capital_max));
    return std::max(q8(w.rules.capital_min), pressure);
}

namespace {

template<class Calculate>
Int nearby(const Context& w, Int source, Calculate calculate) {
    if (source != -1) return calculate(w.player(source));
    Int total = 0;
    for (const auto& p : w.alive) total += calculate(p);
    return total;
}

}  // namespace

// Linux XP2 RVA 0x28743d0
Int CulturalIdentity::GetIdentityPerTurnFromNearbyGovernors(
    const Context& w, Int source, Nearby* details) const {
    if (details) details->clear();
    if (owner == -1) return 0;
    return nearby(w, source, [&](const Player& p) { return GovernorPressure(w, p, details); });
}

// Linux XP2 RVA 0x2876440
Int CulturalIdentity::GovernorPressure(const Context& w, const Player& p, Nearby* details) const {
    if (query(w, *this).CanIgnoreIdentityPressureFromPlayer(p.id) || p.id == liberator) return 0;
    const auto* target = w.at(location);
    if (target && target->HasBeenRejectedByPlayer(p.id)) return 0;
    const bool domestic = owner == p.id;
    if (!domestic && contains(w.player(owner).teammates, p.id)) return 0;
    Int total = 0;
    bool used = false;
    for (const auto& g : p.governors) {
        if (!g.assigned || !w.map || distance(*w.map, g.assigned->location, location) > w.rules.radius)
            continue;
        Int amount = domestic ? g.domestic : g.foreign;
        const Int once = domestic ? g.domestic_once : g.foreign_once;
        if (!used && once) {
            amount += once;
            used = true;
        }
        if (details) details->push_back({g.assigned, p.id, q8(amount)});
        total += q8(amount);
    }
    return total;
}

// Linux XP2 RVA 0x2874510
Int CulturalIdentity::GetIdentityPerTurnFromNearbyGreatWorks(
    const Context& w, Int source, Nearby* details) const {
    if (details) details->clear();
    if (owner == -1 || !w.map || !location.IsValid()) return 0;
    return nearby(w, source, [&](const Player& p) { return GreatWorkPressure(w, p, details); });
}

namespace {

Int collection_pressure(const Context& w, const CulturalIdentity& target, const Player& p,
                        Int CulturalIdentity::*count, Int radius, Int rate, Nearby* details) {
    Int total = 0;
    for (const auto* c : w.cities) {
        if (!c || c->owner != p.id || c->location == target.location) continue;
        if (!w.map || distance(*w.map, c->location, target.location) > radius) continue;
        // The rejection lookup is on the contributing city for both collections.
        if (c->HasBeenRejectedByPlayer(p.id)) continue;
        if (p.id != target.owner && contains(w.player(target.owner).teammates, p.id)) continue;
        if (c->*count <= 0) continue;
        const Int amount = multiply(rate, q8(c->*count));
        if (details) details->push_back({c, p.id, amount});
        total += amount;
    }
    return total;
}

}  // namespace

// Linux XP2 RVA 0x28766b0
Int CulturalIdentity::GreatWorkPressure(const Context& w, const Player& p, Nearby* details) const {
    if (query(w, *this).CanIgnoreIdentityPressureFromPlayer(p.id) || p.id == liberator) return 0;
    if (p.id != owner && !contains(p.met, owner)) return 0;
    const Int domestic = p.GetDomesticIdentityPerTurnFromNearbyGreatWorks();
    const Int foreign = p.GetForeignIdentityPerTurnFromNearbyGreatWorks();
    if (!domestic && !foreign) return 0;
    const Int rate = p.id == owner ? domestic : foreign;
    return collection_pressure(w, *this, p, &CulturalIdentity::great_works,
                               w.rules.great_work_radius, rate, details);
}

// Linux XP2 RVA 0x2874640
Int CulturalIdentity::GetIdentityPerTurnFromNearbyWonders(
    const Context& w, Int source, Nearby* details) const {
    if (details) details->clear();
    if (owner == -1) return 0;
    return nearby(w, source, [&](const Player& p) { return WonderPressure(w, p, details); });
}

// Linux XP2 RVA 0x2876990
Int CulturalIdentity::WonderPressure(const Context& w, const Player& p, Nearby* details) const {
    if (query(w, *this).CanIgnoreIdentityPressureFromPlayer(p.id) || p.id == liberator) return 0;
    if (!p.major || (p.id != owner && !contains(p.met, owner))) return 0;
    const Int rate = p.id == owner ? p.GetDomesticIdentityPerTurnFromNearbyWonders()
                                   : p.GetForeignIdentityPerTurnFromNearbyWonders();
    if (!rate) return 0;
    return collection_pressure(w, *this, p, &CulturalIdentity::wonders,
                               w.rules.wonder_radius, rate, details);
}

// Linux XP2 RVA 0x2876e40
bool CulturalIdentity::IsAlwaysFullyLoyalAtLocation(const Context& w) const {
    if (owner == -1 || owner != original_owner) return false;
    const auto& p = w.player(owner);
    if (!p.IsAlwaysLoyalCoastalHomeContinent() || !w.map || !w.map->GetPlot(location)) return false;
    if (!(w.coastal_land ? w.coastal_land(location) : coastal)) return false;
    return (w.continent ? w.continent(location) : continent) == p.home_continent;
}

// Linux XP2 RVA 0x2874770
bool CulturalIdentity::IsAlwaysFullyLoyal(const Context& w) const {
    return always_loyal > 0 || IsAlwaysFullyLoyalAtLocation(w);
}

// Linux XP2 RVA 0x2876ed0
Int CulturalIdentity::CalculateIdentityPerTurnAtLocation(const Context& w, Int owner, Int source,
                                                       PlotCoord location) {
    if (source == -1 || !w.find(source)) return 0;
    // Share the location queries without inserting a city into the pressure scan.
    const City vacant{0, 0};
    const CulturalIdentity site{vacant, owner, location};
    Int result = 0;
    if (source == owner) {
        result = site.GetIdentityPerTurnFromOwnership(w);
        result = add(result, site.GetIdentityPerTurnFromFreeCities(w));
        result = add(result, site.GetIdentityPerTurnFromCityStates(w));
    }
    result = add(result, site.GetIdentityPerTurnFromCapitalRadius(w, source));
    result = add(result, site.GetIdentityPerTurnFromNearbyGovernors(w, source));
    result = add(result, site.GetIdentityPerTurnFromNearbyGreatWorks(w, source));
    return add(result, site.GetIdentityPerTurnFromNearbyWonders(w, source));
}

// Linux XP2 RVA 0x2876c90
Int CulturalIdentity::CalculateLoyaltyPerTurnAtPlot(const Context& w, Int owner, PlotCoord location,
                                                   bool assume_owner) {
    const City vacant{0, 0};
    CulturalIdentity site{vacant, owner, location, owner};
    if (const auto* current = w.at(location)) {
        site.coastal = current->coastal;
        site.continent = current->continent;
    }
    if (site.IsAlwaysFullyLoyalAtLocation(w)) return q8(w.rules.maximum);
    Int result = 0;
    for (const auto& player : w.alive) {
        const Int amount = CalculateIdentityPerTurnAtLocation(w, owner, player.id, location);
        if (amount) result = add(result, player.id == owner ? amount :
            static_cast<Int>(0u - static_cast<std::uint32_t>(amount)));
    }
    const PressureQuery pressure{w, owner, location, -1, assume_owner};
    return add(result, pressure.GetLoyaltyPerTurnFromIdentityPressureRatio());
}

// Linux XP2 RVA 0x28752f0
Int CulturalIdentity::CalculateIdentityPerTurn(const Context& w, Int source) const {
    if (source == -1 || !w.find(source)) return 0;
    Int result = 0;
    if (source == owner) {
        result += GetIdentityPerTurnFromOwnership(w);
        result += GetIdentityPerTurnFromMartialLaw(w);
        result += GetIdentityPerTurnFromOccupation(w);
        result += GetIdentityPerTurnFromStarvation(w);
        result += GetIdentityPerTurnFromTradeRoutes(w);
        result += GetIdentityPerTurnFromGovernor();
        result += GetIdentityPerTurnFromHappiness(w);
        result += GetIdentityPerTurnFromReligion(w);
        result += GetIdentityPerTurnFromInfluenceTokens(w);
        result += GetIdentityPerTurnFromModifiers();
        result += GetIdentityPerTurnFromFreeCities(w);
        result += GetIdentityPerTurnFromCityStates(w);
    }
    if (source == original_owner) result += GetIdentityPerTurnFromOriginalOwnership(w);
    if (source == owner_before_occupation) result += GetIdentityPerTurnFromOwnershipBeforeOccupation(w);
    result += GetIdentityPerTurnFromCapitalRadius(w, source);
    result += GetIdentityPerTurnFromNearbyGovernors(w, source);
    result += GetIdentityPerTurnFromNearbyGreatWorks(w, source);
    result += GetIdentityPerTurnFromNearbyWonders(w, source);
    return result;
}

// Linux XP2 RVA 0x2874960
Int CulturalIdentity::CalculateLoyaltyPerTurn(const Context& w) const {
    Int result = 0;
    for (const auto& p : w.alive) {
        const Int amount = CalculateIdentityPerTurn(w, p.id);
        result += p.id == owner ? amount : -amount;
    }
    return result + query(w, *this).GetLoyaltyPerTurnFromIdentityPressureRatio();
}

// Linux XP2 RVA 0x2877690
Int CulturalIdentity::GetAccumulatedIdentity(const Context& w, Int player) const {
    if (!w.player(owner).free_cities) return 0;
    const auto it = std::ranges::find(accumulated, player, &Presence::player);
    return it == accumulated.end() ? 0 : it->amount_q8;
}

// Linux XP2 RVA 0x28734c0
void CulturalIdentity::ResetAccumulatedIdentity() {
    accumulated.clear();
}

// Linux XP2 RVA 0x28787b0
bool CulturalIdentity::MatchesAccumulation(Int player, const Presence& row) {
    return row.player == player;
}

// Linux XP2 RVA 0x2874280
void CulturalIdentity::ChangeAccumulatedIdentity(const Context& w, Int player, Int delta_q8) {
    if (!w.player(owner).free_cities || !w.player(player).major) return;
    const auto it = std::ranges::find_if(accumulated, [player](const Presence& row) {
        return MatchesAccumulation(player, row);
    });
    if (it != accumulated.end()) {
        if (!it->rejected) it->amount_q8 = std::max(0, add(it->amount_q8, delta_q8));
    } else if (delta_q8 > 0) {
        accumulated.push_back({player, delta_q8, false});
    }
}

// Linux XP2 RVA 0x28787c0
bool CulturalIdentity::MatchesRejectionQuery(Int player, const Presence& row) {
    return row.player == player;
}

// Linux XP2 RVA 0x2877ce0
bool CulturalIdentity::HasBeenRejectedByPlayer(Int player) const {
    const auto it = std::ranges::find_if(accumulated, [player](const Presence& row) {
        return MatchesRejectionQuery(player, row);
    });
    return it != accumulated.end() && it->rejected;
}

// Linux XP2 RVA 0x28787d0
bool CulturalIdentity::MatchesRejectionUpdate(Int player, const Presence& row) {
    return row.player == player;
}

// Linux XP2 RVA 0x2877d90
void CulturalIdentity::DoRejectedByPlayer(const Context& w, Int player) {
    const auto it = std::ranges::find_if(accumulated, [player](const Presence& row) {
        return MatchesRejectionUpdate(player, row);
    });
    if (it == accumulated.end()) accumulated.push_back({player, 0, true});
    else *it = {player, 0, true};
    RecalculateConversionTrends(w);
}

namespace {

// Both transfer selection and Free City accumulation ask for the individual
// sources. The ratio itself is never used in either sum.
template<class Add>
void collect(const Context& w, const CulturalIdentity& c, Add add) {
    std::vector<CityIdentityPressure> records;
    (void)query(w, c).GetLoyaltyPerTurnFromIdentityPressureRatio(&records);
    for (const auto& item : records) add(item.source->owner, item.GetIdentityPressureTotal());
    Nearby details;
    c.GetIdentityPerTurnFromNearbyGovernors(w, -1, &details);
    for (const auto& item : details) add(item.player, item.amount_q8);
    c.GetIdentityPerTurnFromNearbyGreatWorks(w, -1, &details);
    for (const auto& item : details) add(item.player, item.amount_q8);
    c.GetIdentityPerTurnFromNearbyWonders(w, -1, &details);
    for (const auto& item : details) add(item.player, item.amount_q8);
}

}  // namespace

// Linux XP2 RVA 0x2874b60
Int CulturalIdentity::GetPotentialTransferPlayer(const Context& w) const {
    Int winner = -1, best = 0;
    if (w.player(owner).free_cities) {
        for (const auto& entry : accumulated) {
            if (entry.player == owner) continue;
            if (entry.amount_q8 > best) {
                winner = entry.player;
                best = entry.amount_q8;
            } else if (entry.amount_q8 == best) {
                winner = -1;
            }
        }
        return winner;
    }

    std::vector<Presence> totals;
    for (const auto& p : w.alive)
        if (p.major) totals.push_back({p.id, 0, false});
    collect(w, *this, [&](Int id, Int amount) {
        if (id == -1) return;
        for (auto& entry : totals)
            if (entry.player == id) entry.amount_q8 += amount;
    });
    for (const auto& entry : totals) {
        if (entry.player == owner || entry.player == -1 || entry.player > 63) continue;
        if (entry.amount_q8 > best) {
            winner = entry.player;
            best = entry.amount_q8;
        }
    }
    if (winner != -1 && w.player(winner).GetSkipFreeCityStep()) return winner;
    for (const auto& p : w.alive)
        if (p.free_cities) return p.id;
    return -1;
}

// Linux XP2 RVA 0x2872f10
void CulturalIdentity::RecalculateConversionTrends(const Context& w) {
    const Trend previous = trend;
    const Int previous_turns = turns;
    const Int rate = IsAlwaysFullyLoyal(w) ? 0 : CalculateLoyaltyPerTurn(w);
    if (rate == 0) {
        trend = Trend::steady;
        turns = -1;
    } else {
        trend = rate > 0 ? Trend::rising : Trend::falling;
        const Int remaining = rate > 0 ? q8(w.rules.maximum) - GetLoyalty() : GetLoyalty();
        const auto duration = std::abs(std::int64_t{divide(remaining, rate)});
        turns = static_cast<Int>((duration + 255) / 256);
    }
    if ((trend != previous || turns != previous_turns) && GetLoyalty() > 0 && w.event)
        w.event(*this, 0x0242e68c, static_cast<Int>(trend));
}

// Linux XP2 RVA 0x28747e0
void CulturalIdentity::ChangeLoyalty(const Context& w, Int delta_q8) {
    if (!delta_q8) return;
    loyalty_q8 = add(loyalty_q8, delta_q8);
    last_change_q8 = delta_q8;
    loyalty_q8 = std::min(loyalty_q8, q8(w.rules.maximum));
    if (loyalty_q8 <= 0) {
        loyalty_q8 = 0;
        transfer_player = GetPotentialTransferPlayer(w);
    } else {
        transfer_player = -1;
    }
    if (w.signal) w.signal(*this);
    if (w.event) w.event(*this, 0x89de2474, std::nullopt);
    RecalculateConversionTrends(w);
}

// Linux XP2 RVA 0x28737e0
void CulturalIdentity::DoTurnActivate(const Context& w) {
    if (w.player(owner).free_cities) {
        collect(w, *this, [&](Int id, Int amount) { ChangeAccumulatedIdentity(w, id, amount); });
    }
    const Int before = GetLoyalty();
    const Trend previous = trend;
    if (IsAlwaysFullyLoyal(w)) {
        ChangeLoyalty(w, q8(w.rules.maximum) - GetLoyalty());
        trend = Trend::steady;
        turns = -1;
    } else {
        ChangeLoyalty(w, CalculateLoyaltyPerTurn(w));
        const Int level = w.loyalty_level(GetLoyalty());
        if (cached_level != level) cached_level = level;
    }
    RecalculateConversionTrends(w);
    const Int quarter = q8(w.rules.maximum / 4);
    if ((trend != previous && trend == Trend::falling) ||
        (before > quarter && GetLoyalty() <= quarter)) {
        if (w.notify) w.notify(*this, 0x8d5c2ec4);
    }
}

// Linux XP2 RVA 0x2872f00
void CulturalIdentity::DoCityCreated(const Context& w) {
    RecalculateConversionTrends(w);
}

// Linux XP2 RVA 0x28737b0
void CulturalIdentity::DoCityUnitChanged(const Context& w) {
    RecalculateConversionTrends(w);
}

// Linux XP2 RVA 0x28737c0
void CulturalIdentity::DoCityKept(const Context& w) {
    RecalculateConversionTrends(w);
}

// Linux XP2 RVA 0x28737d0
void CulturalIdentity::DoGovernorChanged(const Context& w) {
    RecalculateConversionTrends(w);
}

}  // namespace c6::identity

#if 0 // XP2 scaffold
// GameCore::City::CityIdentityPressure
// XP2 pending 0x287ec60
c6::identity::CityIdentityPressure::CityIdentityPressure() {
    /* XP2 assembly
    0x287ec60: push   rbx
    0x287ec61: mov    rbx,rdi
    0x287ec64: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x287ec69: lea    rdi,[rbx+0x8]
    0x287ec6d: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x287ec72: lea    rdi,[rbx+0xc]
    0x287ec76: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x287ec7b: lea    rdi,[rbx+0x10]
    0x287ec7f: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x287ec84: add    rbx,0x14
    0x287ec88: mov    rdi,rbx
    0x287ec8b: pop    rbx
    0x287ec8c: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x287ec60";
}
// XP2 pending 0x287eec0
GameCore::City::CityIdentityPressure & c6::identity::CityIdentityPressure::operator=(const GameCore::City::CityIdentityPressure &) {
    /* XP2 assembly
    0x287eec0: push   r14
    0x287eec2: push   rbx
    0x287eec3: push   rax
    0x287eec4: mov    rbx,rsi
    0x287eec7: mov    r14,rdi
    0x287eeca: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x287eecf: lea    rdi,[r14+0x8]
    0x287eed3: lea    rsi,[rbx+0x8]
    0x287eed7: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x287eedc: lea    rdi,[r14+0xc]
    0x287eee0: lea    rsi,[rbx+0xc]
    0x287eee4: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x287eee9: lea    rdi,[r14+0x10]
    0x287eeed: lea    rsi,[rbx+0x10]
    0x287eef1: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x287eef6: lea    rdi,[r14+0x14]
    0x287eefa: add    rbx,0x14
    0x287eefe: mov    rsi,rbx
    0x287ef01: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x287ef06: mov    rax,r14
    0x287ef09: add    rsp,0x8
    0x287ef0d: pop    rbx
    0x287ef0e: pop    r14
    0x287ef10: ret
    */
    throw "TODO: reconstruct 0x287eec0";
}
// XP2 pending 0x287f070
GameCore::City::CityIdentityPressure & c6::identity::CityIdentityPressure::operator=(GameCore::City::CityIdentityPressure &&) {
    /* XP2 assembly
    0x287f070: push   r14
    0x287f072: push   rbx
    0x287f073: push   rax
    0x287f074: mov    rbx,rsi
    0x287f077: mov    r14,rdi
    0x287f07a: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x287f07f: lea    rdi,[r14+0x8]
    0x287f083: lea    rsi,[rbx+0x8]
    0x287f087: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x287f08c: lea    rdi,[r14+0xc]
    0x287f090: lea    rsi,[rbx+0xc]
    0x287f094: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x287f099: lea    rdi,[r14+0x10]
    0x287f09d: lea    rsi,[rbx+0x10]
    0x287f0a1: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x287f0a6: lea    rdi,[r14+0x14]
    0x287f0aa: add    rbx,0x14
    0x287f0ae: mov    rsi,rbx
    0x287f0b1: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x287f0b6: mov    rax,r14
    0x287f0b9: add    rsp,0x8
    0x287f0bd: pop    rbx
    0x287f0be: pop    r14
    0x287f0c0: ret
    */
    throw "TODO: reconstruct 0x287f070";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::CulturalIdentity
// XP2 pending 0x28777d0
GameCore::FixedPoint c6::identity::CulturalIdentity::GetAccumulatedIdentityPercent(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x28777d0: push   rbp
    0x28777d1: push   r15
    0x28777d3: push   r14
    0x28777d5: push   r13
    0x28777d7: push   r12
    0x28777d9: push   rbx
    0x28777da: sub    rsp,0x38
    0x28777de: mov    r15d,edx
    0x28777e1: mov    rbp,rsi
    0x28777e4: mov    QWORD PTR [rsp+0x20],rdi
    0x28777e9: lea    rdi,[rsp+0x10]
    0x28777ee: xor    esi,esi
    0x28777f0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x28777f5: lea    rdi,[rsp+0x8]
    0x28777fa: xor    esi,esi
    0x28777fc: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2877801: add    rbp,0xe0
    0x2877808: mov    rdi,rbp
    0x287780b: call   1f0ee70 <eastl::vector<GameCore::City::PlayerIdentityPresence, eastl::allocator>::begin() const@plt>
    0x2877810: mov    rbx,rax
    0x2877813: mov    rdi,rbp
    0x2877816: call   1f00140 <eastl::vector<GameCore::City::PlayerIdentityPresence, eastl::allocator>::end() const@plt>
    0x287781b: mov    rbp,rax
    0x287781e: cmp    rbx,rbp
    0x2877821: je     287786e
    0x2877823: add    rbx,0x4
    0x2877827: lea    r12,[rsp+0x10]
    0x287782c: lea    r13,[rsp+0x8]
    0x2877831: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2877840: lea    r14,[rbx-0x4]
    0x2877844: cmp    DWORD PTR [rbx-0x4],r15d
    0x2877848: jne    2877855
    0x287784a: mov    rdi,r12
    0x287784d: mov    rsi,rbx
    0x2877850: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2877855: lea    rsi,[r14+0x4]
    0x2877859: mov    rdi,r13
    0x287785c: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2877861: add    rbx,0xc
    0x2877865: add    r14,0xc
    0x2877869: cmp    r14,rbp
    0x287786c: jne    2877840
    0x287786e: xor    esi,esi
    0x2877870: mov    rbp,QWORD PTR [rsp+0x20]
    0x2877875: mov    rdi,rbp
    0x2877878: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x287787d: lea    rbx,[rsp+0x18]
    0x2877882: xor    esi,esi
    0x2877884: mov    rdi,rbx
    0x2877887: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x287788c: lea    rdi,[rsp+0x8]
    0x2877891: mov    rsi,rbx
    0x2877894: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2877899: test   al,al
    0x287789b: je     28778e4
    0x287789d: lea    r15,[rsp+0x30]
    0x28778a2: lea    rsi,[rsp+0x10]
    0x28778a7: lea    rdx,[rsp+0x8]
    0x28778ac: mov    rdi,r15
    0x28778af: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x28778b4: lea    r14,[rsp+0x28]
    0x28778b9: mov    esi,0x64
    0x28778be: mov    rdi,r14
    0x28778c1: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x28778c6: lea    rbx,[rsp+0x18]
    0x28778cb: mov    rdi,rbx
    0x28778ce: mov    rsi,r15
    0x28778d1: mov    rdx,r14
    0x28778d4: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x28778d9: mov    rdi,rbp
    0x28778dc: mov    rsi,rbx
    0x28778df: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x28778e4: mov    rax,rbp
    0x28778e7: add    rsp,0x38
    0x28778eb: pop    rbx
    0x28778ec: pop    r12
    0x28778ee: pop    r13
    0x28778f0: pop    r14
    0x28778f2: pop    r15
    0x28778f4: pop    rbp
    0x28778f5: ret
    */
    throw "TODO: reconstruct 0x28777d0";
}
// XP2 pending 0x20a12f0
const GameCore::IdentityConversionOutcome c6::identity::CulturalIdentity::GetConversionOutcome() const {
    /* XP2 assembly
    0x20a12f0: mov    eax,DWORD PTR [rdi+0x208]
    0x20a12f6: ret
    */
    throw "TODO: reconstruct 0x20a12f0";
}
// XP2 pending 0x27132a0
const int c6::identity::CulturalIdentity::GetTurnsToConversion() const {
    /* XP2 assembly
    0x27132a0: mov    eax,DWORD PTR [rdi+0x20c]
    0x27132a6: ret
    */
    throw "TODO: reconstruct 0x27132a0";
}
// XP2 pending 0x2873560
void c6::identity::CulturalIdentity::HandleLogging(String::Basic sEventType) {
    /* XP2 assembly
    0x2873560: push   rbp
    0x2873561: push   r15
    0x2873563: push   r14
    0x2873565: push   r13
    0x2873567: push   r12
    0x2873569: push   rbx
    0x287356a: sub    rsp,0x68
    0x287356e: mov    rbp,rsi
    0x2873571: mov    rbx,rdi
    0x2873574: mov    rdi,QWORD PTR [rbx+0x98]
    0x287357b: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2873580: mov    edi,eax
    0x2873582: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2873587: mov    r15,rax
    0x287358a: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x287358f: mov    rcx,QWORD PTR [rax]
    0x2873592: mov    esi,0xa7b17ba7
    0x2873597: mov    rdi,rax
    0x287359a: call   QWORD PTR [rcx+0x48]
    0x287359d: mov    r14,rax
    0x28735a0: test   r14,r14
    0x28735a3: je     287373c
    0x28735a9: mov    rax,QWORD PTR [r14]
    0x28735ac: mov    rdi,r14
    0x28735af: call   QWORD PTR [rax+0x38]
    0x28735b2: test   al,al
    0x28735b4: je     287373c
    0x28735ba: mov    rax,QWORD PTR [r14]
    0x28735bd: mov    r12,QWORD PTR [rax+0x10]
    0x28735c1: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x28735c6: mov    rdi,rax
    0x28735c9: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x28735ce: mov    r13d,eax
    0x28735d1: mov    rdi,rbp
    0x28735d4: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x28735d9: mov    QWORD PTR [rsp+0x60],rax
    0x28735de: mov    rdi,QWORD PTR [rbx+0x98]
    0x28735e5: mov    rax,QWORD PTR [rdi]
    0x28735e8: call   QWORD PTR [rax+0x30]
    0x28735eb: mov    QWORD PTR [rsp+0x58],rax
    0x28735f0: mov    rdi,QWORD PTR [rbx+0x98]
    0x28735f7: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x28735fc: mov    DWORD PTR [rsp+0x2c],eax
    0x2873600: mov    rdi,r15
    0x2873603: call   1e93b50 <GameCore::Player::Instance::GetName() const@plt>
    0x2873608: mov    r15,rax
    0x287360b: mov    rdi,QWORD PTR [rbx+0x98]
    0x2873612: call   1fb9540 <GameCore::City::Instance::GetPopulation() const@plt>
    0x2873617: mov    QWORD PTR [rsp+0x50],rax
    0x287361c: lea    rbp,[rsp+0x30]
    0x2873621: xor    edx,edx
    0x2873623: mov    rdi,rbp
    0x2873626: mov    rsi,rbx
    0x2873629: call   1e071d0 <GameCore::City::CulturalIdentity::GetLogIdentity(unsigned int)@plt>
    0x287362e: mov    rdi,rbp
    0x2873631: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2873636: mov    rbp,rax
    0x2873639: lea    rdi,[rsp+0x20]
    0x287363e: mov    edx,0x1
    0x2873643: mov    rsi,rbx
    0x2873646: call   1e071d0 <GameCore::City::CulturalIdentity::GetLogIdentity(unsigned int)@plt>
    0x287364b: lea    rdi,[rsp+0x20]
    0x2873650: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2873655: mov    QWORD PTR [rsp+0x48],rax
    0x287365a: mov    QWORD PTR [rsp+0x38],rbp
    0x287365f: mov    QWORD PTR [rsp+0x40],r15
    0x2873664: lea    rdi,[rsp+0x18]
    0x2873669: mov    edx,0x2
    0x287366e: mov    rsi,rbx
    0x2873671: call   1e071d0 <GameCore::City::CulturalIdentity::GetLogIdentity(unsigned int)@plt>
    0x2873676: mov    ebp,r13d
    0x2873679: lea    rdi,[rsp+0x18]
    0x287367e: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2873683: mov    r15,rax
    0x2873686: mov    r13,r12
    0x2873689: lea    rdi,[rsp+0x10]
    0x287368e: mov    edx,0x3
    0x2873693: mov    rsi,rbx
    0x2873696: call   1e071d0 <GameCore::City::CulturalIdentity::GetLogIdentity(unsigned int)@plt>
    0x287369b: lea    rdi,[rsp+0x10]
    0x28736a0: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x28736a5: mov    r12,rax
    0x28736a8: lea    rdi,[rsp+0x8]
    0x28736ad: mov    edx,0x4
    0x28736b2: mov    rsi,rbx
    0x28736b5: call   1e071d0 <GameCore::City::CulturalIdentity::GetLogIdentity(unsigned int)@plt>
    0x28736ba: lea    rdi,[rsp+0x8]
    0x28736bf: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x28736c4: mov    rbx,rax
    0x28736c7: sub    rsp,0x8
    0x28736cb: lea    rsi,[rip+0x6ae48b]        # 2f21b5d <typeinfo name for GameCore::City::CulturalIdentity::GetIdentityPerTurnFromTradeRoutes() const::$_1+0x2ed>
    0x28736d2: mov    eax,0x0
    0x28736d7: mov    rdi,r14
    0x28736da: mov    edx,ebp
    0x28736dc: mov    rcx,QWORD PTR [rsp+0x68]
    0x28736e1: mov    r8,QWORD PTR [rsp+0x60]
    0x28736e6: mov    r9d,DWORD PTR [rsp+0x34]
    0x28736eb: push   rbx
    0x28736ec: push   r12
    0x28736ee: push   r15
    0x28736f0: push   QWORD PTR [rsp+0x68]
    0x28736f4: push   QWORD PTR [rsp+0x60]
    0x28736f8: push   QWORD PTR [rsp+0x80]
    0x28736ff: push   QWORD PTR [rsp+0x78]
    0x2873703: call   r13
    0x2873706: add    rsp,0x40
    0x287370a: lea    rdi,[rsp+0x8]
    0x287370f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2873714: lea    rdi,[rsp+0x10]
    0x2873719: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x287371e: lea    rdi,[rsp+0x18]
    0x2873723: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2873728: lea    rdi,[rsp+0x20]
    0x287372d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2873732: lea    rdi,[rsp+0x30]
    0x2873737: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x287373c: add    rsp,0x68
    0x2873740: pop    rbx
    0x2873741: pop    r12
    0x2873743: pop    r13
    0x2873745: pop    r14
    0x2873747: pop    r15
    0x2873749: pop    rbp
    0x287374a: ret
    0x287374b: mov    rbx,rax
    0x287374e: jmp    2873780
    0x2873750: mov    rbx,rax
    0x2873753: jmp    2873780
    0x2873755: mov    rbx,rax
    0x2873758: jmp    287378a
    0x287375a: mov    rbx,rax
    0x287375d: jmp    287378a
    0x287375f: mov    rbx,rax
    0x2873762: jmp    2873794
    0x2873764: mov    rbx,rax
    0x2873767: jmp    2873794
    0x2873769: mov    rbx,rax
    0x287376c: jmp    287379e
    0x287376e: mov    rbx,rax
    0x2873771: jmp    287379e
    0x2873773: mov    rbx,rax
    0x2873776: lea    rdi,[rsp+0x8]
    0x287377b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2873780: lea    rdi,[rsp+0x10]
    0x2873785: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x287378a: lea    rdi,[rsp+0x18]
    0x287378f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2873794: lea    rdi,[rsp+0x20]
    0x2873799: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x287379e: lea    rdi,[rsp+0x30]
    0x28737a3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x28737a8: mov    rdi,rbx
    0x28737ab: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2873560";
}
// XP2 pending 0x2877ee0
String::Basic c6::identity::CulturalIdentity::GetLogIdentity(uint iIndex) {
    /* XP2 assembly
    0x2877ee0: push   rbp
    0x2877ee1: push   r14
    0x2877ee3: push   rbx
    0x2877ee4: mov    ebp,edx
    0x2877ee6: mov    rbx,rsi
    0x2877ee9: mov    r14,rdi
    0x2877eec: lea    rsi,[rip+0x584e5f]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2877ef3: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2877ef8: add    rbx,0xe0
    0x2877eff: mov    rdi,rbx
    0x2877f02: call   1ed1240 <eastl::vector<GameCore::City::PlayerIdentityPresence, eastl::allocator>::size() const@plt>
    0x2877f07: cmp    eax,ebp
    0x2877f09: jbe    2877f37
    0x2877f0b: mov    rdi,rbx
    0x2877f0e: mov    esi,ebp
    0x2877f10: call   1e960a0 <eastl::vector<GameCore::City::PlayerIdentityPresence, eastl::allocator>::operator[](unsigned int) const@plt>
    0x2877f15: mov    ebx,DWORD PTR [rax]
    0x2877f17: lea    rdi,[rax+0x4]
    0x2877f1b: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2877f20: mov    ecx,eax
    0x2877f22: lea    rsi,[rip+0x6a9c5f]        # 2f21b88 <typeinfo name for GameCore::City::CulturalIdentity::GetIdentityPerTurnFromTradeRoutes() const::$_1+0x318>
    0x2877f29: xor    eax,eax
    0x2877f2b: mov    rdi,r14
    0x2877f2e: mov    edx,ebx
    0x2877f30: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2877f35: jmp    2877f46
    0x2877f37: lea    rsi,[rip+0x61e820]        # 2e9675e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x102e>
    0x2877f3e: mov    rdi,r14
    0x2877f41: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2877f46: mov    rax,r14
    0x2877f49: pop    rbx
    0x2877f4a: pop    r14
    0x2877f4c: pop    rbp
    0x2877f4d: ret
    0x2877f4e: jmp    2877f50
    0x2877f50: mov    rbx,rax
    0x2877f53: mov    rdi,r14
    0x2877f56: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2877f5b: mov    rdi,rbx
    0x2877f5e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2877ee0";
}
// XP2 pending 0x2877f70
AutoVariableString c6::identity::CulturalIdentity::toString() const {
    /* XP2 assembly
    0x2877f70: push   rbx
    0x2877f71: mov    rbx,rdi
    0x2877f74: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2877f79: mov    rax,rbx
    0x2877f7c: pop    rbx
    0x2877f7d: ret
    */
    throw "TODO: reconstruct 0x2877f70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::CulturalIdentity
// XP2 pending 0x2b341e0
c6::identity::Player::~Player() {
    /* XP2 assembly
    0x2b341e0: push   rbx
    0x2b341e1: mov    rbx,rdi
    0x2b341e4: lea    rdi,[rbx+0x1e8]
    0x2b341eb: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2b341f0: lea    rdi,[rbx+0x1d0]
    0x2b341f7: call   1e5a370 <FAutoVariable<int, GameCore::Player::CulturalIdentity>::~FAutoVariable()@plt>
    0x2b341fc: lea    rdi,[rbx+0x1b8]
    0x2b34203: call   1e0f300 <FAutoVariable<FixedPointT<8u>, GameCore::Player::CulturalIdentity>::~FAutoVariable()@plt>
    0x2b34208: lea    rdi,[rbx+0x1a0]
    0x2b3420f: call   1e0f300 <FAutoVariable<FixedPointT<8u>, GameCore::Player::CulturalIdentity>::~FAutoVariable()@plt>
    0x2b34214: lea    rdi,[rbx+0x188]
    0x2b3421b: call   1e0f300 <FAutoVariable<FixedPointT<8u>, GameCore::Player::CulturalIdentity>::~FAutoVariable()@plt>
    0x2b34220: lea    rdi,[rbx+0x170]
    0x2b34227: call   1e0f300 <FAutoVariable<FixedPointT<8u>, GameCore::Player::CulturalIdentity>::~FAutoVariable()@plt>
    0x2b3422c: lea    rdi,[rbx+0x158]
    0x2b34233: call   1e5a370 <FAutoVariable<int, GameCore::Player::CulturalIdentity>::~FAutoVariable()@plt>
    0x2b34238: lea    rdi,[rbx+0x140]
    0x2b3423f: call   1e5a370 <FAutoVariable<int, GameCore::Player::CulturalIdentity>::~FAutoVariable()@plt>
    0x2b34244: lea    rdi,[rbx+0x128]
    0x2b3424b: call   1e5a370 <FAutoVariable<int, GameCore::Player::CulturalIdentity>::~FAutoVariable()@plt>
    0x2b34250: lea    rdi,[rbx+0x110]
    0x2b34257: call   1e5a370 <FAutoVariable<int, GameCore::Player::CulturalIdentity>::~FAutoVariable()@plt>
    0x2b3425c: lea    rdi,[rbx+0xf8]
    0x2b34263: call   1e5a370 <FAutoVariable<int, GameCore::Player::CulturalIdentity>::~FAutoVariable()@plt>
    0x2b34268: lea    rdi,[rbx+0xe0]
    0x2b3426f: call   1e5a370 <FAutoVariable<int, GameCore::Player::CulturalIdentity>::~FAutoVariable()@plt>
    0x2b34274: lea    rdi,[rbx+0xc8]
    0x2b3427b: call   1e5a370 <FAutoVariable<int, GameCore::Player::CulturalIdentity>::~FAutoVariable()@plt>
    0x2b34280: lea    rdi,[rbx+0xb0]
    0x2b34287: call   1e0f300 <FAutoVariable<FixedPointT<8u>, GameCore::Player::CulturalIdentity>::~FAutoVariable()@plt>
    0x2b3428c: lea    rdi,[rbx+0x98]
    0x2b34293: call   1e5a370 <FAutoVariable<int, GameCore::Player::CulturalIdentity>::~FAutoVariable()@plt>
    0x2b34298: mov    rdi,rbx
    0x2b3429b: pop    rbx
    0x2b3429c: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
    throw "TODO: reconstruct 0x2b341e0";
}
// XP2 pending 0x2a6c060
AutoVariableString c6::identity::Player::toString() const {
    /* XP2 assembly
    0x2a6c060: push   rbp
    0x2a6c061: push   r15
    0x2a6c063: push   r14
    0x2a6c065: push   r13
    0x2a6c067: push   r12
    0x2a6c069: push   rbx
    0x2a6c06a: sub    rsp,0x48
    0x2a6c06e: mov    rbp,rsi
    0x2a6c071: mov    rbx,rdi
    0x2a6c074: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2a6c079: mov    esi,0x40
    0x2a6c07e: mov    rdi,rbx
    0x2a6c081: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2a6c086: mov    eax,DWORD PTR [rbp+0xa8]
    0x2a6c08c: mov    DWORD PTR [rsp+0xc],eax
    0x2a6c090: lea    rdi,[rbp+0xc0]
    0x2a6c097: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2a6c09c: cvtss2sd xmm0,xmm0
    0x2a6c0a0: movsd  QWORD PTR [rsp+0x28],xmm0
    0x2a6c0a6: mov    r15d,DWORD PTR [rbp+0xd8]
    0x2a6c0ad: mov    r12d,DWORD PTR [rbp+0xf0]
    0x2a6c0b4: mov    r13d,DWORD PTR [rbp+0x108]
    0x2a6c0bb: mov    eax,DWORD PTR [rbp+0x120]
    0x2a6c0c1: mov    QWORD PTR [rsp+0x40],rax
    0x2a6c0c6: mov    eax,DWORD PTR [rbp+0x138]
    0x2a6c0cc: mov    QWORD PTR [rsp+0x38],rax
    0x2a6c0d1: mov    eax,DWORD PTR [rbp+0x150]
    0x2a6c0d7: mov    QWORD PTR [rsp+0x30],rax
    0x2a6c0dc: mov    r14d,DWORD PTR [rbp+0x168]
    0x2a6c0e3: lea    rdi,[rbp+0x180]
    0x2a6c0ea: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2a6c0ef: cvtss2sd xmm0,xmm0
    0x2a6c0f3: movsd  QWORD PTR [rsp+0x20],xmm0
    0x2a6c0f9: lea    rdi,[rbp+0x198]
    0x2a6c100: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2a6c105: cvtss2sd xmm0,xmm0
    0x2a6c109: movsd  QWORD PTR [rsp+0x18],xmm0
    0x2a6c10f: lea    rdi,[rbp+0x1b0]
    0x2a6c116: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2a6c11b: cvtss2sd xmm0,xmm0
    0x2a6c11f: movsd  QWORD PTR [rsp+0x10],xmm0
    0x2a6c125: lea    rdi,[rbp+0x1c8]
    0x2a6c12c: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2a6c131: cvtss2sd xmm4,xmm0
    0x2a6c135: mov    ebp,DWORD PTR [rbp+0x1e0]
    0x2a6c13b: sub    rsp,0x8
    0x2a6c13f: lea    rsi,[rip+0x4ebaba]        # 2f57c00 <Serialization::CurrentVersion+0x208>
    0x2a6c146: mov    al,0x5
    0x2a6c148: mov    rdi,rbx
    0x2a6c14b: mov    edx,DWORD PTR [rsp+0x14]
    0x2a6c14f: movsd  xmm0,QWORD PTR [rsp+0x30]
    0x2a6c155: mov    ecx,r15d
    0x2a6c158: mov    r8d,r12d
    0x2a6c15b: mov    r9d,r13d
    0x2a6c15e: movsd  xmm1,QWORD PTR [rsp+0x28]
    0x2a6c164: movsd  xmm2,QWORD PTR [rsp+0x20]
    0x2a6c16a: movsd  xmm3,QWORD PTR [rsp+0x18]
    0x2a6c170: push   rbp
    0x2a6c171: push   r14
    0x2a6c173: push   QWORD PTR [rsp+0x48]
    0x2a6c177: push   QWORD PTR [rsp+0x58]
    0x2a6c17b: push   QWORD PTR [rsp+0x68]
    0x2a6c17f: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2a6c184: add    rsp,0x30
    0x2a6c188: mov    rax,rbx
    0x2a6c18b: add    rsp,0x48
    0x2a6c18f: pop    rbx
    0x2a6c190: pop    r12
    0x2a6c192: pop    r13
    0x2a6c194: pop    r14
    0x2a6c196: pop    r15
    0x2a6c198: pop    rbp
    0x2a6c199: ret
    0x2a6c19a: mov    rbp,rax
    0x2a6c19d: mov    rdi,rbx
    0x2a6c1a0: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a6c1a5: mov    rdi,rbp
    0x2a6c1a8: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2a6c060";
}
#endif // XP2 scaffold
