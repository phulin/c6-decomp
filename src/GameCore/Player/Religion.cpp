#include "GameCore/Player/Religion/ArchiveValues.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Game/Instance/Initialization.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/City/CityReligiousPressure.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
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

Religion::ArchiveValues Religion::Values() {
    return {*this};
}

bool Religion::HasReligionStrengthEntries() const {
    return !m_aUnitsReligionStrengthByReligion.m_value.empty();
}

Religion::Religion(int player, std::uint32_t civilization, bool major, Simulation::ArchiveSync* sync)
    : id(player), level(civilization), is_major(major), m_syncArchive(*this, "PlayerReligion", sync) {}

Religion::Religion(Instance* owner, int player) : Religion(player) {
    parent = owner;
    m_iStartInquisitionCharges.m_value = 0;
    m_eGreatPersonFounder.m_value = 0;
    m_eSpreadEnhancingTech.m_value = 0;
    m_iSpreadDistance.m_value = 0;
}

// Linux XP2 RVA 0x2b5d9b0
Religion Religion::Construct(Instance* owner) {
    const Simulation::Religion::Id id = owner ? owner->GetID() : Simulation::Religion::none;
    // Archive values are zero before Reset applies the gameplay sentinels and distance rule.
    if (owner && owner->game && owner->game->grants) {
        auto& players = owner->game->grants->faith.players;
        if (id >= 0 && static_cast<std::size_t>(id) < players.size()) players[id] = {0, 0};
    }
    return Religion(owner, id);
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
    m_pGameReligion = &rules.lifetime.world.religions;
    id = GetPlayer().GetID();
    archive_id = ComponentID{GameCore::PlayerTypes(id), 0, ComponentID::PLAYER_RELIGION}.GetBits();
    m_syncArchive.SetID(archive_id);
    m_aUnitsReligionStrengthByReligion.m_value.assign(actions->lifetime.world.religions.religion_hashes.size(), 0);
    m_kGreatPersonActivatedHandle.Unsubscribe();
    m_kGreatPersonActivatedHandle = activated.SubscribeHandle([this](const GameCore::Unit::Instance* unit, Simulation::Religion::Id person) {
        OnGreatPersonActivated(unit, person);
    }, &activation_endpoint);
    Reset(promotion_classes);
}

// Linux XP2 RVA 0x2b5eaa0
void Religion::Reset(std::size_t promotion_classes) {
    const auto& world = actions->lifetime.world;
    auto& faith = world.grants.faith.players.at(id);
    faith.faith_q8 = 0;
    m_xFaithRateChange.m_value.raw = 0;
    faith.pantheon = Simulation::Religion::none;
    m_iNumBeliefsEarned.m_value = 0;
    m_eGreatPersonFounder.m_value = Simulation::Religion::none;
    m_kHolyCityCoord.m_value = Simulation::PlotCoord::Default();
    m_BeliefYields.m_value.clear();
    m_BuildingYieldModifiers.m_value.clear();
    m_iReligionBuildingDiscount.m_value = 0;
    m_iSpreadDistance.m_value = world.religions.rules.adjacent_distance;
    m_iCombatLoss.m_value = 0;
    m_iAddFaithHarvestModifier.m_value = 0;
    m_iAddFaithChopModifier.m_value = 0;
    m_iAddFaithBarbarianPlunderModifier.m_value = 0;
    m_bAdoptsAllyFoundedReligions.m_value = false;
    m_bTreatAllyCapitalAsHolyCity.m_value = 0;
    m_bTreatHolySitesAsHolyCity.m_value = 0;
    m_bInquisition.m_value = 0;
    m_bGainsAllFollowerBeliefs.m_value = false;
    m_bFounderBeliefOfMajorityReligion.m_value = false;
    m_iFaithPerPeacefulReligionFounder.m_value = 0;
    m_iSpreadMultiplier.m_value = 0;
    m_eSpreadEnhancingTech.m_value = Simulation::Religion::none;
    m_iTechEnabledSpreadMultiplier.m_value = 0;
    m_iNaturalWonderRelic.m_value = 0;
    m_iFaithFromDispersal.m_value = 0;
    m_iReligiousPressurePerGreatPersonActivated.m_value = 0;
    m_aiEnableWallAttackWholeGameSameReligion.edit() = 0;
    m_aiEnableWallAttackWholeGameSameReligionPromotionClass.edit().assign(promotion_classes, 0);
    m_iStartInquisitionCharges.m_value = Simulation::Religion::none;
    m_iSpreadTradeRoutePressureDestinationModifier.m_value = 0;
    m_iSpreadTradeRoutePressureOriginModifier.m_value = 0;
}

