#include "c6/rock_band_effects/rock_band_effects.hpp"

namespace c6::rock_band_effects {
namespace {
Id negate(Id value) { return Id(0u - std::uint32_t(value)); }
} // namespace

// Linux XP2 RVA 0x23d4a70
bool AdjustPlayerRockBandUnitAlbumSales::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d4af0
bool AdjustPlayerRockBandUnitAlbumSales::Apply(GrantPlayer& subject) const {
    subject.ChangeRockBandAlbumSalesModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23d4b10
bool AdjustPlayerRockBandUnitAlbumSales::Remove(GrantPlayer& subject) const {
    subject.ChangeRockBandAlbumSalesModifier(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d6680
bool AdjustRockBandLevelDistrict::Initialize(const Arguments& args) {
    district = args.district;
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d6740
bool AdjustRockBandLevelDistrict::Apply(RockBand& subject) const {
    subject.ChangeModifiedRockbandLevelDistrict(district, amount);
    return true;
}

// Linux XP2 RVA 0x23d6760
bool AdjustRockBandLevelDistrict::Remove(RockBand& subject) const {
    subject.ChangeModifiedRockbandLevelDistrict(district, negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d67a0
bool AdjustRockBandLevelImprovement::Initialize(const Arguments& args) {
    improvement = args.improvement;
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d6860
bool AdjustRockBandLevelImprovement::Apply(RockBand& subject) const {
    subject.ChangeModifiedRockbandLevelImprovement(improvement, amount);
    return true;
}

// Linux XP2 RVA 0x23d6880
bool AdjustRockBandLevelImprovement::Remove(RockBand& subject) const {
    subject.ChangeModifiedRockbandLevelImprovement(improvement, negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d68c0
bool AdjustRockBandLevelNationalPark::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d6940
bool AdjustRockBandLevelNationalPark::Apply(RockBand& subject) const {
    subject.ChangeModifiedRockbandLevelNationalPark(amount);
    return true;
}

// Linux XP2 RVA 0x23d6960
bool AdjustRockBandLevelNationalPark::Remove(RockBand& subject) const {
    subject.ChangeModifiedRockbandLevelNationalPark(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d69a0
bool AdjustRockBandLevelNaturalWonder::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d6a20
bool AdjustRockBandLevelNaturalWonder::Apply(RockBand& subject) const {
    subject.ChangeModifiedRockbandLevelNaturalWonder(amount);
    return true;
}

// Linux XP2 RVA 0x23d6a40
bool AdjustRockBandLevelNaturalWonder::Remove(RockBand& subject) const {
    subject.ChangeModifiedRockbandLevelNaturalWonder(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d6a80
bool AdjustRockBandTourismBombValueTargetPeace::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d6b00
bool AdjustRockBandTourismBombValueTargetPeace::Apply(RockBand& subject) const {
    subject.ChangeModifiedTourismBombValueTargetPeace(amount);
    return true;
}

// Linux XP2 RVA 0x23d6b20
bool AdjustRockBandTourismBombValueTargetPeace::Remove(RockBand& subject) const {
    subject.ChangeModifiedTourismBombValueTargetPeace(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d6fc0
bool AdjustTourismBombConvertCity::Initialize(const Arguments& args) {
    convert = args.convert;
    return true;
}

// Linux XP2 RVA 0x23d7020
bool AdjustTourismBombConvertCity::Apply(RockBand& subject) const {
    if (convert) subject.AddTourismBombCityConvertCity();
    else subject.RemoveTourismBombCityConvertCity();
    return true;
}

// Linux XP2 RVA 0x23d7050
bool AdjustTourismBombConvertCity::Remove(RockBand& subject) const {
    if (convert) subject.RemoveTourismBombCityConvertCity();
    else subject.AddTourismBombCityConvertCity();
    return true;
}

// Linux XP2 RVA 0x23d70a0
bool AdjustTourismBombDistrict::Initialize(const Arguments& args) {
    district = args.district;
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d7160
bool AdjustTourismBombDistrict::Apply(RockBand& subject) const {
    subject.ChangeModifiedTourismBombValueDistrict(district, amount);
    return true;
}

// Linux XP2 RVA 0x23d7180
bool AdjustTourismBombDistrict::Remove(RockBand& subject) const {
    subject.ChangeModifiedTourismBombValueDistrict(district, negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d71c0
bool AdjustTourismBombNationalPark::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d7240
bool AdjustTourismBombNationalPark::Apply(RockBand& subject) const {
    subject.ChangeModifiedTourismBombValueNationalPark(amount);
    return true;
}

// Linux XP2 RVA 0x23d7260
bool AdjustTourismBombNationalPark::Remove(RockBand& subject) const {
    subject.ChangeModifiedTourismBombValueNationalPark(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d72a0
bool AdjustTourismBombNaturalWonder::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d7320
bool AdjustTourismBombNaturalWonder::Apply(RockBand& subject) const {
    subject.ChangeModifiedTourismBombValueNaturalWonder(amount);
    return true;
}

// Linux XP2 RVA 0x23d7340
bool AdjustTourismBombNaturalWonder::Remove(RockBand& subject) const {
    subject.ChangeModifiedTourismBombValueNaturalWonder(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d7380
bool AdjustTourismBombRange::Initialize(const Arguments& args) {
    modifier = args.modifier_q8 >> 8;
    range = args.range_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d7450
bool AdjustTourismBombRange::Apply(RockBand& subject) const {
    subject.ChangeModifiedTourismBombPlayerRange(range);
    subject.ChangeModifiedTourismBombValueAtRange(modifier);
    return true;
}

// Linux XP2 RVA 0x23d7490
bool AdjustTourismBombRange::Remove(RockBand& subject) const {
    subject.ChangeModifiedTourismBombPlayerRange(negate(range));
    subject.ChangeModifiedTourismBombValueAtRange(negate(modifier));
    return true;
}

// Linux XP2 RVA 0x23d74f0
bool AdjustTourismBombValueImprovement::Initialize(const Arguments& args) {
    improvement = args.improvement;
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d75b0
bool AdjustTourismBombValueImprovement::Apply(RockBand& subject) const {
    subject.ChangeModifiedTourismBombValueImprovement(improvement, amount);
    return true;
}

// Linux XP2 RVA 0x23d75d0
bool AdjustTourismBombValueImprovement::Remove(RockBand& subject) const {
    subject.ChangeModifiedTourismBombValueImprovement(improvement, negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d8680
bool AdjustUnitPostTourismBombLoyalty::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d8700
bool AdjustUnitPostTourismBombLoyalty::Apply(RockBand& subject) const {
    subject.ChangePostTourismBombForeignLoyalty(amount);
    return true;
}

// Linux XP2 RVA 0x23d8720
bool AdjustUnitPostTourismBombLoyalty::Remove(RockBand& subject) const {
    subject.ChangePostTourismBombForeignLoyalty(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d89c0
bool AdjustYieldPerTourismBomb::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x23d8a80
bool AdjustYieldPerTourismBomb::Apply(RockBand& subject) const {
    subject.ChangeModifiedYieldPerTourismBomb(yield, amount);
    return true;
}

// Linux XP2 RVA 0x23d8aa0
bool AdjustYieldPerTourismBomb::Remove(RockBand& subject) const {
    subject.ChangeModifiedYieldPerTourismBomb(yield, negate(amount));
    return true;
}

} // namespace c6::rock_band_effects
