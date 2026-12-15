#include "GameCore/City/CulturalIdentity.hpp"

#include "GameCore/Player/Culture.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Trade.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace Simulation::Identity {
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

Int distance(const GameCore::Map::IInstance& map, PlotCoord from, PlotCoord to) {
    return map.GetPlotDistance(map.GetPlotIndex(from), map.GetPlotIndex(to));
}

PressureQuery query(const Context& w, const GameCore::City::CulturalIdentity& c) {
    return {w, c.owner, c.location, c.liberator};
}

}  // namespace

const GameCore::Player::CulturalIdentity* Context::find(Int id) const {
    const auto it = std::ranges::find(alive, id, &GameCore::Player::CulturalIdentity::id);
    return it == alive.end() ? nullptr : &*it;
}

const GameCore::Player::CulturalIdentity& Context::player(Int id) const {
    if (const auto* p = find(id)) return *p;
    const auto it = std::ranges::find(inactive, id, &GameCore::Player::CulturalIdentity::id);
    if (it != inactive.end()) return *it;
    throw std::invalid_argument("Missing identity player");
}

const GameCore::City::CulturalIdentity* Context::at(PlotCoord location) const {
    for (const auto* c : cities)
        if (c && c->location == location) return c;
    return nullptr;
}

}

namespace GameCore::City {

// Linux XP2 RVA 0x2713020
const Simulation::City& CulturalIdentity::GetCity() const { return city; }

} // namespace GameCore::City

namespace Simulation::Identity {

// Linux XP2 RVA 0x2a6b840
PlayerCulturalIdentity::PlayerCulturalIdentity() = default;

}

