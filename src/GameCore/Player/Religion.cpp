#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Game/Instance/Initialization.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/City/CityReligiousPressure.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/AI/Religious.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/City/Religion.hpp"
#include "Simulation/Religion/City.hpp"
#include "Simulation/Religion/Faith.hpp"
#include "Simulation/Religion/Statistics.hpp"
#include "Simulation/Religion/Types.hpp"
#include "Simulation/Religion/Signals.hpp"
#include "Simulation/Religion/Store.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/BeliefClass.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/City/Yields.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/Combat/Ranged.hpp"
#include "GameCore/Unit/Operations/ReligiousActions.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"

#include <algorithm>
#include <limits>
#include <map>
#include <stdexcept>


namespace Simulation::Religion {
namespace {
using I32 = std::int32_t;
using I64 = std::int64_t;

I32 add(I32 a, I32 b) { return I32(I64{a} + b); }

Q8 whole(I32 n) { return Q8(I64{n} * 256); }

Q8 divide(Q8 a, Q8 b) {
    if (!b) throw std::domain_error("zero Q8 divisor in religion");
    return Q8((I64{a} * 256) / b);
}

Q8 add_clamped(Q8 a, Q8 b) {
    return Q8(std::clamp<I64>(I64{a} + b, std::numeric_limits<Q8>::min(),
                              std::numeric_limits<Q8>::max()));
}

I32 faith_cost(const FaithCity& city, FaithItem kind, Id type, Id formation, FaithEffects& effects) {
    if (!city.record) return effects.PurchaseCost(city.id, kind, type, formation);
    const auto& gold = city.record->GetGold();
    constexpr auto faith = static_cast<GameCore::YieldTypes>(PurchaseYield::faith);
    switch (kind) {
    case FaithItem::unit:
        return gold.GetUnitPurchaseCost(faith, static_cast<GameCore::UnitTypes>(type),
                                       static_cast<GameCore::MilitaryFormationTypes>(formation));
    case FaithItem::building:
        return gold.GetBuildingPurchaseCost(faith, static_cast<GameCore::BuildingTypes>(type));
    case FaithItem::district:
        return gold.GetDistrictPurchaseCost(faith, static_cast<GameCore::DistrictTypes>(type));
    }
    throw std::invalid_argument("unsupported faith item");
}

bool eligible_for_notice(const FaithCity& city, FaithItem kind, Id type, FaithEffects& effects) {
    if (!city.record)
        return kind == FaithItem::unit ? effects.CanTrain(city.id, type) : effects.CanConstruct(city.id, type);
    const auto& queue = city.record->GetBuildQueue();
    if (kind == FaithItem::unit) return queue.CanTrain(type, 0, false, false, true);
    ConstructionResults result;
    return queue.CanConstruct(type, result);
}

bool affordable(Id player, std::uint32_t city, FaithItem kind, Id type, Id formation,
                const FaithInputs& in, FaithEffects& effects) {
    const auto it = std::ranges::find(in.cities, city, &FaithCity::id);
    if (it == in.cities.end()) return false;
    if (it->record && (it->record->GetOwner() != player || it->record->GetID() != city)) return false;
    const auto cost = faith_cost(*it, kind, type, formation, effects);
    return cost <= (in.world.players.at(player).GetFaithBalance() >> 8);
}
}
}

