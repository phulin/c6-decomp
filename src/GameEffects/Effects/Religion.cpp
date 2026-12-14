#include "GameEffects/Effects/Religion.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/Requirements/Emergency.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Combat/Ranged.hpp"

namespace Simulation::ReligionEffects {
namespace {
Id negate(Id value) { return Id(0u - std::uint32_t(value)); }
} // namespace

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23479a0
bool AdjustCityReligionExtraPromotions::Initialize(Simulation::ReligionEffects::Q8 amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2347a20
bool AdjustCityReligionExtraPromotions::Apply(GameCore::City::Religion& subject) const {
    subject.ChangeNumExtraPromotions(amount);
    return true;
}

// Linux XP2 RVA 0x2347a40
bool AdjustCityReligionExtraPromotions::Remove(GameCore::City::Religion& subject) const {
    subject.ChangeNumExtraPromotions(Simulation::ReligionEffects::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23a9450
bool AdjustUnitFaithOnDistrictPlunder::Initialize(Simulation::ReligionEffects::Q8 amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a94d0
bool AdjustUnitFaithOnDistrictPlunder::Apply(GameCore::Unit::Religion& subject) const {
    subject.ChangeDistrictFaithOnPlunder(amount);
    return true;
}

// Linux XP2 RVA 0x23a94f0
bool AdjustUnitFaithOnDistrictPlunder::Remove(GameCore::Unit::Religion& subject) const {
    subject.ChangeDistrictFaithOnPlunder(Simulation::ReligionEffects::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23a9530
bool AdjustUnitFaithOnImprovementPlunder::Initialize(Simulation::ReligionEffects::Q8 amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a95b0
bool AdjustUnitFaithOnImprovementPlunder::Apply(GameCore::Unit::Religion& subject) const {
    subject.ChangeImprovementFaithOnPlunder(amount);
    return true;
}

// Linux XP2 RVA 0x23a95d0
bool AdjustUnitFaithOnImprovementPlunder::Remove(GameCore::Unit::Religion& subject) const {
    subject.ChangeImprovementFaithOnPlunder(Simulation::ReligionEffects::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23a8630
bool AdjustReligionAwardsEnvoyReligiousPressure::Initialize(Simulation::ReligionEffects::Q8 amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a86b0
bool AdjustReligionAwardsEnvoyReligiousPressure::Apply(GameCore::Game::Religion& game, Simulation::ReligionEffects::Id type) const {
    auto* data = game.EditReligion(type);
    if (!data) return false;
    data->SetAwardsEnvoyReligiousPressure(amount);
    return true;
}

// Linux XP2 RVA 0x23a8710
bool AdjustReligionAwardsEnvoyReligiousPressure::Remove(GameCore::Game::Religion&, Simulation::ReligionEffects::Id) const { return false; }

// Linux XP2 RVA 0x23ae5f0
bool GrantReligiousPressureVersusEmergencyMembers::Initialize(
    Simulation::Requirements::Object context, Simulation::ReligionEffects::Q8 amount_q8, Simulation::ReligionEffects::Q8 range_q8) {
    owner = std::move(context);
    amount = amount_q8 >> 8;
    range = range_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23ae710
bool GrantReligiousPressureVersusEmergencyMembers::Apply(
    const GameCore::City::Religion& subject, const GameCore::Game::Religion& game, const Simulation::Requirements::EmergencyQueries& queries) const {
    const auto key = queries.key(owner);
    if (!key) return true;
    const auto* emergency = queries.manager.congress.emergencies.EditEmergency(*key);
    if (!emergency) return true;

    const auto founded = [&](Simulation::ReligionEffects::Id player) {
        const auto* data = game.GetReligionCreatedByPlayer(player);
        return data ? data->type : Simulation::Religion::none;
    };
    const Simulation::ReligionEffects::Id type = founded(emergency->GetTarget());
    if (type == Simulation::Religion::none) return false;
    std::vector<Simulation::ReligionEffects::Id> members;
    for (auto it = emergency->GetMemberPlayers(); it != emergency->GetMemberPlayersEnd(); ++it)
        members.push_back(founded(*it));

    // The member list is a snapshot. Pressure changes can notify subscribers synchronously.
    for (auto* city : game.ever_alive_cities) {
        if (game.map.GetPlotDistance(city->GetCity().location, subject.GetCity().location) > range) continue;
        city->AddReligiousPressure(type, Simulation::ReligionEffects::Q8(std::uint32_t(amount) << 8), Simulation::Religion::none, game);
        for (Simulation::ReligionEffects::Id member : members) {
            if (member != Simulation::Religion::none)
                city->RemovePressureOneReligion(member, Simulation::ReligionEffects::Q8(std::uint32_t(amount) << 8),
                                                emergency->GetTarget(), game);
        }
    }
    return true;
}

// Linux XP2 RVA 0x23aea20
bool GrantReligiousPressureVersusEmergencyMembers::Remove(const GameCore::City::Religion&) const { return false; }

// Linux XP2 RVA 0x23aea30
bool GrantReligiousPressureVersusEmergencyMembers::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x2357310
bool AdjustUnitEvictPercent::Initialize(Simulation::ReligionEffects::Q8 amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2357390
bool AdjustUnitEvictPercent::Apply(GameCore::Unit::Religion& subject) const {
    subject.ChangeEvictPercent(amount);
    return true;
}

// Linux XP2 RVA 0x23573b0
bool AdjustUnitEvictPercent::Remove(GameCore::Unit::Religion& subject) const {
    subject.ChangeEvictPercent(Simulation::ReligionEffects::negate(amount));
    return true;
}

// Linux XP2 RVA 0x2357930
bool AdjustUnitForeignSpread::Initialize(Simulation::ReligionEffects::Q8 amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23579b0
bool AdjustUnitForeignSpread::Apply(GameCore::Unit::Religion& subject) const {
    subject.ChangeForeignSpreadModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23579d0
bool AdjustUnitForeignSpread::Remove(GameCore::Unit::Religion& subject) const {
    subject.ChangeForeignSpreadModifier(Simulation::ReligionEffects::negate(amount));
    return true;
}

// Linux XP2 RVA 0x2359c50
bool AdjustUnitNoForeignSpread::Initialize(bool value) {
    enable = value;
    return true;
}

// Linux XP2 RVA 0x2359cb0
bool AdjustUnitNoForeignSpread::Apply(GameCore::Unit::Religion& subject) const {
    subject.SetNoForeignSpread(enable);
    return true;
}

// Linux XP2 RVA 0x2359cd0
bool AdjustUnitNoForeignSpread::Remove(GameCore::Unit::Religion& subject) const {
    subject.SetNoForeignSpread(!enable);
    return true;
}

// Linux XP2 RVA 0x2359480
bool AdjustUnitLandVictorySpread::Initialize(bool value) {
    enable = value;
    return true;
}

// Linux XP2 RVA 0x23594e0
bool AdjustUnitLandVictorySpread::Apply(GameCore::Unit::Religion& subject) const {
    subject.AddLandVictorySpread();
    return true;
}

// Linux XP2 RVA 0x2359500
bool AdjustUnitLandVictorySpread::Remove(GameCore::Unit::Religion& subject) const {
    subject.RemoveLandVictorySpread();
    return true;
}

// Linux XP2 RVA 0x2359330
bool AdjustUnitInitiationYield::Initialize(Simulation::ReligionEffects::Q8 amount_q8, Simulation::ReligionEffects::Id yield_index) {
    amount = amount_q8 >> 8;
    yield = yield_index;
    return true;
}

// Linux XP2 RVA 0x23593f0
bool AdjustUnitInitiationYield::Apply(GameCore::Unit::Religion& subject) const {
    subject.SetInitiationYield(yield);
    subject.SetInitiationAmount(amount);
    return true;
}

// Linux XP2 RVA 0x2359430
bool AdjustUnitInitiationYield::Remove(GameCore::Unit::Religion& subject) const {
    subject.SetInitiationYield(-1);
    subject.SetInitiationAmount(0);
    return true;
}

// Linux XP2 RVA 0x23d8110
bool AdjustUnitInitiationYieldPopulation::Initialize(Simulation::ReligionEffects::Q8 amount_q8, Simulation::ReligionEffects::Id yield_index) {
    amount = amount_q8 >> 8;
    yield = yield_index;
    return true;
}

// Linux XP2 RVA 0x23d81d0
bool AdjustUnitInitiationYieldPopulation::Apply(GameCore::Unit::Religion& subject) const {
    subject.ChangeInitiationYieldPopulation(yield, amount);
    return true;
}

// Linux XP2 RVA 0x23d81f0
bool AdjustUnitInitiationYieldPopulation::Remove(GameCore::Unit::Religion& subject) const {
    subject.ChangeInitiationYieldPopulation(yield, Simulation::ReligionEffects::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23455d0
bool AdjustBuildingSpreadCharges::Initialize(Simulation::ReligionEffects::Q8 amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2345650
bool AdjustBuildingSpreadCharges::Apply(GameCore::Unit::Religion& subject, Simulation::SkipTurn::Effects& reports) const {
    subject.ChangeSpreadCharges(amount, reports);
    return true;
}

// Linux XP2 RVA 0x2345670
bool AdjustBuildingSpreadCharges::Remove(GameCore::Unit::Religion& subject, Simulation::SkipTurn::Effects& reports) const {
    subject.ChangeSpreadCharges(Simulation::ReligionEffects::negate(amount), reports);
    return true;
}

} // namespace GameEffects::Effects

namespace Simulation::ReligionEffects {

// Linux XP2 RVA 0x24230f0
void PlayerUnits::ChangeExtraSpreadCharges(Id delta) {
    extra_spread_charges = Id(std::uint32_t(extra_spread_charges) + delta);
}

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235b580
bool AdjustUnitSpreadCharges::Initialize(Simulation::Requirements::Object context, Simulation::ReligionEffects::Q8 amount_q8) {
    owner = std::move(context);
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x235b650
void AdjustUnitSpreadCharges::AttachModifier(Simulation::ReligionEffects::Id, const Resolve& resolve) const {
    if (auto* units = resolve(owner)) units->ChangeExtraSpreadCharges(amount);
}

// Linux XP2 RVA 0x235b680
void AdjustUnitSpreadCharges::DetachModifier(Simulation::ReligionEffects::Id, const Resolve& resolve) const {
    if (auto* units = resolve(owner)) units->ChangeExtraSpreadCharges(Simulation::ReligionEffects::negate(amount));
}

// Linux XP2 RVA 0x235b6c0
bool AdjustUnitSpreadCharges::Apply(GameCore::Unit::Religion& unit, Simulation::SkipTurn::Effects& reports) const {
    if (unit.GetSpreadCharges() > 0) unit.ChangeSpreadCharges(amount, reports);
    return true;
}

// Linux XP2 RVA 0x235b700
bool AdjustUnitSpreadCharges::Remove(GameCore::Unit::Instance& unit, Simulation::SkipTurn::Effects& reports,
                                     GameCore::Unit::Manager& lifetime) const {
    if (unit.religion.GetSpreadCharges() > 0) {
        unit.religion.ChangeSpreadCharges(Simulation::ReligionEffects::negate(amount), reports);
        if (unit.religion.GetSpreadCharges() == 0) lifetime.Kill(&unit, true, -1);
    }
    return true;
}

// Linux XP2 RVA 0x23a3720
bool AdjustCityReligionPressure::Initialize(Simulation::ReligionEffects::Q8 amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a37a0
bool AdjustCityReligionPressure::Apply(GameCore::City::Religion& subject) const {
    subject.ChangePressureModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23a37c0
bool AdjustCityReligionPressure::Remove(GameCore::City::Religion& subject) const {
    subject.ChangePressureModifier(Simulation::ReligionEffects::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23a3650
bool AdjustCityReligionIgnorePressure::Initialize(bool value) {
    enable = value;
    return true;
}

// Linux XP2 RVA 0x23a36b0
bool AdjustCityReligionIgnorePressure::Apply(GameCore::City::Religion& subject) const {
    subject.SetReligionIgnorePressure(enable);
    return true;
}

// Linux XP2 RVA 0x23a36d0
bool AdjustCityReligionIgnorePressure::Remove(GameCore::City::Religion& subject) const {
    subject.SetReligionIgnorePressure(!enable);
    return true;
}

// Linux XP2 RVA 0x234bf90
bool AdjustFaithPeacefulReligionFounders::Initialize(Simulation::ReligionEffects::Q8 amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x234c010
bool AdjustFaithPeacefulReligionFounders::Apply(GameCore::Player::Religion& subject) const {
    subject.ChangeFaithPerPeacefulReligionFounder(amount);
    return true;
}

// Linux XP2 RVA 0x234c030
bool AdjustFaithPeacefulReligionFounders::Remove(GameCore::Player::Religion& subject) const {
    subject.ChangeFaithPerPeacefulReligionFounder(Simulation::ReligionEffects::negate(amount));
    return true;
}

// Linux XP2 RVA 0x234c9d0
bool AdjustGainsAllFollowerBeliefs::Initialize(bool value) {
    enable = value;
    return true;
}

// Linux XP2 RVA 0x234ca40
bool AdjustGainsAllFollowerBeliefs::Apply(GameCore::Player::Religion& subject) const {
    subject.SetGainsAllFollowerBeliefs(enable);
    return true;
}

// Linux XP2 RVA 0x234ca70
bool AdjustGainsAllFollowerBeliefs::Remove(GameCore::Player::Religion& subject) const {
    subject.SetGainsAllFollowerBeliefs(!enable);
    return true;
}

// Linux XP2 RVA 0x234cac0
bool AdjustGainsFounderBeliefMajorityReligion::Initialize(bool value) {
    enable = value;
    return true;
}

// Linux XP2 RVA 0x234cb20
bool AdjustGainsFounderBeliefMajorityReligion::Apply(GameCore::Player::Religion& subject) const {
    subject.SetFounderBeliefOfMajorityReligion(enable);
    return true;
}

// Linux XP2 RVA 0x234cb40
bool AdjustGainsFounderBeliefMajorityReligion::Remove(GameCore::Player::Religion& subject) const {
    subject.SetFounderBeliefOfMajorityReligion(!enable);
    return true;
}

// Linux XP2 RVA 0x235cef0
bool AdoptAllyFoundedReligions::Initialize(bool value) {
    enable = value;
    return true;
}

// Linux XP2 RVA 0x235cf50
bool AdoptAllyFoundedReligions::Apply(GameCore::Player::Religion& subject) const {
    subject.SetAdoptsAllyFoundedReligions(enable);
    return true;
}

// Linux XP2 RVA 0x235cf70
bool AdoptAllyFoundedReligions::Remove(GameCore::Player::Religion& subject) const {
    subject.SetAdoptsAllyFoundedReligions(!enable);
    return true;
}

// Linux XP2 RVA 0x2353ad0
bool AdjustReligiousSpreadDistance::Initialize(Simulation::ReligionEffects::Q8 amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2353b50
bool AdjustReligiousSpreadDistance::Apply(GameCore::Player::Religion& subject) const {
    subject.ChangeSpreadDistance(amount);
    return true;
}

// Linux XP2 RVA 0x2353b90
bool AdjustReligiousSpreadDistance::Remove(GameCore::Player::Religion& subject) const {
    subject.ChangeSpreadDistance(Simulation::ReligionEffects::negate(amount));
    return true;
}

// Linux XP2 RVA 0x2353bd0
bool AdjustReligiousSpreadDistance::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x2353c00
bool AdjustReligiousSpreadStrength::Initialize(Simulation::ReligionEffects::Q8 amount_q8, Simulation::ReligionEffects::Id tech_index, Simulation::ReligionEffects::Q8 extra_q8) {
    amount = amount_q8 >> 8;
    technology = tech_index;
    extra = extra_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2353d20
bool AdjustReligiousSpreadStrength::Apply(GameCore::Player::Religion& subject) const {
    subject.SetSpreadModifier(amount, technology, extra);
    return true;
}

// Linux XP2 RVA 0x2353d60
bool AdjustReligiousSpreadStrength::Remove(GameCore::Player::Religion& subject) const {
    subject.SetSpreadModifier(0, -1, 0);
    return true;
}

// Linux XP2 RVA 0x23536c0
bool AdjustReligionAwardsEnvoy::Initialize(bool value) {
    enable = value;
    return true;
}

// Linux XP2 RVA 0x2353730
bool AdjustReligionAwardsEnvoy::Apply(GameCore::Game::Religion& game, Simulation::ReligionEffects::Id type) const {
    auto* row = game.EditReligion(type);
    if (!row) return false;
    row->SetAwardsEnvoy(enable);
    return true;
}

// Linux XP2 RVA 0x2353790
bool AdjustReligionAwardsEnvoy::Remove(GameCore::Game::Religion&, Simulation::ReligionEffects::Id) const {
    return false;
}

// Linux XP2 RVA 0x23538a0
bool AdjustReligionEnableAutoSpread::Initialize(bool value) {
    enable = value;
    return true;
}

// Linux XP2 RVA 0x2353910
bool AdjustReligionEnableAutoSpread::Apply(GameCore::Game::Religion& game, Simulation::ReligionEffects::Id type) const {
    auto* row = game.EditReligion(type);
    if (!row) return false;
    row->SetAutoSpreadsToNewCities(enable);
    return true;
}

// Linux XP2 RVA 0x2353970
bool AdjustReligionEnableAutoSpread::Remove(GameCore::Game::Religion&, Simulation::ReligionEffects::Id) const {
    return false;
}

} // namespace GameEffects::Effects

namespace Simulation::ReligionEffects {

// Linux XP2 RVA 0x21f1150
Simulation::Religion::BeliefYieldType NameToBeliefYieldType(std::uint32_t name) {
    using Kind = Simulation::Religion::BeliefYieldType;
    switch (name) {
    case 0x2e0206b3: return Kind::cities;
    case 0x2bf0aa17: return Kind::followers;
    case 0x3d8939ca: return Kind::foreign_cities;
    case 0x4e39e7f2: return Kind::foreign_followers;
    case 0xa3e7f7d6: return Kind::districts;
    case 0x1786cfca: return Kind::cities_with_wonders;
    default: return Kind(-1);
    }
}

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2343e70
bool AddPlayerBeliefYield::Initialize(Simulation::ReligionEffects::Q8 amount_q8, const char* kind, Simulation::ReligionEffects::Id district,
                                       Simulation::ReligionEffects::Q8 per_q8, Simulation::ReligionEffects::Id yield) {
    row.amount = amount_q8 >> 8;
    row.kind = Simulation::ReligionEffects::NameToBeliefYieldType(GameCore::Utilities::MakeHash(kind));
    row.district = district;
    row.divisor = per_q8 >> 8;
    row.yield = yield;
    return true;
}

// Linux XP2 RVA 0x2344030
bool AddPlayerBeliefYield::Apply(GameCore::Player::Religion& subject) const {
    subject.AddBeliefYield(row.kind, row.yield, row.amount, row.divisor, row.district);
    return true;
}

// Linux XP2 RVA 0x2344060
bool AddPlayerBeliefYield::Remove(GameCore::Player::Religion&) const { return false; }

// Linux XP2 RVA 0x2344070
bool AddPlayerBeliefYield::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x2344180
bool AddReligiousBeliefYield::Initialize(Simulation::ReligionEffects::Q8 amount_q8, const char* kind, Simulation::ReligionEffects::Id district,
                                          Simulation::ReligionEffects::Q8 per_q8, Simulation::ReligionEffects::Id yield) {
    row.amount = amount_q8 >> 8;
    row.kind = Simulation::ReligionEffects::NameToBeliefYieldType(GameCore::Utilities::MakeHash(kind));
    row.district = district;
    row.divisor = per_q8 >> 8;
    row.yield = yield;
    return true;
}

// Linux XP2 RVA 0x2344340
bool AddReligiousBeliefYield::Apply(GameCore::Player::Religion& subject) const {
    subject.AddBeliefYield(row.kind, row.yield, row.amount, row.divisor, row.district);
    return true;
}

// Linux XP2 RVA 0x2344370
bool AddReligiousBeliefYield::Remove(GameCore::Player::Religion&) const { return false; }

// Linux XP2 RVA 0x2344380
bool AddReligiousBeliefYield::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x23443b0
bool AddReligiousBuilding::Initialize(Simulation::ReligionEffects::Id index) {
    building = index;
    return true;
}

// Linux XP2 RVA 0x2344420
bool AddReligiousBuilding::Apply(GameCore::Game::Religion& game, Simulation::ReligionEffects::Id type) const {
    if (!game.EditReligion(type)) return false;
    game.AddBuilding(type, building);
    return true;
}

// Linux XP2 RVA 0x2344470
bool AddReligiousBuilding::Remove(GameCore::Game::Religion&, Simulation::ReligionEffects::Id) const { return false; }

// Linux XP2 RVA 0x2344480
bool AddReligiousBuilding::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x2344610
bool AddReligiousUnit::Initialize(Simulation::ReligionEffects::Id index) {
    unit = index;
    return true;
}

// Linux XP2 RVA 0x2344680
bool AddReligiousUnit::Apply(GameCore::Game::Religion& game, Simulation::ReligionEffects::Id type) const {
    if (!game.EditReligion(type)) return false;
    game.AddUnit(type, unit);
    return true;
}

// Linux XP2 RVA 0x23446d0
bool AddReligiousUnit::Remove(GameCore::Game::Religion&, Simulation::ReligionEffects::Id) const { return false; }

// Linux XP2 RVA 0x23446e0
bool AddReligiousUnit::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x23444b0
bool AddReligiousBuildingMultiplier::Initialize(Simulation::ReligionEffects::Q8 multiplier_q8, Simulation::ReligionEffects::Id index, bool founder) {
    percent = multiplier_q8 >> 8;
    yield = index;
    founder_only = founder;
    return true;
}

// Linux XP2 RVA 0x23445a0
bool AddReligiousBuildingMultiplier::Apply(GameCore::Player::Religion& subject) const {
    subject.AddReligiousBuildingModifier(yield, percent, founder_only);
    return true;
}

// Linux XP2 RVA 0x23445d0
bool AddReligiousBuildingMultiplier::Remove(GameCore::Player::Religion&) const { return false; }

// Linux XP2 RVA 0x23445e0
bool AddReligiousBuildingMultiplier::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x234e6b0
bool AdjustPlayerFaithFromDispersal::Initialize(Simulation::ReligionEffects::Q8 amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x234e730
bool AdjustPlayerFaithFromDispersal::Apply(GameCore::Player::Religion& subject) const {
    subject.ChangeFaithFromDispersal(amount);
    return false;
}

// Linux XP2 RVA 0x234e750
bool AdjustPlayerFaithFromDispersal::Remove(GameCore::Player::Religion& subject) const {
    subject.ChangeFaithFromDispersal(Simulation::ReligionEffects::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23537c0
bool AdjustReligionBuildingDiscount::Initialize(Simulation::ReligionEffects::Q8 amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2353840
bool AdjustReligionBuildingDiscount::Apply(GameCore::Player::Religion& subject) const {
    subject.ChangeReligionBuildingDiscount(amount);
    return true;
}

// Linux XP2 RVA 0x2353860
bool AdjustReligionBuildingDiscount::Remove(GameCore::Player::Religion& subject) const {
    subject.ChangeReligionBuildingDiscount(Simulation::ReligionEffects::negate(amount));
    return true;
}

// Linux XP2 RVA 0x236bb30
bool GrantPlayerFaithFromHarvest::Initialize(Simulation::ReligionEffects::Q8 amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x236bbb0
bool GrantPlayerFaithFromHarvest::Apply(GameCore::Player::Religion& subject) const {
    subject.ChangeFaithHarvestModifier(amount);
    return false;
}

// Linux XP2 RVA 0x236bbd0
bool GrantPlayerFaithFromHarvest::Remove(GameCore::Player::Religion&) const { return false; }

// Linux XP2 RVA 0x236bbe0
bool GrantPlayerFaithFromHarvest::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236bc10
bool GrantPlayerFaithFromRemoveFeature::Initialize(Simulation::ReligionEffects::Q8 amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x236bc90
bool GrantPlayerFaithFromRemoveFeature::Apply(GameCore::Player::Religion& subject) const {
    subject.ChangeFaithChopModifier(amount);
    return false;
}

// Linux XP2 RVA 0x236bcb0
bool GrantPlayerFaithFromRemoveFeature::Remove(GameCore::Player::Religion&) const { return false; }

// Linux XP2 RVA 0x236bcc0
bool GrantPlayerFaithFromRemoveFeature::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236bed0
bool GrantPlayerReligiousPressureGreatPersonActivated::Initialize(Simulation::ReligionEffects::Q8 amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x236bf50
bool GrantPlayerReligiousPressureGreatPersonActivated::Apply(GameCore::Player::Religion& subject) const {
    subject.ChangeReligiousPressurePerGreatPersonActivated(amount);
    return true;
}

// Linux XP2 RVA 0x236bf70
bool GrantPlayerReligiousPressureGreatPersonActivated::Remove(GameCore::Player::Religion& subject) const {
    subject.ChangeReligiousPressurePerGreatPersonActivated(Simulation::ReligionEffects::negate(amount));
    return true;
}

// Linux XP2 RVA 0x236fce0
bool NaturalWonderRelic::Initialize(Simulation::ReligionEffects::Q8 amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x236fd60
bool NaturalWonderRelic::Apply(GameCore::Player::Religion& subject) const {
    subject.SetNaturalWonderRelic(amount);
    return false;
}

// Linux XP2 RVA 0x236fd80
bool NaturalWonderRelic::Remove(GameCore::Player::Religion& subject) const {
    subject.SetNaturalWonderRelic(Simulation::ReligionEffects::negate(amount));
    return false;
}

// Linux XP2 RVA 0x236fda0
bool NaturalWonderRelic::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x23719b0
bool TreatCapitalAsHolyCity::Initialize(bool value) {
    enable = value;
    return true;
}

// Linux XP2 RVA 0x2371a10
bool TreatCapitalAsHolyCity::Apply(GameCore::Player::Religion& subject) const {
    subject.SetTreatAllyCapitalAsHolyCity(enable);
    return true;
}

// Linux XP2 RVA 0x2371a30
bool TreatCapitalAsHolyCity::Remove(GameCore::Player::Religion& subject) const {
    subject.SetTreatAllyCapitalAsHolyCity(!enable);
    return true;
}

// Linux XP2 RVA 0x23af780
bool TreatHolySiteAsHolyCity::Initialize(bool value) {
    enable = value;
    return true;
}

// Linux XP2 RVA 0x23af7e0
bool TreatHolySiteAsHolyCity::Apply(GameCore::Player::Religion& subject) const {
    subject.SetTreatHolySitesAsHolyCities(enable);
    return true;
}

// Linux XP2 RVA 0x23af800
bool TreatHolySiteAsHolyCity::Remove(GameCore::Player::Religion& subject) const {
    subject.SetTreatHolySitesAsHolyCities(!enable);
    return true;
}

// Linux XP2 RVA 0x23d57c0
bool AdjustPlayerTradeRouteReligiousPressure::Initialize(Simulation::ReligionEffects::Q8 amount_q8, bool from, bool to) {
    amount = amount_q8 >> 8;
    origin = from;
    destination = to;
    return true;
}

// Linux XP2 RVA 0x23d58a0
bool AdjustPlayerTradeRouteReligiousPressure::Apply(GameCore::Player::Religion& subject) const {
    if (destination) subject.ChangeSpreadTradeRoutePressureDestinationModifier(amount);
    if (origin) subject.ChangeSpreadTradeRoutePressureOriginModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23d58f0
bool AdjustPlayerTradeRouteReligiousPressure::Remove(GameCore::Player::Religion& subject) const {
    if (destination) subject.ChangeSpreadTradeRoutePressureDestinationModifier(Simulation::ReligionEffects::negate(amount));
    if (origin) subject.ChangeSpreadTradeRoutePressureOriginModifier(Simulation::ReligionEffects::negate(amount));
    return true;
}

} // namespace GameEffects::Effects

namespace Simulation::ReligionEffects {

// Linux XP2 RVA 0x2422760
void ChangeEnableWallAttackWholeGameSameReligion(PlayerWalls& walls, Id delta) {
    walls.same_religion = Id(std::uint32_t(walls.same_religion) + delta);
}

// Linux XP2 RVA 0x2422790
void ChangeEnableWallAttackWholeGameSameReligionPromotionClass(PlayerWalls& walls, Id delta, Id index) {
    auto& count = walls.same_religion_by_class.at(index);
    count = Id(std::uint32_t(count) + delta);
}

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2356f10
bool AdjustUnitEnableWallAttackWholeGameSameReligion::Initialize() { return true; }

// Linux XP2 RVA 0x2356f30
bool AdjustUnitEnableWallAttackWholeGameSameReligion::Apply(Simulation::RangedOperations::PlayerWalls& walls) const {
    Simulation::ReligionEffects::ChangeEnableWallAttackWholeGameSameReligion(walls, 1);
    return true;
}

// Linux XP2 RVA 0x2356f50
bool AdjustUnitEnableWallAttackWholeGameSameReligion::Remove(Simulation::RangedOperations::PlayerWalls& walls) const {
    Simulation::ReligionEffects::ChangeEnableWallAttackWholeGameSameReligion(walls, -1);
    return true;
}

// Linux XP2 RVA 0x2356f90
bool AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass::Initialize(Simulation::ReligionEffects::Id promotion_class) {
    index = promotion_class;
    return true;
}

// Linux XP2 RVA 0x2357000
bool AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass::Apply(Simulation::RangedOperations::PlayerWalls& walls) const {
    Simulation::ReligionEffects::ChangeEnableWallAttackWholeGameSameReligionPromotionClass(walls, 1, index);
    return true;
}

// Linux XP2 RVA 0x2357020
bool AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass::Remove(Simulation::RangedOperations::PlayerWalls& walls) const {
    Simulation::ReligionEffects::ChangeEnableWallAttackWholeGameSameReligionPromotionClass(walls, -1, index);
    return true;
}

// Linux XP2 RVA 0x2343e50
const char* AddPlayerBeliefYield::GetTypeName() { return "EFFECT_ADD_PLAYER_BELIEF_YIELD"; }

// Linux XP2 RVA 0x2343e60
void AddPlayerBeliefYield::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x246a000
void AddPlayerBeliefYield::Construct() {
    /* XP2 assembly
    0x246a000: push   rbx
    0x246a001: mov    rbx,rdi
    0x246a004: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x246a009: mov    rax,QWORD PTR [rip+0x16aa748]        # 3b14758 <vtable for GameEffects::Effects::AddPlayerBeliefYield+0xdabe0>
    0x246a010: add    rax,0x10
    0x246a014: mov    QWORD PTR [rbx],rax
    0x246a017: pop    rbx
    0x246a018: ret
    */
    ::xp2::unimplemented(0x246a000);
}

// Linux XP2 RVA 0x2344160
const char* AddReligiousBeliefYield::GetTypeName() { return "EFFECT_ADD_RELIGIOUS_BELIEF_YIELD"; }

// Linux XP2 RVA 0x2344170
void AddReligiousBeliefYield::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x246aab0
void AddReligiousBeliefYield::Construct() {
    /* XP2 assembly
    0x246aab0: push   rbx
    0x246aab1: mov    rbx,rdi
    0x246aab4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x246aab9: mov    rax,QWORD PTR [rip+0x16aa918]        # 3b153d8 <vtable for GameEffects::Effects::AddReligiousBeliefYield+0xdb720>
    0x246aac0: add    rax,0x10
    0x246aac4: mov    QWORD PTR [rbx],rax
    0x246aac7: pop    rbx
    0x246aac8: ret
    */
    ::xp2::unimplemented(0x246aab0);
}

// Linux XP2 RVA 0x2344390
const char* AddReligiousBuilding::GetTypeName() { return "EFFECT_ADD_RELIGIOUS_BUILDING"; }

// Linux XP2 RVA 0x23443a0
void AddReligiousBuilding::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x246b010
void AddReligiousBuilding::Construct() {
    /* XP2 assembly
    0x246b010: push   rbx
    0x246b011: mov    rbx,rdi
    0x246b014: call   1f98900 <GameEffects::Effects::BeliefEffect::BeliefEffect()@plt>
    0x246b019: mov    rax,QWORD PTR [rip+0x16a37e8]        # 3b0e808 <vtable for GameEffects::Effects::AddReligiousBuilding+0xd4ab0>
    0x246b020: add    rax,0x10
    0x246b024: mov    QWORD PTR [rbx],rax
    0x246b027: pop    rbx
    0x246b028: ret
    */
    ::xp2::unimplemented(0x246b010);
}

// Linux XP2 RVA 0x2344490
const char* AddReligiousBuildingMultiplier::GetTypeName() { return "EFFECT_ADD_RELIGIOUS_BUILDING_MULTIPLIER"; }

// Linux XP2 RVA 0x23444a0
void AddReligiousBuildingMultiplier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x246b590
void AddReligiousBuildingMultiplier::Construct() {
    /* XP2 assembly
    0x246b590: push   rbx
    0x246b591: mov    rbx,rdi
    0x246b594: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x246b599: mov    rax,QWORD PTR [rip+0x169d790]        # 3b08d30 <vtable for GameEffects::Effects::AddReligiousBuildingMultiplier+0xcef18>
    0x246b5a0: add    rax,0x10
    0x246b5a4: mov    QWORD PTR [rbx],rax
    0x246b5a7: pop    rbx
    0x246b5a8: ret
    */
    ::xp2::unimplemented(0x246b590);
}

// Linux XP2 RVA 0x23445f0
const char* AddReligiousUnit::GetTypeName() { return "EFFECT_ADD_RELIGIOUS_UNIT"; }

// Linux XP2 RVA 0x2344600
void AddReligiousUnit::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x246baf0
void AddReligiousUnit::Construct() {
    /* XP2 assembly
    0x246baf0: push   rbx
    0x246baf1: mov    rbx,rdi
    0x246baf4: call   1f98900 <GameEffects::Effects::BeliefEffect::BeliefEffect()@plt>
    0x246baf9: mov    rax,QWORD PTR [rip+0x16a2610]        # 3b0e110 <vtable for GameEffects::Effects::AddReligiousUnit+0xd4258>
    0x246bb00: add    rax,0x10
    0x246bb04: mov    QWORD PTR [rbx],rax
    0x246bb07: pop    rbx
    0x246bb08: ret
    */
    ::xp2::unimplemented(0x246baf0);
}

// Linux XP2 RVA 0x23455b0
const char* AdjustBuildingSpreadCharges::GetTypeName() { return "EFFECT_ADJUST_BUILDING_SPREAD_CHARGES"; }

// Linux XP2 RVA 0x23455c0
void AdjustBuildingSpreadCharges::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x246f180
void AdjustBuildingSpreadCharges::Construct() {
    /* XP2 assembly
    0x246f180: push   rbx
    0x246f181: mov    rbx,rdi
    0x246f184: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x246f189: mov    rax,QWORD PTR [rip+0x1699050]        # 3b081e0 <vtable for GameEffects::Effects::AdjustBuildingSpreadCharges+0xcdce8>
    0x246f190: add    rax,0x10
    0x246f194: mov    QWORD PTR [rbx],rax
    0x246f197: pop    rbx
    0x246f198: ret
    */
    ::xp2::unimplemented(0x246f180);
}

// Linux XP2 RVA 0x2347980
const char* AdjustCityReligionExtraPromotions::GetTypeName() { return "EFFECT_ADJUST_CITY_RELIGION_EXTRA_PROMOTIONS"; }

// Linux XP2 RVA 0x2347990
void AdjustCityReligionExtraPromotions::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2477f30
void AdjustCityReligionExtraPromotions::Construct() {
    /* XP2 assembly
    0x2477f30: push   rbx
    0x2477f31: mov    rbx,rdi
    0x2477f34: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2477f39: mov    rax,QWORD PTR [rip+0x16a6e80]        # 3b1edc0 <vtable for GameEffects::Effects::AdjustCityReligionExtraPromotions+0xe3868>
    0x2477f40: add    rax,0x10
    0x2477f44: mov    QWORD PTR [rbx],rax
    0x2477f47: pop    rbx
    0x2477f48: ret
    */
    ::xp2::unimplemented(0x2477f30);
}

// Linux XP2 RVA 0x23a3630
const char* AdjustCityReligionIgnorePressure::GetTypeName() { return "EFFECT_ADJUST_CITY_RELIGION_IGNORE_PRESSURE"; }

// Linux XP2 RVA 0x23a3640
void AdjustCityReligionIgnorePressure::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x257c830
void AdjustCityReligionIgnorePressure::Construct() {
    /* XP2 assembly
    0x257c830: push   rbx
    0x257c831: mov    rbx,rdi
    0x257c834: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x257c839: mov    rax,QWORD PTR [rip+0x159dcd8]        # 3b1a518 <vtable for GameEffects::Effects::AdjustCityReligionIgnorePressure+0xc9680>
    0x257c840: add    rax,0x10
    0x257c844: mov    QWORD PTR [rbx],rax
    0x257c847: pop    rbx
    0x257c848: ret
    */
    ::xp2::unimplemented(0x257c830);
}

// Linux XP2 RVA 0x23a3700
const char* AdjustCityReligionPressure::GetTypeName() { return "EFFECT_ADJUST_CITY_RELIGION_PRESSURE"; }

// Linux XP2 RVA 0x23a3710
void AdjustCityReligionPressure::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x257cd90
void AdjustCityReligionPressure::Construct() {
    /* XP2 assembly
    0x257cd90: push   rbx
    0x257cd91: mov    rbx,rdi
    0x257cd94: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x257cd99: mov    rax,QWORD PTR [rip+0x1591040]        # 3b0dde0 <vtable for GameEffects::Effects::AdjustCityReligionPressure+0xbcea8>
    0x257cda0: add    rax,0x10
    0x257cda4: mov    QWORD PTR [rbx],rax
    0x257cda7: pop    rbx
    0x257cda8: ret
    */
    ::xp2::unimplemented(0x257cd90);
}

// Linux XP2 RVA 0x234bf70
const char* AdjustFaithPeacefulReligionFounders::GetTypeName() { return "EFFECT_ADJUST_PLAYER_FAITH_PEACEFUL_FOUNDERS"; }

// Linux XP2 RVA 0x234bf80
void AdjustFaithPeacefulReligionFounders::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2488f80
void AdjustFaithPeacefulReligionFounders::Construct() {
    /* XP2 assembly
    0x2488f80: push   rbx
    0x2488f81: mov    rbx,rdi
    0x2488f84: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2488f89: mov    rax,QWORD PTR [rip+0x16879d0]        # 3b10960 <vtable for GameEffects::Effects::AdjustFaithPeacefulReligionFounders+0xd34d8>
    0x2488f90: add    rax,0x10
    0x2488f94: mov    QWORD PTR [rbx],rax
    0x2488f97: pop    rbx
    0x2488f98: ret
    */
    ::xp2::unimplemented(0x2488f80);
}

// Linux XP2 RVA 0x234c9b0
const char* AdjustGainsAllFollowerBeliefs::GetTypeName() { return "EFFECT_ADJUST_GAINS_ALL_FOLLOWER_BELIEFS"; }

// Linux XP2 RVA 0x234c9c0
void AdjustGainsAllFollowerBeliefs::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x248c540
void AdjustGainsAllFollowerBeliefs::Construct() {
    /* XP2 assembly
    0x248c540: push   rbx
    0x248c541: mov    rbx,rdi
    0x248c544: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x248c549: mov    rax,QWORD PTR [rip+0x1686bf0]        # 3b13140 <vtable for GameEffects::Effects::AdjustGainsAllFollowerBeliefs+0xd5678>
    0x248c550: add    rax,0x10
    0x248c554: mov    QWORD PTR [rbx],rax
    0x248c557: pop    rbx
    0x248c558: ret
    */
    ::xp2::unimplemented(0x248c540);
}

// Linux XP2 RVA 0x234caa0
const char* AdjustGainsFounderBeliefMajorityReligion::GetTypeName() { return "EFFECT_ADJUST_GAINS_FOUNDER_BELIEF_MAJORITY_RELIGION"; }

// Linux XP2 RVA 0x234cab0
void AdjustGainsFounderBeliefMajorityReligion::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x248caa0
void AdjustGainsFounderBeliefMajorityReligion::Construct() {
    /* XP2 assembly
    0x248caa0: push   rbx
    0x248caa1: mov    rbx,rdi
    0x248caa4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x248caa9: mov    rax,QWORD PTR [rip+0x168b5f8]        # 3b180a8 <vtable for GameEffects::Effects::AdjustGainsFounderBeliefMajorityReligion+0xda540>
    0x248cab0: add    rax,0x10
    0x248cab4: mov    QWORD PTR [rbx],rax
    0x248cab7: pop    rbx
    0x248cab8: ret
    */
    ::xp2::unimplemented(0x248caa0);
}

// Linux XP2 RVA 0x234e690
const char* AdjustPlayerFaithFromDispersal::GetTypeName() { return "EFFECT_ADJUST_PLAYER_FAITH_FROM_DISPERSAL"; }

// Linux XP2 RVA 0x234e6a0
void AdjustPlayerFaithFromDispersal::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2494c40
void AdjustPlayerFaithFromDispersal::Construct() {
    /* XP2 assembly
    0x2494c40: push   rbx
    0x2494c41: mov    rbx,rdi
    0x2494c44: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2494c49: mov    rax,QWORD PTR [rip+0x167d8f8]        # 3b12548 <vtable for GameEffects::Effects::AdjustPlayerFaithFromDispersal+0xd3ad0>
    0x2494c50: add    rax,0x10
    0x2494c54: mov    QWORD PTR [rbx],rax
    0x2494c57: pop    rbx
    0x2494c58: ret
    */
    ::xp2::unimplemented(0x2494c40);
}

// Linux XP2 RVA 0x23d57a0
const char* AdjustPlayerTradeRouteReligiousPressure::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_RELIGIOUS_PRESSURE"; }

// Linux XP2 RVA 0x23d57b0
void AdjustPlayerTradeRouteReligiousPressure::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2607720
void AdjustPlayerTradeRouteReligiousPressure::Construct() {
    /* XP2 assembly
    0x2607720: push   rbx
    0x2607721: mov    rbx,rdi
    0x2607724: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2607729: mov    rax,QWORD PTR [rip+0x1517848]        # 3b1ef78 <vtable for GameEffects::Effects::AdjustPlayerTradeRouteReligiousPressure+0xc2f30>
    0x2607730: add    rax,0x10
    0x2607734: mov    QWORD PTR [rbx],rax
    0x2607737: pop    rbx
    0x2607738: ret
    */
    ::xp2::unimplemented(0x2607720);
}

// Linux XP2 RVA 0x23536a0
const char* AdjustReligionAwardsEnvoy::GetTypeName() { return "EFFECT_ENABLE_RELIGION_AWARDS_ENVOY"; }

// Linux XP2 RVA 0x23536b0
void AdjustReligionAwardsEnvoy::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24a8980
void AdjustReligionAwardsEnvoy::Construct() {
    /* XP2 assembly
    0x24a8980: push   rbx
    0x24a8981: mov    rbx,rdi
    0x24a8984: call   1f98900 <GameEffects::Effects::BeliefEffect::BeliefEffect()@plt>
    0x24a8989: mov    rax,QWORD PTR [rip+0x1667230]        # 3b0fbc0 <vtable for GameEffects::Effects::AdjustReligionAwardsEnvoy+0xcedd8>
    0x24a8990: add    rax,0x10
    0x24a8994: mov    QWORD PTR [rbx],rax
    0x24a8997: pop    rbx
    0x24a8998: ret
    */
    ::xp2::unimplemented(0x24a8980);
}

// Linux XP2 RVA 0x23a8610
const char* AdjustReligionAwardsEnvoyReligiousPressure::GetTypeName() { return "EFFECT_ENABLE_RELIGION_AWARDS_ENVOY_RELIGIOUS_PRESSURE"; }

// Linux XP2 RVA 0x23a8620
void AdjustReligionAwardsEnvoyReligiousPressure::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2591cb0
void AdjustReligionAwardsEnvoyReligiousPressure::Construct() {
    /* XP2 assembly
    0x2591cb0: push   rbx
    0x2591cb1: mov    rbx,rdi
    0x2591cb4: call   1f98900 <GameEffects::Effects::BeliefEffect::BeliefEffect()@plt>
    0x2591cb9: mov    rax,QWORD PTR [rip+0x15892d8]        # 3b1af98 <vtable for GameEffects::Effects::AdjustReligionAwardsEnvoyReligiousPressure+0xc79a0>
    0x2591cc0: add    rax,0x10
    0x2591cc4: mov    QWORD PTR [rbx],rax
    0x2591cc7: pop    rbx
    0x2591cc8: ret
    */
    ::xp2::unimplemented(0x2591cb0);
}

// Linux XP2 RVA 0x23537a0
const char* AdjustReligionBuildingDiscount::GetTypeName() { return "EFFECT_ADJUST_RELIGION_BUILDING_DISCOUNT"; }

// Linux XP2 RVA 0x23537b0
void AdjustReligionBuildingDiscount::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24a8ee0
void AdjustReligionBuildingDiscount::Construct() {
    /* XP2 assembly
    0x24a8ee0: push   rbx
    0x24a8ee1: mov    rbx,rdi
    0x24a8ee4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24a8ee9: mov    rax,QWORD PTR [rip+0x166d368]        # 3b16258 <vtable for GameEffects::Effects::AdjustReligionBuildingDiscount+0xd53d0>
    0x24a8ef0: add    rax,0x10
    0x24a8ef4: mov    QWORD PTR [rbx],rax
    0x24a8ef7: pop    rbx
    0x24a8ef8: ret
    */
    ::xp2::unimplemented(0x24a8ee0);
}

// Linux XP2 RVA 0x2353880
const char* AdjustReligionEnableAutoSpread::GetTypeName() { return "EFFECT_ENABLE_RELIGION_AUTO_SPREAD"; }

// Linux XP2 RVA 0x2353890
void AdjustReligionEnableAutoSpread::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24a9440
void AdjustReligionEnableAutoSpread::Construct() {
    /* XP2 assembly
    0x24a9440: push   rbx
    0x24a9441: mov    rbx,rdi
    0x24a9444: call   1f98900 <GameEffects::Effects::BeliefEffect::BeliefEffect()@plt>
    0x24a9449: mov    rax,QWORD PTR [rip+0x1671450]        # 3b1a8a0 <vtable for GameEffects::Effects::AdjustReligionEnableAutoSpread+0xd9978>
    0x24a9450: add    rax,0x10
    0x24a9454: mov    QWORD PTR [rbx],rax
    0x24a9457: pop    rbx
    0x24a9458: ret
    */
    ::xp2::unimplemented(0x24a9440);
}

// Linux XP2 RVA 0x2353ab0
const char* AdjustReligiousSpreadDistance::GetTypeName() { return "EFFECT_ADJUST_RELIGIOUS_SPREAD_DISTANCE"; }

// Linux XP2 RVA 0x2353ac0
void AdjustReligiousSpreadDistance::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24a9f00
void AdjustReligiousSpreadDistance::Construct() {
    /* XP2 assembly
    0x24a9f00: push   rbx
    0x24a9f01: mov    rbx,rdi
    0x24a9f04: call   1f98900 <GameEffects::Effects::BeliefEffect::BeliefEffect()@plt>
    0x24a9f09: mov    rax,QWORD PTR [rip+0x165e7c0]        # 3b086d0 <vtable for GameEffects::Effects::AdjustReligiousSpreadDistance+0xc7668>
    0x24a9f10: add    rax,0x10
    0x24a9f14: mov    QWORD PTR [rbx],rax
    0x24a9f17: pop    rbx
    0x24a9f18: ret
    */
    ::xp2::unimplemented(0x24a9f00);
}

// Linux XP2 RVA 0x2353be0
const char* AdjustReligiousSpreadStrength::GetTypeName() { return "EFFECT_ADJUST_RELIGIOUS_SPREAD_STRENGTH"; }

// Linux XP2 RVA 0x2353bf0
void AdjustReligiousSpreadStrength::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24aa460
void AdjustReligiousSpreadStrength::Construct() {
    /* XP2 assembly
    0x24aa460: push   rbx
    0x24aa461: mov    rbx,rdi
    0x24aa464: call   1f98900 <GameEffects::Effects::BeliefEffect::BeliefEffect()@plt>
    0x24aa469: mov    rax,QWORD PTR [rip+0x1676910]        # 3b20d80 <vtable for GameEffects::Effects::AdjustReligiousSpreadStrength+0xdfc78>
    0x24aa470: add    rax,0x10
    0x24aa474: mov    QWORD PTR [rbx],rax
    0x24aa477: pop    rbx
    0x24aa478: ret
    */
    ::xp2::unimplemented(0x24aa460);
}

// Linux XP2 RVA 0x2356ef0
const char* AdjustUnitEnableWallAttackWholeGameSameReligion::GetTypeName() { return "EFFECT_ADJUST_UNIT_ENABLE_WALL_ATTACK_WHOLE_GAME_SAME_RELIGION"; }

// Linux XP2 RVA 0x2356f00
void AdjustUnitEnableWallAttackWholeGameSameReligion::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24b5cb0
void AdjustUnitEnableWallAttackWholeGameSameReligion::Construct() {
    /* XP2 assembly
    0x24b5cb0: push   rbx
    0x24b5cb1: mov    rbx,rdi
    0x24b5cb4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24b5cb9: mov    rax,QWORD PTR [rip+0x165b098]        # 3b10d58 <vtable for GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligion+0xce720>
    0x24b5cc0: add    rax,0x10
    0x24b5cc4: mov    QWORD PTR [rbx],rax
    0x24b5cc7: pop    rbx
    0x24b5cc8: ret
    */
    ::xp2::unimplemented(0x24b5cb0);
}

// Linux XP2 RVA 0x2356f70
const char* AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass::GetTypeName() { return "EFFECT_ADJUST_UNIT_ENABLE_WALL_ATTACK_WHOLE_GAME_SAME_RELIGION_PROMOTION_CLASS"; }

// Linux XP2 RVA 0x2356f80
void AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24b6210
void AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass::Construct() {
    /* XP2 assembly
    0x24b6210: push   rbx
    0x24b6211: mov    rbx,rdi
    0x24b6214: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24b6219: mov    rax,QWORD PTR [rip+0x164fed0]        # 3b060f0 <vtable for GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass+0xc3a18>
    0x24b6220: add    rax,0x10
    0x24b6224: mov    QWORD PTR [rbx],rax
    0x24b6227: pop    rbx
    0x24b6228: ret
    */
    ::xp2::unimplemented(0x24b6210);
}

// Linux XP2 RVA 0x23572f0
const char* AdjustUnitEvictPercent::GetTypeName() { return "EFFECT_ADJUST_UNIT_EVICT_PERCENT"; }

// Linux XP2 RVA 0x2357300
void AdjustUnitEvictPercent::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24b7790
void AdjustUnitEvictPercent::Construct() {
    /* XP2 assembly
    0x24b7790: push   rbx
    0x24b7791: mov    rbx,rdi
    0x24b7794: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b7799: mov    rax,QWORD PTR [rip+0x1659f38]        # 3b116d8 <vtable for GameEffects::Effects::AdjustUnitEvictPercent+0xced80>
    0x24b77a0: add    rax,0x10
    0x24b77a4: mov    QWORD PTR [rbx],rax
    0x24b77a7: xorps  xmm0,xmm0
    0x24b77aa: movups XMMWORD PTR [rbx+0x10],xmm0
    0x24b77ae: pop    rbx
    0x24b77af: ret
    */
    ::xp2::unimplemented(0x24b7790);
}

// Linux XP2 RVA 0x23a9430
const char* AdjustUnitFaithOnDistrictPlunder::GetTypeName() { return "EFFECT_ADJUST_UNIT_FAITH_ON_DISTRICT_PLUNDER"; }

// Linux XP2 RVA 0x23a9440
void AdjustUnitFaithOnDistrictPlunder::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2594de0
void AdjustUnitFaithOnDistrictPlunder::Construct() {
    /* XP2 assembly
    0x2594de0: push   rbx
    0x2594de1: mov    rbx,rdi
    0x2594de4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x2594de9: mov    rax,QWORD PTR [rip+0x1574d98]        # 3b09b88 <vtable for GameEffects::Effects::AdjustUnitFaithOnDistrictPlunder+0xb5fe0>
    0x2594df0: add    rax,0x10
    0x2594df4: mov    QWORD PTR [rbx],rax
    0x2594df7: pop    rbx
    0x2594df8: ret
    */
    ::xp2::unimplemented(0x2594de0);
}

// Linux XP2 RVA 0x23a9510
const char* AdjustUnitFaithOnImprovementPlunder::GetTypeName() { return "EFFECT_ADJUST_UNIT_FAITH_ON_IMPROVEMENT_PLUNDER"; }

// Linux XP2 RVA 0x23a9520
void AdjustUnitFaithOnImprovementPlunder::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2595340
void AdjustUnitFaithOnImprovementPlunder::Construct() {
    /* XP2 assembly
    0x2595340: push   rbx
    0x2595341: mov    rbx,rdi
    0x2595344: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x2595349: mov    rax,QWORD PTR [rip+0x1573810]        # 3b08b60 <vtable for GameEffects::Effects::AdjustUnitFaithOnImprovementPlunder+0xb4f18>
    0x2595350: add    rax,0x10
    0x2595354: mov    QWORD PTR [rbx],rax
    0x2595357: pop    rbx
    0x2595358: ret
    */
    ::xp2::unimplemented(0x2595340);
}

// Linux XP2 RVA 0x2357910
const char* AdjustUnitForeignSpread::GetTypeName() { return "EFFECT_ADJUST_UNIT_FOREIGN_SPREAD_MODIFIER"; }

// Linux XP2 RVA 0x2357920
void AdjustUnitForeignSpread::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24b9d30
void AdjustUnitForeignSpread::Construct() {
    /* XP2 assembly
    0x24b9d30: push   rbx
    0x24b9d31: mov    rbx,rdi
    0x24b9d34: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b9d39: mov    rax,QWORD PTR [rip+0x1655ef8]        # 3b0fc38 <vtable for GameEffects::Effects::AdjustUnitForeignSpread+0xcce80>
    0x24b9d40: add    rax,0x10
    0x24b9d44: mov    QWORD PTR [rbx],rax
    0x24b9d47: xorps  xmm0,xmm0
    0x24b9d4a: movups XMMWORD PTR [rbx+0x10],xmm0
    0x24b9d4e: pop    rbx
    0x24b9d4f: ret
    */
    ::xp2::unimplemented(0x24b9d30);
}

// Linux XP2 RVA 0x2359310
const char* AdjustUnitInitiationYield::GetTypeName() { return "EFFECT_ADJUST_UNIT_INITIATION_YIELD"; }

// Linux XP2 RVA 0x2359320
void AdjustUnitInitiationYield::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24bfe00
void AdjustUnitInitiationYield::Construct() {
    /* XP2 assembly
    0x24bfe00: push   rbx
    0x24bfe01: mov    rbx,rdi
    0x24bfe04: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24bfe09: mov    rax,QWORD PTR [rip+0x164fde8]        # 3b0fbf8 <vtable for GameEffects::Effects::AdjustUnitInitiationYield+0xcc300>
    0x24bfe10: add    rax,0x10
    0x24bfe14: mov    QWORD PTR [rbx],rax
    0x24bfe17: xorps  xmm0,xmm0
    0x24bfe1a: movups XMMWORD PTR [rbx+0x10],xmm0
    0x24bfe1e: pop    rbx
    0x24bfe1f: ret
    */
    ::xp2::unimplemented(0x24bfe00);
}

// Linux XP2 RVA 0x23d80f0
const char* AdjustUnitInitiationYieldPopulation::GetTypeName() { return "EFFECT_ADJUST_UNIT_INITIATION_YIELD_POPULATION"; }

// Linux XP2 RVA 0x23d8100
void AdjustUnitInitiationYieldPopulation::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2613e00
void AdjustUnitInitiationYieldPopulation::Construct() {
    /* XP2 assembly
    0x2613e00: push   rbx
    0x2613e01: mov    rbx,rdi
    0x2613e04: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x2613e09: mov    rax,QWORD PTR [rip+0x150a208]        # 3b1e018 <vtable for GameEffects::Effects::AdjustUnitInitiationYieldPopulation+0xc08b0>
    0x2613e10: add    rax,0x10
    0x2613e14: mov    QWORD PTR [rbx],rax
    0x2613e17: pop    rbx
    0x2613e18: ret
    */
    ::xp2::unimplemented(0x2613e00);
}

// Linux XP2 RVA 0x2359460
const char* AdjustUnitLandVictorySpread::GetTypeName() { return "EFFECT_ADJUST_UNIT_LAND_VICTORY_SPREAD"; }

// Linux XP2 RVA 0x2359470
void AdjustUnitLandVictorySpread::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24c0360
void AdjustUnitLandVictorySpread::Construct() {
    /* XP2 assembly
    0x24c0360: push   rbx
    0x24c0361: mov    rbx,rdi
    0x24c0364: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c0369: mov    rax,QWORD PTR [rip+0x1649070]        # 3b093e0 <vtable for GameEffects::Effects::AdjustUnitLandVictorySpread+0xc5a48>
    0x24c0370: add    rax,0x10
    0x24c0374: mov    QWORD PTR [rbx],rax
    0x24c0377: pop    rbx
    0x24c0378: ret
    */
    ::xp2::unimplemented(0x24c0360);
}

// Linux XP2 RVA 0x2359c30
const char* AdjustUnitNoForeignSpread::GetTypeName() { return "EFFECT_ADJUST_UNIT_NO_FOREIGN_SPREAD"; }

// Linux XP2 RVA 0x2359c40
void AdjustUnitNoForeignSpread::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24c33c0
void AdjustUnitNoForeignSpread::Construct() {
    /* XP2 assembly
    0x24c33c0: push   rbx
    0x24c33c1: mov    rbx,rdi
    0x24c33c4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c33c9: mov    rax,QWORD PTR [rip+0x164f918]        # 3b12ce8 <vtable for GameEffects::Effects::AdjustUnitNoForeignSpread+0xcedb0>
    0x24c33d0: add    rax,0x10
    0x24c33d4: mov    QWORD PTR [rbx],rax
    0x24c33d7: xorps  xmm0,xmm0
    0x24c33da: movups XMMWORD PTR [rbx+0x10],xmm0
    0x24c33de: pop    rbx
    0x24c33df: ret
    */
    ::xp2::unimplemented(0x24c33c0);
}

// Linux XP2 RVA 0x235b560
const char* AdjustUnitSpreadCharges::GetTypeName() { return "EFFECT_ADJUST_UNIT_SPREAD_CHARGES"; }

// Linux XP2 RVA 0x235b570
void AdjustUnitSpreadCharges::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24c95b0
void AdjustUnitSpreadCharges::Construct() {
    /* XP2 assembly
    0x24c95b0: push   rbx
    0x24c95b1: mov    rbx,rdi
    0x24c95b4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c95b9: mov    rax,QWORD PTR [rip+0x164a980]        # 3b13f40 <vtable for GameEffects::Effects::AdjustUnitSpreadCharges+0xcf4d8>
    0x24c95c0: add    rax,0x10
    0x24c95c4: mov    QWORD PTR [rbx],rax
    0x24c95c7: xorps  xmm0,xmm0
    0x24c95ca: movups XMMWORD PTR [rbx+0x10],xmm0
    0x24c95ce: pop    rbx
    0x24c95cf: ret
    */
    ::xp2::unimplemented(0x24c95b0);
}

// Linux XP2 RVA 0x235ced0
const char* AdoptAllyFoundedReligions::GetTypeName() { return "EFFECT_ADOPT_ALLY_FOUNDED_RELIGIONS"; }

// Linux XP2 RVA 0x235cee0
void AdoptAllyFoundedReligions::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24cebe0
void AdoptAllyFoundedReligions::Construct() {
    /* XP2 assembly
    0x24cebe0: push   rbx
    0x24cebe1: mov    rbx,rdi
    0x24cebe4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24cebe9: mov    rax,QWORD PTR [rip+0x1644f90]        # 3b13b80 <vtable for GameEffects::Effects::AdoptAllyFoundedReligions+0xce718>
    0x24cebf0: add    rax,0x10
    0x24cebf4: mov    QWORD PTR [rbx],rax
    0x24cebf7: pop    rbx
    0x24cebf8: ret
    */
    ::xp2::unimplemented(0x24cebe0);
}

// Linux XP2 RVA 0x236bb10
const char* GrantPlayerFaithFromHarvest::GetTypeName() { return "EFFECT_GRANT_PLAYER_FAITH_FROM_HARVEST"; }

// Linux XP2 RVA 0x236bb20
void GrantPlayerFaithFromHarvest::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24e9710
void GrantPlayerFaithFromHarvest::Construct() {
    /* XP2 assembly
    0x24e9710: push   rbx
    0x24e9711: mov    rbx,rdi
    0x24e9714: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24e9719: mov    rax,QWORD PTR [rip+0x16331f8]        # 3b1c918 <vtable for GameEffects::Effects::GrantPlayerFaithFromHarvest+0xd3fd0>
    0x24e9720: add    rax,0x10
    0x24e9724: mov    QWORD PTR [rbx],rax
    0x24e9727: pop    rbx
    0x24e9728: ret
    */
    ::xp2::unimplemented(0x24e9710);
}

// Linux XP2 RVA 0x236bbf0
const char* GrantPlayerFaithFromRemoveFeature::GetTypeName() { return "EFFECT_GRANT_PLAYER_FAITH_FROM_REMOVE_FEATURE"; }

// Linux XP2 RVA 0x236bc00
void GrantPlayerFaithFromRemoveFeature::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24e9c70
void GrantPlayerFaithFromRemoveFeature::Construct() {
    /* XP2 assembly
    0x24e9c70: push   rbx
    0x24e9c71: mov    rbx,rdi
    0x24e9c74: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24e9c79: mov    rax,QWORD PTR [rip+0x1623fb8]        # 3b0dc38 <vtable for GameEffects::Effects::GrantPlayerFaithFromRemoveFeature+0xc5250>
    0x24e9c80: add    rax,0x10
    0x24e9c84: mov    QWORD PTR [rbx],rax
    0x24e9c87: pop    rbx
    0x24e9c88: ret
    */
    ::xp2::unimplemented(0x24e9c70);
}

// Linux XP2 RVA 0x236beb0
const char* GrantPlayerReligiousPressureGreatPersonActivated::GetTypeName() { return "EFFECT_GRANT_PLAYER_RELIGIOUS_PRESSURE_GREAT_PERSON_ACTIVATED"; }

// Linux XP2 RVA 0x236bec0
void GrantPlayerReligiousPressureGreatPersonActivated::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24eac90
void GrantPlayerReligiousPressureGreatPersonActivated::Construct() {
    /* XP2 assembly
    0x24eac90: push   rbx
    0x24eac91: mov    rbx,rdi
    0x24eac94: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24eac99: mov    rax,QWORD PTR [rip+0x1626f88]        # 3b11c28 <vtable for GameEffects::Effects::GrantPlayerReligiousPressureGreatPersonActivated+0xc9080>
    0x24eaca0: add    rax,0x10
    0x24eaca4: mov    QWORD PTR [rbx],rax
    0x24eaca7: pop    rbx
    0x24eaca8: ret
    */
    ::xp2::unimplemented(0x24eac90);
}

// Linux XP2 RVA 0x23ae5d0
const char* GrantReligiousPressureVersusEmergencyMembers::GetTypeName() { return "EFFECT_GRANT_RELIGIOUS_PRESSURE_BURST"; }

// Linux XP2 RVA 0x23ae5e0
void GrantReligiousPressureVersusEmergencyMembers::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25a1a10
void GrantReligiousPressureVersusEmergencyMembers::Construct() {
    /* XP2 assembly
    0x25a1a10: push   rbx
    0x25a1a11: mov    rbx,rdi
    0x25a1a14: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25a1a19: mov    rax,QWORD PTR [rip+0x15745b0]        # 3b15fd0 <vtable for GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers+0xc0b38>
    0x25a1a20: add    rax,0x10
    0x25a1a24: mov    QWORD PTR [rbx],rax
    0x25a1a27: xorps  xmm0,xmm0
    0x25a1a2a: movups XMMWORD PTR [rbx+0x8],xmm0
    0x25a1a2e: pop    rbx
    0x25a1a2f: ret
    */
    ::xp2::unimplemented(0x25a1a10);
}

// Linux XP2 RVA 0x236fca0
const char* NaturalWonderRelic::GetTypeName() { return "EFFECT_ADJUST_NATURAL_WONDER_RELIC"; }

// Linux XP2 RVA 0x236fcb0
void NaturalWonderRelic::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
}

// XP2 pending 0x24f5110
void NaturalWonderRelic::Construct() {
    /* XP2 assembly
    0x24f5110: push   rbx
    0x24f5111: mov    rbx,rdi
    0x24f5114: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24f5119: mov    rax,QWORD PTR [rip+0x1618c70]        # 3b0dd90 <vtable for GameEffects::Effects::NaturalWonderRelic+0xc3f78>
    0x24f5120: add    rax,0x10
    0x24f5124: mov    QWORD PTR [rbx],rax
    0x24f5127: pop    rbx
    0x24f5128: ret
    */
    ::xp2::unimplemented(0x24f5110);
}

// Linux XP2 RVA 0x2371970
const char* TreatCapitalAsHolyCity::GetTypeName() { return "EFFECT_TREAT_CAPITAL_AS_HOLY_CITY"; }

// Linux XP2 RVA 0x2371980
void TreatCapitalAsHolyCity::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("Value")
        .ArgumentType("bool")
        .IsRequired();
}

// XP2 pending 0x24fad50
void TreatCapitalAsHolyCity::Construct() {
    /* XP2 assembly
    0x24fad50: push   rbx
    0x24fad51: mov    rbx,rdi
    0x24fad54: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24fad59: mov    rax,QWORD PTR [rip+0x16102b8]        # 3b0b018 <vtable for GameEffects::Effects::TreatCapitalAsHolyCity+0xc06e0>
    0x24fad60: add    rax,0x10
    0x24fad64: mov    QWORD PTR [rbx],rax
    0x24fad67: pop    rbx
    0x24fad68: ret
    */
    ::xp2::unimplemented(0x24fad50);
}

// Linux XP2 RVA 0x23af740
const char* TreatHolySiteAsHolyCity::GetTypeName() { return "EFFECT_TREAT_HOLY_SITE_AS_HOLY_CITY"; }

// Linux XP2 RVA 0x23af750
void TreatHolySiteAsHolyCity::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("Value")
        .ArgumentType("bool")
        .IsRequired();
}

// XP2 pending 0x25a4080
void TreatHolySiteAsHolyCity::Construct() {
    /* XP2 assembly
    0x25a4080: push   rbx
    0x25a4081: mov    rbx,rdi
    0x25a4084: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25a4089: mov    rax,QWORD PTR [rip+0x1570a78]        # 3b14b08 <vtable for GameEffects::Effects::TreatHolySiteAsHolyCity+0xbf188>
    0x25a4090: add    rax,0x10
    0x25a4094: mov    QWORD PTR [rbx],rax
    0x25a4097: pop    rbx
    0x25a4098: ret
    */
    ::xp2::unimplemented(0x25a4080);
}

} // namespace GameEffects::Effects