namespace GameCore::City {

void CulturalIdentity::BindArchive(Simulation::ArchiveSync* sync) {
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
    : Simulation::Identity::CulturalIdentityState(source), archive(this, "City::CulturalIdentity") {
    BindArchive(nullptr);
}

// Linux XP2 RVA 0x2872620
CulturalIdentity::CulturalIdentity(const Simulation::City& source, Simulation::Identity::Int id, Simulation::PlotCoord at, Simulation::Identity::Int original,
                                   Simulation::Identity::Int previous, Simulation::Identity::Int liberated_by, Simulation::Identity::Int starting_loyalty, Simulation::ArchiveSync* sync)
    : Simulation::Identity::CulturalIdentityState{source, id, at, original, previous, liberated_by},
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
void CulturalIdentity::Initialize(Simulation::Identity::Int starting_loyalty) {
    // Every registered field is assigned or opened for editing.
    for (auto& variable : archive.variables) variable.dirty = true;
    // The owning record supplies the immutable city reference at construction.
    loyalty_q8 = Simulation::Identity::q8(starting_loyalty);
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
Simulation::Identity::Int CulturalIdentity::GetMartialLawTarget() const {
    return martial_law_target;
}

// Linux XP2 RVA 0x2878da0
bool CulturalIdentity::IsMartialLaw() const {
    return GetMartialLawTarget() != -1;
}

// Linux XP2 RVA 0x28734e0
void CulturalIdentity::BeginMartialLaw(const Simulation::Initialization::Initializer& game, Simulation::Identity::Int previous) {
    if (previous != -1 && previous != owner && game.processor.players.at(previous).major)
        martial_law_target = previous;
}

// Linux XP2 RVA 0x2873540
void CulturalIdentity::EndMartialLaw() {
    martial_law_target = -1;
}

// Linux XP2 RVA 0x2002a90
Simulation::Identity::Int CulturalIdentity::GetLoyalty() const {
    return loyalty_q8;
}

// Linux XP2 RVA 0x1fe5bf0
Simulation::Identity::Int CulturalIdentity::GetLastLoyaltyChnage() const {
    return last_change_q8;
}

// Linux XP2 RVA 0x29077b0
Simulation::Identity::Int CulturalIdentity::GetTransferPlayer() const {
    return transfer_player;
}

// Linux XP2 RVA 0x2878fd0
Simulation::Identity::Int CulturalIdentity::GetExtraIdentityPerTurnPerCitizen() const {
    return extra_citizen_q8;
}

// Linux XP2 RVA 0x2876320
void CulturalIdentity::ChangeExtraIdentityPerTurnPerCitizen(Simulation::Identity::Int delta_q8) {
    extra_citizen_q8 = Simulation::Identity::add(extra_citizen_q8, delta_q8);
}

// Linux XP2 RVA 0x2713270
Simulation::Identity::Int CulturalIdentity::GetIdentityPerTurnFromModifiers() const {
    return per_turn_q8;
}

// Linux XP2 RVA 0x2877ea0
void CulturalIdentity::ChangeCountAlwaysLoyalFlags(const Simulation::Identity::Context& w, Simulation::Identity::Int delta) {
    always_loyal = Simulation::Identity::add(always_loyal, delta);
    for (auto& field : archive.variables)
        if (field.value == &always_loyal) field.dirty = true;
    RecalculateConversionTrends(w);
}

// Linux XP2 RVA 0x28763c0
void CulturalIdentity::ChangeIdentityPerTurnFromModifiers(const Simulation::Identity::Context& w, Simulation::Identity::Int delta_q8) {
    per_turn_q8 = Simulation::Identity::add(per_turn_q8, delta_q8);
    if (w.event) w.event(*this, 0x312df0f6, static_cast<Simulation::Identity::Int>(trend));
}

// Linux XP2 RVA 0x2877580
Simulation::Identity::Int CulturalIdentity::GetIdentityPressureFromAges(Simulation::Identity::Int target) const {
    return target == -1 ? 0 : std::max(0, age_q8);
}

// Linux XP2 RVA 0x28775e0
void CulturalIdentity::ChangeIdentityPressureFromAges(Simulation::Identity::Int delta_q8) {
    age_q8 = Simulation::Identity::add(age_q8, delta_q8);
}

// Linux XP2 RVA 0x2877620
Simulation::Identity::Int CulturalIdentity::GetIdentityPressureFromModifiers(Simulation::Identity::Int target) const {
    return target == -1 ? 0 : pressure_modifier_q8;
}

// Linux XP2 RVA 0x2877650
void CulturalIdentity::ChangeIdentityPressureFromModifiers(Simulation::Identity::Int delta_q8) {
    pressure_modifier_q8 = Simulation::Identity::add(pressure_modifier_q8, delta_q8);
}

} // namespace GameCore::City

namespace GameCore::Player {

// Linux XP2 RVA 0x2a6c640
const Instance& CulturalIdentity::GetPlayer() const {
    if (!parent) throw std::logic_error("Missing cultural identity parent");
    return *parent;
}

// Linux XP2 RVA 0x2a6be70
void CulturalIdentity::Initialize(const Instance& owner) {
    parent = &owner;
    id = GetPlayer().GetID();
    archive_id = ComponentID{static_cast<std::int16_t>(id), 0x2b, 0}.GetBits();
    Reset();
}

// Linux XP2 RVA 0x2a6bee0
void CulturalIdentity::Reset() {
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
void CulturalIdentity::Uninitialize() {
    archive_id = UINT32_MAX;
}

// Linux XP2 RVA 0x2a6c1d0
void CulturalIdentity::ChangeExtraCapitalPressureRadius(Simulation::Identity::Int delta) {
    extra_capital_radius = Simulation::Identity::add(extra_capital_radius, delta);
}

// Linux XP2 RVA 0x2a6c1f0
Simulation::Identity::Int CulturalIdentity::GetIdentityPerTurnForDomesticTradeRouteOrigin() const {
    return domestic_route_q8;
}

// Linux XP2 RVA 0x2a6c210
void CulturalIdentity::ChangeIdentityPerTurnForTradeRouteOrigin(Simulation::Identity::Int delta_q8) {
    domestic_route_q8 = Simulation::Identity::add(domestic_route_q8, delta_q8);
}

// Linux XP2 RVA 0x2879010
Simulation::Identity::Int CulturalIdentity::GetMartialLawModifier() const {
    return martial_law_modifier;
}

// Linux XP2 RVA 0x2428cb0
void CulturalIdentity::ChangeMartialLawModifier(Simulation::Identity::Int delta) {
    martial_law_modifier = Simulation::Identity::add(martial_law_modifier, delta);
}

// Linux XP2 RVA 0x28e11d0
Simulation::Identity::Int CulturalIdentity::GetPostCombatLocalLoyalty() const {
    return combat_local;
}

// Linux XP2 RVA 0x2428ce0
void CulturalIdentity::ChangePostCombatLocalLoyalty(Simulation::Identity::Int delta) {
    combat_local = Simulation::Identity::add(combat_local, delta);
}

// Linux XP2 RVA 0x28e11e0
Simulation::Identity::Int CulturalIdentity::GetPostCombatForeignLoyalty() const {
    return combat_foreign;
}

// Linux XP2 RVA 0x2428d00
void CulturalIdentity::ChangePostCombatForeignLoyalty(Simulation::Identity::Int delta) {
    combat_foreign = Simulation::Identity::add(combat_foreign, delta);
}

// Linux XP2 RVA 0x28e11f0
Simulation::Identity::Int CulturalIdentity::GetAdditionalGoldenAgePostCombatLoyalty() const {
    return combat_golden;
}

// Linux XP2 RVA 0x2428d20
void CulturalIdentity::ChangeAdditionalGoldenAgePostCombatLoyalty(Simulation::Identity::Int delta) {
    combat_golden = Simulation::Identity::add(combat_golden, delta);
}

// Linux XP2 RVA 0x28e0b80
Simulation::Identity::Int CulturalIdentity::GetPostPillageLocalLoyalty() const {
    return pillage_local;
}

// Linux XP2 RVA 0x2428d50
void CulturalIdentity::ChangePostPillageLocalLoyalty(Simulation::Identity::Int delta) {
    pillage_local = Simulation::Identity::add(pillage_local, delta);
}

// Linux XP2 RVA 0x28e0b90
Simulation::Identity::Int CulturalIdentity::GetPostPillageForeignLoyalty() const {
    return pillage_foreign;
}

// Linux XP2 RVA 0x2428d70
void CulturalIdentity::ChangePostPillageForeignLoyalty(Simulation::Identity::Int delta) {
    pillage_foreign = Simulation::Identity::add(pillage_foreign, delta);
}

// Linux XP2 RVA 0x2879300
bool CulturalIdentity::GetSkipFreeCityStep() const {
    return skip_free_city > 0;
}

// Linux XP2 RVA 0x242c8b0
void CulturalIdentity::ChangeGetSkipFreeCityStep(Simulation::Identity::Int delta) {
    skip_free_city = Simulation::Identity::add(skip_free_city, delta);
}

// Linux XP2 RVA 0x2879930
Simulation::Identity::Int CulturalIdentity::GetDomesticIdentityPerTurnFromNearbyGreatWorks() const {
    return domestic_work_q8;
}

// Linux XP2 RVA 0x242bde0
void CulturalIdentity::ChangeDomesticIdentityPerTurnFromNearbyGreatWorks(Simulation::Identity::Int delta_q8) {
    domestic_work_q8 = Simulation::Identity::add(domestic_work_q8, delta_q8);
}

// Linux XP2 RVA 0x2879950
Simulation::Identity::Int CulturalIdentity::GetForeignIdentityPerTurnFromNearbyGreatWorks() const {
    return foreign_work_q8;
}

// Linux XP2 RVA 0x242be20
void CulturalIdentity::ChangeForeignIdentityPerTurnFromNearbyGreatWorks(Simulation::Identity::Int delta_q8) {
    foreign_work_q8 = Simulation::Identity::add(foreign_work_q8, delta_q8);
}

// Linux XP2 RVA 0x2879e20
Simulation::Identity::Int CulturalIdentity::GetDomesticIdentityPerTurnFromNearbyWonders() const {
    return domestic_wonder_q8;
}

// Linux XP2 RVA 0x242be70
void CulturalIdentity::ChangeDomesticIdentityPerTurnFromNearbyWonders(Simulation::Identity::Int delta_q8) {
    domestic_wonder_q8 = Simulation::Identity::add(domestic_wonder_q8, delta_q8);
}

// Linux XP2 RVA 0x2879e40
Simulation::Identity::Int CulturalIdentity::GetForeignIdentityPerTurnFromNearbyWonders() const {
    return foreign_wonder_q8;
}

// Linux XP2 RVA 0x242beb0
void CulturalIdentity::ChangeForeignIdentityPerTurnFromNearbyWonders(Simulation::Identity::Int delta_q8) {
    foreign_wonder_q8 = Simulation::Identity::add(foreign_wonder_q8, delta_q8);
}

// Linux XP2 RVA 0x28793b0
bool CulturalIdentity::IsAlwaysLoyalCoastalHomeContinent() const {
    return loyal_coast > 0;
}

// Linux XP2 RVA 0x242c040
void CulturalIdentity::ChangeAlwaysLoyalCoastalHomeContinentCount(Simulation::Identity::Int delta) {
    loyal_coast = Simulation::Identity::add(loyal_coast, delta);
}

} // namespace GameCore::Player

namespace GameCore::City {

// Linux XP2 RVA 0x2879190
Simulation::Identity::Int CulturalIdentity::GetLoyaltyFromGreatWorksCitizen() const {
    return culture_citizens_per_work ? *culture_citizens_per_work : citizens_per_work;
}

} // namespace GameCore::City

namespace GameCore::Player {

// Linux XP2 RVA 0x2a6c1b0
Simulation::Identity::Int CulturalIdentity::GetCapitalPressureRadius(const Simulation::Identity::Rules& r) const {
    return std::max(0, Simulation::Identity::add(r.capital_radius, extra_capital_radius));
}

// Linux XP2 RVA 0x2a6c250
Simulation::Identity::Int CulturalIdentity::GetCivWideLoyaltyPerCivilian(const Simulation::Identity::Rules& r, bool has_parent) const {
    Simulation::Identity::Int result = Simulation::Identity::q8(r.pressure_base);
    if (!has_parent) return result;
    if (capital) result += capital->GetExtraIdentityPerTurnPerCitizen();
    Simulation::Identity::Int excess = excess_score;
    if (parent) {
        const auto& properties = GetPlayer().GetDynamicProperties();
        const auto it = properties.find(0xdee04aee);
        excess = it == properties.end() ? 0 : it->second.AsInt();
    }
    float score = static_cast<float>(excess);
    if (excess > 10) score = std::sqrt(score - 9.75f) + 9.5f;
    return result + Simulation::Identity::fixed(score * r.excess_score_multiplier);
}

} // namespace GameCore::Player

namespace GameCore::City {

// Linux XP2 RVA 0x28761b0
Simulation::Identity::Int CulturalIdentity::GetIdentityPerTurnPerCitizen(const Simulation::Identity::Context& w) const {
    const auto& p = w.player(owner);
    Simulation::Identity::Int result = p.GetCivWideLoyaltyPerCivilian(w.rules);
    if (p.capital) {
        result -= p.capital->GetExtraIdentityPerTurnPerCitizen();
        result += extra_citizen_q8;
    }
    if (capital) result += Simulation::Identity::q8(w.rules.pressure_capital);
    if (project_per_citizen && *project_per_citizen != 0) result += Simulation::Identity::fixed(*project_per_citizen);
    return result;
}

// Linux XP2 RVA 0x28771b0
Simulation::Identity::Int CulturalIdentity::GetIdentityPressureFromOwnership(const Simulation::Identity::Rules& r, Simulation::Identity::Int target) const {
    if (target == -1) return 0;
    const Simulation::Identity::Int pressure = owner == target ? (capital ? r.domestic_capital : r.domestic_city)
                                        : (capital ? r.foreign_capital : r.foreign_city);
    return std::max(0, Simulation::Identity::q8(pressure));
}

// Linux XP2 RVA 0x28772b0
Simulation::Identity::Int CulturalIdentity::GetIdentityPressureFromPopulation(const Simulation::Identity::Context& w, Simulation::PlotCoord target) const {
    if (!target.IsValid() || !w.map || GetCity().GetPopulation() <= 0) return 0;
    const Simulation::Identity::Int bonus = std::max(0, GetLoyaltyFromGreatWorksCitizen());
    const Simulation::Identity::Int count = Simulation::Identity::add(GetCity().GetPopulation(), static_cast<Simulation::Identity::Int>(std::int64_t{great_works} * bonus));
    Simulation::Identity::Int amount = Simulation::Identity::multiply(GetIdentityPerTurnPerCitizen(w), Simulation::Identity::q8(count));
    if (w.map->GetPlot(target)) {
        const auto* c = w.at(target);
        const Simulation::Identity::Int other = w.plot_owner ? w.plot_owner(target) : (c ? c->owner : -1);
        const auto* culture = w.player(owner).culture;
        if (other != -1 && other != owner && culture && culture->IsDominantOver(other)) {
            amount = static_cast<Simulation::Identity::Int>(std::int64_t{amount} * (100 + w.rules.dominance_percent) / 100);
        }
    }
    if (amount <= 0) return 0;
    const Simulation::Identity::Int d = Simulation::Identity::distance(*w.map, location, target);
    const Simulation::Identity::Int radius = w.rules.radius;
    if (d > radius || radius == 0) return 0;
    return std::max(0, Simulation::Identity::multiply(amount, Simulation::Identity::divide(radius - d, radius)));
}

// Linux XP2 RVA 0x27130a0
Simulation::Identity::Int CityIdentityPressure::GetIdentityPressureTotal() const {
    return ownership_q8 + population_q8 + age_q8 + modifiers_q8;
}

} // namespace GameCore::City

namespace Simulation::Identity {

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
void PressureQuery::VisitPlot(const GameCore::Map::IInstance::Plot* plot, Int& domestic_q8, Int& foreign_q8,
                              std::vector<GameCore::City::CityIdentityPressure>* details) const {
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

    GameCore::City::CityIdentityPressure record{source};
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
    std::vector<GameCore::City::CityIdentityPressure>* details, bool raw) const {
    if (owner == -1) return 0;
    Int domestic = 0, foreign = 0;
    const auto& r = world.rules;
    if (world.map && location.IsValid()) {
        world.map->IterateNeighbors(location.x, location.y, r.radius, [&](const GameCore::Map::IInstance::Plot* plot) {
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

}

namespace GameCore::City {

// Linux XP2 RVA 0x28757c0
Simulation::Identity::Int CulturalIdentity::GetIdentityPerTurnFromOwnership(const Simulation::Identity::Context& w) const {
    const auto* c = w.at(location);
    return Simulation::Identity::q8(c && c->owner == owner && c->capital ? w.rules.domestic_capital : w.rules.domestic_city);
}

// Linux XP2 RVA 0x2875860
Simulation::Identity::Int CulturalIdentity::GetIdentityPerTurnFromMartialLaw(const Simulation::Identity::Context& w) const {
    if (occupied) {
        for (const auto& d : districts)
            if (d.defensible && d.garrisoned)
                return Simulation::Identity::add(Simulation::Identity::q8(w.rules.martial_law), Simulation::Identity::q8(w.player(owner).GetMartialLawModifier()));
    }
    return 0;
}

// Linux XP2 RVA 0x2875980
Simulation::Identity::Int CulturalIdentity::GetIdentityPerTurnFromOccupation(const Simulation::Identity::Context& w) const {
    if (owner == original_owner || !w.find(original_owner)) return 0;
    const auto& r = w.rules;
    const Simulation::Identity::Int scale = Simulation::Identity::fixed(r.occupation_multiplier / 1000.0f);
    const Simulation::Identity::Int penalty = Simulation::Identity::multiply(Simulation::Identity::q8(grievances), scale);
    return -std::min(Simulation::Identity::q8(r.occupation_max), std::max(Simulation::Identity::q8(r.occupation_min), penalty));
}

// Linux XP2 RVA 0x2875ae0
Simulation::Identity::Int CulturalIdentity::GetIdentityPerTurnFromStarvation(const Simulation::Identity::Context& w) const {
    if (w.player(owner).free_cities || !w.food_yield_q8) return 0;
    const Simulation::Identity::Int turns_left = Growth::GetTurnsUntilStarvation(GetCity(), w.food_yield_q8(*this), w.economic);
    return turns_left == -1 ? 0 : Simulation::Identity::q8(w.rules.starvation);
}

// Linux XP2 RVA 0x2878760
void CulturalIdentity::VisitOutgoingRoute(const GameCore::Trade::Route& route, Simulation::Identity::Int rate_q8, Simulation::Identity::Int& total_q8) const {
    if (route.GetDestinationCity().owner == owner) total_q8 = Simulation::Identity::add(total_q8, rate_q8);
}

// Linux XP2 RVA 0x2875b90
Simulation::Identity::Int CulturalIdentity::GetIdentityPerTurnFromTradeRoutes(const Simulation::Identity::Context& w) const {
    const Simulation::Identity::Int per_route = w.player(owner).GetIdentityPerTurnForDomesticTradeRouteOrigin();
    if (!per_route) return 0;
    Simulation::Identity::Int result = 0;
    if (w.routes && trade_city) {
        trade_city->IterateOutgoingRoutes(w.routes, [&](const GameCore::Trade::Route& route) {
            VisitOutgoingRoute(route, per_route, result);
        });
    } else {
        for (Simulation::Identity::Int destination : outgoing_destinations)
            if (destination == owner) result = Simulation::Identity::add(result, per_route);
    }
    return result;
}

// Linux XP2 RVA 0x2875c80
Simulation::Identity::Int CulturalIdentity::GetIdentityPerTurnFromGovernor() const {
    return Simulation::Identity::q8(assigned_governor_pressure.value_or(0));
}

} // namespace GameCore::City

namespace Simulation::Identity {

// Linux XP2 RVA 0x2be3680
Int Rules::GetHappinessIdentityPerTurnChange(Happiness level) const {
    const auto index = static_cast<std::size_t>(level);
    return index < happiness.size() ? happiness[index].value_or(0) : 0;
}

}

namespace GameCore::City {

// Linux XP2 RVA 0x2875ce0
Simulation::Identity::Int CulturalIdentity::GetIdentityPerTurnFromHappiness(const Simulation::Identity::Context& w) const {
    if (w.player(owner).free_cities) return 0;
    const auto level = w.amenities ? Growth::GetHappiness(city, w.amenities(*this), w.economic)
                                   : Simulation::Happiness::Content;
    return Simulation::Identity::q8(w.rules.GetHappinessIdentityPerTurnChange(level));
}

// Linux XP2 RVA 0x2875d60
Simulation::Identity::Int CulturalIdentity::GetIdentityPerTurnFromReligion(const Simulation::Identity::Context& w) const {
    const Simulation::Identity::Int founded = w.player(owner).founded_religion;
    if (founded == -1 || founded == 0 || majority_religion == -1 || majority_religion == 0)
        return 0;
    return Simulation::Identity::q8(founded == majority_religion ? w.rules.matching_religion : w.rules.mismatching_religion);
}

// Linux XP2 RVA 0x2875e20
Simulation::Identity::Int CulturalIdentity::GetIdentityPerTurnFromInfluenceTokens(const Simulation::Identity::Context& w) const {
    if (!city_state || !w.rules.per_token) return 0;
    return Simulation::Identity::q8(w.rules.per_token * w.player(owner).most_tokens);
}

// Linux XP2 RVA 0x2875eb0
Simulation::Identity::Int CulturalIdentity::GetIdentityPerTurnFromFreeCities(const Simulation::Identity::Context& w) const {
    return w.player(owner).free_cities ? Simulation::Identity::q8(w.rules.free_city) : 0;
}

// Linux XP2 RVA 0x2875ef0
Simulation::Identity::Int CulturalIdentity::GetIdentityPerTurnFromCityStates(const Simulation::Identity::Context& w) const {
    return w.player(owner).minor ? Simulation::Identity::q8(w.rules.city_state) : 0;
}

// Linux XP2 RVA 0x2875f30
Simulation::Identity::Int CulturalIdentity::GetIdentityPerTurnFromOriginalOwnership(const Simulation::Identity::Context& w) const {
    return w.player(owner).free_cities ? Simulation::Identity::q8(w.rules.original_owner) : 0;
}

// Linux XP2 RVA 0x2875f80
Simulation::Identity::Int CulturalIdentity::GetIdentityPerTurnFromOwnershipBeforeOccupation(const Simulation::Identity::Context& w) const {
    return w.player(owner).free_cities ? Simulation::Identity::q8(w.rules.before_occupation) : 0;
}

// Linux XP2 RVA 0x2875fd0
Simulation::Identity::Int CulturalIdentity::GetIdentityPerTurnFromCapitalRadius(const Simulation::Identity::Context& w, Simulation::Identity::Int source) const {
    const auto& p = w.player(source);
    if (!w.map || !p.capital || !location.IsValid()) return 0;
    const Simulation::Identity::Int d = Simulation::Identity::distance(*w.map, location, p.capital->location);
    const Simulation::Identity::Int radius = p.GetCapitalPressureRadius(w.rules);
    if (d <= w.rules.minimum_radius) return Simulation::Identity::q8(w.rules.capital_max);
    if (d > radius || radius <= 0) return 0;
    const Simulation::Identity::Int pressure = Simulation::Identity::multiply(256 - Simulation::Identity::divide(d, radius), Simulation::Identity::q8(w.rules.capital_max));
    return std::max(Simulation::Identity::q8(w.rules.capital_min), pressure);
}

} // namespace GameCore::City

namespace Simulation::Identity {

namespace {

template<class Calculate>
Int nearby(const Context& w, Int source, Calculate calculate) {
    if (source != -1) return calculate(w.player(source));
    Int total = 0;
    for (const auto& p : w.alive) total += calculate(p);
    return total;
}

}  // namespace

}

namespace GameCore::City {

// Linux XP2 RVA 0x28743d0
Simulation::Identity::Int CulturalIdentity::GetIdentityPerTurnFromNearbyGovernors(
    const Simulation::Identity::Context& w, Simulation::Identity::Int source, Simulation::Identity::Nearby* details) const {
    if (details) details->clear();
    if (owner == -1) return 0;
    return Simulation::Identity::nearby(w, source, [&](const GameCore::Player::CulturalIdentity& p) { return GovernorPressure(w, p, details); });
}

// Linux XP2 RVA 0x2876440
Simulation::Identity::Int CulturalIdentity::GovernorPressure(const Simulation::Identity::Context& w, const GameCore::Player::CulturalIdentity& p, Simulation::Identity::Nearby* details) const {
    if (Simulation::Identity::query(w, *this).CanIgnoreIdentityPressureFromPlayer(p.id) || p.id == liberator) return 0;
    const auto* target = w.at(location);
    if (target && target->HasBeenRejectedByPlayer(p.id)) return 0;
    const bool domestic = owner == p.id;
    if (!domestic && Simulation::Identity::contains(w.player(owner).teammates, p.id)) return 0;
    Simulation::Identity::Int total = 0;
    bool used = false;
    for (const auto& g : p.governors) {
        if (!g.assigned || !w.map || Simulation::Identity::distance(*w.map, g.assigned->location, location) > w.rules.radius)
            continue;
        Simulation::Identity::Int amount = domestic ? g.domestic : g.foreign;
        const Simulation::Identity::Int once = domestic ? g.domestic_once : g.foreign_once;
        if (!used && once) {
            amount += once;
            used = true;
        }
        if (details) details->push_back({g.assigned, p.id, Simulation::Identity::q8(amount)});
        total += Simulation::Identity::q8(amount);
    }
    return total;
}

// Linux XP2 RVA 0x2874510
Simulation::Identity::Int CulturalIdentity::GetIdentityPerTurnFromNearbyGreatWorks(
    const Simulation::Identity::Context& w, Simulation::Identity::Int source, Simulation::Identity::Nearby* details) const {
    if (details) details->clear();
    if (owner == -1 || !w.map || !location.IsValid()) return 0;
    return Simulation::Identity::nearby(w, source, [&](const GameCore::Player::CulturalIdentity& p) { return GreatWorkPressure(w, p, details); });
}

} // namespace GameCore::City

namespace Simulation::Identity {

namespace {

Int collection_pressure(const Context& w, const GameCore::City::CulturalIdentity& target, const GameCore::Player::CulturalIdentity& p,
                        Int GameCore::City::CulturalIdentity::*count, Int radius, Int rate, Nearby* details) {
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

}

namespace GameCore::City {

// Linux XP2 RVA 0x28766b0
Simulation::Identity::Int CulturalIdentity::GreatWorkPressure(const Simulation::Identity::Context& w, const GameCore::Player::CulturalIdentity& p, Simulation::Identity::Nearby* details) const {
    if (Simulation::Identity::query(w, *this).CanIgnoreIdentityPressureFromPlayer(p.id) || p.id == liberator) return 0;
    if (p.id != owner && !Simulation::Identity::contains(p.met, owner)) return 0;
    const Simulation::Identity::Int domestic = p.GetDomesticIdentityPerTurnFromNearbyGreatWorks();
    const Simulation::Identity::Int foreign = p.GetForeignIdentityPerTurnFromNearbyGreatWorks();
    if (!domestic && !foreign) return 0;
    const Simulation::Identity::Int rate = p.id == owner ? domestic : foreign;
    return Simulation::Identity::collection_pressure(w, *this, p, &CulturalIdentity::great_works,
                               w.rules.great_work_radius, rate, details);
}

// Linux XP2 RVA 0x2874640
Simulation::Identity::Int CulturalIdentity::GetIdentityPerTurnFromNearbyWonders(
    const Simulation::Identity::Context& w, Simulation::Identity::Int source, Simulation::Identity::Nearby* details) const {
    if (details) details->clear();
    if (owner == -1) return 0;
    return Simulation::Identity::nearby(w, source, [&](const GameCore::Player::CulturalIdentity& p) { return WonderPressure(w, p, details); });
}

// Linux XP2 RVA 0x2876990
Simulation::Identity::Int CulturalIdentity::WonderPressure(const Simulation::Identity::Context& w, const GameCore::Player::CulturalIdentity& p, Simulation::Identity::Nearby* details) const {
    if (Simulation::Identity::query(w, *this).CanIgnoreIdentityPressureFromPlayer(p.id) || p.id == liberator) return 0;
    if (!p.major || (p.id != owner && !Simulation::Identity::contains(p.met, owner))) return 0;
    const Simulation::Identity::Int rate = p.id == owner ? p.GetDomesticIdentityPerTurnFromNearbyWonders()
                                   : p.GetForeignIdentityPerTurnFromNearbyWonders();
    if (!rate) return 0;
    return Simulation::Identity::collection_pressure(w, *this, p, &CulturalIdentity::wonders,
                               w.rules.wonder_radius, rate, details);
}

// Linux XP2 RVA 0x2876e40
bool CulturalIdentity::IsAlwaysFullyLoyalAtLocation(const Simulation::Identity::Context& w) const {
    if (owner == -1 || owner != original_owner) return false;
    const auto& p = w.player(owner);
    if (!p.IsAlwaysLoyalCoastalHomeContinent() || !w.map || !w.map->GetPlot(location)) return false;
    if (!(w.coastal_land ? w.coastal_land(location) : coastal)) return false;
    return (w.continent ? w.continent(location) : continent) == p.home_continent;
}

// Linux XP2 RVA 0x2874770
bool CulturalIdentity::IsAlwaysFullyLoyal(const Simulation::Identity::Context& w) const {
    return always_loyal > 0 || IsAlwaysFullyLoyalAtLocation(w);
}

// Linux XP2 RVA 0x2876ed0
Simulation::Identity::Int CulturalIdentity::CalculateIdentityPerTurnAtLocation(const Simulation::Identity::Context& w, Simulation::Identity::Int owner, Simulation::Identity::Int source,
                                                       Simulation::PlotCoord location) {
    if (source == -1 || !w.find(source)) return 0;
    // Share the location queries without inserting a city into the pressure scan.
    const Simulation::City vacant{0, 0};
    const CulturalIdentity site{vacant, owner, location};
    Simulation::Identity::Int result = 0;
    if (source == owner) {
        result = site.GetIdentityPerTurnFromOwnership(w);
        result = Simulation::Identity::add(result, site.GetIdentityPerTurnFromFreeCities(w));
        result = Simulation::Identity::add(result, site.GetIdentityPerTurnFromCityStates(w));
    }
    result = Simulation::Identity::add(result, site.GetIdentityPerTurnFromCapitalRadius(w, source));
    result = Simulation::Identity::add(result, site.GetIdentityPerTurnFromNearbyGovernors(w, source));
    result = Simulation::Identity::add(result, site.GetIdentityPerTurnFromNearbyGreatWorks(w, source));
    return Simulation::Identity::add(result, site.GetIdentityPerTurnFromNearbyWonders(w, source));
}

// Linux XP2 RVA 0x2876c90
Simulation::Identity::Int CulturalIdentity::CalculateLoyaltyPerTurnAtPlot(const Simulation::Identity::Context& w, Simulation::Identity::Int owner, Simulation::PlotCoord location,
                                                   bool assume_owner) {
    const Simulation::City vacant{0, 0};
    CulturalIdentity site{vacant, owner, location, owner};
    if (const auto* current = w.at(location)) {
        site.coastal = current->coastal;
        site.continent = current->continent;
    }
    if (site.IsAlwaysFullyLoyalAtLocation(w)) return Simulation::Identity::q8(w.rules.maximum);
    Simulation::Identity::Int result = 0;
    for (const auto& player : w.alive) {
        const Simulation::Identity::Int amount = CalculateIdentityPerTurnAtLocation(w, owner, player.id, location);
        if (amount) result = Simulation::Identity::add(result, player.id == owner ? amount :
            static_cast<Simulation::Identity::Int>(0u - static_cast<std::uint32_t>(amount)));
    }
    const Simulation::Identity::PressureQuery pressure{w, owner, location, -1, assume_owner};
    return Simulation::Identity::add(result, pressure.GetLoyaltyPerTurnFromIdentityPressureRatio());
}

// Linux XP2 RVA 0x28752f0
Simulation::Identity::Int CulturalIdentity::CalculateIdentityPerTurn(const Simulation::Identity::Context& w, Simulation::Identity::Int source) const {
    if (source == -1 || !w.find(source)) return 0;
    Simulation::Identity::Int result = 0;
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
Simulation::Identity::Int CulturalIdentity::CalculateLoyaltyPerTurn(const Simulation::Identity::Context& w) const {
    Simulation::Identity::Int result = 0;
    for (const auto& p : w.alive) {
        const Simulation::Identity::Int amount = CalculateIdentityPerTurn(w, p.id);
        result += p.id == owner ? amount : -amount;
    }
    return result + Simulation::Identity::query(w, *this).GetLoyaltyPerTurnFromIdentityPressureRatio();
}

// Linux XP2 RVA 0x2877690
Simulation::Identity::Int CulturalIdentity::GetAccumulatedIdentity(const Simulation::Identity::Context& w, Simulation::Identity::Int player) const {
    if (!w.player(owner).free_cities) return 0;
    const auto it = std::ranges::find(accumulated, player, &Simulation::Identity::Presence::player);
    return it == accumulated.end() ? 0 : it->amount_q8;
}

// Linux XP2 RVA 0x28777d0
Simulation::Identity::Int CulturalIdentity::GetAccumulatedIdentityPercent(Simulation::Identity::Int player) const {
    Simulation::Identity::Int amount = 0, total = 0;
    for (const auto& row : accumulated) {
        if (row.player == player) amount = Simulation::Identity::add(amount, row.amount_q8);
        total = Simulation::Identity::add(total, row.amount_q8);
    }
    return total > 0 ? Simulation::Identity::multiply(Simulation::Identity::divide(amount, total), Simulation::Identity::q8(100)) : 0;
}

// Linux XP2 RVA 0x28734c0
void CulturalIdentity::ResetAccumulatedIdentity() {
    accumulated.clear();
}

// Linux XP2 RVA 0x28787b0
bool CulturalIdentity::MatchesAccumulation(Simulation::Identity::Int player, const Simulation::Identity::Presence& row) {
    return row.player == player;
}

// Linux XP2 RVA 0x2874280
void CulturalIdentity::ChangeAccumulatedIdentity(const Simulation::Identity::Context& w, Simulation::Identity::Int player, Simulation::Identity::Int delta_q8) {
    if (!w.player(owner).free_cities || !w.player(player).major) return;
    const auto it = std::ranges::find_if(accumulated, [player](const Simulation::Identity::Presence& row) {
        return MatchesAccumulation(player, row);
    });
    if (it != accumulated.end()) {
        if (!it->rejected) it->amount_q8 = std::max(0, Simulation::Identity::add(it->amount_q8, delta_q8));
    } else if (delta_q8 > 0) {
        accumulated.push_back({player, delta_q8, false});
    }
}

// Linux XP2 RVA 0x28787c0
bool CulturalIdentity::MatchesRejectionQuery(Simulation::Identity::Int player, const Simulation::Identity::Presence& row) {
    return row.player == player;
}

// Linux XP2 RVA 0x2877ce0
bool CulturalIdentity::HasBeenRejectedByPlayer(Simulation::Identity::Int player) const {
    const auto it = std::ranges::find_if(accumulated, [player](const Simulation::Identity::Presence& row) {
        return MatchesRejectionQuery(player, row);
    });
    return it != accumulated.end() && it->rejected;
}

// Linux XP2 RVA 0x28787d0
bool CulturalIdentity::MatchesRejectionUpdate(Simulation::Identity::Int player, const Simulation::Identity::Presence& row) {
    return row.player == player;
}

// Linux XP2 RVA 0x2877d90
void CulturalIdentity::DoRejectedByPlayer(const Simulation::Identity::Context& w, Simulation::Identity::Int player) {
    const auto it = std::ranges::find_if(accumulated, [player](const Simulation::Identity::Presence& row) {
        return MatchesRejectionUpdate(player, row);
    });
    if (it == accumulated.end()) accumulated.push_back({player, 0, true});
    else *it = {player, 0, true};
    RecalculateConversionTrends(w);
}

} // namespace GameCore::City

namespace Simulation::Identity {

namespace {

// Both transfer selection and Free City accumulation ask for the individual
// sources. The ratio itself is never used in either sum.
template<class Add>
void collect(const Context& w, const GameCore::City::CulturalIdentity& c, Add add) {
    std::vector<GameCore::City::CityIdentityPressure> records;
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

}

namespace GameCore::City {

// Linux XP2 RVA 0x2874b60
Simulation::Identity::Int CulturalIdentity::GetPotentialTransferPlayer(const Simulation::Identity::Context& w) const {
    Simulation::Identity::Int winner = -1, best = 0;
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

    std::vector<Simulation::Identity::Presence> totals;
    for (const auto& p : w.alive)
        if (p.major) totals.push_back({p.id, 0, false});
    Simulation::Identity::collect(w, *this, [&](Simulation::Identity::Int id, Simulation::Identity::Int amount) {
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
void CulturalIdentity::RecalculateConversionTrends(const Simulation::Identity::Context& w) {
    const Simulation::Identity::Trend previous = trend;
    const Simulation::Identity::Int previous_turns = turns;
    const Simulation::Identity::Int rate = IsAlwaysFullyLoyal(w) ? 0 : CalculateLoyaltyPerTurn(w);
    if (rate == 0) {
        trend = Simulation::Identity::Trend::steady;
        turns = -1;
    } else {
        trend = rate > 0 ? Simulation::Identity::Trend::rising : Simulation::Identity::Trend::falling;
        const Simulation::Identity::Int remaining = rate > 0 ? Simulation::Identity::q8(w.rules.maximum) - GetLoyalty() : GetLoyalty();
        const auto duration = std::abs(std::int64_t{Simulation::Identity::divide(remaining, rate)});
        turns = static_cast<Simulation::Identity::Int>((duration + 255) / 256);
    }
    if ((trend != previous || turns != previous_turns) && GetLoyalty() > 0 && w.event)
        w.event(*this, 0x0242e68c, static_cast<Simulation::Identity::Int>(trend));
}

// Linux XP2 RVA 0x28747e0
void CulturalIdentity::ChangeLoyalty(const Simulation::Identity::Context& w, Simulation::Identity::Int delta_q8) {
    if (!delta_q8) return;
    loyalty_q8 = Simulation::Identity::add(loyalty_q8, delta_q8);
    last_change_q8 = delta_q8;
    loyalty_q8 = std::min(loyalty_q8, Simulation::Identity::q8(w.rules.maximum));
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
void CulturalIdentity::DoTurnActivate(const Simulation::Identity::Context& w) {
    if (w.player(owner).free_cities) {
        Simulation::Identity::collect(w, *this, [&](Simulation::Identity::Int id, Simulation::Identity::Int amount) { ChangeAccumulatedIdentity(w, id, amount); });
    }
    const Simulation::Identity::Int before = GetLoyalty();
    const Simulation::Identity::Trend previous = trend;
    if (IsAlwaysFullyLoyal(w)) {
        ChangeLoyalty(w, Simulation::Identity::q8(w.rules.maximum) - GetLoyalty());
        trend = Simulation::Identity::Trend::steady;
        turns = -1;
    } else {
        ChangeLoyalty(w, CalculateLoyaltyPerTurn(w));
        const Simulation::Identity::Int level = Growth::GetLoyaltyLevel(GetLoyalty());
        if (cached_level != level) cached_level = level;
    }
    RecalculateConversionTrends(w);
    const Simulation::Identity::Int quarter = Simulation::Identity::q8(w.rules.maximum / 4);
    if ((trend != previous && trend == Simulation::Identity::Trend::falling) ||
        (before > quarter && GetLoyalty() <= quarter)) {
        if (w.notify) w.notify(*this, 0x8d5c2ec4);
    }
}

// Linux XP2 RVA 0x2872f00
void CulturalIdentity::DoCityCreated(const Simulation::Identity::Context& w) {
    RecalculateConversionTrends(w);
}

// Linux XP2 RVA 0x28737b0
void CulturalIdentity::DoCityUnitChanged(const Simulation::Identity::Context& w) {
    RecalculateConversionTrends(w);
}

// Linux XP2 RVA 0x28737c0
void CulturalIdentity::DoCityKept(const Simulation::Identity::Context& w) {
    RecalculateConversionTrends(w);
}

// Linux XP2 RVA 0x28737d0
void CulturalIdentity::DoGovernorChanged(const Simulation::Identity::Context& w) {
    RecalculateConversionTrends(w);
}

// XP2 pending 0x287ec60
void CityIdentityPressure::Construct() {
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
    ::xp2::unimplemented(0x287ec60);
}

// XP2 pending 0x287eec0
GameCore::City::CityIdentityPressure & CityIdentityPressure::Assign(const GameCore::City::CityIdentityPressure &) {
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
    ::xp2::unimplemented(0x287eec0);
}

// XP2 pending 0x287f070
GameCore::City::CityIdentityPressure & CityIdentityPressure::Assign(GameCore::City::CityIdentityPressure &&) {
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
    ::xp2::unimplemented(0x287f070);
}

// Linux XP2 RVA 0x20a12f0
const GameCore::IdentityConversionOutcome CulturalIdentity::GetConversionOutcome() const {
    return static_cast<GameCore::IdentityConversionOutcome>(trend);
}

// Linux XP2 RVA 0x27132a0
const int CulturalIdentity::GetTurnsToConversion() const {
    return turns;
}

// XP2 pending 0x2873560
void CulturalIdentity::HandleLogging(String::Basic sEventType) {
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
    ::xp2::unimplemented(0x2873560);
}

// XP2 pending 0x2877ee0
String::Basic CulturalIdentity::GetLogIdentity(unsigned int iIndex) {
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
    ::xp2::unimplemented(0x2877ee0);
}

// XP2 pending 0x2877f70
AutoVariableString CulturalIdentity::toString() const {
    /* XP2 assembly
    0x2877f70: push   rbx
    0x2877f71: mov    rbx,rdi
    0x2877f74: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2877f79: mov    rax,rbx
    0x2877f7c: pop    rbx
    0x2877f7d: ret
    */
    ::xp2::unimplemented(0x2877f70);
}

} // namespace GameCore::City

namespace GameCore::Player {

// XP2 pending 0x2a6c060
AutoVariableString CulturalIdentity::toString() const {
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
    ::xp2::unimplemented(0x2a6c060);
}

// XP2 pending 0x2b341e0
void CulturalIdentity::Destruct() {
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
    ::xp2::unimplemented(0x2b341e0);
}

} // namespace GameCore::Player
