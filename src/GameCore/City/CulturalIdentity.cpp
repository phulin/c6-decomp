#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/Player/Processor.hpp"
#include "Serialization/MessageStream.hpp"

#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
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

GameCore::Player::CityID city_id(const GameCore::City::CulturalIdentity& source) {
    // Standalone population views have an owner but no roster object ID.
    const auto& growth = source.GetCity().growth;
    if (!growth.parent) return {GameCore::PlayerTypes(source.owner), UINT32_MAX};
    const auto id = growth.GetCity().GetComponentID();
    return {GameCore::PlayerTypes(id.GetOwner()), id.GetID()};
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

namespace GameCore::Player {

// Linux XP2 RVA 0x2a6b840
CulturalIdentity::CulturalIdentity(int player, Simulation::ArchiveSync* sync)
    : m_syncArchive(*this, "Player::CulturalIdentity", sync), id(player) {}

// Linux XP2 RVA 0x2b341e0
CulturalIdentity::~CulturalIdentity() = default;

// Pressure snapshots own their field addresses and do not join the source's sync manager.
CulturalIdentity::CulturalIdentity(const CulturalIdentity& source) : CulturalIdentity() {
    *this = source;
}

CulturalIdentity& CulturalIdentity::operator=(const CulturalIdentity& source) {
    if (this == &source) return *this;
    m_iExtraCapitalPressureRadius.m_value = source.m_iExtraCapitalPressureRadius.m_value;
    m_xIdentityPerTurnForDomesticTradeRouteOrigin.m_value = source.m_xIdentityPerTurnForDomesticTradeRouteOrigin.m_value;
    m_iMartialLawModifier.m_value = source.m_iMartialLawModifier.m_value;
    m_iPostCombatForeignLoyalty.m_value = source.m_iPostCombatForeignLoyalty.m_value;
    m_iPostCombatLocalLoyalty.m_value = source.m_iPostCombatLocalLoyalty.m_value;
    m_iAdditionalGoldenAgePostCombatLoyalty.m_value = source.m_iAdditionalGoldenAgePostCombatLoyalty.m_value;
    m_iPostPillageForeignLoyalty.m_value = source.m_iPostPillageForeignLoyalty.m_value;
    m_iPostPillageLocalLoyalty.m_value = source.m_iPostPillageLocalLoyalty.m_value;
    m_iGetSkipFreeCityStep.m_value = source.m_iGetSkipFreeCityStep.m_value;
    m_xForeignIdentityPerTurnFromNearbyGreatWorks.m_value = source.m_xForeignIdentityPerTurnFromNearbyGreatWorks.m_value;
    m_xDomesticIdentityPerTurnFromNearbyGreatWorks.m_value = source.m_xDomesticIdentityPerTurnFromNearbyGreatWorks.m_value;
    m_xForeignIdentityPerTurnFromNearbyWonders.m_value = source.m_xForeignIdentityPerTurnFromNearbyWonders.m_value;
    m_xDomesticIdentityPerTurnFromNearbyWonders.m_value = source.m_xDomesticIdentityPerTurnFromNearbyWonders.m_value;
    m_iAlwaysLoyalCoastalHomeContinentCount.m_value = source.m_iAlwaysLoyalCoastalHomeContinentCount.m_value;
    m_pkPlayer = source.m_pkPlayer;
    id = source.id;
    major = source.major;
    minor = source.minor;
    free_cities = source.free_cities;
    home_continent = source.home_continent;
    cultural_ally = source.cultural_ally;
    met = source.met;
    teammates = source.teammates;
    culture = source.culture;
    governors = source.governors;
    capital = source.capital;
    excess_score = source.excess_score;
    founded_religion = source.founded_religion;
    most_tokens = source.most_tokens;
    free_city_factor = source.free_city_factor;
    extra_starting_population_off_continent = source.extra_starting_population_off_continent;
    m_syncArchive.SetID(source.m_syncArchive.GetID());
    return *this;
}

int CulturalIdentity::ExtraCapitalPressureRadius() const { return m_iExtraCapitalPressureRadius.m_value; }
int CulturalIdentity::SkipFreeCityCount() const { return m_iGetSkipFreeCityStep.m_value; }
int CulturalIdentity::AlwaysLoyalCoastalHomeContinentCount() const { return m_iAlwaysLoyalCoastalHomeContinentCount.m_value; }

void CulturalIdentity::ReadFields(std::istream& in, int version) {
    const auto field = [&](int& value, int since) {
        if (version >= since) Simulation::MessageStream::Read(in, value);
        else value = 0;
    };
    Simulation::MessageStream::Read(in, m_iExtraCapitalPressureRadius.edit());
    field(m_xIdentityPerTurnForDomesticTradeRouteOrigin.edit().raw, 2);
    field(m_iMartialLawModifier.edit(), 3);
    field(m_iPostCombatForeignLoyalty.edit(), 4);
    field(m_iPostCombatLocalLoyalty.edit(), 4);
    field(m_iAdditionalGoldenAgePostCombatLoyalty.edit(), 10);
    field(m_iPostPillageForeignLoyalty.edit(), 5);
    field(m_iPostPillageLocalLoyalty.edit(), 5);
    field(m_iGetSkipFreeCityStep.edit(), 6);
    field(m_xForeignIdentityPerTurnFromNearbyGreatWorks.edit().raw, 7);
    field(m_xDomesticIdentityPerTurnFromNearbyGreatWorks.edit().raw, 7);
    field(m_xForeignIdentityPerTurnFromNearbyWonders.edit().raw, 9);
    field(m_xDomesticIdentityPerTurnFromNearbyWonders.edit().raw, 9);
    field(m_iAlwaysLoyalCoastalHomeContinentCount.edit(), 8);
}

} // namespace GameCore::Player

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
void CulturalIdentity::ChangeExtraIdentityPerTurnPerCitizen(FixedPoint delta) {
    extra_citizen_q8 = (FixedPoint::FromRaw(extra_citizen_q8) + delta).GetRaw();
    for (auto& field : archive.variables)
        if (field.value == &extra_citizen_q8) field.dirty = true;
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
void CulturalIdentity::ChangeIdentityPerTurnFromModifiers(FixedPoint delta) {
    per_turn_q8 = (FixedPoint::FromRaw(per_turn_q8) + delta).GetRaw();
    for (auto& field : archive.variables)
        if (field.value == &per_turn_q8) field.dirty = true;
    const auto* parent = GetCity().growth.parent;
    const auto* placement = parent ? parent->districts.world : nullptr;
    const auto* context = placement ? placement->identities : nullptr;
    if (context && context->event)
        context->event(*this, 0x312df0f6, static_cast<int>(trend));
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
    if (m_pkPlayer.IsNULL()) throw std::logic_error("Missing cultural identity parent");
    return *m_pkPlayer;
}

// Linux XP2 RVA 0x2a6be70
void CulturalIdentity::Initialize(Instance* owner) {
    m_pkPlayer = owner;
    id = GetPlayer().GetID();
    m_syncArchive.SetID(ComponentID{GameCore::PlayerTypes(id), 0, ComponentID::PLAYER_CULTURALIDENTITY}.GetBits());
    Reset();
}

// Linux XP2 RVA 0x2a6bee0
void CulturalIdentity::Reset() {
    m_iExtraCapitalPressureRadius.edit() = 0;
    m_xIdentityPerTurnForDomesticTradeRouteOrigin.edit() = 0;
    m_iMartialLawModifier.edit() = 0;
    m_iPostCombatForeignLoyalty.edit() = 0;
    m_iPostCombatLocalLoyalty.edit() = 0;
    m_iAdditionalGoldenAgePostCombatLoyalty.edit() = 0;
    m_iPostPillageForeignLoyalty.edit() = 0;
    m_iPostPillageLocalLoyalty.edit() = 0;
    m_iGetSkipFreeCityStep.edit() = 0;
    m_xForeignIdentityPerTurnFromNearbyGreatWorks.edit() = 0;
    m_xDomesticIdentityPerTurnFromNearbyGreatWorks.edit() = 0;
    m_xForeignIdentityPerTurnFromNearbyWonders.edit() = 0;
    m_xDomesticIdentityPerTurnFromNearbyWonders.edit() = 0;
    m_iAlwaysLoyalCoastalHomeContinentCount.edit() = 0;
}

// Linux XP2 RVA 0x2a6c050
void CulturalIdentity::Uninitialize() {
    m_syncArchive.SetID(UINT32_MAX);
}

// Linux XP2 RVA 0x2a6c1d0
void CulturalIdentity::ChangeExtraCapitalPressureRadius(Simulation::Identity::Int delta) {
    m_iExtraCapitalPressureRadius.edit() = Simulation::Identity::add(m_iExtraCapitalPressureRadius.m_value, delta);
}

// Linux XP2 RVA 0x2a6c1f0
FixedPoint CulturalIdentity::GetIdentityPerTurnForDomesticTradeRouteOrigin() const {
    return m_xIdentityPerTurnForDomesticTradeRouteOrigin.m_value;
}

// Linux XP2 RVA 0x2a6c210
void CulturalIdentity::ChangeIdentityPerTurnForTradeRouteOrigin(FixedPoint delta) {
    m_xIdentityPerTurnForDomesticTradeRouteOrigin.edit() += delta;
}

// Linux XP2 RVA 0x2879010
Simulation::Identity::Int CulturalIdentity::GetMartialLawModifier() const {
    return m_iMartialLawModifier.m_value;
}

// Linux XP2 RVA 0x2428cb0
void CulturalIdentity::ChangeMartialLawModifier(Simulation::Identity::Int delta) {
    m_iMartialLawModifier.edit() = Simulation::Identity::add(m_iMartialLawModifier.m_value, delta);
}

// Linux XP2 RVA 0x28e11d0
Simulation::Identity::Int CulturalIdentity::GetPostCombatLocalLoyalty() const {
    return m_iPostCombatLocalLoyalty.m_value;
}

// Linux XP2 RVA 0x2428ce0
void CulturalIdentity::ChangePostCombatLocalLoyalty(Simulation::Identity::Int delta) {
    m_iPostCombatLocalLoyalty.edit() = Simulation::Identity::add(m_iPostCombatLocalLoyalty.m_value, delta);
}

// Linux XP2 RVA 0x28e11e0
Simulation::Identity::Int CulturalIdentity::GetPostCombatForeignLoyalty() const {
    return m_iPostCombatForeignLoyalty.m_value;
}

// Linux XP2 RVA 0x2428d00
void CulturalIdentity::ChangePostCombatForeignLoyalty(Simulation::Identity::Int delta) {
    m_iPostCombatForeignLoyalty.edit() = Simulation::Identity::add(m_iPostCombatForeignLoyalty.m_value, delta);
}

// Linux XP2 RVA 0x28e11f0
Simulation::Identity::Int CulturalIdentity::GetAdditionalGoldenAgePostCombatLoyalty() const {
    return m_iAdditionalGoldenAgePostCombatLoyalty.m_value;
}

// Linux XP2 RVA 0x2428d20
void CulturalIdentity::ChangeAdditionalGoldenAgePostCombatLoyalty(Simulation::Identity::Int delta) {
    m_iAdditionalGoldenAgePostCombatLoyalty.edit() = Simulation::Identity::add(m_iAdditionalGoldenAgePostCombatLoyalty.m_value, delta);
}

// Linux XP2 RVA 0x28e0b80
Simulation::Identity::Int CulturalIdentity::GetPostPillageLocalLoyalty() const {
    return m_iPostPillageLocalLoyalty.m_value;
}

// Linux XP2 RVA 0x2428d50
void CulturalIdentity::ChangePostPillageLocalLoyalty(Simulation::Identity::Int delta) {
    m_iPostPillageLocalLoyalty.edit() = Simulation::Identity::add(m_iPostPillageLocalLoyalty.m_value, delta);
}

// Linux XP2 RVA 0x28e0b90
Simulation::Identity::Int CulturalIdentity::GetPostPillageForeignLoyalty() const {
    return m_iPostPillageForeignLoyalty.m_value;
}

// Linux XP2 RVA 0x2428d70
void CulturalIdentity::ChangePostPillageForeignLoyalty(Simulation::Identity::Int delta) {
    m_iPostPillageForeignLoyalty.edit() = Simulation::Identity::add(m_iPostPillageForeignLoyalty.m_value, delta);
}

// Linux XP2 RVA 0x2879300
bool CulturalIdentity::GetSkipFreeCityStep() const {
    return m_iGetSkipFreeCityStep.m_value > 0;
}

// Linux XP2 RVA 0x242c8b0
void CulturalIdentity::ChangeGetSkipFreeCityStep(Simulation::Identity::Int delta) {
    m_iGetSkipFreeCityStep.edit() = Simulation::Identity::add(m_iGetSkipFreeCityStep.m_value, delta);
}

// Linux XP2 RVA 0x2879930
FixedPoint CulturalIdentity::GetDomesticIdentityPerTurnFromNearbyGreatWorks() const {
    return m_xDomesticIdentityPerTurnFromNearbyGreatWorks.m_value;
}

// Linux XP2 RVA 0x242bde0
void CulturalIdentity::ChangeDomesticIdentityPerTurnFromNearbyGreatWorks(FixedPoint delta) {
    m_xDomesticIdentityPerTurnFromNearbyGreatWorks.edit() += delta;
}

// Linux XP2 RVA 0x2879950
FixedPoint CulturalIdentity::GetForeignIdentityPerTurnFromNearbyGreatWorks() const {
    return m_xForeignIdentityPerTurnFromNearbyGreatWorks.m_value;
}

// Linux XP2 RVA 0x242be20
void CulturalIdentity::ChangeForeignIdentityPerTurnFromNearbyGreatWorks(FixedPoint delta) {
    m_xForeignIdentityPerTurnFromNearbyGreatWorks.edit() += delta;
}

// Linux XP2 RVA 0x2879e20
FixedPoint CulturalIdentity::GetDomesticIdentityPerTurnFromNearbyWonders() const {
    return m_xDomesticIdentityPerTurnFromNearbyWonders.m_value;
}

// Linux XP2 RVA 0x242be70
void CulturalIdentity::ChangeDomesticIdentityPerTurnFromNearbyWonders(FixedPoint delta) {
    m_xDomesticIdentityPerTurnFromNearbyWonders.edit() += delta;
}

// Linux XP2 RVA 0x2879e40
FixedPoint CulturalIdentity::GetForeignIdentityPerTurnFromNearbyWonders() const {
    return m_xForeignIdentityPerTurnFromNearbyWonders.m_value;
}

// Linux XP2 RVA 0x242beb0
void CulturalIdentity::ChangeForeignIdentityPerTurnFromNearbyWonders(FixedPoint delta) {
    m_xForeignIdentityPerTurnFromNearbyWonders.edit() += delta;
}

// Linux XP2 RVA 0x28793b0
bool CulturalIdentity::IsAlwaysLoyalCoastalHomeContinent() const {
    return m_iAlwaysLoyalCoastalHomeContinentCount.m_value > 0;
}

// Linux XP2 RVA 0x242c040
void CulturalIdentity::ChangeAlwaysLoyalCoastalHomeContinentCount(Simulation::Identity::Int delta) {
    m_iAlwaysLoyalCoastalHomeContinentCount.edit() = Simulation::Identity::add(m_iAlwaysLoyalCoastalHomeContinentCount.m_value, delta);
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
    return std::max(0, Simulation::Identity::add(r.capital_radius, m_iExtraCapitalPressureRadius.m_value));
}

// Linux XP2 RVA 0x2a6c250
Simulation::Identity::Int CulturalIdentity::GetCivWideLoyaltyPerCivilian(const Simulation::Identity::Rules& r, bool has_parent) const {
    Simulation::Identity::Int result = Simulation::Identity::q8(r.pressure_base);
    if (!has_parent) return result;
    if (capital) result += capital->GetExtraIdentityPerTurnPerCitizen();
    Simulation::Identity::Int excess = excess_score;
    if (!m_pkPlayer.IsNULL()) {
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
FixedPoint CityIdentityPressure::GetIdentityPressureTotal() const {
    return xIdentityPressureFromOwnership + xIdentityPressureFromPopulation +
           xIdentityPressureFromAges + xIdentityPressureFromModifiers;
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

    GameCore::City::CityIdentityPressure record;
    record.kCityID = city_id(*source);
    record.xIdentityPressureFromOwnership.raw = source->GetIdentityPressureFromOwnership(world.rules, owner);
    if (id != owner && p.free_cities) {
        const auto& receiver = world.player(owner);
        if (receiver.major && receiver.free_city_factor) {
            record.xIdentityPressureFromPopulation.raw = multiply(
                source->GetIdentityPressureFromPopulation(world, location), fixed(*receiver.free_city_factor));
        }
    } else {
        record.xIdentityPressureFromPopulation.raw = source->GetIdentityPressureFromPopulation(world, location);
    }
    record.xIdentityPressureFromAges.raw = source->GetIdentityPressureFromAges(owner);
    record.xIdentityPressureFromModifiers.raw = source->GetIdentityPressureFromModifiers(owner);
    auto& total = id == owner ? domestic_q8 : foreign_q8;
    total = add(total, record.GetIdentityPressureTotal().raw);
    if (details) details->push_back(record);
}

namespace {

struct PressureVisitor {
    GameCore::PlayerTypes owner;
    PlotCoord location;
    GameCore::PlayerTypes liberator;
    GameCore::FixedPoint& domestic;
    GameCore::FixedPoint& foreign;
    std::vector<GameCore::City::CityIdentityPressure>* details;
    bool assume_owner;
    const Context& world;

    PressureVisitor(const PressureQuery& query, GameCore::FixedPoint& home, GameCore::FixedPoint& away,
                    std::vector<GameCore::City::CityIdentityPressure>* rows)
        : owner(GameCore::PlayerTypes(query.owner)), location(query.location), liberator(GameCore::PlayerTypes(query.liberator)),
          domestic(home), foreign(away), details(rows), assume_owner(query.assume_owner), world(query.world) {}

    // Linux XP2 RVA 0x2878100
    PressureVisitor(PressureVisitor&&) = default;
    // Linux XP2 RVA 0x2878140
    PressureVisitor(const PressureVisitor&) = default;

    void operator()(const GameCore::Map::IInstance::Plot* plot) const {
        PressureQuery{world, Int(owner), location, Int(liberator), assume_owner}
            .VisitPlot(plot, domestic.raw, foreign.raw, details);
    }
};

} // namespace

// Linux XP2 RVA 0x2873e20
Int PressureQuery::GetLoyaltyPerTurnFromIdentityPressureRatio(
    std::vector<GameCore::City::CityIdentityPressure>* details, bool raw) const {
    if (owner == -1) return 0;
    GameCore::FixedPoint home{}, away{};
    const auto& r = world.rules;
    if (world.map && location.IsValid()) {
        const GameCore::Map::IInstance::Visitor visit = PressureVisitor(*this, home, away, details);
        world.map->IterateNeighbors(location, r.radius, visit);
    }
    const Int domestic = home.raw, foreign = away.raw;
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

namespace {

struct DomesticRouteVisitor {
    PlayerTypes owner;
    const FixedPoint rate;
    FixedPoint& total;

    DomesticRouteVisitor(PlayerTypes player, FixedPoint amount, FixedPoint& sum)
        : owner(player), rate(amount), total(sum) {}

    // Linux XP2 RVA 0x28786f0
    DomesticRouteVisitor(DomesticRouteVisitor&&) = default;
    // Linux XP2 RVA 0x2878720
    DomesticRouteVisitor(const DomesticRouteVisitor&) = default;

    // Linux XP2 RVA 0x2878760
    void operator()(const GameCore::Trade::Route& route) const {
        if (route.GetDestinationCity().owner == int(owner))
            total.raw = Simulation::Identity::add(total.raw, rate.raw);
    }
};

} // namespace

void CulturalIdentity::VisitOutgoingRoute(const GameCore::Trade::Route& route, Simulation::Identity::Int rate_q8, Simulation::Identity::Int& total_q8) const {
    auto total = FixedPoint::FromRaw(total_q8);
    DomesticRouteVisitor(PlayerTypes(owner), FixedPoint::FromRaw(rate_q8), total)(route);
    total_q8 = total.raw;
}

// Linux XP2 RVA 0x2875b90
Simulation::Identity::Int CulturalIdentity::GetIdentityPerTurnFromTradeRoutes(const Simulation::Identity::Context& w) const {
    const auto per_route = w.player(owner).GetIdentityPerTurnForDomesticTradeRouteOrigin();
    if (!per_route.raw) return 0;
    FixedPoint result{};
    if (w.routes && trade_city) {
        const DomesticRouteVisitor visit(PlayerTypes(owner), per_route, result);
        trade_city->IterateOutgoingRoutes(w.routes, DomesticRouteVisitor(visit));
    } else {
        for (Simulation::Identity::Int destination : outgoing_destinations)
            if (destination == owner) result.raw = Simulation::Identity::add(result.raw, per_route.raw);
    }
    return result.raw;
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
    for (const auto& p : w.alive) total = add(total, calculate(p));
    return total;
}

}  // namespace

}

namespace GameCore::City {

// Linux XP2 RVA 0x28743d0
Simulation::Identity::Int CulturalIdentity::GetIdentityPerTurnFromNearbyGovernors(
    const Simulation::Identity::Context& w, Simulation::Identity::Int source, std::vector<GovernorIdentityPressure>* details) const {
    if (details) details->clear();
    if (owner == -1) return 0;
    return Simulation::Identity::nearby(w, source, [&](const GameCore::Player::CulturalIdentity& p) { return GovernorPressure(w, p, details); });
}

// Linux XP2 RVA 0x2876440
Simulation::Identity::Int CulturalIdentity::GovernorPressure(
    const Simulation::Identity::Context& w, const GameCore::Player::CulturalIdentity& p,
    std::vector<GovernorIdentityPressure>* details) const {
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
            amount = Simulation::Identity::add(amount, once);
            used = true;
        }
        const GovernorIdentityPressure row{Simulation::Identity::city_id(*g.assigned), PlayerTypes(p.id), amount};
        if (details) details->push_back(row);
        total = Simulation::Identity::add(total, row.xIdentityPressureFromGovernor.raw);
    }
    return total;
}

// Linux XP2 RVA 0x2874510
Simulation::Identity::Int CulturalIdentity::GetIdentityPerTurnFromNearbyGreatWorks(
    const Simulation::Identity::Context& w, Simulation::Identity::Int source, std::vector<GreatWorkIdentityPressure>* details) const {
    if (details) details->clear();
    if (owner == -1 || !w.map || !location.IsValid()) return 0;
    return Simulation::Identity::nearby(w, source, [&](const GameCore::Player::CulturalIdentity& p) { return GreatWorkPressure(w, p, details); });
}

} // namespace GameCore::City

namespace Simulation::Identity {

namespace {

template<class Pressure>
Int collection_pressure(const Context& w, const GameCore::City::CulturalIdentity& target, const GameCore::Player::CulturalIdentity& p,
                        Int GameCore::City::CulturalIdentity::*count, Int radius, Int rate, std::vector<Pressure>* details) {
    Int total = 0;
    for (const auto* c : w.cities) {
        if (!c || c->owner != p.id || c->location == target.location) continue;
        if (!w.map || distance(*w.map, c->location, target.location) > radius) continue;
        // The rejection lookup is on the contributing city for both collections.
        if (c->HasBeenRejectedByPlayer(p.id)) continue;
        if (p.id != target.owner && contains(w.player(target.owner).teammates, p.id)) continue;
        if (c->*count <= 0) continue;
        const auto amount = GameCore::FixedPoint::FromRaw(rate) * GameCore::FixedPoint(c->*count);
        if (details) details->push_back({city_id(*c), GameCore::PlayerTypes(p.id), amount});
        total = add(total, amount.raw);
    }
    return total;
}

}  // namespace

}

namespace GameCore::City {

// Linux XP2 RVA 0x28766b0
Simulation::Identity::Int CulturalIdentity::GreatWorkPressure(
    const Simulation::Identity::Context& w, const GameCore::Player::CulturalIdentity& p,
    std::vector<GreatWorkIdentityPressure>* details) const {
    if (Simulation::Identity::query(w, *this).CanIgnoreIdentityPressureFromPlayer(p.id) || p.id == liberator) return 0;
    if (p.id != owner && !Simulation::Identity::contains(p.met, owner)) return 0;
    const Simulation::Identity::Int domestic = p.GetDomesticIdentityPerTurnFromNearbyGreatWorks().raw;
    const Simulation::Identity::Int foreign = p.GetForeignIdentityPerTurnFromNearbyGreatWorks().raw;
    if (!domestic && !foreign) return 0;
    const Simulation::Identity::Int rate = p.id == owner ? domestic : foreign;
    return Simulation::Identity::collection_pressure(w, *this, p, &CulturalIdentity::great_works,
                               w.rules.great_work_radius, rate, details);
}

// Linux XP2 RVA 0x2874640
Simulation::Identity::Int CulturalIdentity::GetIdentityPerTurnFromNearbyWonders(
    const Simulation::Identity::Context& w, Simulation::Identity::Int source, std::vector<WonderIdentityPressure>* details) const {
    if (details) details->clear();
    if (owner == -1) return 0;
    return Simulation::Identity::nearby(w, source, [&](const GameCore::Player::CulturalIdentity& p) { return WonderPressure(w, p, details); });
}

// Linux XP2 RVA 0x2876990
Simulation::Identity::Int CulturalIdentity::WonderPressure(
    const Simulation::Identity::Context& w, const GameCore::Player::CulturalIdentity& p,
    std::vector<WonderIdentityPressure>* details) const {
    if (Simulation::Identity::query(w, *this).CanIgnoreIdentityPressureFromPlayer(p.id) || p.id == liberator) return 0;
    if (!p.major || (p.id != owner && !Simulation::Identity::contains(p.met, owner))) return 0;
    const Simulation::Identity::Int rate = p.id == owner ? p.GetDomesticIdentityPerTurnFromNearbyWonders().raw
                                   : p.GetForeignIdentityPerTurnFromNearbyWonders().raw;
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
    // Linux XP2 RVA 0x28787a0
    const auto it = std::ranges::find_if(accumulated, [player](const PlayerIdentityPresence& row) {
        return row.ePlayer == PlayerTypes(player);
    });
    return it == accumulated.end() ? 0 : it->xIdentityTotal.raw;
}

// Linux XP2 RVA 0x28777d0
Simulation::Identity::Int CulturalIdentity::GetAccumulatedIdentityPercent(Simulation::Identity::Int player) const {
    FixedPoint amount, total;
    for (const auto& row : accumulated) {
        if (row.ePlayer == PlayerTypes(player)) amount += row.xIdentityTotal;
        total += row.xIdentityTotal;
    }
    return total > 0 ? (amount / total * 100).raw : 0;
}

// Linux XP2 RVA 0x28734c0
void CulturalIdentity::ResetAccumulatedIdentity() {
    accumulated.clear();
}

// Linux XP2 RVA 0x2874280
void CulturalIdentity::ChangeAccumulatedIdentity(const Simulation::Identity::Context& w, Simulation::Identity::Int player, Simulation::Identity::Int delta_q8) {
    if (!w.player(owner).free_cities || !w.player(player).major) return;
    // Linux XP2 RVA 0x28787b0
    const auto it = std::ranges::find_if(accumulated, [player](const PlayerIdentityPresence& row) {
        return row.ePlayer == PlayerTypes(player);
    });
    if (it != accumulated.end()) {
        if (it->bRejectedCity) return;
        it->xIdentityTotal += FixedPoint::FromRaw(delta_q8);
        if (it->xIdentityTotal < 0) it->xIdentityTotal = 0;
    } else if (delta_q8 > 0) {
        accumulated.push_back({PlayerTypes(player), FixedPoint::FromRaw(delta_q8), false});
    }
}

// Linux XP2 RVA 0x2877ce0
bool CulturalIdentity::HasBeenRejectedByPlayer(Simulation::Identity::Int player) const {
    // Linux XP2 RVA 0x28787c0
    const auto it = std::ranges::find_if(accumulated, [player](const PlayerIdentityPresence& row) {
        return row.ePlayer == PlayerTypes(player);
    });
    return it != accumulated.end() && it->bRejectedCity;
}

// Linux XP2 RVA 0x2877d90
void CulturalIdentity::DoRejectedByPlayer(const Simulation::Identity::Context& w, Simulation::Identity::Int player) {
    // Linux XP2 RVA 0x28787d0
    const auto it = std::ranges::find_if(accumulated, [player](const PlayerIdentityPresence& row) {
        return row.ePlayer == PlayerTypes(player);
    });
    if (it == accumulated.end()) {
        accumulated.push_back({PlayerTypes(player), 0, true});
    } else {
        it->xIdentityTotal = 0;
        it->bRejectedCity = true;
    }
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
    for (const auto& row : records) add(int(row.kCityID.GetOwner()), row.GetIdentityPressureTotal());
    std::vector<GameCore::City::GovernorIdentityPressure> governors;
    c.GetIdentityPerTurnFromNearbyGovernors(w, -1, &governors);
    for (const auto& row : governors) add(Int(row.eGovernorOwner), row.xIdentityPressureFromGovernor);
    std::vector<GameCore::City::GreatWorkIdentityPressure> works;
    c.GetIdentityPerTurnFromNearbyGreatWorks(w, -1, &works);
    for (const auto& row : works) add(Int(row.eGreatWorkOwner), row.xIdentityPressureFromGreatWork);
    std::vector<GameCore::City::WonderIdentityPressure> wonders;
    c.GetIdentityPerTurnFromNearbyWonders(w, -1, &wonders);
    for (const auto& row : wonders) add(Int(row.eWonderOwner), row.xIdentityPressureFromWonder);
}

}  // namespace

}

