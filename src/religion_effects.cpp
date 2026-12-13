#include "c6/religion_effects.hpp"
#include "c6/unit_lifetime.hpp"

namespace c6::religion_effects {
namespace {
Id negate(Id value) { return Id(0u - std::uint32_t(value)); }
} // namespace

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

} // namespace c6::religion_effects
