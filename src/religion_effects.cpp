#include "c6/religion_effects.hpp"
#include "c6/emergency_requirements.hpp"
#include "c6/unit_lifetime.hpp"
#include "c6/ranged_operations.hpp"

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

#if 0 // XP2 scaffold
// GameEffects::Effects::AddPlayerBeliefYield
// XP2 pending 0x2430eb0
c6::religion_effects::AddPlayerBeliefYield::~AddPlayerBeliefYield() {
    throw "TODO: reconstruct 0x2430eb0";
}
// XP2 pending 0x246a000
c6::religion_effects::AddPlayerBeliefYield::AddPlayerBeliefYield() {
    throw "TODO: reconstruct 0x246a000";
}
// XP2 pending 0x2343e50
const char * c6::religion_effects::AddPlayerBeliefYield::GetTypeName() {
    throw "TODO: reconstruct 0x2343e50";
}
// XP2 pending 0x2343e60
void c6::religion_effects::AddPlayerBeliefYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2343e60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AddReligiousBeliefYield
// XP2 pending 0x2430ef0
c6::religion_effects::AddReligiousBeliefYield::~AddReligiousBeliefYield() {
    throw "TODO: reconstruct 0x2430ef0";
}
// XP2 pending 0x246aab0
c6::religion_effects::AddReligiousBeliefYield::AddReligiousBeliefYield() {
    throw "TODO: reconstruct 0x246aab0";
}
// XP2 pending 0x2344160
const char * c6::religion_effects::AddReligiousBeliefYield::GetTypeName() {
    throw "TODO: reconstruct 0x2344160";
}
// XP2 pending 0x2344170
void c6::religion_effects::AddReligiousBeliefYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2344170";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AddReligiousBuilding
// XP2 pending 0x2430f10
c6::religion_effects::AddReligiousBuilding::~AddReligiousBuilding() {
    throw "TODO: reconstruct 0x2430f10";
}
// XP2 pending 0x246b010
c6::religion_effects::AddReligiousBuilding::AddReligiousBuilding() {
    throw "TODO: reconstruct 0x246b010";
}
// XP2 pending 0x2344390
const char * c6::religion_effects::AddReligiousBuilding::GetTypeName() {
    throw "TODO: reconstruct 0x2344390";
}
// XP2 pending 0x23443a0
void c6::religion_effects::AddReligiousBuilding::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23443a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AddReligiousBuildingMultiplier
// XP2 pending 0x2430f30
c6::religion_effects::AddReligiousBuildingMultiplier::~AddReligiousBuildingMultiplier() {
    throw "TODO: reconstruct 0x2430f30";
}
// XP2 pending 0x246b590
c6::religion_effects::AddReligiousBuildingMultiplier::AddReligiousBuildingMultiplier() {
    throw "TODO: reconstruct 0x246b590";
}
// XP2 pending 0x2344490
const char * c6::religion_effects::AddReligiousBuildingMultiplier::GetTypeName() {
    throw "TODO: reconstruct 0x2344490";
}
// XP2 pending 0x23444a0
void c6::religion_effects::AddReligiousBuildingMultiplier::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23444a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AddReligiousUnit
// XP2 pending 0x2430f50
c6::religion_effects::AddReligiousUnit::~AddReligiousUnit() {
    throw "TODO: reconstruct 0x2430f50";
}
// XP2 pending 0x246baf0
c6::religion_effects::AddReligiousUnit::AddReligiousUnit() {
    throw "TODO: reconstruct 0x246baf0";
}
// XP2 pending 0x23445f0
const char * c6::religion_effects::AddReligiousUnit::GetTypeName() {
    throw "TODO: reconstruct 0x23445f0";
}
// XP2 pending 0x2344600
void c6::religion_effects::AddReligiousUnit::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2344600";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustBuildingSpreadCharges
// XP2 pending 0x24310c0
c6::religion_effects::AdjustBuildingSpreadCharges::~AdjustBuildingSpreadCharges() {
    throw "TODO: reconstruct 0x24310c0";
}
// XP2 pending 0x246f180
c6::religion_effects::AdjustBuildingSpreadCharges::AdjustBuildingSpreadCharges() {
    throw "TODO: reconstruct 0x246f180";
}
// XP2 pending 0x23455b0
const char * c6::religion_effects::AdjustBuildingSpreadCharges::GetTypeName() {
    throw "TODO: reconstruct 0x23455b0";
}
// XP2 pending 0x23455c0
void c6::religion_effects::AdjustBuildingSpreadCharges::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23455c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityReligionExtraPromotions
// XP2 pending 0x2431460
c6::religion_effects::AdjustCityReligionExtraPromotions::~AdjustCityReligionExtraPromotions() {
    throw "TODO: reconstruct 0x2431460";
}
// XP2 pending 0x2477f30
c6::religion_effects::AdjustCityReligionExtraPromotions::AdjustCityReligionExtraPromotions() {
    throw "TODO: reconstruct 0x2477f30";
}
// XP2 pending 0x2347980
const char * c6::religion_effects::AdjustCityReligionExtraPromotions::GetTypeName() {
    throw "TODO: reconstruct 0x2347980";
}
// XP2 pending 0x2347990
void c6::religion_effects::AdjustCityReligionExtraPromotions::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2347990";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityReligionIgnorePressure
// XP2 pending 0x2435bb0
c6::religion_effects::AdjustCityReligionIgnorePressure::~AdjustCityReligionIgnorePressure() {
    throw "TODO: reconstruct 0x2435bb0";
}
// XP2 pending 0x257c830
c6::religion_effects::AdjustCityReligionIgnorePressure::AdjustCityReligionIgnorePressure() {
    throw "TODO: reconstruct 0x257c830";
}
// XP2 pending 0x23a3630
const char * c6::religion_effects::AdjustCityReligionIgnorePressure::GetTypeName() {
    throw "TODO: reconstruct 0x23a3630";
}
// XP2 pending 0x23a3640
void c6::religion_effects::AdjustCityReligionIgnorePressure::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a3640";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityReligionPressure
// XP2 pending 0x2435bd0
c6::religion_effects::AdjustCityReligionPressure::~AdjustCityReligionPressure() {
    throw "TODO: reconstruct 0x2435bd0";
}
// XP2 pending 0x257cd90
c6::religion_effects::AdjustCityReligionPressure::AdjustCityReligionPressure() {
    throw "TODO: reconstruct 0x257cd90";
}
// XP2 pending 0x23a3700
const char * c6::religion_effects::AdjustCityReligionPressure::GetTypeName() {
    throw "TODO: reconstruct 0x23a3700";
}
// XP2 pending 0x23a3710
void c6::religion_effects::AdjustCityReligionPressure::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a3710";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustFaithPeacefulReligionFounders
// XP2 pending 0x2431bf0
c6::religion_effects::AdjustFaithPeacefulReligionFounders::~AdjustFaithPeacefulReligionFounders() {
    throw "TODO: reconstruct 0x2431bf0";
}
// XP2 pending 0x2488f80
c6::religion_effects::AdjustFaithPeacefulReligionFounders::AdjustFaithPeacefulReligionFounders() {
    throw "TODO: reconstruct 0x2488f80";
}
// XP2 pending 0x234bf70
const char * c6::religion_effects::AdjustFaithPeacefulReligionFounders::GetTypeName() {
    throw "TODO: reconstruct 0x234bf70";
}
// XP2 pending 0x234bf80
void c6::religion_effects::AdjustFaithPeacefulReligionFounders::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234bf80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGainsAllFollowerBeliefs
// XP2 pending 0x2431d40
c6::religion_effects::AdjustGainsAllFollowerBeliefs::~AdjustGainsAllFollowerBeliefs() {
    throw "TODO: reconstruct 0x2431d40";
}
// XP2 pending 0x248c540
c6::religion_effects::AdjustGainsAllFollowerBeliefs::AdjustGainsAllFollowerBeliefs() {
    throw "TODO: reconstruct 0x248c540";
}
// XP2 pending 0x234c9b0
const char * c6::religion_effects::AdjustGainsAllFollowerBeliefs::GetTypeName() {
    throw "TODO: reconstruct 0x234c9b0";
}
// XP2 pending 0x234c9c0
void c6::religion_effects::AdjustGainsAllFollowerBeliefs::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234c9c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGainsFounderBeliefMajorityReligion
// XP2 pending 0x2431d60
c6::religion_effects::AdjustGainsFounderBeliefMajorityReligion::~AdjustGainsFounderBeliefMajorityReligion() {
    throw "TODO: reconstruct 0x2431d60";
}
// XP2 pending 0x248caa0
c6::religion_effects::AdjustGainsFounderBeliefMajorityReligion::AdjustGainsFounderBeliefMajorityReligion() {
    throw "TODO: reconstruct 0x248caa0";
}
// XP2 pending 0x234caa0
const char * c6::religion_effects::AdjustGainsFounderBeliefMajorityReligion::GetTypeName() {
    throw "TODO: reconstruct 0x234caa0";
}
// XP2 pending 0x234cab0
void c6::religion_effects::AdjustGainsFounderBeliefMajorityReligion::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234cab0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerFaithFromDispersal
// XP2 pending 0x2432060
c6::religion_effects::AdjustPlayerFaithFromDispersal::~AdjustPlayerFaithFromDispersal() {
    throw "TODO: reconstruct 0x2432060";
}
// XP2 pending 0x2494c40
c6::religion_effects::AdjustPlayerFaithFromDispersal::AdjustPlayerFaithFromDispersal() {
    throw "TODO: reconstruct 0x2494c40";
}
// XP2 pending 0x234e690
const char * c6::religion_effects::AdjustPlayerFaithFromDispersal::GetTypeName() {
    throw "TODO: reconstruct 0x234e690";
}
// XP2 pending 0x234e6a0
void c6::religion_effects::AdjustPlayerFaithFromDispersal::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234e6a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerTradeRouteReligiousPressure
// XP2 pending 0x2438120
c6::religion_effects::AdjustPlayerTradeRouteReligiousPressure::~AdjustPlayerTradeRouteReligiousPressure() {
    throw "TODO: reconstruct 0x2438120";
}
// XP2 pending 0x2607720
c6::religion_effects::AdjustPlayerTradeRouteReligiousPressure::AdjustPlayerTradeRouteReligiousPressure() {
    throw "TODO: reconstruct 0x2607720";
}
// XP2 pending 0x23d57a0
const char * c6::religion_effects::AdjustPlayerTradeRouteReligiousPressure::GetTypeName() {
    throw "TODO: reconstruct 0x23d57a0";
}
// XP2 pending 0x23d57b0
void c6::religion_effects::AdjustPlayerTradeRouteReligiousPressure::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d57b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustReligionAwardsEnvoy
// XP2 pending 0x2432880
c6::religion_effects::AdjustReligionAwardsEnvoy::~AdjustReligionAwardsEnvoy() {
    throw "TODO: reconstruct 0x2432880";
}
// XP2 pending 0x24a8980
c6::religion_effects::AdjustReligionAwardsEnvoy::AdjustReligionAwardsEnvoy() {
    throw "TODO: reconstruct 0x24a8980";
}
// XP2 pending 0x23536a0
const char * c6::religion_effects::AdjustReligionAwardsEnvoy::GetTypeName() {
    throw "TODO: reconstruct 0x23536a0";
}
// XP2 pending 0x23536b0
void c6::religion_effects::AdjustReligionAwardsEnvoy::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23536b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustReligionAwardsEnvoyReligiousPressure
// XP2 pending 0x24363f0
c6::religion_effects::AdjustReligionAwardsEnvoyReligiousPressure::~AdjustReligionAwardsEnvoyReligiousPressure() {
    throw "TODO: reconstruct 0x24363f0";
}
// XP2 pending 0x2591cb0
c6::religion_effects::AdjustReligionAwardsEnvoyReligiousPressure::AdjustReligionAwardsEnvoyReligiousPressure() {
    throw "TODO: reconstruct 0x2591cb0";
}
// XP2 pending 0x23a8610
const char * c6::religion_effects::AdjustReligionAwardsEnvoyReligiousPressure::GetTypeName() {
    throw "TODO: reconstruct 0x23a8610";
}
// XP2 pending 0x23a8620
void c6::religion_effects::AdjustReligionAwardsEnvoyReligiousPressure::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a8620";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustReligionBuildingDiscount
// XP2 pending 0x24328a0
c6::religion_effects::AdjustReligionBuildingDiscount::~AdjustReligionBuildingDiscount() {
    throw "TODO: reconstruct 0x24328a0";
}
// XP2 pending 0x24a8ee0
c6::religion_effects::AdjustReligionBuildingDiscount::AdjustReligionBuildingDiscount() {
    throw "TODO: reconstruct 0x24a8ee0";
}
// XP2 pending 0x23537a0
const char * c6::religion_effects::AdjustReligionBuildingDiscount::GetTypeName() {
    throw "TODO: reconstruct 0x23537a0";
}
// XP2 pending 0x23537b0
void c6::religion_effects::AdjustReligionBuildingDiscount::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23537b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustReligionEnableAutoSpread
// XP2 pending 0x24328c0
c6::religion_effects::AdjustReligionEnableAutoSpread::~AdjustReligionEnableAutoSpread() {
    throw "TODO: reconstruct 0x24328c0";
}
// XP2 pending 0x24a9440
c6::religion_effects::AdjustReligionEnableAutoSpread::AdjustReligionEnableAutoSpread() {
    throw "TODO: reconstruct 0x24a9440";
}
// XP2 pending 0x2353880
const char * c6::religion_effects::AdjustReligionEnableAutoSpread::GetTypeName() {
    throw "TODO: reconstruct 0x2353880";
}
// XP2 pending 0x2353890
void c6::religion_effects::AdjustReligionEnableAutoSpread::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2353890";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustReligiousSpreadDistance
// XP2 pending 0x2432900
c6::religion_effects::AdjustReligiousSpreadDistance::~AdjustReligiousSpreadDistance() {
    throw "TODO: reconstruct 0x2432900";
}
// XP2 pending 0x24a9f00
c6::religion_effects::AdjustReligiousSpreadDistance::AdjustReligiousSpreadDistance() {
    throw "TODO: reconstruct 0x24a9f00";
}
// XP2 pending 0x2353ab0
const char * c6::religion_effects::AdjustReligiousSpreadDistance::GetTypeName() {
    throw "TODO: reconstruct 0x2353ab0";
}
// XP2 pending 0x2353ac0
void c6::religion_effects::AdjustReligiousSpreadDistance::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2353ac0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustReligiousSpreadStrength
// XP2 pending 0x2432920
c6::religion_effects::AdjustReligiousSpreadStrength::~AdjustReligiousSpreadStrength() {
    throw "TODO: reconstruct 0x2432920";
}
// XP2 pending 0x24aa460
c6::religion_effects::AdjustReligiousSpreadStrength::AdjustReligiousSpreadStrength() {
    throw "TODO: reconstruct 0x24aa460";
}
// XP2 pending 0x2353be0
const char * c6::religion_effects::AdjustReligiousSpreadStrength::GetTypeName() {
    throw "TODO: reconstruct 0x2353be0";
}
// XP2 pending 0x2353bf0
void c6::religion_effects::AdjustReligiousSpreadStrength::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2353bf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligion
// XP2 pending 0x2432e20
c6::religion_effects::AdjustUnitEnableWallAttackWholeGameSameReligion::~AdjustUnitEnableWallAttackWholeGameSameReligion() {
    throw "TODO: reconstruct 0x2432e20";
}
// XP2 pending 0x24b5cb0
c6::religion_effects::AdjustUnitEnableWallAttackWholeGameSameReligion::AdjustUnitEnableWallAttackWholeGameSameReligion() {
    throw "TODO: reconstruct 0x24b5cb0";
}
// XP2 pending 0x2356ef0
const char * c6::religion_effects::AdjustUnitEnableWallAttackWholeGameSameReligion::GetTypeName() {
    throw "TODO: reconstruct 0x2356ef0";
}
// XP2 pending 0x2356f00
void c6::religion_effects::AdjustUnitEnableWallAttackWholeGameSameReligion::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2356f00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass
// XP2 pending 0x2432e40
c6::religion_effects::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass::~AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass() {
    throw "TODO: reconstruct 0x2432e40";
}
// XP2 pending 0x24b6210
c6::religion_effects::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass() {
    throw "TODO: reconstruct 0x24b6210";
}
// XP2 pending 0x2356f70
const char * c6::religion_effects::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass::GetTypeName() {
    throw "TODO: reconstruct 0x2356f70";
}
// XP2 pending 0x2356f80
void c6::religion_effects::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2356f80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitEvictPercent
// XP2 pending 0x2432ec0
c6::religion_effects::AdjustUnitEvictPercent::~AdjustUnitEvictPercent() {
    throw "TODO: reconstruct 0x2432ec0";
}
// XP2 pending 0x2432ef0
c6::religion_effects::AdjustUnitEvictPercent::~AdjustUnitEvictPercent() {
    throw "TODO: reconstruct 0x2432ef0";
}
// XP2 pending 0x24b7790
c6::religion_effects::AdjustUnitEvictPercent::AdjustUnitEvictPercent() {
    throw "TODO: reconstruct 0x24b7790";
}
// XP2 pending 0x23572f0
const char * c6::religion_effects::AdjustUnitEvictPercent::GetTypeName() {
    throw "TODO: reconstruct 0x23572f0";
}
// XP2 pending 0x2357300
void c6::religion_effects::AdjustUnitEvictPercent::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2357300";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitFaithOnDistrictPlunder
// XP2 pending 0x2436540
c6::religion_effects::AdjustUnitFaithOnDistrictPlunder::~AdjustUnitFaithOnDistrictPlunder() {
    throw "TODO: reconstruct 0x2436540";
}
// XP2 pending 0x2594de0
c6::religion_effects::AdjustUnitFaithOnDistrictPlunder::AdjustUnitFaithOnDistrictPlunder() {
    throw "TODO: reconstruct 0x2594de0";
}
// XP2 pending 0x23a9430
const char * c6::religion_effects::AdjustUnitFaithOnDistrictPlunder::GetTypeName() {
    throw "TODO: reconstruct 0x23a9430";
}
// XP2 pending 0x23a9440
void c6::religion_effects::AdjustUnitFaithOnDistrictPlunder::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a9440";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitFaithOnImprovementPlunder
// XP2 pending 0x2436560
c6::religion_effects::AdjustUnitFaithOnImprovementPlunder::~AdjustUnitFaithOnImprovementPlunder() {
    throw "TODO: reconstruct 0x2436560";
}
// XP2 pending 0x2595340
c6::religion_effects::AdjustUnitFaithOnImprovementPlunder::AdjustUnitFaithOnImprovementPlunder() {
    throw "TODO: reconstruct 0x2595340";
}
// XP2 pending 0x23a9510
const char * c6::religion_effects::AdjustUnitFaithOnImprovementPlunder::GetTypeName() {
    throw "TODO: reconstruct 0x23a9510";
}
// XP2 pending 0x23a9520
void c6::religion_effects::AdjustUnitFaithOnImprovementPlunder::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a9520";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitForeignSpread
// XP2 pending 0x2432fd0
c6::religion_effects::AdjustUnitForeignSpread::~AdjustUnitForeignSpread() {
    throw "TODO: reconstruct 0x2432fd0";
}
// XP2 pending 0x2433000
c6::religion_effects::AdjustUnitForeignSpread::~AdjustUnitForeignSpread() {
    throw "TODO: reconstruct 0x2433000";
}
// XP2 pending 0x24b9d30
c6::religion_effects::AdjustUnitForeignSpread::AdjustUnitForeignSpread() {
    throw "TODO: reconstruct 0x24b9d30";
}
// XP2 pending 0x2357910
const char * c6::religion_effects::AdjustUnitForeignSpread::GetTypeName() {
    throw "TODO: reconstruct 0x2357910";
}
// XP2 pending 0x2357920
void c6::religion_effects::AdjustUnitForeignSpread::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2357920";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitInitiationYield
// XP2 pending 0x2433240
c6::religion_effects::AdjustUnitInitiationYield::~AdjustUnitInitiationYield() {
    throw "TODO: reconstruct 0x2433240";
}
// XP2 pending 0x2433270
c6::religion_effects::AdjustUnitInitiationYield::~AdjustUnitInitiationYield() {
    throw "TODO: reconstruct 0x2433270";
}
// XP2 pending 0x24bfe00
c6::religion_effects::AdjustUnitInitiationYield::AdjustUnitInitiationYield() {
    throw "TODO: reconstruct 0x24bfe00";
}
// XP2 pending 0x2359310
const char * c6::religion_effects::AdjustUnitInitiationYield::GetTypeName() {
    throw "TODO: reconstruct 0x2359310";
}
// XP2 pending 0x2359320
void c6::religion_effects::AdjustUnitInitiationYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2359320";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitInitiationYieldPopulation
// XP2 pending 0x24385f0
c6::religion_effects::AdjustUnitInitiationYieldPopulation::~AdjustUnitInitiationYieldPopulation() {
    throw "TODO: reconstruct 0x24385f0";
}
// XP2 pending 0x2613e00
c6::religion_effects::AdjustUnitInitiationYieldPopulation::AdjustUnitInitiationYieldPopulation() {
    throw "TODO: reconstruct 0x2613e00";
}
// XP2 pending 0x23d80f0
const char * c6::religion_effects::AdjustUnitInitiationYieldPopulation::GetTypeName() {
    throw "TODO: reconstruct 0x23d80f0";
}
// XP2 pending 0x23d8100
void c6::religion_effects::AdjustUnitInitiationYieldPopulation::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d8100";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitLandVictorySpread
// XP2 pending 0x2433290
c6::religion_effects::AdjustUnitLandVictorySpread::~AdjustUnitLandVictorySpread() {
    throw "TODO: reconstruct 0x2433290";
}
// XP2 pending 0x24c0360
c6::religion_effects::AdjustUnitLandVictorySpread::AdjustUnitLandVictorySpread() {
    throw "TODO: reconstruct 0x24c0360";
}
// XP2 pending 0x2359460
const char * c6::religion_effects::AdjustUnitLandVictorySpread::GetTypeName() {
    throw "TODO: reconstruct 0x2359460";
}
// XP2 pending 0x2359470
void c6::religion_effects::AdjustUnitLandVictorySpread::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2359470";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitNoForeignSpread
// XP2 pending 0x24333e0
c6::religion_effects::AdjustUnitNoForeignSpread::~AdjustUnitNoForeignSpread() {
    throw "TODO: reconstruct 0x24333e0";
}
// XP2 pending 0x2433410
c6::religion_effects::AdjustUnitNoForeignSpread::~AdjustUnitNoForeignSpread() {
    throw "TODO: reconstruct 0x2433410";
}
// XP2 pending 0x24c33c0
c6::religion_effects::AdjustUnitNoForeignSpread::AdjustUnitNoForeignSpread() {
    throw "TODO: reconstruct 0x24c33c0";
}
// XP2 pending 0x2359c30
const char * c6::religion_effects::AdjustUnitNoForeignSpread::GetTypeName() {
    throw "TODO: reconstruct 0x2359c30";
}
// XP2 pending 0x2359c40
void c6::religion_effects::AdjustUnitNoForeignSpread::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2359c40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitSpreadCharges
// XP2 pending 0x24336e0
c6::religion_effects::AdjustUnitSpreadCharges::~AdjustUnitSpreadCharges() {
    throw "TODO: reconstruct 0x24336e0";
}
// XP2 pending 0x2433710
c6::religion_effects::AdjustUnitSpreadCharges::~AdjustUnitSpreadCharges() {
    throw "TODO: reconstruct 0x2433710";
}
// XP2 pending 0x24c95b0
c6::religion_effects::AdjustUnitSpreadCharges::AdjustUnitSpreadCharges() {
    throw "TODO: reconstruct 0x24c95b0";
}
// XP2 pending 0x235b560
const char * c6::religion_effects::AdjustUnitSpreadCharges::GetTypeName() {
    throw "TODO: reconstruct 0x235b560";
}
// XP2 pending 0x235b570
void c6::religion_effects::AdjustUnitSpreadCharges::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x235b570";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdoptAllyFoundedReligions
// XP2 pending 0x2433940
c6::religion_effects::AdoptAllyFoundedReligions::~AdoptAllyFoundedReligions() {
    throw "TODO: reconstruct 0x2433940";
}
// XP2 pending 0x24cebe0
c6::religion_effects::AdoptAllyFoundedReligions::AdoptAllyFoundedReligions() {
    throw "TODO: reconstruct 0x24cebe0";
}
// XP2 pending 0x235ced0
const char * c6::religion_effects::AdoptAllyFoundedReligions::GetTypeName() {
    throw "TODO: reconstruct 0x235ced0";
}
// XP2 pending 0x235cee0
void c6::religion_effects::AdoptAllyFoundedReligions::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x235cee0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantPlayerFaithFromHarvest
// XP2 pending 0x2434670
c6::religion_effects::GrantPlayerFaithFromHarvest::~GrantPlayerFaithFromHarvest() {
    throw "TODO: reconstruct 0x2434670";
}
// XP2 pending 0x24e9710
c6::religion_effects::GrantPlayerFaithFromHarvest::GrantPlayerFaithFromHarvest() {
    throw "TODO: reconstruct 0x24e9710";
}
// XP2 pending 0x236bb10
const char * c6::religion_effects::GrantPlayerFaithFromHarvest::GetTypeName() {
    throw "TODO: reconstruct 0x236bb10";
}
// XP2 pending 0x236bb20
void c6::religion_effects::GrantPlayerFaithFromHarvest::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x236bb20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantPlayerFaithFromRemoveFeature
// XP2 pending 0x2434690
c6::religion_effects::GrantPlayerFaithFromRemoveFeature::~GrantPlayerFaithFromRemoveFeature() {
    throw "TODO: reconstruct 0x2434690";
}
// XP2 pending 0x24e9c70
c6::religion_effects::GrantPlayerFaithFromRemoveFeature::GrantPlayerFaithFromRemoveFeature() {
    throw "TODO: reconstruct 0x24e9c70";
}
// XP2 pending 0x236bbf0
const char * c6::religion_effects::GrantPlayerFaithFromRemoveFeature::GetTypeName() {
    throw "TODO: reconstruct 0x236bbf0";
}
// XP2 pending 0x236bc00
void c6::religion_effects::GrantPlayerFaithFromRemoveFeature::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x236bc00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantPlayerReligiousPressureGreatPersonActivated
// XP2 pending 0x24346f0
c6::religion_effects::GrantPlayerReligiousPressureGreatPersonActivated::~GrantPlayerReligiousPressureGreatPersonActivated() {
    throw "TODO: reconstruct 0x24346f0";
}
// XP2 pending 0x24eac90
c6::religion_effects::GrantPlayerReligiousPressureGreatPersonActivated::GrantPlayerReligiousPressureGreatPersonActivated() {
    throw "TODO: reconstruct 0x24eac90";
}
// XP2 pending 0x236beb0
const char * c6::religion_effects::GrantPlayerReligiousPressureGreatPersonActivated::GetTypeName() {
    throw "TODO: reconstruct 0x236beb0";
}
// XP2 pending 0x236bec0
void c6::religion_effects::GrantPlayerReligiousPressureGreatPersonActivated::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x236bec0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers
// XP2 pending 0x2436d70
c6::religion_effects::GrantReligiousPressureVersusEmergencyMembers::~GrantReligiousPressureVersusEmergencyMembers() {
    throw "TODO: reconstruct 0x2436d70";
}
// XP2 pending 0x2436da0
c6::religion_effects::GrantReligiousPressureVersusEmergencyMembers::~GrantReligiousPressureVersusEmergencyMembers() {
    throw "TODO: reconstruct 0x2436da0";
}
// XP2 pending 0x25a1a10
c6::religion_effects::GrantReligiousPressureVersusEmergencyMembers::GrantReligiousPressureVersusEmergencyMembers() {
    throw "TODO: reconstruct 0x25a1a10";
}
// XP2 pending 0x23ae5d0
const char * c6::religion_effects::GrantReligiousPressureVersusEmergencyMembers::GetTypeName() {
    throw "TODO: reconstruct 0x23ae5d0";
}
// XP2 pending 0x23ae5e0
void c6::religion_effects::GrantReligiousPressureVersusEmergencyMembers::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23ae5e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::NaturalWonderRelic
// XP2 pending 0x2434b60
c6::religion_effects::NaturalWonderRelic::~NaturalWonderRelic() {
    throw "TODO: reconstruct 0x2434b60";
}
// XP2 pending 0x24f5110
c6::religion_effects::NaturalWonderRelic::NaturalWonderRelic() {
    throw "TODO: reconstruct 0x24f5110";
}
// XP2 pending 0x236fca0
const char * c6::religion_effects::NaturalWonderRelic::GetTypeName() {
    throw "TODO: reconstruct 0x236fca0";
}
// XP2 pending 0x236fcb0
void c6::religion_effects::NaturalWonderRelic::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x236fcb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::TreatCapitalAsHolyCity
// XP2 pending 0x2434dc0
c6::religion_effects::TreatCapitalAsHolyCity::~TreatCapitalAsHolyCity() {
    throw "TODO: reconstruct 0x2434dc0";
}
// XP2 pending 0x24fad50
c6::religion_effects::TreatCapitalAsHolyCity::TreatCapitalAsHolyCity() {
    throw "TODO: reconstruct 0x24fad50";
}
// XP2 pending 0x2371970
const char * c6::religion_effects::TreatCapitalAsHolyCity::GetTypeName() {
    throw "TODO: reconstruct 0x2371970";
}
// XP2 pending 0x2371980
void c6::religion_effects::TreatCapitalAsHolyCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2371980";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::TreatHolySiteAsHolyCity
// XP2 pending 0x2436f20
c6::religion_effects::TreatHolySiteAsHolyCity::~TreatHolySiteAsHolyCity() {
    throw "TODO: reconstruct 0x2436f20";
}
// XP2 pending 0x25a4080
c6::religion_effects::TreatHolySiteAsHolyCity::TreatHolySiteAsHolyCity() {
    throw "TODO: reconstruct 0x25a4080";
}
// XP2 pending 0x23af740
const char * c6::religion_effects::TreatHolySiteAsHolyCity::GetTypeName() {
    throw "TODO: reconstruct 0x23af740";
}
// XP2 pending 0x23af750
void c6::religion_effects::TreatHolySiteAsHolyCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23af750";
}
#endif // XP2 scaffold