namespace GameCore::City {

// Linux XP2 RVA 0x2874b60
Simulation::Identity::Int CulturalIdentity::GetPotentialTransferPlayer(const Simulation::Identity::Context& w) const {
    Simulation::Identity::Int winner = -1;
    FixedPoint best;
    if (w.player(owner).free_cities) {
        for (const auto& entry : accumulated) {
            if (int(entry.ePlayer) == owner) continue;
            if (entry.xIdentityTotal > best) {
                winner = int(entry.ePlayer);
                best = entry.xIdentityTotal;
            } else if (entry.xIdentityTotal == best) {
                winner = -1;
            }
        }
        return winner;
    }

    std::vector<PlayerTotalIdentityPressure> totals;
    totals.reserve(std::ranges::count_if(w.alive, &GameCore::Player::CulturalIdentity::major));
    for (const auto& p : w.alive)
        if (p.major) totals.push_back({PlayerTypes(p.id), 0});
    Simulation::Identity::collect(w, *this, [&](int id, FixedPoint amount) {
        if (id == -1) return;
        for (auto& entry : totals)
            if (entry.ePlayer == PlayerTypes(id)) entry.xIdentityPressure += amount;
    });
    for (const auto& entry : totals) {
        const auto id = int(entry.ePlayer);
        if (id == owner || id == -1 || id > 63) continue;
        if (entry.xIdentityPressure > best) {
            winner = id;
            best = entry.xIdentityPressure;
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
        Simulation::Identity::collect(w, *this, [&](int id, FixedPoint amount) {
            ChangeAccumulatedIdentity(w, id, amount.raw);
        });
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

} // namespace GameCore::Player