namespace GameCore::Player {

// Linux XP2 RVA 0x2b5d9b0
Religion Religion::Construct(Instance* owner) {
    const Simulation::Religion::Id id = owner ? owner->GetID() : Simulation::Religion::none;
    // Archive values are zero before Reset applies the gameplay sentinels and distance rule.
    if (owner && owner->game && owner->game->grants) {
        auto& players = owner->game->grants->faith.players;
        if (id >= 0 && static_cast<std::size_t>(id) < players.size()) players[id] = {0, 0};
    }
    return {.id = id, .spread_distance = 0, .spread_tech = 0, .great_person_founder = 0,
            .start_inquisition_charges = 0, .parent = owner};
}

int& Religion::WallAttackCount() {
    return m_aiEnableWallAttackWholeGameSameReligion.m_value;
}

Religion::WallAttackClasses& Religion::WallAttackCountsByClass() {
    return m_aiEnableWallAttackWholeGameSameReligionPromotionClass.m_value;
}

// Linux XP2 RVA 0x2422760
void Religion::ChangeEnableWallAttackWholeGameSameReligion(int delta) {
    auto& count = m_aiEnableWallAttackWholeGameSameReligion.edit();
    count = Simulation::Religion::add(count, delta);
}

// Linux XP2 RVA 0x2422790
void Religion::ChangeEnableWallAttackWholeGameSameReligionPromotionClass(int delta, UnitPromotionClassTypes type) {
    auto& counts = m_aiEnableWallAttackWholeGameSameReligionPromotionClass.edit();
    const auto index = static_cast<unsigned>(type);
    if (index >= counts.size()) throw std::out_of_range("religion wall attack promotion class");
    counts[index] = Simulation::Religion::add(counts[index], delta);
}

// Linux XP2 RVA 0x2be2180
bool Religion::GetEnableWallAttackWholeGameSameReligion() const {
    return m_aiEnableWallAttackWholeGameSameReligion.m_value > 0;
}

// Linux XP2 RVA 0x2b5fdb0
bool Religion::GetEnableWallAttackWholeGameSameReligionPromotionClass(
    UnitPromotionClassTypes type, const Simulation::RangedOperations::PromotionClasses& classes) const {
    const auto index = classes.GetIndex(static_cast<std::uint32_t>(type));
    const auto& counts = m_aiEnableWallAttackWholeGameSameReligionPromotionClass.m_value;
    return index >= 0 && static_cast<unsigned>(index) < counts.size() && counts[index] > 0;
}

// Linux XP2 RVA 0x2b622f0
const Instance& Religion::GetPlayer() const { return *parent; }

// Linux XP2 RVA 0x2b624b0
Instance& Religion::EditPlayer() { return *parent; }

// Linux XP2 RVA 0x2b5e830
void Religion::Initialize(Instance& owner, const Simulation::ReligiousActions::Rules& rules,
                                Simulation::Religion::GreatPersonActivated& activated,
                                std::size_t promotion_classes) {
    parent = &owner;
    actions = &rules;
    id = GetPlayer().GetID();
    archive_id = ComponentID{GameCore::PlayerTypes(id), 0, ComponentID::PLAYER_RELIGION}.GetBits();
    strength_by_religion.assign(actions->lifetime.world.religions.religion_hashes.size(), 0);
    auto disconnect = activated.Subscribe([this](const GameCore::Unit::Instance* unit, Simulation::Religion::Id person) {
        OnGreatPersonActivated(unit, person);
    });
    if (unsubscribe) unsubscribe();
    unsubscribe = std::move(disconnect);
    Reset(promotion_classes);
}

// Linux XP2 RVA 0x2b5eaa0
void Religion::Reset(std::size_t promotion_classes) {
    const auto& world = actions->lifetime.world;
    auto& faith = world.grants.faith.players.at(id);
    faith.faith_q8 = 0;
    faith_rate_change = 0;
    faith.pantheon = Simulation::Religion::none;
    beliefs_earned = 0;
    great_person_founder = Simulation::Religion::none;
    holy_city = Simulation::PlotCoord::Default();
    belief_yields.clear();
    worship_modifiers.clear();
    building_discount = 0;
    spread_distance = world.religions.rules.adjacent_distance;
    combat_loss = 0;
    faith_harvest = 0;
    faith_chop = 0;
    faith_barbarian_plunder = 0;
    adopts_ally_religions = false;
    ally_capital_as_holy_city = 0;
    holy_sites_as_holy_cities = 0;
    launched_inquisition = 0;
    all_follower_beliefs = false;
    majority_founder_belief = false;
    faith_per_peaceful_founder = 0;
    spread_modifier = 0;
    spread_tech = Simulation::Religion::none;
    tech_modifier = 0;
    natural_wonder_relic = 0;
    dispersal_faith = 0;
    great_person_pressure = 0;
    m_aiEnableWallAttackWholeGameSameReligion.edit() = 0;
    m_aiEnableWallAttackWholeGameSameReligionPromotionClass.edit().assign(promotion_classes, 0);
    start_inquisition_charges = Simulation::Religion::none;
    trade_destination = 0;
    trade_origin = 0;
}

// Linux XP2 RVA 0x2b5edc0
void Religion::Uninitialize() {
    archive_id = UINT32_MAX;
    parent = nullptr;
    id = Simulation::Religion::none;
    actions = nullptr;
    if (unsubscribe) unsubscribe();
    unsubscribe = {};
}

// Linux XP2 RVA 0x2b61050
bool Religion::HasReligiousFoundingUnit(std::span<const bool> can_found) const {
    for (std::size_t index = 0; index < can_found.size(); ++index) {
        if (can_found[index] && GetPlayer().GetUnits()->GetNumUnitsOfType(Simulation::Religion::Id(index)) > 0) return true;
    }
    return false;
}

// Linux XP2 RVA 0x29ecc30
Simulation::Religion::Id Religion::GetGreatPersonFounder() const { return great_person_founder; }

// Linux XP2 RVA 0x2423f50
void Religion::ChangeReligiousPressurePerGreatPersonActivated(Simulation::Religion::Id delta) {
    great_person_pressure = Simulation::Religion::add(great_person_pressure, delta);
}

// Linux XP2 RVA 0x2b62490
Simulation::Religion::Id Religion::GetReligiousPressurePerGreatPersonActivated() const { return great_person_pressure; }

// Linux XP2 RVA 0x2b5e980
void Religion::OnGreatPersonActivated(const GameCore::Unit::Instance* unit, Simulation::Religion::Id person) const {
    if (!unit || person == Simulation::Religion::none || unit->GetOwner() != GetPlayer().GetID()) return;
    const auto& game = actions->lifetime.world.religions;
    if (!unit->GetPlot(game.map) || GetReligiousPressurePerGreatPersonActivated() <= 0) return;
    Simulation::Religion::Id type = GetReligionTypeCreated(game);
    if (type == Simulation::Religion::none) type = GetReligionInMajorityOfCities(game);
    if (type == Simulation::Religion::none) return;
    actions->SpreadReligiousPressure(type, Simulation::Religion::none, unit->GetLocation(), unit->GetOwner(),
        GetReligiousPressurePerGreatPersonActivated(), Simulation::Religion::whole(-1), actions->victory_range);
}

// Linux XP2 RVA 0x2421610
void Religion::ChangeFaithFromDispersal(Simulation::Religion::Id delta) {
    dispersal_faith = Simulation::Religion::add(dispersal_faith, delta);
}

// Linux XP2 RVA 0x2423ed0
void Religion::ChangeFaithHarvestModifier(Simulation::Religion::Id delta) { faith_harvest = Simulation::Religion::add(faith_harvest, delta); }

// Linux XP2 RVA 0x2d9fb70
Simulation::Religion::Id Religion::GetFaithHarvestModifier() const { return faith_harvest; }

// Linux XP2 RVA 0x2423f00
void Religion::ChangeFaithChopModifier(Simulation::Religion::Id delta) { faith_chop = Simulation::Religion::add(faith_chop, delta); }

// Linux XP2 RVA 0x24243a0
void Religion::SetNaturalWonderRelic(Simulation::Religion::Id delta) { natural_wonder_relic = Simulation::Religion::add(natural_wonder_relic, delta); }

// Linux XP2 RVA 0x2422220
void Religion::ChangeReligionBuildingDiscount(Simulation::Religion::Id delta) {
    building_discount = Simulation::Religion::add(building_discount, delta);
}

// Linux XP2 RVA 0x2889760
Simulation::Religion::Id Religion::GetReligionBuildingDiscount() const { return building_discount; }

// Linux XP2 RVA 0x2b60680
void Religion::AddReligiousBuildingModifier(Simulation::Religion::Id yield, Simulation::Religion::Id percent, bool founder_only) {
    worship_modifiers.push_back({yield, percent, founder_only});
}

// Linux XP2 RVA 0x2b606e0
Simulation::Religion::Id Religion::GetWorshipBuilding(const GameCore::Game::Religion& game) const {
    const auto* founded = game.GetReligionCreatedByPlayer(id);
    return founded && !founded->enabled_buildings.empty() ? int(founded->enabled_buildings.front()) : Simulation::Religion::none;
}

// Linux XP2 RVA 0x2b61630
void Religion::SetTreatHolySitesAsHolyCities(bool value) { holy_sites_as_holy_cities = value; }

// Linux XP2 RVA 0x28c5340
bool Religion::TreatHolySitesAsHolyCities() const { return holy_sites_as_holy_cities != 0; }

// Linux XP2 RVA 0x2b61670
void Religion::SetTreatAllyCapitalAsHolyCity(bool value) { ally_capital_as_holy_city = value; }

// Linux XP2 RVA 0x28c5330
bool Religion::TreatAllyCapitalAsHolyCity() const { return ally_capital_as_holy_city != 0; }

// Linux XP2 RVA 0x242c9f0
void Religion::ChangeSpreadTradeRoutePressureDestinationModifier(Simulation::Religion::Id delta) {
    trade_destination = Simulation::Religion::add(trade_destination, delta);
}

// Linux XP2 RVA 0x242ca10
void Religion::ChangeSpreadTradeRoutePressureOriginModifier(Simulation::Religion::Id delta) {
    trade_origin = Simulation::Religion::add(trade_origin, delta);
}

// Linux XP2 RVA 0x2c0d7e0
Simulation::Religion::Id Religion::GetSpreadTradeRoutePressureDestinationModifier() const { return trade_destination; }

// Linux XP2 RVA 0x2c0d7c0
Simulation::Religion::Id Religion::GetSpreadTradeRoutePressureOriginModifier() const { return trade_origin; }

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x2b61020
bool Religion::IsReligionCreatedBy(Simulation::Religion::Id type, Simulation::Religion::Id founder, const GameCore::Game::Religion& game) const {
    const auto* row = game.GetReligionCreatedByPlayer(id);
    return row && row->type == type && row->founder == founder;
}

// Linux XP2 RVA 0x217a440
bool Religion::GainsFounderBeliefOfMajorityReligion() const { return majority_founder_belief; }

// Linux XP2 RVA 0x2421290
void Religion::SetFounderBeliefOfMajorityReligion(bool value) { majority_founder_belief = value; }

// Linux XP2 RVA 0x2b61600
bool Religion::GainsAllFollowerBeliefs() const { return all_follower_beliefs; }

// Linux XP2 RVA 0x2b61610
void Religion::SetGainsAllFollowerBeliefs(bool value) { all_follower_beliefs = value; }

// Linux XP2 RVA 0x28c52b0
bool Religion::AdoptsAllyFoundedReligions() const { return adopts_ally_religions; }

// Linux XP2 RVA 0x2b61650
void Religion::SetAdoptsAllyFoundedReligions(bool value) { adopts_ally_religions = value; }

// Linux XP2 RVA 0x2b616f0
void Religion::SetSpreadModifier(Simulation::Religion::Id amount, Simulation::Religion::Id technology, Simulation::Religion::Id extra) {
    spread_modifier = amount;
    spread_tech = technology;
    tech_modifier = extra;
}

// Linux XP2 RVA 0x24222a0
void Religion::ChangeSpreadDistance(Simulation::Religion::Id delta) { spread_distance = Simulation::Religion::add(spread_distance, delta); }

// Linux XP2 RVA 0x2b625d0
Simulation::Religion::Id Religion::GetSpreadDistance() const { return spread_distance; }

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x2b61290
bool Religion::HasLaunchedInquisition() const {
    return launched_inquisition != 0;
}

// Linux XP2 RVA 0x2b612a0
void Religion::SetLaunchedInquisition(bool value) {
    launched_inquisition = value;
}

// Linux XP2 RVA 0x2da03f0
Simulation::Religion::Id Religion::GetStartInquisitionCharges() const {
    return start_inquisition_charges;
}

// Linux XP2 RVA 0x24289b0
void Religion::SetStartInquisitionCharges(Simulation::Religion::Id value) {
    start_inquisition_charges = value;
}

// Linux XP2 RVA 0x2b60fc0
bool Religion::HasCreatedReligion(const GameCore::Game::Religion& game) const {
    const auto* row = game.GetReligionCreatedByPlayer(id);
    return row && row->type > 0;
}

// Linux XP2 RVA 0x2b5ee20
Simulation::Religion::Id Religion::GetReligionTypeCreated(const GameCore::Game::Religion& game) const {
    const auto* row = game.GetReligionCreatedByPlayer(id);
    return row ? row->type : Simulation::Religion::none;
}

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x2b61000
void Religion::SetPantheon(Simulation::Religion::Id belief, Simulation::World::Religion& world) {
    world.players.at(id).pantheon = belief;
}

// Linux XP2 RVA 0x2b5fb20
bool Religion::CanCreatePantheon(bool check_faith, const GameCore::Game::Religion& game,
                                      const Simulation::World::Religion& world) const {
    if (!game.rules.found_pantheons || world.players.at(id).HasCreatedPantheon() ||
        HasCreatedReligion(game) || !world.CanFoundPantheonThisTurn(id)) return false;
    return !check_faith || world.players.at(id).GetFaithBalance() >=
                           Simulation::Religion::whole(game.GetMinimumFaithNextPantheon());
}

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x2b60d80
void Religion::SetFaithBalance(Simulation::Religion::Q8 balance, Simulation::World::Religion& world, Simulation::Religion::FaithEffects& effects) {
    auto& state = world.players.at(id);
    if (state.GetFaithBalance() == balance) return;
    state.faith_q8 = balance;
    effects.BalanceSignal(id, balance);
    effects.Report(id, Simulation::Religion::FaithReport::balance);
}

// Linux XP2 RVA 0x2b5fad0
void Religion::ChangeFaithBalance(Simulation::Religion::Q8 delta, Simulation::World::Religion& world, Simulation::Religion::FaithEffects& effects) {
    SetFaithBalance(Simulation::Religion::add_clamped(world.players.at(id).GetFaithBalance(), delta), world, effects);
}

// Linux XP2 RVA 0x2b3d450
Simulation::Religion::Q8 Religion::GetFaithRateChange() const {
    return faith_rate_change;
}

// Linux XP2 RVA 0x2b60d20
void Religion::SetFaithRateChange(Simulation::Religion::Q8 rate, Simulation::Religion::FaithEffects& effects) {
    if (faith_rate_change == rate) return;
    faith_rate_change = rate;
    effects.Report(id, Simulation::Religion::FaithReport::rate);
}

// Linux XP2 RVA 0x2b35630
void Religion::ChangeFaithRateChange(Simulation::Religion::Q8 delta, Simulation::Religion::FaithEffects& effects) {
    SetFaithRateChange(Simulation::Religion::add(GetFaithRateChange(), delta), effects);
}

// Linux XP2 RVA 0x2b5ee50
Simulation::Religion::Id Religion::GetReligionInMajorityOfCities(const GameCore::Game::Religion& game) const {
    // Only positive definition IDs compete. Every owned city counts in the denominator.
    std::map<Simulation::Religion::Id, Simulation::Religion::I32> counts;
    Simulation::Religion::I32 total = 0;
    for (const auto* city : game.ever_alive_cities) {
        if (city->parent->owner.id != id) continue;
        ++total;
        const auto type = city->GetMajorityReligion();
        if (type > 0) ++counts[type];
    }
    for (const auto& [type, count] : counts) if (count > total / 2) return type;
    return Simulation::Religion::none;
}

// Linux XP2 RVA 0x2b60be0
const GameCore::Game::ReligionData* Religion::GetReligionCreated(const GameCore::Game::Religion& game) const {
    return game.GetReligionCreatedByPlayer(id);
}

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x2b605b0
void Religion::AddBeliefYield(Simulation::Religion::BeliefYieldType kind, Simulation::Religion::Id yield, Simulation::Religion::I32 amount,
                                    Simulation::Religion::I32 divisor, Simulation::Religion::Id district) {
    belief_yields.push_back({kind, yield, amount, divisor, district});
}

// Linux XP2 RVA 0x2b602c0
Simulation::Religion::Q8 Religion::GetYieldFromBeliefs(Simulation::Religion::Id yield, const GameCore::Game::Religion& game) const {
    const Simulation::Religion::ReligionStats stats{*this, game};
    Simulation::Religion::Q8 total = 0;
    for (const auto& row : belief_yields) {
        if (row.yield != yield) continue;
        Simulation::Religion::I32 count = 0;
        switch (row.kind) {
        case Simulation::Religion::BeliefYieldType::cities:
            count = stats.GetNumCitiesFollowingReligion(false);
            break;
        case Simulation::Religion::BeliefYieldType::followers:
            count = stats.GetNumFollowers(false, true);
            break;
        case Simulation::Religion::BeliefYieldType::foreign_cities:
            count = stats.GetNumForeignCitiesFollowingReligion(false);
            break;
        case Simulation::Religion::BeliefYieldType::foreign_followers:
            count = stats.GetNumForeignFollowers(false);
            break;
        case Simulation::Religion::BeliefYieldType::districts:
            count = stats.GetNumDistrictsFollowingReligion(row.district, false);
            break;
        case Simulation::Religion::BeliefYieldType::cities_with_wonders:
            count = stats.GetNumCitiesFollowingReligionWithWonder(false);
            break;
        default:
            break;
        }
        const auto amount = Simulation::Religion::whole(Simulation::Religion::I32(Simulation::Religion::I64{count} * row.amount));
        if (row.divisor > 0) total = Simulation::Religion::add(total, Simulation::Religion::divide(amount, Simulation::Religion::whole(row.divisor)));
    }
    return total;
}

// Linux XP2 RVA 0x24210c0
void Religion::ChangeFaithPerPeacefulReligionFounder(Simulation::Religion::I32 delta) {
    faith_per_peaceful_founder = Simulation::Religion::add(faith_per_peaceful_founder, delta);
}

// Linux XP2 RVA 0x2b604b0
Simulation::Religion::I32 Religion::GetFaithFromPeacefulReligionFounders(
    const GameCore::Game::Religion& game, std::span<const Simulation::Religion::MajorDiplomacy> alive_majors) const {
    const auto rate = faith_per_peaceful_founder;
    if (rate <= 0) return rate;
    Simulation::Religion::I32 count = 0;
    for (const auto& other : alive_majors) {
        if (other.player != id && !other.met) continue;
        const auto* founded = game.GetReligionCreatedByPlayer(other.player);
        if (founded && founded->type > 0 && !other.at_war_with_any_major) ++count;
    }
    return Simulation::Religion::I32(Simulation::Religion::I64{rate} * count);
}

// Linux XP2 RVA 0x2b5fe00
Simulation::Religion::FaithYield Religion::CalculateFaithYield(const GameCore::Game::Religion& game, const Simulation::Religion::FaithInputs& in) const {
    if (in.in_anarchy) return {};
    Simulation::Religion::Q8 base = 0;
    for (const auto& city : in.cities) {
        const auto* rates = city.rates;
        base = Simulation::Religion::add(base, rates ? rates->GetYield(rates->rules.defs.types.faith) : city.yield);
    }
    base = Simulation::Religion::add(base, GetYieldFromBeliefs(game.rules.faith_yield, game));
    base = Simulation::Religion::add(base, in.tokens);
    base = Simulation::Religion::add(base, in.tributaries);
    base = Simulation::Religion::add(base, Simulation::Religion::whole(in.delegations));
    base = Simulation::Religion::add(base, Simulation::Religion::whole(in.embassies));
    base = Simulation::Religion::add(base, Simulation::Religion::whole(GetFaithFromPeacefulReligionFounders(game, in.alive_majors)));
    base = Simulation::Religion::add(base, GetFaithRateChange());
    base = Simulation::Religion::add(base, in.alliances);
    base = Simulation::Religion::add(base, in.unused_great_people_points);
    return {base, Simulation::Religion::add(in.tributaries_percent, in.great_people_percent)};
}

// Linux XP2 RVA 0x2b5f500
Simulation::Religion::Q8 Religion::GetFaithYield(const GameCore::Game::Religion& game, const Simulation::Religion::FaithInputs& in) const {
    const auto yield = CalculateFaithYield(game, in);
    return Simulation::Religion::add(yield.base, Simulation::Religion::Q8(Simulation::Religion::I64{yield.base} * yield.modifier_percent / Simulation::Religion::whole(100)));
}

// Linux XP2 RVA 0x2b60e30
bool Religion::CanAffordUnit(std::uint32_t city, Simulation::Religion::Id unit, Simulation::Religion::Id formation,
                                   const Simulation::Religion::FaithInputs& in, Simulation::Religion::FaithEffects& effects) const {
    return Simulation::Religion::affordable(id, city, Simulation::Religion::FaithItem::unit, unit, formation, in, effects);
}

// Linux XP2 RVA 0x2b60eb0
bool Religion::CanAffordBuilding(std::uint32_t city, Simulation::Religion::Id building,
                                       const Simulation::Religion::FaithInputs& in, Simulation::Religion::FaithEffects& effects) const {
    return Simulation::Religion::affordable(id, city, Simulation::Religion::FaithItem::building, building, 0, in, effects);
}

// Linux XP2 RVA 0x2b60f30
bool Religion::CanAffordDistrict(std::uint32_t city, Simulation::Religion::Id district,
                                       const Simulation::Religion::FaithInputs& in, Simulation::Religion::FaithEffects& effects) const {
    return Simulation::Religion::affordable(id, city, Simulation::Religion::FaithItem::district, district, 0, in, effects);
}

// Linux XP2 RVA 0x2b60fb0
bool Religion::CanAffordPlot(std::uint32_t, Simulation::PlotCoord&) const {
    return false;
}

// Linux XP2 RVA 0x2b5f550
void Religion::CheckNewPurchases(Simulation::Religion::Q8 delta, const Simulation::Religion::FaithInputs& in, Simulation::Religion::FaithEffects& effects) const {
    if (!in.accepts_notifications) return;
    const auto& state = in.world.players.at(id);
    const auto projected = Simulation::Religion::add_clamped(state.GetFaithBalance(), delta);
    const auto check_item = [&](Simulation::Religion::FaithItem kind, Simulation::Religion::Id type) {
        for (const auto& city : in.cities) {
            if (!Simulation::Religion::eligible_for_notice(city, kind, type, effects)) continue;
            const auto cost = Simulation::Religion::faith_cost(city, kind, type, 0, effects);
            if (cost <= (projected >> 8) && cost > (state.GetFaithBalance() >> 8)) {
                effects.NotifyPurchase(id, kind, type);
                break;
            }
        }
    };
    for (Simulation::Religion::Id type = 0; type < std::ssize(in.units); ++type) {
        const auto& unit = in.units[type];
        if (unit.religious_strength > 0 || unit.enabled_by_religion) check_item(Simulation::Religion::FaithItem::unit, type);
    }
    for (Simulation::Religion::Id type = 0; type < std::ssize(in.buildings_enabled_by_religion); ++type) {
        if (in.buildings_enabled_by_religion[type]) check_item(Simulation::Religion::FaithItem::building, type);
    }
    effects.PurchaseSignal(id, projected, state.GetFaithBalance());
}

// Linux XP2 RVA 0x2b5fcd0
void Religion::CheckNotifications(const GameCore::Game::Religion& game, Simulation::Religion::FaithEffects& effects) const {
    if (game.rules.found_pantheons) effects.Notify(id, Simulation::Religion::FaithNotice::choose_pantheon);
    if (game.rules.found_religions) {
        effects.Notify(id, Simulation::Religion::FaithNotice::choose_religion);
        effects.Notify(id, Simulation::Religion::FaithNotice::choose_belief);
    }
}

// Linux XP2 RVA 0x2b60740
void Religion::SpreadReligionFromOneCity(Simulation::Religion::Id type, const GameCore::City::Religion* source,
                                                const GameCore::Game::Religion& game) const {
    if (!source) return;
    for (auto* target : game.ever_alive_cities) {
        if (source->parent->location == target->parent->location) continue;
        const auto pressure = GetAdjacentCityReligiousPressure(type, *source, *target, game);
        if (pressure <= 0) continue;
        target->AddReligiousPressure(type, pressure, Simulation::Religion::none, game);
        target->SetNextReligionDirty();
    }
}

// Linux XP2 RVA 0x2b5fbd0
void Religion::SpreadMyReligion(const GameCore::Game::Religion& game) const {
    const auto type = GetReligionTypeCreated(game);
    if (type == Simulation::Religion::none) return;
    for (const auto* city : game.ever_alive_cities) {
        if (city->GetMajorityReligion() == type) SpreadReligionFromOneCity(type, city, game);
    }
}

// Linux XP2 RVA 0x2b5f430
void Religion::DoReligion(const GameCore::Game::Religion& game, const Simulation::Religion::FaithInputs& in, Simulation::Religion::FaithEffects& effects) {
    const auto delta = GetFaithYield(game, in);
    CheckNewPurchases(delta, in, effects);
    ChangeFaithBalance(delta, in.world, effects);
    if (!in.world.players.at(id).HasCreatedPantheon() &&
        CanCreatePantheon(true, game, in.world) && !in.is_human) {
        EditPlayer().GetReligiousAI().ChoosePantheon();
    }
    SpreadMyReligion(game);
    game.UpdateNextReligionForCities();
    CheckNotifications(game, effects);
}

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x2b61690
Simulation::Religion::I32 Religion::GetSpreadModifier() const {
    return spread_tech != Simulation::Religion::none && has_spread_tech ? Simulation::Religion::add(spread_modifier, tech_modifier) : spread_modifier;
}

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x2b60910
Simulation::Religion::Q8 Religion::GetAdjacentCityReligiousPressure(Simulation::Religion::Id type, const GameCore::City::Religion& source,
    const GameCore::City::Religion& target, const GameCore::Game::Religion& game) const {
    const auto* from = game.GetReligion(source.GetMajorityReligion());
    const auto* to = game.GetReligion(target.GetMajorityReligion());
    if (from && to && from != to && game.effects.ReligiousAlliance(from->founder, to->founder)) {
        return 0;
    }
    if (target.IsReligionIgnorePressure()) {
        const auto* founded = game.GetReligionCreatedByPlayer(target.parent->owner.id);
        if (founded && founded->type != type) return 0;
    }
    const auto distance = game.map.GetPlotDistance(game.map.GetPlotIndex(source.parent->location),
                                                   game.map.GetPlotIndex(target.parent->location));
    if (source.GetMajorityReligion() != type) return 0;
    Simulation::Religion::Q8 pressure = distance <= GetSpreadDistance() ? source.GetPressureFromCity(game) : 0;
    pressure = Simulation::Religion::add(pressure, game.effects.TradePressure(source, target, type, false));
    return Simulation::Religion::add(pressure, game.effects.TradePressure(source, target, type, true));
}

} // namespace GameCore::Player

