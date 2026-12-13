#include "c6/rock_band_effects.hpp"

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

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerRockBandUnitAlbumSales
// XP2 pending 0x2437fa0
c6::rock_band_effects::AdjustPlayerRockBandUnitAlbumSales::~AdjustPlayerRockBandUnitAlbumSales() {
    throw "TODO: reconstruct 0x2437fa0";
}
// XP2 pending 0x2603620
c6::rock_band_effects::AdjustPlayerRockBandUnitAlbumSales::AdjustPlayerRockBandUnitAlbumSales() {
    throw "TODO: reconstruct 0x2603620";
}
// XP2 pending 0x23d4a20
const char * c6::rock_band_effects::AdjustPlayerRockBandUnitAlbumSales::GetTypeName() {
    throw "TODO: reconstruct 0x23d4a20";
}
// XP2 pending 0x23d4a30
void c6::rock_band_effects::AdjustPlayerRockBandUnitAlbumSales::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d4a30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustRockBandLevelDistrict
// XP2 pending 0x2438260
c6::rock_band_effects::AdjustRockBandLevelDistrict::~AdjustRockBandLevelDistrict() {
    throw "TODO: reconstruct 0x2438260";
}
// XP2 pending 0x260ace0
c6::rock_band_effects::AdjustRockBandLevelDistrict::AdjustRockBandLevelDistrict() {
    throw "TODO: reconstruct 0x260ace0";
}
// XP2 pending 0x23d6660
const char * c6::rock_band_effects::AdjustRockBandLevelDistrict::GetTypeName() {
    throw "TODO: reconstruct 0x23d6660";
}
// XP2 pending 0x23d6670
void c6::rock_band_effects::AdjustRockBandLevelDistrict::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d6670";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustRockBandLevelImprovement
// XP2 pending 0x2438280
c6::rock_band_effects::AdjustRockBandLevelImprovement::~AdjustRockBandLevelImprovement() {
    throw "TODO: reconstruct 0x2438280";
}
// XP2 pending 0x260b240
c6::rock_band_effects::AdjustRockBandLevelImprovement::AdjustRockBandLevelImprovement() {
    throw "TODO: reconstruct 0x260b240";
}
// XP2 pending 0x23d6780
const char * c6::rock_band_effects::AdjustRockBandLevelImprovement::GetTypeName() {
    throw "TODO: reconstruct 0x23d6780";
}
// XP2 pending 0x23d6790
void c6::rock_band_effects::AdjustRockBandLevelImprovement::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d6790";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustRockBandLevelNationalPark
// XP2 pending 0x24382a0
c6::rock_band_effects::AdjustRockBandLevelNationalPark::~AdjustRockBandLevelNationalPark() {
    throw "TODO: reconstruct 0x24382a0";
}
// XP2 pending 0x260b7a0
c6::rock_band_effects::AdjustRockBandLevelNationalPark::AdjustRockBandLevelNationalPark() {
    throw "TODO: reconstruct 0x260b7a0";
}
// XP2 pending 0x23d68a0
const char * c6::rock_band_effects::AdjustRockBandLevelNationalPark::GetTypeName() {
    throw "TODO: reconstruct 0x23d68a0";
}
// XP2 pending 0x23d68b0
void c6::rock_band_effects::AdjustRockBandLevelNationalPark::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d68b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustRockBandLevelNaturalWonder
// XP2 pending 0x24382c0
c6::rock_band_effects::AdjustRockBandLevelNaturalWonder::~AdjustRockBandLevelNaturalWonder() {
    throw "TODO: reconstruct 0x24382c0";
}
// XP2 pending 0x260bd00
c6::rock_band_effects::AdjustRockBandLevelNaturalWonder::AdjustRockBandLevelNaturalWonder() {
    throw "TODO: reconstruct 0x260bd00";
}
// XP2 pending 0x23d6980
const char * c6::rock_band_effects::AdjustRockBandLevelNaturalWonder::GetTypeName() {
    throw "TODO: reconstruct 0x23d6980";
}
// XP2 pending 0x23d6990
void c6::rock_band_effects::AdjustRockBandLevelNaturalWonder::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d6990";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustRockBandTourismBombValueTargetPeace
// XP2 pending 0x24382e0
c6::rock_band_effects::AdjustRockBandTourismBombValueTargetPeace::~AdjustRockBandTourismBombValueTargetPeace() {
    throw "TODO: reconstruct 0x24382e0";
}
// XP2 pending 0x260c260
c6::rock_band_effects::AdjustRockBandTourismBombValueTargetPeace::AdjustRockBandTourismBombValueTargetPeace() {
    throw "TODO: reconstruct 0x260c260";
}
// XP2 pending 0x23d6a60
const char * c6::rock_band_effects::AdjustRockBandTourismBombValueTargetPeace::GetTypeName() {
    throw "TODO: reconstruct 0x23d6a60";
}
// XP2 pending 0x23d6a70
void c6::rock_band_effects::AdjustRockBandTourismBombValueTargetPeace::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d6a70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTourismBombConvertCity
// XP2 pending 0x2438380
c6::rock_band_effects::AdjustTourismBombConvertCity::~AdjustTourismBombConvertCity() {
    throw "TODO: reconstruct 0x2438380";
}
// XP2 pending 0x260dd40
c6::rock_band_effects::AdjustTourismBombConvertCity::AdjustTourismBombConvertCity() {
    throw "TODO: reconstruct 0x260dd40";
}
// XP2 pending 0x23d6fa0
const char * c6::rock_band_effects::AdjustTourismBombConvertCity::GetTypeName() {
    throw "TODO: reconstruct 0x23d6fa0";
}
// XP2 pending 0x23d6fb0
void c6::rock_band_effects::AdjustTourismBombConvertCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d6fb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTourismBombDistrict
// XP2 pending 0x24383a0
c6::rock_band_effects::AdjustTourismBombDistrict::~AdjustTourismBombDistrict() {
    throw "TODO: reconstruct 0x24383a0";
}
// XP2 pending 0x260e2a0
c6::rock_band_effects::AdjustTourismBombDistrict::AdjustTourismBombDistrict() {
    throw "TODO: reconstruct 0x260e2a0";
}
// XP2 pending 0x23d7080
const char * c6::rock_band_effects::AdjustTourismBombDistrict::GetTypeName() {
    throw "TODO: reconstruct 0x23d7080";
}
// XP2 pending 0x23d7090
void c6::rock_band_effects::AdjustTourismBombDistrict::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d7090";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTourismBombNationalPark
// XP2 pending 0x24383c0
c6::rock_band_effects::AdjustTourismBombNationalPark::~AdjustTourismBombNationalPark() {
    throw "TODO: reconstruct 0x24383c0";
}
// XP2 pending 0x260e800
c6::rock_band_effects::AdjustTourismBombNationalPark::AdjustTourismBombNationalPark() {
    throw "TODO: reconstruct 0x260e800";
}
// XP2 pending 0x23d71a0
const char * c6::rock_band_effects::AdjustTourismBombNationalPark::GetTypeName() {
    throw "TODO: reconstruct 0x23d71a0";
}
// XP2 pending 0x23d71b0
void c6::rock_band_effects::AdjustTourismBombNationalPark::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d71b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTourismBombNaturalWonder
// XP2 pending 0x24383e0
c6::rock_band_effects::AdjustTourismBombNaturalWonder::~AdjustTourismBombNaturalWonder() {
    throw "TODO: reconstruct 0x24383e0";
}
// XP2 pending 0x260ed60
c6::rock_band_effects::AdjustTourismBombNaturalWonder::AdjustTourismBombNaturalWonder() {
    throw "TODO: reconstruct 0x260ed60";
}
// XP2 pending 0x23d7280
const char * c6::rock_band_effects::AdjustTourismBombNaturalWonder::GetTypeName() {
    throw "TODO: reconstruct 0x23d7280";
}
// XP2 pending 0x23d7290
void c6::rock_band_effects::AdjustTourismBombNaturalWonder::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d7290";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTourismBombRange
// XP2 pending 0x2438400
c6::rock_band_effects::AdjustTourismBombRange::~AdjustTourismBombRange() {
    throw "TODO: reconstruct 0x2438400";
}
// XP2 pending 0x260f2c0
c6::rock_band_effects::AdjustTourismBombRange::AdjustTourismBombRange() {
    throw "TODO: reconstruct 0x260f2c0";
}
// XP2 pending 0x23d7360
const char * c6::rock_band_effects::AdjustTourismBombRange::GetTypeName() {
    throw "TODO: reconstruct 0x23d7360";
}
// XP2 pending 0x23d7370
void c6::rock_band_effects::AdjustTourismBombRange::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d7370";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTourismBombValueImprovement
// XP2 pending 0x2438420
c6::rock_band_effects::AdjustTourismBombValueImprovement::~AdjustTourismBombValueImprovement() {
    throw "TODO: reconstruct 0x2438420";
}
// XP2 pending 0x260f820
c6::rock_band_effects::AdjustTourismBombValueImprovement::AdjustTourismBombValueImprovement() {
    throw "TODO: reconstruct 0x260f820";
}
// XP2 pending 0x23d74d0
const char * c6::rock_band_effects::AdjustTourismBombValueImprovement::GetTypeName() {
    throw "TODO: reconstruct 0x23d74d0";
}
// XP2 pending 0x23d74e0
void c6::rock_band_effects::AdjustTourismBombValueImprovement::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d74e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitPostTourismBombLoyalty
// XP2 pending 0x24386a0
c6::rock_band_effects::AdjustUnitPostTourismBombLoyalty::~AdjustUnitPostTourismBombLoyalty() {
    throw "TODO: reconstruct 0x24386a0";
}
// XP2 pending 0x26153a0
c6::rock_band_effects::AdjustUnitPostTourismBombLoyalty::AdjustUnitPostTourismBombLoyalty() {
    throw "TODO: reconstruct 0x26153a0";
}
// XP2 pending 0x23d8660
const char * c6::rock_band_effects::AdjustUnitPostTourismBombLoyalty::GetTypeName() {
    throw "TODO: reconstruct 0x23d8660";
}
// XP2 pending 0x23d8670
void c6::rock_band_effects::AdjustUnitPostTourismBombLoyalty::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d8670";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustYieldPerTourismBomb
// XP2 pending 0x2438700
c6::rock_band_effects::AdjustYieldPerTourismBomb::~AdjustYieldPerTourismBomb() {
    throw "TODO: reconstruct 0x2438700";
}
// XP2 pending 0x26163c0
c6::rock_band_effects::AdjustYieldPerTourismBomb::AdjustYieldPerTourismBomb() {
    throw "TODO: reconstruct 0x26163c0";
}
// XP2 pending 0x23d89a0
const char * c6::rock_band_effects::AdjustYieldPerTourismBomb::GetTypeName() {
    throw "TODO: reconstruct 0x23d89a0";
}
// XP2 pending 0x23d89b0
void c6::rock_band_effects::AdjustYieldPerTourismBomb::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d89b0";
}
#endif // XP2 scaffold