// Linux XP2 RVA 0x2b5edc0
void Religion::Uninitialize() {
    archive_id = UINT32_MAX;
    m_syncArchive.SetID(archive_id);
    parent = nullptr;
    id = Simulation::Religion::none;
    actions = nullptr;
    m_pGameReligion = nullptr;
    m_kGreatPersonActivatedHandle.Unsubscribe();
    activation_endpoint.reset();
}

// Linux XP2 RVA 0x2b61050
bool Religion::HasReligiousFoundingUnit(std::span<const bool> can_found) const {
    for (std::size_t index = 0; index < can_found.size(); ++index) {
        if (can_found[index] && GetPlayer().GetUnits()->GetNumUnitsOfType(Simulation::Religion::Id(index)) > 0) return true;
    }
    return false;
}

// Linux XP2 RVA 0x29ecc30
Simulation::Religion::Id Religion::GetGreatPersonFounder() const { return m_eGreatPersonFounder.m_value; }

// Linux XP2 RVA 0x2423f50
void Religion::ChangeReligiousPressurePerGreatPersonActivated(Simulation::Religion::Id delta) {
    auto& value = m_iReligiousPressurePerGreatPersonActivated.m_value;
    value = Simulation::Religion::add(value, delta);
}

// Linux XP2 RVA 0x2b62490
Simulation::Religion::Id Religion::GetReligiousPressurePerGreatPersonActivated() const {
    return m_iReligiousPressurePerGreatPersonActivated.m_value;
}

// Linux XP2 RVA 0x2b5e980
void Religion::OnGreatPersonActivated(const GameCore::Unit::Instance* unit, Simulation::Religion::Id person) const {
    if (!unit || person == Simulation::Religion::none || unit->GetOwner() != GetPlayer().GetID()) return;
    const auto& game = *m_pGameReligion;
    if (!unit->GetPlot(game.map) || GetReligiousPressurePerGreatPersonActivated() <= 0) return;
    Simulation::Religion::Id type = GetReligionTypeCreated(game);
    if (type == Simulation::Religion::none) type = GetReligionInMajorityOfCities(game);
    if (type == Simulation::Religion::none) return;
    actions->SpreadReligiousPressure(type, Simulation::Religion::none, unit->GetLocation(), unit->GetOwner(),
        GetReligiousPressurePerGreatPersonActivated(), Simulation::Religion::whole(-1), actions->victory_range);
}

// Linux XP2 RVA 0x2421610
void Religion::ChangeFaithFromDispersal(Simulation::Religion::Id delta) {
    m_iFaithFromDispersal.m_value = Simulation::Religion::add(m_iFaithFromDispersal.m_value, delta);
}

// Linux XP2 RVA 0x2423ed0
void Religion::ChangeFaithHarvestModifier(Simulation::Religion::Id delta) {
    auto& value = m_iAddFaithHarvestModifier.m_value;
    value = Simulation::Religion::add(value, delta);
}

// Linux XP2 RVA 0x2d9fb70
Simulation::Religion::Id Religion::GetFaithHarvestModifier() const { return m_iAddFaithHarvestModifier.m_value; }

// Linux XP2 RVA 0x2423f00
void Religion::ChangeFaithChopModifier(Simulation::Religion::Id delta) {
    auto& value = m_iAddFaithChopModifier.m_value;
    value = Simulation::Religion::add(value, delta);
}

