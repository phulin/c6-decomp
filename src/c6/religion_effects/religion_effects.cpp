#include "c6/religion_effects/religion_effects.hpp"
#include "c6/requirements/emergency.hpp"
#include "c6/unit_lifetime/unit_lifetime.hpp"
#include "c6/ranged_operations/ranged_operations.hpp"

namespace c6::religion_effects {
namespace {
Id negate(Id value) { return Id(0u - std::uint32_t(value)); }
} // namespace

// Linux XP2 RVA 0x23479a0
bool AdjustCityReligionExtraPromotions::Initialize(Q8 amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2347a20
bool AdjustCityReligionExtraPromotions::Apply(CityReligion& subject) const {
    subject.ChangeNumExtraPromotions(amount);
    return true;
}

// Linux XP2 RVA 0x2347a40
bool AdjustCityReligionExtraPromotions::Remove(CityReligion& subject) const {
    subject.ChangeNumExtraPromotions(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23a9450
bool AdjustUnitFaithOnDistrictPlunder::Initialize(Q8 amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a94d0
bool AdjustUnitFaithOnDistrictPlunder::Apply(UnitReligion& subject) const {
    subject.ChangeDistrictFaithOnPlunder(amount);
    return true;
}

// Linux XP2 RVA 0x23a94f0
bool AdjustUnitFaithOnDistrictPlunder::Remove(UnitReligion& subject) const {
    subject.ChangeDistrictFaithOnPlunder(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23a9530
bool AdjustUnitFaithOnImprovementPlunder::Initialize(Q8 amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a95b0
bool AdjustUnitFaithOnImprovementPlunder::Apply(UnitReligion& subject) const {
    subject.ChangeImprovementFaithOnPlunder(amount);
    return true;
}

// Linux XP2 RVA 0x23a95d0
bool AdjustUnitFaithOnImprovementPlunder::Remove(UnitReligion& subject) const {
    subject.ChangeImprovementFaithOnPlunder(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23a8630
bool AdjustReligionAwardsEnvoyReligiousPressure::Initialize(Q8 amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a86b0
bool AdjustReligionAwardsEnvoyReligiousPressure::Apply(GameReligion& game, Id type) const {
    auto* data = game.EditReligion(type);
    if (!data) return false;
    data->SetAwardsEnvoyReligiousPressure(amount);
    return true;
}

// Linux XP2 RVA 0x23a8710
bool AdjustReligionAwardsEnvoyReligiousPressure::Remove(GameReligion&, Id) const { return false; }

// Linux XP2 RVA 0x23ae5f0
bool GrantReligiousPressureVersusEmergencyMembers::Initialize(
    requirements::Object context, Q8 amount_q8, Q8 range_q8) {
    owner = std::move(context);
    amount = amount_q8 >> 8;
    range = range_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23ae710
bool GrantReligiousPressureVersusEmergencyMembers::Apply(
    const CityReligion& subject, const GameReligion& game, const requirements::EmergencyQueries& queries) const {
    const auto key = queries.key(owner);
    if (!key) return true;
    const auto* emergency = queries.manager.congress.emergencies.EditEmergency(*key);
    if (!emergency) return true;

    const auto founded = [&](Id player) {
        const auto* data = game.GetReligionCreatedByPlayer(player);
        return data ? data->type : religion::none;
    };
    const Id type = founded(emergency->GetTarget());
    if (type == religion::none) return false;
    std::vector<Id> members;
    for (auto it = emergency->GetMemberPlayers(); it != emergency->GetMemberPlayersEnd(); ++it)
        members.push_back(founded(*it));

    // The member list is a snapshot. Pressure changes can notify subscribers synchronously.
    for (auto* city : game.ever_alive_cities) {
        if (game.map.GetPlotDistance(city->GetCity().location, subject.GetCity().location) > range) continue;
        city->AddReligiousPressure(type, Q8(std::uint32_t(amount) << 8), religion::none, game);
        for (Id member : members) {
            if (member != religion::none)
                city->RemovePressureOneReligion(member, Q8(std::uint32_t(amount) << 8),
                                                emergency->GetTarget(), game);
        }
    }
    return true;
}

// Linux XP2 RVA 0x23aea20
bool GrantReligiousPressureVersusEmergencyMembers::Remove(const CityReligion&) const { return false; }

// Linux XP2 RVA 0x23aea30
bool GrantReligiousPressureVersusEmergencyMembers::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x2357310
bool AdjustUnitEvictPercent::Initialize(Q8 amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2357390
bool AdjustUnitEvictPercent::Apply(UnitReligion& subject) const {
    subject.ChangeEvictPercent(amount);
    return true;
}

// Linux XP2 RVA 0x23573b0
bool AdjustUnitEvictPercent::Remove(UnitReligion& subject) const {
    subject.ChangeEvictPercent(negate(amount));
    return true;
}

// Linux XP2 RVA 0x2357930
bool AdjustUnitForeignSpread::Initialize(Q8 amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23579b0
bool AdjustUnitForeignSpread::Apply(UnitReligion& subject) const {
    subject.ChangeForeignSpreadModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23579d0
bool AdjustUnitForeignSpread::Remove(UnitReligion& subject) const {
    subject.ChangeForeignSpreadModifier(negate(amount));
    return true;
}

// Linux XP2 RVA 0x2359c50
bool AdjustUnitNoForeignSpread::Initialize(bool value) {
    enable = value;
    return true;
}

// Linux XP2 RVA 0x2359cb0
bool AdjustUnitNoForeignSpread::Apply(UnitReligion& subject) const {
    subject.SetNoForeignSpread(enable);
    return true;
}

// Linux XP2 RVA 0x2359cd0
bool AdjustUnitNoForeignSpread::Remove(UnitReligion& subject) const {
    subject.SetNoForeignSpread(!enable);
    return true;
}

// Linux XP2 RVA 0x2359480
bool AdjustUnitLandVictorySpread::Initialize(bool value) {
    enable = value;
    return true;
}

// Linux XP2 RVA 0x23594e0
bool AdjustUnitLandVictorySpread::Apply(UnitReligion& subject) const {
    subject.AddLandVictorySpread();
    return true;
}

// Linux XP2 RVA 0x2359500
bool AdjustUnitLandVictorySpread::Remove(UnitReligion& subject) const {
    subject.RemoveLandVictorySpread();
    return true;
}

// Linux XP2 RVA 0x2359330
bool AdjustUnitInitiationYield::Initialize(Q8 amount_q8, Id yield_index) {
    amount = amount_q8 >> 8;
    yield = yield_index;
    return true;
}

// Linux XP2 RVA 0x23593f0
bool AdjustUnitInitiationYield::Apply(UnitReligion& subject) const {
    subject.SetInitiationYield(yield);
    subject.SetInitiationAmount(amount);
    return true;
}

// Linux XP2 RVA 0x2359430
bool AdjustUnitInitiationYield::Remove(UnitReligion& subject) const {
    subject.SetInitiationYield(-1);
    subject.SetInitiationAmount(0);
    return true;
}

// Linux XP2 RVA 0x23d8110
bool AdjustUnitInitiationYieldPopulation::Initialize(Q8 amount_q8, Id yield_index) {
    amount = amount_q8 >> 8;
    yield = yield_index;
    return true;
}

// Linux XP2 RVA 0x23d81d0
bool AdjustUnitInitiationYieldPopulation::Apply(UnitReligion& subject) const {
    subject.ChangeInitiationYieldPopulation(yield, amount);
    return true;
}

// Linux XP2 RVA 0x23d81f0
bool AdjustUnitInitiationYieldPopulation::Remove(UnitReligion& subject) const {
    subject.ChangeInitiationYieldPopulation(yield, negate(amount));
    return true;
}

// Linux XP2 RVA 0x23455d0
bool AdjustBuildingSpreadCharges::Initialize(Q8 amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2345650
bool AdjustBuildingSpreadCharges::Apply(UnitReligion& subject, ops::Effects& reports) const {
    subject.ChangeSpreadCharges(amount, reports);
    return true;
}

// Linux XP2 RVA 0x2345670
bool AdjustBuildingSpreadCharges::Remove(UnitReligion& subject, ops::Effects& reports) const {
    subject.ChangeSpreadCharges(negate(amount), reports);
    return true;
}

// Linux XP2 RVA 0x24230f0
void PlayerUnits::ChangeExtraSpreadCharges(Id delta) {
    extra_spread_charges = Id(std::uint32_t(extra_spread_charges) + delta);
}

// Linux XP2 RVA 0x235b580
bool AdjustUnitSpreadCharges::Initialize(requirements::Object context, Q8 amount_q8) {
    owner = std::move(context);
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x235b650
void AdjustUnitSpreadCharges::AttachModifier(Id, const Resolve& resolve) const {
    if (auto* units = resolve(owner)) units->ChangeExtraSpreadCharges(amount);
}

// Linux XP2 RVA 0x235b680
void AdjustUnitSpreadCharges::DetachModifier(Id, const Resolve& resolve) const {
    if (auto* units = resolve(owner)) units->ChangeExtraSpreadCharges(negate(amount));
}

// Linux XP2 RVA 0x235b6c0
bool AdjustUnitSpreadCharges::Apply(UnitReligion& unit, ops::Effects& reports) const {
    if (unit.GetSpreadCharges() > 0) unit.ChangeSpreadCharges(amount, reports);
    return true;
}

// Linux XP2 RVA 0x235b700
bool AdjustUnitSpreadCharges::Remove(initialization::StartingUnit& unit, ops::Effects& reports,
                                     unit_lifetime::Manager& lifetime) const {
    if (unit.religion.GetSpreadCharges() > 0) {
        unit.religion.ChangeSpreadCharges(negate(amount), reports);
        if (unit.religion.GetSpreadCharges() == 0) lifetime.Kill(&unit, true, -1);
    }
    return true;
}

// Linux XP2 RVA 0x23a3720
bool AdjustCityReligionPressure::Initialize(Q8 amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a37a0
bool AdjustCityReligionPressure::Apply(CityReligion& subject) const {
    subject.ChangePressureModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23a37c0
bool AdjustCityReligionPressure::Remove(CityReligion& subject) const {
    subject.ChangePressureModifier(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23a3650
bool AdjustCityReligionIgnorePressure::Initialize(bool value) {
    enable = value;
    return true;
}

// Linux XP2 RVA 0x23a36b0
bool AdjustCityReligionIgnorePressure::Apply(CityReligion& subject) const {
    subject.SetReligionIgnorePressure(enable);
    return true;
}

// Linux XP2 RVA 0x23a36d0
bool AdjustCityReligionIgnorePressure::Remove(CityReligion& subject) const {
    subject.SetReligionIgnorePressure(!enable);
    return true;
}

// Linux XP2 RVA 0x234bf90
bool AdjustFaithPeacefulReligionFounders::Initialize(Q8 amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x234c010
bool AdjustFaithPeacefulReligionFounders::Apply(PlayerReligion& subject) const {
    subject.ChangeFaithPerPeacefulReligionFounder(amount);
    return true;
}

// Linux XP2 RVA 0x234c030
bool AdjustFaithPeacefulReligionFounders::Remove(PlayerReligion& subject) const {
    subject.ChangeFaithPerPeacefulReligionFounder(negate(amount));
    return true;
}

// Linux XP2 RVA 0x234c9d0
bool AdjustGainsAllFollowerBeliefs::Initialize(bool value) {
    enable = value;
    return true;
}

// Linux XP2 RVA 0x234ca40
bool AdjustGainsAllFollowerBeliefs::Apply(PlayerReligion& subject) const {
    subject.SetGainsAllFollowerBeliefs(enable);
    return true;
}

// Linux XP2 RVA 0x234ca70
bool AdjustGainsAllFollowerBeliefs::Remove(PlayerReligion& subject) const {
    subject.SetGainsAllFollowerBeliefs(!enable);
    return true;
}

// Linux XP2 RVA 0x234cac0
bool AdjustGainsFounderBeliefMajorityReligion::Initialize(bool value) {
    enable = value;
    return true;
}

// Linux XP2 RVA 0x234cb20
bool AdjustGainsFounderBeliefMajorityReligion::Apply(PlayerReligion& subject) const {
    subject.SetFounderBeliefOfMajorityReligion(enable);
    return true;
}

// Linux XP2 RVA 0x234cb40
bool AdjustGainsFounderBeliefMajorityReligion::Remove(PlayerReligion& subject) const {
    subject.SetFounderBeliefOfMajorityReligion(!enable);
    return true;
}

// Linux XP2 RVA 0x235cef0
bool AdoptAllyFoundedReligions::Initialize(bool value) {
    enable = value;
    return true;
}

// Linux XP2 RVA 0x235cf50
bool AdoptAllyFoundedReligions::Apply(PlayerReligion& subject) const {
    subject.SetAdoptsAllyFoundedReligions(enable);
    return true;
}

// Linux XP2 RVA 0x235cf70
bool AdoptAllyFoundedReligions::Remove(PlayerReligion& subject) const {
    subject.SetAdoptsAllyFoundedReligions(!enable);
    return true;
}

// Linux XP2 RVA 0x2353ad0
bool AdjustReligiousSpreadDistance::Initialize(Q8 amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2353b50
bool AdjustReligiousSpreadDistance::Apply(PlayerReligion& subject) const {
    subject.ChangeSpreadDistance(amount);
    return true;
}

// Linux XP2 RVA 0x2353b90
bool AdjustReligiousSpreadDistance::Remove(PlayerReligion& subject) const {
    subject.ChangeSpreadDistance(negate(amount));
    return true;
}

// Linux XP2 RVA 0x2353bd0
bool AdjustReligiousSpreadDistance::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x2353c00
bool AdjustReligiousSpreadStrength::Initialize(Q8 amount_q8, Id tech_index, Q8 extra_q8) {
    amount = amount_q8 >> 8;
    technology = tech_index;
    extra = extra_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2353d20
bool AdjustReligiousSpreadStrength::Apply(PlayerReligion& subject) const {
    subject.SetSpreadModifier(amount, technology, extra);
    return true;
}

// Linux XP2 RVA 0x2353d60
bool AdjustReligiousSpreadStrength::Remove(PlayerReligion& subject) const {
    subject.SetSpreadModifier(0, -1, 0);
    return true;
}

// Linux XP2 RVA 0x23536c0
bool AdjustReligionAwardsEnvoy::Initialize(bool value) {
    enable = value;
    return true;
}

// Linux XP2 RVA 0x2353730
bool AdjustReligionAwardsEnvoy::Apply(GameReligion& game, Id type) const {
    auto* row = game.EditReligion(type);
    if (!row) return false;
    row->SetAwardsEnvoy(enable);
    return true;
}

// Linux XP2 RVA 0x2353790
bool AdjustReligionAwardsEnvoy::Remove(GameReligion&, Id) const {
    return false;
}

// Linux XP2 RVA 0x23538a0
bool AdjustReligionEnableAutoSpread::Initialize(bool value) {
    enable = value;
    return true;
}

// Linux XP2 RVA 0x2353910
bool AdjustReligionEnableAutoSpread::Apply(GameReligion& game, Id type) const {
    auto* row = game.EditReligion(type);
    if (!row) return false;
    row->SetAutoSpreadsToNewCities(enable);
    return true;
}

// Linux XP2 RVA 0x2353970
bool AdjustReligionEnableAutoSpread::Remove(GameReligion&, Id) const {
    return false;
}

// Linux XP2 RVA 0x21f1150
religion::BeliefYieldType NameToBeliefYieldType(std::uint32_t name) {
    using Kind = religion::BeliefYieldType;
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

// Linux XP2 RVA 0x2343e70
bool AddPlayerBeliefYield::Initialize(Q8 amount_q8, const char* kind, Id district,
                                       Q8 per_q8, Id yield) {
    row.amount = amount_q8 >> 8;
    row.kind = NameToBeliefYieldType(initialization::MakeHash(kind));
    row.district = district;
    row.divisor = per_q8 >> 8;
    row.yield = yield;
    return true;
}

// Linux XP2 RVA 0x2344030
bool AddPlayerBeliefYield::Apply(PlayerReligion& subject) const {
    subject.AddBeliefYield(row.kind, row.yield, row.amount, row.divisor, row.district);
    return true;
}

// Linux XP2 RVA 0x2344060
bool AddPlayerBeliefYield::Remove(PlayerReligion&) const { return false; }

// Linux XP2 RVA 0x2344070
bool AddPlayerBeliefYield::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x2344180
bool AddReligiousBeliefYield::Initialize(Q8 amount_q8, const char* kind, Id district,
                                          Q8 per_q8, Id yield) {
    row.amount = amount_q8 >> 8;
    row.kind = NameToBeliefYieldType(initialization::MakeHash(kind));
    row.district = district;
    row.divisor = per_q8 >> 8;
    row.yield = yield;
    return true;
}

// Linux XP2 RVA 0x2344340
bool AddReligiousBeliefYield::Apply(PlayerReligion& subject) const {
    subject.AddBeliefYield(row.kind, row.yield, row.amount, row.divisor, row.district);
    return true;
}

// Linux XP2 RVA 0x2344370
bool AddReligiousBeliefYield::Remove(PlayerReligion&) const { return false; }

// Linux XP2 RVA 0x2344380
bool AddReligiousBeliefYield::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x23443b0
bool AddReligiousBuilding::Initialize(Id index) {
    building = index;
    return true;
}

// Linux XP2 RVA 0x2344420
bool AddReligiousBuilding::Apply(GameReligion& game, Id type) const {
    if (!game.EditReligion(type)) return false;
    game.AddBuilding(type, building);
    return true;
}

// Linux XP2 RVA 0x2344470
bool AddReligiousBuilding::Remove(GameReligion&, Id) const { return false; }

// Linux XP2 RVA 0x2344480
bool AddReligiousBuilding::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x2344610
bool AddReligiousUnit::Initialize(Id index) {
    unit = index;
    return true;
}

// Linux XP2 RVA 0x2344680
bool AddReligiousUnit::Apply(GameReligion& game, Id type) const {
    if (!game.EditReligion(type)) return false;
    game.AddUnit(type, unit);
    return true;
}

// Linux XP2 RVA 0x23446d0
bool AddReligiousUnit::Remove(GameReligion&, Id) const { return false; }

// Linux XP2 RVA 0x23446e0
bool AddReligiousUnit::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x23444b0
bool AddReligiousBuildingMultiplier::Initialize(Q8 multiplier_q8, Id index, bool founder) {
    percent = multiplier_q8 >> 8;
    yield = index;
    founder_only = founder;
    return true;
}

// Linux XP2 RVA 0x23445a0
bool AddReligiousBuildingMultiplier::Apply(PlayerReligion& subject) const {
    subject.AddReligiousBuildingModifier(yield, percent, founder_only);
    return true;
}

// Linux XP2 RVA 0x23445d0
bool AddReligiousBuildingMultiplier::Remove(PlayerReligion&) const { return false; }

// Linux XP2 RVA 0x23445e0
bool AddReligiousBuildingMultiplier::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x234e6b0
bool AdjustPlayerFaithFromDispersal::Initialize(Q8 amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x234e730
bool AdjustPlayerFaithFromDispersal::Apply(PlayerReligion& subject) const {
    subject.ChangeFaithFromDispersal(amount);
    return false;
}

// Linux XP2 RVA 0x234e750
bool AdjustPlayerFaithFromDispersal::Remove(PlayerReligion& subject) const {
    subject.ChangeFaithFromDispersal(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23537c0
bool AdjustReligionBuildingDiscount::Initialize(Q8 amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2353840
bool AdjustReligionBuildingDiscount::Apply(PlayerReligion& subject) const {
    subject.ChangeReligionBuildingDiscount(amount);
    return true;
}

// Linux XP2 RVA 0x2353860
bool AdjustReligionBuildingDiscount::Remove(PlayerReligion& subject) const {
    subject.ChangeReligionBuildingDiscount(negate(amount));
    return true;
}

// Linux XP2 RVA 0x236bb30
bool GrantPlayerFaithFromHarvest::Initialize(Q8 amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x236bbb0
bool GrantPlayerFaithFromHarvest::Apply(PlayerReligion& subject) const {
    subject.ChangeFaithHarvestModifier(amount);
    return false;
}

// Linux XP2 RVA 0x236bbd0
bool GrantPlayerFaithFromHarvest::Remove(PlayerReligion&) const { return false; }

// Linux XP2 RVA 0x236bbe0
bool GrantPlayerFaithFromHarvest::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236bc10
bool GrantPlayerFaithFromRemoveFeature::Initialize(Q8 amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x236bc90
bool GrantPlayerFaithFromRemoveFeature::Apply(PlayerReligion& subject) const {
    subject.ChangeFaithChopModifier(amount);
    return false;
}

// Linux XP2 RVA 0x236bcb0
bool GrantPlayerFaithFromRemoveFeature::Remove(PlayerReligion&) const { return false; }

// Linux XP2 RVA 0x236bcc0
bool GrantPlayerFaithFromRemoveFeature::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236bed0
bool GrantPlayerReligiousPressureGreatPersonActivated::Initialize(Q8 amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x236bf50
bool GrantPlayerReligiousPressureGreatPersonActivated::Apply(PlayerReligion& subject) const {
    subject.ChangeReligiousPressurePerGreatPersonActivated(amount);
    return true;
}

// Linux XP2 RVA 0x236bf70
bool GrantPlayerReligiousPressureGreatPersonActivated::Remove(PlayerReligion& subject) const {
    subject.ChangeReligiousPressurePerGreatPersonActivated(negate(amount));
    return true;
}

// Linux XP2 RVA 0x236fce0
bool NaturalWonderRelic::Initialize(Q8 amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x236fd60
bool NaturalWonderRelic::Apply(PlayerReligion& subject) const {
    subject.SetNaturalWonderRelic(amount);
    return false;
}

// Linux XP2 RVA 0x236fd80
bool NaturalWonderRelic::Remove(PlayerReligion& subject) const {
    subject.SetNaturalWonderRelic(negate(amount));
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
bool TreatCapitalAsHolyCity::Apply(PlayerReligion& subject) const {
    subject.SetTreatAllyCapitalAsHolyCity(enable);
    return true;
}

// Linux XP2 RVA 0x2371a30
bool TreatCapitalAsHolyCity::Remove(PlayerReligion& subject) const {
    subject.SetTreatAllyCapitalAsHolyCity(!enable);
    return true;
}

// Linux XP2 RVA 0x23af780
bool TreatHolySiteAsHolyCity::Initialize(bool value) {
    enable = value;
    return true;
}

// Linux XP2 RVA 0x23af7e0
bool TreatHolySiteAsHolyCity::Apply(PlayerReligion& subject) const {
    subject.SetTreatHolySitesAsHolyCities(enable);
    return true;
}

// Linux XP2 RVA 0x23af800
bool TreatHolySiteAsHolyCity::Remove(PlayerReligion& subject) const {
    subject.SetTreatHolySitesAsHolyCities(!enable);
    return true;
}

// Linux XP2 RVA 0x23d57c0
bool AdjustPlayerTradeRouteReligiousPressure::Initialize(Q8 amount_q8, bool from, bool to) {
    amount = amount_q8 >> 8;
    origin = from;
    destination = to;
    return true;
}

// Linux XP2 RVA 0x23d58a0
bool AdjustPlayerTradeRouteReligiousPressure::Apply(PlayerReligion& subject) const {
    if (destination) subject.ChangeSpreadTradeRoutePressureDestinationModifier(amount);
    if (origin) subject.ChangeSpreadTradeRoutePressureOriginModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23d58f0
bool AdjustPlayerTradeRouteReligiousPressure::Remove(PlayerReligion& subject) const {
    if (destination) subject.ChangeSpreadTradeRoutePressureDestinationModifier(negate(amount));
    if (origin) subject.ChangeSpreadTradeRoutePressureOriginModifier(negate(amount));
    return true;
}

// Linux XP2 RVA 0x2422760
void ChangeEnableWallAttackWholeGameSameReligion(PlayerWalls& walls, Id delta) {
    walls.same_religion = Id(std::uint32_t(walls.same_religion) + delta);
}

// Linux XP2 RVA 0x2422790
void ChangeEnableWallAttackWholeGameSameReligionPromotionClass(PlayerWalls& walls, Id delta, Id index) {
    auto& count = walls.same_religion_by_class.at(index);
    count = Id(std::uint32_t(count) + delta);
}

// Linux XP2 RVA 0x2356f10
bool AdjustUnitEnableWallAttackWholeGameSameReligion::Initialize() { return true; }

// Linux XP2 RVA 0x2356f30
bool AdjustUnitEnableWallAttackWholeGameSameReligion::Apply(PlayerWalls& walls) const {
    ChangeEnableWallAttackWholeGameSameReligion(walls, 1);
    return true;
}

// Linux XP2 RVA 0x2356f50
bool AdjustUnitEnableWallAttackWholeGameSameReligion::Remove(PlayerWalls& walls) const {
    ChangeEnableWallAttackWholeGameSameReligion(walls, -1);
    return true;
}

// Linux XP2 RVA 0x2356f90
bool AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass::Initialize(Id promotion_class) {
    index = promotion_class;
    return true;
}

// Linux XP2 RVA 0x2357000
bool AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass::Apply(PlayerWalls& walls) const {
    ChangeEnableWallAttackWholeGameSameReligionPromotionClass(walls, 1, index);
    return true;
}

// Linux XP2 RVA 0x2357020
bool AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass::Remove(PlayerWalls& walls) const {
    ChangeEnableWallAttackWholeGameSameReligionPromotionClass(walls, -1, index);
    return true;
}

} // namespace c6::religion_effects