namespace GameCore::Player {

// XP2 pending 0x2b5e670
void Religion::Destruct() {
    /* XP2 assembly
    0x2b5e670: push   rbx
    0x2b5e671: mov    rbx,rdi
    0x2b5e674: lea    rdi,[rbx+0x410]
    0x2b5e67b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2b5e680: lea    rdi,[rbx+0x3e8]
    0x2b5e687: call   1e2db90 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e68c: lea    rdi,[rbx+0x3d0]
    0x2b5e693: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e698: lea    rdi,[rbx+0x3b8]
    0x2b5e69f: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e6a4: lea    rdi,[rbx+0x3a0]
    0x2b5e6ab: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e6b0: lea    rdi,[rbx+0x388]
    0x2b5e6b7: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e6bc: lea    rdi,[rbx+0x370]
    0x2b5e6c3: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e6c8: lea    rdi,[rbx+0x358]
    0x2b5e6cf: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e6d4: lea    rdi,[rbx+0x340]
    0x2b5e6db: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e6e0: lea    rdi,[rbx+0x328]
    0x2b5e6e7: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e6ec: lea    rdi,[rbx+0x310]
    0x2b5e6f3: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e6f8: lea    rdi,[rbx+0x2e8]
    0x2b5e6ff: call   1e2db90 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e704: lea    rdi,[rbx+0x2d0]
    0x2b5e70b: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e710: lea    rdi,[rbx+0x2b8]
    0x2b5e717: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e71c: lea    rdi,[rbx+0x2a0]
    0x2b5e723: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e728: lea    rdi,[rbx+0x288]
    0x2b5e72f: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e734: lea    rdi,[rbx+0x270]
    0x2b5e73b: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e740: lea    rdi,[rbx+0x258]
    0x2b5e747: call   1f377d0 <FAutoVariable<GameCore::TechTypes, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e74c: lea    rdi,[rbx+0x240]
    0x2b5e753: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e758: lea    rdi,[rbx+0x228]
    0x2b5e75f: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e764: lea    rdi,[rbx+0x210]
    0x2b5e76b: call   1ec5500 <FAutoVariable<bool, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e770: lea    rdi,[rbx+0x1f8]
    0x2b5e777: call   1ec5500 <FAutoVariable<bool, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e77c: lea    rdi,[rbx+0x1e0]
    0x2b5e783: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e788: lea    rdi,[rbx+0x1c8]
    0x2b5e78f: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e794: lea    rdi,[rbx+0x1b0]
    0x2b5e79b: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e7a0: lea    rdi,[rbx+0x198]
    0x2b5e7a7: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e7ac: lea    rdi,[rbx+0x168]
    0x2b5e7b3: call   1fb2960 <FAutoVariable<eastl::vector<GameCore::Player::ReligionBuildingYieldModifier, eastl::allocator>, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e7b8: lea    rdi,[rbx+0x138]
    0x2b5e7bf: call   1e0d390 <FAutoVariable<eastl::vector<GameCore::Player::BeliefYield, eastl::allocator>, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e7c4: lea    rdi,[rbx+0x120]
    0x2b5e7cb: call   1f778c0 <FAutoVariable<GameCore::PlotCoord, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e7d0: lea    rdi,[rbx+0x108]
    0x2b5e7d7: call   1ed8210 <FAutoVariable<GameCore::GreatPersonIndividualTypes, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e7dc: lea    rdi,[rbx+0xf0]
    0x2b5e7e3: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e7e8: lea    rdi,[rbx+0xd8]
    0x2b5e7ef: call   1e23420 <FAutoVariable<GameCore::BeliefTypes, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e7f4: lea    rdi,[rbx+0xc0]
    0x2b5e7fb: call   1e23aa0 <FAutoVariable<FixedPointT<8u>, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e800: lea    rdi,[rbx+0xa8]
    0x2b5e807: call   1e23aa0 <FAutoVariable<FixedPointT<8u>, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e80c: lea    rdi,[rbx+0x98]
    0x2b5e813: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2b5e818: mov    rdi,rbx
    0x2b5e81b: pop    rbx
    0x2b5e81c: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
    ::xp2::unimplemented(0x2b5e670);
}

} // namespace GameCore::Player