// Linux XP2 RVA 0x24243a0
void Religion::SetNaturalWonderRelic(Simulation::Religion::Id delta) {
    auto& value = m_iNaturalWonderRelic.m_value;
    value = Simulation::Religion::add(value, delta);
}

// Linux XP2 RVA 0x2422220
void Religion::ChangeReligionBuildingDiscount(Simulation::Religion::Id delta) {
    m_iReligionBuildingDiscount.m_value = Simulation::Religion::add(m_iReligionBuildingDiscount.m_value, delta);
}

// Linux XP2 RVA 0x2889760
Simulation::Religion::Id Religion::GetReligionBuildingDiscount() const { return m_iReligionBuildingDiscount.m_value; }

// Linux XP2 RVA 0x2b60680
void Religion::AddReligiousBuildingModifier(Simulation::Religion::Id yield, Simulation::Religion::Id percent, bool founder_only) {
    m_BuildingYieldModifiers.m_value.push_back({yield, percent, founder_only});
}

// Linux XP2 RVA 0x2b606e0
Simulation::Religion::Id Religion::GetWorshipBuilding(const GameCore::Game::Religion& game) const {
    const auto* founded = game.GetReligionCreatedByPlayer(id);
    return founded && !founded->enabled_buildings.empty() ? int(founded->enabled_buildings.front()) : Simulation::Religion::none;
}

// Linux XP2 RVA 0x2b61630
void Religion::SetTreatHolySitesAsHolyCities(bool value) { m_bTreatHolySitesAsHolyCity.m_value = value; }

// Linux XP2 RVA 0x28c5340
bool Religion::TreatHolySitesAsHolyCities() const { return m_bTreatHolySitesAsHolyCity.m_value != 0; }

// Linux XP2 RVA 0x2b61670
void Religion::SetTreatAllyCapitalAsHolyCity(bool value) { m_bTreatAllyCapitalAsHolyCity.m_value = value; }

// Linux XP2 RVA 0x28c5330
bool Religion::TreatAllyCapitalAsHolyCity() const { return m_bTreatAllyCapitalAsHolyCity.m_value != 0; }

// Linux XP2 RVA 0x242c9f0
void Religion::ChangeSpreadTradeRoutePressureDestinationModifier(Simulation::Religion::Id delta) {
    auto& value = m_iSpreadTradeRoutePressureDestinationModifier.m_value;
    value = Simulation::Religion::add(value, delta);
}

// Linux XP2 RVA 0x242ca10
void Religion::ChangeSpreadTradeRoutePressureOriginModifier(Simulation::Religion::Id delta) {
    auto& value = m_iSpreadTradeRoutePressureOriginModifier.m_value;
    value = Simulation::Religion::add(value, delta);
}

// Linux XP2 RVA 0x2c0d7e0
Simulation::Religion::Id Religion::GetSpreadTradeRoutePressureDestinationModifier() const {
    return m_iSpreadTradeRoutePressureDestinationModifier.m_value;
}

// Linux XP2 RVA 0x2c0d7c0
Simulation::Religion::Id Religion::GetSpreadTradeRoutePressureOriginModifier() const {
    return m_iSpreadTradeRoutePressureOriginModifier.m_value;
}

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x2b61020
bool Religion::IsReligionCreatedBy(Simulation::Religion::Id type, Simulation::Religion::Id founder, const GameCore::Game::Religion& game) const {
    const auto* row = game.GetReligionCreatedByPlayer(id);
    return row && row->type == type && row->founder == founder;
}

// Linux XP2 RVA 0x217a440
bool Religion::GainsFounderBeliefOfMajorityReligion() const { return m_bFounderBeliefOfMajorityReligion.m_value; }

// Linux XP2 RVA 0x2421290
void Religion::SetFounderBeliefOfMajorityReligion(bool value) { m_bFounderBeliefOfMajorityReligion.m_value = value; }

