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
    /* XP2 assembly
    0x2430eb0: push   rbx
    0x2430eb1: mov    rbx,rdi
    0x2430eb4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2430eb9: mov    rdi,rbx
    0x2430ebc: pop    rbx
    0x2430ebd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2430eb0";
}
// XP2 pending 0x246a000
c6::religion_effects::AddPlayerBeliefYield::AddPlayerBeliefYield() {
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
    throw "TODO: reconstruct 0x246a000";
}
// XP2 pending 0x2343e50
const char * c6::religion_effects::AddPlayerBeliefYield::GetTypeName() {
    /* XP2 assembly
    0x2343e50: lea    rax,[rip+0xb53298]        # 2e970ef <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19bf>
    0x2343e57: ret
    */
    throw "TODO: reconstruct 0x2343e50";
}
// XP2 pending 0x2343e60
void c6::religion_effects::AddPlayerBeliefYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2343e60: ret
    */
    throw "TODO: reconstruct 0x2343e60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AddReligiousBeliefYield
// XP2 pending 0x2430ef0
c6::religion_effects::AddReligiousBeliefYield::~AddReligiousBeliefYield() {
    /* XP2 assembly
    0x2430ef0: push   rbx
    0x2430ef1: mov    rbx,rdi
    0x2430ef4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2430ef9: mov    rdi,rbx
    0x2430efc: pop    rbx
    0x2430efd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2430ef0";
}
// XP2 pending 0x246aab0
c6::religion_effects::AddReligiousBeliefYield::AddReligiousBeliefYield() {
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
    throw "TODO: reconstruct 0x246aab0";
}
// XP2 pending 0x2344160
const char * c6::religion_effects::AddReligiousBeliefYield::GetTypeName() {
    /* XP2 assembly
    0x2344160: lea    rax,[rip+0xb52fe8]        # 2e9714f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1a1f>
    0x2344167: ret
    */
    throw "TODO: reconstruct 0x2344160";
}
// XP2 pending 0x2344170
void c6::religion_effects::AddReligiousBeliefYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2344170: ret
    */
    throw "TODO: reconstruct 0x2344170";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AddReligiousBuilding
// XP2 pending 0x2430f10
c6::religion_effects::AddReligiousBuilding::~AddReligiousBuilding() {
    /* XP2 assembly
    0x2430f10: push   rbx
    0x2430f11: mov    rbx,rdi
    0x2430f14: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2430f19: mov    rdi,rbx
    0x2430f1c: pop    rbx
    0x2430f1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2430f10";
}
// XP2 pending 0x246b010
c6::religion_effects::AddReligiousBuilding::AddReligiousBuilding() {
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
    throw "TODO: reconstruct 0x246b010";
}
// XP2 pending 0x2344390
const char * c6::religion_effects::AddReligiousBuilding::GetTypeName() {
    /* XP2 assembly
    0x2344390: lea    rax,[rip+0xacd817]        # 2e11bae <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xfe>
    0x2344397: ret
    */
    throw "TODO: reconstruct 0x2344390";
}
// XP2 pending 0x23443a0
void c6::religion_effects::AddReligiousBuilding::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23443a0: ret
    */
    throw "TODO: reconstruct 0x23443a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AddReligiousBuildingMultiplier
// XP2 pending 0x2430f30
c6::religion_effects::AddReligiousBuildingMultiplier::~AddReligiousBuildingMultiplier() {
    /* XP2 assembly
    0x2430f30: push   rbx
    0x2430f31: mov    rbx,rdi
    0x2430f34: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2430f39: mov    rdi,rbx
    0x2430f3c: pop    rbx
    0x2430f3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2430f30";
}
// XP2 pending 0x246b590
c6::religion_effects::AddReligiousBuildingMultiplier::AddReligiousBuildingMultiplier() {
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
    throw "TODO: reconstruct 0x246b590";
}
// XP2 pending 0x2344490
const char * c6::religion_effects::AddReligiousBuildingMultiplier::GetTypeName() {
    /* XP2 assembly
    0x2344490: lea    rax,[rip+0xacd735]        # 2e11bcc <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x11c>
    0x2344497: ret
    */
    throw "TODO: reconstruct 0x2344490";
}
// XP2 pending 0x23444a0
void c6::religion_effects::AddReligiousBuildingMultiplier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23444a0: ret
    */
    throw "TODO: reconstruct 0x23444a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AddReligiousUnit
// XP2 pending 0x2430f50
c6::religion_effects::AddReligiousUnit::~AddReligiousUnit() {
    /* XP2 assembly
    0x2430f50: push   rbx
    0x2430f51: mov    rbx,rdi
    0x2430f54: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2430f59: mov    rdi,rbx
    0x2430f5c: pop    rbx
    0x2430f5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2430f50";
}
// XP2 pending 0x246baf0
c6::religion_effects::AddReligiousUnit::AddReligiousUnit() {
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
    throw "TODO: reconstruct 0x246baf0";
}
// XP2 pending 0x23445f0
const char * c6::religion_effects::AddReligiousUnit::GetTypeName() {
    /* XP2 assembly
    0x23445f0: lea    rax,[rip+0xacd5fe]        # 2e11bf5 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x145>
    0x23445f7: ret
    */
    throw "TODO: reconstruct 0x23445f0";
}
// XP2 pending 0x2344600
void c6::religion_effects::AddReligiousUnit::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2344600: ret
    */
    throw "TODO: reconstruct 0x2344600";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustBuildingSpreadCharges
// XP2 pending 0x24310c0
c6::religion_effects::AdjustBuildingSpreadCharges::~AdjustBuildingSpreadCharges() {
    /* XP2 assembly
    0x24310c0: push   rbx
    0x24310c1: mov    rbx,rdi
    0x24310c4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24310c9: mov    rdi,rbx
    0x24310cc: pop    rbx
    0x24310cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24310c0";
}
// XP2 pending 0x246f180
c6::religion_effects::AdjustBuildingSpreadCharges::AdjustBuildingSpreadCharges() {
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
    throw "TODO: reconstruct 0x246f180";
}
// XP2 pending 0x23455b0
const char * c6::religion_effects::AdjustBuildingSpreadCharges::GetTypeName() {
    /* XP2 assembly
    0x23455b0: lea    rax,[rip+0xb51ca3]        # 2e9725a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1b2a>
    0x23455b7: ret
    */
    throw "TODO: reconstruct 0x23455b0";
}
// XP2 pending 0x23455c0
void c6::religion_effects::AdjustBuildingSpreadCharges::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23455c0: ret
    */
    throw "TODO: reconstruct 0x23455c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityReligionExtraPromotions
// XP2 pending 0x2431460
c6::religion_effects::AdjustCityReligionExtraPromotions::~AdjustCityReligionExtraPromotions() {
    /* XP2 assembly
    0x2431460: push   rbx
    0x2431461: mov    rbx,rdi
    0x2431464: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431469: mov    rdi,rbx
    0x243146c: pop    rbx
    0x243146d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431460";
}
// XP2 pending 0x2477f30
c6::religion_effects::AdjustCityReligionExtraPromotions::AdjustCityReligionExtraPromotions() {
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
    throw "TODO: reconstruct 0x2477f30";
}
// XP2 pending 0x2347980
const char * c6::religion_effects::AdjustCityReligionExtraPromotions::GetTypeName() {
    /* XP2 assembly
    0x2347980: lea    rax,[rip+0xb4fb14]        # 2e9749b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1d6b>
    0x2347987: ret
    */
    throw "TODO: reconstruct 0x2347980";
}
// XP2 pending 0x2347990
void c6::religion_effects::AdjustCityReligionExtraPromotions::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2347990: ret
    */
    throw "TODO: reconstruct 0x2347990";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityReligionIgnorePressure
// XP2 pending 0x2435bb0
c6::religion_effects::AdjustCityReligionIgnorePressure::~AdjustCityReligionIgnorePressure() {
    /* XP2 assembly
    0x2435bb0: push   rbx
    0x2435bb1: mov    rbx,rdi
    0x2435bb4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435bb9: mov    rdi,rbx
    0x2435bbc: pop    rbx
    0x2435bbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435bb0";
}
// XP2 pending 0x257c830
c6::religion_effects::AdjustCityReligionIgnorePressure::AdjustCityReligionIgnorePressure() {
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
    throw "TODO: reconstruct 0x257c830";
}
// XP2 pending 0x23a3630
const char * c6::religion_effects::AdjustCityReligionIgnorePressure::GetTypeName() {
    /* XP2 assembly
    0x23a3630: lea    rax,[rip+0xafa93b]        # 2e9df72 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8842>
    0x23a3637: ret
    */
    throw "TODO: reconstruct 0x23a3630";
}
// XP2 pending 0x23a3640
void c6::religion_effects::AdjustCityReligionIgnorePressure::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a3640: ret
    */
    throw "TODO: reconstruct 0x23a3640";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityReligionPressure
// XP2 pending 0x2435bd0
c6::religion_effects::AdjustCityReligionPressure::~AdjustCityReligionPressure() {
    /* XP2 assembly
    0x2435bd0: push   rbx
    0x2435bd1: mov    rbx,rdi
    0x2435bd4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435bd9: mov    rdi,rbx
    0x2435bdc: pop    rbx
    0x2435bdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435bd0";
}
// XP2 pending 0x257cd90
c6::religion_effects::AdjustCityReligionPressure::AdjustCityReligionPressure() {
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
    throw "TODO: reconstruct 0x257cd90";
}
// XP2 pending 0x23a3700
const char * c6::religion_effects::AdjustCityReligionPressure::GetTypeName() {
    /* XP2 assembly
    0x23a3700: lea    rax,[rip+0xa6e985]        # 2e1208c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x5dc>
    0x23a3707: ret
    */
    throw "TODO: reconstruct 0x23a3700";
}
// XP2 pending 0x23a3710
void c6::religion_effects::AdjustCityReligionPressure::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a3710: ret
    */
    throw "TODO: reconstruct 0x23a3710";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustFaithPeacefulReligionFounders
// XP2 pending 0x2431bf0
c6::religion_effects::AdjustFaithPeacefulReligionFounders::~AdjustFaithPeacefulReligionFounders() {
    /* XP2 assembly
    0x2431bf0: push   rbx
    0x2431bf1: mov    rbx,rdi
    0x2431bf4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431bf9: mov    rdi,rbx
    0x2431bfc: pop    rbx
    0x2431bfd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431bf0";
}
// XP2 pending 0x2488f80
c6::religion_effects::AdjustFaithPeacefulReligionFounders::AdjustFaithPeacefulReligionFounders() {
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
    throw "TODO: reconstruct 0x2488f80";
}
// XP2 pending 0x234bf70
const char * c6::religion_effects::AdjustFaithPeacefulReligionFounders::GetTypeName() {
    /* XP2 assembly
    0x234bf70: lea    rax,[rip+0xb4bbce]        # 2e97b45 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2415>
    0x234bf77: ret
    */
    throw "TODO: reconstruct 0x234bf70";
}
// XP2 pending 0x234bf80
void c6::religion_effects::AdjustFaithPeacefulReligionFounders::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234bf80: ret
    */
    throw "TODO: reconstruct 0x234bf80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGainsAllFollowerBeliefs
// XP2 pending 0x2431d40
c6::religion_effects::AdjustGainsAllFollowerBeliefs::~AdjustGainsAllFollowerBeliefs() {
    /* XP2 assembly
    0x2431d40: push   rbx
    0x2431d41: mov    rbx,rdi
    0x2431d44: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431d49: mov    rdi,rbx
    0x2431d4c: pop    rbx
    0x2431d4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431d40";
}
// XP2 pending 0x248c540
c6::religion_effects::AdjustGainsAllFollowerBeliefs::AdjustGainsAllFollowerBeliefs() {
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
    throw "TODO: reconstruct 0x248c540";
}
// XP2 pending 0x234c9b0
const char * c6::religion_effects::AdjustGainsAllFollowerBeliefs::GetTypeName() {
    /* XP2 assembly
    0x234c9b0: lea    rax,[rip+0xb4b30c]        # 2e97cc3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2593>
    0x234c9b7: ret
    */
    throw "TODO: reconstruct 0x234c9b0";
}
// XP2 pending 0x234c9c0
void c6::religion_effects::AdjustGainsAllFollowerBeliefs::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234c9c0: ret
    */
    throw "TODO: reconstruct 0x234c9c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGainsFounderBeliefMajorityReligion
// XP2 pending 0x2431d60
c6::religion_effects::AdjustGainsFounderBeliefMajorityReligion::~AdjustGainsFounderBeliefMajorityReligion() {
    /* XP2 assembly
    0x2431d60: push   rbx
    0x2431d61: mov    rbx,rdi
    0x2431d64: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431d69: mov    rdi,rbx
    0x2431d6c: pop    rbx
    0x2431d6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431d60";
}
// XP2 pending 0x248caa0
c6::religion_effects::AdjustGainsFounderBeliefMajorityReligion::AdjustGainsFounderBeliefMajorityReligion() {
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
    throw "TODO: reconstruct 0x248caa0";
}
// XP2 pending 0x234caa0
const char * c6::religion_effects::AdjustGainsFounderBeliefMajorityReligion::GetTypeName() {
    /* XP2 assembly
    0x234caa0: lea    rax,[rip+0xb4b245]        # 2e97cec <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x25bc>
    0x234caa7: ret
    */
    throw "TODO: reconstruct 0x234caa0";
}
// XP2 pending 0x234cab0
void c6::religion_effects::AdjustGainsFounderBeliefMajorityReligion::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234cab0: ret
    */
    throw "TODO: reconstruct 0x234cab0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerFaithFromDispersal
// XP2 pending 0x2432060
c6::religion_effects::AdjustPlayerFaithFromDispersal::~AdjustPlayerFaithFromDispersal() {
    /* XP2 assembly
    0x2432060: push   rbx
    0x2432061: mov    rbx,rdi
    0x2432064: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432069: mov    rdi,rbx
    0x243206c: pop    rbx
    0x243206d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432060";
}
// XP2 pending 0x2494c40
c6::religion_effects::AdjustPlayerFaithFromDispersal::AdjustPlayerFaithFromDispersal() {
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
    throw "TODO: reconstruct 0x2494c40";
}
// XP2 pending 0x234e690
const char * c6::religion_effects::AdjustPlayerFaithFromDispersal::GetTypeName() {
    /* XP2 assembly
    0x234e690: lea    rax,[rip+0xac42e0]        # 2e12977 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xec7>
    0x234e697: ret
    */
    throw "TODO: reconstruct 0x234e690";
}
// XP2 pending 0x234e6a0
void c6::religion_effects::AdjustPlayerFaithFromDispersal::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234e6a0: ret
    */
    throw "TODO: reconstruct 0x234e6a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerTradeRouteReligiousPressure
// XP2 pending 0x2438120
c6::religion_effects::AdjustPlayerTradeRouteReligiousPressure::~AdjustPlayerTradeRouteReligiousPressure() {
    /* XP2 assembly
    0x2438120: push   rbx
    0x2438121: mov    rbx,rdi
    0x2438124: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438129: mov    rdi,rbx
    0x243812c: pop    rbx
    0x243812d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2438120";
}
// XP2 pending 0x2607720
c6::religion_effects::AdjustPlayerTradeRouteReligiousPressure::AdjustPlayerTradeRouteReligiousPressure() {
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
    throw "TODO: reconstruct 0x2607720";
}
// XP2 pending 0x23d57a0
const char * c6::religion_effects::AdjustPlayerTradeRouteReligiousPressure::GetTypeName() {
    /* XP2 assembly
    0x23d57a0: lea    rax,[rip+0xacde4b]        # 2ea35f2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdec2>
    0x23d57a7: ret
    */
    throw "TODO: reconstruct 0x23d57a0";
}
// XP2 pending 0x23d57b0
void c6::religion_effects::AdjustPlayerTradeRouteReligiousPressure::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d57b0: ret
    */
    throw "TODO: reconstruct 0x23d57b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustReligionAwardsEnvoy
// XP2 pending 0x2432880
c6::religion_effects::AdjustReligionAwardsEnvoy::~AdjustReligionAwardsEnvoy() {
    /* XP2 assembly
    0x2432880: push   rbx
    0x2432881: mov    rbx,rdi
    0x2432884: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432889: mov    rdi,rbx
    0x243288c: pop    rbx
    0x243288d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432880";
}
// XP2 pending 0x24a8980
c6::religion_effects::AdjustReligionAwardsEnvoy::AdjustReligionAwardsEnvoy() {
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
    throw "TODO: reconstruct 0x24a8980";
}
// XP2 pending 0x23536a0
const char * c6::religion_effects::AdjustReligionAwardsEnvoy::GetTypeName() {
    /* XP2 assembly
    0x23536a0: lea    rax,[rip+0xb450ce]        # 2e98775 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3045>
    0x23536a7: ret
    */
    throw "TODO: reconstruct 0x23536a0";
}
// XP2 pending 0x23536b0
void c6::religion_effects::AdjustReligionAwardsEnvoy::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23536b0: ret
    */
    throw "TODO: reconstruct 0x23536b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustReligionAwardsEnvoyReligiousPressure
// XP2 pending 0x24363f0
c6::religion_effects::AdjustReligionAwardsEnvoyReligiousPressure::~AdjustReligionAwardsEnvoyReligiousPressure() {
    /* XP2 assembly
    0x24363f0: push   rbx
    0x24363f1: mov    rbx,rdi
    0x24363f4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24363f9: mov    rdi,rbx
    0x24363fc: pop    rbx
    0x24363fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24363f0";
}
// XP2 pending 0x2591cb0
c6::religion_effects::AdjustReligionAwardsEnvoyReligiousPressure::AdjustReligionAwardsEnvoyReligiousPressure() {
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
    throw "TODO: reconstruct 0x2591cb0";
}
// XP2 pending 0x23a8610
const char * c6::religion_effects::AdjustReligionAwardsEnvoyReligiousPressure::GetTypeName() {
    /* XP2 assembly
    0x23a8610: lea    rax,[rip+0xaf6716]        # 2e9ed2d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x95fd>
    0x23a8617: ret
    */
    throw "TODO: reconstruct 0x23a8610";
}
// XP2 pending 0x23a8620
void c6::religion_effects::AdjustReligionAwardsEnvoyReligiousPressure::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a8620: ret
    */
    throw "TODO: reconstruct 0x23a8620";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustReligionBuildingDiscount
// XP2 pending 0x24328a0
c6::religion_effects::AdjustReligionBuildingDiscount::~AdjustReligionBuildingDiscount() {
    /* XP2 assembly
    0x24328a0: push   rbx
    0x24328a1: mov    rbx,rdi
    0x24328a4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24328a9: mov    rdi,rbx
    0x24328ac: pop    rbx
    0x24328ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24328a0";
}
// XP2 pending 0x24a8ee0
c6::religion_effects::AdjustReligionBuildingDiscount::AdjustReligionBuildingDiscount() {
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
    throw "TODO: reconstruct 0x24a8ee0";
}
// XP2 pending 0x23537a0
const char * c6::religion_effects::AdjustReligionBuildingDiscount::GetTypeName() {
    /* XP2 assembly
    0x23537a0: lea    rax,[rip+0xb44ff2]        # 2e98799 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3069>
    0x23537a7: ret
    */
    throw "TODO: reconstruct 0x23537a0";
}
// XP2 pending 0x23537b0
void c6::religion_effects::AdjustReligionBuildingDiscount::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23537b0: ret
    */
    throw "TODO: reconstruct 0x23537b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustReligionEnableAutoSpread
// XP2 pending 0x24328c0
c6::religion_effects::AdjustReligionEnableAutoSpread::~AdjustReligionEnableAutoSpread() {
    /* XP2 assembly
    0x24328c0: push   rbx
    0x24328c1: mov    rbx,rdi
    0x24328c4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24328c9: mov    rdi,rbx
    0x24328cc: pop    rbx
    0x24328cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24328c0";
}
// XP2 pending 0x24a9440
c6::religion_effects::AdjustReligionEnableAutoSpread::AdjustReligionEnableAutoSpread() {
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
    throw "TODO: reconstruct 0x24a9440";
}
// XP2 pending 0x2353880
const char * c6::religion_effects::AdjustReligionEnableAutoSpread::GetTypeName() {
    /* XP2 assembly
    0x2353880: lea    rax,[rip+0xb44f3b]        # 2e987c2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3092>
    0x2353887: ret
    */
    throw "TODO: reconstruct 0x2353880";
}
// XP2 pending 0x2353890
void c6::religion_effects::AdjustReligionEnableAutoSpread::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2353890: ret
    */
    throw "TODO: reconstruct 0x2353890";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustReligiousSpreadDistance
// XP2 pending 0x2432900
c6::religion_effects::AdjustReligiousSpreadDistance::~AdjustReligiousSpreadDistance() {
    /* XP2 assembly
    0x2432900: push   rbx
    0x2432901: mov    rbx,rdi
    0x2432904: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432909: mov    rdi,rbx
    0x243290c: pop    rbx
    0x243290d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432900";
}
// XP2 pending 0x24a9f00
c6::religion_effects::AdjustReligiousSpreadDistance::AdjustReligiousSpreadDistance() {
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
    throw "TODO: reconstruct 0x24a9f00";
}
// XP2 pending 0x2353ab0
const char * c6::religion_effects::AdjustReligiousSpreadDistance::GetTypeName() {
    /* XP2 assembly
    0x2353ab0: lea    rax,[rip+0xb44d63]        # 2e9881a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x30ea>
    0x2353ab7: ret
    */
    throw "TODO: reconstruct 0x2353ab0";
}
// XP2 pending 0x2353ac0
void c6::religion_effects::AdjustReligiousSpreadDistance::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2353ac0: ret
    */
    throw "TODO: reconstruct 0x2353ac0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustReligiousSpreadStrength
// XP2 pending 0x2432920
c6::religion_effects::AdjustReligiousSpreadStrength::~AdjustReligiousSpreadStrength() {
    /* XP2 assembly
    0x2432920: push   rbx
    0x2432921: mov    rbx,rdi
    0x2432924: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432929: mov    rdi,rbx
    0x243292c: pop    rbx
    0x243292d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432920";
}
// XP2 pending 0x24aa460
c6::religion_effects::AdjustReligiousSpreadStrength::AdjustReligiousSpreadStrength() {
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
    throw "TODO: reconstruct 0x24aa460";
}
// XP2 pending 0x2353be0
const char * c6::religion_effects::AdjustReligiousSpreadStrength::GetTypeName() {
    /* XP2 assembly
    0x2353be0: lea    rax,[rip+0xb44c6a]        # 2e98851 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3121>
    0x2353be7: ret
    */
    throw "TODO: reconstruct 0x2353be0";
}
// XP2 pending 0x2353bf0
void c6::religion_effects::AdjustReligiousSpreadStrength::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2353bf0: ret
    */
    throw "TODO: reconstruct 0x2353bf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligion
// XP2 pending 0x2432e20
c6::religion_effects::AdjustUnitEnableWallAttackWholeGameSameReligion::~AdjustUnitEnableWallAttackWholeGameSameReligion() {
    /* XP2 assembly
    0x2432e20: push   rbx
    0x2432e21: mov    rbx,rdi
    0x2432e24: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432e29: mov    rdi,rbx
    0x2432e2c: pop    rbx
    0x2432e2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432e20";
}
// XP2 pending 0x24b5cb0
c6::religion_effects::AdjustUnitEnableWallAttackWholeGameSameReligion::AdjustUnitEnableWallAttackWholeGameSameReligion() {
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
    throw "TODO: reconstruct 0x24b5cb0";
}
// XP2 pending 0x2356ef0
const char * c6::religion_effects::AdjustUnitEnableWallAttackWholeGameSameReligion::GetTypeName() {
    /* XP2 assembly
    0x2356ef0: lea    rax,[rip+0xb41d35]        # 2e98c2c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x34fc>
    0x2356ef7: ret
    */
    throw "TODO: reconstruct 0x2356ef0";
}
// XP2 pending 0x2356f00
void c6::religion_effects::AdjustUnitEnableWallAttackWholeGameSameReligion::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2356f00: ret
    */
    throw "TODO: reconstruct 0x2356f00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass
// XP2 pending 0x2432e40
c6::religion_effects::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass::~AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass() {
    /* XP2 assembly
    0x2432e40: push   rbx
    0x2432e41: mov    rbx,rdi
    0x2432e44: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432e49: mov    rdi,rbx
    0x2432e4c: pop    rbx
    0x2432e4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432e40";
}
// XP2 pending 0x24b6210
c6::religion_effects::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass() {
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
    throw "TODO: reconstruct 0x24b6210";
}
// XP2 pending 0x2356f70
const char * c6::religion_effects::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass::GetTypeName() {
    /* XP2 assembly
    0x2356f70: lea    rax,[rip+0xb41cf4]        # 2e98c6b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x353b>
    0x2356f77: ret
    */
    throw "TODO: reconstruct 0x2356f70";
}
// XP2 pending 0x2356f80
void c6::religion_effects::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2356f80: ret
    */
    throw "TODO: reconstruct 0x2356f80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitEvictPercent
// XP2 pending 0x2432ec0
c6::religion_effects::AdjustUnitEvictPercent::~AdjustUnitEvictPercent() {
    /* XP2 assembly
    0x2432ec0: push   rbx
    0x2432ec1: mov    rbx,rdi
    0x2432ec4: mov    rax,QWORD PTR [rip+0x16de80d]        # 3b116d8 <vtable for GameEffects::Effects::AdjustUnitEvictPercent+0xced80>
    0x2432ecb: add    rax,0x10
    0x2432ecf: mov    QWORD PTR [rbx],rax
    0x2432ed2: lea    rdi,[rbx+0x10]
    0x2432ed6: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2432edb: mov    rdi,rbx
    0x2432ede: pop    rbx
    0x2432edf: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x2432ec0";
}
// XP2 pending 0x2432ef0
c6::religion_effects::AdjustUnitEvictPercent::~AdjustUnitEvictPercent() {
    /* XP2 assembly
    0x2432ef0: push   rbx
    0x2432ef1: mov    rbx,rdi
    0x2432ef4: call   1ee7280 <GameEffects::Effects::AdjustUnitEvictPercent::~AdjustUnitEvictPercent()@plt>
    0x2432ef9: mov    rdi,rbx
    0x2432efc: pop    rbx
    0x2432efd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432ef0";
}
// XP2 pending 0x24b7790
c6::religion_effects::AdjustUnitEvictPercent::AdjustUnitEvictPercent() {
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
    throw "TODO: reconstruct 0x24b7790";
}
// XP2 pending 0x23572f0
const char * c6::religion_effects::AdjustUnitEvictPercent::GetTypeName() {
    /* XP2 assembly
    0x23572f0: lea    rax,[rip+0xb41a4b]        # 2e98d42 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3612>
    0x23572f7: ret
    */
    throw "TODO: reconstruct 0x23572f0";
}
// XP2 pending 0x2357300
void c6::religion_effects::AdjustUnitEvictPercent::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2357300: ret
    */
    throw "TODO: reconstruct 0x2357300";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitFaithOnDistrictPlunder
// XP2 pending 0x2436540
c6::religion_effects::AdjustUnitFaithOnDistrictPlunder::~AdjustUnitFaithOnDistrictPlunder() {
    /* XP2 assembly
    0x2436540: push   rbx
    0x2436541: mov    rbx,rdi
    0x2436544: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436549: mov    rdi,rbx
    0x243654c: pop    rbx
    0x243654d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2436540";
}
// XP2 pending 0x2594de0
c6::religion_effects::AdjustUnitFaithOnDistrictPlunder::AdjustUnitFaithOnDistrictPlunder() {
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
    throw "TODO: reconstruct 0x2594de0";
}
// XP2 pending 0x23a9430
const char * c6::religion_effects::AdjustUnitFaithOnDistrictPlunder::GetTypeName() {
    /* XP2 assembly
    0x23a9430: lea    rax,[rip+0xaf5a2f]        # 2e9ee66 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9736>
    0x23a9437: ret
    */
    throw "TODO: reconstruct 0x23a9430";
}
// XP2 pending 0x23a9440
void c6::religion_effects::AdjustUnitFaithOnDistrictPlunder::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a9440: ret
    */
    throw "TODO: reconstruct 0x23a9440";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitFaithOnImprovementPlunder
// XP2 pending 0x2436560
c6::religion_effects::AdjustUnitFaithOnImprovementPlunder::~AdjustUnitFaithOnImprovementPlunder() {
    /* XP2 assembly
    0x2436560: push   rbx
    0x2436561: mov    rbx,rdi
    0x2436564: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436569: mov    rdi,rbx
    0x243656c: pop    rbx
    0x243656d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2436560";
}
// XP2 pending 0x2595340
c6::religion_effects::AdjustUnitFaithOnImprovementPlunder::AdjustUnitFaithOnImprovementPlunder() {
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
    throw "TODO: reconstruct 0x2595340";
}
// XP2 pending 0x23a9510
const char * c6::religion_effects::AdjustUnitFaithOnImprovementPlunder::GetTypeName() {
    /* XP2 assembly
    0x23a9510: lea    rax,[rip+0xaf597c]        # 2e9ee93 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9763>
    0x23a9517: ret
    */
    throw "TODO: reconstruct 0x23a9510";
}
// XP2 pending 0x23a9520
void c6::religion_effects::AdjustUnitFaithOnImprovementPlunder::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a9520: ret
    */
    throw "TODO: reconstruct 0x23a9520";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitForeignSpread
// XP2 pending 0x2432fd0
c6::religion_effects::AdjustUnitForeignSpread::~AdjustUnitForeignSpread() {
    /* XP2 assembly
    0x2432fd0: push   rbx
    0x2432fd1: mov    rbx,rdi
    0x2432fd4: mov    rax,QWORD PTR [rip+0x16dcc5d]        # 3b0fc38 <vtable for GameEffects::Effects::AdjustUnitForeignSpread+0xcce80>
    0x2432fdb: add    rax,0x10
    0x2432fdf: mov    QWORD PTR [rbx],rax
    0x2432fe2: lea    rdi,[rbx+0x10]
    0x2432fe6: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2432feb: mov    rdi,rbx
    0x2432fee: pop    rbx
    0x2432fef: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x2432fd0";
}
// XP2 pending 0x2433000
c6::religion_effects::AdjustUnitForeignSpread::~AdjustUnitForeignSpread() {
    /* XP2 assembly
    0x2433000: push   rbx
    0x2433001: mov    rbx,rdi
    0x2433004: call   1e07a50 <GameEffects::Effects::AdjustUnitForeignSpread::~AdjustUnitForeignSpread()@plt>
    0x2433009: mov    rdi,rbx
    0x243300c: pop    rbx
    0x243300d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433000";
}
// XP2 pending 0x24b9d30
c6::religion_effects::AdjustUnitForeignSpread::AdjustUnitForeignSpread() {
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
    throw "TODO: reconstruct 0x24b9d30";
}
// XP2 pending 0x2357910
const char * c6::religion_effects::AdjustUnitForeignSpread::GetTypeName() {
    /* XP2 assembly
    0x2357910: lea    rax,[rip+0xb4151d]        # 2e98e34 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3704>
    0x2357917: ret
    */
    throw "TODO: reconstruct 0x2357910";
}
// XP2 pending 0x2357920
void c6::religion_effects::AdjustUnitForeignSpread::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2357920: ret
    */
    throw "TODO: reconstruct 0x2357920";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitInitiationYield
// XP2 pending 0x2433240
c6::religion_effects::AdjustUnitInitiationYield::~AdjustUnitInitiationYield() {
    /* XP2 assembly
    0x2433240: push   rbx
    0x2433241: mov    rbx,rdi
    0x2433244: mov    rax,QWORD PTR [rip+0x16dc9ad]        # 3b0fbf8 <vtable for GameEffects::Effects::AdjustUnitInitiationYield+0xcc300>
    0x243324b: add    rax,0x10
    0x243324f: mov    QWORD PTR [rbx],rax
    0x2433252: lea    rdi,[rbx+0x10]
    0x2433256: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x243325b: mov    rdi,rbx
    0x243325e: pop    rbx
    0x243325f: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x2433240";
}
// XP2 pending 0x2433270
c6::religion_effects::AdjustUnitInitiationYield::~AdjustUnitInitiationYield() {
    /* XP2 assembly
    0x2433270: push   rbx
    0x2433271: mov    rbx,rdi
    0x2433274: call   1e66ce0 <GameEffects::Effects::AdjustUnitInitiationYield::~AdjustUnitInitiationYield()@plt>
    0x2433279: mov    rdi,rbx
    0x243327c: pop    rbx
    0x243327d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433270";
}
// XP2 pending 0x24bfe00
c6::religion_effects::AdjustUnitInitiationYield::AdjustUnitInitiationYield() {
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
    throw "TODO: reconstruct 0x24bfe00";
}
// XP2 pending 0x2359310
const char * c6::religion_effects::AdjustUnitInitiationYield::GetTypeName() {
    /* XP2 assembly
    0x2359310: lea    rax,[rip+0xb3fe21]        # 2e99138 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3a08>
    0x2359317: ret
    */
    throw "TODO: reconstruct 0x2359310";
}
// XP2 pending 0x2359320
void c6::religion_effects::AdjustUnitInitiationYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2359320: ret
    */
    throw "TODO: reconstruct 0x2359320";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitInitiationYieldPopulation
// XP2 pending 0x24385f0
c6::religion_effects::AdjustUnitInitiationYieldPopulation::~AdjustUnitInitiationYieldPopulation() {
    /* XP2 assembly
    0x24385f0: push   rbx
    0x24385f1: mov    rbx,rdi
    0x24385f4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24385f9: mov    rdi,rbx
    0x24385fc: pop    rbx
    0x24385fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24385f0";
}
// XP2 pending 0x2613e00
c6::religion_effects::AdjustUnitInitiationYieldPopulation::AdjustUnitInitiationYieldPopulation() {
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
    throw "TODO: reconstruct 0x2613e00";
}
// XP2 pending 0x23d80f0
const char * c6::religion_effects::AdjustUnitInitiationYieldPopulation::GetTypeName() {
    /* XP2 assembly
    0x23d80f0: lea    rax,[rip+0xacbc92]        # 2ea3d89 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe659>
    0x23d80f7: ret
    */
    throw "TODO: reconstruct 0x23d80f0";
}
// XP2 pending 0x23d8100
void c6::religion_effects::AdjustUnitInitiationYieldPopulation::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d8100: ret
    */
    throw "TODO: reconstruct 0x23d8100";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitLandVictorySpread
// XP2 pending 0x2433290
c6::religion_effects::AdjustUnitLandVictorySpread::~AdjustUnitLandVictorySpread() {
    /* XP2 assembly
    0x2433290: push   rbx
    0x2433291: mov    rbx,rdi
    0x2433294: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433299: mov    rdi,rbx
    0x243329c: pop    rbx
    0x243329d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433290";
}
// XP2 pending 0x24c0360
c6::religion_effects::AdjustUnitLandVictorySpread::AdjustUnitLandVictorySpread() {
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
    throw "TODO: reconstruct 0x24c0360";
}
// XP2 pending 0x2359460
const char * c6::religion_effects::AdjustUnitLandVictorySpread::GetTypeName() {
    /* XP2 assembly
    0x2359460: lea    rax,[rip+0xb3fcf5]        # 2e9915c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3a2c>
    0x2359467: ret
    */
    throw "TODO: reconstruct 0x2359460";
}
// XP2 pending 0x2359470
void c6::religion_effects::AdjustUnitLandVictorySpread::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2359470: ret
    */
    throw "TODO: reconstruct 0x2359470";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitNoForeignSpread
// XP2 pending 0x24333e0
c6::religion_effects::AdjustUnitNoForeignSpread::~AdjustUnitNoForeignSpread() {
    /* XP2 assembly
    0x24333e0: push   rbx
    0x24333e1: mov    rbx,rdi
    0x24333e4: mov    rax,QWORD PTR [rip+0x16df8fd]        # 3b12ce8 <vtable for GameEffects::Effects::AdjustUnitNoForeignSpread+0xcedb0>
    0x24333eb: add    rax,0x10
    0x24333ef: mov    QWORD PTR [rbx],rax
    0x24333f2: lea    rdi,[rbx+0x10]
    0x24333f6: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x24333fb: mov    rdi,rbx
    0x24333fe: pop    rbx
    0x24333ff: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x24333e0";
}
// XP2 pending 0x2433410
c6::religion_effects::AdjustUnitNoForeignSpread::~AdjustUnitNoForeignSpread() {
    /* XP2 assembly
    0x2433410: push   rbx
    0x2433411: mov    rbx,rdi
    0x2433414: call   1f54860 <GameEffects::Effects::AdjustUnitNoForeignSpread::~AdjustUnitNoForeignSpread()@plt>
    0x2433419: mov    rdi,rbx
    0x243341c: pop    rbx
    0x243341d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433410";
}
// XP2 pending 0x24c33c0
c6::religion_effects::AdjustUnitNoForeignSpread::AdjustUnitNoForeignSpread() {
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
    throw "TODO: reconstruct 0x24c33c0";
}
// XP2 pending 0x2359c30
const char * c6::religion_effects::AdjustUnitNoForeignSpread::GetTypeName() {
    /* XP2 assembly
    0x2359c30: lea    rax,[rip+0xab9295]        # 2e12ecc <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x141c>
    0x2359c37: ret
    */
    throw "TODO: reconstruct 0x2359c30";
}
// XP2 pending 0x2359c40
void c6::religion_effects::AdjustUnitNoForeignSpread::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2359c40: ret
    */
    throw "TODO: reconstruct 0x2359c40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitSpreadCharges
// XP2 pending 0x24336e0
c6::religion_effects::AdjustUnitSpreadCharges::~AdjustUnitSpreadCharges() {
    /* XP2 assembly
    0x24336e0: push   rbx
    0x24336e1: mov    rbx,rdi
    0x24336e4: mov    rax,QWORD PTR [rip+0x16e0855]        # 3b13f40 <vtable for GameEffects::Effects::AdjustUnitSpreadCharges+0xcf4d8>
    0x24336eb: add    rax,0x10
    0x24336ef: mov    QWORD PTR [rbx],rax
    0x24336f2: lea    rdi,[rbx+0x10]
    0x24336f6: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x24336fb: mov    rdi,rbx
    0x24336fe: pop    rbx
    0x24336ff: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x24336e0";
}
// XP2 pending 0x2433710
c6::religion_effects::AdjustUnitSpreadCharges::~AdjustUnitSpreadCharges() {
    /* XP2 assembly
    0x2433710: push   rbx
    0x2433711: mov    rbx,rdi
    0x2433714: call   1e87ab0 <GameEffects::Effects::AdjustUnitSpreadCharges::~AdjustUnitSpreadCharges()@plt>
    0x2433719: mov    rdi,rbx
    0x243371c: pop    rbx
    0x243371d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433710";
}
// XP2 pending 0x24c95b0
c6::religion_effects::AdjustUnitSpreadCharges::AdjustUnitSpreadCharges() {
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
    throw "TODO: reconstruct 0x24c95b0";
}
// XP2 pending 0x235b560
const char * c6::religion_effects::AdjustUnitSpreadCharges::GetTypeName() {
    /* XP2 assembly
    0x235b560: lea    rax,[rip+0xb3df02]        # 2e99469 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3d39>
    0x235b567: ret
    */
    throw "TODO: reconstruct 0x235b560";
}
// XP2 pending 0x235b570
void c6::religion_effects::AdjustUnitSpreadCharges::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235b570: ret
    */
    throw "TODO: reconstruct 0x235b570";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdoptAllyFoundedReligions
// XP2 pending 0x2433940
c6::religion_effects::AdoptAllyFoundedReligions::~AdoptAllyFoundedReligions() {
    /* XP2 assembly
    0x2433940: push   rbx
    0x2433941: mov    rbx,rdi
    0x2433944: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433949: mov    rdi,rbx
    0x243394c: pop    rbx
    0x243394d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433940";
}
// XP2 pending 0x24cebe0
c6::religion_effects::AdoptAllyFoundedReligions::AdoptAllyFoundedReligions() {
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
    throw "TODO: reconstruct 0x24cebe0";
}
// XP2 pending 0x235ced0
const char * c6::religion_effects::AdoptAllyFoundedReligions::GetTypeName() {
    /* XP2 assembly
    0x235ced0: lea    rax,[rip+0xb3c867]        # 2e9973e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x400e>
    0x235ced7: ret
    */
    throw "TODO: reconstruct 0x235ced0";
}
// XP2 pending 0x235cee0
void c6::religion_effects::AdoptAllyFoundedReligions::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235cee0: ret
    */
    throw "TODO: reconstruct 0x235cee0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantPlayerFaithFromHarvest
// XP2 pending 0x2434670
c6::religion_effects::GrantPlayerFaithFromHarvest::~GrantPlayerFaithFromHarvest() {
    /* XP2 assembly
    0x2434670: push   rbx
    0x2434671: mov    rbx,rdi
    0x2434674: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434679: mov    rdi,rbx
    0x243467c: pop    rbx
    0x243467d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434670";
}
// XP2 pending 0x24e9710
c6::religion_effects::GrantPlayerFaithFromHarvest::GrantPlayerFaithFromHarvest() {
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
    throw "TODO: reconstruct 0x24e9710";
}
// XP2 pending 0x236bb10
const char * c6::religion_effects::GrantPlayerFaithFromHarvest::GetTypeName() {
    /* XP2 assembly
    0x236bb10: lea    rax,[rip+0xaa7f20]        # 2e13a37 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1f87>
    0x236bb17: ret
    */
    throw "TODO: reconstruct 0x236bb10";
}
// XP2 pending 0x236bb20
void c6::religion_effects::GrantPlayerFaithFromHarvest::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236bb20: ret
    */
    throw "TODO: reconstruct 0x236bb20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantPlayerFaithFromRemoveFeature
// XP2 pending 0x2434690
c6::religion_effects::GrantPlayerFaithFromRemoveFeature::~GrantPlayerFaithFromRemoveFeature() {
    /* XP2 assembly
    0x2434690: push   rbx
    0x2434691: mov    rbx,rdi
    0x2434694: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434699: mov    rdi,rbx
    0x243469c: pop    rbx
    0x243469d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434690";
}
// XP2 pending 0x24e9c70
c6::religion_effects::GrantPlayerFaithFromRemoveFeature::GrantPlayerFaithFromRemoveFeature() {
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
    throw "TODO: reconstruct 0x24e9c70";
}
// XP2 pending 0x236bbf0
const char * c6::religion_effects::GrantPlayerFaithFromRemoveFeature::GetTypeName() {
    /* XP2 assembly
    0x236bbf0: lea    rax,[rip+0xaa7e67]        # 2e13a5e <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1fae>
    0x236bbf7: ret
    */
    throw "TODO: reconstruct 0x236bbf0";
}
// XP2 pending 0x236bc00
void c6::religion_effects::GrantPlayerFaithFromRemoveFeature::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236bc00: ret
    */
    throw "TODO: reconstruct 0x236bc00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantPlayerReligiousPressureGreatPersonActivated
// XP2 pending 0x24346f0
c6::religion_effects::GrantPlayerReligiousPressureGreatPersonActivated::~GrantPlayerReligiousPressureGreatPersonActivated() {
    /* XP2 assembly
    0x24346f0: push   rbx
    0x24346f1: mov    rbx,rdi
    0x24346f4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24346f9: mov    rdi,rbx
    0x24346fc: pop    rbx
    0x24346fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24346f0";
}
// XP2 pending 0x24eac90
c6::religion_effects::GrantPlayerReligiousPressureGreatPersonActivated::GrantPlayerReligiousPressureGreatPersonActivated() {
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
    throw "TODO: reconstruct 0x24eac90";
}
// XP2 pending 0x236beb0
const char * c6::religion_effects::GrantPlayerReligiousPressureGreatPersonActivated::GetTypeName() {
    /* XP2 assembly
    0x236beb0: lea    rax,[rip+0xb2f195]        # 2e9b04c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x591c>
    0x236beb7: ret
    */
    throw "TODO: reconstruct 0x236beb0";
}
// XP2 pending 0x236bec0
void c6::religion_effects::GrantPlayerReligiousPressureGreatPersonActivated::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236bec0: ret
    */
    throw "TODO: reconstruct 0x236bec0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers
// XP2 pending 0x2436d70
c6::religion_effects::GrantReligiousPressureVersusEmergencyMembers::~GrantReligiousPressureVersusEmergencyMembers() {
    /* XP2 assembly
    0x2436d70: push   rbx
    0x2436d71: mov    rbx,rdi
    0x2436d74: mov    rax,QWORD PTR [rip+0x16df255]        # 3b15fd0 <vtable for GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers+0xc0b38>
    0x2436d7b: add    rax,0x10
    0x2436d7f: mov    QWORD PTR [rbx],rax
    0x2436d82: lea    rdi,[rbx+0x8]
    0x2436d86: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2436d8b: mov    rdi,rbx
    0x2436d8e: pop    rbx
    0x2436d8f: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x2436d70";
}
// XP2 pending 0x2436da0
c6::religion_effects::GrantReligiousPressureVersusEmergencyMembers::~GrantReligiousPressureVersusEmergencyMembers() {
    /* XP2 assembly
    0x2436da0: push   rbx
    0x2436da1: mov    rbx,rdi
    0x2436da4: call   1ed0b60 <GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers::~GrantReligiousPressureVersusEmergencyMembers()@plt>
    0x2436da9: mov    rdi,rbx
    0x2436dac: pop    rbx
    0x2436dad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2436da0";
}
// XP2 pending 0x25a1a10
c6::religion_effects::GrantReligiousPressureVersusEmergencyMembers::GrantReligiousPressureVersusEmergencyMembers() {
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
    throw "TODO: reconstruct 0x25a1a10";
}
// XP2 pending 0x23ae5d0
const char * c6::religion_effects::GrantReligiousPressureVersusEmergencyMembers::GetTypeName() {
    /* XP2 assembly
    0x23ae5d0: lea    rax,[rip+0xaf0f3c]        # 2e9f513 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9de3>
    0x23ae5d7: ret
    */
    throw "TODO: reconstruct 0x23ae5d0";
}
// XP2 pending 0x23ae5e0
void c6::religion_effects::GrantReligiousPressureVersusEmergencyMembers::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23ae5e0: ret
    */
    throw "TODO: reconstruct 0x23ae5e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::NaturalWonderRelic
// XP2 pending 0x2434b60
c6::religion_effects::NaturalWonderRelic::~NaturalWonderRelic() {
    /* XP2 assembly
    0x2434b60: push   rbx
    0x2434b61: mov    rbx,rdi
    0x2434b64: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434b69: mov    rdi,rbx
    0x2434b6c: pop    rbx
    0x2434b6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434b60";
}
// XP2 pending 0x24f5110
c6::religion_effects::NaturalWonderRelic::NaturalWonderRelic() {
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
    throw "TODO: reconstruct 0x24f5110";
}
// XP2 pending 0x236fca0
const char * c6::religion_effects::NaturalWonderRelic::GetTypeName() {
    /* XP2 assembly
    0x236fca0: lea    rax,[rip+0xb2b859]        # 2e9b500 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5dd0>
    0x236fca7: ret
    */
    throw "TODO: reconstruct 0x236fca0";
}
// XP2 pending 0x236fcb0
void c6::religion_effects::NaturalWonderRelic::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236fcb0: push   rax
    0x236fcb1: lea    rsi,[rip+0xb28efe]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x236fcb8: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x236fcbd: lea    rsi,[rip+0xc10828]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x236fcc4: mov    rdi,rax
    0x236fcc7: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x236fccc: mov    rdi,rax
    0x236fccf: pop    rax
    0x236fcd0: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    throw "TODO: reconstruct 0x236fcb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::TreatCapitalAsHolyCity
// XP2 pending 0x2434dc0
c6::religion_effects::TreatCapitalAsHolyCity::~TreatCapitalAsHolyCity() {
    /* XP2 assembly
    0x2434dc0: push   rbx
    0x2434dc1: mov    rbx,rdi
    0x2434dc4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434dc9: mov    rdi,rbx
    0x2434dcc: pop    rbx
    0x2434dcd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434dc0";
}
// XP2 pending 0x24fad50
c6::religion_effects::TreatCapitalAsHolyCity::TreatCapitalAsHolyCity() {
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
    throw "TODO: reconstruct 0x24fad50";
}
// XP2 pending 0x2371970
const char * c6::religion_effects::TreatCapitalAsHolyCity::GetTypeName() {
    /* XP2 assembly
    0x2371970: lea    rax,[rip+0xb29f21]        # 2e9b898 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6168>
    0x2371977: ret
    */
    throw "TODO: reconstruct 0x2371970";
}
// XP2 pending 0x2371980
void c6::religion_effects::TreatCapitalAsHolyCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2371980: push   rax
    0x2371981: lea    rsi,[rip+0xab9b4d]        # 2e2b4d5 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x315>
    0x2371988: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x237198d: lea    rsi,[rip+0xb2664f]        # 2e97fe3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x28b3>
    0x2371994: mov    rdi,rax
    0x2371997: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x237199c: mov    rdi,rax
    0x237199f: pop    rax
    0x23719a0: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    throw "TODO: reconstruct 0x2371980";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::TreatHolySiteAsHolyCity
// XP2 pending 0x2436f20
c6::religion_effects::TreatHolySiteAsHolyCity::~TreatHolySiteAsHolyCity() {
    /* XP2 assembly
    0x2436f20: push   rbx
    0x2436f21: mov    rbx,rdi
    0x2436f24: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436f29: mov    rdi,rbx
    0x2436f2c: pop    rbx
    0x2436f2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2436f20";
}
// XP2 pending 0x25a4080
c6::religion_effects::TreatHolySiteAsHolyCity::TreatHolySiteAsHolyCity() {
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
    throw "TODO: reconstruct 0x25a4080";
}
// XP2 pending 0x23af740
const char * c6::religion_effects::TreatHolySiteAsHolyCity::GetTypeName() {
    /* XP2 assembly
    0x23af740: lea    rax,[rip+0xaefee1]        # 2e9f628 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9ef8>
    0x23af747: ret
    */
    throw "TODO: reconstruct 0x23af740";
}
// XP2 pending 0x23af750
void c6::religion_effects::TreatHolySiteAsHolyCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23af750: push   rax
    0x23af751: lea    rsi,[rip+0xa7bd7d]        # 2e2b4d5 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x315>
    0x23af758: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23af75d: lea    rsi,[rip+0xae887f]        # 2e97fe3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x28b3>
    0x23af764: mov    rdi,rax
    0x23af767: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23af76c: mov    rdi,rax
    0x23af76f: pop    rax
    0x23af770: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    throw "TODO: reconstruct 0x23af750";
}
#endif // XP2 scaffold