// Linux XP2 RVA 0x2b61600
bool Religion::GainsAllFollowerBeliefs() const { return m_bGainsAllFollowerBeliefs.m_value; }

// Linux XP2 RVA 0x2b61610
void Religion::SetGainsAllFollowerBeliefs(bool value) { m_bGainsAllFollowerBeliefs.m_value = value; }

// Linux XP2 RVA 0x28c52b0
bool Religion::AdoptsAllyFoundedReligions() const { return m_bAdoptsAllyFoundedReligions.m_value; }

// Linux XP2 RVA 0x2b61650
void Religion::SetAdoptsAllyFoundedReligions(bool value) { m_bAdoptsAllyFoundedReligions.m_value = value; }

// Linux XP2 RVA 0x2b616f0
void Religion::SetSpreadModifier(Simulation::Religion::Id amount, Simulation::Religion::Id technology, Simulation::Religion::Id extra) {
    m_iSpreadMultiplier.m_value = amount;
    m_eSpreadEnhancingTech.m_value = technology;
    m_iTechEnabledSpreadMultiplier.m_value = extra;
}

// Linux XP2 RVA 0x24222a0
void Religion::ChangeSpreadDistance(Simulation::Religion::Id delta) {
    auto& value = m_iSpreadDistance.m_value;
    value = Simulation::Religion::add(value, delta);
}

// Linux XP2 RVA 0x2b625d0
Simulation::Religion::Id Religion::GetSpreadDistance() const { return m_iSpreadDistance.m_value; }

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x2b61290
bool Religion::HasLaunchedInquisition() const {
    return m_bInquisition.m_value != 0;
}

// Linux XP2 RVA 0x2b612a0
void Religion::SetLaunchedInquisition(bool value) {
    m_bInquisition.m_value = value;
}

// Linux XP2 RVA 0x2da03f0
Simulation::Religion::Id Religion::GetStartInquisitionCharges() const {
    return m_iStartInquisitionCharges.m_value;
}

// Linux XP2 RVA 0x24289b0
void Religion::SetStartInquisitionCharges(Simulation::Religion::Id value) {
    m_iStartInquisitionCharges.m_value = value;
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
    return m_xFaithRateChange.m_value.raw;
}

// Linux XP2 RVA 0x2b60d20
void Religion::SetFaithRateChange(Simulation::Religion::Q8 rate, Simulation::Religion::FaithEffects& effects) {
    if (m_xFaithRateChange.m_value.raw == rate) return;
    m_xFaithRateChange.m_value.raw = rate;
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
    m_BeliefYields.m_value.push_back({kind, yield, amount, divisor, district});
}

// Linux XP2 RVA 0x2b602c0
Simulation::Religion::Q8 Religion::GetYieldFromBeliefs(Simulation::Religion::Id yield, const GameCore::Game::Religion& game) const {
    const Simulation::Religion::ReligionStats stats{*this, game};
    Simulation::Religion::Q8 total = 0;
    for (const auto& row : m_BeliefYields.m_value) {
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
    auto& value = m_iFaithPerPeacefulReligionFounder.m_value;
    value = Simulation::Religion::add(value, delta);
}

// Linux XP2 RVA 0x2b604b0
Simulation::Religion::I32 Religion::GetFaithFromPeacefulReligionFounders(
    const GameCore::Game::Religion& game, std::span<const Simulation::Religion::MajorDiplomacy> alive_majors) const {
    const auto rate = m_iFaithPerPeacefulReligionFounder.m_value;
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
    return m_eSpreadEnhancingTech.m_value != Simulation::Religion::none && has_spread_tech
        ? Simulation::Religion::add(m_iSpreadMultiplier.m_value, m_iTechEnabledSpreadMultiplier.m_value)
        : m_iSpreadMultiplier.m_value;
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

// Linux XP2 RVA 0x2b5e670
Religion::~Religion() = default;

} // namespace GameCore::Player
